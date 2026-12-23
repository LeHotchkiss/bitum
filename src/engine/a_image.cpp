#include "formats/Image.h"

#include <stdio.h>

#include "hlib/Filesystem.h"
#include "hlib/Util.h"

#include "CML.h"

namespace bitum::assets {
	void CImage::FromBuffer(const char* data, texdim_t w, texdim_t h, unsigned channels) {
		m_data.SetArray(data, w*h*channels);
		
		m_width = w; m_height = h;
		m_channels = channels;
	}
	
	CImage::CImage(const char* data, texdim_t w, texdim_t h, unsigned channels) {
		this->FromBuffer(data, w, h, channels);
	}
	
	CImage::CImage(texdim_t w, texdim_t h, unsigned channels) {
		this->FromBuffer(NULL, w, h, channels);
	}
	
	void CImage::SetData(const char* data, texdim_t w, texdim_t h, unsigned channels) {
		this->FromBuffer(data, w, h, channels);
	}
	
	const char* CImage::Data() const {
		return m_data.Data();
	}
	
	char* CImage::Data() {
		return m_data.Data();
	}
	
	size_t CImage::Size() const {
		return m_width * m_height * m_channels;
	}
	
	texdim_t CImage::Width() const {
		return m_width;
	}
	
	texdim_t CImage::Height() const {
		return m_height;
	}
	
	unsigned CImage::Channels() const {
		return m_channels;
	}
	
	const char* CImage::Name() const {
		static const char* s_name = "bitum_image";
		return s_name;
	}
	
	const char* CImage::Extension() const {
		static const char* s_ext = "btf";
		return s_ext;
	}
}

// CImage`s internal error codes are offset from zero by this amount
// to avoid collisions with CML status codes table
#define ENUM_OFFSET 1000

namespace bitum::assets {
	unsigned CImage::WriteToFile(const char* path, int compr) const {
		using namespace cml;
		
		/*CObject root(
			Pair("fmt_name", this->Name()),
			Pair("fmt_data", CObject(
				Pair("img_width", m_width),
				Pair("img_height", m_height),
				Pair("img_channels", m_channels),
				
				
			));
		);*/
		
		CObject root = CreateObject(EObjectClass::Object);
			CObject header = CObject(this->Name());
			CObject data = CreateObject(EObjectClass::Object);
				data.Push( "img_width", CObject((int_t)m_width) );
				data.Push( "img_height", CObject((int_t)m_height) );
				data.Push( "img_channels", CObject((int_t)m_channels) );
					CObject img_data = CreateObject(EObjectClass::Binary);
					img_data.SetBinaryData((const uint8_t*)m_data.Data(), m_data.Length());
				data.Push("img_data", img_data);
		root.Push("fmt_name", header);
		root.Push("fmt_data", data);
		
		EBinaryError out = WriteBinary(path, root, compr);
		
		DeleteObject(root);
		return (unsigned)out;
	}
	
	#define GET_N_CHECK(_objname, _path, _errcode) 					\
		CObject _objname = AccessObject(root, _path);				\
		if(_objname == NIL) { return ENUM_OFFSET + _errcode; }
	
	unsigned CImage::LoadFromFile(const char* path) {
		using namespace cml;
		
		CBinaryParser parser;
		
		EBinaryError out = parser.Parse(path);
		
		if(out != EBinaryError::Ok) {
			return (unsigned)out;
		}
		
		CObject root = parser.Root();
		
		GET_N_CHECK(fmt_name, "fmt_name", ERR_NO_HEAD);
		
		if(strcmp(this->Name(), fmt_name.AsString()) != 0) {
			return ENUM_OFFSET + ERR_FMT_MISMATCH;
		}
		
		GET_N_CHECK(img_w, 		"fmt_data.img_width", 		ERR_NO_WIDTH);
		GET_N_CHECK(img_h, 		"fmt_data.img_height", 		ERR_NO_HEIGHT);
		GET_N_CHECK(img_ch, 	"fmt_data.img_channels", 	ERR_NO_CHANNELS);
		GET_N_CHECK(img_data, 	"fmt_data.img_data", 		ERR_NO_PIXMAP);
		
		this->FromBuffer((const char*)img_data.AsBinary(), img_w.AsInt(), img_h.AsInt(), img_ch.AsInt());
		
		return (unsigned)out;
	}
	
	size_t CImage::DecodeError(char* buffer, size_t buffLen, unsigned code) const {
		size_t out = 0;
		if(code >= ENUM_OFFSET) {	// internal error
			
			static const char* s_infos[] = {
				"Format mismatch",
				"Format name missing",
				"Image width info missing",
				"Image height info missing",
				"Image color channels info missing",
				"Image pixmap info missing"
			};
			
			out = snprintf(buffer, buffLen, s_infos[code - ENUM_OFFSET]);
			
		} else {	// CDF error
			cml::EBinaryError status = (cml::EBinaryError)code;
			const char* text = cml::StringError(status);
			out = snprintf(buffer, buffLen, "%s", text);
		}
		
		return out;
	}
}
