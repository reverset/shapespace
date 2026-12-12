#include "gameScene.h"

#include "engine/ECS.h"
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
    }
}
