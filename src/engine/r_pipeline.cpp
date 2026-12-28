#include "bitum/Render.h"

#include "bitum/Logger.h"
#include "containers/Table.h"
#include "containers/String.h"

#include "hlib/Util.h"

using namespace gl;

namespace bitum::render {	
	bitum::CLogger& ShaderLog() {
		static bitum::CLogger s_shlog = CLogger("logs/shaders.log");
		return s_shlog;
	}
	
	/*
		A complete shading pipeline
	*/
	class CPipeline {
		UInt m_index = 0;
		CBinTable<CString, Int> m_uniformCache;
		
		UInt CompileShader(const char* name, UInt type, const char* src) {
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
				
				glGetShaderInfoLog(idx, msgLength, NULL, errMsg.Pointer());
				glDeleteShader(idx);
				
				const char* shname;
				switch(type) {
					case GL_VERTEX_SHADER:		shname = "Vertex"; break;
					case GL_FRAGMENT_SHADER:	shname = "Fragment"; break;
					case GL_GEOMETRY_SHADER:	shname = "Geometry"; break;
					default:					shname = "0~0";	break;
				}
				
				ShaderLog().Error("%s shader from '%s':\n%s", shname, name, errMsg.String());
				
				return 0;
			}
			
			return idx;
		}
		
		public:
			CPipeline() = default;
			~CPipeline() = default;
			
			bool LoadShaders(const char* name, const char* vtx, const char* frag, const char* geom = NULL) {
				m_uniformCache.Clear();
				
				if(m_index != 0) {
					glDeleteProgram(m_index);
					m_index = 0;
				}
				
				UInt vtxID = 0, fragID = 0, geomID = 0;
				
				HlibDefer(&,
					if (vtxID != 0)  glDeleteShader(vtxID);
					if (fragID != 0) glDeleteShader(fragID);
					if (geomID != 0) glDeleteShader(geomID);
				);
				
				vtxID = this->CompileShader(name, GL_VERTEX_SHADER, vtx);
				if(vtxID == 0) {
					return false;
				}
				
				fragID = this->CompileShader(name, GL_FRAGMENT_SHADER, frag);
				if(fragID == 0) {
					return false;
				}
				
				if(geom != NULL) {
					geomID = this->CompileShader(name, GL_GEOMETRY_SHADER, geom);
					if(geomID == 0) {
						return false;
					}
				}
				
				m_index = glCreateProgram();
				
				glAttachShader(m_index, vtxID);
				glAttachShader(m_index, fragID);
				
				if(geomID) {
					glAttachShader(m_index, geomID);
				}
				
				Int linkStatus = GL_FALSE;
				glLinkProgram(m_index);
				
				glDetachShader(m_index, vtxID);
				glDetachShader(m_index, fragID);
				if (geomID != 0) {
					glDetachShader(m_index, geomID);
				}
				
				glGetProgramiv(m_index, GL_LINK_STATUS, &linkStatus);
				if(linkStatus == GL_FALSE) {
					Int logLength = 0;
					glGetProgramiv(m_index, GL_INFO_LOG_LENGTH, &logLength);
					
					CString buffer;
					buffer.Resize(logLength);
					
					glGetProgramInfoLog(m_index, logLength, NULL, buffer.Pointer());
					
					ShaderLog().Error("Failed to link pipeline '%s':\n%s", name, buffer.String());
					
					glDeleteProgram(m_index);
					m_index = 0;
					
					return false;
				}
				
				return true;
			}
			
			void Apply() {
				glUseProgram(m_index);
			}
			
			Int FindUniform(const char* name) {
				Int* entry = m_uniformCache.At(name);
				
				if(entry != NULL) {
					return *entry;
				}
				
				Int loc = glGetUniformLocation(m_index, name);
				m_uniformCache.Insert(name, loc);
				
				return loc;
			}
	};
}

namespace bitum::render {
	struct SPipelineHandler {
		pipe_t activePipe;
		bitum::CBinTable<bitum::CString, CPipeline> reg;
	};
	
	SPipelineHandler& PipeHandler() {
		static SPipelineHandler g_pipehandle;
		return g_pipehandle;
	}
	
	pipe_t RegisterPipeline(const char* name, const char* vtx, const char* frag, const char* geom) {
		CPipeline pipe;
		bool result = pipe.LoadShaders(name, vtx, frag, geom);
		if(!result) {
			return pipe_t{-1};
		}
		
		size_t index = PipeHandler().reg.Insert(name, pipe);
		
		ShaderLog().Info("Successfully loaded pipeline '%s' at index %ld", name, index);
		
		pipe_t out; out.id = index;
		
		return out;
	}
	
	pipe_t GetPipelineIndex(const char* name) {
		if(!PipeHandler().reg.HasKey(name)) {
			return pipe_t{-1};
		}
		
		pipe_t out;
		out.id = PipeHandler().reg.FindIndex(name);
		return out;
	}
	
	bool SetActivePipeline(pipe_t idx) {		
		PipeHandler().activePipe = idx;
		PipeHandler().reg.Index(idx.id).Apply();
		return true;
	}
	
	pipe_t GetActivePipeline() {
		return PipeHandler().activePipe;
	}
	
	Int GetUniformLocation(pipe_t idx, const char* name) {
		CPipeline& pipeline = PipeHandler().reg.Index(idx.id);
		return pipeline.FindUniform(name);
	}
}
