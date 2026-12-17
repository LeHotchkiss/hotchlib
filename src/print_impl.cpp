#include "Print.h"

#include <stdio.h>

namespace hlib {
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
