#ifndef HOTCHLIB_SYSTEM_API
#define HOTCHLIB_SYSTEM_API

#if defined(__linux__)
    #define HLIB_LINUX
#elif defined(_WIN32) || defined(_WIN64)
    #define HLIB_WINDOWS
#else
    #error "Unsupported OS"
#endif

#if defined(__GNUC__)
    #define HLIB_GCC
#elif defined(__clang__)
	#define HLIB_CLANG
#elif defined(_MSC_VER)
    #define HLIB_MSVC
#else
    #error "Unsupported compiler"
#endif

#if defined(HLIB_GCC) | defined(HLIB_CLANG)
    #define hlib_force_inline __attribute__((always_inline)) inline
    #define hlib_attrib_malloc __attribute__((malloc))
#elif defined(HLIB_MSVC)
    #define hlib_force_inline __forceinline
    #define hlib_attrib_malloc __declspec(restrict)
#endif

#define HLIB_MINIMAL_ALIGNMENT 16

#endif
