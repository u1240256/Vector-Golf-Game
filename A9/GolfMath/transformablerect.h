/* Assignment 9: Educational App
 * CS 3505
 * transformablerect.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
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

///
/// \brief The TransformableRect class - Builds an object within a Box2d world that
///        abstractly resembles a rectangle whose position, size, and rotation can
///        be transformed by a single matrix. When not rotated by an angle divisble by
///        90 degrees, the 'rectangle' is more closely resemblant to that of a staircase.
///
class TransformableRect
{
public:
    ///
    /// \brief TransformableRect - Builds a rectangle within the provided Box2d world.
    /// \param bottomLeftCorner - The location of the rectangle's bottom left corner
    ///        within the Box2d world.
    /// \param topRightCorner - The location of the rectangle's top right corner
    ///        within the Box2d world.
    /// \param world - The Box2d world to build the rectangle in.
    ///
    TransformableRect( Vector2 bottomLeftCorner, Vector2 topRightCorner, b2World* world );

    ///
    /// Frees allocated resources associated with this TransformableSquare
    ~TransformableRect();

    ///
    /// \brief applyTransformation - Applies a transformation matrix to this rectangle,
    ///        effectively rotating, translating, and scaling it. If rotated by a degree
    ///        not divisble by 90, this rectangle becomes more closely resemblant to that
    ///        of a staircase. Additionally, both the width and height of the rectangle will always
    ///        be scaled by the square root of the determinant of the transformation matrix. Therefore,
    ///        if the matrix scales the x and y axes differently, this will not be accounted for
    ///        when transforming the rectangle.
    /// \param transformation - The transformation matrix to apply
    ///
    void applyTransformation( Matrix2x2 transformation );

    ///
    /// \brief getCorners - Get all four corners of this rectangle
    /// \return A QVector containing four Vector2 objects that each
    ///         contain the coordinates of one corner. The only guarantee
    ///         on the ordering of the corners is that each adjacent corner
    ///         in the QVector will have an edge between them.
    ///
    QVector< Vector2 > getCorners();

    ///
    /// \brief getInitialCorners - Get the four initial corners that this
    ///        rectangle had when it was first created.
    /// \return A QVector containing four Vector2 objects that each
    ///         contain the coordinates of one corner. Corners within
    ///         the QVector are ordered as so: top left, top right,
    ///         bottom right, bottom left
    ///
    QVector< Vector2 > getInitialCorners();

private:
    QVector< Vector2 > initialCorners;
    QVector< Vector2 > currentCorners;
    QVector< TransformableSquare* > modules;
    ///
    /// \brief createSquare - Creates a square within a Box2d world
    /// \param bottomLeftCorner - The bottom left corner of the square
    /// \param width - The width of the square
    /// \param world - The Box2d world to build the square in
    ///
    void createSquare( Vector2 bottomLeftCorner, float32 width, b2World* world );

    ///
    /// \brief createVerticalRect - Creates a vertical 'rectangle' within a box2d world.
    ///        the rectangle will be comprised of multiple TransformableSquare modules.
    /// \param bottomLeftCorner - The bottom left corner of the square
    /// \param topRightCorner - The top right corner of the square
    /// \param world - The Box2d world to build the 'rectangle' in
    ///
    void createVerticalRect( Vector2 bottomLeftCorner, Vector2 topRightCorner, b2World* world );

    ///
    /// \brief createHorizontalRect - Creates a horizontal 'rectangle' within a box2d world.
    ///        the rectangle will be comprised of multiple TransformableSquare modules.
    /// \param bottomLeftCorner - The bottom left corner of the square
    /// \param topRightCorner - The top right corner of the square
    /// \param world - The Box2d world to build the 'rectangle' in
    ///
    void createHorizontalRect( Vector2 bottomLeftCorner, Vector2 topRightCorner, b2World* world );

    ///
    /// \brief createModule - Addes a TransformableSquare module to this TransformableRect
    /// \param moduleCenterX - The x-coordinate of the square module's center
    /// \param moduleCenterY - The y-coordinate of the square module's center
    /// \param moduleWidth - The width of the square module
    /// \param world - The world to build the square module in
    ///
    void createModule( float32 moduleCenterX, float32 moduleCenterY, float32 moduleWidth, b2World* world );
};

#endif // TRANSFORMABLERECT_H
