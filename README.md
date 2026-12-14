# Shapes in Space 2

![title screen](assets/shapesinspace2.png)

A top-down, 2D, bullet-hell video game created for my C++ course. **The game is not finished** (may be completed at a later date). Original game can be found at: https://github.com/reverset/apfinalproject

# Compiling and Running
I have written a python script to build and run the project with cmake in release mode. Try running:
```bash
python3 build_and_run.py
```
Otherwise, you can build the project as such:

```bash
cmake -S . -B build/ -DCMAKE_BUILD_TYPE=Release
cmake --build build --config release
```

and then run it with:
```bash
build/shapespace
```
or if you are on Windows
```bash
build\Release\shapespace.exe
```

## Features
- Powerups
- 2 Enemies
- 1 boss

## Art
Most of the art is public domain with a few assets made by some of my friends.

## Technology Used
- **Raylib 6.0** for rendering, asset loading, input, and playing sounds.
- **EnTT** provides a structure for managing entities with components and registering systems for behavior.
- **C++23** for some 'modern' code.

# Screenshots
![The eel enemy](screenshots/eel.png)
![The eel and square](screenshots/eel_and_square.png)
![Powerup screen](screenshots/powerups.png)
![worm suffocate attack](screenshots/worm_circle.png)
![worm star rain attack](screenshots/worm_star_rain.png)
![Mr P's Power powerup](screenshots/mrpower.png)
