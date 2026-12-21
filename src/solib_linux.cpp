#include "hlib/System.h"

#if defined(HLIB_LINUX)

#include <dlfcn.h>
#include <stdio.h>

#include "hlib/Dynlib.h"

namespace hlib {
	CDynLibrary::~CDynLibrary() {
		this->Close();
	}
	
	bool CDynLibrary::Open(const char* soPath) {
		m_ptr = dlopen(soPath, RTLD_NOW);
		return (m_ptr != NULL);
	}
	
	void CDynLibrary::Close() {
		if(m_ptr != NULL) {
			dlclose(m_ptr);
			m_ptr = NULL;
		}
	}
	
	void* CDynLibrary::GetSymbol(const char* name) const {
		return dlsym(m_ptr, name);
	}
	
	size_t CDynLibrary::GetError(char* buff, size_t buffLen) const {
		if(buff == NULL) {
			dlerror();
			return 0;	
		}
		
		const char* err = dlerror();
		
		return snprintf(buff, buffLen, "%s", err ? err : "OK");
	}
	
	void* CDynLibrary::GetHandle() {
		return m_ptr;
	}
}

#endif
