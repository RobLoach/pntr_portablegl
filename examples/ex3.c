#define PNTR_APP_IMPLEMENTATION
#include "pntr_app.h"

#define PNTR_PORTABLEGL_IMPLEMENTATION
#include "../pntr_portablegl.h"

typedef struct AppData {
    glContext* context;
    GLuint quad;
    GLuint shader;
    GLuint texture;
} AppData;

void texture_vs(float* vs_output, pgl_vec4* vertex_attribs, Shader_Builtins* builtins, void* uniforms);
void texture_fs(float* fs_input, Shader_Builtins* builtins, void* uniforms);

bool Init(pntr_app* app) {
    AppData* appData = pntr_load_memory(sizeof(AppData));
    if (appData == NULL) {
        return false;
    }
    pntr_app_set_userdata(app, appData);

    // PortableGL setup
    appData->context = pntr_load_glContext(app->screen);
    if (appData->context == NULL) {
        return false;
    }

    // Load the pntr_image into a texture
    pntr_image* image = pntr_load_image("resources/pntr.png");
    if (image == NULL) {
        return false;
    }
    appData->texture = pntr_load_glTexture(image);
    pntr_unload_image(image);
    if (appData->texture == 0) {
        return false;
    }

    // The texture is left bound, so its defaults can be changed. Keep the pixel art sharp, and the edges from wrapping.
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    // A 256x256 square in the middle of the 640x480 screen
    float x = 256.0f / 640.0f;
    float y = 256.0f / 480.0f;

    // Texture coordinates have v = 0 at the first row of the image, so flip v to draw it upright
    float points_n_uvs[] = {
        -x, -y, 0.0f,   0.0f, 1.0f,
         x, -y, 0.0f,   1.0f, 1.0f,
         x,  y, 0.0f,   1.0f, 0.0f,

        -x, -y, 0.0f,   0.0f, 1.0f,
         x,  y, 0.0f,   1.0f, 0.0f,
        -x,  y, 0.0f,   0.0f, 0.0f
    };

    glGenBuffers(1, &appData->quad);
    glBindBuffer(GL_ARRAY_BUFFER, appData->quad);
    glBufferData(GL_ARRAY_BUFFER, sizeof(points_n_uvs), points_n_uvs, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float)*5, 0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float)*5, (void*)(sizeof(float)*3));

    // The texture is passed to the fragment shader as its uniform
    GLenum smooth[2] = { PGL_SMOOTH2 };
    appData->shader = pglCreateProgram(texture_vs, texture_fs, 2, smooth, GL_FALSE);
    glUseProgram(appData->shader);
    pglSetUniform(&appData->texture);

    // Blend the image's transparent pixels over the background
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glClearColor(0.2f, 0.2f, 0.25f, 1.0f);

    return true;
}

bool Update(pntr_app* app, pntr_image* screen) {
    (void)app;
    (void)screen;

    glClear(GL_COLOR_BUFFER_BIT);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    return true;
}

void Close(pntr_app* app) {
    AppData* appData = (AppData*)pntr_app_userdata(app);
    if (appData == NULL) {
        return;
    }

    // PortableGL cleanup
    if (appData->context != NULL) {
        pntr_unload_glTexture(appData->texture);
        glDeleteProgram(appData->shader);
        glDeleteBuffers(1, &appData->quad);
        pntr_unload_glContext(appData->context);
    }

    pntr_unload_memory(appData);
}

void texture_vs(float* vs_output, pgl_vec4* vertex_attribs, Shader_Builtins* builtins, void* uniforms) {
    (void)uniforms;
    vs_output[0] = vertex_attribs[1].x; // u
    vs_output[1] = vertex_attribs[1].y; // v
    builtins->gl_Position = vertex_attribs[0];
}

void texture_fs(float* fs_input, Shader_Builtins* builtins, void* uniforms) {
    GLuint texture = *(GLuint*)uniforms;
    builtins->gl_FragColor = texture2D(texture, fs_input[0], fs_input[1]);
}

pntr_app Main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    return (pntr_app) {
        .width = 640,
        .height = 480,
        .title = "pntr_portablegl: Texture",
        .init = Init,
        .update = Update,
        .close = Close,
        .fps = 60
    };
}
