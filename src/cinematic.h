#ifndef SHAPESPACE_CINEMATIC_H
#define SHAPESPACE_CINEMATIC_H
#include "engine/ECS.h"

namespace Cinematic {
    struct CameraFocus {
        float zoom = 1;
        float followSpeed = 1;
    };

    inline bool isActive() {
        return !ECS::registry.view<CameraFocus>().empty();
    }
}

#endif //SHAPESPACE_CINEMATIC_H
