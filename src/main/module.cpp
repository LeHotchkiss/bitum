#include "main.h"

#include "hlib/Dynlib.h"
#include "hlib/Util.h"

namespace bitum_ep {
	ep_state_t g_epState;

	bitum::IModule* LoadModule(const char* name) {
		using namespace bitum_ep;
		
		char nameBuffer[512];
		
		#if defined(HLIB_WINDOWS)
			const char* suffix = ".dll";
		#elif defined(HLIB_LINUX)
			const char* suffix = ".so";
		#endif
		
		snprintf(nameBuffer, sizeof(nameBuffer), "modules/%s%s", name, suffix);
		
		bool ok = true;
		
		g_epState.moduleHandle.Open(nameBuffer);
		
		HlibDefer(&,
			if(!ok) {
				g_epState.moduleHandle.GetError(nameBuffer, sizeof(nameBuffer));
				g_epState.logger.Error("%s", nameBuffer);
				g_epState.moduleHandle.Close();
			}
		);
		
		bool result = g_epState.moduleHandle.Open(nameBuffer);
		
		if(!result) {
			ok = false;
			return NULL;
		}
		
		bitum::fp_get_module_t getter = (bitum::fp_get_module_t)g_epState.moduleHandle.GetSymbol(bitum::MODULE_GETTER_NAME);
		if(getter == NULL) {
			ok = false;
			return NULL;
		}
		
		return getter(); 
	}
}
