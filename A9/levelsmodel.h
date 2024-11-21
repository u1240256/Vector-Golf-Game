/* Assignment 9: Educational App
 * CS 3505
 * levelsmodel.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 */
#ifndef LEVELSMODEL_H
#define LEVELSMODEL_H

#include <QWidget>

class LevelsModel : public QWidget
{
    Q_OBJECT
public:
    explicit LevelsModel(QWidget *parent = nullptr);

public slots:
    void updateWorld( int levelIndex );
};

#endif // LEVELSMODEL_H
