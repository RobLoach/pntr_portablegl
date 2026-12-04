#ifndef PNTR_PORTABLEGL_H__
#define PNTR_PORTABLEGL_H__

#ifndef PNTR_H__
#error "pntr_portablegl.h requires pntr.h to be included first"
#endif

#ifndef PGL_MALLOC
#define PGL_MALLOC(sz)      PNTR_MALLOC(sz)
#endif  // PGL_MALLOC

#ifndef PGL_REALLOC
#define PGL_REALLOC(p, sz)  PNTR_REALLOC((p), (sz))
#endif  // PGL_REALLOC

#ifndef PGL_FREE
#define PGL_FREE(p)         PNTR_FREE(p)
#endif  // PGL_FREE

// Prefix all types with 'pgl_'
#ifndef PGL_PREFIX_TYPES
#define PGL_PREFIX_TYPES
#endif

// Match pntr's pixel format, before PortableGL's types are defined
#ifdef PNTR_PIXELFORMAT_RGBA
    // Default
#elif defined(PNTR_PIXELFORMAT_ARGB)
    #if defined(SDL_BYTEORDER) && SDL_BYTEORDER == SDL_BIG_ENDIAN
        #define PGL_RGBA32
    #else
        #define PGL_ARGB32
    #endif
#endif

#ifndef PNTR_PORTABLEGL_H
#define PNTR_PORTABLEGL_H "./vendor/portablegl/portablegl.h"
#endif

#include PNTR_PORTABLEGL_H

#ifndef PNTR_PORTABLEGL_API
#define PNTR_PORTABLEGL_API PNTR_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Initialize the OpenGL context for the given destination image.
 *
 * @param dst The destination image to initialize the OpenGL context for.
 *
 * @return The initialized OpenGL context, or NULL on failure.
 *
 * @see init_glContext()
 */
PNTR_PORTABLEGL_API glContext* pntr_load_glContext(pntr_image* dst);

/**
 * Free the given OpenGL context, and all of its resources.
 *
 * The destination image the context was created with is not unloaded.
 *
 * @param context The OpenGL context to unload.
 *
 * @see free_glContext()
 */
PNTR_PORTABLEGL_API void pntr_unload_glContext(glContext* context);

/**
 * Point the given OpenGL context at a new destination image.
 *
 * Call this whenever the destination image is reallocated or resized, like after pntr_app_set_size(), as the context would otherwise keep drawing to the old image's memory. The context will also be made active.
 *
 * @param context The OpenGL context to update.
 * @param dst The new destination image.
 *
 * @return True on success, false otherwise.
 *
 * @see pglSetBackBuffer()
 * @see pglResizeFramebuffer()
 */
PNTR_PORTABLEGL_API bool pntr_set_glContext_image(glContext* context, pntr_image* dst);

/**
 * Load the given pntr_image into an OpenGL texture on the active context.
 *
 * The image's pixels are copied, so the image can be unloaded afterwards. The texture is left bound to GL_TEXTURE_2D, with GL_REPEAT wrapping, GL_LINEAR_MIPMAP_LINEAR minification and GL_LINEAR magnification; change these with glTexParameteri().
 *
 * As with any OpenGL texture, v = 0 is the image's first (top) row, so flip v to draw it upright.
 *
 * @param image The image to load into the texture.
 *
 * @return The texture, or 0 on failure. Unload it with pntr_unload_glTexture().
 *
 * @see pntr_unload_glTexture()
 */
PNTR_PORTABLEGL_API GLuint pntr_load_glTexture(pntr_image* image);

/**
 * Delete the given OpenGL texture.
 *
 * @param texture The texture to delete, from pntr_load_glTexture().
 *
 * @see glDeleteTextures()
 */
PNTR_PORTABLEGL_API void pntr_unload_glTexture(GLuint texture);

#ifdef __cplusplus
}
#endif

#endif  // PNTR_PORTABLEGL_H__

#ifdef PNTR_PORTABLEGL_IMPLEMENTATION
#ifndef PNTR_PORTABLEGL_IMPLEMENTATION_ONCE
#define PNTR_PORTABLEGL_IMPLEMENTATION_ONCE

#define PORTABLEGL_IMPLEMENTATION
#include PNTR_PORTABLEGL_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * PortableGL draws to a tightly packed 32-bit buffer that it does not own.
 */
static bool pntr_portablegl_valid_image(pntr_image* image) {
    return image != NULL && !image->subimage && image->pitch == image->width * (int)sizeof(pntr_color);
}

PNTR_PORTABLEGL_API glContext* pntr_load_glContext(pntr_image* dst) {
    if (!pntr_portablegl_valid_image(dst)) {
        return NULL;
    }

    // Create the memory for the glContext.
    glContext* context = (glContext*)PNTR_MALLOC(sizeof(glContext));
    if (context == NULL) {
        return NULL;
    }

    // Create the context.
    u32* backbuffer = (u32*)dst->data;
    if (!init_glContext(context, &backbuffer, dst->width, dst->height)) {
        PNTR_FREE(context);
        return NULL;
    }

    // Set the active context.
    set_glContext(context);

    return context;
}

PNTR_PORTABLEGL_API void pntr_unload_glContext(glContext* context) {
    if (context == NULL) {
        return;
    }

    free_glContext(context);
    PNTR_FREE(context);
}

PNTR_PORTABLEGL_API bool pntr_set_glContext_image(glContext* context, pntr_image* dst) {
    if (context == NULL || !pntr_portablegl_valid_image(dst)) {
        return false;
    }

    set_glContext(context);

    // Swap the back buffer before resizing, so the depth and stencil buffers follow.
    pglSetBackBuffer(dst->data, dst->width, dst->height, GL_TRUE);
    if (!pglResizeFramebuffer(dst->width, dst->height)) {
        return false;
    }

    glViewport(0, 0, dst->width, dst->height);

    return true;
}

PNTR_PORTABLEGL_API GLuint pntr_load_glTexture(pntr_image* image) {
    if (image == NULL) {
        return 0;
    }

    // Build the data for the GL texture.
    void* data = pntr_image_to_pixelformat(image, NULL, PNTR_PIXELFORMAT_RGBA8888);
    if (data == NULL) {
        return 0;
    }

    GLuint texture;
    glGenTextures(1, &texture);
    if (texture == 0) {
        pntr_unload_memory(data);
        return 0;
    }

    // Prepare the texture
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Load the data into the texture.
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, image->width, image->height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    pntr_unload_memory(data);

    return texture;
}

PNTR_PORTABLEGL_API void pntr_unload_glTexture(GLuint texture) {
    if (texture == 0) {
        return;
    }

    glDeleteTextures(1, &texture);
}

#ifdef __cplusplus
}
#endif

#endif  // PNTR_PORTABLEGL_IMPLEMENTATION_ONCE
#endif  // PNTR_PORTABLEGL_IMPLEMENTATION

