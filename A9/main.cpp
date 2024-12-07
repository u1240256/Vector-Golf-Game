/* Assignment 9: Educational App
 * CS 3505
 * main.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This is the main.cpp file.
 */

#include "mainwindow.h"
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
