#include "FormulaEvaluator.h"
#include "tinyexpr/tinyexpr.h"
#include "invalidexpressionexception.h"
#include <QString>
#include <string>
#include <iostream>

using std::string;

double evaluateFormula( const QString& formula ){
    string formulaString = formula.toStdString();

    int errorIndex = -1;
    double result = te_interp( formulaString.c_str(), &errorIndex );

    if( std::isnan(result) ){
        string errorMessage = "Invalid Expression: ";
        errorMessage += formulaString;
        throw InvalidExpressionException( errorMessage );
    }
    else {
        return result;
    }
}
