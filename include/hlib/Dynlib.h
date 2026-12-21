#ifndef HOTCHLIB_SHARED_LIB_API_H
#define HOTCHLIB_SHARED_LIB_API_H

#include <stddef.h>

namespace hlib {
	/*
		System-independent DLL/SO utility class
	*/
	class CDynLibrary {
		void* m_ptr = NULL; // W*ndows HANDLE is a void* typedef too i beleive
		
		public:
			CDynLibrary() = default;
			~CDynLibrary();
			
			bool Open(const char*);
			void Close();
			
			size_t GetError(char* buff, size_t buffSize) const;
			
			void* GetSymbol(const char*) const;
			
			void* GetHandle();
	};
}

#endif
