#ifndef BITUM_EP_HEAD_H
#define BITUM_EP_HEAD_H

#include <stddef.h>

#include "hlib/Dynlib.h"
#include "hlib/Print.h"
#include "hlib/Filesystem.h"

#include "bitum/Module.h"
#include "bitum/Logger.h"
#include "containers/String.h"

namespace bitum_ep {
    /* Misc */

    constexpr struct {
        int     major = 0;
        int     minor = 1;
        bool    devel = true;
    } VERSION;

	// return codes for potential usage in scripting wrappers idk
    enum {
        CODE_OK = 0,
        CODE_BAD_CMD,
        CODE_GL_FAILURE,
        CODE_GLFW_FAILURE,
        CODE_LOGGER_DOWN,
        CODE_BAD_MODULE,
        CODE_BAD_MANIFEST
    };
    
    extern struct ep_state_t {
		hlib::CDynLibrary moduleHandle;
		bitum::IModule* currentModule = NULL;
		bitum::CLogger logger = bitum::CLogger("logs/main.log");
	} g_epState;
	
    /* CMD arguments parsing */

    typedef bool (*fp_opt_hook_t)(void*, int, float, const char*);

    enum {
        ARG_NONE,
        ARG_NUMBER,
        ARG_STRING
    };

    struct SOptionInfo {
        const char *shortName = NULL, *longName = NULL;
        int argType = ARG_NONE;
        const char* about =  NULL;

        fp_opt_hook_t hook = [](void*, int, float, const char*){ return false; };
    };

    bool ParseCMD(SOptionInfo* opts, void* info, int argc, char** argv);

    /* Window management */

    bool InitVisualMode(int w, int h, const char* title, bool fullscreen);

    /* Module loading */

    bitum::IModule* LoadModule(const char* name);
    
    /* Shaders loading */
    
    bool LoadShaders();
}

#endif
