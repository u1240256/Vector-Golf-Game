/* Assignment 9: Educational App
 * CS 3505
 * levelsmodel.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This is the main.cpp file.
 */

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
