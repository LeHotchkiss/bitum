#ifndef BITUM_API_RENDER_H
#define BITUM_API_RENDER_H

#include <stddef.h>

#include "containers/String.h"
#include "glad/glad.h"

namespace bitum::render {	
	/*
		A handle for a Bitum rendering pipeline. Pipeline #0 is an
		engine fallback and is used as a error value.
	*/
	using pipe_t = size_t;
	
	/*
		A complete shading pipeline
	*/
	class CPipeline {		
		GLuint m_index = 0;
		string_t m_error;
		
		GLuint CompileShader(GLuint type, const char* src);
		
		public:
			CPipeline() = default;
			~CPipeline();
			
			bool LoadShaders(const char* vtx, const char* frag, const char* geom = NULL);
			void Apply();
			
			const char* GetError();
	};
	
	/*
		Register a named pipeline and get it`s handle
	*/
	inline pipe_t RegisterPipeline(const char* name, const char* vtx, const char* frag, const char* geom = NULL);
	
	/*
		Get a pipe`s handle by it`s name
	*/
	inline pipe_t GetPipelineIndex(const char* name);
	
	inline bool SetActivePipeline(pipe_t idx);
	inline pipe_t GetActivePipeline();
}

#endif
