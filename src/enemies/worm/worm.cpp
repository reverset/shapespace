#include "worm.h"

#include "assetstore.h"
#include "combat/components.h"
#include "enemies/enemyUtils.h"
#include "engine/standardcomponents.h"
#include "engine/universe.h"
#include "hud/components.h"

namespace Enemies {
    namespace {
        void updateSegments(Worm& worm, const Transform2d& trans, Components::HurtRegions& hurt) {
            const Vec2 dim = worm.wormBodyTex->getDimensions();
            const float spacing = worm.scale * (dim.x - 8); // minus so they overlap a bit

            Vec2 prev = trans.position;
            for (size_t i = 0; i < worm.joints.size(); ++i) {
                const float length = i == 0 ? spacing * 0.5f : spacing;
                worm.joints[i] = prev + prev.directionTo(worm.joints[i], length); // joints are where each segment rotate from since from the center they look back
                prev = worm.joints[i];
            }

            worm.headAngle = (trans.position - worm.joints[0]).toAngle();

            for (size_t i = 0; i < worm.segments.size(); ++i) {
                const Vec2 front = worm.joints[i];
                const Vec2 back = worm.joints[i + 1];
                worm.segments[i].position = (front + back) * 0.5f;
                worm.segments[i].angle = (front - back).toAngle();
            }

            for (size_t i = 0; i < worm.segments.size(); ++i) {
                const Vec2 local = worm.segments.at(i).position - trans.position;
                const Geometry::LocalBox box(dim * worm.scale, local - (dim * worm.scale * 0.5f));
                hurt.regions[i].box = box;
            }

            auto& headBox = hurt.regions[hurt.regions.size() - 1];
            headBox.box = Geometry::LocalBox(dim * worm.scale, -(dim * worm.scale * 0.5f));
            headBox.damageMultiplier = 2.0f;
        }

        [[nodiscard]] Vec2 getPupilOffset(const Worm& worm, const Transform2d& trans, const std::optional<Transform2d*> ptrans) {
            Vec2 pupilOffset = Vec2::zero();
            if (ptrans.has_value()) {
                pupilOffset = trans.position.directionTo((*ptrans)->position, worm.scale * 2);
            }

            return pupilOffset;
        }
    }

    void processWorm(const entt::view<With<Worm, Transform2d, Components::Health, Components::HurtRegions>>& view) {

        for (auto [entity, worm, trans, health, hurt] : view.each()) {
            trans.position = worm.target + Vec2::fromAngle(Universe::getGameTime(), 200);

            updateSegments(worm, trans, hurt);
        }

    }

    void drawWorm(const entt::view<With<Worm, Transform2d>>& view) {
        const auto [pentity, pview] = Enemies::getPlayer<Transform2d>();

        std::optional<Transform2d*> ptrans = std::nullopt;
        if (pentity != entt::null) {
           ptrans = &pview.get<Transform2d>(pentity);
        }

        for (auto [entity, worm, trans] : view.each()) {
            const auto wormBody = worm.wormBodyTex;
            const auto wormFace = worm.wormFaceTex;
            const auto wormPupil = worm.wormPupilTex;

            for (std::int32_t i = worm.segments.size() - 1; i >= 0; i--) {
                const auto segment = worm.segments.at(i);

                wormBody->render(segment.position, segment.angle, worm.scale, WHITE);
            }

            wormFace->render(trans.position, worm.headAngle, worm.scale, WHITE);
            wormPupil->render(trans.position + getPupilOffset(worm, trans, ptrans), worm.headAngle, worm.scale, WHITE);
        }
    }

    Entity worm(const Vec2 position, const std::uint32_t health) {
        // TODO use health param

        constexpr std::size_t segments = 15;

        Components::HurtRegions hurt{ .layer = Combat::DamageLayer::Enemy };
        hurt.regions.resize(segments+1, { .box = Geometry::LocalBox(Vec2::zero()) });

        return Universe::makeEntity(
            Worm(position, segments, 2.0f, AssetStore::getWormBodyTexture(), AssetStore::getWormFaceTexture(), AssetStore::getWormPupilTexture()),
            Transform2d(position),
            Components::Health(1000),
            HUD::BossBar{ .name = "The Worm", .font = FontConfig(AssetStore::getJetbrainsMonoRegular(), 24, 1, true) },
            hurt
        );
    }
}
