/* Assignment 9: Educational App
 * CS 3505
 * vec2lineartransforminput.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This source file defines the `Vec2LinearTransformInput` class, which allows
 * users to interact with a vector and apply a linear transformation to it using
 * a 2x2 matrix. The class extends `AbstractVectorInput` and provides methods
 * for setting and retrieving the pre-transformed vector and transformation
 * matrix entries, as well as handling user input updates and validations.
 */

#include "vec2lineartransforminput.h"
#include "ui_vec2lineartransforminput.h"
#include "invalidexpressionexception.h"

Vec2LinearTransformInput::Vec2LinearTransformInput( QWidget* parent )
    : QWidget( parent )
    , ui( new Ui::Vec2LinearTransformInput )
{
    ui->setupUi( this );
    ui->preTransformedVector->setReadOnly( true );
    ui->userVector->setReadOnly( true );

    connect( ui->matrixInput,
             &Matrix2x2Input::entryInputEdited,
             this,
             &Vec2LinearTransformInput::updateUserVector );
    connect( ui->userVector,
             &Vector2Input::vectorContentsChanged,
             this,
             [ this ](){ emit vectorContentsChanged(); });
}

Vector2 Vec2LinearTransformInput::getVector(){
    throwExceptionIfMatrixInvalid();
    return ui->userVector->getVector();
}

void Vec2LinearTransformInput::setPreTransformedVector( Vector2 preTransformedVector ){
    ui->preTransformedVector->setEntries( preTransformedVector );
    preTransformedVectorIsSet = true;
    updateUserVector();
}

void Vec2LinearTransformInput::setTransformationMatrixEntries( Matrix2x2 matrixEntries ){
    ui->matrixInput->setEntries( matrixEntries );
    updateUserVector();
}

void Vec2LinearTransformInput::updateUserVector(){
    if( !preTransformedVectorIsSet ){
        return;
    }

    Vector2 preTransformedVector = ui->preTransformedVector->getVector();
    Matrix2x2 transformation;

    try{
        transformation = ui->matrixInput->getMatrix();
    }
    catch( InvalidExpressionException& exception ){
        ui->userVector->setEntryFormula( 0, "" );
        ui->userVector->setEntryFormula( 1, "" );
        return;
    }

    ui->userVector->setEntries( transformation * preTransformedVector );
}

void Vec2LinearTransformInput::throwExceptionIfMatrixInvalid(){
    ui->matrixInput->getMatrix();
}

Vec2LinearTransformInput::~Vec2LinearTransformInput()
{
    delete ui;
}
