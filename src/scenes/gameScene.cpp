#include "gameScene.h"

#include "player.h"
#include "scenes.h"
#include "enemies/enemies.h"
#include "engine/standardcomponents.h"

namespace Scenes {
    void gameScene() {
        SceneUtils::resetWorld();

        PlayerSystems::make(Vec2::zero());

        StandardEntityPresets::makeBackground(AssetStore::getGalaxyBackgroundTexture(), 1.0f);

        Enemies::worm(Vec2(0, -200), 1);
    }
}
