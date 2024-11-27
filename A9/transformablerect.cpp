#include "transformablerect.h"
#include "transformablesquare.h"
#include "GolfMath/Vector2.h"
#include "GolfMath/Matrix2x2.h"
#include <Box2D/Box2D.h>
#include <stdio.h>

#include "iostream"

TransformableRect::TransformableRect( Vector2 bottomLeftCorner, Vector2 topRightCorner, b2World* world )
    : initialBottomLeftCorner( bottomLeftCorner)
    , initialTopRightCorner( topRightCorner )
    , bottomLeftCorner( bottomLeftCorner )
    , topRightCorner( topRightCorner )
{
    float32 width = topRightCorner[ 0 ] - bottomLeftCorner[ 0 ];
    float32 height = topRightCorner[ 1 ] - bottomLeftCorner[ 1 ];

    if( abs( width - height ) < 0.001 ){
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
    float32 squareCenterX = bottomLeftCorner[ 0 ] + halfWidth;
    float32 squareCenterY = bottomLeftCorner[ 1 ] + halfWidth;
    createModule( squareCenterX, squareCenterY, width, world );
}

void TransformableRect::createVerticalRect( Vector2 bottomLeftCorner, Vector2 topRightCorner, b2World* world ){
    float32 width = topRightCorner[ 0 ] - bottomLeftCorner[ 0 ];
    std::cout << "Creating Vertical Rectangle with width: " << width;
    float32 halfWidth = width / 2;

    float32 rectCenterX = bottomLeftCorner[ 0 ] + halfWidth;
    float32 lastModuleY = topRightCorner[ 1 ] - halfWidth;
    float32 currentModuleY = bottomLeftCorner[ 1 ] + halfWidth;

    while( currentModuleY < lastModuleY ){
        createModule( rectCenterX, currentModuleY, width, world );
        currentModuleY += width;
    }

    // Last module may overlap the second to last module
    createModule( rectCenterX, lastModuleY, width, world );
}

void TransformableRect::createHorizontalRect( Vector2 bottomLeftCorner, Vector2 topRightCorner, b2World* world ){
    float32 height = topRightCorner[ 1 ] - bottomLeftCorner[ 1 ];
    std::cout << "Creating Horizontal Rectangle with height: " << height;
    float32 halfHeight = height / 2;

    float32 rectCenterY = bottomLeftCorner[ 1 ] + halfHeight;
    float32 lastModuleX = topRightCorner[ 0 ] - halfHeight;
    float32 currentModuleX = bottomLeftCorner[ 0 ] + halfHeight;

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

    bottomLeftCorner = transformation * initialBottomLeftCorner;
    topRightCorner = transformation * initialTopRightCorner;

    if(bottomLeftCorner.y() > topRightCorner.y()) {
        topRightCorner.y() = bottomLeftCorner.y();
    }

    if(bottomLeftCorner.x() > topRightCorner.x()) {
        topRightCorner.x() = bottomLeftCorner.x();
    }
}

QPair<Vector2, Vector2> TransformableRect::getPosition(){
    return QPair<Vector2, Vector2>( bottomLeftCorner, topRightCorner );
}

TransformableRect::~TransformableRect(){
    for( TransformableSquare* module : modules ){
        delete module;
    }
}
