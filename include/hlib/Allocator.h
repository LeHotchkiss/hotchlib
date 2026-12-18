#ifndef HOTCHLIB_ALLOCATOR_API_H
#define HOTCHLIB_ALLOCATOR_API_H

#include <stddef.h>
#include <new>

#include "System.h"

namespace hlib {
    class IAllocator {
        public:
            template <typename value_t, typename... args_t>
            value_t* New(args_t&&... args) {
                value_t* ptr = (value_t*)this->Malloc(sizeof(value_t), alignof(value_t));
                new(ptr) value_t((args_t&&)args...);
                return ptr;
            }

            template <typename value_t>
            void Delete(value_t* ptr) {
                ptr->~value_t();
                this->Free((void*)ptr);
            }

            /*
                Sir, we are out of memory
            */
            virtual void  OnPanic() = 0;

            /*
                Allocate at least N bytes, and return an aligned pointer
            */
            virtual void* Malloc(size_t iBytes, size_t iAlign = HLIB_MINIMAL_ALIGNMENT) = 0;

            /*
                Resize the memory block, keeping the alignment requirement
            */
            virtual void* Realloc(void* pData, size_t iBytes, size_t iAlign = HLIB_MINIMAL_ALIGNMENT) = 0;

            /*
                Send `em aboard!
            */
            virtual void  Free(void* pData) = 0;
    };

    /*
        Default solution, wraps the C`s malloc and makes it alignment-aware,
        so C++ objects won`t die in pain upon constructing
    */
    class CDefaultAllocator final : public IAllocator {
        public:
            void  OnPanic() override;

            void* Malloc(size_t iBytes, size_t iAlign = HLIB_MINIMAL_ALIGNMENT) hlib_attrib_malloc override;
            void* Realloc(void* pData, size_t iBytes, size_t iAlign = HLIB_MINIMAL_ALIGNMENT) override;
            void  Free(void* pData) override;
    };

    extern CDefaultAllocator g_defaultAlloc;
}

#endif
