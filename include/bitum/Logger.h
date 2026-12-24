#ifndef BITUM_API_LOGGER_H
#define BITUM_API_LOGGER_H

#include "bitum/Filesystem.h"

#include "containers/Array.h"

#include <stdarg.h>
#include <time.h>
#include <stddef.h>

namespace bitum {
	class CLogger {		
		struct SLogInfo {
			hlib::IFile* stream = NULL;
			bool managed = false;
		};
		
		enum {
			LOG_INFO,
			LOG_WARNING,
			LOG_ERROR
		};
		
		CArray<SLogInfo> m_streams;
		time_t m_createTime = 0;
		
		size_t Printf(size_t offset, bool supress, const char* fmt, ...);
		size_t Printv(size_t offset, bool supress, const char* fmt, va_list va);

		size_t BaseOut(hlib::IFile* stream, size_t offset, bool supress, char* data);
		void BaseLog(int level, const char* fmt, va_list va);
		
		public:
			CLogger();
			
			CLogger(const CLogger&) = delete;
			CLogger(CLogger&&) = delete;
			
			void operator=(const CLogger&) = delete;
			void operator=(CLogger&&) = delete;
			
			template <typename... args_t>
			CLogger(const char* first, args_t&&... args) {
				m_createTime = time(NULL);
				
				this->AddStreamFromFile(first);
				(this->AddStreamFromFile((const char*)args), ...);
			}
			
			template <typename... args_t>
			CLogger(hlib::IFile* first, args_t&&... args) {
				m_createTime = time(NULL);
				
				this->AddStream(first, false);
				(this->AddStream((hlib::IFile*)args, false), ...);
			}
			
			void SetStartTime(time_t time);
			
			/*
				Add a stream for logger to write output to.
				If 'managed', then the logger will close this stream
				upon destruction. Please, do not close stdout :)
			*/
			void AddStream(hlib::IFile* stream, bool managed = false);
			
			void AddStreamFromFile(const char*);
			
			void Info(const char* fmt, ...);
			void Warning(const char* fmt, ...);
			void Error(const char* fmt, ...);
			
			void Save();
			
			~CLogger();
	};
}

#endif
