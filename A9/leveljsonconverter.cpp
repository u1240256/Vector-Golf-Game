/* Assignment 9: Educational App
 * CS 3505
 * leveljsonconverter.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/3/24
 * This source file defines the `LevelJSONConverter` class, which provides
 * static methods to serialize and deserialize `Level` objects to and from
 * JSON files. The class also includes helper methods to handle the conversion
 * of `TransformationMode` enums to and from QString for JSON storage.
 */
#include "leveljsonconverter.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDir>
#include <QApplication>

Level* LevelJSONConverter::convertJSONToLevel( QString fileName ) {
    //Open JSON to read.
    QDir projectDir( QCoreApplication::applicationDirPath() );
    for( int i = 0 ; i < 3 ; i++ ) {
        projectDir.cdUp();
    }
    QString fileDirectory = projectDir.filePath("Levels\\" + fileName);

    QFile levelData(fileDirectory);
    if (!levelData.exists()) {
        return nullptr;
    }

    levelData.open( QIODevice::ReadOnly );
    QJsonDocument dataForLevel = QJsonDocument::fromJson( levelData.readAll() );
    QJsonObject data = dataForLevel.object();

    //Set Ball and Goal Location
    QJsonArray golfBallPosition = data["ball"].toArray();
    QJsonArray goalPosition = data["flag"].toArray();
    Level* levelToAdd = new Level( Vector2( golfBallPosition[0].toDouble(), golfBallPosition[1].toDouble() ),
                                   Vector2( goalPosition[0].toDouble(), goalPosition[1].toDouble() ) );

    //Gravity
    QJsonObject gravity = data["gravity"].toObject();
    levelToAdd->setGravityProperties( gravity["viewable"].toBool(), gravity["editable"].toBool() );
    QJsonArray gravityValues = gravity["value"].toArray();
    levelToAdd->setGravity( Vector2( gravityValues[0].toDouble(), gravityValues[1].toDouble() ) );

    //Wind
    QJsonObject wind = data["wind"].toObject();
    levelToAdd->setWindProperties(wind["viewable"].toBool(), wind["editable"].toBool() );
    QJsonArray windValues = wind["value"].toArray();
    levelToAdd->setWind( Vector2( windValues[0].toDouble(), windValues[1].toDouble() ) );

    //Initial Vectors
    QJsonArray jsonOfInitialVectors = data["initialVectors"].toArray();
    QVector<Vector2> initialVectors;
    for( QJsonValueRef vector : jsonOfInitialVectors ) {
        initialVectors.push_back( Vector2( vector[0].toDouble(), vector[1].toDouble() ) );
    }
    levelToAdd->setInitialVectorEntries( initialVectors );

    //Obstacles
    QJsonArray jsonOfObstacles = data["obstacles"].toArray();

    for( QJsonValueRef obstacle : jsonOfObstacles ) {
         QJsonArray obstacleBottomLeftCorner = obstacle[0].toArray();
        QJsonArray obstacleTopRightCorner = obstacle[1].toArray();
        levelToAdd->addObstacle( Vector2( obstacleBottomLeftCorner[0].toDouble(), obstacleBottomLeftCorner[1].toDouble() ),
                                 Vector2( obstacleTopRightCorner[0].toDouble(), obstacleTopRightCorner[1].toDouble() ) );
    }

    //Title, Description, Par, and Tutorial
    levelToAdd->setLevelTitle( data["title"].toString() );
    levelToAdd->setLevelDescription( data["description"].toString() );
    levelToAdd->setLevelTutorial( data["tutorial"].toString() );
    levelToAdd->setLevelPar( data["par"].toInt() );

    //Min Max Determinants
    levelToAdd->setMinDet( data["minimumDeterminant"].toDouble() );
    levelToAdd->setMaxDet( data["maximumDeterminant"].toDouble() );

    //Obstacle Transform
    QJsonArray obstacleTransformArray = data["obstacleTransform"].toArray();
    levelToAdd->setGlobalTransform( Matrix2x2( Vector2(obstacleTransformArray[0].toDouble(), obstacleTransformArray[1].toDouble() )
                                             , Vector2(obstacleTransformArray[2].toDouble(), obstacleTransformArray[3].toDouble() ) ) );
    levelToAdd->recordInitialObstacleTransform( Matrix2x2( Vector2(obstacleTransformArray[0].toDouble(), obstacleTransformArray[1].toDouble() )
                                                         , Vector2(obstacleTransformArray[2].toDouble(), obstacleTransformArray[3].toDouble() ) ) );
    QJsonObject obstacleTransformProperties = data["obstacleTransformProperties"].toObject();
    levelToAdd->setGlobalTransformProperties( obstacleTransformProperties["viewable"].toBool(), obstacleTransformProperties["editable"].toBool() );

    //Input Mode
    levelToAdd->setTransformMode( LevelJSONConverter::convertTransformModeToEnum(data["swingMode"].toString()) );
    levelToAdd->setTransformEditable( data["swingEditable"].toBool() );

    return levelToAdd;
}

