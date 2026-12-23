#ifndef BITUM_MODULE_API
#define BITUM_MODULE_API

#include <stddef.h>

#include "bitum/Event.h"
#include "bitum/Constants.h"

namespace bitum {	
	struct SModuleInfo {
		const char* name;
		const char* home;
		const char* manifest;
	};
	
	class IModule {
		public:
			virtual SModuleInfo GetInfo() = 0;
		
			/*
				Entry point. A non-zero return value is considered an error,
				and the engine aborts
			*/
			virtual int Main(int, char**) = 0;
			
			/*
				Event callback. Return true if the event was processed by
				the module and should not be considered by the engine
			*/
			virtual bool OnEvent(SEvent*) = 0;
		
			/*
				Writes the last failure reason to the buffer
			*/
			virtual size_t GetError(char* buff, size_t buffLen) = 0;
			
			/*
				Executed every logical tick.
				False return value aborts the engine
			*/
			virtual bool OnTick() = 0;
	};
	
	typedef IModule* (*fp_get_module_t)(void);
}

#endif
