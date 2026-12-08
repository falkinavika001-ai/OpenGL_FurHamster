# Fur Hamster

A fluffy 3D hamster created with C++ and OpenGL.

The project demonstrates procedural 3D modeling, multi-layer fur rendering, interactive controls, and soft lighting.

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
- Multiple fur color options.
- Soft lighting with multiple light sources.
- Interactive camera rotation.
- Camera zoom.
- Detailed facial features, ears, cheeks, belly, and paws.

## Fur Rendering

The fur system uses three layers to create a dense and natural-looking coat:

- **Undercoat** — provides base volume and reduces visible gaps.
- **Main fur layer** — creates the primary fluffy appearance.
- **Additional fur layer** — improves surface coverage and visual detail.

Individual strands vary in length, direction, and appearance to create a more natural surface.

## Controls

| Action | Control |
|---|---|
| Rotate the hamster | Hold left mouse button and drag |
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
- **OpenGL** — graphics rendering.
- **GLFW 3.5.1** — window management and input handling.
- **GLAD 2** — OpenGL function loading.
- **GLM** — mathematical operations and 3D transformations.

## Project Structure

```text
OpenGL_FurHamster/
│
├── README.md
├── OpenGL_FurHamster.slnx
├── screenshots/
│   ├── hamster-front.png
│   ├── hamster-side.png
│   └── hamster-back.png
│
└── OpenGL_FurHamster/
    ├── OpenGL_FurHamster.cpp
    ├── OpenGL_FurHamster.vcxproj
    ├── OpenGL_FurHamster.vcxproj.filters
    │
    └── dependencies/
        ├── glad/
        │   ├── include/
        │   └── src/
        │       └── gl.c
        │
        ├── glfw/
        │   ├── include/
        │   └── lib-vc2026/
        │       └── glfw3.lib
        │
        └── glm/
            └── glm/
```

## Requirements

- Windows 10 or Windows 11.
- Visual Studio 2026.
- Desktop development with C++ workload.
- MSVC v145 toolset.
- Windows SDK.

All required third-party libraries are included in the repository. No separate library downloads are required.

## Build and Run

1. Clone or download this repository.
2. Open `OpenGL_FurHamster.slnx` in Visual Studio.
3. Select the `Release` configuration and `x64` platform.
4. Build the solution using **Build → Build Solution**.
5. Run `OpenGL_FurHamster.exe` from the generated `x64/Release` directory.

The project uses relative dependency paths, so it can be placed in any directory without manually changing library paths.

## About

Fur Hamster is a 3D graphics project focused on creating a soft, detailed, and interactive furry character.

The main emphasis is on fur distribution, individual hair geometry, lighting, and the appearance of the model from different viewing angles.
