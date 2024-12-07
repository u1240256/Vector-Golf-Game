/* Assignment 9: Educational App
 * CS 3505
 * vectoriousgolfconnections.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/21/24
 * End Date: 12/6/24
 * This source file declares a utility function to establish the connections
 * between the main application components: `MainWindow`, `LevelDisplayForm`,
 * and `LevelsModel`. These connections facilitate the flow of data and signals
 * among the user interface, level logic, and gameplay representation.
 */

#include "vectoriousgolfconnections.h"
#include "levelsmodel.h"
#include "leveldisplayform.h"

void connectLevelsDisplayFormAndModel( MainWindow* mainWindow, LevelDisplayForm* levelDisplayForm, LevelsModel* levelsModel, WinDialog* winDialog, SelectLevel* selectLevelDialog ) {
    QObject::connect(levelDisplayForm,
            &LevelDisplayForm::updateWorld,
            levelsModel,
            &LevelsModel::updateWorld);

    QObject::connect( levelsModel,
                     &LevelsModel::updateLevelDisplay,
                     levelDisplayForm,
                     &LevelDisplayForm::updateLevelDisplayPositions );

    QObject::connect( levelsModel,
                     &LevelsModel::levelCompleted,
                     mainWindow,
                     &MainWindow::onLevelCompleted );

    QObject::connect( mainWindow,
                     &MainWindow::resetBallPosition,
                     levelsModel,
                     &LevelsModel::resetBallPosition );

    QObject::connect( levelsModel,
                     &LevelsModel::updateVelocities,
                     levelDisplayForm,
                     &LevelDisplayForm::updateVectorVelocityDisplay );

    QObject::connect( mainWindow,
                     &MainWindow::swingButtonClicked,
                     levelsModel,
                     &LevelsModel::incrementSwings );

    QObject::connect( levelsModel,
                     &LevelsModel::updateSwingCount,
                     levelDisplayForm,
                     &LevelDisplayForm::updateSwingLabel );

    QObject::connect( levelsModel,
                     &LevelsModel::setGravityWidget,
                     mainWindow,
                     &MainWindow::setGravityWidget );

    QObject::connect( levelsModel,
                     &LevelsModel::setWindWidget,
                     mainWindow,
                     &MainWindow::setWindWidget );

    QObject::connect( levelsModel,
                     &LevelsModel::setGlobalTransformationWidget,
                     mainWindow,
                     &MainWindow::setGlobalTransformationWidget );

    QObject::connect( levelsModel,
                     &LevelsModel::setTransformationWidget,
                     mainWindow,
                     &MainWindow::setTransformationWidget );

    QObject::connect( levelsModel,
                     &LevelsModel::levelLoaded,
                     levelDisplayForm,
                     &LevelDisplayForm::onLoadLevel);

    QObject::connect( mainWindow,
            &MainWindow::swing,
            levelsModel,
            &LevelsModel::hitBall );

    QObject::connect( levelsModel,
                     &LevelsModel::ballEnteredHole,
                     levelDisplayForm,
                     &LevelDisplayForm::onBallEnteredHole );

    QObject::connect( levelsModel,
            &LevelsModel::sendLevelInformation,
            mainWindow,
            qOverload<QString, QString>( &MainWindow::displayInfo ) );

    QObject::connect(levelsModel,
            &LevelsModel::sendLevelStats,
            winDialog,
            &WinDialog::onLevelComplete);

    QObject::connect(levelsModel,
            &LevelsModel::levelsCountUpdated,
            selectLevelDialog,
            &SelectLevel::updateLevelCount);

    QObject::connect(selectLevelDialog,
            &SelectLevel::loadLevelSignal,
            levelsModel,
            &LevelsModel::loadLevel);

    QObject::connect(selectLevelDialog,
            &SelectLevel::requestLevelIntro,
            mainWindow,
            &MainWindow::getLevelIntro);

    QObject::connect (mainWindow,
            &MainWindow::showLevelIntro,
            selectLevelDialog,
            &SelectLevel::showLevelIntro);

    QObject::connect (winDialog,
            &WinDialog::nextLevel,
            levelsModel,
            &LevelsModel::loadNextLevel);

    QObject::connect(winDialog,
            &WinDialog::retryLevel,
            levelsModel,
            &LevelsModel::reloadLevel);

}
