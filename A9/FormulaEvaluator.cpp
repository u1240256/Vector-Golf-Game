/* Assignment 9: Educational App
 * CS 3505
 * formulaevaluator.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This source file declares utility functions for evaluating mathematical formulas
 * and handling numerical errors. It includes functions to evaluate a formula
 * represented as a QString and to round numbers within a specified error range.
 */

#include "FormulaEvaluator.h"
#include "tinyexpr/tinyexpr.h"
#include "invalidexpressionexception.h"
#include <QString>
#include <string>
#include <cmath>

using std::string;

double evaluateFormula( const QString& formula ){
    // if( formula.count( QChar( ' ' ) ) == formula.size() ){
    //     return 0.0;
    // }

    string formulaString = formula.toStdString();
    int errorIndex = -1;
    double result = te_interp( formulaString.c_str(), &errorIndex );

    if( /*std::isnan(result)*/ errorIndex > 0 ){
        string errorMessage = "Invalid Expression: \" ";
        errorMessage += formulaString + " \"";
        throw InvalidExpressionException( errorMessage );
    }
    else {
        roundIfErrorInRange( result, 0.0000001 );
        return result;
    }
}

bool roundIfErrorInRange( double& number, double errorBound ){
    double closestInt = round( number );
    double error = std::abs( closestInt - number );

    if(error < std::abs( errorBound ) ){
        number = closestInt;
        return true;
    }

    return false;
}
