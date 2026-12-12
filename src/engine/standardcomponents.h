#ifndef GAME_STANDARDCOMPONENTS_H
#define GAME_STANDARDCOMPONENTS_H

#include <algorithm>
#include <array>
#include <raylib.h>
#include <rlgl.h>

#include "event.h"
#include "vec.h"

#include "resource.h"
#include "universe.h"

struct NamedEntity {
    std::string name;

    explicit NamedEntity(const std::string& name) : name(name) {}
};

struct Transform2d {
    Vec2 position = {0, 0};
    float rotation = 0.0f;
    float scale = 1.0f;

    explicit Transform2d() = default;

    explicit Transform2d(const Vec2& position) : Transform2d(position, 0.0f) {}

    explicit Transform2d(const Vec2& position, const float angle) : Transform2d(position, angle, 1.0f) {}

    explicit Transform2d(const Vec2& position, const float angle, const float scale) {
        this->position = position;
        this->rotation = angle;
        this->scale = scale;
    }
};

struct Sprite {
    TextureResource* texture;
    Vec2 offset = {0, 0};
    Color tint = WHITE;
    float scale = 1.0f;
    bool flipped_h = false;
    bool flipped_v = false;
    FragmentShader* shader = nullptr;

    explicit Sprite(TextureResource* texture) {
        this->texture = texture;
    }

    explicit Sprite(TextureResource* texture, const Vec2 offset) {
        this->texture = texture;
        this->offset = offset;
    }

    explicit Sprite(TextureResource* texture, const Color tint) {
        this->texture = texture;
        this->tint = tint;
    }

    explicit Sprite(TextureResource* texture, const Vec2 offset, const Color tint) {
        this->texture = texture;
        this->offset = offset;
        this->tint = tint;
    }

    Sprite& setShader(FragmentShader* shad) {
        this->shader = shad;

        return *this;
    }

    Sprite& setTint(const Color tint) {
        this->tint = tint;
        return *this;
    }

    Sprite& setScale(const float scale) {
        this->scale = scale;
        return *this;
    }

    [[nodiscard]] FragmentShader* getShader() const {
        return shader;
    }

    [[nodiscard]] bool hasShader() const {
        return shader != nullptr;
    }

    void render(const Vec2 pos, const float rotation, const float p_scale) const {
        if (hasShader()) getShader()->begin();
        texture->renderEx(pos, offset, rotation, p_scale * scale, tint, flipped_h, flipped_v);
        if (hasShader()) getShader()->end();
    }
};

struct BezierSpine {
    Vec2 start;
    Vec2 control1;
    Vec2 control2;
    Vec2 end;
    float halfWidth;

    [[nodiscard]] static BezierSpine zeroed() {
        return BezierSpine{ .start = Vec2::zero(), .control1 = Vec2::zero(), .control2 = Vec2::zero(), .end = Vec2::zero(), .halfWidth = 0.0f };
    }
};

struct FadeOverTime {
    Timestamp start = Timestamp::now();
    Duration fadeTime{};
    Duration offset{};

    explicit FadeOverTime(const Duration dur) {
        this->fadeTime = dur;
    }

    explicit FadeOverTime(const Duration dur, const Duration offset) {
        this->fadeTime = dur;
        this->offset = offset;
    }
};

struct Transient {
    Duration duration{};
    double startTimeSeconds;

    explicit Transient(const Duration dur) {
        this->duration = dur;
        startTimeSeconds = Universe::getGameTime();
    }
};

struct Velocity {
    Vec2 linear = {0, 0};
    float angularVelocity = 0.0f;

    explicit Velocity() = default;

    explicit Velocity(const Vec2 linearVel) {
        this->linear = linearVel;
    }

    explicit Velocity(const Vec2 linearVel, const float angularVel) {
        this->linear = linearVel;
        this->angularVelocity = angularVel;
    }

    explicit Velocity(const float x, float y) {
        linear = {x, y};
    }

    explicit Velocity(const float x, float y, const float omega) {
        linear = {x, y};
        angularVelocity = omega;
    }
};

struct ConstantForce {
    Vec2 force = {0, 0};

