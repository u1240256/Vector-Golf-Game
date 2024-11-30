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
#include "contactlistener.h"
#include "GolfMath/Matrix2x2.h"
#include "transformablerect.h"

Level::Level( Vector2 golfBallStartPos, Vector2 goalPos ) : world( b2Vec2( 0.0f, -9.8f ) ) {
    golfBallStartPosition = golfBallStartPos;
    flagPosition = goalPos;

    // Define the ground body.
    b2BodyDef groundBodyDef;
    groundBodyDef.position.Set(0.0f, 0.0f);

    // Call the body factory which allocates memory for the ground body
    // from a pool and creates the ground box shape (also from a pool).
    // The body is also added to the world.
    b2Body* groundBody = world.CreateBody(&groundBodyDef);

    // Define the ground box shape.
    b2PolygonShape groundBox;

    // The extents are the half-widths of the box.
    groundBox.SetAsBox(53.0f, 0.1f);

    // Add the ground fixture to the ground body.
    groundBody->CreateFixture(&groundBox, 0.0f);

    // Define the right barrier.
    b2BodyDef rightBarrierDef;
    rightBarrierDef.position.Set(52.0f, 0.0f);
    b2Body* rightBarrier = world.CreateBody(&rightBarrierDef);

    // Define the ground box shape.
    b2PolygonShape rightBox;

    // The extents are the half-widths of the box.
    rightBox.SetAsBox(0.1f, 50.0f);

    // Add the ground fixture to the ground body.
    rightBarrier->CreateFixture(&rightBox, 0.0f);

    // Define the right barrier.
    b2BodyDef leftBarrierDef;
    leftBarrierDef.position.Set(0.0f, 0.0f);
    b2Body* leftBarrier = world.CreateBody(&leftBarrierDef);

    // Define the ground box shape.
    b2PolygonShape leftBox;

    // The extents are the half-widths of the box.
    leftBox.SetAsBox(0.1f, 50.0f);

    // Add the ground fixture to the ground body.
    leftBarrier->CreateFixture(&rightBox, 0.0f);

    // Define the dynamic body. We set its position and call the body factory.
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position.Set(golfBallStartPosition.x(), golfBallStartPosition.y());

    golfBall = world.CreateBody(&bodyDef);

    // Define another box shape for our dynamic body.
    b2PolygonShape dynamicBox;
    dynamicBox.SetAsBox(0.5f, 0.5f);


    // Add the support box below the ball
    b2BodyDef supportBlockDef;
    supportBlockDef.type = b2_staticBody;
    supportBlockDef.position.Set(50.0f, 0.05f);
    b2Body* supportBlock = world.CreateBody(&supportBlockDef);

    b2PolygonShape supportBlockShape;
    supportBlockShape.SetAsBox(0.5f, 0.5f);

    b2FixtureDef supportFixtureDef;
    supportFixtureDef.shape = &supportBlockShape;
    supportBlock->CreateFixture(&supportFixtureDef);

    // Define the dynamic body fixture.
    b2FixtureDef fixtureDef;
    fixtureDef.shape = &dynamicBox;

    // Set the box density to be non-zero, so it will be dynamic.
    fixtureDef.density = 1.0f;

    // Override the default friction.
    fixtureDef.friction = 0.7f;
    fixtureDef.restitution = 0.3f;

    // Add the shape to the body.
    golfBall->CreateFixture(&fixtureDef);

    setGoal( goalPos );
    contactListener = new ContactListener(golfBall, goal);
    world.SetContactListener( contactListener );
}


void Level::updateWorld() {
    world.Step(1.0/60.0, 6, 2);

    // if (contactListener->checkLevelCompleted()) {
    //     golfBall->SetLinearVelocity(b2Vec2(0.0f, 0.0f));
    //     golfBall->SetAngularVelocity(0.0f);
    //     // Optionally, set the ball to be inactive:
    //     golfBall->SetType(b2_staticBody);
    // }

    if (contactListener->checkLevelCompleted() && !levelCompleted) {
        // Deactivate the ball to remove it from the simulation
        golfBall->SetActive(false);

        levelCompleted = true;
    }
}

Vector2 Level::getGoalPosition() {
    return Vector2(goal->GetPosition().x, goal->GetPosition().y);
}

Vector2 Level::getGolfBallPosition() {
    return Vector2(golfBall->GetPosition().x, golfBall->GetPosition().y );
}

