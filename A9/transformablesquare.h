/* Assignment 9: Educational App
 * CS 3505
 * transformablesquare.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This header file defines the `TransformableSquare` class, which represents
 * a square that can undergo matrix-based transformations, such as scaling,
 * rotation, and translation. The square is represented in a Box2D physics
 * world and includes functionality to create and update its physical properties.
 */

#ifndef TRANSFORMABLESQUARE_H
#define TRANSFORMABLESQUARE_H

#include "GolfMath/Vector2.h"
#include "GolfMath/Matrix2x2.h"
#include <Box2D/Box2D.h>
#include <stdio.h>

class TransformableSquare
{
public:
    TransformableSquare( Vector2 position, float32 width, b2World* world );
    void applyTransformation( Matrix2x2 transformation );

private:
    b2Body* squareBody;
    b2Fixture* squareFixture;
    Vector2 initialPosition;
    float32 initialWidth;
    void createSquareFixture( float32 scale = 1.0 );
};

#endif // TRANSFORMABLESQUARE_H
