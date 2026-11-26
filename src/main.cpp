
#include "assetstore.h"
#include "entities.h"
#include "engine/particles.h"
#include "engine/standardcomponents.h"
#include "engine/universe.h"
#include "player.h"
#include "popupText.h"
#include "combat/components.h"
#include "combat/resolve.h"
#include "combat/spawners.h"
#include "enemies/enemies.h"
#include "enemies/basicEnemy/BasicEnemy.h"
#include "hud/playerHud.h"
#include "inventory/inventory.h"
#include "powerups/powerups.h"
#include "scenes/gameScene.h"
#include "scenes/pauseMenu.h"
#include "scenes/scenes.h"

constexpr bool SHOW_HIT_OUTLINES = false;

static void setupBinds() {
    // Universe::getInputManager()->bindBoolean("left", {
    //     .keyboard = [] { return IsKeyDown(KEY_A); },
    // });
    // Universe::getInputManager()->bindBoolean("right", {
    //     .keyboard = [] { return IsKeyDown(KEY_D); },
    // });
    // Universe::getInputManager()->bindBoolean("up", {
    //     .keyboard = [] { return IsKeyDown(KEY_W); },
    // });
    // Universe::getInputManager()->bindBoolean("down", {
    //     .keyboard = [] { return IsKeyDown(KEY_S); },
    // });
    Universe::getInputManager()->bindVector2("move", {
        .keyboard = [] {
            return Universe::getVectorInput(KEY_A, KEY_D, KEY_W, KEY_S);
        },
    });
    Universe::getInputManager()->bindBoolean("inventory", {
        .keyboard = [] { return IsKeyPressed(KEY_TAB); },
    });

    Universe::getInputManager()->bindBoolean("dash", {
        .keyboard = [] { return IsKeyPressed(KEY_SPACE); },
    });

    Universe::getInputManager()->bindBoolean("pause", {
        .keyboard = [] { return IsKeyPressed(KEY_ESCAPE); },
    });
}

#ifndef NDEBUG
static void drawCombatBoxOutlines() {
    const auto drawOutline = [](const Geometry::LocalBox& box, const Vec2 position, const float thickness, const Color color) {
        const auto topLeft = position + box.offset;
        DrawRectangleLinesEx({.x = topLeft.x, .y = topLeft.y, .width = box.dimensions.x, .height = box.dimensions.y}, thickness, color);
    };

    const auto hurtboxes = ECSLayer::registry.view<const Components::HurtRegions, const Transform2d>();
    for (const auto [entity, hurtRegions, transform] : hurtboxes.each()) {
        for (const auto& region : hurtRegions.regions) {
            drawOutline(region.box, transform.position, 2.0f, SKYBLUE);
        }
    }

    const auto hitboxes = ECSLayer::registry.view<const Components::DamageSource, const Transform2d>();
    for (const auto [entity, damageSource, transform] : hitboxes.each()) {
        for (const auto& volume : damageSource.volumes) {
            drawOutline(volume, transform.position, 1.0f, ORANGE);
        }
    }
}
#endif

int main() {

    Universe::init(640, 360, "Shape Space", [&] {
        setupBinds();
        AssetStore::init();
        Universe::setPostProcessShader(AssetStore::getPostProcessShader());

        RenderingSystems::registerAll();
        StandardComponentSystems::registerAll();
        PlayerSystems::registerAll();
        CombatSystems::registerAll();
        UtiltiyEntities::registerAll();
        Particles::registerAll();
        HUDSystems::registerAll();
        SceneSystems::registerAll();
        PowerupSystems::registerAll();
        InventorySystems::registerAll();
        PauseMenuSystems::registerAll();

#ifndef NDEBUG
        if (SHOW_HIT_OUTLINES) Universe::onLateRender2d.registerCallable(drawCombatBoxOutlines);
#endif

        Enemies::registerAll();

        Universe::onUpdate
            .registerSystemNoView<Velocity, Transform2d>(StandardComponentSystems::applyVelocity);

        Scenes::gameScene();

        // PlayerSystems::make(Vec2::zero());

        // Enemies::basicEnemy(Vec2(200, 0), 100);
        // Enemies::eel(Vec2(100, 100), 100);

        // StandardEntityPresets::makeBackground(AssetStore::getGalaxyBackgroundTexture(), 1.0f);


        // Enemies::worm(Vec2(0, -200), 1);
        // Combat::standardSpawner(30);

    }, [] {});

    return 0;
}
