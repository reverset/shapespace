#include "cameraController.h"

#include "cinematic.h"
#include "combat/components.h"
#include "player.h"
#include "engine/universe.h"

namespace CameraSystems {
    static void makePlayerInvulnerable(const bool impervious) {
        const auto playerEntity = ECS::registry.view<Player, Components::Health>().front();
        if (playerEntity == entt::null) return;
        const auto health = ECS::registry.try_get<Components::Health>(playerEntity);
        if (!health) return;

        health->setImpervious(impervious);
    }

    static void handleCinematicCamera() {
        const auto entity = ECS::registry.view<Cinematic::CameraFocus, Transform2d>().front();
        if (entity == entt::null) return; // should not be possible if we've reached this function but just in case
        const auto [cameraFocus, trans] = ECS::registry.get<Cinematic::CameraFocus, Transform2d>(entity);

        const auto camera = Universe::getCamera();

        camera->target = Vec2(camera->target).lerp(trans.position, cameraFocus.followSpeed * Universe::getScaledDeltaTime());
        camera->zoom = GameUtil::lerp(camera->zoom, cameraFocus.zoom, 4 * Universe::getScaledDeltaTime());
    }

    static void handleCamera() {
        const bool cinematicActive = Cinematic::isActive();
        makePlayerInvulnerable(cinematicActive);

        if (cinematicActive) {
            handleCinematicCamera();
            return;
        }

        const auto playerEntity = ECS::registry.view<Player, Transform2d, Velocity>().front();
        if (playerEntity == entt::null) return;
        const auto [ptrans, pvel] = ECS::registry.try_get<Transform2d, Velocity>(playerEntity);
        if (!ptrans || !pvel) return;

        const auto camera = Universe::getCamera();
        auto& camPos = camera->target;
        camPos = Vec2(camPos).lerp(ptrans->position, Universe::getScaledDeltaTime() * 5);

        const auto desiredZoom = GameUtil::lerp(camera->zoom, 1 - pvel->linear.magnitudeSquared() / 100000.0f, Universe::getScaledDeltaTime() * 2.0f);
        camera->zoom = GameUtil::clamp(desiredZoom, 0.5f, 1.0f);
    }

    void registerAll() {
        Universe::onLateUpdate.registerCallable(handleCamera);
    }
}
