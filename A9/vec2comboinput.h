#ifndef VEC2COMBOINPUT_H
#define VEC2COMBOINPUT_H

#include <QWidget>

namespace Ui {
class Vec2ComboInput;
}

class Vec2ComboInput : public QWidget
{
    Q_OBJECT

public:
    explicit Vec2ComboInput(QWidget *parent = nullptr);
    ~Vec2ComboInput();

private:
    Ui::Vec2ComboInput *ui;
};

#endif // VEC2COMBOINPUT_H
