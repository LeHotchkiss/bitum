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

    bool cmdParse = ParseCMD(g_optInfo, &data, argc, argv);

    if(!cmdParse) {
        printf("ERROR: failed to parse command line options\n");
        exit(1);
    }

    if(data.createWindow) {
        InitVisualMode( data.windowW, data.windowH, data.windowTitle.String(), data.fullscreen);
    }
}
