#ifndef BITUM_EP_HEAD_H
#define BITUM_EP_HEAD_H

#include <stddef.h>

#include "hlib/Dynlib.h"
#include "hlib/Print.h"
#include "hlib/Filesystem.h"

#include "bitum/Module.h"
#include "containers/String.h"

namespace bitum_ep {
    /* Misc */

    constexpr struct {
        int     major = 0;
        int     minor = 1;
        bool    devel = true;
    } VERSION;

    enum {
        CODE_OK = 0,
        CODE_BAD_CMD,
        CODE_GL_FAILURE,
        CODE_GLFW_FAILURE,
        CODE_LOGGER_DOWN,
        CODE_BAD_MODULE,
        CODE_BAD_MANIFEST
    };
    
    class CLogger {
		hlib::IFile* m_fp = NULL;
		
		public:
			CLogger();
			~CLogger();
			
			hlib::IFile* GetStream();
	};
    
    extern struct ep_state_t {
		hlib::CDynLibrary moduleHandle;
		bitum::IModule* currentModule = NULL;
		CLogger logger;
	} g_epState;
	
	/*
		Logging
	*/
	
	template <typename... args_t>
	void LogMessage(const char* fmt, args_t&&... args) {
		hlib::Print(fmt, (args_t&&)args...);
		hlib::FPrint(g_epState.logger.GetStream(), fmt, (args_t&&)args...);
	}
	
    /* CMD arguments parsing */

    typedef bool (*fp_opt_hook_t)(void*, int, float, const char*);

    enum {
        ARG_NONE,
        ARG_NUMBER,
        ARG_STRING
    };

    struct SOptionInfo {
        const char *shortName = "#", *longName = "#";
        int argType = ARG_NONE;
        const char* about = "blank";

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
