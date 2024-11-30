#ifndef LEVELJSONCONVERTER_H
#define LEVELJSONCONVERTER_H

#include <QString>
#include "level.h"

class LevelJSONConverter
{
public:
    LevelJSONConverter();

    static void convertLevelToJSON( Level* level, QString fileName, QString title, QString description );

    static Level* convertJSONToLevel( QString fileName );

    static TransformationMode convertTransformModeToEnum( QString stringOfEnum );

    static QString convertEnumeratedTransformModeToString( TransformationMode mode );
};

#endif // LEVELJSONCONVERTER_H
