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
                     &MainWindow::resetBallPosition,
                     levelsModel,
                     &LevelsModel::resetBallPosition);

    QObject::connect(levelsModel,
                     &LevelsModel::updateVelocities,
                     levelDisplayForm,
                     &LevelDisplayForm::updateVectorVelocityDisplay);

    QObject::connect(mainWindow,
                     &MainWindow::swingButtonClicked,
                     levelsModel,
                     &LevelsModel::incrementSwings);

    QObject::connect(levelsModel,
                     &LevelsModel::updateSwingCount,
                     levelDisplayForm,
                     &LevelDisplayForm::updateSwingLabel);

    QObject::connect(levelsModel,
                     &LevelsModel::setGravityWidget,
                     mainWindow,
                     &MainWindow::setGravityWidget);

    QObject::connect(levelsModel,
                     &LevelsModel::setWindWidget,
                     mainWindow,
                     &MainWindow::setWindWidget);

    QObject::connect(levelsModel,
                     &LevelsModel::setGlobalTransformationWidget,
                     mainWindow,
                     &MainWindow::setGlobalTransformationWidget);

    QObject::connect(levelsModel,
                     &LevelsModel::setTransformationWidget,
                     mainWindow,
                     &MainWindow::setTransformationWidget);
}
