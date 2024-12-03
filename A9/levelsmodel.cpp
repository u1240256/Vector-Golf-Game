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
#include "leveljsonconverter.h"


LevelsModel::LevelsModel(QWidget *parent)
    : QWidget{parent}
{
    levels.push_back( new Level( Vector2(50, 20), Vector2(4, 1) ) );
    levels[0]->addObstacle( Vector2( 10,0 ), Vector2( 15,10 ) );
    levels[0]->setTransformEditable( true );

    levels.push_back( new Level( Vector2(0, 10), Vector2(50, 10)));
    levels[1]->addObstacle( Vector2(48, 0), Vector2( 52, 9 ));
    levels[1]->setLevelTitle( "Level #1" );

    currentLevelIndex = 0;
    readJSON();
}

void LevelsModel::readJSON(){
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

void LevelsModel::updateWorld() {
    levels[ currentLevelIndex ]->updateWorld();
    emit updateLevelDisplay( levels[ currentLevelIndex ]->getGolfBallPosition(), levels[ currentLevelIndex ]->getGoalPosition(), emit levels[ currentLevelIndex ]->getObstacleCorners() );

    bool isPreview;
    Vector2 golfBallVelocity = levels[ currentLevelIndex ]->getGolfBallVelocity( isPreview );
    emit updateVelocities( isPreview, golfBallVelocity, levels[ currentLevelIndex ]->getWindVelocity() );

    if( levels[ currentLevelIndex ]->getContactListener().checkLevelCompleted() ) {
        if ( levels[ currentLevelIndex ]->getBestScore() > swingCount ) {
            levels[ currentLevelIndex ]->setBestScore( swingCount );
        }

        levels[ currentLevelIndex ]->setLevelCompleted( true );
        emit levelCompleted();
        emit ballEnteredHole();
    }

    // if(currentLevelIndex == 0) {
    //     emit onlyEnableInputVector();
    // }
}

void LevelsModel::hitBall() {
    levels[ currentLevelIndex ]->swingClub();
}

Level* LevelsModel::getLevel( int index ) {
    return levels[ index ];
}

void LevelsModel::loadLevel( int index ) {
    swingCount = 0;

    currentLevelIndex = index;

    Level* currentLevel = levels[ currentLevelIndex ];

    WidgetSettings gravityWidget = currentLevel->getGravityProperties();
    emit setGravityWidget( currentLevel->getGravity(), gravityWidget.isVisible(), gravityWidget.isEditable() );

    WidgetSettings windWidget = currentLevel->getWindProperties();
    emit setWindWidget( currentLevel->getWindVelocity(), windWidget.isVisible(), windWidget.isEditable() );

    WidgetSettings globalTransformWidget = currentLevel->getGlobalTransformationProperties();
    emit setGlobalTransformationWidget( currentLevel->getGlobalTransformation(), globalTransformWidget.isVisible(), globalTransformWidget.isEditable() );

    //TODO: currently no way to set whether the swing vector is editable.
    emit setTransformationWidget( currentLevel->getInitialVectorEntries() , currentLevel->getTransformMode(), currentLevel->getTransformEditable() );

    currentLevel->resetGolfBallPosition();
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

int LevelsModel::getLevelsCount(){
    return levels.size();
}
