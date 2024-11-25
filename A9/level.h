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
#include "Box2D/Box2D.h"

class Level
{
    Vector2 gravity;
    Vector2 wind;
    b2World world;
    b2Body* golfBall;
    b2Body* goal;
    ContactListener* contactListener;

    b2Body* flag; // The golf goal

public:
    Level();
    void setGoal( Vector2 goalLocation );
    void updateWorld();
    Vector2 getGolfBallPosition();
    Vector2 getGoalPosition();
    ContactListener& getContactListener();
    void setGravity( Vector2 newGravity );
    void setWind( Vector2 newWind );
    void updateWorld();
    Vector2 getGolfBallPosition();
    void setGolfBallVelocity( Vector2 velocity );
};

#endif // LEVEL_H
