#define PNTR_APP_IMPLEMENTATION
#include "pntr_app.h"

#define PNTR_PORTABLEGL_IMPLEMENTATION
#include "../pntr_portablegl.h"

typedef struct AppData {
    glContext* context;
    GLuint triangle;
    GLuint shader;
} AppData;

void smooth_vs(float* vs_output, pgl_vec4* vertex_attribs, Shader_Builtins* builtins, void* uniforms);
void smooth_fs(float* fs_input, Shader_Builtins* builtins, void* uniforms);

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

    // Set up the OpenGL state
    GLenum smooth[3] = { PGL_SMOOTH3 };

    float points_n_colors[] = {
        -0.5, -0.5, 0.0,
         1.0,  0.0, 0.0,

         0.5, -0.5, 0.0,
         0.0,  1.0, 0.0,

         0.0,  0.5, 0.0,
         0.0,  0.0, 1.0
    };

    glGenBuffers(1, &appData->triangle);
    glBindBuffer(GL_ARRAY_BUFFER, appData->triangle);
    glBufferData(GL_ARRAY_BUFFER, sizeof(points_n_colors), points_n_colors, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float)*6, 0);
    glEnableVertexAttribArray(4);
    glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, sizeof(float)*6, (void*)(sizeof(float)*3));

    // Note, no uniforms used in these shaders so no need to set any
    appData->shader = pglCreateProgram(smooth_vs, smooth_fs, 3, smooth, GL_FALSE);
    glUseProgram(appData->shader);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    return true;
}

bool Update(pntr_app* app, pntr_image* screen) {
    (void)app;
    (void)screen;

    // Draw the triangle
    glClear(GL_COLOR_BUFFER_BIT);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    return true;
}

void Close(pntr_app* app) {
    AppData* appData = (AppData*)pntr_app_userdata(app);
    if (appData == NULL) {
        return;
    }

    // PortableGL cleanup
    if (appData->context != NULL) {
        glDeleteProgram(appData->shader);
        glDeleteBuffers(1, &appData->triangle);
        pntr_unload_glContext(appData->context);
    }

    pntr_unload_memory(appData);
}

void smooth_vs(float* vs_output, pgl_vec4* vertex_attribs, Shader_Builtins* builtins, void* uniforms) {
    (void)uniforms;
    ((pgl_vec3*)vs_output)[0] = v4_to_v3(vertex_attribs[4]); //color
    builtins->gl_Position = vertex_attribs[0];
}

void smooth_fs(float* fs_input, Shader_Builtins* builtins, void* uniforms) {
    (void)uniforms;
    pgl_vec3 c = *(pgl_vec3*)fs_input;
    builtins->gl_FragColor = make_v4(c.x, c.y, c.z, 1.0f);
}

pntr_app Main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    return (pntr_app) {
        .width = 640,
        .height = 480,
        .title = "pntr_portablegl",
        .init = Init,
        .update = Update,
        .close = Close,
        .fps = 60
    };
}
