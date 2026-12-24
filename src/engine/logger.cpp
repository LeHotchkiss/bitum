#include "bitum/Logger.h"

#include "hlib/System.h"
#include "containers/String.h"

#include <string.h>

namespace bitum {
	void CLogger::InitMsg() {
		this->Info("LOG START");
	}
	
	void CLogger::BaseAdd(const char* path) {
		this->AddStreamFromFile(path);
	}
	
	void CLogger::BaseAdd(hlib::IFile* fp) {
		this->AddStream(fp, false);
	}
	
	size_t CLogger::BaseOut(hlib::IFile* stream, size_t offset, bool supress, char* data) {
		static char s_space = ' ';
		
		size_t out = 0;
		
		while(*data) {			
			out += stream->Write(data, 1);
			
			if(*data == '\n' && supress) {
				for(size_t i = 0; i < offset; i++) {
					out += stream->Write(&s_space, 1);
				}
			}
			
			data++;
		}
		
		return out;
	}
	
	void CLogger::BaseLog(int level, const char* fmt, va_list va) {		
		const char* prefix;
		switch(level) {
			case LOG_INFO: 		prefix = "INFO"; break;
			case LOG_WARNING: 	prefix = "WARN"; break;
			case LOG_ERROR: 	prefix = "ERROR"; break;
			default:			prefix = ">~<"; break;
		}
		
		char buffer[64];
		size_t ptr;
		
		hlib::StringFormatTime(buffer, sizeof(buffer), "%H:%M:%S");
		
		time_t now = time(NULL);
		
		size_t prefix2 = this->Printf(0, true, "[%ld][%s][%s] ", now - m_createTime, prefix, buffer);
		this->Printv(prefix2, true, fmt, va);
		this->Printf(0, false, "%c", '\n');
	}
	
	CLogger::CLogger() {
		m_streams.Reserve(4);
		m_createTime = time(NULL);
	}
	
	void CLogger::AddStreamFromFile(const char* path) {
		hlib::IFile* fp = FileOpen(path, hlib::EFileMode::Write);
		if(fp == NULL) { return; }
		this->AddStream(fp, true);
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
	
	size_t CLogger::Printf(size_t offset, bool supress, const char* fmt, ...) {
		va_list args;
		va_start(args, fmt);
		size_t out = this->Printv(offset, supress, fmt, args);
		va_end(args);
		
		return out;
	}
	
	size_t CLogger::Printv(size_t offset, bool supress, const char* fmt, va_list args) {
		static thread_local CString buffer;
		buffer.Printv(fmt, args);
		
		size_t out = 0;
		
		for(size_t i = 0; i < m_streams.Length(); i++) {
			out = this->BaseOut(m_streams[i].stream, offset, supress, buffer.Pointer());
		}
		
		return out;
	}
	
	void CLogger::Info(const char* fmt, ...) {
		va_list args;
		va_start(args, fmt);
		
		this->BaseLog(LOG_INFO, fmt, args);
		
		va_end(args);
	}
	
	void CLogger::Warning(const char* fmt, ...) {
		va_list args;
		va_start(args, fmt);
		
		this->BaseLog(LOG_WARNING, fmt, args);
		
		va_end(args);
	}
	
	void CLogger::Error(const char* fmt, ...) {
		va_list args;
		va_start(args, fmt);
		
		this->BaseLog(LOG_ERROR, fmt, args);
		
		va_end(args);
	}
	
	void CLogger::SetStartTime(time_t tim) {
		m_createTime = tim;
	}
	
	CLogger::~CLogger() {
		this->Save();
	}
}
