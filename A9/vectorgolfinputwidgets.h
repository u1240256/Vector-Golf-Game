#ifndef VECTORGOLFINPUTWIDGETS_H
#define VECTORGOLFINPUTWIDGETS_H

#include <QWidget>

namespace Ui {
class VectorGolfInputWidgets;
}

class VectorGolfInputWidgets : public QWidget
{
    Q_OBJECT

public:
    explicit VectorGolfInputWidgets(QWidget *parent = nullptr);
    ~VectorGolfInputWidgets();

private:
    Ui::VectorGolfInputWidgets *ui;
};

#endif // VECTORGOLFINPUTWIDGETS_H
