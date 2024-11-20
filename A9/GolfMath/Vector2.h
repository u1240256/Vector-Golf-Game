#ifndef VECTOR2_H
#define VECTOR2_H

class Vector2 {
    float values[2];

public:
    Vector2();
    Vector2(float inputValues[2]);
    Vector2(float x, float y);

    float& operator[](int index);

    float& operator*(Vector2& operand);

};

#endif // VECTOR2_H
