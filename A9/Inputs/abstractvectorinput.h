/* Assignment 9: Educational App
 * CS 3505
 * abstractvectorinput.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 * This header file defines the `AbstractVectorInput` class. which serves as an
 * abstract base class for handling vector inputs in the application.
 */

#ifndef ABSTRACTVECTORINPUT_H
#define ABSTRACTVECTORINPUT_H

#include "GolfMath/Vector2.h"

class AbstractVectorInput
{
public:
    ///
    /// \brief Constructor for AbstractVectorInput class
    ///
    AbstractVectorInput();

    ///
    /// \brief getVector Pure virtual function to get a vector.
    /// \return A `Vector2` object representing the input vector.
    ///
    virtual Vector2 getVector() = 0;
};

#endif // ABSTRACTVECTORINPUT_H
