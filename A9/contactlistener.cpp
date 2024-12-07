/* Assignment 9: Educational App
 * CS 3505
 * contactlistener.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 * This source file defines the `ContactListener` class, which is a custom
 * implementation of the Box2D contact listener. The class provides functionality
 * to determine when the level has been completed based on collision events.
 */

#include "contactlistener.h"
#include <QDebug>

ContactListener::ContactListener(b2Body* golfBallPosition, b2Body* goalPosition )
    : golfBallPosition(golfBallPosition)
    , goalPosition(goalPosition)
    , levelCompleted(false) { }

void ContactListener::BeginContact(b2Contact* contact) {
    b2Body* firstCollidingBody = contact->GetFixtureA()->GetBody();
    b2Body* secondCollidingBody = contact->GetFixtureB()->GetBody();

    if ((firstCollidingBody == golfBallPosition && secondCollidingBody == goalPosition)
        || (firstCollidingBody == goalPosition && secondCollidingBody == golfBallPosition)) {
        levelCompleted = true;
    }
}

bool ContactListener::checkLevelCompleted() {
    return levelCompleted;
}

void ContactListener::resetLevelCompleted() {
    levelCompleted = false;
}
