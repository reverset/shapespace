#ifndef SHAPESPACE_ASSETSTORE_H
#define SHAPESPACE_ASSETSTORE_H

#include "engine/resource.h"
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

        man->registerResource(
            "jetbrains-mono-bold-italic",
            new TextFont("fonts/jetbrainsmono/fonts/ttf/JetBrainsMono-BoldItalic.ttf")
        );

        man->registerResource(
            "ship9",
            new TextureResource("kenny/space-shooter-extension/PNG/Sprites/Ships/spaceShips_009.png")
        );

        man->registerResource(
            "galaxy-background",
            new TextureResource("kenny/skyboxes-space/skybox-space-band.png")
        );

        man->registerResource(
            "heart",
            new TextureResource("heart.png")
        );

        man->registerResource(
            "health-overlay",
            TextureResource::generate([] {
                const auto rtex = LoadRenderTexture(16, 16);
                const auto heart = *Universe::getResourceManager()->getResource<TextureResource>("heart");

                BeginTextureMode(rtex);

                DrawTexture(*heart->getTexture(), 0, 0, WHITE);

                EndTextureMode();

                return rtex;
            })
        );

        man->registerResource(
            "square-enemy-shader",
            new FragmentShader("shaders/square_enemy.frag")
        );

        man->registerResource(
            "post-process-shader",
            new FragmentShader("shaders/post_process.frag")
        );

        man->registerResource(
            "boss-indicator-shader",
            new FragmentShader("shaders/boss_indicator.frag")
        );

        man->registerResource(
            "worm-body",
            new TextureResource("worm/wormb1.png")
        );

        man->registerResource(
            "worm-face",
            new TextureResource("worm/wormf1.png")
        );

        man->registerResource(
            "worm-pupil",
            new TextureResource("worm/wormP1.png")
        );

        man->registerResource(
            "worm-pupil-dead",
            new TextureResource("worm/wormP2.png")
        );

        man->registerResource(
            "worm-tail",
            new TextureResource("worm/wormT1.png")
        );


        man->registerResource(
            "star",
            new TextureResource("star.png")
        );

        man->registerResource(
            "hit",
            new SoundResource("kenny/impact-sounds/footstep_concrete_004.ogg")
        );

        man->registerResource(
            "punch-medium",
            new SoundResource("kenny/impact-sounds/impactPunch_medium_003.ogg")
        );

        man->registerResource(
            "inventory-panel",
            TextureResource::generate([] {
                const auto rtex = LoadRenderTexture(460, 210);
                SetTextureFilter(rtex.texture, TEXTURE_FILTER_POINT);
                return rtex;
            })
        );

        man->registerResource(
            "boom",
            new SoundResource("freesound/boom/boom.wav")
        );

        man->registerResource(
            "boom2",
            new SoundResource("freesound/boom2/boom2.wav")
        );

        man->registerResource(
            "blahaj",
            new TextureResource("blahaj.png")
        );

        man->registerResource(
            "boss-coming-indicator",
            TextureResource::generate([] {
                const auto rtex = LoadRenderTexture(450, 32);
                SetTextureFilter(rtex.texture, TEXTURE_FILTER_POINT);
                BeginTextureMode(rtex);

                DrawRectangle(0, 0, rtex.texture.width, rtex.texture.height, RED);

                EndTextureMode();
                return rtex;
            })
        );

        man->registerResource(
            "squiggy",
            new TextureResource("squiggy.png")
        );

        man->registerResource(
            "bolt1",
            new TextureResource("bolts/bolt1.png")
        );

        man->registerResource(
            "splash",
            new TextureResource("shapesinspace2.png")
        );

        man->registerResource(
            "space-station",
            new TextureResource("kenny/space-shooter-extension/PNG/Sprites/Station/spaceStation_018.png")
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

    inline TextFont* getJetbrainsMonoBoldItalic() {
        return *Universe::getResourceManager()->getResource<TextFont>("jetbrains-mono-bold-italic");
    }

    inline TextureResource* getShip9Texture() {
        return *Universe::getResourceManager()->getResource<TextureResource>("ship9");
    }

    inline TextureResource* getGalaxyBackgroundTexture() {
        return *Universe::getResourceManager()->getResource<TextureResource>("galaxy-background");
    }

    inline TextureResource* getHeartTexture() {
        return *Universe::getResourceManager()->getResource<TextureResource>("heart");
    }

    inline TextureResource* getHeartOverlayTexture() {
        return *Universe::getResourceManager()->getResource<TextureResource>("health-overlay");
    }

    inline FragmentShader* getSquareEnemyShader() {
        return *Universe::getResourceManager()->getResource<FragmentShader>("square-enemy-shader");
    }

    inline FragmentShader* getPostProcessShader() {
        return *Universe::getResourceManager()->getResource<FragmentShader>("post-process-shader");
    }

    inline TextureResource* getWormBodyTexture() {
        return *Universe::getResourceManager()->getResource<TextureResource>("worm-body");
    }

    inline TextureResource* getWormFaceTexture() {
        return *Universe::getResourceManager()->getResource<TextureResource>("worm-face");
    }

    inline TextureResource* getWormPupilTexture() {
        return *Universe::getResourceManager()->getResource<TextureResource>("worm-pupil");
    }

    inline TextureResource* getWormPupilDeadTexture() {
        return *Universe::getResourceManager()->getResource<TextureResource>("worm-pupil-dead");
    }

    inline TextureResource* getWormTailTexture() {
        return *Universe::getResourceManager()->getResource<TextureResource>("worm-tail");
    }

    inline TextureResource* getStarTexture() {
        return *Universe::getResourceManager()->getResource<TextureResource>("star");
    }

    inline SoundResource* getHitSound() {
        return *Universe::getResourceManager()->getResource<SoundResource>("hit");
    }

    inline SoundResource* getPunchSound() {
        return *Universe::getResourceManager()->getResource<SoundResource>("punch-medium");
    }

    inline TextureResource* getInventoryPanelTexture() {
        return *Universe::getResourceManager()->getResource<TextureResource>("inventory-panel");
    }

    inline SoundResource* getBoomSound() {
        return *Universe::getResourceManager()->getResource<SoundResource>("boom");
    }

    inline SoundResource* getBoom2Sound() {
        return *Universe::getResourceManager()->getResource<SoundResource>("boom2");
    }

    inline TextureResource* getBlahaj() {
        return *Universe::getResourceManager()->getResource<TextureResource>("blahaj");
    }

    inline TextureResource* getBossComingIndicator() {
        return *Universe::getResourceManager()->getResource<TextureResource>("boss-coming-indicator");
    }

    inline FragmentShader* getBossIndicatorShader() {
        return *Universe::getResourceManager()->getResource<FragmentShader>("boss-indicator-shader");
    }

    inline TextureResource* getSquiggy() {
        return *Universe::getResourceManager()->getResource<TextureResource>("squiggy");
    }

    inline TextureResource* getBolt1() {
        return *Universe::getResourceManager()->getResource<TextureResource>("bolt1");
    }

    inline TextureResource* getSplash() {
        return *Universe::getResourceManager()->getResource<TextureResource>("splash");
    }

    inline TextureResource* getSpaceStation() {
        return *Universe::getResourceManager()->getResource<TextureResource>("space-station");
    }
};

#endif //SHAPESPACE_ASSETSTORE_H