void Level::setGoal(Vector2 goalLocation) {
    b2BodyDef goalDef;
    goalDef.type = b2_staticBody;
    goalDef.position.Set(goalLocation.x(), goalLocation.y());
    goal = world.CreateBody(&goalDef);

    b2PolygonShape goalShape;
    goalShape.SetAsBox(0.5f, 0.5f);

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &goalShape;
    goal->CreateFixture(&fixtureDef);

    b2BodyDef flagDef;
    flagDef.type = b2_staticBody;
    flagDef.position.Set(goalLocation.x(), goalLocation.y() + 1.5f);
    flag = world.CreateBody(&flagDef);

    b2PolygonShape flagShape;
    flagShape.SetAsBox(0.1f, 1.5f);

    b2FixtureDef flagFixtureDef;
    flagFixtureDef.shape = &flagShape;
    flagFixtureDef.density = 0.0f;

    flag->CreateFixture(&flagFixtureDef);
}

ContactListener& Level::getContactListener() {
    return *contactListener;
}

void Level::swingClub() {
    if ( golfBall->GetLinearVelocity().Length() == 0 ) {
        golfBall->SetLinearVelocity((swingVector + wind).asb2Vec2() + 0.1 * world.GetGravity());
    }
}

Vector2 Level::getGolfBallVelocity( bool& isPreview ) {
    if ( golfBall->GetLinearVelocity().Length() == 0 ) {
        isPreview = true;
        return swingVector;
    } else {
        isPreview = false;
        return Vector2(golfBall->GetLinearVelocity());
    }

}

QVector<QVector<Vector2>> Level::getObstacleCorners() {
    QVector<QVector<Vector2>> obstacleCornerPositions;
    for(TransformableRect* obstacle : obstacles ) {
        obstacleCornerPositions.push_back( obstacle->getCorners() );
    }

    return obstacleCornerPositions;
}

void Level::setGravity( Vector2 newGravity ) {
    world.SetGravity( newGravity.asb2Vec2() );
}

void Level::setWind( Vector2 newWind ) {
    this->wind = newWind;
}

void Level::setGlobalTransform( Matrix2x2 globalTransform ) {
    this->globalTransform = globalTransform;
    for(TransformableRect* obstacle : obstacles ) {
        obstacle->applyTransformation( globalTransform );
    }
}

void Level::setGolfBallVelocity( Vector2 golfBallVelocity ) {
    swingVector = golfBallVelocity;
}

Vector2 Level::getWindVelocity() {
    return wind;
}

void Level::resetGolfBallPosition() {
    golfBall->SetTransform( golfBallStartPosition.asb2Vec2(), 0 );
    golfBall->SetLinearVelocity( 0.1 * world.GetGravity() );
}

void Level::addObstacle( Vector2 bottomLeftPosition, Vector2 topRightPosition ) {
    TransformableRect* obstacle = new TransformableRect(bottomLeftPosition, topRightPosition, &world );
    obstacles.push_back( obstacle );
}

void Level::setGravityProperties( bool isVisible, bool isEditable ) {
    gravityWidget = WidgetSettings( isVisible, isEditable );
}

void Level::setWindProperties( bool isVisible, bool isEditable ) {
    windWidget = WidgetSettings( isVisible, isEditable );
}

void Level::setGlobalTransformProperties( bool isVisible, bool isEditable ) {
    globalTransformWidget = WidgetSettings( isVisible, isEditable );
}

Vector2 Level::getGravity() {
    return Vector2( world.GetGravity() );
}

Matrix2x2 Level::getGlobalTransformation() {
    return globalTransform;
}

WidgetSettings Level::getGravityProperties() {
    return gravityWidget;
}

WidgetSettings Level::getWindProperties() {
    return windWidget;
}

WidgetSettings Level::getGlobalTransformationProperties() {
    return globalTransformWidget;
}

TransformationMode Level::getTransformMode() {
    return transformMode;
}

void Level::setTransformMode( TransformationMode mode ) {
    transformMode = mode;
}

QVector<Vector2> Level::getInitialVectorEntries() {
    return initialVectorEntries;
}

void Level::setInitialVectorEntries( QVector<Vector2> entries ) {
    initialVectorEntries = entries;
}

QVector<QVector<Vector2>> Level::getInitialObstacleCorners() {
    QVector<QVector<Vector2>> initialObstacleCorners;
    for( TransformableRect* obstacle : obstacles ) {
        initialObstacleCorners.push_back( QVector<Vector2> { obstacle->getInitialCorners()[3], obstacle->getInitialCorners()[1] } );
    }
    return initialObstacleCorners;
}
void Level::setTransformEditable( bool editable ) {
    transformEditable = editable;
}

bool Level::getTransformEditable() {
    return transformEditable;
}

QString Level::getLevelTitle() {
    return levelTitle;
}

QString Level::getLevelDescription() {
    return levelDescription;
}

void Level::setLevelTitle( QString title ) {
    levelTitle = title;
}

void Level::setLevelDescription( QString description ) {
    levelDescription = description;
}
