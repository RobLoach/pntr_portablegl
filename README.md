# pntr_portablegl

Use the OpenGL-ish API, [PortableGL](https://github.com/rswinkle/PortableGL), from [pntr](https://github.com/robloach/pntr).

## Example

[![Example 2 Screenshot](examples/ex2.png)](examples/ex2.c)
[![Example 3 Screenshot](examples/ex3.png)](examples/ex3.c)

## Usage

pntr_portablegl is a header-only library. Include [pntr](https://github.com/robloach/pntr) first, and define `PNTR_PORTABLEGL_IMPLEMENTATION` in one source file:

``` c
#define PNTR_IMPLEMENTATION
#include "pntr.h"

#define PNTR_PORTABLEGL_IMPLEMENTATION
#include "pntr_portablegl.h"

int main(void) {
    pntr_image* image = pntr_gen_image_color(640, 480, PNTR_BLACK);
    glContext* context = pntr_load_glContext(image);

    // Draw with PortableGL into the image
    glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    pntr_save_image(image, "output.png");

    pntr_unload_glContext(context);
    pntr_unload_image(image);
    return 0;
}
```

PortableGL is included from `vendor/portablegl`, a git submodule, so clone with `--recursive`, or run `git submodule update --init`.

### Configuration

Define these before including `pntr_portablegl.h`:

| Define | Description |
| --- | --- |
| `PNTR_PORTABLEGL_IMPLEMENTATION` | Include the implementation, in one source file |
| `PNTR_PORTABLEGL_H` | Path to `portablegl.h`, defaults to `./vendor/portablegl/portablegl.h` |
| `PNTR_PORTABLEGL_API` | Function declaration prefix, defaults to `PNTR_API` |
| `PGL_MALLOC`, `PGL_REALLOC`, `PGL_FREE` | PortableGL's allocators, default to pntr's |

PortableGL's types are prefixed with `pgl_`, like `pgl_vec4`. Its pixel format follows pntr's `PNTR_PIXELFORMAT_RGBA` or `PNTR_PIXELFORMAT_ARGB`.

## Build

The examples run with [pntr_app](https://github.com/robloach/pntr_app). Pick a platform with `RAYLIB`, `CLI`, `LIBRETRO` or `WEB`, and the example with `EXAMPLE`:

``` sh
git clone --recursive https://github.com/robloach/pntr_portablegl.git
cd pntr_portablegl
cmake -B build -DRAYLIB=ON -DEXAMPLE=ex3
cmake --build build
cd build
./pntr_portablegl_raylib
```

For the web, configure with `emcmake cmake -B build -DRAYLIB=OFF -DWEB=ON`.

## API

``` c
glContext* pntr_load_glContext(pntr_image* dst);
void pntr_unload_glContext(glContext* context);
bool pntr_set_glContext_image(glContext* context, pntr_image* dst);
GLuint pntr_load_glTexture(pntr_image* image);
void pntr_unload_glTexture(GLuint texture);
```

See [PortableGL](https://github.com/rswinkle/PortableGL) for how to use the `glContext`.

## License

Unless stated otherwise, all works are:

- Copyright (c) 2024 [Rob Loach](https://robloach.net)

... and licensed under:

- [MIT License](LICENSE)
