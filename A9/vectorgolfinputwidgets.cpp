/* Assignment 9: Educational App
 * CS 3505
 * vectorgolfinputwidgets.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This source file defines the `VectorGolfInputWidgets` class, which provides
 * a flexible UI for managing vector and matrix inputs associated with gameplay
 * mechanics such as swing vectors, gravity, wind, and global transformations.
 * It supports different modes for vector input, including linear combination
 * and matrix transformations, and offers validation functionality for user inputs.
 * The class handles user interaction, signal emissions for input changes, and
 * input validation with error feedback.
 */

#include "vectorgolfinputwidgets.h"
#include "ui_vectorgolfinputwidgets.h"
#include "Inputs/abstractvectorinput.h"
#include "invalidexpressionexception.h"

VectorGolfInputWidgets::VectorGolfInputWidgets(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::VectorGolfInputWidgets)
{
    ui->setupUi(this);
    enableBasicSwingVector();
    enableGravityVector();
    enableWindVector();
    enableObstacleTransformMatrix();

    connect( ui->gravityVectorInput,
             &Vector2Input::vectorContentsChanged,
             this,
             &VectorGolfInputWidgets::notifyGravityVectorChanged );
    connect( ui->windVectorInput,
             &Vector2Input::vectorContentsChanged,
             this,
             &VectorGolfInputWidgets::notifyWindVectorChanged );
    connect( ui->obstacleTransformMatrixInput,
             &Matrix2x2Input::entryInputEdited,
             this,
             &VectorGolfInputWidgets::notifyObstacleTransformMatrixChanged );

    connect( ui->basicSwingVectorInput,
             &Vector2Input::vectorContentsChanged,
             this,
             [ this ](){ processSwingVectorChange( ui->basicSwingVectorInput ); } );
    connect( ui->linearComboSwingVectorInput,
             &Vec2ComboInput::vectorContentsChanged,
             this,
             [ this ](){ processSwingVectorChange( ui->linearComboSwingVectorInput ); } );
    connect( ui->linearTransformSwingVectorInput,
             &Vec2LinearTransformInput::vectorContentsChanged,
             this,
             [ this ](){ processSwingVectorChange( ui->linearTransformSwingVectorInput ); } );
}

VectorGolfInputWidgets::~VectorGolfInputWidgets()
{
    delete ui;
}

void VectorGolfInputWidgets::enableLinearComboSwingVector( Vector2 leftBaseVector, Vector2 rightBaseVector ){
    ui->basicSwingVectorInput->hide();
    ui->linearTransformSwingVectorInput->hide();
    ui->linearComboSwingVectorInput->show();

    ui->linearComboSwingVectorInput->setupVectors( leftBaseVector, rightBaseVector );
    activeSwingVectorInput = ui->linearComboSwingVectorInput;
}

void VectorGolfInputWidgets::enableBasicSwingVector( bool isEditable, Vector2 initialEntries ){
    ui->linearComboSwingVectorInput->hide();
    ui->linearTransformSwingVectorInput->hide();
    ui->basicSwingVectorInput->show();

    ui->basicSwingVectorInput->setEntries( initialEntries );
    ui->basicSwingVectorInput->setReadOnly( !isEditable );
    activeSwingVectorInput = ui->basicSwingVectorInput;
}

void VectorGolfInputWidgets::enableLinearTransformSwingVector( Vector2 vector, Matrix2x2 initialMatrixEntries ){
    ui->linearComboSwingVectorInput->hide();
    ui->basicSwingVectorInput->hide();
    ui->linearTransformSwingVectorInput->show();

    ui->linearTransformSwingVectorInput->setPreTransformedVector( vector );
    ui->linearTransformSwingVectorInput->setTransformationMatrixEntries( initialMatrixEntries );
    activeSwingVectorInput = ui->linearTransformSwingVectorInput;
}

void VectorGolfInputWidgets::enableGravityVector( bool isEditable, Vector2 initialEntries ){
    enableVectorInput( ui->gravityVectorInput, ui->gravityVectorLabel, isEditable, initialEntries );
}

void VectorGolfInputWidgets::disableGravityVector(){
   disableInput( ui->gravityVectorInput, ui->gravityVectorLabel );
}

void VectorGolfInputWidgets::setGravityVectorEditable( bool isEditable ){
    ui->gravityVectorInput->setReadOnly( !isEditable );
}

void VectorGolfInputWidgets::setGravityVectorEntries( Vector2 entries ){
    ui->gravityVectorInput->setEntries( entries );
}

void VectorGolfInputWidgets::enableWindVector( bool isEditable, Vector2 initialEntries ){
    enableVectorInput( ui->windVectorInput, ui->windVectorLabel, isEditable, initialEntries );
}

void VectorGolfInputWidgets::disableWindVector(){
    disableInput( ui->windVectorInput, ui->windVectorLabel );
}

void VectorGolfInputWidgets::setWindVectorEditable( bool isEditable ){
    ui->windVectorInput->setReadOnly( !isEditable );
}

