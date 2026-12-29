#ifndef BITUM_RENDER_STATE_H
#define BITUM_RENDER_STATE_H

#include "bitum/Render.h"
#include "bitum/Logger.h"
#include "containers/Array.h"

#include "default_texture.h"

namespace bitum::render {
	constexpr unsigned DEBUG_TEXT_BUFFER_SIZE = 2049;
	
	enum {
		BUFFER_EMPTY,
		BUFFER_WIREFRAME
	};
	
	struct SBuffers {
		gl::UInt vao, vbo;
	};
	
	struct SSprite {
		gl::Float x, y;
		gl::Float scale_x, scale_y;
		gl::Float rotation;
		gl::UInt texID;
		GLVec4f color;
	};
	
	struct SGlyphInstance {
		gl::Float x, y, w, h;
		gl::Float layer;
	};
	
	class CRenderState {
		const gl::Float m_rectMixMask[8] = {
			0.0, 0.0,
			1.0, 0.0,
			1.0, 1.0,
			0.0, 1.0
		};
		
		gl::UInt m_emptyVAO = 0;
		
		// Wireframe
		gl::UInt m_wireVAO = 0, m_wireVBO = 0; 
		
		public:
			Vec2i m_screenSize;
			GLVec2f m_invScreen;
			bool m_buffering;
			
			texarray_t m_fontTexArray;
			gl::UInt m_primTextVAO = 0, m_primTextVBO = 0;
			
			CArray<SSprite> m_spriteBuffer;
		
			void Deinit();
			bool Init();
			
			void SetScreenSize(unsigned, unsigned);
			
			SBuffers GetBuffers(int type);
			
			bool LoadDefaultFont();
	};

	CRenderState& RenderState();
	bitum::CLogger& ShaderLog();
}

#endif
