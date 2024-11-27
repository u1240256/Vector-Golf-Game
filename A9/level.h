/* Assignment 9: Educational App
 * CS 3505
 * level.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 */
#ifndef LEVEL_H
#define LEVEL_H

#include "GolfMath/Vector2.h"
#include "contactlistener.h"
#include "transformablerect.h"

class Level
{
    Vector2 wind;
    Vector2 golfBallStartPosition;
    b2World world;
    b2Body* golfBall;
    b2Body* goal;
    ContactListener* contactListener;
    QVector<TransformableRect*> obstacles;
    b2Body* flag; // The golf goal
    Vector2 swingVector;

public:
    Level( Vector2 golfBallStartPos = Vector2( 50, 20 ), Vector2 goalPos = Vector2( 1, 1 ) );
    void updateWorld();
    Vector2 getGolfBallPosition();
    Vector2 getGoalPosition();
    ContactListener& getContactListener();
    QVector<QPair<Vector2,Vector2>> getObstaclePositions();
    void setGravity( Vector2 newGravity );
    void setWind( Vector2 newWind );
    Vector2 getWindVelocity();
    void swingClub();
    void resetGolfBallPosition();
    Vector2 getGolfBallVelocity( bool& isPreview );
    void resetBallPosition( Vector2& position );
    void addObstacle( Vector2 bottomLeftPosition, Vector2 topRightPosition );
    void setGlobalTransform( Matrix2x2 globalTransform );

public slots:
    void setGolfBallVelocity( Vector2 golfBallVelocity );

private:
    bool levelCompleted = false;

    void setGoal( Vector2 goalLocation );
};

#endif // LEVEL_H
