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
        LogMessage("ERROR: failed to parse command line options\n");
        exit(1);
    }
    
    bitum::IModule* btModule = LoadModule(data.moduleName);
    
    if(btModule == NULL) {
		exit(CODE_BAD_MODULE);
	}
	
	g_epState.currentModule = btModule;
	
	bitum::SModuleInfo modInfo = btModule->GetInfo();
	LogMessage("Loaded module '{}'\n", modInfo.name);
    
	int ret = g_epState.currentModule->Main(argc, argv);
	if(ret != 0) {
		LogMessage("Module Main() have failed with code {}\n", ret);
		exit(ret);
	}

    if(data.createWindow) {
        InitVisualMode(data.windowW, data.windowH, data.windowTitle.String(), data.fullscreen);
    }
}
