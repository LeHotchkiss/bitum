#include "main/main.h"

#include "glad/glad.h"
#include <GLFW/glfw3.h>

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "bitum/Constants.h"
#include "bitum/Render.h"

static struct {
    GLFWwindow* window;
} g_glfw_state;

void hook_keyPressed(GLFWwindow *window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(g_glfw_state.window, GLFW_TRUE);
    }
}

void hook_glfwError(int code, const char* desc) {
    bitum_ep::g_epState.logger.Error("GLFW error: [%d] %s", code, desc);
    exit(bitum_ep::CODE_GLFW_FAILURE);
}

void hook_framebufferResize(GLFWwindow* window, int width, int height) {
    if (width == 0 || height == 0) {
        return;
    }
    
    bitum::render::SetScreenSize(width, height);
}

void Print_GL_info() {
	const char* vendor 			= (const char*)glGetString(GL_VENDOR);
	const char* gpuname			= (const char*)glGetString(GL_RENDERER);
	const char* version			= (const char*)glGetString(GL_VERSION);
	const char* version_glsl	= (const char*)glGetString(GL_SHADING_LANGUAGE_VERSION);
	
	GLint maxTexRes, maxTexArray;
	
	glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTexRes);
    glGetIntegerv(GL_MAX_ARRAY_TEXTURE_LAYERS, &maxTexArray);
    
	bitum_ep::g_epState.logger.Info(
		"\
%-20s: %s\n\
%-20s: %s\n\
%-20s: %s\n\
%-20s: %s\n",
		
		"Vendor", vendor,
		"Renderer", gpuname,
		"OpenGL version", version,
		"GLSL version", version_glsl
	);
	
	bitum_ep::g_epState.logger.Info(
		"\
%-20s: %d%s%d\n\
%-20s: %d",
"Max texture size", maxTexRes, ", engine limit ", bitum::MAX_TEXTURE_SIZE,
"Max texture array", maxTexArray
	);
}

namespace bitum_ep {
    bool InitVisualMode(int w, int h, const char* title, bool fullscreen) {
		using namespace bitum_ep;
		
        int code = glfwInit();

        if(!code) {
            const char* errorText;
            int err = glfwGetError(&errorText);

            g_epState.logger.Error("GLFW inititalization failed with code %d:\n%s", err, errorText);
            exit(CODE_GLFW_FAILURE);
        }

        glfwSetErrorCallback(hook_glfwError);

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        
        GLFWmonitor* monitor = NULL;
        
        if(fullscreen) {
			monitor = glfwGetPrimaryMonitor();
			const GLFWvidmode* vmode = glfwGetVideoMode(monitor);
			
			w = vmode->width;
			h = vmode->height;
		}
		
		GLFWwindow* wnd = glfwCreateWindow(w, h, title, monitor, NULL);
		
		if(wnd == NULL) {
			const char* errorText;
            int err = glfwGetError(&errorText);
			g_epState.logger.Error("Failed to create window: %s", errorText);
		}
		
		g_glfw_state.window = wnd;
        
        glfwMakeContextCurrent(g_glfw_state.window);

        code = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
        
        if(code == 0) {
            g_epState.logger.Error("Failed to load OpenGL 4.0");
            exit(CODE_GL_FAILURE);
        }
        
        Print_GL_info();
        
        LoadShaders();
        
        if(!bitum::render::Init()) {
			g_epState.logger.Error("Failed to initialize rendering. See shader.log for details");
			return false;
		}

        glfwSetKeyCallback(g_glfw_state.window, hook_keyPressed);
        glfwSetFramebufferSizeCallback(g_glfw_state.window, hook_framebufferResize);
        
        int fbW = 0, fbH = 0;
        glfwGetFramebufferSize(g_glfw_state.window, &fbW, &fbH);
		hook_framebufferResize(g_glfw_state.window, fbW, fbH);
        
        while (!glfwWindowShouldClose(g_glfw_state.window)) {
            glfwPollEvents();
            
            glClearColor(0.0, 0.0, 0.0, 1.0);
            glClear(GL_COLOR_BUFFER_BIT);
          
			bool ret = g_epState.currentModule->OnTick();
            if(!ret) {
				glfwSetWindowShouldClose(g_glfw_state.window, GLFW_TRUE);
			}
            
            glfwSwapBuffers(g_glfw_state.window);
        }

        glfwDestroyWindow(g_glfw_state.window);
        glfwTerminate();

        return true;
    }
}
