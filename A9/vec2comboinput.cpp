#include "vec2comboinput.h"
#include "ui_vec2comboinput.h"

Vec2ComboInput::Vec2ComboInput(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Vec2ComboInput)
{
    ui->setupUi(this);
}

Vec2ComboInput::~Vec2ComboInput()
{
    delete ui;
}
