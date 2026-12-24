// Functions of Havok/common/geometryutilities/mesh/multiplevertexbuffer/hkMultipleVertexBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x141f62030
namespace ns_hkMultipleVertexBuffer_getClassType {
extern unsigned char hkMultipleVertexBufferClass[];

void* hkMultipleVertexBuffer_getClassType()
{
    return hkMultipleVertexBufferClass;
}
}   // namespace ns_hkMultipleVertexBuffer_getClassType

// @f4 0x141f62040
namespace ns_hkMultipleVertexBuffer_getNumVertices {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    int value;
};
int hkMultipleVertexBuffer_getNumVertices(const Record* record)
{
    return record->value;
}
}   // namespace ns_hkMultipleVertexBuffer_getNumVertices

// @f4 0x141f62050
namespace ns_hkArrayBase_hkMultipleVertexBuffer_ElementInfo_getSize {
struct Obj
{
    char pad[8];
    int f;
    int hkArrayBase_hkMultipleVertexBuffer_ElementInfo_getSize();
};

int Obj::hkArrayBase_hkMultipleVertexBuffer_ElementInfo_getSize()
{
    return f;
}
}   // namespace ns_hkArrayBase_hkMultipleVertexBuffer_ElementInfo_getSize

// @f4 0x141f62060
namespace ns_hkArrayBase_hkMultipleVertexBuffer_LockedElement_getSize {
struct Obj
{
    char pad[8];
    int f;
    int hkArrayBase_hkMultipleVertexBuffer_LockedElement_getSize();
};

int Obj::hkArrayBase_hkMultipleVertexBuffer_LockedElement_getSize()
{
    return f;
}
}   // namespace ns_hkArrayBase_hkMultipleVertexBuffer_LockedElement_getSize

// @f4 0x141f62070
namespace ns_hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_getSize {
struct Obj
{
    char pad[8];
    int f;
    int hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_getSize();
};

int Obj::hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_getSize()
{
    return f;
}
}   // namespace ns_hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_getSize

// @f4 0x141f62080
namespace ns_hkMultipleVertexBuffer_getVertexFormat {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkVertexFormat_operator_assign(void*, void*);

void hkMultipleVertexBuffer_getVertexFormat(Object* apArg1, void* apArg2)
{
    hkVertexFormat_operator_assign(apArg2, &apArg1->m10);
}
}   // namespace ns_hkMultipleVertexBuffer_getVertexFormat

// @f4 0x141f62090
namespace ns_hkMultipleVertexBuffer_isSharable {
struct Object;

struct Object
{
    uint8_t pad0[0x15d];
    unsigned char m15d; // +0x15d
};


bool hkMultipleVertexBuffer_isSharable(Object* apArg1)
{
    return (apArg1->m15d != 0);
}
}   // namespace ns_hkMultipleVertexBuffer_isSharable

// @f4 0x141f620a0
namespace ns_hkArray_setSize_hkMultipleVertexBuffer {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// src: RTTI (class key)
class hkMultipleVertexBuffer {
public:
    // class key unknown (no RTTI)
    struct LockedElement {
        uint8_t data[0x7];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Sets the item count, growing the block when needed.  src: modding community (Buffout 4 PDB)
template <>
void hkArray<hkMultipleVertexBuffer::LockedElement, hkContainerHeapAllocator>::setSize(int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(hkMultipleVertexBuffer::LockedElement));
    }
    m_size = n;
}
}   // namespace ns_hkArray_setSize_hkMultipleVertexBuffer
