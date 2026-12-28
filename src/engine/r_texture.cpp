#include "bitum/Render.h"

#include "bitum/Math.h"

#include "containers/Array.h"

#include <assert.h>

using namespace gl;

#define applyMask(_r, _g, _b, _a) colorMask[0] = _r;\
								  colorMask[1] = _g;\
								  colorMask[2] = _b;\
								  colorMask[3] = _a;

namespace bitum::render {
	struct STexture {
		UInt handle = 0;
		UInt w = 0, h = 0;
		ETextureFormat format;
	};
	
	struct STextureArray {
		UInt w = 0, h = 0;
		UInt layers = 0;
		UInt handle = 0;
		UInt end = 0;
		ETextureFormat format;
	};
	
	class CTextureHandler {
		struct STexFormatInfo {
			UInt glInternalType, glExternalType;
			Int glSwizMask[4];
		};
		
		CArray<STexture> m_textures;
		CArray<STextureArray> m_texArrays;
		
		STexFormatInfo UnpackTexFormat(ETextureFormat fmt) {
			switch (fmt) {
				case ETextureFormat::AlphaMask:
					return {
						GL_R8, GL_RED,
						{GL_ONE, GL_ONE, GL_ONE, GL_RED}
					};

				case ETextureFormat::Grayscale:
					return {
						GL_R8, GL_RED,
						{GL_RED, GL_RED, GL_RED, GL_ONE}
					};
					
				case ETextureFormat::GrayscaleAlpha:
					return {
						GL_RG8, GL_RG,
						{GL_RED, GL_RED, GL_RED, GL_GREEN}
					};
					
				case ETextureFormat::RGB:
					return {
						GL_RGB8, GL_RGB,
						{GL_RED, GL_GREEN, GL_BLUE, GL_ONE}
					};
					
				case ETextureFormat::RGBA:
					return {
						GL_RGBA8, GL_RGBA,
						{GL_RED, GL_GREEN, GL_BLUE, GL_ALPHA}
					};
			}
			
			assert(false && "Boo! enum-switch desync!");
			return {};
		}
		
		public:			
			texture_t UploadTexture(const uint8_t* data, UInt w, UInt h, ETextureFormat fmt) {
				if(!bitum::math::IsPOT(w) || !bitum::math::IsPOT(h)) {
					return texture_t{-1};
				}
				
				if(w > MAX_TEXTURE_SIZE || h > MAX_TEXTURE_SIZE) {
					return texture_t{-1};
				}
				
				STexFormatInfo info = this->UnpackTexFormat(fmt);
				
				UInt idx = 0;
				
				glGenTextures(1, &idx);
				glBindTexture(GL_TEXTURE_2D, idx);
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
					glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, info.glSwizMask);
					
					glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
					glTexImage2D(GL_TEXTURE_2D, 0, info.glInternalType, w, h, 0, info.glInternalType, GL_UNSIGNED_BYTE, (UByte*)data);
				glBindTexture(GL_TEXTURE_2D, 0);
				
				m_textures.PushBack({idx, w, h, fmt});
				
				texture_t out; out.id = m_textures.Length()-1;
				
				return out;
			}
			
			texarray_t CreateTextureArray(UInt w, UInt h, UInt layers, ETextureFormat fmt) {
				if(!bitum::math::IsPOT(w) || !bitum::math::IsPOT(h)) {
					return texarray_t{-1};
				}
				
				if(w > MAX_TEXTURE_SIZE || h > MAX_TEXTURE_SIZE) {
					return texarray_t{-1};
				}
				
				STexFormatInfo info = this->UnpackTexFormat(fmt);
				
				UInt idx = 0;
				
				glGenTextures(1, &idx);
				glBindTexture(GL_TEXTURE_2D_ARRAY, idx);
					
					glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
					glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
					glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
					glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
					glTexParameteriv(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_SWIZZLE_RGBA, info.glSwizMask);
					
					glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, info.glInternalType, w, h, layers, 0, info.glExternalType, GL_UNSIGNED_BYTE, NULL);
				
				glBindTexture(GL_TEXTURE_2D_ARRAY, 0);
				
				m_texArrays.PushBack({w, h, layers, idx, 0, fmt});
				
				texarray_t out; out.id = m_texArrays.Length()-1;
				
				return out;
			}
			
			int UploadTextureLayer(texarray_t id, UInt w, UInt h, const uint8_t* data) {
				STextureArray& array = m_texArrays[id.id];
				
				if(w > array.w || h > array.h) {
					return -1;
				}
				
				if(array.end >= array.layers) {
					return -1;
				}
				
				STexFormatInfo fmtInfo = this->UnpackTexFormat(array.format);
				
				glBindTexture(GL_TEXTURE_2D_ARRAY, array.handle);
					glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
					glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, array.end, w, h, 1, fmtInfo.glExternalType, GL_UNSIGNED_BYTE, data);
				glBindTexture(GL_TEXTURE_2D_ARRAY, 0);
				
				return array.end++;
			}
			
			void GetTextureArrayInfo(texarray_t id, STextureArray2D& data) {
				STextureArray info = m_texArrays[id.id];
				
				data.width = info.w;
				data.height = info.h;
				data.layers = info.layers;
				data.format = info.format;
				data.handle = info.handle;
			}
	};
	
	CTextureHandler& TextureHandler() {
		static CTextureHandler s_texh;
		return s_texh;
	}
	
	texture_t CreateTexture(const uint8_t* data, gl::UInt w, gl::UInt h, ETextureFormat texFormat) {
		return TextureHandler().UploadTexture(data, w, h, texFormat);
	}
	
	texarray_t CreateTextureArray(gl::UInt w, gl::UInt h, gl::UInt layers, ETextureFormat texFormat) {
		return TextureHandler().CreateTextureArray(w, h, layers, texFormat);
	}
	
	int PushTexture(texarray_t id, gl::UInt w, gl::UInt h, const uint8_t* bitmap) {
		return TextureHandler().UploadTextureLayer(id, w, h, bitmap);
	}
	
	void GetTextureArrayInfo(texarray_t id, STextureArray2D& data) {
		TextureHandler().GetTextureArrayInfo(id, data);
	}
}
