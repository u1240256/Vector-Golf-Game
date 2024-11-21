#include "invalidexpressionexception.h"
#include <string>

using std::string;

InvalidExpressionException::InvalidExpressionException( string message )
    : message( message ) {}

const char* InvalidExpressionException::what() const noexcept{
    return message.c_str();
}
