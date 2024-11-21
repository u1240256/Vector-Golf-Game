/* Assignment 9: Educational App
 * CS 3505
 * level.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 */
#ifndef LEVEL_H
#define LEVEL_H

#include "GolfMath/Vector2.h"
class Level
{
    Vector2 gravity;
    Vector2 wind;
public:
    Level();
    void setGravity( Vector2& newGravity );
    void setWind( Vector2& newWind );
};

#endif // LEVEL_H
