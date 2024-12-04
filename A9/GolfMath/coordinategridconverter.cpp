#include "coordinategridconverter.h"

CoordinateGridConverter::CoordinateGridConverter() :  CoordinateGridConverter( 1, 1, 1, 1, 1, 0, 0 ) {

}

CoordinateGridConverter::CoordinateGridConverter( int gridWidth, int gridHeight, int windowWidth, int windowHeight, int windowMargin, int offsetX, int offsetY ) {
    this->gridWidth = gridWidth;
    this->gridHeight = gridHeight;
    this->offsetX = offsetX;
    this->offsetY = offsetY;

    int scaledWidth = ( windowWidth - windowMargin) / gridWidth;
    int scaledHeight = ( windowHeight - windowMargin) / gridHeight;
    windowOffset = windowMargin / 2;

    gridSize = (scaledHeight < scaledWidth) ? scaledHeight : scaledWidth;
}

Vector2 CoordinateGridConverter::getGridCoordinates( Vector2 worldCoordinates ) {
    Vector2 gridScales = getGridSize( worldCoordinates + Vector2( offsetX, offsetY ) * -1 );
    return Vector2( gridScales.x() + windowOffset, ( gridHeight * gridSize ) - gridScales.y() + windowOffset );
}

Vector2 CoordinateGridConverter::getGridSize( Vector2 worldSize ) {
    return Vector2( worldSize.x() * gridSize, ( worldSize.y() * gridSize ) );
}
