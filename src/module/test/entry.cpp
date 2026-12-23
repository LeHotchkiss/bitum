#include <stdio.h>

#include "bitum/Module.h"

class CTestModule : public bitum::IModule {
	bool m_shouldClose = false;
	
	public:
		bitum::SModuleInfo GetInfo() {
			return {
				"mod_api_test",
				"assets/mod_api_test",
				"mod_api_test.cml"
			};
		}
	
		int Main(int argc, char** argv) {
			puts("Hello from module!");
			return 0;
		}
		
		bool OnEvent(bitum::SEvent* ev) {
			return false;
		}
		
		size_t GetError(char* buff, size_t buffLen) {
			return 0;
		}
		
		bool OnTick() {return true;}
};

extern "C" {
	bitum::IModule* bitum_get_module() {
		static CTestModule s_module;
		return (bitum::IModule*)&s_module;
	}
}
