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

void enableLinearComboSwingVector( Vector2 leftBaseVector, Vector2 rightBaseVector ){
}

void enableBasicSwingVector( Vector2 initialEntries ){}

void enableLinearTransformSwingVector( Vector2 vector, Matrix2x2 initialMatrixEntries ){}

void enableGravityVector( bool isEditable, Vector2 initialEntries ){}

void disableGravityVector(){}

void setGravityVectorEditable( bool isEditable ){}

void setGravityVectorEntries( Vector2 entries ){}

void enableWindVector( bool isEditable, Vector2 entries ){}

void disableWindVector(){}

void setWindVectorEditable( bool isEditable ){}

void setWindVectorEntries( Vector2 entries ){}

void enableGlobalTransformMatrix( bool isEditable, Matrix2x2 initialEntries ){}

void disableGlobalTransformMatrix(){}

void setGlobalTransformMatrixEditable( bool isEditable ){}

void setGlobalTransformMatrixEntries( Matrix2x2 entries ){}

Vector2 getSwingVector(){}

Vector2 getGravityVector(){}

Vector2 getWindVector(){}

Matrix2x2 getGlobalTransformMatrix(){}

bool validateSwingVectorInput(){}

bool validateGravityVectorInput(){}

bool validateWindVectorInput(){}

bool validateGlobalTransformMatrixInput(){}

bool validateAllInputs(){}
