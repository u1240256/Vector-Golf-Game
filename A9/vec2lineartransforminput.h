#ifndef VEC2LINEARTRANSFORMINPUT_H
#define VEC2LINEARTRANSFORMINPUT_H

#include "abstractvectorinput.h"
#include <QWidget>

namespace Ui {
class Vec2LinearTransformInput;
}

class Vec2LinearTransformInput : public QWidget, public AbstractVectorInput
{
    Q_OBJECT

public:
    explicit Vec2LinearTransformInput( QWidget* parent = nullptr );
    ~Vec2LinearTransformInput();

private:
    Ui::Vec2LinearTransformInput* ui;
};

#endif // VEC2LINEARTRANSFORMINPUT_H
