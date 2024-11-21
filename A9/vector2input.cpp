#include "vector2input.h"
#include "ui_vector2input.h"
#include "FormulaEvaluator.h"

Vector2Input::Vector2Input( QWidget* parent )
    : QWidget( parent )
    , ui( new Ui::Vector2Input )
{
    ui->setupUi( this );
}

Vector2 Vector2Input::getVector(){
    double entry1 = evaluateFormula( ui->entry1Input->text() );
    double entry2 = evaluateFormula( ui->entry2Input->text() );

    return Vector2( entry1, entry2 );
}

void Vector2Input::setEntry1Formula( const QString& formula ){
    ui->entry1Input->setText( formula );
}

void Vector2Input::setEntry2Formula( const QString& formula ){
    ui->entry2Input->setText( formula );
}

void Vector2Input::setEntries( Vector2 vector2 ){
    ui->entry1Input->setText( QString::number( vector2[ 0 ] ) );
    ui->entry2Input->setText( QString::number( vector2[ 1 ] ) );
}

void Vector2Input::setReadOnly( bool isReadOnly ){
    ui->entry1Input->setReadOnly( isReadOnly );
    ui->entry2Input->setReadOnly( isReadOnly );
}

Vector2Input::~Vector2Input()
{
    delete ui;
}
