#ifndef MATRIX2X2_H
#define MATRIX2X2_H

#include "Vector2.h"

class Matrix2x2
{
    Vector2 rows[ 2 ];

public:
    ///
    /// \brief Matrix2x2 - The default constructor creates the 2x2 identity  matrix.
    ///
    Matrix2x2();

    Matrix2x2( Vector2 inputRows[ 2 ] );

    Matrix2x2( Vector2 rowOne, Vector2 rowTwo );

    ///
    /// \brief operator [] - Get row of matrix at index.
    /// \param index - index of which row to get (0-indexed).
    /// \return - Vector2 representing row of matrix.
    ///
    Vector2& operator[]( int index );

    ///
    /// \brief operator * - Multiply a matrix with a Vector2.
    /// \param operand - Vector2 to multiply with matrix.
    /// \return - Vector2 representing transformed vector.
    ///
    Vector2 operator*( Vector2& operand );

    ///
    /// \brief operator * - Multiply a matrix with a matrix.
    /// \param operand - Matrix2x2 to multiply with matrix.
    /// \return - Matrix2x2 representing transformed matrix.
    ///
    Matrix2x2 operator*( Matrix2x2& operand );

    ///
    /// \brief determinant - Returns the determinant of the matrix.
    /// \return ad - bc
    ///
    float determinant();

    ///
    /// \brief operator << - Output matrix to QDebug.
    /// \param debug - QDebug to output to.
    /// \param matrix2x2 - Matrix to output.
    /// \return - QDebug for sending information to some output.
    ///
    friend QDebug operator<<( QDebug debug, Matrix2x2& matrix2x2 );

    ///
    /// \brief transpose - Swap the rows and columns of the matrix.
    /// \return - Matrix with swapped rows and columns.
    ///
    Matrix2x2 transpose();
};
#endif // MAINWINDOW_H
