#include "LogicAnalyzer.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    LogicAnalyzer window;
    window.show();
    return app.exec();
}