    explicit ConstantForce(const float xForce, const float yForce) {
        this->force = {xForce, yForce};
    }
};

// TODO, may not be needed any longer
struct CollisionRect  {
    Vec2 dimensions = {0, 0};
    std::uint32_t layer = 0;
    std::uint32_t mask = 0;

    explicit CollisionRect(const float width, const float height, const std::uint32_t layer, const std::uint32_t mask) {
        this->dimensions = {width, height};
        this->layer = layer;
        this->mask = mask;
    }

    explicit CollisionRect(const float width, const float height) : CollisionRect(width, height, 0, 0) {}

    CollisionRect& setLayerAt(const std::uint32_t l, const bool val) {
        if (val) layer |= (1u << l);
        else layer &= ~(1u << l);

        return *this;
    }

    CollisionRect& setMaskAt(const std::uint32_t l, const bool val) {
        if (val) mask |= (1u << l);
        else mask &= ~(1u << l);

        return *this;
    }

    [[nodiscard]] constexpr bool layerOverlapWithMask(const std::uint32_t m) const {
        return (layer & m) != 0;
    }

    [[nodiscard]] constexpr bool isOnLayer(const std::uint32_t l) const {
        return (layer & (1u << l)) != 0;
    }

    [[nodiscard]] constexpr bool checkMask(const std::uint32_t l) const {
        return (mask & (1u << l)) != 0;
    }

    [[nodiscard]] constexpr Rectangle makeRect(const Vec2 pos) const {
        return {
            .x = pos.x - dimensions.x*0.5f, // center
            .y = pos.y - dimensions.y*0.5f,
            .width = dimensions.x,
            .height = dimensions.y,
        };
    }
};

struct Attached {
    Entity entity;
    Vec2 offset;

    explicit Attached(const Entity entity) : entity(entity), offset(Vec2::zero()) {}
    explicit Attached(const Entity entity, const Vec2 offset) : entity(entity), offset(offset) {}
};

struct DebugMarker {
    Color color = WHITE;
};

struct RenderLayer {
    std::uint8_t layer = 0;

    explicit RenderLayer(const std::uint8_t layer) : layer(layer) {}
};

struct AutoShaderGameTimeUpdate {
    int id;

    explicit AutoShaderGameTimeUpdate() {
        id = -1;
    }
};

struct ColliderOverlapEvent : Event<ColliderOverlapEvent> {
    EVENT_STORAGE(ColliderOverlapEvent);

    Entity a;
    Entity b;

    CollisionRect* cA;
    CollisionRect* cB;
};

struct WrappingBackground {
    TextureResource* texture;
    float scale;

    explicit WrappingBackground(TextureResource* texture, const float scale) : texture(texture), scale(scale) {}
};

namespace StandardEntityPresets {
    inline Entity makeBackground(TextureResource* texture, const float scale) {
        return Universe::makeEntity(WrappingBackground(texture, scale));
    }
}

namespace StandardComponentSystems {

    inline void removeTransient(const Entity e, const Transient& transient) {
        const auto time = Universe::getGameTime();

        if (time > transient.startTimeSeconds + transient.duration.toSeconds()) {
            Universe::queueDestroy(e);
        }
    }

    // not automatically registered (for finer control of ordering)
    inline void applyVelocity(const Entity, const Velocity& velocity, Transform2d& trans) {
        trans.position += velocity.linear * Universe::getScaledDeltaTime();
        trans.rotation += velocity.angularVelocity * Universe::getScaledDeltaTime();
    }

    inline void applyConstantForce(const Entity, const ConstantForce& force, Velocity& vel) {
        vel.linear += force.force * Universe::getScaledDeltaTime();
    }

    // works on any component with a tint, such as Sprite
    template <typename Tinted>
    void fadeOverTime(const Entity e, const FadeOverTime& time, Tinted& tinted) {
        if (!time.start.hasElapsed(time.offset)) return;

        const Timestamp actualStartTime = time.start.shift(time.offset);
        tinted.tint = Fade(tinted.tint,
            static_cast<float>(1.0 - actualStartTime.normalizedElapsed(time.fadeTime)));

        if (tinted.tint.a == 0) {
            Universe::queueRemoveComponent<FadeOverTime>(e);
        }
    }

