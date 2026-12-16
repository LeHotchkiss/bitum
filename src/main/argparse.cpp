#include "main/main.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "hlib/System.h"
#include "hlib/String.h"

namespace bitum_ep {
    const char* ArgString(int code) {
        static const char* s_words[] = {
            "NONE",
            "NUMBER",
            "STRING"
        };

        return s_words[code];
    }

    void PrintHelp(SOptionInfo* opts, const char* exeName) {
        printf("%s usage:\n", exeName);
        unsigned i = 0;
        while(true) {
            const SOptionInfo& data = opts[i];

            if(data.shortName == NULL) {
                break;
            }

            printf("\t%4s / %-16s - %s\n", data.shortName, data.longName, data.about);

            i++;
        }
    }

    int FindOpt(SOptionInfo* opts, const char* str) {
        if((strcmp(str, "-h") == 0) || (strcmp(str, "--help") == 0)) {
            return -2;
        }

        while(*str == '-') { str++; }

        unsigned i = 0;
        while(true) {
            const SOptionInfo& current = opts[i];

            if(current.shortName == NULL) {
                break;
            }

            const char* shortName = current.shortName;
            const char* longName = current.longName;

            while(*shortName == '-') { shortName++; }
            while(*longName == '-') { longName++; }

            if( (strcmp(shortName, str) == 0) || (strcmp(longName, str) == 0) ) {
                return i;
            }

            i++;
        }

        return -1;
    }
    
    inline bool IsOpt(const char* str) {
        return (str[0] == '-') || (str[0] == '-' && str[1] == '-');
    }

    inline bool ExecOpt(SOptionInfo* opts, void* info, const char* current, SOptionInfo* opt, const char* exeName) {
        if((strcmp(opt->shortName, "-h") == 0) || (strcmp(opt->longName, "--help") == 0)) {
            PrintHelp(opts, exeName);
            exit(0);
        }

        int numberTest = hlib::IsNumber(current);

        if(numberTest == -1 && opt->argType == ARG_NUMBER) {
            printf("ERROR: option [ %s / %s ] requires a '%s' argument, got NaN\n", opt->shortName, opt->longName, ArgString(opt->argType));
            return false;
        }

        if(numberTest != -1 && opt->argType == ARG_STRING) {
            printf("ERROR: option [ %s / %s ] requires a '%s' argument, got number\n", opt->shortName, opt->longName, ArgString(opt->argType));
            return false;
        }

        bool optResult = opt->hook(info, atoi(current), atof(current), current);
        if(!optResult) {
            return false;
        }

        return true;
    }

    bool ParseCMD(SOptionInfo* opts, void* info, int argc, char** argv) {
        static SOptionInfo s_helpOpt = {
            "-h", "--help",
            ARG_NONE
        };

        if(argc == 1) {
            return true;
        }

        char pathSeparator = '/';       // for grown successful men

        const char* runPath = argv[0];
        char* lastSlash = (char*)strrchr(runPath, pathSeparator);

        #if defined(HLIB_WINDOWS)   
            if(lastSlash == NULL) {
                pathSeparator = '\\';   // for mentally challenged manchilds
                lastSlash = strrchr(runPath, pathSeparator);
            }
        #endif

        const char* myName = (lastSlash == NULL) ? runPath : lastSlash+1;

        char *current;
        int expect = ARG_NONE;
        SOptionInfo* current_option = NULL;
        bool optTerminated = true;

        for(size_t i = 1; i < argc; i++) {
            current = argv[i];
            
            if( IsOpt(current) && optTerminated ) {
                if(expect != ARG_NONE) {    // we were expecting something but got another command instead
                    printf("ERROR: option [ %s / %s ] expects '%s', but got another option\n", 
                           current_option->shortName, current_option->longName, ArgString(current_option->argType));

                    return false;
                }

                int opcode = FindOpt(opts, current);

                if(opcode == -1) {
                    printf("ERROR: unrecognized option '%s'. Check '%s --help'\n", current, myName);
                    return false;
                }

                optTerminated = false;

                if(opcode == -2) {
                    current_option = &s_helpOpt;
                } else {
                    current_option = &opts[opcode];
                }

                expect = current_option->argType;

                if(current_option->argType == ARG_NONE) {
                    bool result = ExecOpt(opts, info, current, current_option, myName);
                    if(!result) { return false; }
                    optTerminated = true;
                }

                continue;
            }

            if(expect == ARG_NONE) {
                printf("ERROR: Freestanding argument '%s'\n", current);
                return false;
            }

            bool result = ExecOpt(opts, info, current, current_option, myName);
            if(!result) { return false; }
            optTerminated = true;
            expect = ARG_NONE;
        }

        if(!optTerminated && current_option->argType != ARG_NONE) {
            printf("ERROR: option [ %s / %s ] requires an argument '%s'\n",
                   current_option->shortName, current_option->longName, ArgString(current_option->argType));
        }

        return true;
    }
}
