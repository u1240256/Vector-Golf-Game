/* Assignment 9: Educational App
 * CS 3505
 * invalidexpressionexception.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This header file defines the `InvalidExpressionException` class, which
 * inherits from the standard `std::exception` class. It is used to represent
 * and handle errors related to invalid mathematical expressions. The class
 * includes a custom error message that can be retrieved using the `what` method.
 */


#ifndef INVALIDEXPRESSIONEXCEPTION_H
#define INVALIDEXPRESSIONEXCEPTION_H

#include <exception>
#include <string>

class InvalidExpressionException : public std::exception
{
    std::string message;
public:
    ///
    /// \brief InvalidExpressionException - Creates an InvalidExpressionException that
    ///        can be thrown
    /// \param message - The message associated with this exception
    ///
    InvalidExpressionException( std::string message );

    ///
    /// \return a c-string containing the message associated with this exception
    ///
    virtual const char* what() const noexcept;
};

#endif // INVALIDEXPRESSIONEXCEPTION_H
