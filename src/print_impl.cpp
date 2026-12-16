#include "Print.h"

#include <stdio.h>

namespace hlib {
    namespace __print_impl {
        size_t PrintStep(IFile* stream, const char*& fmt) {
            const char* start = strchr(fmt, FORMAT_START);

            if(start) {
                constexpr char data[] = "<ERROR>";
                return stream->Write((void*)data, sizeof(data));
            }

            const size_t fmtLen = strlen(fmt);
            return stream->Write((void*)fmt, fmtLen);
        }
    }

    #define TEMP_IMPL(_type, _fmt)                                                                  \
    size_t HlibPrintValue(IFile* s, _type d, SFormatInfo i) {                                       \
        char buff[256];                                                                             \
        size_t printOut = snprintf(buff, sizeof(buff), _fmt, i.width, i.precision, d);              \
        return s->Write(buff, printOut);                                                            \
    }                                                                                               \

    TEMP_IMPL(const char*, "%*.*s")
    //TEMP_IMPL(char, "%*.*c")
    TEMP_IMPL(unsigned, "%*.*u")
    TEMP_IMPL(int, "%*.*d")
}
