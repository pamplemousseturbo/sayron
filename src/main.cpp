#include <QApplication>
#include "ui/MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    app.setApplicationName("LabManager");
    app.setApplicationVersion("1.0");
    
    MainWindow w;
    w.show();
    
    return app.exec();
}
