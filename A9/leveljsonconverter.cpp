#include "leveljsonconverter.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>

LevelJSONConverter::LevelJSONConverter() {}

Level* LevelJSONConverter::convertJSONToLevel( QString fileName ) {
    fileName = "./" + fileName;
    Level* levelToAdd = new Level();

    //Open JSON to read.
    QFile levelData( fileName );
    levelData.open(QIODevice::ReadOnly);
    QJsonDocument dataForLevel = QJsonDocument::fromJson( levelData.readAll() );
    QJsonObject jsonObject = dataForLevel.object();
    QJsonValue gravityX = jsonObject.value("GravityX");
    QJsonValue gravityY = jsonObject.value("GravityY");
    levelToAdd->setGravity(Vector2(gravityX.toDouble(), gravityY.toDouble()));

    return levelToAdd;
}

void LevelJSONConverter::convertLevelToJSON(Level* level, QString fileName, QString title, QString description ) {

}

