#ifndef HOTCHLIB_CMD_API_H
#define HOTCHLIB_CMD_API_H

#include <string.h>

#include "hlib/Array.h"
#include "hlib/System.h"

namespace hlib {
    typedef bool (*arghook_t)(const char*, const char*);

    struct SArgInfo {
        const char *shortName = NULL, *longName = NULL;
        const char* about = NULL;
        const char* argType = NULL;

        arghook_t hook = NULL;
    };

    template <typename alloc_t = CDefaultAllocator, alloc_t* t_pAlloc = &g_defaultAllocator>
    class CArgsParser {
        CArray<SArgInfo, alloc_t, t_pAlloc> m_info;
        char* m_progName;        

        public:
            CArgsParser() = default;
            
            bool Parse(int argc, char** argv) {                
                const char* path = argv[0];

                char delim = '/';
                #if defined(HLIB_WINDOWS)
                    delim = '\\';
                #endif

                char* lastSlash = strrchr(path, delim);
                lastSlash = lastSlash ? lastSlash : path;

                    
            }

            void Setup(const SArgInfo* info, size_t infoLen) {
                m_info.SetArray(info, infoLen);    
            }
    };
}

#endif

