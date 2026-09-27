#include <QApplication>
#include <QIcon>
#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Reason");
    app.setApplicationVersion("0.82.0");
    app.setOrganizationName("FlowDynamics");

    // Try setting window icon from resources or local file
    QIcon icon(":/icons/reason.ico");
    if (icon.isNull()) {
        icon = QIcon("src/resources/reason.ico");
    }
    if (!icon.isNull()) {
        app.setWindowIcon(icon);
    }

    MainWindow window;
    window.show();

    // If an argument was provided, try loading the data file
    if (argc > 1) {
        QString argPath = QString::fromLocal8Bit(argv[1]);
        window.openFile(argPath);
    }

    return app.exec();
}