void LevelJSONConverter::convertLevelToJSON( Level* level, QString fileName ) {
    QDir projectDir( QCoreApplication::applicationDirPath() );
    for( int i = 0 ; i < 3 ; i++ ) {
        projectDir.cdUp();
    }
    QString fileDirectory = projectDir.filePath( "Levels\\" + fileName );

    //Create different JSON objects
    QJsonObject jsonLevelData;
    QJsonObject gravity;
    QJsonObject wind;
    QJsonObject obstacleTransformProperties;

    //Insert Editable Properties
    gravity.insert( "editable", level->getGravityProperties().isEditable() );
    wind.insert( "editable", level->getWindProperties().isEditable() );
    gravity.insert( "viewable", level->getGravityProperties().isVisible() );
    wind.insert( "viewable", level->getWindProperties().isVisible() );
    jsonLevelData.insert( "swingEditable", level->getTransformEditable() );
    jsonLevelData.insert( "swingMode", convertEnumeratedTransformModeToString( level->getTransformMode() ));
    obstacleTransformProperties.insert("editable", level->getGlobalTransformationProperties().isEditable() );
    obstacleTransformProperties.insert("viewable", level->getGlobalTransformationProperties().isVisible() );

    //Insert ball and flag positions
    jsonLevelData.insert( "ball", QJsonArray { level->getGolfBallPosition().x(), level->getGolfBallPosition().y() } );
    jsonLevelData.insert( "flag", QJsonArray { level->getGoalPosition().x(), level->getGoalPosition().y() } );

    //Insert gravity and wind vectors
    gravity.insert( "value", QJsonArray { level->getGravity().x(), level->getGravity().y() } );
    wind.insert( "value", QJsonArray { level->getWindVelocity().x(), level->getWindVelocity().y() } );

    //Set Initial Vectors
    QJsonArray initialVectors;
    for( Vector2 initialVector : level->getInitialVectorEntries() )
        initialVectors.append( QJsonArray{ initialVector.x(), initialVector.y() } );
    jsonLevelData.insert( "initialVectors", initialVectors );

    //Insert the obstacle corner positions
    QJsonArray obstaclePositions;
    for( QVector<Vector2> obstaclePosition : level->getInitialObstacleCorners() ) {
        obstaclePositions.append( QJsonArray{ QJsonArray{ obstaclePosition[0].x(), obstaclePosition[0].y() },
                                              QJsonArray{ obstaclePosition[1].x(), obstaclePosition[1].y() } } );
    }
    jsonLevelData.insert( "obstacles", obstaclePositions );

    //Title, Description, Par, and Tutorial
    jsonLevelData.insert( "title", level->getLevelTitle() );
    jsonLevelData.insert( "description", level->getLevelDescription() );
    jsonLevelData.insert( "tutorial", level->getLevelTutorial() );
    jsonLevelData.insert( "par", level->getLevelPar() );

    //Insert gravity and wind objects into the level
    jsonLevelData.insert( "gravity", gravity );
    jsonLevelData.insert( "wind", wind );

    //Insert min max determinants
    jsonLevelData.insert( "minimumDeterminant", level->getMinDet() );
    jsonLevelData.insert( "maximumDeterminant", level->getMaxDet() );

    //Insert obstacle transform matrix
    Matrix2x2 matrixToSave = level->getGlobalTransformation();
    jsonLevelData.insert( "obstacleTransform", QJsonArray{ matrixToSave[0].x()
                                                       , matrixToSave[0].y()
                                                       , matrixToSave[1].x()
                                                       , matrixToSave[1].y() } );
    jsonLevelData.insert( "obstacleTransformProperties", obstacleTransformProperties );

    //Turn that json object into a document and make a file.
    QJsonDocument documentForLevelData( jsonLevelData );
    QFile fileForLevelData( fileDirectory );

    //Write to that file with the JSON info.
    if( fileForLevelData.open( QIODevice::WriteOnly ) ) {
        QTextStream stream( &fileForLevelData );
        stream << documentForLevelData.toJson();
        fileForLevelData.close();
    }
}

