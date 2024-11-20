#ifndef VECTOR2_H
#define VECTOR2_H

#include <QDebug>

class Vector2 {
    float values[2];

public:
    Vector2();
    Vector2(float inputValues[2]);
    Vector2(float x, float y);

    float& operator[](int index);

    float operator*(Vector2& operand);

    friend QDebug operator<<(QDebug debug, Vector2& vector2);

};

#endif // VECTOR2_H
