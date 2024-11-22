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

LevelsModel::LevelsModel(QWidget *parent)
    : QWidget{parent}
{
    levels.push_back( new Level() );
}

void LevelsModel::updateWorld( int levelIndex ) {
    levels[levelIndex]->updateWorld();

    emit updateLevelDisplay( levels[levelIndex]->getGolfBallPosition(), levels[levelIndex]->getGoalPosition() );

    if( levels[levelIndex]->getContactListener().checkLevelCompleted() ) {
        emit levelCompleted();
    }
}
