/* Assignment 9: Educational App
 * CS 3505
 * vec2comboinput.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This source file defines the `Vec2ComboInput` class, which allows users to
 * input and interact with two vectors, combining them into a single resultant
 * vector.
 */

#include "GolfMath/Vector2.h"
#include "vec2comboinput.h"
#include "ui_vec2comboinput.h"
#include "invalidexpressionexception.h"

Vec2ComboInput::Vec2ComboInput( QWidget* parent )
    : QWidget( parent )
    , ui( new Ui::Vec2ComboInput )
{
    ui->setupUi( this );

    ui->playerVector->setReadOnly( true );

    connect( ui->leftMultiplierSpinBox,
             &QDoubleSpinBox::valueChanged,
             this,
             &Vec2ComboInput::updatePlayerVector );
    connect( ui->rightMultiplierSpinBox,
             &QDoubleSpinBox::valueChanged,
             this,
             &Vec2ComboInput::updatePlayerVector );
    connect( ui->leftVector,
             &Vector2Input::vectorContentsChanged,
             this,
             &Vec2ComboInput::updatePlayerVector );
    connect( ui->rightVector,
            &Vector2Input::vectorContentsChanged,
            this,
            &Vec2ComboInput::updatePlayerVector );
}

void Vec2ComboInput::setVectors( Vector2 leftVector, Vector2 rightVector ){
    ui->leftVector->setEntries( leftVector );
    ui->rightVector->setEntries( rightVector );
}

Vector2 Vec2ComboInput::getVector(){
    throwExceptionIfEntriesInvalid();
    return ui->playerVector->getVector();
}

void Vec2ComboInput::updatePlayerVector(){
    Vector2 leftVector;
    Vector2 rightVector;

    try {
        leftVector = ui->leftVector->getVector();
        rightVector = ui->rightVector->getVector();
    }
    catch( InvalidExpressionException& ){
        ui->playerVector->setEntryFormulas( "", "" );
        return;
    }

    double leftScalar = ui->leftMultiplierSpinBox->value();
    double rightScalar = ui->rightMultiplierSpinBox->value();

    Vector2 leftTerm = leftVector * leftScalar;
    Vector2 rightTerm = rightVector * rightScalar;
    Vector2 linearCombo = leftTerm + rightTerm;

    ui->playerVector->setEntries( linearCombo );
    emit vectorContentsChanged();
}

void Vec2ComboInput::throwExceptionIfEntriesInvalid(){
    ui->leftVector->getVector();
    ui->rightVector->getVector();
}

Vec2ComboInput::~Vec2ComboInput()
{
    delete ui;
}
