#ifndef BITUM_STRING_H
#define BITUM_STRING_H

#include "EngineAllocator.h"
#include "hlib/String.h"

namespace bitum {
    using CString = hlib::impl::CString<engine_alloc_t, &g_Allocator>;
}

#endif
