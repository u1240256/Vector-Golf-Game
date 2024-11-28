#include "leveljsonconverter.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

LevelJSONConverter::LevelJSONConverter() {}

Level* LevelJSONConverter::convertJSONToLevel( QString fileName ) {
    fileName = "./" + fileName;
    Level* levelToAdd = new Level();

    //Open JSON to read.
    QFile levelData( fileName );
    levelData.open(QIODevice::ReadOnly);
    QJsonDocument dataForLevel = QJsonDocument::fromJson( levelData.readAll() );
    QJsonObject jsonObject = dataForLevel.object();
    QJsonArray gravityArray = jsonObject["Gravity"].toArray();
    levelToAdd->setGravity(Vector2(gravityArray[0].toDouble(), gravityArray[1].toDouble()));

    return levelToAdd;
}

void LevelJSONConverter::convertLevelToJSON(Level* level, QString fileName, QString title, QString description ) {

}

