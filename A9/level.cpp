/* Assignment 9: Educational App
 * CS 3505
 * level.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 */
#include "level.h"

Level::Level() : world( b2Vec2( 0.0f, -9.8f ) ) {
    gravity = Vector2( 0 , -9.8);

    // Define the ground body.
    b2BodyDef groundBodyDef;
    groundBodyDef.position.Set(0.0f, 20.0f);

    // Call the body factory which allocates memory for the ground body
    // from a pool and creates the ground box shape (also from a pool).
    // The body is also added to the world.
    b2Body* groundBody = world.CreateBody(&groundBodyDef);

    // Define the ground box shape.
    b2PolygonShape groundBox;

    // The extents are the half-widths of the box.
    groundBox.SetAsBox(50.0f, 10.0f);

    // Add the ground fixture to the ground body.
    groundBody->CreateFixture(&groundBox, 0.0f);

    // Define the dynamic body. We set its position and call the body factory.
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position.Set(0.0f, 100.0f);

    golfBall = world.CreateBody(&bodyDef);

    // Define another box shape for our dynamic body.
    b2PolygonShape dynamicBox;
    dynamicBox.SetAsBox(0.5f, 0.5f);

    // Define the dynamic body fixture.
    b2FixtureDef fixtureDef;
    fixtureDef.shape = &dynamicBox;

    // Set the box density to be non-zero, so it will be dynamic.
    fixtureDef.density = 1.0f;

    // Override the default friction.
    fixtureDef.friction = 0.7f;
    fixtureDef.restitution = 0.9f;

    // Add the shape to the body.
    golfBall->CreateFixture(&fixtureDef);
}

void Level::setGravity( Vector2& newGravity ) {
    gravity.x() = newGravity.x();
    gravity.y() = newGravity.y();
}

void Level::setWind( Vector2& newWind ) {
    wind.x() = newWind.x();
    wind.y() = newWind.y();
}

void Level::updateWorld() {
    world.Step(1.0/60.0, 6, 2);
}

Vector2 Level::getGolfBallPosition() {
    return Vector2(golfBall->GetPosition().x, golfBall->GetPosition().y );
}