    inline void debugDrawCollisionRects(const Entity, const CollisionRect& collisionRect, const Transform2d& trans) {
        DrawRectangleLinesEx(collisionRect.makeRect(trans.position), 2.0f, RED);
    }

    inline void moveAttached(const Entity, const Attached& attached, const Transform2d& trans) {
        // ECS::queryComponentsFor<Transform2d>(attached.entity, [&](const Entity, Transform2d& trans2) {
        //     trans2.position = trans.position + attached.offset;
        // });
    }

    inline void checkColliderOverlap(const Entity a, CollisionRect& cRect, const Transform2d& trans) {
        if (cRect.mask == 0) return;

        const auto rect = cRect.makeRect(trans.position);
        const auto colliders = ECS::registry.view<CollisionRect, const Transform2d>();

        for (auto [b, rect2, trans2] : colliders.each()) {
            if (a == b || !rect2.layerOverlapWithMask(cRect.mask)) continue;
            if (!CheckCollisionRecs(rect, rect2.makeRect(trans2.position))) continue;

            ColliderOverlapEvent evt = {
                .a = a,
                .b = b,
                .cA = &cRect,
                .cB = &rect2,
            };
            evt.send();
        }
    }

    inline void updateTimeForShaders(const Entity e, AutoShaderGameTimeUpdate& shad, const Sprite& sprite) {
        const auto time = static_cast<float>(Universe::getGameTime());
        const auto shader = sprite.getShader();
        if (shader == nullptr) {
            Logging::log("[AutoShaderGameTimeUpdate] sprite did not have a shader! sprite texture path={}", sprite.texture->getPath().c_str());
            Universe::queueRemoveComponent<AutoShaderGameTimeUpdate>(e);
            return;
        }

        if (shad.id == -1) shad.id = shader->getFieldId("gameTime");
        if (shad.id == -1) {
            Logging::log("Shader missing 'gameTime' field, but had the AutoShaderGameTimeUpdate component added. sprite path={}", sprite.texture->getPath().c_str());
            Universe::queueRemoveComponent<AutoShaderGameTimeUpdate>(e);
            return;
        }

        shader->setFieldValueById(shad.id, time, SHADER_UNIFORM_FLOAT);
    }

    inline void debugDrawMarkers(const Entity, const DebugMarker& marker, const Transform2d& trans) {
        DrawCircle(trans.position.xInt(), trans.position.yInt(), 3.0f, marker.color);
    }

    inline void registerAll() {
        Universe::onUpdate
            .registerSystemNoView<FadeOverTime, Sprite>(fadeOverTime<Sprite>)
            .registerSystemNoView<ConstantForce, Velocity>(applyConstantForce)
            .registerSystemNoView<Transient>(removeTransient)
            .registerSystemNoView<CollisionRect, Transform2d>(checkColliderOverlap);

        Universe::onLateUpdate
            .registerSystemNoView<Attached, Transform2d>(moveAttached);

        Universe::onEarlyRender2d
            .registerSystemNoView<AutoShaderGameTimeUpdate, Sprite>(updateTimeForShaders);
    }

    inline void enableDebugRendering() {
        Universe::onLateRender2d
            .registerSystemNoView<CollisionRect, Transform2d>(debugDrawCollisionRects)
            .registerSystemNoView<DebugMarker, Transform2d>(debugDrawMarkers);
    }
}

namespace RenderingSystems {

    inline void renderBackground(const Entity, const WrappingBackground& background) {
        const Vec2 cameraPos = Universe::getCamera()->target;
        const auto dim = background.texture->getDimensions() * background.scale;
        // Vec2 initial = GameLoop.getMainCamera()
        //  .trans.position.minus(
        //      background.width()*2,
        //      background.height()*2)
        //          .roundEq(1f / background.width(),
        //              1f / background.height());


        const auto initial = (cameraPos - dim).round({1.0f / dim.x, 1.0f / dim.y});

        for (float i = 0; i < 4; i++) {
            for (float j = 0; j < 4; j++) {
                const Vec2 pos = initial + dim * Vec2{i, j};

                background.texture->render(pos, 0.0f, background.scale, WHITE);
            }
        }
    }

