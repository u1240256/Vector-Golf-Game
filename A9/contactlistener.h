#ifndef CONTACTLISTENER_H
#define CONTACTLISTENER_H

#include "Box2D/Box2D.h"
#include <QObject>

class ContactListener : public b2ContactListener, public QObject {
    Q_OBJECT

public:
    ContactListener( b2Body* golfBallPosition, b2Body* goalPosition );

signals:
    void levelCompleted();

private:
    b2Body* golfBallPosition;
    b2Body* goalPosition;

    void BeginContact(b2Contact* contact) override;
};

#endif // CONTACTLISTENER_H
