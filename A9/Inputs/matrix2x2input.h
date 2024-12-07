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
    ///
    /// \brief Matrix2x2Input - Creates a Matrix2x2Input widget
    /// \param parent - The parent widget of this widget
    ///
    explicit Matrix2x2Input( QWidget* parent = nullptr );

    ///
    /// frees allocated resources
    ~Matrix2x2Input();

    ///
    /// \return the matrix currently inputted by the user
    /// \throw an InvalidExpressionException if the user has
    ///        inputted an invalid formula or if the inputted
    ///        matrix has a determinant outside the valid range.
    Matrix2x2 getMatrix();

public slots:
    ///
    /// \brief setEntries - Set the entries of this matrix input
    /// \param entryValues - A Matrix2x2 object whose entries will
    ///        become the entries of this matrix input
    ///
    void setEntries( Matrix2x2 entryValues );

    ///
    /// \brief setEntry - Set an entry of this matrix input to a numerical value
    /// \param row - The row of the entry
    /// \param col - The column of the entry
    /// \param entryValue - The new value of the entry
    ///
    void setEntry( int row, int col, double entryValue );

    ///
    /// \brief setEntryFormula - Set an entry of this matrix input to a formula
    /// \param row - The row of the entry
    /// \param col - The column of the entry
    /// \param formula - The formula to store in the entry
    ///
    void setEntryFormula( int row, int col, const QString& formula );

    ///
    /// \brief setReadOnly - Sets whether this input can be edited by the user
    /// \param isReadOnly - if true, the user cannot edit this input. Otherwise,
    ///        the user can edit this input.
    ///
    void setReadOnly( bool isReadOnly );

    ///
    /// \brief setValidDeterminantMagnitudeRange - Set a maximum and minimum determinant
    ///        magnitude for this matrix input.
    /// \param detMagnitudeRange - A Vector2 object whose first entry is a minimum determinant
    ///        magnitude and whose second entry is a maximum determinant magnitude. If the maximum
    ///        determinant magnitude is less than the minimum determinant magnitude, no maximum
    ///        determinant magnitude will be enforced.
    ///
    void setValidDeterminantMagnitudeRange( Vector2 detMagnitudeRange );

signals:
    void entryInputEdited();

private:
    Ui::Matrix2x2Input *ui;
    Vector2 detMagnitudeRange;
    std::array<std::array<QLineEdit*, 2>, 2> entryInputs;
    std::array<std::array<bool, 2>, 2> entryChangedSinceCached;
    std::array<std::array<double, 2>, 2> cachedEntries;
    ///
    /// \brief cacheEntries - Evaluate currently inputted formulas and save their results
    ///
    void cacheEntries();

    ///
    /// \brief cacheEntry - Evaluate the formula currently inputted into an entry and save its result
    /// \param row - The row of the entry
    /// \param col - The column of the entry
    ///
    void cacheEntry( int row, int col );

    ///
    /// \brief cacheEntry - If the contents of an entry are known to be a numerical value and not a
    ///        formula, this can be used to more efficiently save the numerical value of the entry.
    /// \param row - The row of the entry
    /// \param col - The column of the entry
    /// \param valueToCache - The numerical value to save
    ///
    void cacheEntry( int row, int col, double valueToCache );

    ///
    /// \brief validateMatrix - A helper method that checks whether the determinant of the matrix currently
    ///        inputted is within the valid range.
    /// \param matrix - The matrix currently inputted
    /// \throw an InvalidExpressionException if the determinant of the matrix is not within the valid range
    ///
    void validateMatrix( Matrix2x2 matrix );
};

#endif // MATRIX2X2INPUT_H
