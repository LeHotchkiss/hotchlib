#ifndef HOTCHLIB_API_BINARY_MAP_H
#define HOTCHLIB_API_BINARY_MAP_H

#include "hlib/Array.h"
#include "hlib/Pair.h"

#include <stdint.h>

namespace hlib::impl {
    /*
        Key-Value table based on the almighty binary search

        Read / Search - O(log2N)
        Write / Erase - O(N)

        key_t must have '==' and '<' operators defined
    */
    
    template <typename key_t, typename value_t, typename alloc_t, alloc_t* t_pAlloc>
    class CBinTable : private impl::CArray<CPair<key_t, value_t>, alloc_t, t_pAlloc> {

        using this_t   = impl::CBinTable<key_t, value_t, alloc_t, t_pAlloc>;
        using parent_t = impl::CArray<CPair<key_t, value_t>, alloc_t, t_pAlloc>;
        
        int64_t BinarySearch(const key_t& Key) const {
            if (parent_t::Length() == 0) {
                return -1;  // -(0 + 1) = -1
            }
            
            int64_t iL = 0;
            int64_t iR = (int64_t)(parent_t::Length()) - 1;
            
            while (iL <= iR) {
                int64_t iM = iL + (iR - iL) / 2;
                const key_t& midKey = parent_t::m_pMemory[iM].Key;
                
                if (midKey == Key) {
                    return iM;
                } else if (midKey < Key) {
                    iL = iM + 1;
                } else {
                    iR = iM - 1;
                }
            }
        
            return -iL - 1;
        }
        
        public:
            using pair_t  = CPair<key_t, value_t>;
            using pairs_t = impl::CArray<pair_t, alloc_t, t_pAlloc>;

            CBinTable() = default;
            
            /*
                Insert a pair, get it`s internal index
            */
            size_t Insert(const key_t& Key, const value_t& Value) {
                if (this->Length() == 0) {
                    this->PushBack( {(key_t&&)Key, (value_t&&)Value} );
                    return this->Length()-1;
                }
                
                int64_t iPos = this->BinarySearch(Key);
                
                if (iPos >= 0) {
                    parent_t::m_pMemory[(size_t)iPos].Value = Value;
                    return iPos;
                } else {
                    size_t iInsertPos = (size_t)(-iPos - 1);
                    this->InsertAt(iInsertPos, {(key_t&&)Key, (value_t&&)Value});
                    return iInsertPos;
                }
            }
            
            /*
                Insert a pair, get it`s internal index
            */
            size_t Insert(key_t&& Key, value_t&& Value) {
                if (this->Length() == 0) {
                    this->PushBack( {(key_t&&)Key, (value_t&&)Value} );
                    return this->Length()-1;
                }
                
                int64_t iPos = this->BinarySearch(Key);
                
                if (iPos >= 0) {
                    parent_t::m_pMemory[(size_t)iPos].Value = (value_t&&)Value;
                    return iPos;
                } else {
                    size_t iInsertPos = (size_t)(-iPos - 1);
                    this->InsertAt(iInsertPos, {(key_t&&)Key, (value_t&&)Value});
                    return iInsertPos;
                }
            }
            
            /*
                Find the key`s index in the internal array
                If there is no such a key, (size_t)(-1) is returned
            */
            size_t FindIndex(const key_t& Key) const {
                int64_t iPos = this->BinarySearch(Key);

                if(iPos < 0) { return (size_t)(-1); }

                return (size_t)iPos;
            }
            
            /*
                Direct index access with O(1) complexity
            */
            value_t& Index(size_t iIndex) {
                return parent_t::m_pMemory[iIndex].Value;
            }

            /*
                Direct index access with O(1) complexity
            */
            key_t& IndexKey(size_t iIndex) {
                return parent_t::m_pMemory[iIndex].Key;
            }

            /*
                Direct index access with O(1) complexity
            */
            const key_t& IndexKey(size_t iIndex) const {
                return parent_t::m_pMemory[iIndex].Key;
            }

            /*
                Direct index access with O(1) complexity
            */
            const value_t& Index(size_t iIndex) const {
                return parent_t::m_pMemory[iIndex].Value;
            }

            bool HasKey(const key_t& Key) const {
                return this->BinarySearch(Key) >= 0;
            }
            
            /*
                Attempt getting a value by this key.
                If there is no such a pair, NULL is returned
            */
            value_t* At(const key_t& Key) {
                int64_t iPos = this->BinarySearch(Key);
                if (iPos >= 0) {
                    return &parent_t::m_pMemory[(size_t)iPos].Value;
                }
                return NULL;
            }
            
            /*
                Attempt getting a value by this key.
                If there is no such a pair, NULL is returned
            */
            const value_t* At(const key_t& Key) const {
                int64_t iPos = this->BinarySearch(Key);
                if (iPos >= 0) {
                    return &parent_t::m_pMemory[(size_t)iPos].Value;
                }
                return NULL;
            }
            
            /*
                Get a value by key, or insert a new pair
                if there is none
            */
            value_t& operator[](const key_t& Key) {
                int64_t iPos = this->BinarySearch(Key);
                
                if (iPos >= 0) {
                    return parent_t::m_pMemory[(size_t)iPos].Value;
                } else {
                    size_t iInsertPos = (size_t)(-iPos - 1);

                    this->InsertAt(iInsertPos, {Key, {}});
                    return parent_t::m_pMemory[iInsertPos].Value;
                }
            }

            /*
                Get a value by key, or insert a new pair
                if there is none
            */
            value_t& operator[](key_t&& Key) {
                int64_t iPos = this->BinarySearch(Key);
                
                if (iPos >= 0) {
                    return parent_t::m_pMemory[(size_t)iPos].Value;
                } else {
                    size_t iInsertPos = (size_t)(-iPos - 1);

                    this->InsertAt(iInsertPos, {(key_t&&)Key, {}});
                    return parent_t::m_pMemory[iInsertPos].Value;
                }
            }
            
            bool Erase(const key_t& Key) {
                int64_t iPos = this->BinarySearch(Key);
                if (iPos >= 0) {
                    this->RemoveAt((size_t)iPos);
                    return true;
                }
                return false;
            }

            const pair_t* Data() {
                return parent_t::m_pMemory;
            }
            
            void Clear() {
                parent_t::Clear();
            }

            void Shrink() {
                parent_t::Shrink();
            }
            
            size_t Length() const {
                return parent_t::Length();
            }

            void Reserve(size_t iCapacity) {
                parent_t::Reserve(iCapacity);
            }
    };
}

namespace hlib {
    template <typename key_t, typename value_t>
    using CBinTable = impl::CBinTable<key_t, value_t, CDefaultAllocator, &g_defaultAlloc>;
}

#endif
