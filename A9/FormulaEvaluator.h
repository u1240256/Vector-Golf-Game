#ifndef FORMULAEVALUATOR_H
#define FORMULAEVALUATOR_H

#include <QString>

double evaluateFormula( const QString& formula );

bool roundIfErrorInRange( double& number, double errorBound );

#endif // FORMULAEVALUATOR_H
