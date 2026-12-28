#include <stdio.h>

#include "bitum/Module.h"
#include "bitum/Render.h"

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
		
		bool OnTick() {
			using namespace bitum;
			
			//render::DrawRect(Vec2f(20), Vec2f(300), {255,255,0,255});
			//render::DrawFilledCircle(Vec2f(300), 150, {255,0,0,128});
			render::DrawCircle(Vec2f(200), 50, {255,0,0,128});
			
			render::DrawSimpleText("hello world!\nnewline!\n1234567890", Vec2f(350), 5.0f, {255,255,0,255});
			
			return true;
		}
};

extern "C" {
	bitum::IModule* bitum_get_module() {
		static CTestModule s_module;
		return (bitum::IModule*)&s_module;
	}
}
