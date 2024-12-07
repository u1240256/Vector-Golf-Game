/* Assignment 9: Educational App
 * CS 3505
 * levelsmodel.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This source file defines the `LevelsModel` class, which manages the logic
 * and data for multiple levels in the educational app.
 */

#include "levelsmodel.h"
#include "level.h"
#include "GolfMath/Vector2.h"
#include "leveljsonconverter.h"


LevelsModel::LevelsModel(QWidget *parent)
    : QWidget{parent}
{
    currentLevelIndex = 0;
    readJSON();
}

void LevelsModel::readJSON(){
    levels.clear();
    int i = 1;
    while(true){
        QString fileName = "Level" + QString::number( i ) + ".json";
        Level* newLevel = LevelJSONConverter::convertJSONToLevel( fileName );
        if (!newLevel) {
            break;
        }else{
            levels.append( newLevel );
        }
        i++;
    }
}

void LevelsModel::saveProgress() {
    LevelJSONConverter::saveLevelProgress( levels );
}

void LevelsModel::updateWorld() {
    levels[ currentLevelIndex ]->updateWorld();
    emit updateLevelDisplay( levels[ currentLevelIndex ]->getGolfBallPosition(), levels[ currentLevelIndex ]->getGoalPosition(), emit levels[ currentLevelIndex ]->getObstacleCorners() );
    bool isPreview;
    Vector2 golfBallVelocity = levels[ currentLevelIndex ]->getGolfBallVelocity( isPreview );
    emit updateVelocities( isPreview, golfBallVelocity, levels[ currentLevelIndex ]->getWindVelocity() );

    if( !levelOver && levels[ currentLevelIndex ]->getContactListener().checkLevelCompleted() ) {
        // Update the level's best score if the player did better.
        if ( levels[ currentLevelIndex ]->getBestScore() > swingCount ) {
            levels[ currentLevelIndex ]->setBestScore( swingCount );
        }

        levels[ currentLevelIndex ]->setLevelCompleted( true );

        emit sendLevelStats( levels[ currentLevelIndex ]->getLevelTitle(),
                            swingCount,
                            levels[ currentLevelIndex ]->getBestScore(),
                            levels [ currentLevelIndex ]->getLevelPar() );
        emit levelCompleted();
        saveProgress();
        emit ballEnteredHole();

        levelOver = true;
    }
}

void LevelsModel::hitBall() {
    if ( levels[ currentLevelIndex ]->swingClub() ) {
        swingCount++;;
    }
}

Level* LevelsModel::getLevel( int index ) {
    return levels[ index ];
}

void LevelsModel::reloadLevel() {
    loadLevel( currentLevelIndex );
}

void LevelsModel::loadNextLevel() {
    if ( currentLevelIndex  == levels.size() - 1) {
        loadLevel( 0 );
    }
    else {
        loadLevel( ++currentLevelIndex );
    }

}

void LevelsModel::loadLevel( int index ) {
    swingCount = 0;
    levelOver = false;

    currentLevelIndex = index;

    readJSON();

    Level* currentLevel = levels[ currentLevelIndex ];

    WidgetSettings gravityWidget = currentLevel->getGravityProperties();
    emit setGravityWidget( currentLevel->getGravity(), gravityWidget.isVisible(), gravityWidget.isEditable() );

    WidgetSettings windWidget = currentLevel->getWindProperties();
    emit setWindWidget( currentLevel->getWindVelocity(), windWidget.isVisible(), windWidget.isEditable() );

    WidgetSettings globalTransformWidget = currentLevel->getGlobalTransformationProperties();
    emit setGlobalTransformationWidget( currentLevel->getGlobalTransformation(), globalTransformWidget.isVisible(), globalTransformWidget.isEditable(), currentLevel->getMinDet(), currentLevel->getMaxDet() );

    emit setTransformationWidget( currentLevel->getInitialVectorEntries() , currentLevel->getTransformMode(), currentLevel->getTransformEditable() );

    currentLevel->setGlobalTransform(currentLevel->getInitialObstacleTransform());

    currentLevel->resetGolfBallPosition();

    emit levelLoaded();

    emit sendLevelInformation( currentLevel->getLevelTitle(), currentLevel->getLevelTutorial() );

    emit updateSwingCount( swingCount, currentLevel->getLevelPar() );
}

void LevelsModel::incrementSwings() {
    // This is sent before the swing count is actually updated, so adjust accordingly.
    emit updateSwingCount( swingCount + 1, levels[ currentLevelIndex ]->getLevelPar() );
}

void LevelsModel::resetBallPosition() {
    loadLevel( currentLevelIndex );

    emit updateSwingCount( swingCount, levels[ currentLevelIndex ]->getLevelPar() );
}

void LevelsModel::setGravityOfCurrentLevel( Vector2 gravityVector ) {
    levels[ currentLevelIndex ]->setGravity( gravityVector );
}

void LevelsModel::setWindOfCurrentLevel( Vector2 windVector ) {
    levels[ currentLevelIndex ]->setWind( windVector );
}

void LevelsModel::setGlobalTransformMatrixOfCurrentLevel( Matrix2x2 globalTransform ) {
    levels[ currentLevelIndex ]->setGlobalTransform( globalTransform );
}

void LevelsModel::setSwingVector( Vector2 swingVector ) {
    levels[ currentLevelIndex ]->setGolfBallVelocity( swingVector );
}

int LevelsModel::getLevelsCount(){
    return levels.size();
}
