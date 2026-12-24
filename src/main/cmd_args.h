#ifndef BITUM_EP_CMD_ARGS_DATA_H
#define BITUM_EP_CMD_ARGS_DATA_H

#include <stdio.h>

#include "containers/String.h"
#include "main.h"

struct SCommandArgs {
    bool createWindow = false;
    bool fullscreen = false;
    bitum::CString moduleName, windowTitle;

    unsigned windowW = 800, windowH = 600;
};

static bitum_ep::SOptionInfo g_optInfo[] = {
    {
        "-v", "--version",
        bitum_ep::ARG_NONE,
        "Print version info",

        [](void*, int, float, const char*) {
            printf("Bitum EP v%d.%d%s", 
                   bitum_ep::VERSION.major, bitum_ep::VERSION.minor, bitum_ep::VERSION.devel ? " (DEV)\n" : "\n");

            return true;
        }
    },

    {
        "-c", "--console",
        bitum_ep::ARG_NONE,
        "Run in the terminal mode",

        [](void* state, int, float, const char*) {
            SCommandArgs* data = (SCommandArgs*)state;
            data->createWindow = false;
            return true;
        }
    },

    {
        "-m", "--module",
        bitum_ep::ARG_STRING,
        "Select which bitum module to load. You only specify the name w/o path and file extension",

        [](void* state, int, float, const char* sarg) {
            SCommandArgs* data = (SCommandArgs*)state;
            data->moduleName = sarg;
            return true;
        }
    },

    {
        "", "--width",
        bitum_ep::ARG_NUMBER,
        "Set window width. Only makes sence if graphical mode is enabled",

        [](void* state, int iarg, float, const char*) {
            SCommandArgs* data = (SCommandArgs*)state;
            
            if(iarg < 0) {
                bitum_ep::g_epState.logger.Error("CMD: Window dimensions can`t be negative");
                return false;
            }

            data->windowW = iarg;
            return true;
        }
    },

    {
        "", "--height",
        bitum_ep::ARG_NUMBER,
        "Set window height",

        [](void* state, int iarg, float, const char*) {
            SCommandArgs* data = (SCommandArgs*)state;
            
            if(iarg < 0) {
                bitum_ep::g_epState.logger.Error("CMD: Window dimensions can`t be negative");
                return false;
            }

            data->windowH = iarg;
            return true;
        },
    },

    {
        "", "--title",
        bitum_ep::ARG_STRING,
        "Set window title",

        [](void* state, int, float, const char* sarg) {
            SCommandArgs* data = (SCommandArgs*)state;
            data->windowTitle = sarg;
            return true;
        },
    },
    
    {
		"", "--fullscreen",
		bitum_ep::ARG_NONE,
		"Enable fullscreen mode",
		
		[](void* state, int, float, const char*) {
			SCommandArgs* data = (SCommandArgs*)state;
			
			data->fullscreen = true;
			return true;
		}
	},

    {NULL}
};

#endif
