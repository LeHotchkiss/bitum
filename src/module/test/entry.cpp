#include <stdio.h>

#include "bitum/Module.h"
#include "bitum/Render.h"
#include "bitum/Filesystem.h"

#include "containers/String.h"

#include "bitum/Matrix.h"

class CTestModule : public bitum::IModule {	
	bitum::CString m_text;
	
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
			
			using namespace bitum;
			
			hlib::IFile* fp = FileOpen("assets/default.cml", hlib::EFileMode::Read);
			if(!fp) {
				return -1;
			}
			
			hlib::SFileInfo info = fp->GetInfo();
			m_text.Resize(info.size);
					
			fp->Read(m_text.Pointer(), info.size);
			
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
			//render::DrawCircle(Vec2f(200), 50, {255,0,0,128});
			
			render::DrawSimpleText(m_text.String(), Vec2f(10), 2.0f, {255,255,0,255});
			
			Mat2f test(
				1, 2,
				3, 4
			);
			
			Vec2f col0 = test[0];
			
			Mat2f test3 = Mat2f(test);
			
			return true;
		}
};

extern "C" {
	bitum::IModule* bitum_get_module() {
		static CTestModule s_module;
		return (bitum::IModule*)&s_module;
	}
}
