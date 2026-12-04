# pntr_portablegl

Use the OpenGL-ish API, [PortableGL](https://github.com/rswinkle/PortableGL), from [pntr](https://github.com/robloach/pntr).

## Example

[![Example 2 Screenshot](examples/ex2.png)](examples/ex2.c)
[![Example 3 Screenshot](examples/ex3.png)](examples/ex3.c)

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
