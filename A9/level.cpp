/* Assignment 9: Educational App
 * CS 3505
 * level.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 */
#include "level.h"

Level::Level() {
    gravity.x() = 0;
    gravity.y() = -9.8;
    wind.x() = 0;
    wind.y() = 0;

}

void Level::setGravity( Vector2& newGravity ) {
    gravity.x() = newGravity.x();
    gravity.y() = newGravity.y();
}

void Level::setWind( Vector2& newWind ) {
    wind.x() = newWind.x();
    wind.y() = newWind.y();
}
