#include <QApplication>
#include "browser/browser_window.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("HomegrownBrowser");
    app.setOrganizationName("HomegrownBrowser");
    
    BrowserWindow browser;
    browser.show();
    
    return app.exec();
}
