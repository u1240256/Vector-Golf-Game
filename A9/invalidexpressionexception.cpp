/* Assignment 9: Educational App
 * CS 3505
 * invalidexpressionexception.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This source file defines the `InvalidExpressionException` class, which
 * inherits from the standard `std::exception` class. It is used to represent
 * and handle errors related to invalid mathematical expressions. The class
 * includes a custom error message that can be retrieved using the `what` method.
 */

#include "invalidexpressionexception.h"
#include <string>

using std::string;

InvalidExpressionException::InvalidExpressionException( string message )
    : message( message ) {}

const char* InvalidExpressionException::what() const noexcept{
    return message.c_str();
}
