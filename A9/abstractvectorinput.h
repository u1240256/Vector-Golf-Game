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
