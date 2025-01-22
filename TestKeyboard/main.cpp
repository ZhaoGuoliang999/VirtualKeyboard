#include "Widget.h"
#include <QApplication>
#include<QDebug>

int main(int argc, char *argv[])
{
    // 添加插件搜索路径
    QCoreApplication::addLibraryPath("/home/pkc/virtualKeyBoard/QVirtualKeyboard-master/TestKeyboard/plugins");
    qputenv("QT_IM_MODULE",QByteArray("Qt5Input"));
//    qputenv("QT_IM_MODULE",QByteArray("qtvirtualkeyboard"));
    QByteArray value = qgetenv("QT_IM_MODULE");
    if (value == "Qt5Input") {
        qDebug() << "Environment variable set successfully!";
    } else {
        qDebug() << "Failed to set environment variable, current value:" << value;
    }

    // 检查当前输入法模块是否生效
    QInputMethod *inputMethod = QGuiApplication::inputMethod();
    if (inputMethod) {
        qDebug() << "Input method available.";
        // 进一步验证可以添加实际测试逻辑
    } else {
        qDebug() << "Input method not available.";
    }

    QApplication a(argc, argv);
    Widget w;
    w.show();
    return a.exec();

}
