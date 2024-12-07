/* Assignment 9: Educational App
 * CS 3505
 * vectoriousgolfconnections.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/21/24
 * End Date: ...
 * This header file declares a utility function to establish the connections
 * between the main application components: `MainWindow`, `LevelDisplayForm`,
 * and `LevelsModel`. These connections facilitate the flow of data and signals
 * among the user interface, level logic, and gameplay representation.
 */
#ifndef VECTORIOUSGOLFCONNECTIONS_H
#define VECTORIOUSGOLFCONNECTIONS_H

#include "levelsmodel.h"
#include "leveldisplayform.h"
#include "mainwindow.h"

void connectLevelsDisplayFormAndModel( MainWindow* mainWindow, LevelDisplayForm* levelDisplayForm, LevelsModel* levelsModel, WinDialog* winDialog, SelectLevel* selectLevelDialog );

#endif // VECTORIOUSGOLFCONNECTIONS_H
