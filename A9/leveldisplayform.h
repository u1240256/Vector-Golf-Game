#ifndef LEVELDISPLAYFORM_H
#define LEVELDISPLAYFORM_H

#include <QWidget>

namespace Ui {
class LevelDisplayForm;
}

class LevelDisplayForm : public QWidget
{
    Q_OBJECT

public:
    explicit LevelDisplayForm(QWidget *parent = nullptr);
    ~LevelDisplayForm();

private:
    Ui::LevelDisplayForm *ui;
};

#endif // LEVELDISPLAYFORM_H
