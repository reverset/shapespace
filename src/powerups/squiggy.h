#ifndef SHAPESPACE_SQUIGGY_H
#define SHAPESPACE_SQUIGGY_H

#include "powerups.h"

namespace PowerupDB {
    struct SquiggyPowerup : Powerups::Powerup {
        [[nodiscard]] std::string_view name() const override {
            return "Squiggy";
        }

        [[nodiscard]] std::string_view description() const override {
            return "An octopus trained for battle.";
        }

        [[nodiscard]] std::uint64_t maxLevel() const override {
            return 1;
        }

        [[nodiscard]] std::uint64_t levelCost() const override {
            return 0;
        }

        void onLevelChanged(Entity owner) override;
        void onAdd(Entity owner) override;
    private:
        Entity squiggy = entt::null;
    };
}

namespace Squiggy {
    struct Squiggy {
        Entity owner;
        std::uint64_t level = 1;

        GameTimer shootDelay = GameTimer::ofGameTime(Duration::ofSeconds(0.6));
        GameTimer targetSwitchDelay = GameTimer::ofGameTime(Duration::ofSeconds(1));

        Vec2 target = Vec2::zero();
    };
}

namespace EntityDB {
    Entity squiggy(Vec2 pos, Entity owner);
}

namespace PowerupSystems {
    void processSquiggy(const entt::view<With<Squiggy::Squiggy, Transform2d, Velocity, Sprite>>&);
}

#endif //SHAPESPACE_SQUIGGY_H
