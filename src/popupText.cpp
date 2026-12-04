#include "popupText.h"

#include "engine/standardcomponents.h"

namespace EntityDB {
    Entity popupText(const std::string& text, const FontConfig& config, const Vec2 position, const Color tint, const UtiltiyEntities::PopupStyle style) {
        constexpr auto lifetime = Duration::ofSeconds(2.0f);
        constexpr auto fadeoutOffset = Duration::ofSeconds(1.0);
        constexpr auto fadeout = Duration::ofSeconds(1.0);

        return Universe::makeEntity(
            NamedEntity("popuptext"),
            UtiltiyEntities::PopupText{text, config, style, tint},
            Transform2d(position),
            Transient(lifetime),
            FadeOverTime(fadeout, fadeoutOffset),
            RenderLayer(100)
        );
    }

}

namespace UtiltiyEntities {
    static void drawPopupText(const entt::view<With<const PopupText, const Transform2d, const Transient>>& view) {
        for (auto [entity, text, trans, transient] : view.each()) {
            const auto norm = text.spawnTime.normalizedElapsed(transient.duration);
            const auto fontSize = text.font.fontSize * (0.5 / (norm+0.1));

            text.font.render(text.text.c_str(), trans.position, text.tint, static_cast<float>(fontSize));
        }
    }

    void registerAll() {
        Universe::onUpdate
            .registerSystemNoView<FadeOverTime, PopupText>(StandardComponentSystems::fadeOverTime<PopupText>);

        Universe::onRender2d
            .registerSystem<const PopupText, const Transform2d, const Transient>(drawPopupText);
    }
}
