#include "bitum/Render.h"
#include "r_state.h"

using namespace gl;

namespace bitum::render {
	template <typename value_t>
	inline void PushUniform(pipe_t pipeID, const char* name, value_t data) {
		PushUniform(GetUniformLocation(pipeID, name), data);
	}
	
	// Bitum vector -> OpenGL vector, for safety
	inline GLVec2f Bt2GL(Vec2f v) {
		return GLVec2f(v.x(), v.y());
	}
	
	void DrawRect(Vec2f pos1, Vec2f pos2, SColor color) {
		static pipe_t s_pipe = GetPipelineIndex("wireframe");
		
		SetActivePipeline(s_pipe);
		
		PushUniform(s_pipe, "u_vPos1", 		Bt2GL(pos1));
		PushUniform(s_pipe, "u_vPos2", 		Bt2GL(pos2));
		PushUniform(s_pipe, "u_vScreenInv", RenderState().m_invScreen);
		PushUniform(s_pipe, "u_color", 		NormalizeColor(color));
		
		glBindVertexArray(RenderState().GetBuffers(BUFFER_WIREFRAME).vao);
			glDrawArrays(GL_LINE_LOOP, 0, 4);
		glBindVertexArray(0);
	}
	
	inline void DrawCircleBase(Vec2f pos, float radius, SColor color, bool fill) {
		static pipe_t s_wirePipe  = GetPipelineIndex("wireframe_circle");
		static pipe_t s_solidPipe = GetPipelineIndex("solid_circle");

		pipe_t pipe = fill ? s_solidPipe : s_wirePipe;
		SetActivePipeline(pipe);

		PushUniform(pipe, "u_vCenter",   	Bt2GL(pos));
		PushUniform(pipe, "u_fRadius",    	(Float)radius);
		PushUniform(pipe, "u_color",      	NormalizeColor(color));
		PushUniform(pipe, "u_vScreenInv", 	RenderState().m_invScreen);

		glBindVertexArray(RenderState().GetBuffers(BUFFER_EMPTY).vao);
			glDrawArrays(GL_POINTS, 0, 1);
		glBindVertexArray(0);
	}
	
	void DrawCircle(Vec2f pos, float radius, SColor color) {
		DrawCircleBase(pos, radius, color, false);
	}
	
	void DrawFilledCircle(Vec2f pos, float radius, SColor color) {
		DrawCircleBase(pos, radius, color, true);
	}
	
	void DrawSimpleText(const char* text, Vec2f pos, float scale, SColor color) {		
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		
		static pipe_t s_pipe = GetPipelineIndex("basic_text");
		SetActivePipeline(s_pipe);
		
		const Vec2i screen = RenderState().m_screenSize;
		
		PushUniform(s_pipe, "u_screenSize", 	Bt2GL(screen));
		PushUniform(s_pipe, "u_color", 			NormalizeColor(color));
		PushUniform(s_pipe, "u_fontArray",		0);
		
		STextureArray2D texInfo;
		GetTextureArrayInfo(RenderState().m_fontTexArray, texInfo);
		
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D_ARRAY, texInfo.handle);
			
		static SGlyphInstance instances[DEBUG_TEXT_BUFFER_SIZE];
		size_t count = 0;

		const float glyphW = 8.0f * scale;
		const float glyphH = 8.0f * scale;
		float cursorX = pos.x();
		float cursorY = pos.y();

		for (const char* p = text; *p && count < DEBUG_TEXT_BUFFER_SIZE; ++p) {
			unsigned char ch = (unsigned char)(*p);

			if (ch == '\n') {
				cursorX = pos.x();
				cursorY += glyphH + 2.0f * scale;
				continue;
			}
			
			if(ch == '\t') {
				cursorX += glyphW*4.0f;
				continue;
			}

			if (ch < 32 || ch >= 128) {
				ch = '?';
			}
			
			instances[count] = {
				cursorX,
				cursorY,
				glyphW,
				glyphH,
				(Float)(ch - 32)
			};
			
			count++;

			cursorX += glyphW;
		}

		if (count == 0) { return; }

		glBindVertexArray(RenderState().m_primTextVAO);
			glBindBuffer(GL_ARRAY_BUFFER, RenderState().m_primTextVBO);
			glBufferSubData(GL_ARRAY_BUFFER, 0, count * sizeof(SGlyphInstance), instances);

			glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, (GLsizei)count);
		glBindVertexArray(0);
	}
}
