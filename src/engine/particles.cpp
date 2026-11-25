#include "particles.h"

#include <algorithm>
#include <cmath>

#include "assert.h"
#include "randomGen.h"
#include "standardcomponents.h"
#include "universe.h"

namespace Particles {
    constexpr std::size_t MAX_PARTICLES = 8192;
    constexpr float MAX_STEP = 0.1f; // a long hitch should not dump a backlog of particles

    namespace {
        struct Origin {
            Vec2 position;
            float rotation;
            Vec2 inheritedVelocity;
            Color tint;
            float scale;
        };

        struct Playing {
            EffectRef effect;
            Origin origin;
            Cycle cycle{};
        };

        std::vector<Particle> particles;
        std::vector<Playing> playing;

        float randomUnit() {
            return static_cast<float>(RandomGen::randomNormalized());
        }

        void spawn(const EffectRef& effect, const Origin& origin, const std::size_t index) {
            if (particles.size() >= MAX_PARTICLES) return;

            Particle p{
                .effect = effect,
                .tint = origin.tint,
                .seed = randomUnit(),
                .fraction = static_cast<float>(index) / static_cast<float>(effect->count),
                .scale = origin.scale,
            };
            p.position = origin.position + effect->position(p).rotate(origin.rotation);
            p.spawnVelocity = effect->velocity(p).rotate(origin.rotation) + origin.inheritedVelocity;
            p.lifetime = std::max(effect->lifetime(p), 0.001f);

            particles.push_back(std::move(p));
        }

        void emitUntil(Cycle& cycle, const EffectRef& effect, const Origin& origin, const float progress) {
            const float fraction = GameUtil::clamp(effect->emission(progress), 0.0f, 1.0f);
            const auto target = static_cast<std::size_t>(std::lround(fraction * static_cast<float>(effect->count)));

            while (cycle.emitted < target) spawn(effect, origin, cycle.emitted++);
        }

        // returns true when the cycle is over
        bool advance(Cycle& cycle, const EffectRef& effect, const Origin& origin, const float dt) {
            const auto duration = static_cast<float>(effect->duration.toSeconds());
            cycle.elapsed += dt;

            const bool finished = cycle.elapsed >= duration;
            emitUntil(cycle, effect, origin, finished ? 1.0f : cycle.elapsed / duration);
            return finished;
        }

        void updateEmitters(const float dt) {
            for (auto [entity, component, trans] : ECSLayer::registry.view<Emitters, const Transform2d>().each()) {
                const auto* velocity = ECSLayer::registry.try_get<Velocity>(entity);

                for (auto& emitter : component.emitters) {
                    if (!emitter.active) {
                        emitter.cycle = {};
                        continue;
                    }

                    const Origin origin{
                        .position = trans.position + emitter.offset.rotate(trans.rotation),
                        .rotation = trans.rotation + emitter.rotation,
                        .inheritedVelocity = velocity ? velocity->velocity * emitter.inheritVelocity : Vec2::zero(),
                        .tint = emitter.tint,
                        .scale = 1.0f,
                    };

                    const auto duration = static_cast<float>(emitter.effect->duration.toSeconds());
                    ASSERT(duration > 0.0f, "Effects used by an emitter need a duration.");
                    if (duration <= 0.0f) continue;

                    float remaining = dt;
                    while (true) {
                        const float step = std::min(remaining, duration - emitter.cycle.elapsed);
                        remaining -= step;
                        if (!advance(emitter.cycle, emitter.effect, origin, step)) break;
                        emitter.cycle = {};
                    }
                }
            }
        }

        void update() {
            const float dt = std::min(Universe::getScaledDeltaTime(), MAX_STEP);

            for (auto& p : particles) {
                p.age += dt;
                p.t = std::min(p.age / p.lifetime, 1.0f);
                p.position += p.effect->motion(p) * dt;
            }
            // keeps draw order stable, swapping would make overlapping particles flicker
            std::erase_if(particles, [](const Particle& p) { return p.age >= p.lifetime; });

            std::erase_if(playing, [dt](Playing& c) { return advance(c.cycle, c.effect, c.origin, dt); });
            updateEmitters(dt);
        }

