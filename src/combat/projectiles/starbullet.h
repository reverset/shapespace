#ifndef SHAPESPACE_STARBULLET_H
#define SHAPESPACE_STARBULLET_H
#include "combat/types.h"
#include "engine/ecslayer.h"
#include "engine/vec.h"

namespace EntityDB {
    Entity starbullet(const Combat::DamageEffect&, Vec2 pos, Vec2 vel, const Color tint = WHITE);
}

#endif //SHAPESPACE_STARBULLET_H
