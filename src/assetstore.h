//
// Created by seb on 10/29/26.
//

#ifndef SHAPESPACE_ASSETSTORE_H
#define SHAPESPACE_ASSETSTORE_H
#include "engine/universe.h"

#endif //SHAPESPACE_ASSETSTORE_H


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
    }

    inline TextureResource* getBlankTexture() {
        return *Universe::getResourceManager()->getResource<TextureResource>("blank");
    }
};