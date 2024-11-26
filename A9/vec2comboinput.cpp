#include "GolfMath/Vector2.h"
#include "vec2comboinput.h"
#include "ui_vec2comboinput.h"

Vec2ComboInput::Vec2ComboInput(QWidget* parent)
    : QWidget( parent )
    , ui( new Ui::Vec2ComboInput )
{
    ui->setupUi( this );

    ui->playerVector->setReadOnly( true );
    ui->leftVector->setReadOnly( true );
    ui->rightVector->setReadOnly( true );

    connect( ui->leftMultiplierSpinBox,
             &QDoubleSpinBox::valueChanged,
             this,
             &Vec2ComboInput::updatePlayerVector );
    connect( ui->rightMultiplierSpinBox,
             &QDoubleSpinBox::valueChanged,
             this,
             &Vec2ComboInput::updatePlayerVector );
}

void Vec2ComboInput::setupVectors(Vector2 leftVector, Vector2 rightVector){
    ui->leftVector->setEntries( leftVector );
    ui->rightVector->setEntries( rightVector );

    vectorsHaveBeenSetup = true;
    updatePlayerVector();
}

Vector2 Vec2ComboInput::getVector(){
    return ui->playerVector->getVector();
}

void Vec2ComboInput::updatePlayerVector(){
    if( !vectorsHaveBeenSetup ){
        return;
    }

    Vector2 leftVector = ui->leftVector->getVector();
    Vector2 rightVector = ui->rightVector->getVector();
    double leftScalar = ui->leftMultiplierSpinBox->value();
    double rightScalar = ui->rightMultiplierSpinBox->value();

    Vector2 leftTerm = leftVector * leftScalar;
    Vector2 rightTerm = rightVector * rightScalar;
    Vector2 linearCombo = leftTerm + rightTerm;

    ui->playerVector->setEntries( linearCombo );
    emit vectorContentsChanged();
}

Vec2ComboInput::~Vec2ComboInput()
{
    delete ui;
}
