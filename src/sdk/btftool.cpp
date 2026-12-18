// Bitum image tool

#include <stdio.h>

#include "stb_image.h"

#include "formats/Image.h"

int main(int argc, char** argv) {
	const char* path = argv[1];
	
	int w,h,channels;
	
	stbi_uc* data = stbi_load(path, &w, &h, &channels, 0);
	
	if(data == NULL) {
		fprintf(stderr, "Failed to read source image file: %s\n", stbi_failure_reason());
		exit(1);
	}
	
	using namespace bitum;
	
	assets::CImage imag;
	imag.SetData((const char*)data, w, h, channels);
	
	imag.WriteToFile("test.btf", 9);
	
	return 0;
}
