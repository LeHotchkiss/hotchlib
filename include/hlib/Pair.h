#ifndef HOTCHLIB_API_PAIR_H
#define HOTCHLIB_API_PAIR_H

#include "hlib/Allocator.h"

namespace hlib {
    template <typename key_t, typename value_t> 
    struct CPair {
        using this_t = CPair<key_t, value_t>;

        key_t   Key;
        value_t Value;
        
        CPair() = default;
        CPair(const key_t& k, const value_t& v) : Key(k), Value(v) {}
        CPair(key_t&& k, value_t&& v) : Key((key_t&&)k), Value((value_t&&)v) {}
        
        bool operator==(const this_t& other) const { return Key == other.Key; }
        bool operator<(const this_t& other) const { return Key < other.Key; }

        this_t& operator=(const this_t& other) {
            Key = other.Key;
            Value = other.Value;
            return *this;
        }
    };
}

#endif
