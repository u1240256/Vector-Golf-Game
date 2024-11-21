#include "levelsmodel.h"

LevelsModel::LevelsModel(QWidget *parent)
    : QWidget{parent}
{}

void LevelsModel::updateWorld( int levelIndex ) {
    qDebug() << levelIndex;
}
