#ifndef MATRIX2X2INPUT_H
#define MATRIX2X2INPUT_H

#include "GolfMath/Matrix2x2.h"
#include <QWidget>

namespace Ui {
class Matrix2x2Input;
}

class Matrix2x2Input : public QWidget
{
    Q_OBJECT

public:
    explicit Matrix2x2Input( QWidget* parent = nullptr );
    ~Matrix2x2Input();
    Matrix2x2 getMatrix();

public slots:
    void setEntries( Matrix2x2 matrix2x2 );
    void setEntry11Formula( const QString& formula );
    void setEntry21Formula( const QString& formula );
    void setEntry12Formula( const QString& formula );
    void setEntry22Formula( const QString& formula );
    void setReadOnly( bool isReadOnly );

private:
    Ui::Matrix2x2Input *ui;
};

#endif // MATRIX2X2INPUT_H
