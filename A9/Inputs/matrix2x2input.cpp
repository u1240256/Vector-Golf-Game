/* Assignment 9: Educational App
 * CS 3505
 * matrix2x2input.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This source file defines the `Matrix2x2Input` class, which provides a user
 * interface for inputting and interacting with 2x2 matrices. It supports
 * functionalities like setting individual or complete matrix entries,
 * caching user inputs, and handling read-only states. The class emits signals
 * to notify changes in matrix inputs.
 */

#include "matrix2x2input.h"
#include "ui_matrix2x2input.h"
#include "GolfMath/Matrix2x2.h"
#include "GolfMath/Vector2.h"
#include "GolfMath/FormulaEvaluator.h"
#include "invalidexpressionexception.h"

#include <string>

Matrix2x2Input::Matrix2x2Input( QWidget* parent )
    : QWidget( parent )
    , ui( new Ui::Matrix2x2Input )
{
    ui->setupUi( this );

    detMagnitudeRange = Vector2( 0, -1 );

    entryInputs.at( 0 ).at( 0 ) = ui->entry11Input;
    entryInputs.at( 0 ).at( 1 ) = ui->entry12Input;
    entryInputs.at( 1 ).at( 0 ) = ui->entry21Input;
    entryInputs.at( 1 ).at( 1 ) = ui->entry22Input;

    entryChangedSinceCached.at( 0 ).fill( true );
    entryChangedSinceCached.at( 1 ).fill( true );
    cachedEntries.at( 0 ).fill( 0.0 );
    cachedEntries.at( 1 ).fill( 0.0 );

    for( int i = 0; i < 2; ++i ){
        for( int j = 0; j < 2; ++j ){
            connect( entryInputs.at( i ).at( j ),
                    &QLineEdit::editingFinished,
                    this,
                    [ this, i, j ](){
                        entryChangedSinceCached.at( i ).at( j ) = true;
                        emit entryInputEdited();
                    } );
        }
    }
}

Matrix2x2 Matrix2x2Input::getMatrix(){
    cacheEntries();
    double entry11 = cachedEntries.at( 0 ).at( 0 );
    double entry12 = cachedEntries.at( 0 ).at( 1 );
    double entry21 = cachedEntries.at( 1 ).at( 0 );
    double entry22 = cachedEntries.at( 1 ).at( 1 );

    Vector2 row1( entry11, entry12 );
    Vector2 row2( entry21, entry22 );

    Matrix2x2 matrix( row1, row2 );
    validateMatrix( matrix );

    return matrix;
}

void Matrix2x2Input::cacheEntries(){
    for( int i = 0; i < 2; ++i ){
        for( int j = 0; j < 2; ++j ){
            cacheEntry( i, j );
        }
    }
}

void Matrix2x2Input::cacheEntry( int row, int col ){
    if( entryChangedSinceCached.at( row ).at( col ) ){
        QString entryFormula = entryInputs.at( row ).at( col )->text();
        cacheEntry( row, col, evaluateFormula( entryFormula ) );
    }
}

void Matrix2x2Input::cacheEntry( int row, int col, double valueToCache ){
    cachedEntries.at( row ).at( col ) = valueToCache;
    entryChangedSinceCached.at( row ).at( col ) = false;
}

void Matrix2x2Input::setEntry( int row, int col, double entryValue ){
    entryInputs.at( row ).at( col )->setText( QString::number( entryValue ) );
    cacheEntry( row, col, entryValue );
}

void Matrix2x2Input::setEntries( Matrix2x2 entryValues ){
    for( int i = 0; i < 2; ++i ){
        for( int j = 0; j < 2; ++j ){
            setEntry( i, j, entryValues[ i ][ j ] );
        }
    }
}

void Matrix2x2Input::setEntryFormula( int row, int col, const QString& formula ){
    entryInputs.at( row ).at( col )->setText( formula );
    entryChangedSinceCached.at( row ).at( col ) = true;
}

void Matrix2x2Input::setReadOnly( bool isReadOnly ){
    for( auto entryInputRow : entryInputs ){
        for( QLineEdit* entryInput : entryInputRow ){
            entryInput->setReadOnly( isReadOnly );
        }
    }
}

void Matrix2x2Input::setValidDeterminantMagnitudeRange( Vector2 detMagnitudeRange ){
    this->detMagnitudeRange = detMagnitudeRange;
}

void Matrix2x2Input::validateMatrix( Matrix2x2 matrix ){
    float matrixDetMagnitude = abs( matrix.determinant() );
    bool maxDetMagnitudeIsSet = detMagnitudeRange[ 1 ] >= detMagnitudeRange[ 0 ];
    std::string errorMessage;

    if( matrixDetMagnitude < detMagnitudeRange[ 0 ] ){
        errorMessage += "Determinant magnitude must be greater than or equal to ";
        errorMessage += std::to_string( detMagnitudeRange[ 0 ] );
    }
    else if( maxDetMagnitudeIsSet && matrixDetMagnitude > detMagnitudeRange[ 1 ] ){
        std::string errorMessage = "Determinant magnitude must be smaller than or equal to ";
        errorMessage += std::to_string( detMagnitudeRange[ 1 ] );
    }

    if( !errorMessage.empty() ){
        errorMessage += "\nCurrent magnitude is " + std::to_string( matrixDetMagnitude );
        throw InvalidExpressionException( errorMessage );
    }
}

Matrix2x2Input::~Matrix2x2Input()
{
    delete ui;
}
