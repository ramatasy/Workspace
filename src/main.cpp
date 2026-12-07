#include <QApplication>
#include "MainWindow.h"
#include <QFont>
#include <QIcon>

int main(int argc, char *argv[])
{
    qputenv("QT_SCALE_FACTOR", "0.85");

    QApplication app(argc, argv);

#ifdef Q_OS_WIN
    app.setFont(QFont("Segoe UI", 10));
#endif

    app.setWindowIcon(QIcon(":/icons/Workspace.ico"));
    app.setStyleSheet("QMessageBox {background-color: #FFFFFF; color: #394039;} QMessageBox QLabel {color: #394039; font-size: 15px; background-color: transparent;} QMessageBox QPushButton {background-color: #FFFFFF; color: #000000; border: 1px solid #596D55; border-radius: 6px; padding: 8px 18px; min-width: 70px; min-height: 20px; font-size: 14px;} QMessageBox QPushButton:hover {background-color: #E8EFE5; color: #000000;} QInputDialog {background-color: #FFFFFF; color: #394039;} QInputDialog QLabel {color: #394039; font-size: 15px;} QInputDialog QPushButton {background-color: #FFFFFF; color: #000000; border: 1px solid #596D55; border-radius: 6px; padding: 8px 18px;} QInputDialog QComboBox {background-color: #FFFFFF; color: #394039; border: 1px solid #8CA08C; padding: 5px;} QInputDialog QAbstractItemView {background-color: #FFFFFF; color: #394039; selection-background-color: #AFBFA8; selection-color: #394039;}");    MainWindow window;
    window.show();

    return app.exec();
}
