#include <stddef.h>

// The game's 8-byte string handle. Only the copy constructor is needed; it is
// declared so the compiler emits a call bound to the real constructor by name.
class BSFixedString {
public:
    const char* str;
    BSFixedString(const BSFixedString& other);
};

// One 24-byte element: a raw pointer, a string handle and a byte flag.
struct PushedSpeedContourInfo {
    void* field0;
    BSFixedString field8;
    bool field16;

    PushedSpeedContourInfo(const PushedSpeedContourInfo& other)
        : field0(other.field0), field8(other.field8), field16(other.field16) {}
};

// Small-array stand-in: bit 31 of flags says the elements live inline at
// offset 8; otherwise offset 8 holds a pointer to the element block.
struct PushedSpeedContourArray {
    unsigned int flags;
    unsigned int capacity;
    void* storage;

    PushedSpeedContourInfo* data() const {
        return (flags & 0x80000000u)
            ? reinterpret_cast<PushedSpeedContourInfo*>(
                  reinterpret_cast<char*>(const_cast<PushedSpeedContourArray*>(this)) + 8)
            : static_cast<PushedSpeedContourInfo*>(storage);
    }
};

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

void BSTArray_ConstructItems_PushedSpeedContourInfo(PushedSpeedContourArray* self, unsigned int aiStartIndex, unsigned int aiCount,
                   const PushedSpeedContourInfo& aP0)
{
    PushedSpeedContourInfo* dst = &self->data()[aiStartIndex];
    if (aiCount != 0) {
        size_t n = aiCount;
        do {
            new (dst) PushedSpeedContourInfo(aP0);
            ++dst;
        } while (--n != 0);
    }
}
