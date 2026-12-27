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
		A handle for a Bitum rendering pipeline
	*/
	using pipe_t = int32_t;
	
	/*
		Register a named pipeline and get it`s handle
	*/
	pipe_t RegisterPipeline(const char* name, const char* vtx, const char* frag, const char* geom = NULL);
	
	/*
		Get a pipe`s handle by it`s name
	*/
	pipe_t GetPipelineIndex(const char* name);
	
	bool SetActivePipeline(pipe_t idx);
	pipe_t GetActivePipeline();
	
	gl::Int GetUniformLocation(pipe_t idx, const char* name);
}

// Uniforms
namespace bitum::render {
	void PushUniform(gl::Int, gl::Int);
	void PushUniform(gl::Int, gl::Float);
	
	void PushUniform(gl::Int, GLVec2f);
	void PushUniform(gl::Int, GLVec3f);
	void PushUniform(gl::Int, GLVec4f);
	
	void PushUniform(gl::Int, GLVec2i);
	void PushUniform(gl::Int, GLVec3i);
	void PushUniform(gl::Int, GLVec4i);
	
	void PushUniformArray(gl::Int, gl::Int*, size_t);
	void PushUniformArray(gl::Int, gl::Float*, size_t);
	
	void PushUniformArray(gl::Int, GLVec2f*, size_t);
	void PushUniformArray(gl::Int, GLVec3f*, size_t);
	void PushUniformArray(gl::Int, GLVec4f*, size_t);
	
	void PushUniformArray(gl::Int, GLVec2i*, size_t);
	void PushUniformArray(gl::Int, GLVec3i*, size_t);
	void PushUniformArray(gl::Int, GLVec4i*, size_t);
}

// Texture
namespace bitum::render {
	using texture_t = int32_t;
	using texarray_t = int32_t;
	using sprite_t = int32_t;
	
	enum class ETextureFormat : int {
		Grayscale,
		AlphaMask,
		GrayscaleAlpha,
		RGB,
		RGBA
	};
	
	texture_t UploadTexture(const uint8_t* data, gl::UInt w, gl::UInt h, ETextureFormat channels);
	
	texarray_t CreateTextureArray(gl::UInt w, gl::UInt h, gl::UInt layers);
	void UploadTextureLayer(texarray_t array, gl::UInt layer, gl::UInt w, gl::UInt h, const uint8_t* data);
	
	sprite_t UploadSprite(const char* bitmap, gl::UInt w, gl::UInt h);
}

// Utility
namespace bitum::render {
	struct SColor {
		uint8_t r,g,b,a;
	};
	
	void SetScreenSize(unsigned, unsigned);
	
	Vec2f ScreenToPixels(Vec2f);
	Vec2f PixelsToScreen(Vec2f);
	
	GLVec4f NormalizeColor(SColor);
}

// Render
namespace bitum::render {	
	bool Init();
	
	void SetBuffering(bool);
	void SendBuffer();
	void FlushBuffer();
	
	void SetLineWidth(unsigned);
	
	void DrawRect(Vec2f pos1, Vec2f pos2, SColor color);
	void DrawFilledRect(Vec2f pos1, Vec2f pos2, SColor color);
	
	void DrawCircle(Vec2f pos, float radius, SColor color);
	void DrawFilledCircle(Vec2f pos, float radius, SColor color);
}

#endif
