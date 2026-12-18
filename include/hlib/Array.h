#ifndef HOTCHLIB_API_LIST_H
#define HOTCHLIB_API_LIST_H

#include <new>
#include <type_traits>
#include <string.h>

#include "hlib/Allocator.h"
#include "hlib/System.h"

namespace hlib::impl {
    /*
        Growable array
    */
    template <typename value_t, typename alloc_t, alloc_t* t_pAlloc> 
    class CArray {
        using this_t = CArray<value_t, alloc_t, t_pAlloc>;

        value_t* Malloc(size_t iSize) {
			constexpr size_t alignment = (alignof(value_t) > HLIB_MINIMAL_ALIGNMENT) ? alignof(value_t) : HLIB_MINIMAL_ALIGNMENT;
            return (value_t*)t_pAlloc->Malloc(iSize * sizeof(value_t), alignment);
        }

        value_t* Realloc(value_t* pData, size_t iSize) {
			constexpr size_t alignment = (alignof(value_t) > HLIB_MINIMAL_ALIGNMENT) ? alignof(value_t) : HLIB_MINIMAL_ALIGNMENT;
            return (value_t*)t_pAlloc->Realloc(pData, iSize * sizeof(value_t), alignment);
        }

        void Free(value_t* pData) {
            t_pAlloc->Free(pData);
        }
        
        public:
            CArray() = default;
            
            CArray(const this_t& aOther) : m_iAllocated(aOther.m_iAllocated), m_iSize(aOther.m_iSize) {
                if (m_iAllocated > 0) {
                    m_pMemory = this->Malloc(m_iAllocated);
                    for (size_t i = 0; i < m_iSize; ++i) {
                        new (&m_pMemory[i]) value_t(aOther.m_pMemory[i]);
                    }
                }
            }
            
            CArray(this_t&& Other) : m_pMemory(Other.m_pMemory), m_iAllocated(Other.m_iAllocated), m_iSize(Other.m_iSize) {
                Other.m_pMemory = NULL;
                Other.m_iAllocated = 0;
                Other.m_iSize = 0;
            }
            
            CArray(const value_t* pSource, size_t iSrcLen) : m_iSize(iSrcLen), m_iAllocated(iSrcLen) {
                if (iSrcLen > 0) {
                    m_pMemory = this->Malloc(iSrcLen);
                    for (size_t i = 0; i < iSrcLen; ++i) {
                        new (&m_pMemory[i]) value_t(pSource[i]);
                    }
                }
            }
            
            CArray(size_t iInitialCapacity) : m_iSize(0), m_iAllocated(iInitialCapacity) {
                if (iInitialCapacity != 0) {
                    m_pMemory = this->Malloc(iInitialCapacity);
                }
            }

            template <typename... args_t>
            CArray(value_t&& first, args_t&&... args) {
                m_iSize = 0;
                m_iAllocated = 0;

                this->Reserve(sizeof...(args));
                this->PushBack((value_t&&)first);
                (this->PushBack((args_t&&)args), ...);
            }
            
            ~CArray() {
                this->Clear();
                if (m_pMemory != NULL) {
                    this->Free(m_pMemory);
                    m_pMemory = NULL;
                    m_iAllocated = 0;
                    m_iSize = 0;
                }
            }
            
            this_t& operator=(const this_t& aOther) {
                this->Clear();
                
                m_pMemory = this->Realloc(m_pMemory, aOther.m_iAllocated);

                m_iAllocated = aOther.m_iAllocated;
                m_iSize = aOther.m_iSize;

                for (size_t i = 0; i < m_iSize; ++i) {
                    m_pMemory[i] = aOther.m_pMemory[i];
                }
                
                return *this;
            }
            
            this_t& operator=(this_t&& Other) {
                if (this != &Other) {
                    this->Clear();
                    if (m_pMemory != NULL) {
                        this->Free(m_pMemory);
                    }
                    
                    m_pMemory = Other.m_pMemory;
                    m_iAllocated = Other.m_iAllocated;
                    m_iSize = Other.m_iSize;
                    
                    Other.m_pMemory = NULL;
                    Other.m_iAllocated = 0;
                    Other.m_iSize = 0;
                }
                return *this;
            }

			/*
				Set the internal array to the copy of this one.
				Pass NULL as pData to simply obtain a default-initialized 
				vector of this length
			*/
            void SetArray(const value_t* pData, size_t iLength) {
                this->Clear();

                m_iAllocated = iLength;
                m_iSize = iLength;

                if (iLength > 0) {
                    m_pMemory = this->Malloc(iLength);
                    
                    if(pData != NULL) {
						for (size_t i = 0; i < iLength; ++i) {
							new (&m_pMemory[i]) value_t(pData[i]);
						}
                    } else {
						for (size_t i = 0; i < iLength; ++i) {
							new (&m_pMemory[i]) value_t();
						}
					}
                }
            }
            
            value_t* At(size_t iIndex) {
                if(iIndex >= m_iSize) { return NULL; }
                return &m_pMemory[iIndex];
            }
            
