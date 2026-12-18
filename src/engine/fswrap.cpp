#include "bitum/Filesystem.h"

#include "bitum/EngineAllocator.h"

namespace bitum {
	hlib::IFile* FileOpen(const char* path, int modes) {
		return hlib::FileOpen(&g_Allocator, path, modes);
	}
	
	void FileClose(hlib::IFile* fp) {
		return hlib::FileClose(&g_Allocator, fp);
	}
}
