#ifndef BITUM_ASSETS_FORMAT_API_H
#define BITUM_ASSETS_FORMAT_API_H

/*
	DecodeError`s default compression setting is 0, because these files are 
	supposed to be stored inside a VFS packs, which use their own compression pass, and
	compressing some already compressed data is pointless and bad
*/

namespace bitum::assets {
	class IFileFormat {
		public:
			virtual unsigned LoadFromFile(const char*) = 0;
			virtual unsigned WriteToFile(const char*, int compr = 0) const = 0;
			
			/*
				Decode a error code from file IO calls
			*/
			virtual size_t DecodeError(char*, size_t, unsigned) const = 0;
			
			virtual const char* Name() const = 0;
			virtual const char* Extension() const = 0;
			
			virtual ~IFileFormat() = default;
	};
}

#endif
