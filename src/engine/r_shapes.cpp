#include "bitum/Render.h"
#include "r_state.h"

using namespace gl;

namespace bitum::render {
	template <typename value_t>
	inline void PushUniform(pipe_t pipeID, const char* name, value_t data) {
		PushUniform(GetUniformLocation(pipeID, name), data);
	}
	
	void DrawRect(Vec2f pos1, Vec2f pos2, SColor color) {
		static pipe_t  	s_pipe 			= GetPipelineIndex("wireframe");
		
		SetActivePipeline(s_pipe);
		
		PushUniform(s_pipe, "u_vPos1", 		pos1);
		PushUniform(s_pipe, "u_vPos2", 		pos2);
		PushUniform(s_pipe, "u_vScreenInv", RenderState().m_invScreen);
		PushUniform(s_pipe, "u_color", 		NormalizeColor(color));
		
		glBindVertexArray(RenderState().GetBuffers(BUFFER_WIREFRAME).vao);
			glDrawArrays(GL_LINE_LOOP, 0, 4);
		glBindVertexArray(0);
	}
	
	void DrawCircleBase(Vec2f pos, float radius, SColor color, bool fill) {
		static pipe_t s_wirePipe  = GetPipelineIndex("wireframe_circle");
		static pipe_t s_solidPipe = GetPipelineIndex("solid_circle");

		pipe_t pipe = fill ? s_solidPipe : s_wirePipe;
		SetActivePipeline(pipe);

		PushUniform(pipe, "u_vCenter",   	pos);
		PushUniform(pipe, "u_fRadius",    	radius);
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
}
