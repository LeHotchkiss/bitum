#ifndef BITUM_CONSTANTS_H
#define BITUM_CONSTANTS_H

namespace bitum {
    using float_t = float;

    constexpr const float_t 	EPSILON     			= 1e-8f;
    constexpr const float_t 	PI          			= 3.14159265358979323846f;
    constexpr const char*   	NULLSTRING  			= "(null)";
    
    constexpr const char*		MODULE_GETTER_NAME		= "bitum_get_module";
    
    constexpr const unsigned	MAX_TEXTURE_SIZE		= 4096;
}

#endif
