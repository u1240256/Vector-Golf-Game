#ifndef DIRECTIONMAGNITUDEDISPLAY_H
#define DIRECTIONMAGNITUDEDISPLAY_H

#include <QDialog>

namespace Ui {
class directionmagnitudedisplay;
}

class directionmagnitudedisplay : public QDialog
{
    Q_OBJECT

public:
    explicit directionmagnitudedisplay(QWidget *parent = nullptr);
    ~directionmagnitudedisplay();

    void updateValues(float x, float y, float magnitude);

private:
    Ui::directionmagnitudedisplay *ui;
};

#endif // DIRECTIONMAGNITUDEDISPLAY_H
