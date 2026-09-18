#include <iostream>

#include "engine/standardcomponents.h"
#include "engine/universe.h"

int main() {

    Universe::init(640, 360, "Shape Space", [&] {
        RenderingSystems::registerAll();

        TextureResource* resource = TextureResource::generate([] {
            const auto rtex = LoadRenderTexture(16, 16);
            BeginTextureMode(rtex);

            DrawRectangle(0, 0, 16, 16, WHITE);

            EndTextureMode();

            return rtex;
        });

        Universe::makeEntity(
            Sprite(resource),
            RenderLayer(0),
            Transform2d()
        );

    }, [] {});

    return 0;
}
