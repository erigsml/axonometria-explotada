/* Capa fina entre Blood y el sistema: ventana, entrada y OpenGL. La casa y la animación están en Blood. */
#define SDL_MAIN_HANDLED
#ifndef _WIN32
#define GL_GLEXT_PROTOTYPES
#endif
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#include <windows.h>
#endif

typedef struct { uint32_t pulsadas, arrastra, salir; float dx, dy, rueda, dt; int32_t w, h; } Entrada;

#ifdef _WIN32
/* SDL2.dll se busca al abrir la ventana, y solo junto al programa: así las pruebas corren sin ella y, si falta, se dice claro. */
#define DE_SDL(X) \
    X(SDL_CreateWindow) \
    X(SDL_DestroyWindow) \
    X(SDL_GL_CreateContext) \
    X(SDL_GL_DeleteContext) \
    X(SDL_GL_GetDrawableSize) \
    X(SDL_GL_GetProcAddress) \
    X(SDL_GL_SetAttribute) \
    X(SDL_GL_SetSwapInterval) \
    X(SDL_GL_SwapWindow) \
    X(SDL_GetError) \
    X(SDL_GetPerformanceCounter) \
    X(SDL_GetPerformanceFrequency) \
    X(SDL_GetWindowFlags) \
    X(SDL_Init) \
    X(SDL_PollEvent) \
    X(SDL_Quit) \
    X(SDL_SetHint) \
    X(SDL_SetMainReady) \
    X(SDL_SetWindowFullscreen)
#define X(n) static __typeof__(&n) p_##n;
DE_SDL(X)
#undef X
static int carga_sdl(void) {
    HMODULE d = LoadLibraryExA("SDL2.dll", NULL, LOAD_LIBRARY_SEARCH_APPLICATION_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!d) { fprintf(stderr, "Falta SDL2.dll: tiene que estar en la misma carpeta que axo.exe.\n"); return -1; }
#define X(n) if (!(p_##n = (__typeof__(p_##n))(void *)GetProcAddress(d, #n))) { fprintf(stderr, "SDL2.dll es muy vieja: no tiene %s\n", #n); return -1; }
    DE_SDL(X)
#undef X
    return 0;
}
#define SDL_CreateWindow p_SDL_CreateWindow
#define SDL_DestroyWindow p_SDL_DestroyWindow
#define SDL_GL_CreateContext p_SDL_GL_CreateContext
#define SDL_GL_DeleteContext p_SDL_GL_DeleteContext
#define SDL_GL_GetDrawableSize p_SDL_GL_GetDrawableSize
#define SDL_GL_GetProcAddress p_SDL_GL_GetProcAddress
#define SDL_GL_SetAttribute p_SDL_GL_SetAttribute
#define SDL_GL_SetSwapInterval p_SDL_GL_SetSwapInterval
#define SDL_GL_SwapWindow p_SDL_GL_SwapWindow
#define SDL_GetError p_SDL_GetError
#define SDL_GetPerformanceCounter p_SDL_GetPerformanceCounter
#define SDL_GetPerformanceFrequency p_SDL_GetPerformanceFrequency
#define SDL_GetWindowFlags p_SDL_GetWindowFlags
#define SDL_Init p_SDL_Init
#define SDL_PollEvent p_SDL_PollEvent
#define SDL_Quit p_SDL_Quit
#define SDL_SetHint p_SDL_SetHint
#define SDL_SetMainReady p_SDL_SetMainReady
#define SDL_SetWindowFullscreen p_SDL_SetWindowFullscreen

