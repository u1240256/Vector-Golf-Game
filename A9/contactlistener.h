#ifndef CONTACTLISTENER_H
#define CONTACTLISTENER_H

#include "Box2D/Box2D.h"
#include <QObject>

class ContactListener : public b2ContactListener {

public:
    ContactListener( b2Body* golfBallPosition, b2Body* goalPosition );

private:
    b2Body* golfBallPosition;
    b2Body* goalPosition;

    void BeginContact(b2Contact* contact) override;
};

#endif // CONTACTLISTENER_H
