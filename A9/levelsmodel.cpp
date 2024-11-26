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
    levels.push_back( new Level() );
    levels[0]->addObstacle( Vector2( 10,0 ), Vector2( 15,20 ) );
    //levels[0]->setGravity( Vector2 ( -1, 0 ) );
    levels[0]->setWind( Vector2 ( 5, 5 ) );
}

void LevelsModel::updateWorld( int levelIndex ) {
    levels[levelIndex]->updateWorld();

<<<<<<< Updated upstream
    emit updateLevelDisplay( levels[levelIndex]->getGolfBallPosition(), levels[levelIndex]->getGoalPosition(), emit levels[levelIndex]->getObstaclePositions() );
    emit updateLevelDisplay( levels[levelIndex]->getGolfBallPosition(), levels[levelIndex]->getGoalPosition(), levels[levelIndex]->getObstaclePositions() );
>>>>>>> Stashed changes
    emit updateVelocities( levels[0]->getGolfBallVelocity(), levels[0]->getWindVelocity() );

    if( levels[levelIndex]->getContactListener().checkLevelCompleted() ) {
        emit levelCompleted();
        emit ballEnteredHole();
    }
}

void LevelsModel::hitBall( Vector2 velocity ) {
    levels[0]->setGolfBallVelocity(velocity);
}

Level* LevelsModel::getLevel(int index) const {
    if (index >= 0 && index < levels.size()) {
        return levels[index];  // Return the level at the given index
    }
    return nullptr;  // Return nullptr if the index is invalid
}

void LevelsModel::resetBallPosition() {
    levels[0]->resetGolfBallPosition();
}
