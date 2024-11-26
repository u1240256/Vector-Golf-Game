#include "GolfMath/Vector2.h"

#include <QDebug>
#include "Box2D/Box2D.h"

Vector2::Vector2() {
    values[ 0 ] = 0;
    values[ 1 ] = 0;
}

Vector2::Vector2( float inputValues[2] ) {
    values[ 0 ] = inputValues[ 0 ];
    values[ 1 ] = inputValues[ 1 ];
}

Vector2::Vector2( float x, float y ) {
    values[ 0 ] = x;
    values[ 1 ] = y;
}

Vector2::Vector2( b2Vec2 inVec ) {
    values[ 0 ] = inVec.x;
    values[ 1 ] = inVec.y;
}

float& Vector2::x() {
    return ( *this )[ 0 ];
}

float& Vector2::y() {
    return ( *this )[ 1 ];
}

float Vector2::magnitude() {
    return ( sqrt(values[ 0 ] * values[ 0 ] + values[ 1 ] * values[ 1 ]));
}

float& Vector2::operator[]( int index ) {
    return values[ index ];
}

float Vector2::operator*( Vector2& operand ) {
    return ( values[ 0 ] * operand[ 0 ] ) + ( values[ 1 ] * operand[ 1 ] );
}

b2Vec2 Vector2::asb2Vec2() {
    return b2Vec2(this->x(), this->y());
}

QDebug operator<<( QDebug debug, Vector2& vector2 ) {
    QDebugStateSaver saver( debug );
    debug.nospace() << '[' << vector2[ 0 ] << ", " << vector2[ 1 ] << ']';

    return debug;
}

Vector2 Vector2::operator*( float scalar ) {
    return Vector2( values[0] * scalar, values[1] * scalar);
}

Vector2 Vector2::operator+( Vector2& operand ) {
    return Vector2( values[0] + operand[0], values[1] + operand[1]);
}
