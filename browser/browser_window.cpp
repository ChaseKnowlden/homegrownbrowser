#include "browser_window.h"
#include <QWidget>
#include <QStatusBar>
#include <QMessageBox>

BrowserWindow::BrowserWindow(QWidget* parent)
    : QMainWindow(parent), isLoading_(false), historyIndex_(-1) {
    
    renderingEngine_ = std::make_unique<RenderingEngine>();
    networkManager_ = std::make_unique<NetworkManager>();
    
    setWindowTitle("HomegrownBrowser");
    resize(1024, 768);
    
    setupUI();
    
    if (!networkManager_->initialize()) {
        QMessageBox::critical(this, "Error", "Failed to initialize network manager");
    }
}

BrowserWindow::~BrowserWindow() {
    // Cleanup resources
}

void BrowserWindow::setupUI() {
    // Create central widget and layout
    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(centralWidget);
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);
    
    // Create navigation toolbar
    navigationBar_ = new QToolBar("Navigation", this);
    navigationBar_->setMovable(false);
    addToolBar(Qt::TopToolBarArea, navigationBar_);
    
    // Create navigation buttons
    backButton_ = new QPushButton("←", this);
    backButton_->setToolTip("Go Back");
    backButton_->setEnabled(false);
    backButton_->setFixedSize(40, 30);
    
    forwardButton_ = new QPushButton("→", this);
    forwardButton_->setToolTip("Go Forward");
    forwardButton_->setEnabled(false);
    forwardButton_->setFixedSize(40, 30);
    
    reloadButton_ = new QPushButton("⟳", this);
    reloadButton_->setToolTip("Reload");
    reloadButton_->setFixedSize(40, 30);
    
    stopButton_ = new QPushButton("✕", this);
    stopButton_->setToolTip("Stop");
    stopButton_->setEnabled(false);
    stopButton_->setFixedSize(40, 30);
    
    // Create URL bar
    urlBar_ = new QLineEdit(this);
    urlBar_->setPlaceholderText("Enter URL...");
    
    goButton_ = new QPushButton("Go", this);
    goButton_->setFixedSize(50, 30);
    
    // Add widgets to toolbar
    navigationBar_->addWidget(backButton_);
    navigationBar_->addWidget(forwardButton_);
    navigationBar_->addWidget(reloadButton_);
    navigationBar_->addWidget(stopButton_);
    navigationBar_->addSeparator();
    navigationBar_->addWidget(urlBar_);
    navigationBar_->addWidget(goButton_);
    
    // Create content area
    contentArea_ = new QTextBrowser(this);
    contentArea_->setOpenExternalLinks(false);
    layout->addWidget(contentArea_);
    
    // Create progress bar
    progressBar_ = new QProgressBar(this);
    progressBar_->setMaximum(100);
    progressBar_->setTextVisible(false);
    progressBar_->setMaximumHeight(3);
    progressBar_->hide();
    layout->addWidget(progressBar_);
    
    setCentralWidget(centralWidget);
    
    // Create status bar
    statusBar()->showMessage("Ready");
    
    // Connect signals and slots
    connect(backButton_, &QPushButton::clicked, this, &BrowserWindow::goBack);
    connect(forwardButton_, &QPushButton::clicked, this, &BrowserWindow::goForward);
    connect(reloadButton_, &QPushButton::clicked, this, &BrowserWindow::reload);
    connect(stopButton_, &QPushButton::clicked, this, &BrowserWindow::stop);
    connect(goButton_, &QPushButton::clicked, this, &BrowserWindow::navigateToUrl);
    connect(urlBar_, &QLineEdit::returnPressed, this, &BrowserWindow::navigateToUrl);
    connect(contentArea_, &QTextBrowser::sourceChanged, this, &BrowserWindow::onUrlChanged);
}

void BrowserWindow::navigateToUrl() {
    QString url = urlBar_->text().trimmed();
    
    if (url.isEmpty()) {
        return;
    }
    
    // Basic URL validation and formatting
    if (!url.startsWith("http://") && !url.startsWith("https://")) {
        url = "https://" + url;
    }
    
    loadUrl(url);
}

void BrowserWindow::loadUrl(const QString& url) {
    onLoadStarted();
    
    currentUrl_ = url;
    urlBar_->setText(url);
    
    // Add to history
    if (historyIndex_ < history_.size() - 1) {
        history_ = history_.mid(0, historyIndex_ + 1);
    }
    history_.append(url);
    historyIndex_ = history_.size() - 1;
    
    statusBar()->showMessage("Loading: " + url);
    
    // Fetch content from network
    std::string htmlContent = networkManager_->fetchUrl(url.toStdString());
    
    // Render the content
    if (!htmlContent.empty()) {
        renderingEngine_->render(htmlContent);
        contentArea_->setHtml(QString::fromStdString(htmlContent));
        statusBar()->showMessage("Done");
    } else {
        contentArea_->setHtml("<h1>Failed to load page</h1><p>Could not load: " + url + "</p>");
        statusBar()->showMessage("Failed to load page");
    }
    
    onLoadFinished();
}

void BrowserWindow::goBack() {
    if (historyIndex_ > 0) {
        historyIndex_--;
        QString url = history_[historyIndex_];
        urlBar_->setText(url);
        loadUrl(url);
    }
    updateNavigationButtons();
}

void BrowserWindow::goForward() {
    if (historyIndex_ < history_.size() - 1) {
        historyIndex_++;
        QString url = history_[historyIndex_];
        urlBar_->setText(url);
        loadUrl(url);
    }
    updateNavigationButtons();
}

void BrowserWindow::reload() {
    if (!currentUrl_.isEmpty()) {
        loadUrl(currentUrl_);
    }
}

void BrowserWindow::stop() {
    isLoading_ = false;
    stopButton_->setEnabled(false);
    progressBar_->hide();
    statusBar()->showMessage("Stopped");
}

void BrowserWindow::onUrlChanged() {
    updateNavigationButtons();
}

void BrowserWindow::onLoadStarted() {
    isLoading_ = true;
    stopButton_->setEnabled(true);
    progressBar_->setValue(0);
    progressBar_->show();
}

void BrowserWindow::onLoadFinished() {
    isLoading_ = false;
    stopButton_->setEnabled(false);
    progressBar_->setValue(100);
    progressBar_->hide();
    updateNavigationButtons();
}

void BrowserWindow::updateNavigationButtons() {
    backButton_->setEnabled(historyIndex_ > 0);
    forwardButton_->setEnabled(historyIndex_ < history_.size() - 1);
}
