#include "mainwindow.h"

#include "GolfMath/Vector2.h"
#include "GolfMath/Matrix2x2.h"
#include "leveldisplayform.h"
#include "levelsmodel.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    LevelDisplayForm levelDisplayForm;
    LevelsModel levelsModel;

    MainWindow w( &levelDisplayForm, &levelsModel );
    w.show();
    return a.exec();
}
