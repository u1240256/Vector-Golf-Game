#ifndef DIRECTIONMAGNITUDEDISPLAY_H
#define DIRECTIONMAGNITUDEDISPLAY_H

#include <QDialog>

#include "GolfMath/Vector2.h"

namespace Ui {
class directionmagnitudedisplay;
}

class directionmagnitudedisplay : public QDialog
{
    Q_OBJECT

public:
    explicit directionmagnitudedisplay(QWidget *parent = nullptr);
    ~directionmagnitudedisplay();

    void updateValues(Vector2 velocity);

private:
    Ui::directionmagnitudedisplay *ui;
};

#endif // DIRECTIONMAGNITUDEDISPLAY_H
