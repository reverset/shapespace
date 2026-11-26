#ifndef SHAPESPACE_PARTICLEPRESETS_H
#define SHAPESPACE_PARTICLEPRESETS_H

#include "engine/particles.h"

namespace ParticleDB {
    namespace P = Particles;

    inline const P::EffectRef& pop(const std::size_t count = 16) {
        static const auto effect = P::make({
            .count = count,
            .velocity = P::Fn::radial(40.0f, 140.0f),
            .lifetime = P::Fn::range(0.25f, 0.5f),
            .motion = P::Fn::slowToStop(),
            .size = P::Fn::overLife(7.0f, 0.0f),
            .rotation = P::Fn::spin(12.0f),
        });
        return effect;
    }

    // expanding circle of evenly spaced squares
    inline const P::EffectRef& ring() {
        static const auto effect = P::make({
            .count = 28,
            .velocity = P::Fn::ring(130.0f),
            .lifetime = 0.45f,
            .motion = P::Fn::slowToStop(),
            .size = P::Fn::overLife(4.0f, 1.0f),
            .color = P::Fn::gradient({WHITE, WHITE, Fade(WHITE, 0.0f)}),
        });
        return effect;
    }

    // narrow spray along the facing direction
    inline const P::EffectRef& sparks(const std::size_t count = 10) {
        static const auto effect = P::make({
            .count = count,
            .velocity = P::Fn::cone(PI / 3.0f, 120.0f, 300.0f),
            .lifetime = P::Fn::range(0.1f, 0.25f),
            .motion = P::Fn::slowToStop(),
            .size = P::Fn::overLife(6.0f, 0.5f),
            .color = P::Fn::gradient({WHITE, YELLOW, ORANGE}),
            .blend = BLEND_ADDITIVE,
        });
        return effect;
    }

    inline const P::EffectRef& bigSparks(const std::size_t count = 10) {
        static const auto effect = P::make({
            .count = count,
            .velocity = P::Fn::cone(PI / 3.0f, 300.0f, 600.0f),
            .lifetime = P::Fn::range(0.1f, 0.25f),
            .motion = P::Fn::slowToStop(),
            .size = P::Fn::overLife(12.0f, 0.5f),
            .color = P::Fn::gradient({WHITE, YELLOW, ORANGE}),
            .blend = BLEND_ADDITIVE,
        });
        return effect;
    }

    inline const P::EffectRef& dust() {
        static const auto effect = P::make({
            .count = 14,
            .duration = Duration::ofSeconds(0.3),
            .emission = P::explosiveness(0.6f),
            .position = P::Fn::disc(8.0f),
            .velocity = P::Fn::radial(5.0f, 25.0f),
            .lifetime = P::Fn::range(0.6f, 1.2f),
            .motion = P::Fn::slowToStop(),
            .size = P::Fn::overLife(4.0f, 9.0f),
            .rotation = P::Fn::spin(2.0f),
            .color = P::Fn::gradient({Fade(LIGHTGRAY, 0.5f), Fade(GRAY, 0.0f)}),
            .layer = P::Layer::BelowSprites,
        });
        return effect;
    }

    // boom
    inline const P::EffectRef& explosion() {
        static const auto effect = P::make({
            .count = 60,
            .duration = Duration::ofSeconds(0.15),
            .emission = P::explosiveness(0.7f),
            .position = P::Fn::disc(10.0f),
            .velocity = P::Fn::radial(20.0f, 160.0f),
            .lifetime = P::Fn::range(0.3f, 0.8f),
            .motion = P::Fn::slowToStop(),
            .size = P::Fn::overLife(10.0f, 0.0f),
            .rotation = P::Fn::spin(6.0f),
            .color = P::Fn::gradient({WHITE, YELLOW, ORANGE, RED, Fade(DARKGRAY, 0.0f)}),
        });
        return effect;
    }

    // TODO
    inline const P::EffectRef& thruster() {
        static const auto effect = P::make({
            .count = 60,
            .duration = Duration::ofSeconds(0.5),
            .emission = P::explosiveness(0.0f),
            .position = P::Fn::disc(2.0f),
            .velocity = P::Fn::cone(PI / 8.0f, 60.0f, 120.0f),
            .lifetime = P::Fn::range(0.15f, 0.35f),
            .size = P::Fn::overLife(5.0f, 1.0f),
            .color = P::Fn::gradient({YELLOW, ORANGE, RED, Fade(RED, 0.0f)}),
            .blend = BLEND_ADDITIVE,
            .layer = P::Layer::BelowSprites,
        });
        return effect;
    }

    inline const P::EffectRef& starSparks() {
        static const auto effect = P::make({
            .count = 60,
            .duration = Duration::ofSeconds(0.5),
            .emission = P::explosiveness(0.0f),
            .position = P::Fn::disc(2.0f),
            .velocity = P::Fn::cone(PI / 10.0f, 60.0f, 120.0f),
            .lifetime = P::Fn::range(0.15f, 0.35f),
            .size = P::Fn::overLife(5.0f, 1.0f),
            .color = P::Fn::gradient({WHITE, SKYBLUE, PINK, Fade(RED, 0.0f)}),
            .blend = BLEND_ADDITIVE,
            .layer = P::Layer::BelowSprites,
        });
        return effect;
    }

    inline const P::EffectRef& ghost(TextureResource* res, const Color tint, const float size) {
        static const auto effect = P::make({
            .count = 4,
            .duration = Duration::ofSeconds(0.05),
            .emission = P::explosiveness(0.0f),
            .position = P::Fn::disc(2.0f),
            .velocity = P::Fn::cone(PI / 10.0f, 60.0f, 120.0f),
            .lifetime = P::Fn::range(0.1f, 0.11),
            .size = size,
            .color = P::Fn::gradient({Fade(tint, 0.7), Fade(tint, 0.5), Fade(tint, 0.1)}),
            .texture = res,
            .blend = BLEND_ADDITIVE,
            .layer = P::Layer::BelowSprites,
        });
        return effect;
    }

    inline const P::EffectRef& stillGhost(TextureResource* res, const Color tint, const float size) {
        static const auto effect = P::make({
            .count = 1,
            .duration = Duration::ofSeconds(0),
            .emission = P::explosiveness(1.0f),
            .position = Vec2::zero(),
            .velocity = Vec2::zero(),
            .lifetime = 1.0,
            .size = size,
            .color = tint,
            .texture = res,
            .blend = BLEND_ADDITIVE,
            .layer = P::Layer::BelowSprites,
        });
        return effect;
    }
}

#endif //SHAPESPACE_PARTICLEPRESETS_H
