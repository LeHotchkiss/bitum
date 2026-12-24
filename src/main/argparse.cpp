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
        for (unsigned i = 0; opts[i].shortName != NULL || opts[i].longName != NULL; i++) {
            const SOptionInfo& data = opts[i];
            printf("\t%4s / %-16s - %s\n",
                   data.shortName ? data.shortName : "",
                   data.longName  ? data.longName  : "",
                   data.about     ? data.about     : "");
        }
    }

    int FindOpt(SOptionInfo* opts, const char* str) {
        if ((strcmp(str, "-h") == 0) || (strcmp(str, "--help") == 0)) {
            return -2;
        }

        while (*str == '-') { str++; }
        if (*str == '\0') {
            return -1;
        }

        for (unsigned i = 0; opts[i].shortName != NULL || opts[i].longName != NULL; i++) {
            const SOptionInfo& current = opts[i];

            if (current.shortName != NULL) {
                const char* shortName = current.shortName;
                while (*shortName == '-') { shortName++; }
                if (strcmp(shortName, str) == 0) {
                    return (int)i;
                }
            }

            if (current.longName != NULL) {
                const char* longName = current.longName;
                while (*longName == '-') { longName++; }
                if (strcmp(longName, str) == 0) {
                    return (int)i;
                }
            }
        }

        return -1;
    }

    inline bool IsOpt(const char* str) {
        return str != NULL && str[0] == '-' && str[1] != '\0';
    }

    inline bool ExecOpt(SOptionInfo* opts, void* info, const char* current, SOptionInfo* opt, const char* exeName) {
        if ((opt->shortName && strcmp(opt->shortName, "-h") == 0) ||
            (opt->longName  && strcmp(opt->longName, "--help") == 0)) {
            PrintHelp(opts, exeName);
            exit(0);
        }

        if (opt->argType == ARG_NONE) {
            return opt->hook ? opt->hook(info, 0, 0.0, NULL) : true;
        }

        if (opt->argType == ARG_NUMBER) {
            int numberTest = hlib::IsNumber(current);
            if (numberTest == -1) {
                g_epState.logger.Error("Option [ %s / %s ] requires a '%s' argument, got NaN",
                       opt->shortName ? opt->shortName : "",
                       opt->longName  ? opt->longName  : "",
                       ArgString(opt->argType));
                return false;
            }
            return opt->hook ? opt->hook(info, atoi(current), atof(current), current) : true;
        }

        return opt->hook ? opt->hook(info, 0, 0.0, current) : true;
    }

    bool ParseCMD(SOptionInfo* opts, void* info, int argc, char** argv) {
        static SOptionInfo s_helpOpt = {
            "-h", "--help",
            ARG_NONE
        };

        if (argc <= 1) {
            return true;
        }

        const char* runPath = argv[0];
        const char* lastSlash = strrchr(runPath, '/');

        #if defined(HLIB_WINDOWS)
            const char* lastBackslash = strrchr(runPath, '\\');
            if (lastBackslash != NULL && (lastSlash == NULL || lastBackslash > lastSlash)) {
                lastSlash = lastBackslash;
            }
        #endif

        const char* myName = (lastSlash == NULL) ? runPath : lastSlash + 1;

        int expect = ARG_NONE;
        SOptionInfo* current_option = NULL;
        bool optTerminated = true;

        for (int i = 1; i < argc; i++) {
            const char* current = argv[i];

            bool isNegativeNumberArg = (expect == ARG_NUMBER) && (hlib::IsNumber(current) != -1);

            if (IsOpt(current) && !isNegativeNumberArg) {
                if (!optTerminated && expect != ARG_NONE) {
                    g_epState.logger.Error("Option [ %s / %s ] expects '%s', but got another option '%s'",
                           current_option->shortName ? current_option->shortName : "",
                           current_option->longName  ? current_option->longName  : "",
                           ArgString(current_option->argType),
                           current);
                    return false;
                }

                int opcode = FindOpt(opts, current);
                if (opcode == -1) {
                    g_epState.logger.Error("Unrecognized option '%s'. Check '%s --help'", current, myName);
                    return false;
                }

                current_option = (opcode == -2) ? &s_helpOpt : &opts[opcode];
                expect = current_option->argType;
                optTerminated = false;

                if (current_option->argType == ARG_NONE) {
                    if (!ExecOpt(opts, info, current, current_option, myName)) {
                        return false;
                    }
                    optTerminated = true;
                }

                continue;
            }

            if (expect == ARG_NONE) {
                g_epState.logger.Error("Freestanding argument '%s'", current);
                return false;
            }

            if (!ExecOpt(opts, info, current, current_option, myName)) {
                return false;
            }
            optTerminated = true;
            expect = ARG_NONE;
        }

        if (!optTerminated && current_option != NULL && current_option->argType != ARG_NONE) {
            g_epState.logger.Error("Option [ %s / %s ] requires an argument '%s'",
                   current_option->shortName ? current_option->shortName : "",
                   current_option->longName  ? current_option->longName  : "",
                   ArgString(current_option->argType));
            return false;
        }

        return true;
    }
}
