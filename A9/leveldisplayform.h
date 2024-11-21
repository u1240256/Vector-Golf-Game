#ifndef LEVELDISPLAYFORM_H
#define LEVELDISPLAYFORM_H

#include <QWidget>
#include <QTimer>

namespace Ui {
class LevelDisplayForm;
}

class LevelDisplayForm : public QWidget
{
    Q_OBJECT

public:
    explicit LevelDisplayForm(QWidget *parent = nullptr);
    ~LevelDisplayForm();

signals:
    void updateWorld( int levelIndex );

private:
    Ui::LevelDisplayForm *ui;
    QTimer timer;
};

#endif // LEVELDISPLAYFORM_H
