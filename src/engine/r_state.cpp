#include "r_state.h"
#include "engine/font8x8/basic.h"

using namespace gl;

namespace bitum::render {
	CRenderState& RenderState() {
		static CRenderState s_rstate;
		return s_rstate;
	}
	
	bool Init() {
		return RenderState().Init();
	}
	
	void SetScreenSize(unsigned x, unsigned y) {
		RenderState().m_screenSize = Vec2i(x,y);
		RenderState().m_invScreen = GLVec2f(2.0f / x, -2.0f / y);
		
		glViewport(0, 0, x, y);
	}
	
	GLVec4f NormalizeColor(SColor clr) {
		return GLVec4f(
			clr.r / 255.0f,
			clr.g / 255.0f,
			clr.b / 255.0f,
			clr.a / 255.0f
		);
	}
	
	void CRenderState::Deinit() {
		if(m_wireVAO) {
			
		}
		
		if(m_wireVBO) {
			
		}
	}
	
	bool CRenderState::LoadDefaultFont() {
		uint8_t charBuffer[8][8];
		
		glGenVertexArrays(1, &m_primTextVAO);
		glGenBuffers(1, &m_primTextVBO);
		
		glBindVertexArray(m_primTextVAO);
		glBindBuffer(GL_ARRAY_BUFFER, m_primTextVBO);
			
			glBufferData(GL_ARRAY_BUFFER, sizeof(SGlyphInstance)*DEBUG_TEXT_BUFFER_SIZE, NULL, GL_DYNAMIC_DRAW);
			
			glEnableVertexAttribArray(0);
			glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, sizeof(SGlyphInstance), (void*)offsetof(SGlyphInstance, x));
			glVertexAttribDivisor(0, 1);
			
			glEnableVertexAttribArray(1);
			glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof(SGlyphInstance), (void*)offsetof(SGlyphInstance, layer));
			glVertexAttribDivisor(1, 1);
			
		glBindVertexArray(0);
		
		const unsigned start = 32; // space
		
		m_fontTexArray = CreateTextureArray(8, 8, 128 - start, ETextureFormat::AlphaMask);
		if(m_fontTexArray < 0) {
			return false;
		}
		
		unsigned layer = 0;
		for(size_t cp = start; cp < 128; cp++) {
			unsigned char* bitmap = font8x8_basic[cp];
			
			for (unsigned x = 0; x < 8; x++) {
				for (unsigned y = 0; y < 8; y++) {
					bool set = (bitmap[y] & (1u << x)) != 0;
					charBuffer[y][x] = set ? 0xFF : 0x00;
				}
			}
			
			int result = PushTexture(m_fontTexArray, 8, 8, (const uint8_t*)charBuffer);
			if(result < 0) {
				return false;
			}
			
			layer++;
		}
		
		return true;	
	}

	bool CRenderState::Init() {
		bool result = true;
		
		// Built-in font
		
		result = this->LoadDefaultFont();
		if(!result) {
			ShaderLog().Error("Failed to load default font. The engine shall perish now");
			return false;
		}
		
		// ++ Wireframe ++
		
		glGenVertexArrays(1, &m_wireVAO);
		glGenBuffers(1, &m_wireVBO);
		
		glBindVertexArray(m_wireVAO);
		glBindBuffer(GL_ARRAY_BUFFER, m_wireVBO);
			glBufferData(GL_ARRAY_BUFFER, sizeof(m_rectMixMask), m_rectMixMask, GL_STATIC_DRAW);
			
			glEnableVertexAttribArray(0);
			glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(gl::Float)*2, (void*)0);
			
		glBindVertexArray(0);
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		
		// ++ Empty VAO for circles ++
		
		glGenVertexArrays(1, &m_emptyVAO);
		
		return result;
	}
	
	SBuffers CRenderState::GetBuffers(int type) {
		switch (type) {
			case BUFFER_WIREFRAME:		return {m_wireVAO, m_wireVBO};
			case BUFFER_EMPTY:			return {m_emptyVAO, 0};
		}
		
		return {0,0};
	}
	
	Vec2i GetScreenSize() {
		return RenderState().m_screenSize;
	}
}
