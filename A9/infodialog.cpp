#include "infodialog.h"
#include "ui_infodialog.h"

InfoDialog::InfoDialog( QWidget* parent )
    : QDialog( parent )
    , ui( new Ui::InfoDialog )
{
    ui->setupUi( this );
    connect( ui->closeButton,
             &QPushButton::clicked,
             this,
             [ this ](){ close(); } );
}

void InfoDialog::setTitle( QString title ){
    ui->titleLabel->setText( title );
}

void InfoDialog::setDescription( QString description ){
    ui->descriptionLabel->setText( description );
}

void InfoDialog::setTitleAndDescription( QString title, QString description ){
    setTitle( title );
    setDescription( description );
}

InfoDialog::~InfoDialog()
{
    delete ui;
}
