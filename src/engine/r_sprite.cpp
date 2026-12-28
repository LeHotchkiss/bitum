#include "bitum/Render.h"

#include "containers/Array.h"

/*
	Sprites are stored inside Texture2D arrays. There are 7 
	of them, starting with 64x64 one, then 128, etc, up to 4096.
	Images are differentiated by their largest side, e.g. the
	128x1024 boober will get into 1024x1024 bucket.
	
	Every DrawSprite call goes to the cache, and then gets
	rendered by one huge-ass batch with every other cached sprite
	with the same size criteria. So about 5 to 6 draw calls per frame.
*/

using namespace gl;

namespace bitum::render {
	class CSpriteHandler {		
		unsigned FindBucket(UInt dim) {
			switch (dim) {
				case 1: case 2: case 4:
				case 8: case 16: case 32:
				
				case 64:		return 0;
				case 128:		return 1;
				case 256:		return 2;
				case 512:		return 3;
				case 1024:		return 4;
				case 2048:		return 5;
				case 4096:		return 6;	// this should be replaced with a log2(N) intrinsic
			}
			
			return 0;
		}
	};
	
	CSpriteHandler& SpriteHandler() {
		static CSpriteHandler s_sph;
		return s_sph;
	}
}
