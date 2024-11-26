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
#include "GolfMath/Vector2.h"

LevelsModel::LevelsModel(QWidget *parent)
    : QWidget{parent}
{
    levels.push_back( new Level() );
    levels[0]->setWind( Vector2 ( 5, 5 ) );
}

void LevelsModel::updateWorld( int levelIndex ) {
    levels[levelIndex]->updateWorld();

    emit updateLevelDisplay( levels[levelIndex]->getGolfBallPosition(), levels[levelIndex]->getGoalPosition() );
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
