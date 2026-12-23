#ifndef BITUM_API_FMT_IMAGE_H
#define BITUM_API_FMT_IMAGE_H

#include "containers/Array.h"
#include "formats/Format.h"

/*
fmt_name "bitum_image"

fmt_data {
	img_width 0
	img_height 0
	img_channels 4
	
	img_data &""
}
*/

namespace bitum::assets {
	// Texture dimensions measuring type
	using texdim_t = uint16_t;
	
	struct SPixel {
		uint8_t r,g,b,a;
	};
	
	/*
		A *.btf image file format
	*/
	class CImage : public IFileFormat {		
		enum {
			GRAYSCALE			= 1,
			GRAYSCALE_ALPHA		= 2,
			RGB					= 3,
			RGBA				= 4
		};
		
		enum {
			ERR_FMT_MISMATCH,
			ERR_NO_HEAD,
			ERR_NO_WIDTH,
			ERR_NO_HEIGHT,
			ERR_NO_CHANNELS,
			ERR_NO_PIXMAP
		};
		
		void FromBuffer(const char* data, texdim_t w, texdim_t h, unsigned channels);
		
		unsigned LoadBaseImage(void* parser);
		unsigned WriteBaseImage(void* root);
		
		protected:
			bitum::CArray<char> m_data;
			texdim_t m_width = 0, m_height = 0;
			unsigned m_channels = 0;
			
		public:
			CImage() = default;
			CImage(const char* data, texdim_t w, texdim_t h, unsigned channels);
			CImage(texdim_t w, texdim_t h, unsigned channels);
			
			unsigned LoadFromFile(const char* path) override;
			unsigned WriteToFile(const char* path, int compr) const override;
			size_t DecodeError(char* buff, size_t len, unsigned code) const override;
			
			const char* Name() const override;
			const char* Extension() const override;
			
			void SetData(const char* data, texdim_t w, texdim_t h, unsigned channels);
			
			const char* Data() const;
			char* Data();
			size_t Size() const;
			
			texdim_t Width() const;
			texdim_t Height() const;
			unsigned Channels() const;
	};
}

#endif
