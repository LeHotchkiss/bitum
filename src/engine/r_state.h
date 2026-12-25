#ifndef BITUM_RENDER_STATE_H
#define BITUM_RENDER_STATE_H

#include "bitum/Render.h"
#include "default_texture.h"

namespace bitum::render {
	enum {
		BUFFER_EMPTY,
		BUFFER_WIREFRAME
	};
	
	struct SBuffers {
		gl::UInt vao, vbo;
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
		
			void Deinit();
			bool Init();
			
			void SetScreenSize(unsigned, unsigned);
			
			SBuffers GetBuffers(int type);
	};
	
	extern CRenderState g_rstate;	
}

#endif
