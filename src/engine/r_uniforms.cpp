#include "bitum/Render.h"

using namespace gl;

namespace bitum::render {	
	static_assert(sizeof(GLVec2f) == sizeof(Float)*2);
	static_assert(sizeof(GLVec3f) == sizeof(Float)*3);
	static_assert(sizeof(GLVec4f) == sizeof(Float)*4);
	
	static_assert(sizeof(GLVec2i) == sizeof(Float)*2);
	static_assert(sizeof(GLVec3i) == sizeof(Float)*3);
	static_assert(sizeof(GLVec4i) == sizeof(Float)*4);
	
	// defaults
	
	void PushUniform(Int loc, Int data) {
		glUniform1i(loc, data);
	}
	
	void PushUniform(Int loc, Float data) {
		glUniform1f(loc, data);
	}
	
	// float vectors
	
	void PushUniform(Int loc, GLVec2f data) {
		glUniform2f(loc, data.x(), data.y());
	}
	
	void PushUniform(Int loc, GLVec3f data) {
		glUniform3f(loc, data.x(), data.y(), data.z());
	}
	
	void PushUniform(Int loc, GLVec4f data) {
		glUniform4f(loc, data.x(), data.y(), data.z(), data.w());
	}
	
	// int vectors
	
	void PushUniform(Int loc, GLVec2i data) {
		glUniform2i(loc, data.x(), data.y());
	}
	
	void PushUniform(Int loc, GLVec3i data) {
		glUniform3i(loc, data.x(), data.y(), data.z());
	}
	
	void PushUniform(Int loc, GLVec4i data) {
		glUniform4i(loc, data.x(), data.y(), data.z(), data.w());
	}
	
	// default arrays
	
	void PushUniformArray(Int loc, Int* data, size_t len) {
		glUniform1iv(loc, len, data);
	}
	
	void PushUniformArray(Int loc, Float* data, size_t len) {
		glUniform1fv(loc, len, data);
	}
	
	// float vector arrays
	
	void PushUniformArray(Int loc, GLVec2f* data, size_t len) {
		glUniform2fv(loc, len, (Float*)data);
	}
	
	void PushUniformArray(Int loc, GLVec3f* data, size_t len) {
		glUniform3fv(loc, len, (Float*)data);
	}
	
	void PushUniformArray(Int loc, GLVec4f* data, size_t len) {
		glUniform4fv(loc, len, (Float*)data);
	}
	
	// int vector arrays
	
	void PushUniformArray(Int loc, GLVec2i* data, size_t len) {
		glUniform2iv(loc, len, (Int*)data);
	}
	
	void PushUniformArray(Int loc, GLVec3i* data, size_t len) {
		glUniform3iv(loc, len, (Int*)data);
	}
	
	void PushUniformArray(Int loc, GLVec4i* data, size_t len) {
		glUniform4iv(loc, len, (Int*)data);
	}
}
