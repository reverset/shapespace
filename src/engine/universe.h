#ifndef GAME_UNIVERSE_H
#define GAME_UNIVERSE_H

#include <raylib.h>

#include <functional>

#include "assert.h"
#include "ECS.h"
#include "event.h"
#include "resource.h"
#include "vec.h"
#include "inputsys.h"
#include "logging.h"
#include "timer.h"
#include "util.h"

constexpr Color DARKERGRAY = GameUtil::colorLerp(DARKGRAY, BLACK, 0.5);

namespace Universe {
    inline ECS::Schedule onUpdate;
    inline ECS::Schedule onLateUpdate;

    inline auto onIrregularUpdate = ECS::IrregularSchedule(5, 0.2);

    inline ECS::Schedule prepaint;

    inline ECS::Schedule onEarlyRender2d;
    inline ECS::Schedule onRender2d;
    inline ECS::Schedule onLateRender2d;

    inline ECS::Schedule onRenderUi;

    inline ECS::Schedule onFinalFrameUpdate;
    inline ECS::Schedule onDeInit;

    ResourceManager* getResourceManager();
    Input* getInputManager();

    struct DestroyEntityEvent : Event<DestroyEntityEvent> {
        EVENT_STORAGE(DestroyEntityEvent);
        Entity entity;
    };

    void defer(const std::function<void()>& f);

    void resetWorld(std::function<void()> setup = {});

    void init(int width, int height, const char* title, const std::function<void()>& start, const std::function<void()>& stop, int renderWidth = 640, int renderHeight = 360);

    int getResolutionX();
    int getResolutionY();

    bool isBusy();

    void requestShutdown();

    void setFpsVisible(bool fps);
    bool isFpsVisible();

    inline bool isValid(const Entity entity) {
        return ECS::registry.valid(entity);
    }

    template<typename... Args>
    Entity makeEntity(Args&&... args) {
        if (isBusy()) {
            Logging::fatal("Attempted to make entity when busy");
        }

        return ECS::makeEntity(std::forward<Args>(args)...);
    }

    inline void destroyEntity(const Entity entity) {
        ECS::registry.destroy(entity);
        DestroyEntityEvent evt{ .entity = entity };
        evt.send();
    }

    inline void queueDestroy(const Entity entity) {
        defer([=] {
            if (isValid(entity)) {
                destroyEntity(entity);
            }
        });
    }

    template<typename... Args>
    void removeComponent(const Entity entity) {
        const bool alive = isValid(entity);
        if (!alive) {
            ASSERT_OR_LOG(alive, "attempt to remove component from invalid entity");
            return;
        }
        ECS::registry.remove<Args...>(entity);
    }

    template<typename... Args>
    void queueRemoveComponent(const Entity entity) {
        defer([=] {
            if (isValid(entity)) {
                ECS::registry.remove<Args...>(entity);
            }
        });
    }

    inline float getAxisInput(const KeyboardKey neg, const KeyboardKey pos) {
        return (IsKeyDown(neg) ? -1.0f : 0.0f)
            + (IsKeyDown(pos) ? 1.0f : 0.0f);
    }

    inline Vec2 getVectorInput(
        const KeyboardKey negX, const KeyboardKey posX,
        const KeyboardKey negY, const KeyboardKey posY) {
       return Vec2(getAxisInput(negX, posX), getAxisInput(negY, posY)).normalizeOrZero();
    }

    Camera2D* getCamera();

    // Applied to the world only, the UI is drawn on top afterwards. nullptr disables it.
    void setPostProcessShader(FragmentShader* shader);

    [[nodiscard]] int getRenderResolutionWidth();
    [[nodiscard]] int getRenderResolutionHeight();
    [[nodiscard]] float getResolutionScalingFactor();

    inline Vec2 getVirtualScreenPosition(const Vec2 screenPos) {
        const float scale = getResolutionScalingFactor();

        const auto width = static_cast<float>(GetScreenWidth());
        const auto height = static_cast<float>(GetScreenHeight());

        const auto renderWidth = static_cast<float>(getRenderResolutionWidth());
        const auto renderHeight = static_cast<float>(getRenderResolutionHeight());

        auto pos = Vec2{
            (screenPos.x - (width - (renderWidth * scale)) * 0.5f) / scale,
            (screenPos.y - (height - (renderHeight * scale)) * 0.5f) / scale,
        };

        pos = pos.clamp(Vec2::zero(), Vec2(renderWidth, renderHeight));
        return pos;
    }

