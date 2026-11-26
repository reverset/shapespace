#ifndef SHAPESPACE_PAUSEMENU_H
#define SHAPESPACE_PAUSEMENU_H
#include "ui/ui.h"

namespace PauseMenu {
    struct PauseMenu {
        double resumeTimeScale = 1.0f;

        bool closing = false;
        float openness = 0.0f;

        UI::Input input;
    };

    bool isOpen();
    void open();
    void close();
}

namespace PauseMenuSystems {
    void registerAll();
}

#endif //SHAPESPACE_PAUSEMENU_H
