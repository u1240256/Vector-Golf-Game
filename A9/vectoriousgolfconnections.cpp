/* Assignment 9: Educational App
 * CS 3505
 * vectoriousgolfconnections.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/21/24
 * End Date: ...
 */
#include "vectoriousgolfconnections.h"
#include "levelsmodel.h"
#include "leveldisplayform.h"

void connectLevelsDisplayFormAndModel( MainWindow* mainWindow, LevelDisplayForm* levelDisplayForm, LevelsModel* levelsModel ) {
    QObject::connect(levelDisplayForm,
            &LevelDisplayForm::updateWorld,
            levelsModel,
            &LevelsModel::updateWorld);

    QObject::connect(levelsModel,
                     &LevelsModel::updateLevelDisplay,
                     levelDisplayForm,
                     &LevelDisplayForm::updateLevelDisplayPositions);

    QObject::connect(levelsModel,
                    &LevelsModel::levelCompleted,
                    levelDisplayForm,
                    &LevelDisplayForm::levelCompleted);

    QObject::connect(mainWindow,
                     &MainWindow::vectorComputed,
                     levelsModel,
                     &LevelsModel::hitBall);

    QObject::connect(mainWindow,
                     &MainWindow::resetBallPosition,
                     levelsModel,
                     &LevelsModel::resetBallPosition);

    QObject::connect(levelsModel,
                     &LevelsModel::updateBallVelocity,
                     levelDisplayForm,
                     &LevelDisplayForm::updateVectorVelocityDisplay);

    QObject::connect(mainWindow,
                     &MainWindow::sendCurrentVector,
                     levelDisplayForm,
                     &LevelDisplayForm::updateCurrentVector);

    QObject::connect(levelDisplayForm,
                     &LevelDisplayForm::updateVectors,
                     mainWindow,
                     &MainWindow::onVectorChanged);
}
