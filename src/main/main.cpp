#include "main/main.h"

#include <stdio.h>
#include <stdlib.h>

#include "CML.h"

#include "bitum/Filesystem.h"

#include "main/cmd_args.h"

using namespace bitum_ep;

int main(int argc, char** argv) {
	cml::SetFileCallback(bitum::FileOpen);
	
	g_epState.logger.AddStream(hlib::OutStream);
	g_epState.logger.AddStreamFromFile("logs/main.log");
	
	g_epState.logger.Info("LOG START");
	
    SCommandArgs data = {0};
    
    data.createWindow 	= true;
    data.windowTitle 	= "BITUM";
    data.moduleName 	= "default";

    bool status = ParseCMD(g_optInfo, &data, argc, argv);

    if(!status) {
		g_epState.logger.Error("Failed to parse CMD arguments");
        exit(1);
    }
    
    bitum::IModule* btModule = LoadModule(data.moduleName);
    
    if(btModule == NULL) {
		exit(CODE_BAD_MODULE);
	}
	
	g_epState.currentModule = btModule;
	
	bitum::SModuleInfo modInfo = btModule->GetInfo();
	g_epState.logger.Info("Loaded module '%s'", modInfo.name);
    
	int ret = g_epState.currentModule->Main(argc, argv);
	if(ret != 0) {
		g_epState.logger.Error("Module Main() have failed with code %d", ret);
		exit(ret);
	}

    if(data.createWindow) {
        InitVisualMode(data.windowW, data.windowH, data.windowTitle.String(), data.fullscreen);
    }
}
