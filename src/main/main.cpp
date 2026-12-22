#include "main/main.h"

#include <stdio.h>
#include <stdlib.h>

#include "CML.h"

#include "bitum/Filesystem.h"

#include "main/cmd_args.h"

using namespace bitum_ep;

int main(int argc, char** argv) {
	cml::SetFileCallback(bitum::FileOpen);
	
    SCommandArgs data = {0};
    
    data.createWindow 	= true;
    data.windowTitle 	= "BITUM";
    data.moduleName 	= "default";

    bool status = ParseCMD(g_optInfo, &data, argc, argv);

    if(!status) {
        printf("ERROR: failed to parse command line options\n");
        exit(1);
    }
    
    bitum::IModule* btModule = LoadModule(data.moduleName);
    
    if(btModule == NULL) {
		exit(CODE_BAD_MODULE);
	}
	
	g_epState.currentModule = btModule;
    
	int ret = g_epState.currentModule->Main(argc, argv);
	if(ret != 0) {
		printf("Module Main() have failed with code %d\n", ret);
		exit(ret);
	}

    if(data.createWindow) {
        InitVisualMode(data.windowW, data.windowH, data.windowTitle.String(), data.fullscreen);
    }
}
