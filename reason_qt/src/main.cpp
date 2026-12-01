#include <QApplication>
#include <QIcon>
#include <QTimer>
#include <QPixmap>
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

    QString screenshotPath;
    int tabIndex = -1;
    bool autoTrainNN = false;
    QString exportOnnxPath;

    for (int i = 1; i < argc; ++i) {
        QString arg = QString::fromLocal8Bit(argv[i]);
        if (arg == "--screenshot" && i + 1 < argc) {
            screenshotPath = QString::fromLocal8Bit(argv[++i]);
        } else if (arg == "--tab" && i + 1 < argc) {
            tabIndex = QString::fromLocal8Bit(argv[++i]).toInt();
        } else if (arg == "--train-nn") {
            autoTrainNN = true;
        } else if (arg == "--export-onnx" && i + 1 < argc) {
            exportOnnxPath = QString::fromLocal8Bit(argv[++i]);
        } else if (!arg.startsWith("--")) {
            if (arg.endsWith(".onnx", Qt::CaseInsensitive) || arg.endsWith(".on", Qt::CaseInsensitive)) {
                window.setCurrentTab(7);
                window.importOnnxFromFile(arg);
            } else {
                window.openFile(arg);
            }
        }
    }

    if (autoTrainNN) {
        window.trainNeuralNetwork();
    }
    if (!exportOnnxPath.isEmpty()) {
        window.exportOnnxToFile(exportOnnxPath, true);
    }

    if (!screenshotPath.isEmpty()) {
        if (tabIndex >= 0) window.setCurrentTab(tabIndex);
        QTimer::singleShot(1000, [&]() {
            QPixmap pix = window.grab();
            pix.save(screenshotPath);
            app.quit();
        });
    }

    return app.exec();
}
