#include "vectorgolfinputwidgets.h"
#include "ui_vectorgolfinputwidgets.h"

VectorGolfInputWidgets::VectorGolfInputWidgets(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::VectorGolfInputWidgets)
{
    ui->setupUi(this);
}

VectorGolfInputWidgets::~VectorGolfInputWidgets()
{
    delete ui;
}

void VectorGolfInputWidgets::enableLinearComboSwingVector( Vector2 leftBaseVector, Vector2 rightBaseVector ){

}

void VectorGolfInputWidgets::enableBasicSwingVector( Vector2 initialEntries ){}

void VectorGolfInputWidgets::enableLinearTransformSwingVector( Vector2 vector, Matrix2x2 initialMatrixEntries ){}

void VectorGolfInputWidgets::enableGravityVector( bool isEditable, Vector2 initialEntries ){}

void VectorGolfInputWidgets::disableGravityVector(){}

void VectorGolfInputWidgets::setGravityVectorEditable( bool isEditable ){}

void VectorGolfInputWidgets::setGravityVectorEntries( Vector2 entries ){}

void VectorGolfInputWidgets::enableWindVector( bool isEditable, Vector2 entries ){}

void VectorGolfInputWidgets::disableWindVector(){}

void VectorGolfInputWidgets::setWindVectorEditable( bool isEditable ){}

void VectorGolfInputWidgets::setWindVectorEntries( Vector2 entries ){}

void VectorGolfInputWidgets::enableGlobalTransformMatrix( bool isEditable, Matrix2x2 initialEntries ){}

void VectorGolfInputWidgets::disableGlobalTransformMatrix(){}

void VectorGolfInputWidgets::setGlobalTransformMatrixEditable( bool isEditable ){}

void VectorGolfInputWidgets::setGlobalTransformMatrixEntries( Matrix2x2 entries ){}

Vector2 VectorGolfInputWidgets::getSwingVector(){}

Vector2 VectorGolfInputWidgets::getGravityVector(){}

Vector2 VectorGolfInputWidgets::getWindVector(){}

Matrix2x2 VectorGolfInputWidgets::getGlobalTransformMatrix(){}

bool VectorGolfInputWidgets::validateSwingVectorInput(){}

bool VectorGolfInputWidgets::validateGravityVectorInput(){}

bool VectorGolfInputWidgets::validateWindVectorInput(){}

bool VectorGolfInputWidgets::validateGlobalTransformMatrixInput(){}

bool VectorGolfInputWidgets::validateAllInputs(){}
