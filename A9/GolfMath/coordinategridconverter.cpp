#include "coordinategridconverter.h"

CoordinateGridConverter::CoordinateGridConverter( int gridWidth, int gridHeight, int windowWidth, int windowheight, int windowMargin ) {
    int scaledWidth = ( gridWidth - windowMargin) / gridWidth;
    int scaledHeight = ( gridHeight - windowMargin) / gridHeight;
    windowOffset = windowMargin / 2;

    gridSize = (scaledHeight < scaledWidth) ? scaledHeight : scaledWidth;
}
