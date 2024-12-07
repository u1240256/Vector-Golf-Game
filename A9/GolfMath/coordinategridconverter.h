/* Assignment 9: Educational App
 * CS 3505
 * coordinategridconverter.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This header file defines the `CoordinateGridConverter` class,
 * which takes coordinates of the window and world coordinates
 * of a Box2D world and converts between the two.
 */
#ifndef COORDINATEGRIDCONVERTER_H
#define COORDINATEGRIDCONVERTER_H

#include "GolfMath/Vector2.h"

class CoordinateGridConverter
{
    int gridSize;
    int windowOffset;
    int gridWidth;
    int gridHeight;
    int offsetX;
    int offsetY;

public:
    CoordinateGridConverter();
    CoordinateGridConverter( int gridWidth, int gridHeight, int windowWidth, int windowheight, int windowMargin, int offsetX, int offsetY );

    ///
    /// \brief getGridCoordinates - Gets the grid coordinates given the world coordinates
    /// \param worldCoordinates - World coordinates to convert
    /// \return Grid coordinates of the world coordinates given
    ///
    Vector2 getGridCoordinates( Vector2 worldCoordinates );

    ///
    /// \brief getGridSize - Gets the size of the grid given the world's size
    /// \param worldSize - Given this, converts it to the appropriate grid size
    /// \return Returns the expected grid size of the world
    ///
    Vector2 getGridSize( Vector2 worldSize );
};

#endif // COORDINATEGRIDCONVERTER_H
