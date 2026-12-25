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
}
