#include "universe.h"

#include <functional>
#include <deque>

#include "raylib.h"
#include "inputsys.h"

#include "ECS.h"
#include "event.h"
#include "particles.h"
#include "shake.h"

namespace Universe {
    static std::deque<std::function<void()>> deferredActions;

    static RenderTexture2D worldTexture; // the world before post processing
    static RenderTexture2D screenTexture;

    static FragmentShader* postProcessShader = nullptr;

    // ECSLayer::ECSManager ecsManager;

    Input input;

    bool isProcessing = false;
    bool cameraShakeAllowed = true;

    int resolutionX, resolutionY;

    float renderResolutionScale = 1.0f;

    bool fpsVisible = false;

    void setFpsVisible(const bool fps) {
        fpsVisible = fps;
    }

    bool isFpsVisible() {
        return fpsVisible;
    }

    int getResolutionX() {
        return resolutionX;
    }

    int getResolutionY() {
        return resolutionY;
    }

    bool isBusy() {
        return isProcessing;
    }

    Camera2D camera;

    bool shutdown = false;

    void requestShutdown() {
        shutdown = true;
    }

    double gameTime = 0.0;
    double timeScale = 1.0;
    ResourceManager* resourceManager;

    static Shake cameraShake = { .decayPerSecond = 1 };

    Input *getInputManager() {
        return &input;
    }

    static void updateRenderResolutionScalingFactor() {
        renderResolutionScale = std::min(
            static_cast<float>(GetScreenWidth())/static_cast<float>(screenTexture.texture.width),
            static_cast<float>(GetScreenHeight())/static_cast<float>(screenTexture.texture.height)
        );
    }

    [[nodiscard]] float getResolutionScalingFactor() {
        return renderResolutionScale;
    }

    void defer(const std::function<void()> &f) {
        deferredActions.push_back(f);
    }

    void resetWorld(std::function<void()> setup) {
        if (isBusy()) {
            defer([setup] { resetWorld(setup); });
            return;
        }

        deferredActions.clear();
        Events::clearAllListeners();
        ECS::registry.clear();
        Particles::clear();

        deferredActions.clear();

        if (setup) setup();
    }

    static void runDeferred() {
        onFinalFrameUpdate.tick();

        while (!deferredActions.empty()) {
            auto action = std::move(deferredActions.front());
            deferredActions.pop_front();
            action();
        }
    }

    void setPostProcessShader(FragmentShader* shader) {
        postProcessShader = shader;
    }

    static void drawPostProcessedWorld() {
        const bool hasShader = postProcessShader != nullptr && postProcessShader->isLoaded();

        const auto width = static_cast<float>(worldTexture.texture.width);
        const auto height = static_cast<float>(worldTexture.texture.height);

        ClearBackground(BLACK);

        BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
        if (hasShader) postProcessShader->begin();

        DrawTextureRec(worldTexture.texture, {0, 0, width, -height}, {0, 0}, WHITE);

        if (hasShader) postProcessShader->end();
        EndBlendMode();
    }

    static void renderAll() {
        prepaint.tick();

        BeginTextureMode(worldTexture);

        ClearBackground(DARKGRAY);

        bool shookCamera = false;
        const auto originalCameraTarget = Vec2(camera.target);
        if (cameraShakeAllowed) {
            const auto shakeOffset = cameraShake.offset(6);
            camera.target = originalCameraTarget + Vec2(shakeOffset);

            shookCamera = true;
        }

        BeginMode2D(camera);
        if (shookCamera) camera.target = originalCameraTarget;

        onEarlyRender2d.tick(); // more of a temporary solution.
        onRender2d.tick();
        onLateRender2d.tick();

        EndMode2D();

        EndTextureMode();

        BeginTextureMode(screenTexture);

        drawPostProcessedWorld();

        onRenderUi.tick();

        // DrawRectangle(0, 0, 150, 50, Fade(BLACK, 0.8));
        if (fpsVisible) DrawFPS(15, 40);
        // DrawText(GameUtil::fmt("entities: %d", getEntityStorage().size()).c_str(), 15, 35, 20, WHITE);

        EndTextureMode();

        BeginDrawing();
        ClearBackground(BLACK);

        const float scale = getResolutionScalingFactor();

        const auto width = static_cast<float>(GetScreenWidth());
        const auto height = static_cast<float>(GetScreenHeight());

        const auto renderWidth = static_cast<float>(screenTexture.texture.width);
        const auto renderHeight = static_cast<float>(screenTexture.texture.height);

        BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
        DrawTexturePro(
            screenTexture.texture,
            {0, 0, renderWidth, -renderHeight},
            {
                (width - renderWidth * scale) * 0.5f,
                (height - renderHeight * scale) * 0.5f,
                renderWidth * scale,
                renderHeight * scale
            },
            {0, 0},
            0.0f,
            WHITE
        );
        EndBlendMode();

        EndDrawing();
    }

