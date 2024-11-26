#ifndef VEC2LINEARTRANSFORMINPUT_H
#define VEC2LINEARTRANSFORMINPUT_H

#include "GolfMath/Matrix2x2.h"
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
    Vector2 getVector();
    void setPreTransformedVector( Vector2 preTransformedVector );
    void setTransformationMatrixEntries( Matrix2x2 matrixEntries );

private slots:
    void updateUserVector();

signals:
    void vectorContentsChanged();

private:
    Ui::Vec2LinearTransformInput* ui;
    bool preTransformedVectorIsSet = false;
    void throwExceptionIfMatrixInvalid();
};

#endif // VEC2LINEARTRANSFORMINPUT_H
