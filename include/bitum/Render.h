#ifndef BITUM_API_RENDER_H
#define BITUM_API_RENDER_H

#include <stddef.h>

#include "bitum/Vector.h"
#include "containers/String.h"

#define DECLARE_HANDLE(_name)\
	using _name = bitum::render::detail::Handle<struct _name##_tag, int32_t>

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

namespace bitum::render::detail {
	template <typename tag_t, typename value_t>
	struct Handle {
		using this_t = Handle<tag_t, value_t>;
		
		value_t id = -1;
		
		template <typename int_t>
		constexpr bool operator>(int_t x) const {
			return id > x;
		}
		
		template <typename int_t>
		constexpr bool operator<(int_t x) const {
			return id < x;
		}
		
		template <typename int_t>
		constexpr bool operator==(int_t x) const {
			return id == x;
		}
		
		template <typename int_t>
		constexpr bool operator!=(int_t x) const {
			return id != x;
		}
		
		constexpr bool operator>(this_t x) const {
			return id > x.id;
		}
		
		constexpr bool operator<(this_t x) const {
			return id < x.id;
		}
		
		constexpr bool operator==(this_t x) const {
			return id == x.id;
		}
		
		constexpr bool operator!=(this_t x) const {
			return id != x.id;
		}
		
		constexpr explicit operator bool() const {
			return id >= 0;
		}
	};
}

// Shader pipes
namespace bitum::render {	
	/*
		A handle for a Bitum rendering pipeline
	*/
	DECLARE_HANDLE(pipe_t);
	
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

// Textures stuff
namespace bitum::render {	
	DECLARE_HANDLE(texture_t);
	DECLARE_HANDLE(texarray_t);
	DECLARE_HANDLE(sprite_t);
	
	enum class ETextureFormat : int {
		Grayscale,
		AlphaMask,
		GrayscaleAlpha,
		RGB,
		RGBA
	};
	
	struct STextureArray2D {
		gl::UInt width, height;
		gl::UInt layers;
		ETextureFormat format;
		gl::UInt handle;
	};
	
	texarray_t CreateTextureArray(gl::UInt w, gl::UInt h, gl::UInt layers, ETextureFormat texFormat);
	int PushTexture(texarray_t id, gl::UInt w, gl::UInt h, const uint8_t* bitmap);
	
	void GetTextureArrayInfo(texarray_t id, STextureArray2D& data);
	
	texture_t CreateTexture(const uint8_t* bitmap, gl::UInt w, gl::UInt h, ETextureFormat texFormat);
	sprite_t CreateSprite(const char* bitmap, gl::UInt w, gl::UInt h);
}

// Utility
namespace bitum::render {
	struct SColor {
		uint8_t r,g,b,a;
	};
	
	void SetScreenSize(unsigned, unsigned);
	Vec2i GetScreenSize();
	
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
	
	/*
		Primitive text rendering for debugging.
		Only supports ASCII strings up to 1024 characters long
	*/
	void DrawSimpleText(const char* text, Vec2f pos, float scale, SColor color);
}

#undef DECLARE_HANDLE

#endif