TransformationMode LevelJSONConverter::convertTransformModeToEnum( QString stringOfEnum ) {
    if( stringOfEnum == "Basic" ) {
        return TransformationMode::Basic;
    } else if( stringOfEnum == "Combo" ) {
        return TransformationMode::Combo;
    } else {
        return TransformationMode::Transform;
    }
}

QString LevelJSONConverter::convertEnumeratedTransformModeToString( TransformationMode mode ) {
    if( mode == TransformationMode::Basic ) {
        return "Basic";
    } else if( mode == TransformationMode::Combo ) {
        return "Combo";
    } else {
        return "Transform";
    }
}

void LevelJSONConverter::saveLevelProgress( QVector<Level*> levels ) {
    QDir projectDir( QCoreApplication::applicationDirPath() );
    for( int i = 0 ; i < 3 ; i++ ) {
        projectDir.cdUp();
    }
    QString fileDirectory = projectDir.filePath( "Levels\\LevelProgress.json" );

    QJsonObject levelProgression;
    for( Level* level : levels ) {
        QJsonObject levelCompletionData;
        levelCompletionData.insert( "levelCompletion", level->getLevelCompleted() );
        levelCompletionData.insert( "bestScore", level->getBestScore() );
        levelProgression.insert( level->getLevelTitle(), levelCompletionData );
    }

    //Turn that json object into a document and make a file.
    QJsonDocument documentForLevelProgression( levelProgression );
    QFile fileForLevelProgression( fileDirectory );

    //Write to that file with the JSON info.
    if(fileForLevelProgression.open(QIODevice::WriteOnly)) {
        QTextStream stream( &fileForLevelProgression );
        stream << documentForLevelProgression.toJson();
        fileForLevelProgression.close();
    }
}

void LevelJSONConverter::loadLevelProgress( QVector<Level*> levels ) {
    QDir projectDir(QCoreApplication::applicationDirPath());
    for( int i = 0 ; i < 3 ; i++ ) {
        projectDir.cdUp();
    }
    QString fileDirectory = projectDir.filePath( "Levels\\LevelProgress.json" );
    QFile levelProgression( fileDirectory );

    if (!levelProgression.exists()) {
        return;
    }


    levelProgression.open( QIODevice::ReadOnly );
    QJsonDocument progressionForLevels = QJsonDocument::fromJson( levelProgression.readAll() );
    QJsonObject progressionData = progressionForLevels.object();
    for( Level* level : levels ) {
        QJsonObject progressionOfLevel = progressionData[level->getLevelTitle()].toObject();
        level->setLevelCompleted( progressionOfLevel["levelCompleted"].toBool() );
        level->setBestScore( progressionOfLevel["bestScore"].toInt() );
    }
}

