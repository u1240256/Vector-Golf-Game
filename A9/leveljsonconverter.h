/* Assignment 9: Educational App
 * CS 3505
 * leveljsonconverter.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/3/24
 * This header file defines the `LevelJSONConverter` class, which provides
 * static methods to serialize and deserialize `Level` objects to and from
 * JSON files. The class also includes helper methods to handle the conversion
 * of `TransformationMode` enums to and from QString for JSON storage.
 */
#ifndef LEVELJSONCONVERTER_H
#define LEVELJSONCONVERTER_H

#include <QString>
#include "level.h"

class LevelJSONConverter
{
public:
    ///
    /// \brief convertLevelToJSON - Converts a Level object into a JSON file stored in this project's files
    /// \param level - Level to convert
    /// \param fileName - Name of the file to create for the level
    /// \param title - Title of the level
    /// \param description - Description of the level
    ///
    static void convertLevelToJSON( Level* level, QString fileName );

    ///
    /// \brief convertJSONToLevel - Converts a JSON file back into a Level and returns a pointer to that level
    /// \param fileName - Name of the file to load the level from
    /// \return
    ///
    static Level* convertJSONToLevel( QString fileName );

    ///
    /// \brief saveLevelProgress - Saves the progression of the levels
    /// \param levels - A QVector of the levels so we can save their completion and certain data
    /// \param fileName - Name of the file to save as
    ///
    static void saveLevelProgress( QVector<Level*> levels );

    ///
    /// \brief loadLevelProgress - Loads the progression of levels
    /// \param levels - The levels to update progress in
    /// \param fileName - Name of the file to load from
    ///
    static void loadLevelProgress( QVector<Level*> levels );

private:
    ///
    /// \brief convertTransformModeToEnum - Helper method to convert a QString to the respective Transform Mode enum
    /// \param stringOfEnum - String of enum to return
    /// \return
    ///
    static TransformationMode convertTransformModeToEnum( QString stringOfEnum );

    ///
    /// \brief convertEnumeratedTransformModeToString - Helper method; given an Transform Mode, it converts it back into a QString to store in the JSON
    /// \param mode - Mode to return string of
    /// \return
    ///
    static QString convertEnumeratedTransformModeToString( TransformationMode mode );
};

#endif // LEVELJSONCONVERTER_H
