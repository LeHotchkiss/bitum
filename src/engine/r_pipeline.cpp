#include "bitum/Render.h"

namespace bitum::render {
	GLuint CPipeline::CompileShader(GLuint type, const char* src) {
		GLuint idx = glCreateShader(type);
		
		if(idx == 0) { m_error = "Failed to create shader object"; return 0; }
		
		glShaderSource(idx, 1, &src, NULL);
		glCompileShader(idx);
		
		GLint compiled;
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
	
	const char* CPipeline::GetError() {
		return m_error.String();
	}
	
	bool CPipeline::LoadShaders(const char* vtx, const char* frag, const char* geom) {
		if(m_index != 0) {
			glDeleteProgram(m_index);
		}
		
		
	}
}
