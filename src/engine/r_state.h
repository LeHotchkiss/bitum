#ifndef BITUM_RENDER_STATE_H
#define BITUM_RENDER_STATE_H

#include "bitum/Render.h"
#include "containers/Array.h"

#include "default_texture.h"

namespace bitum::render {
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
		SColor colorAddon;
	};
	
	class CRenderState {
		const gl::Float m_rectMixMask[8] = {
			0.0, 0.0,
			1.0, 0.0,
			1.0, 1.0,
			0.0, 1.0
		};
		
		texarray_t m_fontTexArray = -1;
		
		gl::UInt m_emptyVAO = 0;
		
		// Wireframe
		gl::UInt m_wireVAO = 0, m_wireVBO = 0; 
		
		public:
			Vec2i m_screenSize;
			GLVec2f m_invScreen;
			bool m_buffering;
			
			CArray<SSprite> m_spriteBuffer;
		
			void Deinit();
			bool Init();
			
			void SetScreenSize(unsigned, unsigned);
			
			SBuffers GetBuffers(int type);
			
			bool LoadDefaultFont();
	};

	CRenderState& RenderState();
}

#endif