    static void updateAll() {
        onUpdate.tick();
        onLateUpdate.tick();

        onIrregularUpdate.tick(getGameTime());

        cameraShake.update(GetFrameTime()); // scaled time doesn't work well
    }

    static void deInit(const std::function<void()>& stop) {
        Logging::log("Shutting down...");

        onDeInit.tick();

        ECS::registry.clear();

        delete resourceManager;

        stop();

        UnloadRenderTexture(worldTexture);
        UnloadRenderTexture(screenTexture);
        CloseAudioDevice();
        CloseWindow();
    }

    static void runBlocking() {
        while (!WindowShouldClose() && !shutdown) {
            isProcessing = true;
            updateAll();
            renderAll();
            isProcessing = false;
            runDeferred();

            if (IsWindowResized()) {
                updateRenderResolutionScalingFactor();
            }
            gameTime += getScaledDeltaTime();
        }
    }

    void init(const int width, const int height, const char* title, const std::function<void()>& start, const std::function<void()>& stop, const int renderWidth, const int renderHeight) {
        resolutionX = width;
        resolutionY = height;

        camera = {
            .offset = {static_cast<float>(renderWidth)*0.5f, static_cast<float>(renderHeight)*0.5f},
            .target = {0, 0},
            .rotation = 0.0f,
            .zoom = 1.0f,
        };

        resourceManager = new ResourceManager;

        RandomGen::init();

        SetConfigFlags(FLAG_WINDOW_ALWAYS_RUN | FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
        InitWindow(width, height, title);
        InitAudioDevice();
        SetExitKey(0);

        worldTexture = LoadRenderTexture(renderWidth, renderHeight);
        SetTextureFilter(worldTexture.texture, TEXTURE_FILTER_BILINEAR);
        SetTextureWrap(worldTexture.texture, TEXTURE_WRAP_CLAMP);
        screenTexture = LoadRenderTexture(renderWidth, renderHeight);
        updateRenderResolutionScalingFactor();

        start();

        runBlocking();
        deInit(stop);
    }

    Camera2D* getCamera() {
        return &camera;
    }

    double getTimeScale() {
        return timeScale;
    }

    void setTimeScale(const double scale) {
        timeScale = scale;
    }

    float getScaledDeltaTime() {
        return GetFrameTime() * static_cast<float>(timeScale);
    }

    double getGameTime() {
        return gameTime;
    }

    void addCameraShake(const float trauma) {
        cameraShake.add(trauma);
    }

    void allowCameraShake(const bool permission) {
        cameraShakeAllowed = permission;
    }

    bool isCameraShakeAllowed() {
        return cameraShakeAllowed;
    }

    void setVsync(const bool enabled) {
        if (enabled) {
            SetWindowState(FLAG_VSYNC_HINT);
        } else {
            ClearWindowState(FLAG_VSYNC_HINT);
        }
    }

    ResourceManager* getResourceManager() {
         return resourceManager;
    }

    int getRenderResolutionWidth() {
        return screenTexture.texture.width;
    }

    int getRenderResolutionHeight() {
        return screenTexture.texture.height;
    }
} // Universe
