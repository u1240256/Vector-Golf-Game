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
    QPair<Vector2, Vector2> getPosition();

private:
    Vector2 initialBottomLeftCorner;
    Vector2 initialTopRightCorner;
    Vector2 bottomLeftCorner;
    Vector2 topRightCorner;
    std::vector<TransformableSquare*> modules;
    void createSquare( Vector2 bottomLeftCorner, float32 width, b2World* world );
    void createVerticalRect( Vector2 bottomLeftCorner, Vector2 topRightCorner, b2World* world );
    void createHorizontalRect( Vector2 bottomLeftCorner, Vector2 topRightCorner, b2World* world );
    void createModule( float32 moduleCenterX, float32 moduleCenterY, float32 moduleWidth, b2World* world );
};

#endif // TRANSFORMABLERECT_H
