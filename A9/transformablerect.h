#ifndef TRANSFORMABLERECT_H
#define TRANSFORMABLERECT_H

#include "GolfMath/Vector2.h"
#include "GolfMath/Matrix2x2.h"
#include <Box2D/Box2D.h>
#include <stdio.h>

class TransformableRect
{
public:
    TransformableRect( Vector2 bottomLeftCorner, float32 width, float32 height );
};

#endif // TRANSFORMABLERECT_H
