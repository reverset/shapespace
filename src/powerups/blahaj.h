#ifndef SHAPESPACE_BLAHAJ_H
#define SHAPESPACE_BLAHAJ_H
#include "powerups.h"

namespace PowerupDB {
    struct BlahajPowerup : Powerups::Powerup {
        [[nodiscard]] std::string_view name() const override {
            return "Sharp Shark";
        }

        [[nodiscard]] std::string_view description() const override {
            return "A helpful shark that can fight for you.";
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
        Entity blahaj = entt::null;
    };
}

namespace Blahaj {
    struct Blahaj {
        Entity owner;
        std::uint64_t level = 1;
        GameTimer shootDelay = GameTimer::ofGameTime(Duration::ofSeconds(0.5));
    };
}

namespace EntityDB {
    Entity blahaj(Vec2 pos, Entity owner);
}

namespace PowerupSystems {
    void processBlahaj(const entt::view<With<Blahaj::Blahaj, Transform2d, Velocity, Sprite>>& blahajs);
}

#endif //SHAPESPACE_BLAHAJ_H
