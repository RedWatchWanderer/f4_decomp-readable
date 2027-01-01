#pragma once

// One bit per entry, 32 entries per word.
namespace hkcdStaticTree
{
    template <int BITS> struct Filtering;

    template <> struct Filtering<1>
    {
        static int get(const unsigned int* data, int index) { return (data[index / 32] >> (index % 32)) & 1; }
    };
}
