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
