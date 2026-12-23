#ifndef CML_SETTINGS_H
#define CML_SETTINGS_H

#include <stdint.h>

#include "hlib/Allocator.h"
#include "../include/bitum/EngineAllocator.h"

namespace cml {
	/*
        Redefine this to use your custom allocator if needed
    */
    using cml_alloc_t = bitum::engine_alloc_t;
    extern cml_alloc_t g_defaultAlloc;
	
	/*
        NOTE:
        Changing int_t anf float_t will likely break compatibility with CDF
        files written with other settings than yours. Keep this in mind.
    */

    // Integer type to use
    typedef int32_t int_t;

    // Floating-point type to use
    typedef float float_t;	
}

#endif
