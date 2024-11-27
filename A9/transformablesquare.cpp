#include "transformablesquare.h"

#include "GolfMath/Vector2.h"
#include "GolfMath/Matrix2x2.h"
#include <Box2D/Box2D.h>

TransformableSquare::TransformableSquare( Vector2 position, float32 width, b2World* world ) {
    // Create Square Body
    b2BodyDef squareBodyDef;
    this->position = position;

    squareBodyDef.position.Set( position.x(), position.y() );
    squareBody = world->CreateBody( &squareBodyDef );

    // Create Square Shape
    float32 halfWidth = width / 2;
    b2PolygonShape squareShape;
    squareShape.SetAsBox( halfWidth, halfWidth );

    // Attach Square Shape to Square Body
    b2FixtureDef fixtureDef;
    fixtureDef.shape = &squareShape;
    squareBody->CreateFixture( &fixtureDef );
}

void TransformableSquare::applyTransformation( Matrix2x2 transformation ){
    Vector2 transformedPositionVector = transformation * position;
    squareBody->SetTransform( transformedPositionVector.asb2Vec2(), 0.0f );
}


