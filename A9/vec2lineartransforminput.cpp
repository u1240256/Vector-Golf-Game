#include "vec2lineartransforminput.h"
#include "ui_vec2lineartransforminput.h"

Vec2LinearTransformInput::Vec2LinearTransformInput( QWidget* parent )
    : QWidget( parent )
    , ui( new Ui::Vec2LinearTransformInput )
{
    ui->setupUi( this );
    ui->preTransformedVector->setReadOnly( true );
    ui->transformedVector->setReadOnly( true );
}

Vec2LinearTransformInput::~Vec2LinearTransformInput()
{
    delete ui;
}
