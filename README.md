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

The fur system uses several layers to create a dense and natural-looking coat:

- **Undercoat** — provides the base volume and reduces visible gaps.
- **Main fur layer** — creates the primary fluffy appearance.
- **Additional fur layer** — improves coverage and visual detail.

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
- **GLFW** — window management and input.
- **GLAD** — OpenGL function loading.
- **GLM** — mathematical operations and transformations.

## Project Structure

```text
OpenGL_FurHamster/
│
├── README.md
├── OpenGL_FurHamster.slnx
│
└── OpenGL_FurHamster/
    ├── OpenGL_FurHamster.cpp
    ├── OpenGL_FurHamster.vcxproj
    └── OpenGL_FurHamster.vcxproj.filters
```

## Requirements

- Windows
- Visual Studio
- C++20 compatible compiler
- OpenGL
- GLFW
- GLAD
- GLM

## Build and Run

1. Clone or download this repository.
2. Open `OpenGL_FurHamster.slnx` in Visual Studio.
3. Configure the required libraries.
4. Select `Release | x64`.
5. Build the project.
6. Run the generated executable.

## About

Fur Hamster is a 3D graphics project focused on creating a soft, detailed, and interactive furry character.

The main emphasis is on fur distribution, individual hair geometry, lighting, and the appearance of the model from different viewing angles.
