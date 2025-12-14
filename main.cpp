#include <QGuiApplication>
#include "hmmodule.h"
#include <QZXing.h>
#include<QImage>
static QString pickLangBySystem()
{
    const QLocale sys = QLocale::system();

    if (sys.language() == QLocale::Chinese)
    {
        return QStringLiteral("chinese");
    }

    return QStringLiteral("english");
}
int main(int argc, char *argv[])
{
    QCoreApplication::setAttribute(Qt::AA_UseOpenGLES);

    QCoreApplication::setAttribute(Qt::AA_ShareOpenGLContexts );

    QGuiApplication a(argc, argv);  // 主线程
    QLocale::setDefault(QLocale::system());

    QTranslator tr;
    const QString lang = pickLangBySystem();
    if (tr.load(":/language/" + lang + ".qm")) {
        a.installTranslator(&tr);
    }

   // CHMModule module;
    std::unique_ptr<CHMModule> module(new CHMModule());
    if( !module->start())
    {
        return 1;
    }


    int ret = a.exec();
    // module->stop();



    return ret;
}


