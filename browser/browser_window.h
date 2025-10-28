#ifndef BROWSER_WINDOW_H
#define BROWSER_WINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QTextBrowser>
#include <QToolBar>
#include <QProgressBar>
#include <QVBoxLayout>
#include <memory>
#include "rendering_engine.h"
#include "network_manager.h"

class BrowserWindow : public QMainWindow {
    Q_OBJECT
    
public:
    BrowserWindow(QWidget* parent = nullptr);
    ~BrowserWindow();
    
private slots:
    void navigateToUrl();
    void onUrlChanged();
    void goBack();
    void goForward();
    void reload();
    void stop();
    void onLoadStarted();
    void onLoadFinished();
    
private:
    void setupUI();
    void updateNavigationButtons();
    void loadUrl(const QString& url);
    
    // UI Components
    QToolBar* navigationBar_;
    QPushButton* backButton_;
    QPushButton* forwardButton_;
    QPushButton* reloadButton_;
    QPushButton* stopButton_;
    QLineEdit* urlBar_;
    QPushButton* goButton_;
    QTextBrowser* contentArea_;
    QProgressBar* progressBar_;
    
    // Browser components
    std::unique_ptr<RenderingEngine> renderingEngine_;
    std::unique_ptr<NetworkManager> networkManager_;
    
    QString currentUrl_;
    bool isLoading_;
    
    // History
    QStringList history_;
    int historyIndex_;
};

#endif // BROWSER_WINDOW_H
