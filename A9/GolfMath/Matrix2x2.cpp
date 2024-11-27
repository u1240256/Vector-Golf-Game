#include "GolfMath/Matrix2x2.h"
#include "GolfMath/Vector2.h"

Matrix2x2::Matrix2x2() {
    rows[ 0 ] = Vector2( 1, 0 );
    rows[ 1 ] = Vector2( 0, 1 );
}

Matrix2x2::Matrix2x2( Vector2 inputRows[ 2 ] ) {
    rows[ 0 ] = inputRows[ 0 ];
    rows[ 1 ] = inputRows[ 1 ];
}

Matrix2x2::Matrix2x2( Vector2 rowOne, Vector2 rowTwo ) {
    rows[ 0 ] = rowOne;
    rows[ 1 ] = rowTwo;
}

Vector2& Matrix2x2::operator[]( int index ) {
    return rows[ index ];
}

Vector2 Matrix2x2::operator*( Vector2& operand ) {
    float xValue = rows[ 0 ] * operand;
    float yValue = rows[ 1 ] * operand;
    return Vector2( xValue, yValue );
}

Matrix2x2 Matrix2x2::operator*( Matrix2x2& operand ) {
    Matrix2x2 tranposedOperand = operand.transpose();

    Vector2 rowOne = *this * tranposedOperand[ 0 ];
    Vector2 rowTwo = *this * tranposedOperand[ 1 ];

    return Matrix2x2( rowOne, rowTwo ).transpose();
}

Matrix2x2 Matrix2x2::transpose() {
    Vector2 rowOne = Vector2( rows[ 0 ][ 0 ], rows[ 1 ][ 0 ] );
    Vector2 rowTwo = Vector2( rows[ 0 ][ 1 ], rows[ 1 ][ 1 ] );

    return Matrix2x2( rowOne, rowTwo );
}

float Matrix2x2::determinant() {
    return rows[ 0 ][ 0 ] * rows[ 1 ][ 1 ] - rows[ 0 ][ 1 ] * rows[ 1 ][ 0 ];
}

QDebug operator<<( QDebug debug, Matrix2x2& matrix2x2 ) {
    QDebugStateSaver saver( debug );
    debug.nospace() << '[' << matrix2x2[ 0 ] << ", " << matrix2x2[ 1 ] << ']';

    return debug;
}
