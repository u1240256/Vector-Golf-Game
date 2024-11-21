#ifndef INVALIDEXPRESSIONEXCEPTION_H
#define INVALIDEXPRESSIONEXCEPTION_H

#include <exception>
#include <string>

class InvalidExpressionException : public std::exception
{
    std::string message;
public:
    InvalidExpressionException( std::string message );
    virtual const char* what() const noexcept;
};

#endif // INVALIDEXPRESSIONEXCEPTION_H
