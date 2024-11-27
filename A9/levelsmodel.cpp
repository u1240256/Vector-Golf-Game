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
    //levels[0]->setGravity( Vector2 ( -1, 0 ) );
    levels[0]->setWind( Vector2 ( -3, 3 ) );
    currentLevelIndex = 0;
}

void LevelsModel::updateWorld() {
    levels[ currentLevelIndex ]->updateWorld();
    emit updateLevelDisplay( levels[ currentLevelIndex ]->getGolfBallPosition(), levels[ currentLevelIndex ]->getGoalPosition(), emit levels[ currentLevelIndex ]->getObstaclePositions() );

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

Level* LevelsModel::getLevel(int index) {
    currentLevelIndex = index;
    if (index >= 0 && index < levels.size()) {
        return levels[ currentLevelIndex ];  // Return the level at the given index
    }
    return nullptr;  // Return nullptr if the index is invalid
}

void LevelsModel::resetBallPosition() {
    levels[ currentLevelIndex ]->resetGolfBallPosition();
}

void LevelsModel::setGravityOfCurrentLevel( Vector2 gravityVector ) {
    levels[ currentLevelIndex ]->setGravity( gravityVector );
}

void LevelsModel::setWindOfCurrentLevel( Vector2 windVector ) {
    levels[ currentLevelIndex ]->setWind( windVector );
}

void LevelsModel::setGlobalTransformMatrixOfCurrentLevel( Matrix2x2 globalTransform ) {
    // levels[ currentLevelIndex ]->setGlobalTransform( globalTransform );
}

void LevelsModel::setSwingVector( Vector2 swingVector ) {
    levels[ currentLevelIndex ]->setGolfBallVelocity( swingVector );
}
