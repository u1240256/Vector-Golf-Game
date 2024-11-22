#include "contactlistener.h"

#include <QDebug>

ContactListener::ContactListener(b2Body* golfBallPosition, b2Body* goalPosition )
    : golfBallPosition(golfBallPosition)
    , goalPosition(goalPosition)
    , levelCompleted(false) { }

void ContactListener::BeginContact(b2Contact* contact) {
    b2Body* firstCollidingBody = contact->GetFixtureA()->GetBody();
    b2Body* secondCollidingBody = contact->GetFixtureB()->GetBody();

    if ((firstCollidingBody == golfBallPosition && secondCollidingBody == goalPosition) || (firstCollidingBody == goalPosition && secondCollidingBody == golfBallPosition)) {
        levelCompleted = true;
    }
}

bool ContactListener::checkLevelCompleted() {
    return levelCompleted;
}
