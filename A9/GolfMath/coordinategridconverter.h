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
    CoordinateGridConverter();
    CoordinateGridConverter( int gridWidth, int gridHeight, int windowWidth, int windowheight, int windowMargin );

    Vector2 getGridCoordinates( Vector2 worldCoordinates );
    Vector2 getGridSize( Vector2 worldSize );
};

#endif // COORDINATEGRIDCONVERTER_H