/* Windows solo enlaza OpenGL 1.1: lo demás se pide al controlador al arrancar. */
#define FUNCIONES(X) \
    X(PFNGLATTACHSHADERPROC, glAttachShader) \
    X(PFNGLBINDBUFFERPROC, glBindBuffer) \
    X(PFNGLBINDFRAMEBUFFERPROC, glBindFramebuffer) \
    X(PFNGLBINDRENDERBUFFERPROC, glBindRenderbuffer) \
    X(PFNGLBINDVERTEXARRAYPROC, glBindVertexArray) \
    X(PFNGLBLENDFUNCSEPARATEPROC, glBlendFuncSeparate) \
    X(PFNGLBLITFRAMEBUFFERPROC, glBlitFramebuffer) \
    X(PFNGLBUFFERDATAPROC, glBufferData) \
    X(PFNGLCHECKFRAMEBUFFERSTATUSPROC, glCheckFramebufferStatus) \
    X(PFNGLCOMPILESHADERPROC, glCompileShader) \
    X(PFNGLCREATEPROGRAMPROC, glCreateProgram) \
    X(PFNGLCREATESHADERPROC, glCreateShader) \
    X(PFNGLDRAWARRAYSINSTANCEDPROC, glDrawArraysInstanced) \
    X(PFNGLENABLEVERTEXATTRIBARRAYPROC, glEnableVertexAttribArray) \
    X(PFNGLFRAMEBUFFERRENDERBUFFERPROC, glFramebufferRenderbuffer) \
    X(PFNGLFRAMEBUFFERTEXTURE2DPROC, glFramebufferTexture2D) \
    X(PFNGLGENBUFFERSPROC, glGenBuffers) \
    X(PFNGLGENFRAMEBUFFERSPROC, glGenFramebuffers) \
    X(PFNGLGENRENDERBUFFERSPROC, glGenRenderbuffers) \
    X(PFNGLGENVERTEXARRAYSPROC, glGenVertexArrays) \
    X(PFNGLGETPROGRAMIVPROC, glGetProgramiv) \
    X(PFNGLGETSHADERINFOLOGPROC, glGetShaderInfoLog) \
    X(PFNGLGETSHADERIVPROC, glGetShaderiv) \
    X(PFNGLGETUNIFORMLOCATIONPROC, glGetUniformLocation) \
    X(PFNGLLINKPROGRAMPROC, glLinkProgram) \
    X(PFNGLRENDERBUFFERSTORAGEPROC, glRenderbufferStorage) \
    X(PFNGLRENDERBUFFERSTORAGEMULTISAMPLEPROC, glRenderbufferStorageMultisample) \
    X(PFNGLSHADERSOURCEPROC, glShaderSource) \
    X(PFNGLUNIFORM1FPROC, glUniform1f) \
    X(PFNGLUNIFORM2FPROC, glUniform2f) \
    X(PFNGLUNIFORM3FVPROC, glUniform3fv) \
    X(PFNGLUNIFORMMATRIX4FVPROC, glUniformMatrix4fv) \
    X(PFNGLUSEPROGRAMPROC, glUseProgram) \
    X(PFNGLVERTEXATTRIBDIVISORPROC, glVertexAttribDivisor) \
    X(PFNGLVERTEXATTRIBPOINTERPROC, glVertexAttribPointer)
#define X(t, n) static t p_##n;
FUNCIONES(X)
#undef X
static int carga_gl(void) {
#define X(t, n) if (!(p_##n = (t)SDL_GL_GetProcAddress(#n))) { fprintf(stderr, "falta %s\n", #n); return -1; }
    FUNCIONES(X)
#undef X
    return 0;
}
#define glAttachShader p_glAttachShader
#define glBindBuffer p_glBindBuffer
#define glBindFramebuffer p_glBindFramebuffer
#define glBindRenderbuffer p_glBindRenderbuffer
#define glBindVertexArray p_glBindVertexArray
#define glBlendFuncSeparate p_glBlendFuncSeparate
#define glBlitFramebuffer p_glBlitFramebuffer
#define glBufferData p_glBufferData
#define glCheckFramebufferStatus p_glCheckFramebufferStatus
#define glCompileShader p_glCompileShader
#define glCreateProgram p_glCreateProgram
#define glCreateShader p_glCreateShader
#define glDrawArraysInstanced p_glDrawArraysInstanced
#define glEnableVertexAttribArray p_glEnableVertexAttribArray
#define glFramebufferRenderbuffer p_glFramebufferRenderbuffer
#define glFramebufferTexture2D p_glFramebufferTexture2D
#define glGenBuffers p_glGenBuffers
#define glGenFramebuffers p_glGenFramebuffers
#define glGenRenderbuffers p_glGenRenderbuffers
#define glGenVertexArrays p_glGenVertexArrays
#define glGetProgramiv p_glGetProgramiv
#define glGetShaderInfoLog p_glGetShaderInfoLog
#define glGetShaderiv p_glGetShaderiv
#define glGetUniformLocation p_glGetUniformLocation
#define glLinkProgram p_glLinkProgram
#define glRenderbufferStorage p_glRenderbufferStorage
#define glRenderbufferStorageMultisample p_glRenderbufferStorageMultisample
#define glShaderSource p_glShaderSource
#define glUniform1f p_glUniform1f
#define glUniform2f p_glUniform2f
#define glUniform3fv p_glUniform3fv
#define glUniformMatrix4fv p_glUniformMatrix4fv
#define glUseProgram p_glUseProgram
#define glVertexAttribDivisor p_glVertexAttribDivisor
#define glVertexAttribPointer p_glVertexAttribPointer
#else
static int carga_sdl(void) { return 0; }
static int carga_gl(void) { return 0; }
#endif

