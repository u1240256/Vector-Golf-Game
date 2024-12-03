/* Assignment 9: Educational App
 * CS 3505
 * transformablerect.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This source file defines the `TransformableRect` class, which represents a
 * rectangle that can undergo transformations such as scaling, rotation, and
 * translation. The class provides methods to retrieve the rectangle's
 * corners and apply matrix-based transformations.
 */

#include "transformablerect.h"
#include "transformablesquare.h"
#include "GolfMath/Vector2.h"
#include "GolfMath/Matrix2x2.h"
#include <Box2D/Box2D.h>
#include <stdio.h>

#include "iostream"

TransformableRect::TransformableRect( Vector2 bottomLeftCorner, Vector2 topRightCorner, b2World* world )
{
    float32 width = topRightCorner.x() - bottomLeftCorner.x();
    float32 height = topRightCorner.y() - bottomLeftCorner.y();

    Vector2 topLeftCorner( bottomLeftCorner.x(), bottomLeftCorner.y() + height );
    Vector2 bottomRightCorner( bottomLeftCorner.x() + width, bottomLeftCorner.y() );

    initialCorners = { topLeftCorner, topRightCorner, bottomRightCorner, bottomLeftCorner };
    currentCorners = QVector< Vector2 >( initialCorners );

    if( abs( width - height ) < 0.01 ){
        // If difference between width and height is negligable, make square
        createSquare( bottomLeftCorner, width, world );
    }
    else if ( width < height ){
        createVerticalRect( bottomLeftCorner, topRightCorner, world );
    }
    else {
        createHorizontalRect( bottomLeftCorner, topRightCorner, world );
    }
}

void TransformableRect::createSquare( Vector2 bottomLeftCorner, float32 width, b2World* world ){
    std::cout << "Creating Square with width: " << width;
    float32 halfWidth = width / 2;
    float32 squareCenterX = bottomLeftCorner.x() + halfWidth;
    float32 squareCenterY = bottomLeftCorner.y() + halfWidth;
    createModule( squareCenterX, squareCenterY, width, world );
}

void TransformableRect::createVerticalRect( Vector2 bottomLeftCorner, Vector2 topRightCorner, b2World* world ){
    float32 width = topRightCorner.x() - bottomLeftCorner.x();
    std::cout << "Creating Vertical Rectangle with width: " << width;
    float32 halfWidth = width / 2;

    float32 rectCenterX = bottomLeftCorner.x() + halfWidth;
    float32 lastModuleY = topRightCorner.y() - halfWidth;
    float32 currentModuleY = bottomLeftCorner.y() + halfWidth;

    while( currentModuleY < lastModuleY ){
        createModule( rectCenterX, currentModuleY, width, world );
        currentModuleY += width;
    }

    // Last module may overlap the second to last module
    createModule( rectCenterX, lastModuleY, width, world );
}

void TransformableRect::createHorizontalRect( Vector2 bottomLeftCorner, Vector2 topRightCorner, b2World* world ){
    float32 height = topRightCorner.y() - bottomLeftCorner.y();
    std::cout << "Creating Horizontal Rectangle with height: " << height;
    float32 halfHeight = height / 2;

    float32 rectCenterY = bottomLeftCorner.y() + halfHeight;
    float32 lastModuleX = topRightCorner.x() - halfHeight;
    float32 currentModuleX = bottomLeftCorner.x() + halfHeight;

    while( currentModuleX < lastModuleX ){
        createModule( currentModuleX, rectCenterY, height, world );
        currentModuleX += height;
    }

    // Last module may overlap the second to last module
    createModule( lastModuleX, rectCenterY, height, world );
}

void TransformableRect::createModule( float32 moduleCenterX, float32 moduleCenterY, float32 moduleWidth, b2World* world ){
    Vector2 moduleCenter( moduleCenterX, moduleCenterY );
    TransformableSquare* module = new TransformableSquare( moduleCenter, moduleWidth, world );
    modules.push_back( module );
}

void TransformableRect::applyTransformation( Matrix2x2 transformation ){
    for( TransformableSquare* module : modules ){
        module->applyTransformation( transformation );
    }

    for( int i = 0; i < 4; ++i ){
        currentCorners[ i ] = transformation * initialCorners[ i ];
    }
}

QVector< Vector2 > TransformableRect::getCorners(){
    return currentCorners;
}

QVector< Vector2 > TransformableRect::getInitialCorners() {
    return initialCorners;
}

TransformableRect::~TransformableRect(){
    for( TransformableSquare* module : modules ){
        delete module;
    }
}
