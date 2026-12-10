# Fur Hamster

An interactive fluffy 3D hamster created with C++20 and OpenGL.

The project demonstrates procedural 3D modeling, multi-layer fur generation, individual fur strands, interactive camera controls, and soft lighting.

## Preview

### Front View

![Hamster - Front View](screenshots/hamster-front.png)

### Side View

![Hamster - Side View](screenshots/hamster-side.png)

### Back View

![Hamster - Back View](screenshots/hamster-back.png)

## Features

- Procedurally constructed 3D hamster model.
- Multi-layer fur rendering.
- Individual fur strands with adjustable geometry.
- Dense undercoat for a soft and fluffy appearance.
- Adjustable fur density and length.
- Four fur color modes.
- Soft lighting with multiple light sources.
- Interactive camera rotation.
- Camera zoom.
- Detailed facial features, ears, cheeks, belly, and paws.

## Fur Rendering

The fur system uses three layers to create a dense and natural-looking coat:

- **Undercoat** — provides base volume and helps reduce visible gaps.
- **Middle layer** — builds up the main volume of the coat.
- **Outer layer** — creates the fluffy silhouette and improves surface detail.

Individual strands vary in length, direction, and shape to create a more natural appearance.

## Controls

| Action | Control |
|---|---|
| Rotate the hamster | Hold the left mouse button and drag |
| Zoom in and out | Mouse wheel |
| Increase fur density | `+` |
| Decrease fur density | `-` |
| Increase fur length | `]` |
| Decrease fur length | `[` |
| Change fur color | `1`, `2`, `3`, `4` |
| Reset settings | `R` |
| Close the application | `Esc` |

## Technologies

- **C++20** — programming language.
- **OpenGL** — real-time graphics rendering.
- **GLFW 3.5.1** — window management and input handling.
- **GLAD 2** — OpenGL function loading.
- **GLM** — vector and matrix mathematics.
- **Visual Studio 2026** — development environment.
- **MSVC v145** — C++ compiler toolset.

## Project Structure

The project is organized into separate modules to make the source code easier to maintain and extend.

```text
OpenGL_FurHamster/
│
├── README.md
├── OpenGL_FurHamster_2.slnx
│
├── include/
│   └── FurHamster.h
│
├── src/
│   ├── Application.cpp
│   ├── AppState.cpp
│   ├── CameraController.cpp
│   ├── FurGenerator.cpp
│   ├── FurRenderer.cpp
│   ├── HamsterGeometry.cpp
│   ├── ShaderProgram.cpp
│   └── main.cpp
│
├── OpenGL_FurHamster_2/
│   ├── OpenGL_FurHamster_2.vcxproj
│   └── OpenGL_FurHamster_2.vcxproj.filters
│
├── dependencies/
│   ├── glad/
│   │   ├── include/
│   │   └── src/
│   │       └── gl.c
│   │
│   ├── glfw/
│   │   ├── include/
│   │   └── lib-vc2026/
│   │       └── glfw3.lib
│   │
│   └── glm/
│       └── glm/
│
└── screenshots/
    ├── hamster-front.png
    ├── hamster-side.png
    └── hamster-back.png
```

## Requirements

- Windows 10 or Windows 11.
- Visual Studio 2026.
- Desktop development with C++ workload.
- MSVC v145 toolset.
- Windows SDK.
- x64 target platform.

### Dependencies

The project uses the following libraries:

- **GLFW 3.5.1** — window creation and input handling.
- **GLAD 2** — loading OpenGL functions.
- **GLM** — mathematical operations and 3D transformations.
- **OpenGL** — graphics rendering through the Windows system library `opengl32.lib`.

GLAD is compiled from `gl.c`. GLM is a header-only library and does not require a separate build step.

## Build and Run

1. Clone or download this repository.
2. Make sure the required dependencies are available in the `dependencies/` directory.
3. Open `OpenGL_FurHamster_2.slnx` in Visual Studio 2026.
4. Select the `Release` configuration and `x64` platform.
5. Build the solution using **Build → Build Solution**.
6. Run the generated executable from the `x64/Release` output directory.

The project should use relative paths to its dependencies instead of machine-specific directories. If Visual Studio cannot find a header or library, check the **Additional Include Directories** and **Additional Library Directories** project settings.

## About

Fur Hamster is a standalone 3D graphics project focused on creating a soft, detailed, and interactive furry character.

Its main focus is the procedural distribution of fur, geometry of individual strands, layered rendering, lighting, and the appearance of the model from different viewing angles.
