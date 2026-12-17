# Tin

Tin Engine is a 3D OpenGL game engine written in C++23 made for learning purposes\
Currently in very early stages of development

Engine dependencies:

- **[GLFW](https://github.com/glfw/glfw)** - creating and managing a window
- **[glad](https://github.com/Dav1dde/glad)** - loading OpenGL functions
- **[glm](https://github.com/g-truc/glm)** - vector and matrix math
- **[EnTT](https://github.com/skypjack/entt)** - entity component system
- **[stb image](https://github.com/nothings/stb/blob/master/stb_image.h)** - loading images
- **[stb image write](https://github.com/nothings/stb/blob/master/stb_image_write.h)** - writing images
- **[miniaudio](https://github.com/mackron/miniaudio)** - audio

Editor dependencies:

- **[Dear ImGui](https://github.com/ocornut/imgui)** - editor UI
- **[IconsFontAwesome7.h](https://github.com/juliettef/IconFontCppHeaders)** - loading font awesome icons

## Current features

- Entity component system using EnTT
  - Components: identity, relationship, directionallight, transform, meshrenderer
- Renderer
  - Extremely basic lighting
    - Only directional lights right now
    - Using the phong lighting model
  - Cubemap skybox
