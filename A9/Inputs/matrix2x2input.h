/* Assignment 9: Educational App
 * CS 3505
 * matrix2x2input.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This header file defines the `Matrix2x2Input` class, which provides a user
 * interface for inputting and interacting with 2x2 matrices. It supports
 * functionalities like setting individual or complete matrix entries,
 * caching user inputs, and handling read-only states. The class emits signals
 * to notify changes in matrix inputs.
 */

#ifndef MATRIX2X2INPUT_H
#define MATRIX2X2INPUT_H

#include "GolfMath/Matrix2x2.h"
#include <QWidget>
#include <QLineEdit>

namespace Ui {
class Matrix2x2Input;
}

class Matrix2x2Input : public QWidget
{
    Q_OBJECT

public:
    explicit Matrix2x2Input( QWidget* parent = nullptr );
    ~Matrix2x2Input();
    Matrix2x2 getMatrix();

public slots:
    void setEntries( Matrix2x2 entryValues );
    void setEntry( int row, int col, double entryValue );
    void setEntryFormula( int row, int col, const QString& formula );
    void setReadOnly( bool isReadOnly );
    void setValidDeterminantMagnitudeRange( Vector2 detMagnitudeRange );

signals:
    void entryInputEdited();

private:
    Ui::Matrix2x2Input *ui;
    Vector2 detMagnitudeRange;
    std::array<std::array<QLineEdit*, 2>, 2> entryInputs;
    std::array<std::array<bool, 2>, 2> entryChangedSinceCached;
    std::array<std::array<double, 2>, 2> cachedEntries;
    void cacheEntries();
    void cacheEntry( int row, int col );
    void cacheEntry( int row, int col, double valueToCache );
    void validateMatrix( Matrix2x2 matrix );
};

#endif // MATRIX2X2INPUT_H
