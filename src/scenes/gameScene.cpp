#include "gameScene.h"

#include "player.h"
#include "powerups/powerups.h"
#include "scenes.h"
#include "combat/GameSpawner.h"
#include "engine/standardcomponents.h"

namespace Scenes {
    void gameScene() {
        SceneUtils::resetWorld();

        PlayerSystems::player(Vec2::zero());

        StandardEntityPresets::makeBackground(AssetStore::getGalaxyBackgroundTexture(), 1.0f);

        Combat::gameSpawner();

        EntityDB::spacestation(Vec2(-100, 0), Vec2(50, 0));

        // Enemies::worm(Vec2(0, -200), 1);
    }
}
