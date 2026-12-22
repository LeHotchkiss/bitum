#include "main/main.h"

#include <stdio.h>
#include <stdlib.h>

#include "hlib/Filesystem.h"
#include "bitum/EngineAllocator.h"

namespace bitum_ep {
	static class CLogger {
		hlib::IFile* m_fp = NULL;
		
		public:
			CLogger() {
				m_fp = hlib::FileOpen(&bitum::g_Allocator, "latest.log", hlib::EFileMode::Write);
				if(m_fp == NULL) {
					fprintf(stderr, "Failed to open logger file, the loader shall perish now\n");
					exit(CODE_LOGGER_DOWN);
				}
			}
			
			~CLogger() {
				hlib::FileClose(&bitum::g_Allocator, m_fp);
			}
	} g_logger;
}
