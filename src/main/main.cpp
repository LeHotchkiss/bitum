#include "main/main.h"

#include <stdio.h>
#include <stdlib.h>

#include "main/cmd_args.h"

using namespace bitum_ep;

int main(int argc, char** argv) {
    SCommandArgs data = {0};
    
    data.windowTitle = "BITUM";
    data.moduleName = "default";

    bool cmdParse = ParseCMD(g_optInfo, &data, argc, argv);

    if(!cmdParse) {
        printf("ERROR: failed to parce command line options\n");
        exit(1);
    }

    if(data.createWindow) {
        bitum_ep::InitVisualMode( data.windowW, data.windowH, data.windowTitle.String() );
    }

    
}
