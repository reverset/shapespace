#ifndef SHAPESPACE_BOLTBULLET_H
#define SHAPESPACE_BOLTBULLET_H
#include "combat/types.h"
#include "engine/ECS.h"

namespace EntityDB {
    Entity boltbullet(const Combat::DamageEffect&, Vec2 pos, Vec2 vel, Color tint = WHITE);
}


#endif //SHAPESPACE_BOLTBULLET_H
