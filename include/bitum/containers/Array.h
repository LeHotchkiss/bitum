#ifndef BITUM_ARRAY_H
#define BITUM_ARRAY_H

#include "EngineAllocator.h"
#include "hlib/Array.h"
#include "bitum/Meta.h"

namespace bitum {
    template <typename value_t>
    using CArray = hlib::impl::CArray<value_t, engine_alloc_t, &g_Allocator>;
}

#endif
