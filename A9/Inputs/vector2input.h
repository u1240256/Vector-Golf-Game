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
    explicit Vector2Input( QWidget* parent = nullptr );
    ~Vector2Input();
    Vector2 getVector();

public slots:
    void setEntries( Vector2 entryValues );
    void setEntry( int entryIndex, double entryValue );
    void setEntryFormula( int entryIndex, const QString& formula );
    void setEntryFormulas( const QString& entry1Formula, const QString& entry2Formula );
    void setReadOnly( bool isReadOnly );

signals:
    void vectorContentsChanged();

private:
    Ui::Vector2Input *ui;
    std::array<QLineEdit*, 2> entryInputs;
    std::array<bool, 2> entryChangedSinceCached;
    std::array<double, 2> cachedEntries;
    void cacheEntries();
    void cacheEntry( int entryIndex, double valueToCache );
};

#endif // VECTOR2INPUT_H
