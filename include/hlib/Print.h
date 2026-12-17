#ifndef HOTCHLIB_API_PRINT_H
#define HOTCHLIB_API_PRINT_H

#include <stdio.h>
#include <string.h>

#include "Filesystem.h"

namespace hlib {
    struct SFormatInfo {
        int width 		= 0;
        int precision	= -1;
    };

    template <typename value_t>
    size_t HlibPrintValue(IFile* stream, value_t&&, SFormatInfo info) {
        char buff[256];

        int written = snprintf(buff, sizeof(buff), "%*.*s", info.width, info.precision, "<UNDEFINED>");

        if (written <= 0) {
            return 0;
        }

        size_t count = (size_t)written;
        if (count >= sizeof(buff)) {
            count = sizeof(buff) - 1;
        }

        return stream->Write(buff, count);
    }

    template <size_t N>
    size_t HlibPrintValue(IFile* stream, const char (&data)[N], SFormatInfo info) {
        return HlibPrintValue(stream, (const char*)data, info);
    }
    
    template <typename ptr_t>
    size_t HlibPrintValue(IFile* stream, ptr_t* data, SFormatInfo info) {
        char buff[256];

        int written = snprintf(buff, sizeof(buff), "%*p", info.width, (void*)data);

        if (written <= 0) {
            return 0;
        }

        size_t count = (size_t)written;
        if (count >= sizeof(buff)) {
            count = sizeof(buff) - 1;
        }

        return stream->Write(buff, count);
    }

    size_t HlibPrintValue(IFile*, const char*, SFormatInfo);
    size_t HlibPrintValue(IFile*, unsigned int, SFormatInfo);
    size_t HlibPrintValue(IFile*, int, SFormatInfo);

    namespace __print_impl {
        constexpr char FORMAT_START = '{';
        constexpr char FORMAT_END   = '}';

        inline size_t WriteText(IFile* stream, const char* text, size_t length) {
            return stream->Write((void*)text, length);
        }

        inline void ParseFormatInfo(const char* begin, const char* end, SFormatInfo* info) {
            info->width = -1;
            info->precision = -1;

            if (begin == end) {
                return;
            }

            int width = -1;
            int precision = -1;
            int parsed = 0;

            if (sscanf(begin, "%d.%d%n", &width, &precision, &parsed) == 2 && begin + parsed == end) {
                info->width = width;
                info->precision = precision;
                return;
            }

            parsed = 0;
            if (sscanf(begin, "%d%n", &width, &parsed) == 1 && begin + parsed == end) {
                info->width = width;
            }
        }

        inline size_t PrintStep(IFile* stream, const char*& fmt) {
            const char* start = strchr(fmt, FORMAT_START);

            if (!start) {
                size_t length = strlen(fmt);
                size_t out = WriteText(stream, fmt, length);
                fmt += length;
                return out;
            }

            const char* strayEnd = strchr(fmt, FORMAT_END);
            if (strayEnd && strayEnd < start) {
                size_t length = (size_t)(strayEnd - fmt + 1);
                size_t out = WriteText(stream, fmt, length);
                fmt = strayEnd + 1;
                return out + PrintStep(stream, fmt);
            }

            const char* end = strchr(start + 1, FORMAT_END);
            if (!end) {
                size_t length = strlen(fmt);
                size_t out = WriteText(stream, fmt, length);
                fmt += length;
                return out;
            }

            size_t out = WriteText(stream, fmt, (size_t)(start - fmt));
            fmt = end + 1;
            return out;
        }

        template <typename value_t>
        size_t PrintStep(IFile* stream, const char*& fmt, value_t&& arg) {
            const char* start = strchr(fmt, FORMAT_START);
            if (!start) {
                return 0;
            }

            const char* end = strchr(start + 1, FORMAT_END);
            if (!end) {
                return 0;
            }

            size_t out = WriteText(stream, fmt, (size_t)(start - fmt));

            SFormatInfo info = {0, -1};
            ParseFormatInfo(start + 1, end, &info);

            out += HlibPrintValue(stream, (value_t&&)arg, info);
            fmt = end + 1;
            return out;
        }
    }

    template <typename... args_t>
    inline size_t FPrint(IFile* stream, const char* fmt, args_t&&... args) {
        size_t out = 0;
        const char* current = fmt;

        ((out += __print_impl::PrintStep(stream, current, (args_t&&)args)), ...);
        out += __print_impl::PrintStep(stream, current);
        
        return out;
    }

    template <typename... args_t>
    inline size_t Print(const char* fmt, args_t&&... args) {
        return FPrint(OutStream, fmt, (args_t&&)args...);
    }
}

#endif
