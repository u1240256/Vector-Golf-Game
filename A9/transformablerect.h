/* Assignment 9: Educational App
 * CS 3505
 * transformablerect.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This header file defines the `TransformableRect` class, which represents a
 * rectangle that can undergo transformations such as scaling, rotation, and
 * translation. The class provides methods to retrieve the rectangle's
 * corners and apply matrix-based transformations.
 */


#ifndef TRANSFORMABLERECT_H
#define TRANSFORMABLERECT_H

#include "transformablesquare.h"
#include "GolfMath/Vector2.h"
#include "GolfMath/Matrix2x2.h"
#include <Box2D/Box2D.h>
#include <stdio.h>

class TransformableRect
{
public:
    TransformableRect( Vector2 bottomLeftCorner, Vector2 topRightCorner, b2World* world );
    ~TransformableRect();
    void applyTransformation( Matrix2x2 transformation );
    QVector< Vector2 > getCorners();
    QVector< Vector2 > getInitialCorners();

private:
    QVector< Vector2 > initialCorners;
    QVector< Vector2 > currentCorners;
    QVector< TransformableSquare* > modules;
    void createSquare( Vector2 bottomLeftCorner, float32 width, b2World* world );
    void createVerticalRect( Vector2 bottomLeftCorner, Vector2 topRightCorner, b2World* world );
    void createHorizontalRect( Vector2 bottomLeftCorner, Vector2 topRightCorner, b2World* world );
    void createModule( float32 moduleCenterX, float32 moduleCenterY, float32 moduleWidth, b2World* world );
};

#endif // TRANSFORMABLERECT_H
