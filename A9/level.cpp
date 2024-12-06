/* Assignment 9: Educational App
 * CS 3505
 * level.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 * This source file implements the `Level` class, which encapsulates
 * the properties and behaviors of a golf simulation level. It uses
 * Box2D for physics simulation and provides functionalities for
 * handling obstacles, transformations, and ball interactions.
 */
#include "level.h"
#include "contactlistener.h"
#include "GolfMath/Matrix2x2.h"
#include "transformablerect.h"


// Constructor for the `Level` class.
Level::Level( Vector2 golfBallStartPos, Vector2 goalPos ) : world( b2Vec2( 0.0f, -9.8f ) ) {
    golfBallStartPosition = golfBallStartPos;
    flagPosition = goalPos;

    // Define the ground body.
    b2BodyDef groundBodyDef;
    groundBodyDef.position.Set(0.0f, -20.0f);

    // Call the body factory which allocates memory for the ground body
    // from a pool and creates the ground box shape (also from a pool).
    // The body is also added to the world.
    b2Body* groundBody = world.CreateBody(&groundBodyDef);

    // Define the ground box shape.
    b2PolygonShape groundBox;

    // The extents are the half-widths of the box.
    groundBox.SetAsBox(60.0f, 0.1f);

    // Add the ground fixture to the ground body.
    groundBody->CreateFixture(&groundBox, 0.0f);

    // Define the ceiling body.
    b2BodyDef ceilingBodyDef;
    ceilingBodyDef.position.Set(0.0f, 20.5f);

    // Call the body factory which allocates memory for the ground body
    // from a pool and creates the ground box shape (also from a pool).
    // The body is also added to the world.
    b2Body* ceilingBody = world.CreateBody(&ceilingBodyDef);

    // Define the ground box shape.
    b2PolygonShape ceilingBox;

    // The extents are the half-widths of the box.
    ceilingBox.SetAsBox(60.0f, 0.1f);

    // Add the ground fixture to the ground body.
    ceilingBody->CreateFixture(&ceilingBox, 0.0f);

    // Define the right barrier.
    b2BodyDef rightBarrierDef;
    rightBarrierDef.position.Set(60.0f, 0.0f);
    b2Body* rightBarrier = world.CreateBody(&rightBarrierDef);

    // Define the ground box shape.
    b2PolygonShape rightBox;

    // The extents are the half-widths of the box.
    rightBox.SetAsBox(0.1f, 50.0f);

    // Add the ground fixture to the ground body.
    rightBarrier->CreateFixture(&rightBox, 0.0f);

    // Define the right barrier.
    b2BodyDef leftBarrierDef;
    leftBarrierDef.position.Set(-60.0f, 0.0f);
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
    // b2BodyDef supportBlockDef;
    // supportBlockDef.type = b2_staticBody;
    // supportBlockDef.position.Set(0.0f, -60.05f);
    // b2Body* supportBlock = world.CreateBody(&supportBlockDef);

    // b2PolygonShape supportBlockShape;
    // supportBlockShape.SetAsBox(0.5f, 0.5f);

    // b2FixtureDef supportFixtureDef;
    // supportFixtureDef.shape = &supportBlockShape;
    // supportBlock->CreateFixture(&supportFixtureDef);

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

// Updates the Box2D world.
void Level::updateWorld() {
    world.Step(1.0/60.0, 6, 2);

    if (contactListener->checkLevelCompleted()) {
        // Deactivate the ball to remove it from the simulation
        golfBall->SetActive(false);
    }
}

// Gets the position of the goal.
Vector2 Level::getGoalPosition() {
    return Vector2(goal->GetPosition().x, goal->GetPosition().y);
}

// Gets the position of the golf ball.
Vector2 Level::getGolfBallPosition() {
    return Vector2(golfBall->GetPosition().x, golfBall->GetPosition().y );
}

// Sets the goal position and creates the flag.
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

    // Flag setup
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

// Gets the contact listener for the level.
ContactListener& Level::getContactListener() {
    return *contactListener;
}

// Simulates a swing of the golf club.
bool Level::swingClub() {
    // Applies velocity to the golf ball based on the swing vector and environment forces.
    if ( golfBall->GetLinearVelocity().Length() == 0 ) {
        golfBall->SetLinearVelocity((swingVector + wind).asb2Vec2() + 0.1 * world.GetGravity());
        return true;
    }
    return false;
}

// Gets the golf ball's velocity.
Vector2 Level::getGolfBallVelocity( bool& isPreview ) {
    if ( golfBall->GetLinearVelocity().Length() == 0 ) {
        isPreview = true;
        return swingVector;
    } else {
        isPreview = false;
        return Vector2(golfBall->GetLinearVelocity());
    }

}

// Gets the corners of all obstacles in the level.
QVector<QVector<Vector2>> Level::getObstacleCorners() {
    QVector<QVector<Vector2>> obstacleCornerPositions;
    for(TransformableRect* obstacle : obstacles ) {
        obstacleCornerPositions.push_back( obstacle->getCorners() );
    }

    return obstacleCornerPositions;
}

// Sets the gravity vector.
void Level::setGravity( Vector2 newGravity ) {
    world.SetGravity( newGravity.asb2Vec2() );
}

// Sets the new wind vector.
void Level::setWind( Vector2 newWind ) {
    this->wind = newWind;
}

// Sets the global transform 2X2 matrix
void Level::setGlobalTransform( Matrix2x2 globalTransform ) {
    this->globalTransform = globalTransform;
    for(TransformableRect* obstacle : obstacles ) {
        obstacle->applyTransformation( globalTransform );
    }
}

// Sets the golf ball velocity vector.
void Level::setGolfBallVelocity( Vector2 golfBallVelocity ) {
    swingVector = golfBallVelocity;
}

// Sets the wind velocity vector.
Vector2 Level::getWindVelocity() {
    return wind;
}

// Resets the golf ball's position.
void Level::resetGolfBallPosition() {
    this->globalTransform = initialObstacleMatrix;
    for(TransformableRect* obstacle : obstacles ) {
        obstacle->applyTransformation( globalTransform );
    }
    golfBall->SetTransform( golfBallStartPosition.asb2Vec2(), 0 );
    contactListener->resetLevelCompleted();
    golfBall->SetActive( true );
    golfBall->SetLinearVelocity( 0.1 * world.GetGravity() );
}

// Adds a new obstacle to the level.
void Level::addObstacle( Vector2 bottomLeftPosition, Vector2 topRightPosition ) {
    TransformableRect* obstacle = new TransformableRect(bottomLeftPosition, topRightPosition, &world );
    obstacles.push_back( obstacle );
}

// Sets the visibility and editability of the gravity widget.
void Level::setGravityProperties( bool isVisible, bool isEditable ) {
    gravityWidget = WidgetSettings( isVisible, isEditable );
}

// Sets the visibility and editability of the wind widget.
void Level::setWindProperties( bool isVisible, bool isEditable ) {
    windWidget = WidgetSettings( isVisible, isEditable );
}

// Sets the visibility and editability of the global transformation widget.
void Level::setGlobalTransformProperties( bool isVisible, bool isEditable ) {
    globalTransformWidget = WidgetSettings( isVisible, isEditable );
}

// Gets the current gravity vector.
Vector2 Level::getGravity() {
    return Vector2( world.GetGravity() );
}

// Gets the global transformation matrix for the level.
Matrix2x2 Level::getGlobalTransformation() {
    return globalTransform;
}

// Gets the visibility and editability properties of the gravity widget.
WidgetSettings Level::getGravityProperties() {
    return gravityWidget;
}

// Gets the visibility and editability properties of the wind widget.
WidgetSettings Level::getWindProperties() {
    return windWidget;
}

// Gets the visibility and editability properties of the global transformation widget.
WidgetSettings Level::getGlobalTransformationProperties() {
    return globalTransformWidget;
}

// Gets the current transformation mode for the level.
TransformationMode Level::getTransformMode() {
    return transformMode;
}

// Sets the transformation mode for the level.
void Level::setTransformMode( TransformationMode mode ) {
    transformMode = mode;
}

// Gets the initial vector entries for the level.
QVector<Vector2> Level::getInitialVectorEntries() {
    return initialVectorEntries;
}

// Sets the initial vector entries for the level.
void Level::setInitialVectorEntries( QVector<Vector2> entries ) {
    initialVectorEntries = entries;
}

// Gets the initial corners of all obstacles in the level.
QVector<QVector<Vector2>> Level::getInitialObstacleCorners() {
    QVector<QVector<Vector2>> initialObstacleCorners;
    for( TransformableRect* obstacle : obstacles ) {
        initialObstacleCorners.push_back( QVector<Vector2> { obstacle->getInitialCorners()[3], obstacle->getInitialCorners()[1] } );
    }
    return initialObstacleCorners;
}

// Sets whether transformations are editable in the level.
void Level::setTransformEditable( bool editable ) {
    transformEditable = editable;
}

// Checks if transformations are editable in the level.
bool Level::getTransformEditable() {
    return transformEditable;
}

// Gets the title of the level.
QString Level::getLevelTitle() {
    return levelTitle;
}

// Gets the description of the level.
QString Level::getLevelDescription() {
    return levelDescription;
}

// Sets the title of the level.
void Level::setLevelTitle( QString title ) {
    levelTitle = title;
}

// Sets the description of the level.
void Level::setLevelDescription( QString description ) {
    levelDescription = description;
}

QString Level::getLevelTutorial() {
    return levelTutorial;
}

int Level::getLevelPar() {
    return levelPar;
}

int Level::getBestScore() {
    return bestScore;
}

double Level::getMinDet() {
    return minDet;
}

double Level::getMaxDet() {
    return maxDet;
}

void Level::setLevelTutorial( QString tutorial ) {
    levelTutorial = tutorial;
}

void Level::setLevelPar( int par ) {
    levelPar = par;
}

void Level::setBestScore( int score ) {
    bestScore = score;
}

bool Level::getLevelCompleted() {
    return levelCompleted;
}

void Level::setLevelCompleted( bool completed ) {
    levelCompleted = completed;
}

void Level::setMinDet( double det ) {
    minDet = det;
}

void Level::setMaxDet( double det ) {
    maxDet = det;
}

void Level::recordInitialObstacleTransform( Matrix2x2 initialObstacleTransform ){
    initialObstacleMatrix = initialObstacleTransform;
}

Matrix2x2 Level::getInitialObstacleTransform(){
    return initialObstacleMatrix;
}
