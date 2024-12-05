/* Assignment 9: Educational App
 * CS 3505
 * transformablesquare.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This source file defines the `TransformableSquare` class, which represents
 * a square that can undergo matrix-based transformations, such as scaling,
 * rotation, and translation. The square is represented in a Box2D physics
 * world and includes functionality to create and update its physical properties.
 */

#include "transformablesquare.h"

#include "GolfMath/Vector2.h"
#include "GolfMath/Matrix2x2.h"
#include <Box2D/Box2D.h>

TransformableSquare::TransformableSquare( Vector2 position, float32 width, b2World* world )
    : initialPosition( position )
    , initialWidth( width )
{
    // Create Square Body
    b2BodyDef squareBodyDef;

    squareBodyDef.position.Set( position.x(), position.y() );
    squareBody = world->CreateBody( &squareBodyDef );

    createSquareFixture();
}

void TransformableSquare::applyTransformation( Matrix2x2 transformation ){
    Vector2 transformedPositionVector = transformation * initialPosition;
    squareBody->SetTransform( transformedPositionVector.asb2Vec2(), 0.0f );

    // Scale Shape Fixture
    float determinant = abs( transformation.determinant() );
    if( determinant != 1 ){
        squareBody->DestroyFixture( squareFixture );
        createSquareFixture( determinant );
    }
}

void TransformableSquare::createSquareFixture( float32 scale ){
    // Create Square Shape
    float32 halfWidth = ( initialWidth * scale ) / 2;
    b2PolygonShape squareShape;
    squareShape.SetAsBox( halfWidth, halfWidth );

    // Attach Square Shape to Square Body
    b2FixtureDef fixtureDef;
    fixtureDef.shape = &squareShape;
    squareFixture = squareBody->CreateFixture( &fixtureDef );
}


