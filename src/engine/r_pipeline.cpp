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
		CString m_error;
		
		GLuint CompileShader(UInt type, const char* src) {
			UInt idx = glCreateShader(type);
			
			if(idx == 0) { m_error = "Failed to create shader object"; return 0; }
			
			glShaderSource(idx, 1, &src, NULL);
			glCompileShader(idx);
			
			Int compiled;
			glGetShaderiv(idx, GL_COMPILE_STATUS, &compiled);
			
			if(!compiled) {
				int msgLength;
				glGetShaderiv(idx, GL_INFO_LOG_LENGTH, &msgLength);
				m_error.Resize(msgLength);
				
				glGetShaderInfoLog(idx, msgLength, &msgLength, m_error.Pointer());
				glDeleteShader(idx);
				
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
				
				return true;
			}
			
			void Apply();
			
			const char* GetError() {
				return m_error.String();
			}
			
			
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
			return 0;
		}
		
		size_t index = g_pipelineHandler.reg.Insert(name, pipe);
		return (pipe_t)index;
	}
	
	pipe_t GetPipelineIndex(const char* name) {
		if(!g_pipelineHandler.reg.HasKey(name)) {
			return 0;
		}
		
		return g_pipelineHandler.reg.FindIndex(name);
	}
	
	bool SetActivePipeline(pipe_t idx) {
		if(idx > g_pipelineHandler.reg.Length()) {
			return false;
		}
		
		g_pipelineHandler.activePipe = idx;
	}
	
	pipe_t GetActivePipeline() {
		return g_pipelineHandler.activePipe;
	}
}
