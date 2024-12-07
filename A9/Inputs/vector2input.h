/* Assignment 9: Educational App
 * CS 3505
 * vector2input.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This header file defines the `Vector2Input` class, which provides a user interface
 * for inputting and managing a 2D vector. The class extends `AbstractVectorInput` and
 * allows for setting, retrieving, and modifying vector entries, as well as handling
 * changes to the vector's contents. It includes functionality to cache vector values
 * and update the UI interactively.
 */

#ifndef VECTOR2INPUT_H
#define VECTOR2INPUT_H

#include "GolfMath/Vector2.h"
#include "abstractvectorinput.h"
#include <QWidget>
#include <QSpinBox>
#include <array>

namespace Ui {
class Vector2Input;
}

class Vector2Input : public QWidget, public AbstractVectorInput
{
    Q_OBJECT

public:
    ///
    /// \brief Vector2Input - Creates a Vector2Input
    /// \param parent - A parent widget to this widget
    ///
    explicit Vector2Input( QWidget* parent = nullptr );

    ///
    /// frees allocated resources
    ~Vector2Input();

    ///
    /// \return the vector currently inputted
    ///
    Vector2 getVector();

public slots:
    ///
    /// \brief setEntries - Set the entries of this vector input to numerical values
    /// \param entryValues - A Vector2 object containing numerical values for the entries
    ///
    void setEntries( Vector2 entryValues );

    ///
    /// \brief setEntry - Set an entry of this vector input to a numerical value
    /// \param entryIndex - The index of the entry to set (0-indexed)
    /// \param entryValue - A numerical value to set the entry to
    ///
    void setEntry( int entryIndex, double entryValue );

    ///
    /// \brief setEntryFormula - Set an entry of this vector input to a formula
    /// \param entryIndex - The index of the entry to set (0-indexed)
    /// \param formula - A formula to set the entry to
    ///
    void setEntryFormula( int entryIndex, const QString& formula );

    ///
    /// \brief setEntryFormulas - Set the entries of this vector input to formulas
    /// \param entry1Formula - A formula to set the first entry to
    /// \param entry2Formula - A formula to set the second entry to
    ///
    void setEntryFormulas( const QString& entry1Formula, const QString& entry2Formula );

    ///
    /// \brief setReadOnly - Sets whether this input can be edited by the user
    /// \param isReadOnly - If true, this input cannot be edited by the user. Otherwise,
    ///        this input can be edited by the user.
    ///
    void setReadOnly( bool isReadOnly );

signals:
    void vectorContentsChanged();

private:
    Ui::Vector2Input *ui;
    std::array<QLineEdit*, 2> entryInputs;
    std::array<bool, 2> entryChangedSinceCached;
    std::array<double, 2> cachedEntries;
    ///
    /// \brief cacheEntries - Evaluate currently inputted formulas and save their results
    ///
    void cacheEntries();

    ///
    /// \brief cacheEntry - If the contents of an entry are known to be a numerical value and not a
    ///        formula, this can be used to more efficiently save the numerical value of the entry.
    /// \param entryIndex - The index of the entry whose value is being cached (0-indexed)
    /// \param valueToCache - The numerical value to cache
    ///
    void cacheEntry( int entryIndex, double valueToCache );
};

#endif // VECTOR2INPUT_H
