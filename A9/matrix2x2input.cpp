#include "matrix2x2input.h"
#include "ui_matrix2x2input.h"
#include "GolfMath/Matrix2x2.h"
#include "GolfMath/Vector2.h"
#include "FormulaEvaluator.h"

Matrix2x2Input::Matrix2x2Input( QWidget* parent )
    : QWidget( parent )
    , ui( new Ui::Matrix2x2Input )
{
    ui->setupUi( this );
}

Matrix2x2 Matrix2x2Input::getMatrix(){
    double entry11 = evaluateFormula( ui->entry11Input->text() );
    double entry12 = evaluateFormula( ui->entry12Input->text() );
    double entry21 = evaluateFormula( ui->entry21Input->text() );
    double entry22 = evaluateFormula( ui->entry22Input->text() );

    Vector2 row1( entry11, entry12 );
    Vector2 row2( entry21, entry22 );

    return Matrix2x2( row1, row2 );
}

void Matrix2x2Input::setEntry11Formula( const QString& formula ){
    ui->entry11Input->setText( formula );
}

void Matrix2x2Input::setEntry12Formula( const QString& formula ){
    ui->entry12Input->setText( formula );
}

void Matrix2x2Input::setEntry21Formula( const QString& formula ){
    ui->entry21Input->setText( formula );
}

void Matrix2x2Input::setEntry22Formula( const QString& formula ){
    ui->entry22Input->setText( formula );
}

void Matrix2x2Input::setEntries( Matrix2x2 matrix2x2 ){
    ui->entry11Input->setText( QString::number( matrix2x2[ 0 ][ 0 ] ) );
    ui->entry12Input->setText( QString::number( matrix2x2[ 0 ][ 1 ] ) );
    ui->entry21Input->setText( QString::number( matrix2x2[ 1 ][ 0 ] ) );
    ui->entry22Input->setText( QString::number( matrix2x2[ 1 ][ 1 ] ) );
}

void Matrix2x2Input::setReadOnly( bool isReadOnly ){
    ui->entry11Input->setReadOnly( isReadOnly );
    ui->entry12Input->setReadOnly( isReadOnly );
    ui->entry21Input->setReadOnly( isReadOnly );
    ui->entry22Input->setReadOnly( isReadOnly );
}

Matrix2x2Input::~Matrix2x2Input()
{
    delete ui;
}
