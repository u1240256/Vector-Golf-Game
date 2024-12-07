/* Assignment 9: Educational App
 * CS 3505
 * infodialog.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This source file defines the `InfoDialog` class, which is a custom QDialog
 * used to display informational content, such as a title and description.
 * It provides methods for dynamically setting and updating the displayed
 * information.
 */

#include "infodialog.h"
#include "ui_infodialog.h"

InfoDialog::InfoDialog( QWidget* parent )
    : QDialog( parent )
    , ui( new Ui::InfoDialog )
{
    ui->setupUi( this );

    defaultPosition = QPoint( this->pos().x(), this->pos().y() );
    defaultSize = QSize( this->width(), this->height() );

    connect( ui->closeButton,
             &QPushButton::clicked,
             this,
             [ this ](){ hide(); } );
}

void InfoDialog::setTitle( QString title ){
    ui->titleLabel->setText( title );
}

void InfoDialog::setDescription( QString description ){
    ui->descriptionLabel->setText( description );
}

void InfoDialog::setDefaultPosition( int xPosition, int yPosition ){
    defaultPosition.setX( xPosition );
    defaultPosition.setY( yPosition );
}

void InfoDialog::setDefaultSize( int width, int height ){
    defaultSize.setWidth( width );
    defaultSize.setHeight( height );
}

void InfoDialog::moveToDefaultPosition(){
    move( defaultPosition );
}

void InfoDialog::scaleToDefaultSize(){
    resize( defaultSize );
}

void InfoDialog::returnToDefaultPositionAndSize(){
    moveToDefaultPosition();
    scaleToDefaultSize();
}

void InfoDialog::setTitleAndDescription( QString title, QString description ){
    setTitle( title );
    setDescription( description );
}

InfoDialog::~InfoDialog()
{
    delete ui;
}
