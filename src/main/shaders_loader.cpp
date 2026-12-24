#include "main/main.h"

#include <stdlib.h>
#include <stdio.h>

#include "bitum/Render.h"

#include "CML.h"

namespace bitum_ep {
	inline const char* GetSource(cml::CObject pipe, const char* pipeName, const char* name, bool mandatory) {
		using namespace cml;
		
		CObject objSource = pipe[name];
		
		if(!objSource) {
			if(mandatory) {
				g_epState.logger.Error("Mandatory shader '%s' is missing from the '%s' pipeline", name, pipeName);
				exit(CODE_BAD_MANIFEST);
			}
			return NULL;
		}
		
		if(objSource.Class() != EObjectClass::String) {
			g_epState.logger.Error("Field '%s.%s' must be of string type", pipeName, name);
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
			g_epState.logger.Error("%s", (const char*)buff);
			
			exit(CODE_BAD_MANIFEST);
		}
		
		CObject root = parser.Root();
		
		CObject shaders = root["bitum"]["shaders"];
		if(!shaders || shaders.Class() != EObjectClass::Object) {
			g_epState.logger.Error("Table field 'bitum/shaders' missing");
			exit(CODE_BAD_MANIFEST);
		}
		
		for(size_t i = 0; i < shaders.Length(); i++) {
			const char* pipeName = shaders.IndexName(i);
			CObject objPipe = shaders.Index(i);
			
			const char* vtx  = GetSource(objPipe, pipeName, "vertex", true);
			const char* frag = GetSource(objPipe, pipeName, "fragment", true);
			const char* geom = GetSource(objPipe, pipeName, "geometry", false);
			
			using namespace bitum::render;
			
			pipe_t pipeID = RegisterPipeline(pipeName, vtx, frag, geom);
			if(pipeID < 0) {
				g_epState.logger.Error("Failed to load and compile shaders. See the shaders log for details");
				exit(CODE_GL_FAILURE);
			}
		}
		
		return true;
	}
}
