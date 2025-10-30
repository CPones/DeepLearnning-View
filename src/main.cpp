/*!
* \file main.cpp
* \brief 主函数文件
* \mainpage a image annotation software for 2D or 3D images
* \author 陈攀
* \date 2025.10.01
* \version 0.1.0
*/

#include "mainwindow.h"
#include <QApplication>
#include <windows.h>

int main(int argc, char *argv[])
{
    // 重定向标准输出到控制台
//    AllocConsole();
//    freopen_s((FILE**)stdout, "CONOUT$", "w", stdout);
//    freopen_s((FILE**)stderr, "CONOUT$", "w", stderr);
//    freopen_s((FILE**)stdin, "CONIN$", "r", stdin);

    QApplication a(argc, argv);
    MainWindow w;
    w.show();

    return a.exec();
}
