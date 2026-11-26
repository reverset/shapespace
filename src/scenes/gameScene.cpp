#include "gameScene.h"

#include "player.h"
#include "scenes.h"
#include "combat/GameSpawner.h"
#include "enemies/enemies.h"
#include "engine/standardcomponents.h"

namespace Scenes {
    void gameScene() {
        SceneUtils::resetWorld();

        PlayerSystems::player(Vec2::zero());

        StandardEntityPresets::makeBackground(AssetStore::getGalaxyBackgroundTexture(), 1.0f);

        Combat::gameSpawner();
        // Enemies::worm(Vec2(0, -200), 1);
    }
}
