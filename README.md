# Xenon2000

A 2D space shooter game and game engine developed in C++ as part of the Advanced Game Programming Topics and Computer Graphics courses.

The project recreates the core mechanics of a vertical scrolling space shooter, while implementing a small game engine using SDL3, OpenGL and Box2D.

## Technologies

- **C++17** — Main programming language.
- **SDL3** — Window management, input and gamepad support.
- **OpenGL 3.3 Core** — Hardware-accelerated 2D rendering.
- **GLAD** — OpenGL function loading.
- **GLM** — Mathematics and transformations.
- **Box2D 3.x** — Physics and collision detection.
- **CMake** — Build system.
- **vcpkg** — Dependency management.

## Features

- Separate Engine and Game libraries/targets.
- Abstract renderer with an OpenGL implementation.
- Texture loading and resource caching.
- Sprite sheet animation.
- Transparency using magenta color-key conversion.
- Orthographic projection and sprite transformations.
- Player movement and rotation.
- Keyboard and gamepad input.
- Player projectiles.
- Multiple enemy types with animated sprites.
- Enemy projectiles that target the player.
- Collision detection using Box2D.
- Fixed-timestep physics simulation.
- Explosion animations.
- Player health, temporary invulnerability and Game Over state.
- Restart functionality.
- Scrolling starfield with two parallax layers.
- Resizable game window.

## Project structure

```text
Xenon2000/
├── Assets/                 # Game textures and sprite sheets
├── Engine/
│   ├── include/engine/     # Public engine headers
│   └── src/                # Engine implementation
├── Game/
│   ├── include/game/       # Game headers
│   └── src/                # Game implementation
├── docs/                   # Project documentation
├── CMakeLists.txt
├── CMakePresets.json
├── vcpkg.json
└── vcpkg-configuration.json
```

The Engine handles window management, rendering, input, resources and physics. The Game contains the gameplay logic and uses the Engine's public interfaces.

## Controls

| Action | Keyboard | Gamepad |
|---|---|---|
| Move | W, A, S, D or arrow keys | Left analog stick or D-pad |
| Shoot | Space | South button |
| Exit | Escape | — |
| Restart after Game Over | R | — |

## Requirements

For Windows:

- Windows 10 or Windows 11.
- Git.
- CMake 3.25 or newer.
- Visual Studio with the C++ development tools, or another compatible MSVC environment.
- Ninja (for the Ninja build configuration).
- vcpkg.

The project uses the vcpkg manifest to install its dependencies automatically.

## Installation

### 1. Clone the repository

```powershell
git clone https://github.com/RenatoGomes2232863/Xenon2000.git
cd Xenon2000
```

### 2. Install vcpkg

If vcpkg is not already installed:

```powershell
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
```

Set the `VCPKG_ROOT` environment variable to the vcpkg installation directory.

For example, if vcpkg is installed at `C:\Development\vcpkg`:

```powershell
[Environment]::SetEnvironmentVariable(
    "VCPKG_ROOT",
    "C:\Development\vcpkg",
    "User"
)
```

Restart the terminal after setting the variable.

## Building the project

Two Windows build configurations are provided.

### Option A — Visual Studio 2022

Open **Developer PowerShell for VS 2022**.

From the project root:

```powershell
cmake --preset windows-msvc
cmake --build --preset debug
```

The executable is generated at:

```text
out/build/windows-msvc/Game/Debug/Xenon2000.exe
```

### Option B — Visual Studio 2026 with Ninja

Open an **x64 Native Tools Command Prompt** or an appropriately configured x64 Developer PowerShell for Visual Studio 2026.

Make sure CMake, Ninja and the x64 MSVC compiler are available.

From the project root:

```powershell
cmake --preset windows-ninja
cmake --build --preset debug-ninja
```

The executable is generated at:

```text
out/build/windows-ninja/Game/Xenon2000.exe
```

### Dependencies

The following dependencies are declared in `vcpkg.json` and installed automatically during CMake configuration:

- SDL3
- GLAD
- GLM
- Box2D

No manual installation of these libraries should be necessary when the vcpkg configuration is correct.

## Running the game

Run the executable from the project root directory so that the relative `Assets/` paths resolve correctly.

For Visual Studio 2022:

```powershell
.\out\build\windows-msvc\Game\Debug\Xenon2000.exe
```

For Visual Studio 2026 with Ninja:

```powershell
.\out\build\windows-ninja\Game\Xenon2000.exe
```

## Assignment

Made by:
Renato Gomes - 2023147765

Developed for the joint project of Advanced Game Programming Topics and Computer Graphics.

Assignment specification:

https://gustavo-reis.github.io/quarto-presentations/atgp/Projeto_Comum_P1_2026-27.html

## Repository

https://github.com/RenatoGomes2232863/Xenon2000