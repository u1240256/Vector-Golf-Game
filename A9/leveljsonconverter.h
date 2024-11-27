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
};

#endif // LEVELJSONCONVERTER_H
