#ifndef SHAPESPACE_EVENTS_H
#define SHAPESPACE_EVENTS_H
#include "types.h"
#include "engine/event.h"

namespace Combat {
    struct DamageEvent : Event<DamageEvent> {
        EVENT_STORAGE(DamageEvent);
        DamageResult result;
    };
}

#endif //SHAPESPACE_EVENTS_H
