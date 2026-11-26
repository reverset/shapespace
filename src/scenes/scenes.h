#ifndef SHAPESPACE_SCENES_H
#define SHAPESPACE_SCENES_H
#include "assetstore.h"

namespace SceneUtils {
    inline void resetPostProcessShader() {
        AssetStore::getPostProcessShader()->setField("hurt", 0.0f);
        AssetStore::getPostProcessShader()->setField("bloomThreshold", 0.6f);
        AssetStore::getPostProcessShader()->setField("bloomIntensity", 1.0f);
        AssetStore::getPostProcessShader()->setField("vignetteStrength", 0.4f);
        AssetStore::getPostProcessShader()->setField("aberrationStrength", 0.02f);
    }

    inline void resetWorld() {
        Universe::resetWorld();
        Universe::setTimeScale(1.0);
        Universe::getCamera()->target = Vec2::zero();
        resetPostProcessShader();
    }
}

namespace SceneSystems {
    void registerAll();
}


#endif //SHAPESPACE_SCENES_H
