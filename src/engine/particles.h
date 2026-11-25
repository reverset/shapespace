#ifndef SHAPESPACE_PARTICLES_H
#define SHAPESPACE_PARTICLES_H

#include <concepts>
#include <functional>
#include <memory>
#include <vector>

#include <raylib.h>

#include "ecslayer.h"
#include "resource.h"
#include "timer.h"
#include "vec.h"

namespace Particles {
    struct Effect;
    using EffectRef = std::shared_ptr<const Effect>;

    struct Particle {
        EffectRef effect;

        Vec2 position = Vec2::zero();
        Vec2 spawnVelocity = Vec2::zero();
        Color tint = WHITE;

        float seed = 0.0f;
        float fraction = 0.0f;
        float t = 0.0f;

        float age = 0.0f;
        float lifetime = 1.0f;

        float scale = 1.0f;
    };

    template <typename T>
    class Value {
        std::function<T(const Particle&)> f;

    public:
        Value(T constant) : f([constant](const Particle&) { return constant; }) {}

        template <typename F>
            requires (!std::same_as<std::remove_cvref_t<F>, Value> && std::is_invocable_r_v<T, F, const Particle&>)
        Value(F&& func) : f(std::forward<F>(func)) {}

        T operator()(const Particle& p) const { return f(p); }
    };

    using Emission = std::function<float(float)>;

    // 1: everything at once, 0: spread evenly over the cycle.
    Emission explosiveness(float amount);

    enum class Layer {
        BelowSprites,
        AboveSprites,
    };

    struct Effect {
        std::size_t count = 16; // per cycle
        Duration duration = Duration::zero(); // length of one cycle
        Emission emission = explosiveness(1.0f);

        // Evaluated once, at birth. Local to the emitter: +x is the direction it faces.
        Value<Vec2> position = Vec2::zero();
        Value<Vec2> velocity = Vec2::zero();
        Value<float> lifetime = 0.5f; // seconds

        // Evaluated every frame
        Value<Vec2> motion = [](const Particle& p) { return p.spawnVelocity; }; // current world velocity
        Value<float> size = 4.0f; // side length of the square, or width of the texture
        Value<float> rotation = 0.0f; // radians
        Value<Color> color = WHITE;

        TextureResource* texture = nullptr; // nullptr draws squares
        BlendMode blend = BLEND_ALPHA;
        Layer layer = Layer::AboveSprites;
    };

    EffectRef make(Effect effect);

    struct PlayOptions {
        float rotation = 0.0f;
        Vec2 inheritedVelocity = Vec2::zero();
        Color tint = WHITE;
        float scale = 1.0f;
    };

    // Runs one cycle no defer needed.
    void play(const EffectRef& effect, Vec2 position, const PlayOptions& options = {});

    void clear();
    [[nodiscard]] std::size_t getCount();

    struct Cycle {
        float elapsed = 0.0f;
        std::size_t emitted = 0;
    };

    // Loops for as long as it is active, following the Transform2d of its entity.
    struct Emitter {
        EffectRef effect;
        Vec2 offset = Vec2::zero();
        float rotation = 0.0f;
        float inheritVelocity = 0.0f; // how much of the entity's Velocity particles get
        Color tint = WHITE;
        bool active = true;

        Cycle cycle{};
    };

    // Component
    struct Emitters {
        std::vector<Emitter> emitters;
    };

    namespace Fn {
        Value<float> range(float min, float max);
        Value<Vec2> disc(float radius);
        Value<Vec2> radial(float minSpeed, float maxSpeed); // random direction
        Value<Vec2> ring(float speed); // evenly spaced directions
        Value<Vec2> cone(float spread, float minSpeed, float maxSpeed); // spread is the full angle

        // over life
        Value<float> overLife(float from, float to);
        Value<Color> gradient(std::vector<Color> colors);
        Value<Vec2> slowToStop();
        Value<float> spin(float maxRadiansPerSecond); // random direction and speed
    }

    void registerAll();
}

#endif //SHAPESPACE_PARTICLES_H
