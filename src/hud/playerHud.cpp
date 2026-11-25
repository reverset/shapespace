#include "playerHud.h"

#include "combat/events.h"
#include "combat/shake.h"
#include "engine/screenspace.h"

namespace HUD {
}

namespace HUDSystems {
    namespace {
        Combat::Shake heartShake{ .decayPerSecond = 2.0f };
    }

    void updateHealthOverlay(const entt::view<With<Player, const Components::Health>>& view) {
        const auto entity = view.front();
        if (entity == entt::null) return;

        auto [health] = view.get<Player, const Components::Health>(entity);

        constexpr float startAngle = -90.0f;
        const float endAngle = startAngle + health.getHealthPercentage() * 360.0f;

        const auto heart = AssetStore::getHeartTexture();
        const auto rtex = *AssetStore::getHeartOverlayTexture()->getRenderTexture();

        const Vec2 center = Vec2(rtex.texture.width, rtex.texture.height) * 0.5f;

        BeginTextureMode(rtex);

        ClearBackground(BLANK);
        DrawTexture(*heart->getTexture(), 0, 0, GRAY);

        BeginBlendMode(BLEND_MULTIPLIED);

        const auto deadShift = static_cast<int>(health.getDeadPercentage() * 255);

        DrawCircleSector(
            center,
            center.magnitude() * 1.1f, // reach past the corners
            startAngle,
            endAngle,
            32,
            {.r = static_cast<unsigned char>(std::min(deadShift * 2, 255)), .g = static_cast<unsigned char>(std::max(255 - deadShift * 2, 0)), .b = 0, .a = 150}
        );

        EndBlendMode();

        EndTextureMode();
    }

    void drawHealth(const entt::view<With<Player, const Components::Health>>& view) {
        if (view.front() == entt::null) return;
        auto [health] = view.get<Player, const Components::Health>(view.front());

        const Vec2 pos = Universe::getVirtualScreenPosition(ScreenSpace::percentFromBL(Vec2(0.1f, 0.1f)));

        heartShake.trauma = std::max(heartShake.trauma, health.getDeadPercentage());
        heartShake.update(Universe::getScaledDeltaTime());

        AssetStore::getHeartOverlayTexture()->renderEx(
            pos + heartShake.offset(6.0f),
            Vec2::zero(),
            0.0f,
            4.0f,
            WHITE,
            true,
            true);
    }

    void registerAll() {
        Universe::prepaint
            .registerSystem<Player, Components::Health>(updateHealthOverlay);

        Universe::onRenderUi
            .registerSystem<Player, Components::Health>(drawHealth);

        Combat::DamageEvent::listen([](const auto event) {
            const auto req = event.result.request;
            if (!ECSLayer::registry.all_of<Player>(req.target)) return;

            heartShake.add(0.8f);
        });
    }
}
