#ifndef BITUM_API_FS_WRAPPER_H
#define BITUM_API_FS_WRAPPER_H

#include "hlib/Filesystem.h"

namespace bitum {
	inline hlib::IFile* FileOpen(const char*, int);
	inline void FileClose(hlib::IFile*);
}

#endif
