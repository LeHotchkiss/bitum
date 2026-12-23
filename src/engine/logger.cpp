#include "bitum/Logger.h"

#include "hlib/System.h"
#include "containers/String.h"

#include <string.h>

namespace bitum {
	CLogger::CLogger() {
		m_streams.Reserve(4);
	}
	
	void CLogger::AddStreamFromFile(const char* path) {
		hlib::IFile* fp = FileOpen(path, hlib::EFileMode::Write);
		this->AddStream(fp, false);
	}
	
	void CLogger::AddStream(hlib::IFile* fp, bool managed) {
		m_streams.PushBack({fp, managed});
	}
	
	void CLogger::Save() {		
		for(size_t i = 0; i < m_streams.Length(); i++) {
			SLogInfo& info = m_streams[i];
			if(info.managed) {
				FileClose(info.stream);
			}
		}
		
		m_streams.Clear();
	}
	
	void CLogger::Printf(const char* fmt, ...) {
		va_list args;
		va_start(args, fmt);
		this->Printv(fmt, args);
		va_end(args);
	}
	
	void CLogger::Printv(const char* fmt, va_list args) {
		static thread_local CString buffer;
		
		va_list current;
		
		for(size_t i = 0; i < m_streams.Length(); i++) {
			va_copy(current, args);
			buffer.Printv(fmt, current);
			
			m_streams[i].stream->Write(buffer.Pointer(), buffer.Length());
		}
	}
	
	CLogger::~CLogger() {
		this->Save();
	}
}