/* Cada shader es un archivo GLSL envuelto en GLSL( ... ), que lo vuelve texto. */
#define GLSL(...) #__VA_ARGS__
static const char s_cv[] =
#include "../shaders/cara.vert"
;
static const char s_cf[] =
#include "../shaders/cara.frag"
;
static const char s_lv[] =
#include "../shaders/linea.vert"
;
static const char s_lf[] =
#include "../shaders/linea.frag"
;
static const char s_sv[] =
#include "../shaders/sombra.vert"
;
static const char s_sf[] =
#include "../shaders/sombra.frag"
;

enum { SOMBRA = 4096 };
static SDL_Window *V; static SDL_GLContext C;
static int prueba, W, H, fw, fh, errores; static uint64_t antes;
static GLuint p_cara, p_linea, p_sombra, fb_ms, rb_c, rb_z, fb_s, t_s, fb_r, rb_r, va[2], vb[2];

static GLuint compila(GLenum t, const char *nom, const char *src) {
    const char *p[] = { "#version 330 core\n", src };
    GLuint s = glCreateShader(t); glShaderSource(s, 2, p, NULL); glCompileShader(s);
    GLint ok; glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) { char b[2048]; glGetShaderInfoLog(s, sizeof b, NULL, b); fprintf(stderr, "shader %s: %s\n", nom, b); errores++; }
    return s;
}
static GLuint programa(const char *nom, const char *v, const char *f) {
    GLuint p = glCreateProgram(); glAttachShader(p, compila(GL_VERTEX_SHADER, nom, v)); glAttachShader(p, compila(GL_FRAGMENT_SHADER, nom, f)); glLinkProgram(p);
    GLint ok; glGetProgramiv(p, GL_LINK_STATUS, &ok); if (!ok) { fprintf(stderr, "no enlaza %s\n", nom); errores++; }
    return p;
}
#define U(p, n) glGetUniformLocation(p, n)
static void lienzo(void) {
    if (fw == W && fh == H) return;
    fw = W; fh = H;
    if (!fb_ms) { glGenFramebuffers(1, &fb_ms); glGenRenderbuffers(1, &rb_c); glGenRenderbuffers(1, &rb_z); glGenFramebuffers(1, &fb_r); glGenRenderbuffers(1, &rb_r); }
    GLint m; glGetIntegerv(GL_MAX_SAMPLES, &m); if (m > 8) m = 8;
    glBindRenderbuffer(GL_RENDERBUFFER, rb_c); glRenderbufferStorageMultisample(GL_RENDERBUFFER, m, GL_RGBA8, W, H);
    glBindRenderbuffer(GL_RENDERBUFFER, rb_z); glRenderbufferStorageMultisample(GL_RENDERBUFFER, m, GL_DEPTH_COMPONENT24, W, H);
    glBindFramebuffer(GL_FRAMEBUFFER, fb_ms); glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, rb_c); glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rb_z);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) { fprintf(stderr, "framebuffer incompleto\n"); errores++; }
    glBindRenderbuffer(GL_RENDERBUFFER, rb_r); glRenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, W, H);
    glBindFramebuffer(GL_FRAMEBUFFER, fb_r); glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, rb_r);
}
int32_t axo_abrir(int32_t w, int32_t h, int32_t oculto) {
    prueba = oculto;
    if (carga_sdl()) return -5;
    SDL_SetMainReady();
#ifdef _WIN32
    if (prueba) _setmode(_fileno(stdout), _O_BINARY); /* sin esto, Windows mete bytes de más en el video */
    SDL_SetHint(SDL_HINT_WINDOWS_DPI_AWARENESS, "permonitorv2");
#else
    if (prueba) SDL_SetHint(SDL_HINT_VIDEODRIVER, "offscreen");
#endif
    if (SDL_Init(SDL_INIT_VIDEO)) { fprintf(stderr, "SDL: %s\n", SDL_GetError()); return -1; }
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3); SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3); SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    V = SDL_CreateWindow("Axonometría explotada", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h, SDL_WINDOW_OPENGL | (prueba ? SDL_WINDOW_HIDDEN : SDL_WINDOW_RESIZABLE));
    if (!V || !(C = SDL_GL_CreateContext(V))) { fprintf(stderr, "OpenGL: %s\n", SDL_GetError()); return -2; }
    if (carga_gl()) return -4;
    SDL_GL_SetSwapInterval(prueba ? 0 : 1); W = w; H = h;
    p_cara = programa("cara", s_cv, s_cf); p_linea = programa("linea", s_lv, s_lf); p_sombra = programa("sombra", s_sv, s_sf);
    glGenVertexArrays(2, va); glGenBuffers(2, vb);
    static const int a[2][3] = { { 3, 3, 4 }, { 4, 4, 4 } };
    for (int k = 0; k < 2; k++) {
        glBindVertexArray(va[k]); glBindBuffer(GL_ARRAY_BUFFER, vb[k]); size_t o = 0;
        for (int i = 0; i < 3; i++) { glEnableVertexAttribArray(i); glVertexAttribPointer(i, a[k][i], GL_FLOAT, 0, k ? 48 : 40, (void *)o); if (k) glVertexAttribDivisor(i, 1); o += a[k][i] * 4; }
    }
    glGenTextures(1, &t_s); glBindTexture(GL_TEXTURE_2D, t_s); glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, SOMBRA, SOMBRA, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float uno[] = { 1, 1, 1, 1 }; glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, uno); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
    glGenFramebuffers(1, &fb_s); glBindFramebuffer(GL_FRAMEBUFFER, fb_s); glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, t_s, 0); glDrawBuffer(GL_NONE); glReadBuffer(GL_NONE);
    antes = SDL_GetPerformanceCounter(); return errores ? -3 : 0;
}
void axo_eventos(Entrada *e) {
    SDL_Event v; e->dx = e->dy = e->rueda = 0; e->pulsadas = 0;
    while (SDL_PollEvent(&v)) switch (v.type) {
        case SDL_QUIT: e->salir = 1; break;
        case SDL_KEYDOWN: if (!v.key.repeat) switch (v.key.keysym.scancode) {
            case SDL_SCANCODE_ESCAPE: e->salir = 1; break;
            case SDL_SCANCODE_SPACE: e->pulsadas |= 1; break;
            case SDL_SCANCODE_I: e->pulsadas |= 2; break;
            case SDL_SCANCODE_C: e->pulsadas |= 4; break;
            case SDL_SCANCODE_F11: SDL_SetWindowFullscreen(V, SDL_GetWindowFlags(V) & SDL_WINDOW_FULLSCREEN_DESKTOP ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP); break;
            default: break; } break;
        case SDL_MOUSEMOTION: if (v.motion.state & SDL_BUTTON_LMASK) { e->dx += v.motion.xrel; e->dy += v.motion.yrel; } break;
        case SDL_MOUSEWHEEL: e->rueda += v.wheel.preciseY; break;
    }
    if (!prueba) { SDL_GL_GetDrawableSize(V, &W, &H); if (W < 64) W = 64; if (H < 64) H = 64; }
    uint64_t a = SDL_GetPerformanceCounter(); e->dt = (float)((double)(a - antes) / SDL_GetPerformanceFrequency()); antes = a; e->w = W; e->h = H;
}
static void sube(int k, const float *d, size_t n) { glBindVertexArray(va[k]); glBindBuffer(GL_ARRAY_BUFFER, vb[k]); glBufferData(GL_ARRAY_BUFFER, n * 4, d, GL_STREAM_DRAW); }
/* m: vista (16), luz (16), sol (3), fondo (3). Caras de 10 números por vértice; líneas de 12 cada una. */
void axo_dibujar(const float *m, size_t nm, const float *c, size_t nc, const float *g, size_t ng, const float *l, size_t nl, const float *t, size_t nt) {
    if (nm != 38) return;
    static const float I[] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };
    lienzo(); glEnable(GL_DEPTH_TEST); glDepthMask(1); glDisable(GL_BLEND);
    glBindFramebuffer(GL_FRAMEBUFFER, fb_s); glViewport(0, 0, SOMBRA, SOMBRA); glClear(GL_DEPTH_BUFFER_BIT);
    glUseProgram(p_sombra); glUniformMatrix4fv(U(p_sombra, "uLuz"), 1, 0, m + 16); sube(0, c, nc); glDrawArrays(GL_TRIANGLES, 0, (GLsizei)(nc / 10));
    glBindFramebuffer(GL_FRAMEBUFFER, fb_ms); glViewport(0, 0, W, H); glClearColor(m[35], m[36], m[37], 1); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(p_cara); glUniformMatrix4fv(U(p_cara, "uVP"), 1, 0, m); glUniformMatrix4fv(U(p_cara, "uLuz"), 1, 0, m + 16); glUniform3fv(U(p_cara, "uSol"), 1, m + 32);
    glDrawArrays(GL_TRIANGLES, 0, (GLsizei)(nc / 10));
    glEnable(GL_BLEND); glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE);
    glUseProgram(p_linea); glUniformMatrix4fv(U(p_linea, "uVP"), 1, 0, m); glUniform2f(U(p_linea, "uRes"), W, H); glUniform1f(U(p_linea, "uAcerca"), .0007f);
    glDepthMask(0); sube(1, l, nl); glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, (GLsizei)(nl / 12));
    if (ng) { glUseProgram(p_cara); sube(0, g, ng); glDrawArrays(GL_TRIANGLES, 0, (GLsizei)(ng / 10)); }
    glDisable(GL_DEPTH_TEST); glUseProgram(p_linea); glUniformMatrix4fv(U(p_linea, "uVP"), 1, 0, I); glUniform1f(U(p_linea, "uAcerca"), 0);
    if (nt) { sube(1, t, nt); glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, (GLsizei)(nt / 12)); }
    glBindFramebuffer(GL_READ_FRAMEBUFFER, fb_ms); glBindFramebuffer(GL_DRAW_FRAMEBUFFER, prueba ? fb_r : 0); glBlitFramebuffer(0, 0, W, H, 0, 0, W, H, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    GLenum er = glGetError(); static int avisos; if (er && avisos++ < 5) fprintf(stderr, "GL error %x\n", er);
}
void axo_mostrar(void) { SDL_GL_SwapWindow(V); }
/* Manda el cuadro a la salida estándar en RGB crudo; ffmpeg lo convierte en video. */
int32_t axo_cuadro(void) {
    size_t n = (size_t)W * 3; unsigned char *p = malloc(n * H); if (!p) return -1;
    glBindFramebuffer(GL_READ_FRAMEBUFFER, fb_r); glPixelStorei(GL_PACK_ALIGNMENT, 1); glReadPixels(0, 0, W, H, GL_RGB, GL_UNSIGNED_BYTE, p);
    int mal = 0; for (int y = H - 1; y >= 0 && !mal; y--) mal = fwrite(p + (size_t)y * n, 1, n, stdout) != n;
    free(p); fflush(stdout); return mal ? -1 : 0;
}
uint64_t axo_us(void) { return SDL_GetPerformanceCounter() * 1000000ull / SDL_GetPerformanceFrequency(); }
void axo_cerrar(void) { SDL_GL_DeleteContext(C); SDL_DestroyWindow(V); SDL_Quit(); }
