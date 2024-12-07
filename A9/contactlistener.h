/* Assignment 9: Educational App
 * CS 3505
 * contactlistener.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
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

    ///
    /// \brief checkLevelCompleted - Checks if the golf ball has touched the goal at some point.
    /// \return True if golf ball has touched the goal at some point, false otherwise.
    ///
    bool checkLevelCompleted();

    ///
    /// \brief resetLevelCompleted - Resets whether the golf ball has touched the goal.
    ///
    void resetLevelCompleted();
private:
    b2Body* golfBallPosition;
    b2Body* goalPosition;
    bool levelCompleted;

    ///
    /// \brief BeginContact - Actions to take when something touches the goal.
    /// \param contact - Object that touched the goal.
    ///
    void BeginContact(b2Contact* contact) override;
};

#endif // CONTACTLISTENER_H
