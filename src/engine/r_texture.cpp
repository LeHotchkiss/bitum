#include "bitum/Render.h"

#include "bitum/Math.h"

#include "containers/Array.h"

using namespace gl;

#define applyMask(_r, _g, _b, _a) colorMask[0] = _r;\
								  colorMask[1] = _g;\
								  colorMask[2] = _b;\
								  colorMask[3] = _a;

/*
	Sprites are stored inside Texture2D arrays. There are 7 
	of them, starting with 64x64 one, then 128, etc, up to 4096.
	Images are differentiated by their largest side, e.g. the
	128x1024 boober will get into 1024x1024 array.
	
	Every DrawSprite call goes to the cache, and then gets
	rendered by one huge-ass batch with every other cached sprite
	with the same size criteria. So about 5 to 6 draw calls per frame.
	
	sprite_t is a bitmask, because i want it to be the same number-based
	handle like pipe_t and others. Every index is artificially incremented
	by 1 to make value 0 the error one, since the int type is unsigned:
	
		+ sizeIndex, 4 bits
			The index of the size array
			
		+ arrayIndex, 14 bits
			The index of the OpenGL Texture2D array inside the
			previous one
			
		+ layerIndex, 14 bits
			Layer number inside the Texture2D array. The actual
			sprite location. Finally.
*/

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
	};
	
	class CTextureHandler {
		using bucket_t = CArray<STextureArray>;
		
		CArray<STexture> m_textures;
		
		union UIndexConverter {
			uint32_t word;
			struct {
				uint16_t bucket;
				uint16_t handle;
			} bytes;
		};
		
		struct SSpriteIndexMask {
			uint32_t sizeIndex		: 4;
			uint32_t arrayIndex		: 14;
			uint32_t handleIndex	: 14;
		};
		
		// buckets 64 -> 4096, 7 in total
		bucket_t m_texArraysBuckets[7];
		
		texarray_t AddTextureArray(UInt idx, UInt w, UInt h, UInt layers) {
			const Int side = bitum::math::Max(w, h);
			
			#define PUT(_bucket) 	m_texArraysBuckets[_bucket].PushBack({w, h, layers, idx});					\
									return this->PackIndex(_bucket, m_texArraysBuckets[_bucket].Length()-1)
			
			switch (side) {
				case 1: case 2: case 4:
				case 8: case 16: case 32:
				
				case 64:		PUT(0);
				case 128:		PUT(1);
				case 256:		PUT(2);
				case 512:		PUT(3);
				case 1024:		PUT(4);
				case 2048:		PUT(5);
				case 4096:		PUT(6);
			}
			
			return -1;
		}
		
		void UnpackIndex(texarray_t idx, unsigned& bucket, unsigned& handle) {
			UIndexConverter doohickey;
			
			doohickey.word = idx;
			
			bucket = doohickey.bytes.bucket;
			handle = doohickey.bytes.handle;
		}
		
		texarray_t PackIndex(unsigned bucket, unsigned index) {
			UIndexConverter doohickey;
			
			doohickey.bytes.bucket = bucket;
			doohickey.bytes.handle = index;
			
			return doohickey.word;
		}
		
		public:
			CTextureHandler() {
				const size_t bucketsNum = sizeof(m_texArraysBuckets) / sizeof(*m_texArraysBuckets);
				for(size_t i = 0; i < bucketsNum; i++) {
					bucket_t& current = m_texArraysBuckets[i];
					current.Reserve(4);
				}
			}
			
			texture_t UploadTexture(const uint8_t* data, UInt w, UInt h, ETextureFormat channels) {
				if(!bitum::math::IsPOT(w) || !bitum::math::IsPOT(h)) {
					return -1;
				}
				
				if(w > MAX_TEXTURE_SIZE || h > MAX_TEXTURE_SIZE) {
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
				
				m_textures.PushBack({idx, w, h, channels});
				return m_textures.Length()-1;
			}
			
			texarray_t CreateTextureArray(UInt w, UInt h, UInt layers) {
				if(!bitum::math::IsPOT(w) || !bitum::math::IsPOT(h)) {
					return -1;
				}
				
				if(w > MAX_TEXTURE_SIZE || h > MAX_TEXTURE_SIZE) {
					return -1;
				}
				
				UInt idx = 0;
				
				glGenTextures(1, &idx);
				glBindTexture(GL_TEXTURE_2D_ARRAY, idx);
					
					glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
					glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
					glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
					glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
					
					glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA8, w, h, layers, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
				
				glBindTexture(GL_TEXTURE_2D_ARRAY, 0);
				
				return this->AddTextureArray(idx, w, h, layers);
			}
			
			bool UploadTextureLayer(texarray_t idx, UInt layer, UInt w, UInt h, const uint8_t* data) {
				unsigned bucket, index;
				
				this->UnpackIndex(idx, bucket, index);
				
				bucket_t& buck = m_texArraysBuckets[bucket];
				STextureArray array = buck[index];
				
				if(w > array.w || h > array.h) {
					return false;
				}
				
				glBindTexture(GL_TEXTURE_2D_ARRAY, array.handle);
					glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
					glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, layer, w, h, 1, GL_RGBA, GL_UNSIGNED_BYTE, data);
				glBindTexture(GL_TEXTURE_2D_ARRAY, 0);
				
				return true;
			}
			
			sprite_t PushSprite(const char* bitmap, UInt w, UInt h) {
				SSpriteIndexMask doohickey;
				
				unsigned sizeIndex, bucketIndex, glHandle;
				texarray_t texArrayData;
			}
	};
	
	CTextureHandler& TextureHandler() {
		static CTextureHandler s_texh;
		return s_texh;
	}
	
	texture_t UploadTexture(const uint8_t* data, gl::UInt w, gl::UInt h, ETextureFormat channels) {
		return TextureHandler().UploadTexture(data, w, h, channels);
	}
	
	texarray_t CreateTextureArray(gl::UInt w, gl::UInt h, gl::UInt layers) {
		return TextureHandler().CreateTextureArray(w, h, layers);
	}
	
	void UploadTextureLayer(texarray_t array, gl::UInt layer, gl::UInt w, gl::UInt h, const uint8_t* data) {
		TextureHandler().UploadTextureLayer(array, layer, w, h, data);
	}
	
	sprite_t UploadSprite(const char* bitmap, UInt w, UInt h) {
		return TextureHandler().PushSprite(bitmap, w, h);
	}
}
