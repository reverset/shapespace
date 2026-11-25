#ifndef SHAPESPACE_ASSETSTORE_H
#define SHAPESPACE_ASSETSTORE_H

#include "engine/universe.h"

namespace AssetStore {
    inline void init() {
        const auto man = Universe::getResourceManager();

        man->registerResource(
            "blank",
            TextureResource::generate([] {
                const auto rtex = LoadRenderTexture(16, 16);
                BeginTextureMode(rtex);

                DrawRectangle(0, 0, 16, 16, WHITE);

                EndTextureMode();

                return rtex;
        }));

        man->registerResource(
            "bullet",
            new TextureResource("bullet.png")
        );

        man->registerResource(
            "eel",
            new TextureResource("eel1.png")
        );
    }

    inline TextureResource* getBlankTexture() {
        return *Universe::getResourceManager()->getResource<TextureResource>("blank");
    }

    inline TextureResource* getBulletTexture() {
        return *Universe::getResourceManager()->getResource<TextureResource>("bullet");
    }

    inline TextureResource* getEelTexture() {
        return *Universe::getResourceManager()->getResource<TextureResource>("eel");
    }
};

#endif //SHAPESPACE_ASSETSTORE_H
