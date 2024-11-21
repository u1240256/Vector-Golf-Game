/* Assignment 9: Vectorious Golf
 * CS 3505
 * leveldisplay.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 */
#ifndef LEVELDISPLAY_H
#define LEVELDISPLAY_H

#include <QWidget>

namespace Ui {
class LevelDisplay;
}

class LevelDisplay : public QWidget
{
    Q_OBJECT

public:
    explicit LevelDisplay(QWidget *parent = nullptr);
    ~LevelDisplay();

private:
    Ui::LevelDisplay *ui;

};

#endif // LEVELDISPLAY_H
