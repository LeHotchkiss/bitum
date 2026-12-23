#include "main/main.h"

#include "glad/glad.h"
#include <GLFW/glfw3.h>

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

static struct {
    GLFWwindow* window;
} g_glfw_state;

void hook_keyPressed(GLFWwindow *window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(g_glfw_state.window, GLFW_TRUE);
    }
}

void hook_glfwError(int code, const char* desc) {
    printf("GLFW error: [%d] %s\n", code, desc);
    exit(bitum_ep::CODE_GLFW_FAILURE);
}

namespace bitum_ep {
    bool InitVisualMode(int w, int h, const char* title, bool fullscreen) {
        int code = glfwInit();

        if(!code) {
            const char* errorText;
            int err = glfwGetError(&errorText);

            printf("ERROR: GLFW inititalization failed with code %d:\n%s\n", err, errorText);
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
			printf("Failed to create window: %s\n", errorText);
		}
		
		g_glfw_state.window = wnd;
        
        glfwMakeContextCurrent(g_glfw_state.window);

        code = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
        
        if(code == 0) {
            printf("Failed to load OpenGL 4.0\n");
            exit(CODE_GL_FAILURE);
        }
        
        LoadShaders();

        glfwSetKeyCallback(g_glfw_state.window, hook_keyPressed);
        while (!glfwWindowShouldClose(g_glfw_state.window)) {
            glfwPollEvents();
            
            bool ret = g_epState.currentModule->OnTick();
            if(!ret) {
				glfwSetWindowShouldClose(g_glfw_state.window, GLFW_TRUE);
			}

            glClearColor(0.3, 0.3, 0.3, 1.0);
            glClear(GL_COLOR_BUFFER_BIT);
            glfwSwapBuffers(g_glfw_state.window);
        }

        glfwDestroyWindow(g_glfw_state.window);
        glfwTerminate();

        return true;
    }
}
