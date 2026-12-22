#include "bitum/Constants.h"

#define STB_IMAGE_IMPLEMENTATION

#define STBI_FAILURE_USERMSG

#define STBI_NO_HDR
#define STBI_NO_PNM
#define STBI_NO_PSD

#define STBI_NO_LINEAR

// I beleive most GPUs (excluding the magical ones) still don`t support textures this big
#define STBI_MAX_DIMENSIONS bitum::MAX_TEXTURE_SIZE;

#include "stb_image.h"
