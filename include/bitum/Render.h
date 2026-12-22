#ifndef BITUM_API_RENDER_H
#define BITUM_API_RENDER_H

#include <stddef.h>

#include "bitum/Vector.h"
#include "containers/String.h"

namespace gl {
	#include "glad/glad.h"
	
	using Byte = GLbyte;
	using UByte = GLubyte;
	
	using Short = GLshort;
	using UShort = GLushort;
	
	using Int = GLint;
	using UInt = GLuint;
	
	using Int64 = GLint64;
	using UInt64 = GLuint64;
	
	using Float = GLfloat;
	using Double = GLdouble;
}

namespace bitum::render {
	using GLVec2f = bitum::CVector<gl::Float, 2>;
	using GLVec2i = bitum::CVector<gl::Int, 2>;
	
	using GLVec3f = bitum::CVector<gl::Float, 3>;
	using GLVec3i = bitum::CVector<gl::Int, 3>;
	
	using GLVec4f = bitum::CVector<gl::Float, 4>;
	using GLVec4i = bitum::CVector<gl::Int, 4>;
}

// Shader pipes
namespace bitum::render {	
	/*
		A handle for a Bitum rendering pipeline. Pipeline #0 is an
		engine fallback and is used as a error value.
	*/
	using pipe_t = size_t;
	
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

// Texture
namespace bitum::render {
	using texture_t = size_t;
	
	texture_t UploadTexture(const gl::UByte* data, gl::Int w, gl::Int h, gl::Int channels);
}

// Utility
namespace bitum::render {
	inline Vec2f ScreenToPixels(Vec2f);
	inline Vec2f PixelsToScreen(Vec2f);
}

// Render buffer
namespace bitum::render {
	struct SVertex {
		gl::Float x,y,z;
	};
	
	void PushGeometry(const SVertex* pts, size_t amount);
	
	void SendBuffer();
	void FlushBuffer();
}

#endif
