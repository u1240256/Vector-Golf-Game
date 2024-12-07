/* Assignment 9: Educational App
 * CS 3505
 * vector2.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This header file defines the `Vector2` class, which provides a shorthand
 * way to create a vector of size 2. It holds both of these values as floats
 * and are stored as x and y.
 */
#ifndef VECTOR2_H
#define VECTOR2_H

#include <QDebug>
#include <QVector2D>

#include "Box2D/Box2D.h"

class Vector2 {
    float values[ 2 ];

public:
    ///
    /// \brief Vector2  - The default constructor creates a zero-vector.
    ///
    Vector2();

    Vector2( float inputValues[2] );

    Vector2( float x, float y );

    Vector2( b2Vec2 inVec );

    ///
    /// \brief x - x-value of vector.
    /// \return - Float x-value.
    ///
    float& x();

    ///
    /// \brief y - y-value of vector.
    /// \return  - Float y-value.
    ///
    float& y();

    ///
    /// \brief magnitude - magnitude of vector.
    /// \return - Float value of magnitude.
    ///
    float magnitude();

    ///
    /// \brief operator [] - Get the value at the given index. (0 for x, 1 for y).
    /// \param index - Index to get value from.
    /// \return - Float value at index.
    ///
    float& operator[]( int index );

    ///
    /// \brief operator * - Multiply a vector with another Vector2.
    /// \param operand - Vector2 to multiply this vector with.
    /// \return - Float result of dot operation between two vectors.
    ///
    float operator*( Vector2 operand );

    ///
    /// \brief operator * - Multiply a vector with a given scalar
    /// \param scalar - Scalar to multiply this vector with
    /// \return Returns the product of the scalar and this vector
    ///
    Vector2 operator*( float scalar );

    ///
    /// \brief operator + - Adds this vector with another given Vector2
    /// \param operand - Vector2 to add to this one
    /// \return Returns the sum of the two
    ///
    Vector2 operator+( Vector2 operand );

    ///
    /// \brief asQVector - Returns this vector represented as a QVector.
    /// \return QVector representation of this vector.
    ///
    b2Vec2 asb2Vec2();

    ///
    /// \brief operator << - Output vector to QDebug.
    /// \param debug - QDebug to output to.
    /// \param matrix2x2 - Vector to output.
    /// \return - QDebug for sending information to some output.
    ///
    friend QDebug operator<<( QDebug debug, Vector2 vector2 );

};

#endif // VECTOR2_H
