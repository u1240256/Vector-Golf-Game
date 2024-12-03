/* Assignment 9: Educational App
 * CS 3505
 * formulaevaluator.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This header file declares utility functions for evaluating mathematical formulas
 * and handling numerical errors. It includes functions to evaluate a formula
 * represented as a QString and to round numbers within a specified error range.
 */

#ifndef FORMULAEVALUATOR_H
#define FORMULAEVALUATOR_H

#include <QString>

double evaluateFormula( const QString& formula );

bool roundIfErrorInRange( double& number, double errorBound );

#endif // FORMULAEVALUATOR_H