        void draw(const Particle& p) {
            const float size = p.effect->size(p) * p.scale;
            if (size <= 0.0f) return;

            const Color color = ColorTint(p.effect->color(p), p.tint);
            const float degrees = p.effect->rotation(p) * RAD2DEG;

            if (const auto* resource = p.effect->texture) {
                const auto texture = resource->getTexture();
                if (!texture) return;

                const auto width = static_cast<float>(texture->width);
                const auto height = static_cast<float>(texture->height);
                const Vec2 dim(size, size * height / width);
                DrawTexturePro(*texture, {0, 0, width, height},
                    {p.position.x, p.position.y, dim.x, dim.y}, dim * 0.5f, degrees, color);
            } else {
                DrawRectanglePro({p.position.x, p.position.y, size, size}, Vec2::square(size * 0.5f), degrees, color);
            }
        }

        void drawLayer(const Layer layer) {
            int blend = BLEND_ALPHA;

            for (const auto& p : particles) {
                if (p.effect->layer != layer) continue;

                if (p.effect->blend != blend) {
                    blend = p.effect->blend;
                    BeginBlendMode(blend); // flushes the batch, so only on change
                }
                draw(p);
            }

            if (blend != BLEND_ALPHA) EndBlendMode();
        }
    }

    Emission explosiveness(const float amount) {
        return [spread = 1.0f - GameUtil::clamp(amount, 0.0f, 1.0f)](const float progress) {
            return spread <= 0.0f ? 1.0f : std::min(progress / spread, 1.0f);
        };
    }

    EffectRef make(Effect effect) {
        return std::make_shared<const Effect>(std::move(effect));
    }

    void play(const EffectRef& effect, const Vec2 position, const PlayOptions& options) {
        Playing p{ effect, Origin{position, options.rotation, options.inheritedVelocity, options.tint, options.scale} };
        if (!advance(p.cycle, p.effect, p.origin, 0.0f)) playing.push_back(std::move(p));
    }

    void clear() {
        particles.clear();
        playing.clear();
    }

    std::size_t getCount() {
        return particles.size();
    }

    namespace Fn {
        Value<float> range(const float min, const float max) {
            return [=](const Particle&) { return std::lerp(min, max, randomUnit()); };
        }

        Value<Vec2> disc(const float radius) {
            return [=](const Particle&) { return Vec2::randomDirection(radius * std::sqrt(randomUnit())); };
        }

        Value<Vec2> radial(const float minSpeed, const float maxSpeed) {
            return [=](const Particle&) { return Vec2::randomDirection(std::lerp(minSpeed, maxSpeed, randomUnit())); };
        }

        Value<Vec2> ring(const float speed) {
            return [=](const Particle& p) { return Vec2::fromAngle(p.fraction * 2.0f * PI, speed); };
        }

        Value<Vec2> cone(const float spread, const float minSpeed, const float maxSpeed) {
            return [=](const Particle&) {
                return Vec2::fromAngle((randomUnit() - 0.5f) * spread, std::lerp(minSpeed, maxSpeed, randomUnit()));
            };
        }

        Value<float> overLife(const float from, const float to) {
            return [=](const Particle& p) { return std::lerp(from, to, p.t); };
        }

        Value<Color> gradient(std::vector<Color> colors) {
            ASSERT(!colors.empty(), "Gradient needs at least one color.");
            return [colors = std::move(colors)](const Particle& p) {
                const float scaled = p.t * static_cast<float>(colors.size() - 1);
                const auto i = static_cast<std::size_t>(scaled);
                if (i + 1 >= colors.size()) return colors.back();
                return GameUtil::colorLerp(colors[i], colors[i + 1], scaled - static_cast<float>(i));
            };
        }

        Value<Vec2> slowToStop() {
            return [](const Particle& p) { return p.spawnVelocity * (1.0f - p.t); };
        }

        Value<float> spin(const float maxRadiansPerSecond) {
            return [=](const Particle& p) { return (p.seed * 2.0f - 1.0f) * maxRadiansPerSecond * p.age; };
        }
    }

    void registerAll() {
        Universe::onLateUpdate.registerCallable(update);
        Universe::onEarlyRender2d.registerCallable([] { drawLayer(Layer::BelowSprites); });
        Universe::onLateRender2d.registerCallable([] { drawLayer(Layer::AboveSprites); });
    }
}
