/* include SDL3 */
#define SDL_MAIN_USE_CALLBACKS 1 // use the callbacks instead of main()
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

/* platform setting */
#if defined(SDL_PLATFORM_EMSCRIPTEN) // will probably depreciate so as to be able to use gles 3.1/3.2
#include <emscripten.h> // optional?
#define GLES

#elif defined(SDL_PLATFORM_WIN32)
#include <windows.h> // optional?
#define GL

#elif defined(SDL_PLATFORM_FREEBSD) // FreeBSD VM worked with GLES but not GL
#define GLES

#elif defined(SDL_PLATFORM_ANDROID) // no actual port
#define GLES

#else // assumes generic desktop platform
#define GL
#endif

/* graphics API setting */
#ifdef GLES
#include <SDL3/SDL_opengles2.h>
#include <SDL3/SDL_opengles2_gl2ext.h>
#endif
#ifdef GL
#include <SDL3/SDL_opengl.h>
#include <SDL3/SDL_opengl_glext.h>
#endif

/* program source code */
#include "../common.h"
#include "../global.h" // order matters: this must be included after common.h in order to see its datatypes

#include "../math/geometry/vector.h"
#include "../math/geometry/meshes.h"

#include "../graphics/gui.h"
#include "../graphics/render3D.h"

#include "../physics/gravity.h"
//#include "../physics/mechanics.h"
//#include "../physics/collision.h"
//#include "../physics/thermodynamics.h"
//#include "../physics/materials.h"
#include "../physics/electromagnetism.h"

#include "../main/events.c"
#include "../physics/physics_thread.c"
#include "../main/init.c"
#include "../main/mainloop.c"
#include "../main/quit.c"

/* This main function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    return AES_init(); // see "src/main/init.c"
}

/* This main function runs when a new event (mouse movement, low memory, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    return AES_events(event); // see "src/main/events.c"
}

/* This main function runs once per frame. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    return AES_mainloop(); // see "src/main/mainloop.c"
}

/* This main function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    AES_quit(); // see "src/main/quit.c"
}
