#include "bitum/Render.h"
#include "r_state.h"

using namespace gl;

namespace bitum::render {
	void DrawRect(Vec2f pos1, Vec2f pos2, SColor color) {
		static pipe_t  	s_pipe 			= GetPipelineIndex("wireframe");
		static Int     	s_locPos1 		= GetUniformLocation(s_pipe, "u_vPos1");
		static Int		s_locPos2 		= GetUniformLocation(s_pipe, "u_vPos2");
		static Int		s_locScreenInv 	= GetUniformLocation(s_pipe, "u_vScreenInv");
		static Int 		s_locColor 		= GetUniformLocation(s_pipe, "u_color");
		
		GLVec4f normColor = NormalizeColor(color);
		
		SetActivePipeline(s_pipe);
		
		PushUniform(s_locPos1, pos1);
		PushUniform(s_locPos2, pos2);
		PushUniform(s_locScreenInv, g_rstate.m_invScreen);
		
		PushUniform(s_locColor, normColor);
		
		glBindVertexArray(g_rstate.GetBuffers(BUFFER_WIREFRAME).vao);
			glDrawArrays(GL_LINE_LOOP, 0, 4);
		glBindVertexArray(0);
	}
	
	void DrawCircleBase(Vec2f pos, float radius, SColor color, bool fill) {
		static pipe_t s_wirePipe  = GetPipelineIndex("wireframe_circle");
		static pipe_t s_solidPipe = GetPipelineIndex("solid_circle");

		pipe_t pipe = fill ? s_solidPipe : s_wirePipe;
		SetActivePipeline(pipe);

		PushUniform(GetUniformLocation(pipe, "u_vCenter"),    pos);
		PushUniform(GetUniformLocation(pipe, "u_fRadius"),    radius);
		PushUniform(GetUniformLocation(pipe, "u_color"),      NormalizeColor(color));
		PushUniform(GetUniformLocation(pipe, "u_vScreenInv"), g_rstate.m_invScreen);

		glBindVertexArray(g_rstate.GetBuffers(BUFFER_EMPTY).vao);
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