void VectorGolfInputWidgets::setWindVectorEntries( Vector2 entries ){
    ui->windVectorInput->setEntries( entries );
}

void VectorGolfInputWidgets::enableObstacleTransformMatrix( bool isEditable, Matrix2x2 initialEntries, double minDetMagnitude, double maxDetMagnitude ){
    Vector2 detMagnitudeRange( minDetMagnitude, maxDetMagnitude );
    enableMatrixInput( ui->obstacleTransformMatrixInput, ui->obstacleTransformLabel, isEditable, initialEntries, detMagnitudeRange );
}

void VectorGolfInputWidgets::disableObstacleTransformMatrix(){
    disableInput( ui->obstacleTransformMatrixInput, ui->obstacleTransformLabel );
}

void VectorGolfInputWidgets::setObstacleTransformMatrixEditable( bool isEditable ){
    ui->obstacleTransformMatrixInput->setReadOnly( !isEditable );
}

void VectorGolfInputWidgets::setObstacleTransformMatrixEntries( Matrix2x2 entries ){
    ui->obstacleTransformMatrixInput->setEntries( entries );
}

void VectorGolfInputWidgets::enableVectorInput( Vector2Input* input, QLabel* inputLabel, bool isEditable, Vector2 initialEntries ){
    input->show();
    input->setReadOnly( !isEditable );
    input->setEntries( initialEntries );

    inputLabel->show();
}

void VectorGolfInputWidgets::enableMatrixInput( Matrix2x2Input* input, QLabel* inputLabel, bool isEditable,
                                                Matrix2x2 initialEntries, Vector2 validDetMagnitudeRange ){
    input->show();
    input->setReadOnly( !isEditable );
    input->setEntries( initialEntries );
    input->setValidDeterminantMagnitudeRange( validDetMagnitudeRange );

    inputLabel->show();
}

void VectorGolfInputWidgets::disableInput( QWidget* input, QLabel* inputLabel ){
    input->hide();
    inputLabel->hide();
}

Vector2 VectorGolfInputWidgets::getSwingVector(){
    return activeSwingVectorInput->getVector();
}

Vector2 VectorGolfInputWidgets::getGravityVector(){
    return ui->gravityVectorInput->getVector();
}

Vector2 VectorGolfInputWidgets::getWindVector(){
    return ui->windVectorInput->getVector();
}

Matrix2x2 VectorGolfInputWidgets::getObstacleTransformMatrix(){
    return ui->obstacleTransformMatrixInput->getMatrix();
}

bool VectorGolfInputWidgets::validateSwingVectorInput(){
    return validateVectorInput( activeSwingVectorInput );
}

bool VectorGolfInputWidgets::validateGravityVectorInput(){
    return validateVectorInput( ui->gravityVectorInput );
}

bool VectorGolfInputWidgets::validateWindVectorInput(){
    return validateVectorInput( ui->windVectorInput );
}

bool VectorGolfInputWidgets::validateObstacleTransformMatrixInput(){
    return validateMatrixInput( ui->obstacleTransformMatrixInput );
}

bool VectorGolfInputWidgets::validateAllInputs(){
    try{
        activeSwingVectorInput->getVector();
        ui->windVectorInput->getVector();
        ui->gravityVectorInput->getVector();
        ui->obstacleTransformMatrixInput->getMatrix();
    }
    catch( InvalidExpressionException& exception ){
        ui->errorMessageLabel->setText( exception.what() );
        return false;
    }

    ui->errorMessageLabel->clear();
    return true;
}

bool VectorGolfInputWidgets::validateVectorInput( AbstractVectorInput* vectorInput ){
    try{
        vectorInput->getVector();
    }
    catch( InvalidExpressionException& exception ){
        ui->errorMessageLabel->setText( exception.what() );
        return false;
    }

    return true;
}

bool VectorGolfInputWidgets::validateMatrixInput( Matrix2x2Input* matrixInput ){
    try{
        matrixInput->getMatrix();
    }
    catch( InvalidExpressionException& exception ){
        ui->errorMessageLabel->setText( exception.what() );
        return false;
    }

    return true;
}

void VectorGolfInputWidgets::processSwingVectorChange( AbstractVectorInput* changedSwingVector ){
    if( activeSwingVectorInput != changedSwingVector ){
        return;
    }

    try{
        emit swingVectorChanged( activeSwingVectorInput->getVector() );
    }
    catch( InvalidExpressionException& exception ){}
}

void VectorGolfInputWidgets::notifyGravityVectorChanged(){
    try{
        emit gravityVectorChanged( ui->gravityVectorInput->getVector() );
    }
    catch( InvalidExpressionException& exception ){}
}

void VectorGolfInputWidgets::notifyWindVectorChanged(){
    try{
        emit windVectorChanged( ui->windVectorInput->getVector() );
    }
    catch( InvalidExpressionException& exception ){}
}

void VectorGolfInputWidgets::notifyObstacleTransformMatrixChanged(){
    try{
        emit obstacleTransformMatrixChanged( ui->obstacleTransformMatrixInput->getMatrix() );
    }
    catch( InvalidExpressionException& exception ){}
}
