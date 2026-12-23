#include "main/main.h"

#include <stdlib.h>
#include <stdio.h>

#include "bitum/Render.h"

#include "CML.h"

namespace bitum_ep {
	inline const char* GetSource(cml::CObject pipe, const char* pipeName, const char* name) {
		using namespace cml;
		
		CObject objSource = pipe[name];
		if(!objSource || objSource.Class() != EObjectClass::String) {
			LogMessage("ERROR: shader '{}.{}' is not a valid source\n", pipeName, name);
			exit(CODE_BAD_MANIFEST);
		}
		
		return objSource.AsString();
	}
	
	bool LoadShaders() {
		using namespace cml;
		
		bitum::SModuleInfo info = g_epState.currentModule->GetInfo();
		
		CTextParser parser;
		
		parser.RegisterSearchPath(info.home);
		
		char pathBuffer[1024];
		snprintf(pathBuffer, sizeof(pathBuffer), "%s/%s", info.home, info.manifest);
		
		ETextError code = parser.Parse(pathBuffer);
		
		if(code != ETextError::Ok) {
			char buff[128];
			parser.FormatError(code, buff, sizeof(buff));
			LogMessage("{}\n", (const char*)buff);
			
			exit(CODE_BAD_MANIFEST);
		}
		
		CObject root = parser.Root();
		
		CObject shaders = root["bitum"]["shaders"];
		if(!shaders || shaders.Class() != EObjectClass::Object) {
			LogMessage("ERROR: table field bitum/shaders missing\n");
			exit(CODE_BAD_MANIFEST);
		}
		
		for(size_t i = 0; i < shaders.Length(); i++) {
			const char* pipeName = shaders.IndexName(i);
			CObject objPipe = shaders.Index(i);
			
			const char* vtx  = GetSource(objPipe, pipeName, "vertex");
			const char* frag = GetSource(objPipe, pipeName, "fragment");
			const char* geom = GetSource(objPipe, pipeName, "geometry");
			
			using namespace bitum::render;
			
			pipe_t pipeID = RegisterPipeline(pipeName, vtx, frag, geom);
			if(pipeID < 0) {
				LogMessage("Failed to load and compile shaders. See 'shaders.log' for details\n");
				exit(CODE_GL_FAILURE);
			}
		}
		
		return true;
	}
}
