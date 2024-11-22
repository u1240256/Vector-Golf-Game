#include "transformablesquare.h"

#include "GolfMath/Vector2.h"
#include "GolfMath/Matrix2x2.h"
#include <Box2D/Box2D.h>
#include <stdio.h>

TransformableSquare::TransformableSquare( Vector2 position, float32 width, b2World* world ) {
    // Create Square Body
    b2BodyDef squareBodyDef;
    squareBodyDef.position.Set( position[0], position[1] );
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
    b2Vec2 position = squareBody->GetPosition();

    Vector2 positionVector( position.x, position.y );
    Vector2 transformedPositionVector = transformation * positionVector;

    b2Vec2 transformedPosition = { transformedPositionVector[0],
                                   transformedPositionVector[1] };
    squareBody->SetTransform( transformedPosition, 0.0f );
}


