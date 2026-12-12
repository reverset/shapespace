cmake_minimum_required(VERSION 3.3...4.3)
project(shapespace)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 99)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

set(GLFW_BUILD_X11 ON CACHE BOOL "" FORCE)
set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE) # consider testing later

FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 6.0
        GIT_SHALLOW TRUE
        SYSTEM
        EXCLUDE_FROM_ALL
)

FetchContent_Declare(
        EnTT
        GIT_REPOSITORY https://github.com/skypjack/entt.git
        GIT_TAG v4.0.0
        GIT_SHALLOW TRUE
        SYSTEM
        EXCLUDE_FROM_ALL
)

FetchContent_MakeAvailable(raylib EnTT)

add_executable(shapespace
        src/main.cpp
        src/engine/randomGen.cpp
        src/engine/randomGen.h
        src/engine/vec.h
        src/engine/util.h
        src/engine/inputsys.h
        src/engine/universe.cpp
        src/engine/universe.h
        src/engine/logging.h
        src/engine/renderutil.h
        src/engine/resource.h
        src/engine/timer.h
        src/engine/anim.h
        src/engine/event.h
        src/engine/Files.h
        src/engine/ECS.h
        src/engine/standardcomponents.h
        src/assetstore.h
        src/entities.h
        src/player.h
        src/combat/components.cpp
        src/combat/components.h
        src/combat/types.h
        src/engine/assert.h
        src/engine/geometry.h
        src/combat/resolve.h
        src/enemies/basicEnemy/BasicEnemy.cpp
        src/enemies/basicEnemy/BasicEnemy.h
        src/enemies/enemies.h
        src/enemies/enemyUtils.h
        src/enemies/eel/eel.cpp
        src/enemies/eel/eel.h
        src/popupText.cpp
        src/popupText.h
        src/engine/particles.cpp
        src/engine/particles.h
        src/particlePresets.h
        src/combat/resolve.cpp
        src/hud/playerHud.cpp
        src/hud/playerHud.h
        src/engine/screenspace.h
        src/combat/events.h
        src/engine/shake.h
        src/combat/spawners.h
        src/enemies/worm/worm.cpp
        src/enemies/worm/worm.h
        src/hud/components.h
        src/scenes/defeat.cpp
        src/scenes/defeat.h
        src/scenes/scenes.cpp
        src/scenes/scenes.h
        src/combat/projectiles/starbullet.cpp
        src/combat/projectiles/starbullet.h
        src/scenes/gameScene.cpp
        src/scenes/gameScene.h
        src/scenes/titleScreen.cpp
        src/scenes/titleScreen.h
        src/powerups/powerups.cpp
        src/powerups/powerups.h
        src/combat/stats.h
        src/powerups/healthregen.h
        src/combat/stats.cpp
        src/engine/audio.h
        src/inventory/inventory.cpp
        src/inventory/inventory.h
        src/ui/ui.cpp
        src/ui/ui.h
        src/powerups/resistance.h
        src/scenes/pauseMenu.cpp
        src/scenes/pauseMenu.h
        src/combat/GameSpawner.cpp
        src/combat/GameSpawner.h
        src/powerups/strength.h
        src/powerups/blahaj.cpp
        src/powerups/blahaj.h
        src/player.cpp
        src/powerups/squiggy.cpp
        src/powerups/squiggy.h
        src/enemies/enemies.cpp
        src/combat/projectiles/boltbullet.cpp
        src/combat/projectiles/boltbullet.h
        src/cinematic.h
        src/cameraController.cpp
        src/cameraController.h
        src/debugEntity.cpp
        src/debugEntity.h
        src/powerups/powerupSelect.cpp
        src/powerups/powerupSelect.h
        src/powerups/mrpower.h
        src/powerups/mrpower.cpp
)

target_include_directories(shapespace PRIVATE src)

target_link_libraries(shapespace PRIVATE raylib EnTT)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_libraries(shapespace PRIVATE stdc++exp)
endif()

if(WIN32)
    target_sources(shapespace PRIVATE src/winmain.cpp)
    # Hide the console window for Release builds.
    set_target_properties(shapespace PROPERTIES
            WIN32_EXECUTABLE $<CONFIG:Release>
    )
endif()


if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/assets")
    add_custom_target(sync_assets ALL
            COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:shapespace>/assets"
            COMMENT "Syncing assets"
            VERBATIM
    )
    add_dependencies(shapespace sync_assets)
endif()
