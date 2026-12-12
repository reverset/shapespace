#include "playerHud.h"

#include "assetstore.h"
#include "combat/components.h"
#include "components.h"
#include "combat/events.h"
#include "../engine/shake.h"
#include "engine/anim.h"
#include "engine/screenspace.h"

namespace {
    // This all should be moved to some hud entity for consistency
    Universe::Shake heartShake{ .decayPerSecond = 2.0f };

    TextureResource* getBossComingIndicator() {
        static TextureResource* tex = AssetStore::getBossComingIndicator();
        return tex;
    }

    FontConfig& getBossIndicatorFontConfig() {
        static auto fontConfig = FontConfig(AssetStore::getJetbrainsMonoBoldItalic(), 32, 1, true);
        return fontConfig;
    }

    constexpr Duration bossIndicatorDuration = Duration::ofSeconds(3);

    std::string bossIndicatorText;
    Timestamp bossIndicatorTimestamp = Timestamp::longAgo();
}

namespace HUD {
    void bossIndicator(const std::string& text) {
        bossIndicatorText = text;
        bossIndicatorTimestamp = Timestamp::now();
    }

    bool isBossIndicatorOpen() {
        return !bossIndicatorTimestamp.hasElapsed(bossIndicatorDuration);
    }
}

namespace HUDSystems {
    static void renderBossIndicator() {
        if (!HUD::isBossIndicatorOpen()) return;
        const auto pos = VirtualScreenSpace::center() + Vec2(0, -100);

        const auto& fontConfig = getBossIndicatorFontConfig();
        const float textWidth = fontConfig.font->measure(bossIndicatorText.c_str(), fontConfig.fontSize, fontConfig.spacing).x;

        // const float bannerWidth = std::max(450.0f, textWidth + 180.0f);
        const float bannerWidth = VirtualScreenSpace::getWidth();
        constexpr float bannerHeight = 44.0f;

        const auto shader = AssetStore::getBossIndicatorShader();
        const bool hasShader = shader->isLoaded();
        if (hasShader) {
            shader->setField("time", static_cast<float>(bossIndicatorTimestamp.normalizedElapsed(bossIndicatorDuration) * bossIndicatorDuration.toSeconds<double>()));
            shader->setField("duration", bossIndicatorDuration.toSeconds<float>());
            shader->setField("size", Vec2(bannerWidth, bannerHeight));
            shader->setField("textWidth", textWidth);
            shader->begin();
        }

        const auto tex = *getBossComingIndicator()->getTexture();
        DrawTexturePro(tex,
            {0, 0, static_cast<float>(tex.width), static_cast<float>(tex.height)},
            {pos.x, pos.y, bannerWidth, bannerHeight},
            {bannerWidth * 0.5f, bannerHeight * 0.5f},
            0.0f,
            WHITE);

        if (hasShader) shader->end();

        const auto text = Anim::typewriter(bossIndicatorText, bossIndicatorTimestamp.normalizedElapsed(bossIndicatorDuration - Duration::ofSeconds(2)));
        getBossIndicatorFontConfig().render(text.c_str(), pos, WHITE);
    }

    void updateHealthOverlay(const entt::view<With<Player, const Components::Health>>& view) {
        const auto entity = view.front();
        if (entity == entt::null) return;

        auto [_, health] = view.get<Player, const Components::Health>(entity);

        constexpr float startAngle = -90.0f;
        const float endAngle = startAngle + health.getHealthPercentage() * 360.0f;

        const auto heart = AssetStore::getHeartTexture();
        const auto rtex = *AssetStore::getHeartOverlayTexture()->getRenderTexture();

        const Vec2 center = Vec2::fromInts(rtex.texture.width, rtex.texture.height) * 0.5f;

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
        auto [_, health] = view.get<Player, const Components::Health>(view.front());

        const Vec2 pos = VirtualScreenSpace::percentFromBL(Vec2(0.1f, 0.1f));

        heartShake.trauma = std::max(heartShake.trauma, health.getDeadPercentage());
        heartShake.update(Universe::getScaledDeltaTime());

        AssetStore::getPostProcessShader()->setField("hurt", GameUtil::clamp(heartShake.trauma, 0.0f, 1.0f));

        AssetStore::getHeartOverlayTexture()->renderEx(
            pos + heartShake.offset(6.0f),
            Vec2::zero(),
            0.0f,
            4.0f,
            WHITE,
            true,
            true);
    }

    static void drawBossBar(const entt::view<With<const HUD::BossBar, const Components::Health>>& view) {
        const Vec2 startPos = VirtualScreenSpace::percentFromTL(Vec2(0.1, 0.05));

        for (auto [_, boss, health] : view.each()) {
            const auto length = VirtualScreenSpace::percentFromTR(Vec2(0.2, 0)).x;

            DrawRectangleGradientH(
                startPos.xInt(), startPos.yInt(),
                static_cast<int>(length * health.getHealthPercentage()),
                20, BLACK, RED);

            boss.font.render(boss.name.c_str(), Vec2((startPos.x + length) / 2.0f, VirtualScreenSpace::percentFromTL(Vec2(0, 0.05)).y), WHITE);
        }
    }

    void registerAll() {
        Universe::prepaint
            .registerSystem<Player, Components::Health>(updateHealthOverlay);

        Universe::onRenderUi
            .registerSystem<Player, Components::Health>(drawHealth)
            .registerSystem<HUD::BossBar, Components::Health>(drawBossBar)
            .registerCallable(renderBossIndicator);

        Combat::DamageEvent::listen([](const auto event) {
            const auto req = event.result.request;
            if (!ECS::registry.all_of<Player>(req.target)) return;

            heartShake.add(0.8f);
            Universe::addCameraShake(1);
        }, true);
    }
}
