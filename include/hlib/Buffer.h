#ifndef HOTCHLIB_API_BUFFER_H
#define HOTCHLIB_API_BUFFER_H

#include <stddef.h>

namespace hlib {
    template <typename value_t, size_t t_iLength>
    class CBuffer {
        static_assert(t_iLength > 0, "Static buffer length must be greater than zero");

        value_t m_aData[t_iLength];

        public:
            constexpr CBuffer() = default;

            template <typename... args_t>
            constexpr CBuffer(args_t&&... args) : m_aData{ (args_t&&)(args)... } {
                static_assert(sizeof...(args) == t_iLength, "Wrong number of static buffer arguments");
            }
            
            constexpr CBuffer(const value_t& filler) {
                for(size_t i = 0; i < t_iLength; i++) {
                    m_aData[i] = filler;
                }
            }
            
            constexpr value_t& operator[](size_t index) {
                return m_aData[index];
            }

            constexpr const value_t& operator[](size_t index) const {
                return m_aData[index];
            }

            constexpr value_t* At(size_t index) {
                return (index < t_iLength) ? (&m_aData[index]) : NULL;
            }

            constexpr const value_t* At(size_t index) const {
                return (index < t_iLength) ? (const value_t*)(&m_aData[index]) : NULL;
            }

            constexpr size_t Length() const { return t_iLength; }

            constexpr value_t* Data() { return (value_t*)(m_aData); }
            constexpr const value_t* Data() const { return (const value_t*)(m_aData); }
    };

    template <typename value_t, typename... args_t>
    CBuffer<value_t, sizeof...(args_t)> MakeBuffer(args_t&&... args) {
        return CBuffer<value_t, sizeof...(args_t)>{(value_t&&)args...};
    }

    template <typename value_t, size_t t_iSize>
    using buffer_t = CBuffer<value_t, t_iSize>;
}

#endif
