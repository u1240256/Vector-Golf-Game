/* Assignment 9: Educational App
 * CS 3505
 * vectoriousgolfconnections.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/21/24
 * End Date: ...
 * This source file declares a utility function to establish the connections
 * between the main application components: `MainWindow`, `LevelDisplayForm`,
 * and `LevelsModel`. These connections facilitate the flow of data and signals
 * among the user interface, level logic, and gameplay representation.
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

    // QObject::connect(levelsModel,
    //                 &LevelsModel::levelCompleted,
    //                 levelDisplayForm,
    //                 &LevelDisplayForm::levelCompleted);

    QObject::connect(levelsModel,
                     &LevelsModel::levelCompleted,
                     mainWindow,
                     &MainWindow::onLevelCompleted);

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

    QObject::connect(levelsModel,
                     &LevelsModel::levelLoaded,
                     levelDisplayForm,
                     &LevelDisplayForm::onLoadLevel);
}
