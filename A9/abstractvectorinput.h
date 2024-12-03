/* Assignment 9: Educational App
 * CS 3505
 * level.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 * This header file defines the `AbstractVectorInput` class, which encapsulates the properties
 * and functionality of a golf simulation level. It includes settings for gravity,
 * wind, global transformations, and obstacles, as well as methods to manage and
 * simulate the environment.
 */

#ifndef ABSTRACTVECTORINPUT_H
#define ABSTRACTVECTORINPUT_H

#include "GolfMath/Vector2.h"

class AbstractVectorInput
{
public:
    AbstractVectorInput();
    virtual Vector2 getVector() = 0;
};

#endif // ABSTRACTVECTORINPUT_H
