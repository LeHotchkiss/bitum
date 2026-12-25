#include "bitum/Render.h"

#include "bitum/Math.h"

using namespace gl;

namespace bitum::render {
	#define applyMask(_r, _g, _b, _a) colorMask[0] = _r;\
									  colorMask[1] = _g;\
									  colorMask[2] = _b;\
									  colorMask[3] = _a;

	texture_t UploadTexture(const uint8_t* data, Int w, Int h, ETextureFormat channels) {
		if(!bitum::math::IsPOT(w) || !bitum::math::IsPOT(h)) {
			return -1;
		}
		
		GLenum internalFormat, dataFormat;
		GLint colorMask[4];
		
		switch (channels) {
			case ETextureFormat::Grayscale:
				internalFormat 	= GL_R8;
				dataFormat		= GL_RED;
				applyMask(GL_RED, GL_RED, GL_RED, GL_ONE);
				break;
				
			case ETextureFormat::AlphaMask:
				internalFormat 	= GL_R8;
				dataFormat		= GL_RED;
				applyMask(GL_ONE, GL_ONE, GL_ONE, GL_RED);
				break;
				
			case ETextureFormat::GrayscaleAlpha:
				internalFormat 	= GL_RG8;
				dataFormat		= GL_RG;
				applyMask(GL_RED, GL_RED, GL_RED, GL_GREEN);
				break;
				
			case ETextureFormat::RGB:
				internalFormat	= GL_RGB8;
				dataFormat		= GL_RGB;
				applyMask(GL_RED, GL_GREEN, GL_BLUE, GL_ONE);
				break;
				
			case ETextureFormat::RGBA:
				internalFormat	= GL_RGBA8;
				dataFormat		= GL_RGBA;
				applyMask(GL_RED, GL_GREEN, GL_BLUE, GL_ALPHA);
				break;
				
			default:
				internalFormat 	= GL_R8;
				dataFormat		= GL_RED;
				applyMask(GL_RED, GL_RED, GL_RED, GL_ONE);
				break;
		}
		
		GLuint idx = 0;
		
		glGenTextures(1, &idx);
		glBindTexture(GL_TEXTURE_2D, idx);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
			glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, colorMask);
			
			glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
			glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, w, h, 0, dataFormat, GL_UNSIGNED_BYTE, (UByte*)data);
		glBindTexture(GL_TEXTURE_2D, 0);
		
		return (texture_t)idx;
	}
	
	#undef applyMask
}
