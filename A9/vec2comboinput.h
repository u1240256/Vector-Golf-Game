#ifndef VEC2COMBOINPUT_H
#define VEC2COMBOINPUT_H

#include "GolfMath/Vector2.h"
#include "abstractvectorinput.h"
#include <QWidget>

namespace Ui {
class Vec2ComboInput;
}

class Vec2ComboInput : public QWidget, public AbstractVectorInput
{
    Q_OBJECT

public:
    explicit Vec2ComboInput( QWidget* parent = nullptr );
    ~Vec2ComboInput();
    Vector2 getVector();
    void setupVectors( Vector2 leftVector, Vector2 rightVector );

private slots:
    void updatePlayerVector();

signals:
    void vectorContentsChanged();

private:
    Ui::Vec2ComboInput *ui;
    bool vectorsHaveBeenSetup = false;

};

#endif // VEC2COMBOINPUT_H