    inline Vec2 getWorldPosition(const Vec2 v) {
        return GetScreenToWorld2D(getVirtualScreenPosition(v), *getCamera());
    }

    inline Vec2 getMouseWorldPosition() {
        return getWorldPosition(GetMousePosition());
    }

    double getGameTime();
    double getTimeScale();
    void setTimeScale(double scale);

    inline bool isPaused() {
        return getTimeScale() == 0.0;
    }

    void addCameraShake(float trauma);
    void allowCameraShake(bool permission);
    bool isCameraShakeAllowed();

    void setVsync(bool enabled);

    inline double getTime() {
        return GetTime();
    }

    float getScaledDeltaTime();

    [[nodiscard]] inline int getWindowWidth() {
        return GetScreenWidth();
    }

    [[nodiscard]] inline int getWindowHeight() {
        return GetScreenHeight();
    }
} // Universe

struct Timestamp {
    double moment;

    constexpr explicit Timestamp(const double time) {
        moment = time;
    }

    [[nodiscard]] constexpr static Timestamp longAgo() {
        return Timestamp(
            std::numeric_limits<double>::lowest()
        );
    }

    [[nodiscard]] static Timestamp now() {
        return Timestamp(Universe::getGameTime());
    }

    [[nodiscard]] static Timestamp nowRealTime() {
        return Timestamp(Universe::getTime());
    }

    [[nodiscard]] bool hasElapsed(const Duration dur) const {
        return Universe::getGameTime() > moment + dur.toSeconds<double>();
    }

    [[nodiscard]] bool hasElapsedRealTime(const Duration dur) const {
        return Universe::getTime() > moment + dur.toSeconds<double>();
    }

    [[nodiscard]] double normalizedElapsed(const Duration max) const {
        return GameUtil::clamp(
            (Universe::getGameTime() - moment) / max.toSeconds<double>(),
            0.0,
            1.0
        );
    }

    [[nodiscard]] double normalizedElapsedRealTime(const Duration max) const {
        return GameUtil::clamp(
            (Universe::getTime() - moment) / max.toSeconds<double>(),
            0.0,
            1.0
        );
    }

    [[nodiscard]] Timestamp shift(const Duration dur) const {
        return Timestamp (moment + dur.toSeconds<double>());
    }

    constexpr bool operator==(const Timestamp& other) const {
        return GameUtil::isApprox(moment, other.moment);
    }
};

class GameTimer {
    std::function<double()> timeFunc;
    Duration triggerThreshold;
    double startTime = -1;

public:
    static GameTimer ofAppTime(const Duration triggerThreshold, const bool autoStart = true) {
        return GameTimer(GetTime, triggerThreshold, autoStart);
    }

    static GameTimer ofGameTime(const Duration triggerThreshold, const bool autoStart = true) {
        return GameTimer(Universe::getGameTime, triggerThreshold, autoStart);
    }

    explicit GameTimer(const std::function<float()> &timeSupplier, const Duration triggerThreshold, const bool autoStart = true) {
        timeFunc = timeSupplier;
        this->triggerThreshold = triggerThreshold;
        if (autoStart) reset();
    }

    void reset() {
        startTime = timeFunc();
    }

    void resetWithDuration(const Duration duration) {
        this->triggerThreshold = duration;
        reset();
    }

    void stop() {
        startTime = -1;
    }

    [[nodiscard]] Duration getTriggerThreshold() const {
        return triggerThreshold;
    }

    [[nodiscard]] double getElapsed() const {
        return timeFunc() - startTime;
    }

    [[nodiscard]] bool hasElapsed() const {
        if (!isRunning()) return false;
        return triggerThreshold.toSeconds<double>() < getElapsed();
    }

    bool hasElapsedAdvance() {
        const bool el = hasElapsed();
        if (el) reset();
        return el;
    }

    [[nodiscard]] bool isRunning() const {
        return startTime >= 0;
    }
};

#endif //GAME_UNIVERSE_H
