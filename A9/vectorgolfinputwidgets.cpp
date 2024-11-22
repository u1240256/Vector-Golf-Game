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
