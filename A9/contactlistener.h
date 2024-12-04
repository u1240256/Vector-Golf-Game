/* Assignment 9: Educational App
 * CS 3505
 * level.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 * This header file defines the `ContactListener` class, which is a custom
 * implementation of the Box2D contact listener. The class provides functionality
 * to determine when the level has been completed based on collision events.
 */

#ifndef CONTACTLISTENER_H
#define CONTACTLISTENER_H

#include "Box2D/Box2D.h"
#include <QObject>

class ContactListener : public b2ContactListener {

public:
    ContactListener( b2Body* golfBallPosition, b2Body* goalPosition );
    bool checkLevelCompleted();
    void resetLevelCompleted();
private:
    b2Body* golfBallPosition;
    b2Body* goalPosition;
    bool levelCompleted;
    void BeginContact(b2Contact* contact) override;
};

#endif // CONTACTLISTENER_H
