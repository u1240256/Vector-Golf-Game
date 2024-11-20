#ifndef MATRIX2X2_H
#define MATRIX2X2_H

#include "Vector2.h"

class Matrix2x2
{
    Vector2 rows[2];

public:
    Matrix2x2();
    Matrix2x2(Vector2 inputRows[2]);
    Matrix2x2(Vector2 rowOne, Vector2 rowTwo);

    Vector2& operator[](int index);

    Vector2 operator*(Vector2& operand);
    Matrix2x2 operator*(Matrix2x2& operand);

    friend QDebug operator<<(QDebug debug, Matrix2x2& matrix2x2);

private:
    Matrix2x2 transpose();
};
#endif // MAINWINDOW_H
