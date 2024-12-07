/* Assignment 9: Educational App
 * CS 3505
 * transformablesquare.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This header file defines the `TransformableSquare` class, which represents
 * a square whose position and size can be transformed by a matrix. The square
 * is represented in a Box2D physics world and includes functionality to create
 * and update its physical properties.
 */

#ifndef TRANSFORMABLESQUARE_H
#define TRANSFORMABLESQUARE_H

#include "GolfMath/Vector2.h"
#include "GolfMath/Matrix2x2.h"
#include <Box2D/Box2D.h>
#include <stdio.h>

///
/// \brief The TransformableSquare class - Builds a square within a Box2d world whose
///        position and size can be transformed by a single matrix.
///
///
class TransformableSquare
{
public:
    ///
    /// \brief TransformableSquare - Builds a square within the provided Box2d world.
    /// \param position - The location of the center of the square
    /// \param width - The width of the square
    /// \param world - The Box2d world to build the square in
    ///
    TransformableSquare( Vector2 position, float32 width, b2World* world );

    ///
    /// \brief applyTransformation - Applies a transformation matrix to
    ///        this squares location and scales this square by the determinant
    ///        of the transformation matrix. Both the width and height of the
    ///        rectangle will always be scaled by the square root of the determinant
    ///        of the transformation matrix. Therefore, if the matrix scales the x and
    ///        y axes differently, this will not be accounted for when transforming this square.
    /// \param transformation - The transformation matrix to apply to this square
    ///
    void applyTransformation( Matrix2x2 transformation );

private:
    b2Body* squareBody;
    b2Fixture* squareFixture;
    Vector2 initialPosition;
    float32 initialWidth;
    ///
    /// \brief createSquareFixture - Create and attach a shape to this square's body
    /// \param scale - A factor to scale the shape by.
    ///
    void createSquareFixture( float32 scale = 1.0 );
};

#endif // TRANSFORMABLESQUARE_H
