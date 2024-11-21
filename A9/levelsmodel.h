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
