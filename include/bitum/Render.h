#ifndef BITUM_API_RENDER_H
#define BITUM_API_RENDER_H

#include <stddef.h>

#include "containers/String.h"
#include "glad/glad.h"

namespace bitum::render {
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
}

#endif
