/* Assignment 9: Educational App
 * CS 3505
 * vector2input.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This source file defines the `Vector2Input` class, which provides a user interface
 * for inputting and managing a 2D vector. The class extends `AbstractVectorInput` and
 * allows for setting, retrieving, and modifying vector entries, as well as handling
 * changes to the vector's contents. It includes functionality to cache vector values
 * and update the UI interactively.
 */


#include "vector2input.h"
#include "ui_vector2input.h"
#include "GolfMath/FormulaEvaluator.h"

Vector2Input::Vector2Input( QWidget* parent )
    : QWidget( parent )
    , ui( new Ui::Vector2Input )
{
    ui->setupUi( this );

    entryInputs.at( 0 ) = ui->entry1Input;
    entryInputs.at( 1 ) = ui->entry2Input;

    entryChangedSinceCached.fill( true );
    cachedEntries.fill( 0.0 );

    for( int i = 0; i < 2; ++i ){
        connect( entryInputs.at( i ),
                 &QLineEdit::editingFinished,
                 this,
                 [ this, i ](){
                    entryChangedSinceCached.at( i ) = true;
                    emit vectorContentsChanged();
                } );
    }
}

Vector2 Vector2Input::getVector(){
    cacheEntries();
    double entry1 = cachedEntries.at( 0 );
    double entry2 = cachedEntries.at( 1 );

    return Vector2( entry1, entry2 );
}

void Vector2Input::cacheEntries(){
    for( int i = 0; i < 2; ++i ){
        if( entryChangedSinceCached.at( i ) ){
            QString entryFormula = entryInputs.at( i )->text();
            cacheEntry( i, evaluateFormula( entryFormula ) );
        }
    }
}

void Vector2Input::cacheEntry( int entryIndex, double valueToCache ){
    cachedEntries.at( entryIndex ) = valueToCache;
    entryChangedSinceCached.at( entryIndex ) = false;
}

void Vector2Input::setEntry( int entryIndex, double entryValue ){
    entryInputs.at( entryIndex )->setText( QString::number( entryValue ) );
    cacheEntry( entryIndex, entryValue );
    emit vectorContentsChanged();
}

void Vector2Input::setEntries( Vector2 entryValues ){
    for( int i = 0; i < 2; ++i ){
        setEntry( i, entryValues[ i ] );
    }
}

void Vector2Input::setEntryFormula( int entryIndex, const QString& formula ){
    entryInputs.at( entryIndex )->setText( formula );
    entryChangedSinceCached.at( entryIndex ) = true;
    emit vectorContentsChanged();
}

void Vector2Input::setEntryFormulas( const QString& entry1Formula, const QString& entry2Formula ){
    setEntryFormula( 0, entry1Formula );
    setEntryFormula( 1, entry2Formula );
}

void Vector2Input::setReadOnly( bool isReadOnly ){
    for( QLineEdit* entryInput : entryInputs ){
        entryInput->setReadOnly( isReadOnly );
    }
}

Vector2Input::~Vector2Input()
{
    delete ui;
}
