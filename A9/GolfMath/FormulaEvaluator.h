/* Assignment 9: Educational App
 * CS 3505
 * formulaevaluator.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This header file declares utility functions for evaluating mathematical formulas
 * and handling numerical errors. It includes functions to evaluate a formula
 * represented as a QString and to round numbers within a specified error range.
 */

#ifndef FORMULAEVALUATOR_H
#define FORMULAEVALUATOR_H

#include <QString>

///
/// \brief evaluateFormula - Evaluates a formula contained within a string.
/// \param formula - The formula to evaluate
/// \return The decimal result of evaluating the formula
/// \throw InvalidExpressionException if the formula is invalid
///
double evaluateFormula( const QString& formula );

///
/// \brief roundIfErrorInRange - Rounds a decimal number to the nearest whole number
///        if the distance between both numbers is within a certain range
/// \param number - The number to round if close enough to a whole number. If rounded,
///        this variable will be modified to contain the rounded value.
/// \param errorBound - Specifies the maximum distance that can be present between the
///        provided number and its nearest whole number for rounding to occurr. The absolute
///        value of this number will be taken.
/// \return True if the provided number was rounded. Otherwise, false.
///
bool roundIfErrorInRange( double& number, double errorBound );

#endif // FORMULAEVALUATOR_H
