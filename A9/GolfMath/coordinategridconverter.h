#ifndef COORDINATEGRIDCONVERTER_H
#define COORDINATEGRIDCONVERTER_H

#include "GolfMath/Vector2.h"

class CoordinateGridConverter
{
    int gridSize;
    int windowOffset;
    int gridWidth;
    int gridHeight;

public:
    CoordinateGridConverter( int gridWidth, int gridHeight, int windowWidth, int windowheight, int windowMargin );

    Vector2 GetGridCoordinates( Vector2 worldCoordinates );
};

#endif // COORDINATEGRIDCONVERTER_H
