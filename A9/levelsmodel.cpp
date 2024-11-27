/* Assignment 9: Educational App
 * CS 3505
 * levelsmodel.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 */
#include "levelsmodel.h"
#include "level.h"
#include "GolfMath/Vector2.h"

LevelsModel::LevelsModel(QWidget *parent)
    : QWidget{parent}
{
    levels.push_back( new Level( Vector2(50, 20), Vector2(4, 1) ) );
    levels[0]->addObstacle( Vector2( 10,0 ), Vector2( 15,10 ) );

    levels.push_back( new Level( Vector2(0, 10), Vector2(50, 10)));
    levels[1]->addObstacle( Vector2(48, 0), Vector2( 52, 9));
    currentLevelIndex = 0;

    swingCount = 0;
}

void LevelsModel::updateWorld() {
    levels[ currentLevelIndex ]->updateWorld();
    emit updateLevelDisplay( levels[ currentLevelIndex ]->getGolfBallPosition(), levels[ currentLevelIndex ]->getGoalPosition(), emit levels[ currentLevelIndex ]->getObstacleCorners() );

    bool isPreview;
    Vector2 golfBallVelocity = levels[ currentLevelIndex ]->getGolfBallVelocity( isPreview );
    emit updateVelocities( isPreview, golfBallVelocity, levels[ currentLevelIndex ]->getWindVelocity() );

    if( levels[ currentLevelIndex ]->getContactListener().checkLevelCompleted() ) {
        emit levelCompleted();
        emit ballEnteredHole();
    }

    if(currentLevelIndex == 0) {
        emit onlyEnableInputVector();
    }
}

void LevelsModel::hitBall() {
    levels[ currentLevelIndex ]->swingClub();
}

void LevelsModel::loadLevel(int index) {
    currentLevelIndex = index;
}

void LevelsModel::incrementSwings() {
    swingCount++;
    emit updateSwingCount( swingCount );
}

void LevelsModel::resetBallPosition() {
    if( !levels[ currentLevelIndex ]->getContactListener().checkLevelCompleted() ) {

    swingCount = 0;
    levels[ currentLevelIndex ]->resetGolfBallPosition();
    }
    emit updateSwingCount( swingCount );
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
