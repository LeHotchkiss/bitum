#ifndef BITUM_API_LOGGER_H
#define BITUM_API_LOGGER_H

#include "bitum/Filesystem.h"

#include "containers/Array.h"

#include <stdarg.h>

namespace bitum {
	class CLogger {		
		struct SLogInfo {
			hlib::IFile* stream = NULL;
			bool managed = false;
		};
		
		CArray<SLogInfo> m_streams;
		
		void AddStreamFromFile(const char*);
		
		public:
			CLogger();
			
			template <typename... args_t>
			CLogger(const char* first, args_t&&... args) {
				this->AddStreamFromFile(first);
				(this->AddStreamFromFile((const char*)args), ...);
			}
			
			template <typename... args_t>
			CLogger(hlib::IFile* first, args_t&&... args) {
				this->AddStream(first, false);
				(this->AddStream((hlib::IFile*)args, false), ...);
			}
			
			/*
				Add a stream for logger to write output to.
				If 'managed', then the logger will close this stream
				upon destruction. Please, do not close stdout :)
			*/
			void AddStream(hlib::IFile* stream, bool managed = false);
			
			void Printf(const char* fmt, ...);
			void Printv(const char* fmt, va_list va);
			
			void Save();
			
			~CLogger();
	};
}

#endif
