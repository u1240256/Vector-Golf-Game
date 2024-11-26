#include "coordinategridconverter.h"

CoordinateGridConverter::CoordinateGridConverter( int gridWidth, int gridHeight, int windowWidth, int windowHeight, int windowMargin ) {
    this->gridWidth = gridWidth;
    this->gridHeight = gridHeight;

    int scaledWidth = ( windowWidth - windowMargin) / gridWidth;
    int scaledHeight = ( windowHeight - windowMargin) / gridHeight;
    windowOffset = windowMargin / 2;

    gridSize = (scaledHeight < scaledWidth) ? scaledHeight : scaledWidth;
}

Vector2 CoordinateGridConverter::GetGridCoordinates( Vector2 worldCoordinates ) {
    return Vector2( worldCoordinates.x() * gridSize + windowOffset, ( gridHeight * gridSize ) - worldCoordinates.y() * gridSize + windowOffset );
}
