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

        man->registerResource(
            "jetbrains-mono-regular",
            new TextFont("fonts/jetbrainsmono/fonts/ttf/JetBrainsMono-Regular.ttf")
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

    inline TextFont* getJetbrainsMonoRegular() {
        return *Universe::getResourceManager()->getResource<TextFont>("jetbrains-mono-regular");
    }
};

#endif //SHAPESPACE_ASSETSTORE_H