    // adapted from raylib example: https://www.raylib.com/examples/textures/loader.html?name=textures_textured_curve
    inline void drawCurvedSprite(const Sprite& sprite, const Transform2d& trans, const BezierSpine& spine) {
        const auto texture = sprite.texture->getTexture();
        if (!texture || !IsTextureValid(*texture)) throw std::runtime_error("attempt to render unloaded resource");

        constexpr int segments = 16;
        struct Sample {
            Vec2 center = Vec2::zero();
            float distance = 0.0f;
        };
        std::array<Sample, segments + 1> samples;
        samples[0].center = spine.start;
        for (int i = 1; i <= segments; ++i) {
            const float t = static_cast<float>(i) / segments;
            samples[i].center = GetSplinePointBezierCubic(spine.start, spine.control1, spine.control2, spine.end, t);
            samples[i].distance = samples[i - 1].distance + (samples[i].center - samples[i - 1].center).magnitude();
        }
        const float length = samples.back().distance;
        if (length == 0.0f) return;

        float startU = sprite.offset.x / texture->width;
        float endU = startU + 1.0f;
        float topV = sprite.offset.y / texture->height;
        float bottomV = topV + 1.0f;
        if (sprite.flipped_h) std::swap(startU, endU);
        if (sprite.flipped_v) std::swap(topV, bottomV);
        const auto vertex = [](Vec2 point, float u, float v) {
            rlTexCoord2f(u, v);
            rlVertex2f(point.x, point.y);
        };

        if (sprite.hasShader()) sprite.getShader()->begin();
        rlPushMatrix();
        rlTranslatef(trans.position.x, trans.position.y, 0.0f);
        rlRotatef(trans.rotation * RAD2DEG, 0.0f, 0.0f, 1.0f);
        const float scale = trans.scale * sprite.scale;
        rlScalef(scale, scale, 1.0f);
        rlSetTexture(texture->id);
        rlBegin(RL_QUADS);
        rlColor4ub(sprite.tint.r, sprite.tint.g, sprite.tint.b, sprite.tint.a);
        rlNormal3f(0.0f, 0.0f, 1.0f);

        Vec2 previousTop = spine.start;
        Vec2 previousBottom = spine.start;
        float previousU = startU;
        for (int i = 0; i <= segments; ++i) {
            // Adjacent quads share this cross-section, including at tight bends.
            const Vec2 tangent = samples[std::min(i + 1, segments)].center - samples[std::max(i - 1, 0)].center;
            const Vec2 side = Vec2(-tangent.y, tangent.x).resize(spine.halfWidth);
            const Vec2 top = samples[i].center - side;
            const Vec2 bottom = samples[i].center + side;
            const float u = std::lerp(startU, endU, samples[i].distance / length);
            if (i > 0) {
                vertex(previousTop, previousU, topV);
                vertex(previousBottom, previousU, bottomV);
                vertex(bottom, u, bottomV);
                vertex(top, u, topV);
            }
            previousTop = top;
            previousBottom = bottom;
            previousU = u;
        }
        rlEnd();
        rlSetTexture(0);
        rlPopMatrix();
        if (sprite.hasShader()) sprite.getShader()->end();
    }


    inline void renderSprites() {
        const auto renderables = ECS::registry.group<RenderLayer>(entt::get<Transform2d, Sprite>);

        // todo avoid sorting each time
        renderables.sort<RenderLayer>([](const RenderLayer& lhs, const RenderLayer& rhs) {
            return lhs.layer < rhs.layer;
        }, entt::insertion_sort{});

        for (auto [entity, _a, trans, sprite] : renderables.each()) {
            if (const auto* spine = ECS::registry.try_get<BezierSpine>(entity)) {
                drawCurvedSprite(sprite, trans, *spine);
            } else {
               sprite.render(trans.position, trans.rotation, trans.scale);
            }
        }
    }

    inline void registerAll() {

        Universe::onEarlyRender2d
            .registerSystemNoView<WrappingBackground>(renderBackground);

        Universe::onRender2d
            .registerCallable(renderSprites);
    }
}

#endif //GAME_STANDARDCOMPONENTS_H
