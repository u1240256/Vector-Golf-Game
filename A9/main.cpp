#include "mainwindow.h"

#include "GolfMath/Vector2.h"
#include "GolfMath/Matrix2x2.h"
#include "leveldisplay.h"
#include "levelsform.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
