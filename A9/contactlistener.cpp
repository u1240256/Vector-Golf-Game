#include "contactlistener.h"

#include <QDebug>

ContactListener::ContactListener(b2Body* golfBallPosition, b2Body* goalPosition )
    : golfBallPosition(golfBallPosition)
    , goalPosition(goalPosition) { }

void ContactListener::BeginContact(b2Contact* contact) {
    b2Body* firstCollidingBody = contact->GetFixtureA()->GetBody();
    b2Body* secondCollidingBody = contact->GetFixtureB()->GetBody();

    if ((firstCollidingBody == golfBallPosition && secondCollidingBody == goalPosition) || (firstCollidingBody == goalPosition && secondCollidingBody == golfBallPosition)) {
        qDebug() << "Ball touches goal";
    }
}
