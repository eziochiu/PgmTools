#include "pgmtool.h"

#include <QApplication>

void initHiDpi()
{
    bool defaultEnableHiDPI = true;
    if (defaultEnableHiDPI) {
        QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
        QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
        QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    } else
        QApplication::setAttribute(Qt::AA_Use96Dpi);
}

int main(int argc, char *argv[])
{
    initHiDpi();
    QApplication a(argc, argv);
    a.setWindowIcon(QIcon(":/icons/Image/ic_launcher.png"));
    PGMTool w;
    w.show();
    return a.exec();
}
