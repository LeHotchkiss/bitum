#include "bitum/Render.h"

#include "containers/Table.h"
#include "containers/String.h"

using namespace gl;

namespace bitum::render {
	/*
		A complete shading pipeline
	*/
	class CPipeline {		
		UInt m_index = 0;
		
		UInt CompileShader(UInt type, const char* src) {
			UInt idx = glCreateShader(type);
			
			if(idx == 0) { return 0; }
			
			glShaderSource(idx, 1, &src, NULL);
			glCompileShader(idx);
			
			Int compiled;
			glGetShaderiv(idx, GL_COMPILE_STATUS, &compiled);
			
			if(!compiled) {
				CString errMsg;
				int msgLength;
				glGetShaderiv(idx, GL_INFO_LOG_LENGTH, &msgLength);
				errMsg.Resize(msgLength);
				
				glGetShaderInfoLog(idx, msgLength, &msgLength, errMsg.Pointer());
				glDeleteShader(idx);
				
				puts(errMsg.String());
				
				return 0;
			}
			
			return idx;
		}
		
		public:
			CPipeline() = default;
			~CPipeline() = default;
			
			bool LoadShaders(const char* vtx, const char* frag, const char* geom = NULL) {
				if(m_index != 0) {
					glDeleteProgram(m_index);
					m_index = 0;
				}
				
				UInt vtxID = this->CompileShader(GL_VERTEX_SHADER, vtx);
				if(vtxID == 0) {
					return false;
				}
				
				UInt fragID = this->CompileShader(GL_FRAGMENT_SHADER, frag);
				if(fragID == 0) {
					return false;
				}
				
				UInt geomID = this->CompileShader(GL_GEOMETRY_SHADER, geom);
				if(geomID == 0) {
					return false;
				}
				
				
				
				return true;
			}
			
			void Apply();
	};
}

namespace bitum::render {
	struct {
		pipe_t activePipe = 0;
		bitum::CBinTable<bitum::CString, CPipeline> reg;
	} g_pipelineHandler;
	
	pipe_t RegisterPipeline(const char* name, const char* vtx, const char* frag, const char* geom) {
		CPipeline pipe;
		bool result = pipe.LoadShaders(vtx, frag, geom);
		if(!result) {
			return -1;
		}
		
		size_t index = g_pipelineHandler.reg.Insert(name, pipe);
		return (pipe_t)index;
	}
	
	pipe_t GetPipelineIndex(const char* name) {
		if(!g_pipelineHandler.reg.HasKey(name)) {
			return -1;
		}
		
		return g_pipelineHandler.reg.FindIndex(name);
	}
	
	bool SetActivePipeline(pipe_t idx) {		
		g_pipelineHandler.activePipe = idx;
		return true;
	}
	
	pipe_t GetActivePipeline() {
		return g_pipelineHandler.activePipe;
	}
}
