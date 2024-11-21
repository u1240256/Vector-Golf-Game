#ifndef VECTOR2INPUT_H
#define VECTOR2INPUT_H

#include "GolfMath/Vector2.h"
#include <QWidget>
#include <QSpinBox>

namespace Ui {
class Vector2Input;
}

class Vector2Input : public QWidget
{
    Q_OBJECT

public:
    explicit Vector2Input( QWidget* parent = nullptr );
    ~Vector2Input();
    Vector2 getVector();

public slots:
    void setEntries( Vector2 vector2 );
    void setEntry1Formula( const QString& formula );
    void setEntry2Formula( const QString& formula );
    void setReadOnly( bool isReadOnly );

private:
    Ui::Vector2Input *ui;
};

#endif // VECTOR2INPUT_H
