#ifndef HOTCHLIB_API_PRINT_H
#define HOTCHLIB_API_PRINT_H

#include <string.h>
#include <stdio.h>

#include "Filesystem.h"

namespace hlib {
    struct SFormatInfo {
        int width, precision;
    };

    template <typename value_t>
    size_t HlibPrintValue(IFile* stream, value_t&& data, SFormatInfo info) {
        char buff[256];
        size_t printOut = snprintf(buff, sizeof(buff), "%*.*s", info.width, info.precision, "<UNDEFINED>");
        return stream->Write(buff, printOut);
    }

    template <typename ptr_t>
    size_t HlibPrintValue(IFile* stream, ptr_t*&& data, SFormatInfo info) {
        char buff[256];
        size_t printOut = snprintf(buff, sizeof(buff), "0x%*.*X", info.width, info.precision, (void*)data);
        return stream->Write(buff, printOut);
    }
    
    size_t HlibPrintValue(IFile*, const char*, SFormatInfo);
    //size_t HlibPrintValue(IFile*, char, SFormatInfo);
    size_t HlibPrintValue(IFile*, unsigned int, SFormatInfo);
    size_t HlibPrintValue(IFile*, int, SFormatInfo);

    namespace __print_impl {
        constexpr static char FORMAT_START  = '{';
        constexpr static char FORMAT_END    = '}';
        constexpr static char FORMAT_SEP    = '.';
        constexpr static char FORMAT_PAD    = ' ';

        size_t PrintStep(IFile* stream, const char*& fmt);

        template <typename value_t>
        size_t PrintStep(IFile* stream, const char*& fmt, value_t&& arg) {
            const char* start = strchr(fmt, FORMAT_START);
            
            if(start) {
                const char* end = strchr(fmt, FORMAT_END);

                if(end) {
                    SFormatInfo info = {-1,-1};

                    if((end - start) > 1) {
                        sscanf(start+1, "%d.%d", &info.width, &info.precision);
                    }

                    size_t out = stream->Write((void*)fmt, (start - fmt));
                    out += HlibPrintValue(stream, (value_t&&)arg, info);
                    
                    fmt = fmt + (end - fmt + 1);

                    return out;
                }

                fmt++;
                return 0;

            } else {
                // there is no more formatters, but the argument is here, this is clearly an error
                return 0;
            }
        }
    }

    template <typename... args_t>
    inline size_t FPrint(IFile* stream, const char* fmt, args_t&&... args) {
        size_t out = 0;
        ((out = out + __print_impl::PrintStep<args_t>(stream, fmt, (args_t&&)args)), ...);
        return out;
    }

    template <typename... args_t>
    inline size_t Print(const char* fmt, args_t&&... args) {
        return FPrint(OutStream, (args_t&&)args...);
    }
}

#endif