            const value_t* At(size_t iIndex) const {
                if(iIndex >= m_iSize) { return NULL; }
                return (const value_t*)(&m_pMemory[iIndex]);
            }
            
            value_t& operator[](size_t iIndex) {
                return m_pMemory[iIndex];
            }

            const value_t& operator[](size_t iIndex) const {
                return m_pMemory[iIndex];
            }
            
            value_t& Last() {
                return m_pMemory[m_iSize - 1];
            }
            
            const value_t& Last() const {
                return m_pMemory[m_iSize - 1];
            }
            
            void Shrink() {
                if(m_pMemory == NULL) { return; }
                m_pMemory = this->Realloc(m_pMemory, m_iSize);
                m_iAllocated = m_iSize;
            }
            
            void Clear() {
                for (size_t i = 0; i < m_iSize; ++i) {
                    m_pMemory[i].~value_t();
                }
                m_iSize = 0;
            }
            
            size_t PushBack(const value_t& Value) {
                if(m_iSize >= m_iAllocated) {
                    this->Grow();
                }

                new(&m_pMemory[m_iSize]) value_t(Value);

                return m_iSize++;
            }
            
            size_t PushBack(value_t&& Value) {
                if(m_iSize >= m_iAllocated) {
                    this->Grow();
                }

                if constexpr( std::is_constructible_v<value_t, value_t&&> ) {
                    new(&m_pMemory[m_iSize]) value_t((value_t&&)Value);
                } else {
                    memcpy(&m_pMemory[m_iSize], &Value, sizeof(Value));
                    memset(&Value, 0, sizeof(Value));
                }

                return m_iSize++;
            }

            size_t PushEmpty() {
                if (m_iSize >= m_iAllocated) {
                    this->Grow();
                }
                new (&m_pMemory[m_iSize]) value_t();
                return m_iSize++;
            }
            
            void PopBack() {
                if (m_iSize > 0) {
                    m_pMemory[m_iSize - 1].~value_t();
                    --m_iSize;
                }
            }
            
            void InsertAt(size_t iPos, value_t&& Value) {
                if(m_iSize >= m_iAllocated) {
                    this->Grow();
                }

                if(iPos > m_iSize) { return; }

                m_iSize++;

                if(m_iSize > 0) {
                    // Shift everyone to free said index
                    for(size_t i = m_iSize - 1; i > iPos; --i) {
                        memcpy(&m_pMemory[i], &m_pMemory[i-1], sizeof(value_t));
                    }
                }

                if constexpr(std::is_constructible_v<value_t, value_t&&>) {
                    new(&m_pMemory[iPos]) value_t((value_t&&)(Value));
                } else {
                    memcpy(&m_pMemory[iPos], &Value, sizeof(value_t));
                    memset(&Value, 0, sizeof(Value));
                }
            }
            
            void InsertAt(size_t iPos, const value_t& Value) {
                if(m_iSize >= m_iAllocated) {
                    this->Grow();
                }

                if(iPos > m_iSize) { return; }

                if(m_iSize > 0) {
                    for(size_t i = m_iSize - 1; i > iPos; --i) {
                        memcpy(&m_pMemory[i], &m_pMemory[i-1], sizeof(value_t));
                    }
                }

                m_iSize++;

                if constexpr(std::is_constructible_v<value_t, const value_t&>) {
                    new(&m_pMemory[iPos]) value_t(Value);
                } else {
                    memcpy(&m_pMemory[iPos], &Value, sizeof(Value));
                }
            }
            
            void RemoveAt(size_t iPos) {                
                m_pMemory[iPos].~value_t();

                for (size_t i = iPos; i + 1 < m_iSize; ++i) {
                    memcpy(&m_pMemory[i], &m_pMemory[i+1], sizeof(value_t));
                    m_pMemory[i + 1].~value_t();
                }
                
                --m_iSize;
            }
            
            size_t Find(const value_t& target) const {
                for (size_t i = 0; i < m_iSize; ++i) {
                    if (m_pMemory[i] == target) {
                        return i;
                    }
                }
                return (size_t)(-1);
            }
            
            value_t* Data() { return m_pMemory; }
            const value_t* Data() const { return m_pMemory; }
            
            size_t Length() const { return m_iSize; }
            size_t Capacity() const { return m_iAllocated; }
            
            void Reserve(size_t iNewCapacity) {
                if (iNewCapacity > m_iAllocated) {
                    m_pMemory = this->Realloc(m_pMemory, iNewCapacity);
                    m_iAllocated = iNewCapacity;
                }
            }
            
        protected:
            value_t* m_pMemory = NULL;
            size_t m_iAllocated = 0;
            size_t m_iSize = 0;
            
            void Grow() {
                size_t iNewAllocated = m_iAllocated == 0 ? 1 : m_iAllocated * 2;
                this->Reserve(iNewAllocated);
            }
    };
}

namespace hlib {
    template <typename value_t> 
    using CArray = impl::CArray<value_t, CDefaultAllocator, &g_defaultAlloc>;
}

#endif
