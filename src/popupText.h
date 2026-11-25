#ifndef SHAPESPACE_DAMAGENUM_H
#define SHAPESPACE_DAMAGENUM_H

#include "engine/ecslayer.h"
#include "engine/resource.h"
#include "engine/universe.h"

namespace UtiltiyEntities {
    enum class PopupStyle {
        Pop,
    };

    struct PopupText {
        std::string text;
        FontConfig font;
        PopupStyle style = PopupStyle::Pop;
        Color tint = WHITE;
        Timestamp spawnTime = Timestamp::now();
    };

    void registerAll();
}

namespace EntityDB {


    Entity popupText(const std::string& text, const FontConfig& config, Vec2 position, Color tint = WHITE, UtiltiyEntities::PopupStyle style = UtiltiyEntities::PopupStyle::Pop);
}

#endif //SHAPESPACE_DAMAGENUM_H
