#include "vectoriousgolfconnections.h"
#include "levelsmodel.h"
#include "leveldisplayform.h"

void connectLevelsDisplayFormAndModel( LevelDisplayForm* levelDisplayForm, LevelsModel* levelsModel ) {
    QObject::connect(levelDisplayForm,
            &LevelDisplayForm::updateWorld,
            levelsModel,
            &LevelsModel::updateWorld);
}
