// Functions of Havok/common/serialize/data/dict/hkDataObjectDict in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1417d02c0
namespace ns_hkArrayBase_hkDataClassDict_Enum_clearAndDeallocate {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataClassDict_Enum_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataClassDict_Enum_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_clearAndDeallocate

// @f4 0x1417d0320
namespace ns_hkArrayBase_hkDataArrayImpl_clearAndDeallocate {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A Havok array of pointer-sized elements.
struct hkPointerArray {
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: reasoned name (Havok hkArrayBase::_clearAndDeallocate)
void hkPointerArray::clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * (int)sizeof(void*));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_clearAndDeallocate

// @f4 0x1417d0380
namespace ns_hkArrayBase_hkDataClassDict_clearAndDeallocate {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataClassDict_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataClassDict_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_clearAndDeallocate

// @f4 0x1417d03e0
namespace ns_hkArrayBase_hkDataObjectDict_clearAndDeallocate {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataObjectDict_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataObjectDict_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_clearAndDeallocate

// @f4 0x1417d0440
namespace ns_hkArrayBase_hkDataObjectImpl_clearAndDeallocate {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataObjectImpl_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataObjectImpl_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_clearAndDeallocate

// @f4 0x1417d04a0
namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_clearAndDeallocate {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataClassDict_Enum_Item_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataClassDict_Enum_Item_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_clearAndDeallocate

// @f4 0x1417d0500
namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_clearAndDeallocate {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 24-byte array element; its fields are not used here.
struct hkArrayElement {
    void* first;
    void* second;
    void* third;
};

template <typename T>
struct hkArray {
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: reasoned name (hkArray::_clearAndDeallocate for a 24-byte element)
void hkArray_ClearAndDeallocate(hkArray<hkArrayElement>* array, hkMemoryAllocator& alloc)
{
    array->_clearAndDeallocate(alloc);
}
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_clearAndDeallocate

// @f4 0x1417d0550
namespace ns_hkArrayBase_StructArrayImplementation_MemberData_clearAndDeallocate {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_StructArrayImplementation_MemberData_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_StructArrayImplementation_MemberData_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_StructArrayImplementation_MemberData_clearAndDeallocate

// @f4 0x1417d05b0
namespace ns_hkArrayBase_hkDataObjectDict_MemberData_clearAndDeallocate {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataObjectDict_MemberData_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataObjectDict_MemberData_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_MemberData_clearAndDeallocate

// @f4 0x1417d0610
namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_clearAndDeallocate {
struct Element { const char* name; int type; const char* valueClass; int flags; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataClassDict_MemberInfo_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataClassDict_MemberInfo_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_clearAndDeallocate

// @f4 0x1417d0670
namespace ns_hkArrayBase_clearAndDeallocate_hkDataObjectDict {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_hkDataObjectDict(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_hkDataObjectDict(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkDataObjectDict

// @f4 0x1417d06d0
namespace ns_hkArrayBase_clearAndDeallocate_hkDataObjectDict_2 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_hkDataObjectDict_2(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_hkDataObjectDict_2(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkDataObjectDict_2

// @f4 0x1417d0730
namespace ns_hkArrayBase_hkDataClass_MemberInfo_clearAndDeallocate {
struct Element { const char* name; int type; const char* valueClass; int flags; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataClass_MemberInfo_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataClass_MemberInfo_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataClass_MemberInfo_clearAndDeallocate

// @f4 0x1417d0790
namespace ns_hkArrayBase_int64_clearAndDeallocate {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_int64_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_int64_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_int64_clearAndDeallocate

// @f4 0x1417d07f0
namespace ns_hkArrayBase_hkDataArrayImpl_expandBy {
struct PodArray;

// The stateless allocator of a POD array.
struct ArrayAllocator {
    void hkArrayUtil_reserve(void* heap, PodArray* array, int32_t capacity, int32_t elementSize);
};

struct PodArray {
    void** hkArrayBase_hkDataArrayImpl_expandBy(void* heap, int32_t count);

    void** data;
    int32_t size;
    uint32_t capacityAndFlags;
};

// Makes room for count more elements (at least doubling) and returns the first new one.
void** PodArray::hkArrayBase_hkDataArrayImpl_expandBy(void* heap, int32_t count) {
    int32_t oldSize = size;
    int32_t capacity = capacityAndFlags & 0x3FFFFFFF;
    int32_t needed = oldSize + count;
    if (capacity < needed) {
        int32_t doubled = capacity * 2;
        ArrayAllocator allocator;
        allocator.hkArrayUtil_reserve(heap, this, needed < doubled ? doubled : needed, 8);
    }
    size += count;
    return data + oldSize;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_expandBy

// @f4 0x1417d0860
namespace ns_hkArrayBase_StructArrayImplementation_MemberData_expandOne {
struct Entry
{
    uint64_t unknown000;
    uint8_t unknown008[8];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArrayBase_StructArrayImplementation_MemberData_expandOne(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(source, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->unknown000 = 0;
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_StructArrayImplementation_MemberData_expandOne

// @f4 0x1417d08c0
namespace ns_hkArrayBase_hkDataObjectDict_MemberData_expandOne {
struct ArrayAllocator;
struct ArrayEntry
{
    void* object;
    uint64_t metadata;

    ArrayEntry() : object(0) {}
};

struct EntryArray
{
    ArrayEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    ArrayEntry* hkArrayBase_hkDataObjectDict_MemberData_expandOne(ArrayAllocator* allocator);
};

void hkArrayUtil_reserveMore(ArrayAllocator* allocator, EntryArray* array, int32_t entrySize);

ArrayEntry* EntryArray::hkArrayBase_hkDataObjectDict_MemberData_expandOne(ArrayAllocator* allocator)
{
    if (count == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(ArrayEntry));

    new (&entries[count]) ArrayEntry;
    return &entries[count++];
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_MemberData_expandOne

// @f4 0x1417d0920
namespace ns_hkArrayBase_expandOne_hkDataObjectDict {
struct Entry
{
    uint8_t data[0x10];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArrayBase_expandOne_hkDataObjectDict(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(source, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_expandOne_hkDataObjectDict

// @f4 0x1417d0970
namespace ns_hkArrayBase_expandOne_hkDataObjectDict_2 {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_expandOne_hkDataObjectDict_2(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_expandOne_hkDataObjectDict_2(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace ns_hkArrayBase_expandOne_hkDataObjectDict_2

// @f4 0x1417d0b20
namespace ns_StructArrayImplementation_findOrAdd {
struct Elem
{
    void* key;
    void* value;
};

class Container
{
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual int GetNext();          // 0x28

    int Find(void* const* item) const
    {
        for (int i = 0; i < count; ++i)
        {
            if (entries[i].key == *item)
                return i;
        }
        return -1;
    }

    int StructArrayImplementation_addMember_hkDataClassDict_MemberInfo_int(void* const* item, int index) throw();
    int StructArrayImplementation_findOrAdd(void* const* item);

    char pad08[8];
    Elem* entries;        // 0x10
    int count;                      // 0x18
};

int Container::StructArrayImplementation_findOrAdd(void* const* item)
{
    int index = Find(item);
    if (index != -1)
        return index;
    return StructArrayImplementation_addMember_hkDataClassDict_MemberInfo_int(item, GetNext());
}
}   // namespace ns_StructArrayImplementation_findOrAdd

// @f4 0x1417d0c10
namespace ns_hkDataObjectDict_hasMember_InternedString {
namespace
{
struct InternedString
{
    const char* m_str;
};
}

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl() {}
    int32_t m_memSizeAndFlags;
    int32_t m_refCount;
};

class hkDataClassDict
{
public:
    struct Member
    {
        InternedString m_name;
        uint64_t m_unk08;
        uint64_t m_unk10;
        const void* m_defaultValue;
    };

    const Member* findMember(InternedString name) const
    {
        for (const hkDataClassDict* cls = this; cls; cls = cls->m_parent)
        {
            for (int i = 0; i < cls->m_membersCount; ++i)
            {
                if (cls->m_members[i].m_name.m_str == name.m_str)
                {
                    return &cls->m_members[i];
                }
            }
        }
        return 0;
    }

    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    const hkDataClassDict* m_parent;
    uint64_t m_unk30;
    uint64_t m_unk38;
    const Member* m_members;
    int32_t m_membersCount;
};

// src: PC_PDB_2019 0x1417d0c10
class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData
    {
        InternedString m_name;
        uint64_t m_unk08;
    };

    unsigned int _hasMember(InternedString name) const;

    const hkDataClassDict* m_class;
    const MemberData* m_memberData;
    int32_t m_memberDataCount;
    int32_t m_memberDataCapacity;
    uint32_t m_createdDuringPatching;
};

unsigned int hkDataObjectDict::_hasMember(InternedString name) const
{
    for (int i = 0; i < m_memberDataCount; ++i)
    {
        if (m_memberData[i].m_name.m_str == name.m_str)
        {
            return 1;
        }
    }
    if (m_class)
    {
        const hkDataClassDict::Member* m = m_class->findMember(name);
        if (m)
        {
            return m->m_defaultValue != 0;
        }
    }
    return 0;
}
}   // namespace ns_hkDataObjectDict_hasMember_InternedString

// @f4 0x1417d0c90
namespace ns_hkArrayBase_hkDataClassDict_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkDataClassDict_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkDataClassDict_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_pushBack

// @f4 0x1417d0ce0
namespace ns_hkArrayBase_hkDataObjectDict_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkDataObjectDict_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkDataObjectDict_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_pushBack

// @f4 0x1417d0d30
namespace ns_hkArrayBase_hkDataObjectImpl_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkDataObjectImpl_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkDataObjectImpl_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_pushBack

// @f4 0x1417d0d80
namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_pushBack {
struct Item32 {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
};

struct ItemArray {
    Item32* data;
    int32_t size;
    uint32_t capacityAndFlags;

    void hkArrayBase_hkDataClassDict_MemberInfo_pushBack(void* context, const Item32* item);
};

void hkArrayUtil_reserveMore(void* context, ItemArray* array, uint32_t elementSize);

void ItemArray::hkArrayBase_hkDataClassDict_MemberInfo_pushBack(void* context, const Item32* item)
{
    if (size == (int32_t)(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(context, this, 0x20);
    Item32* slot = data + size;
    if (slot) {
        slot->a = item->a;
        slot->b = item->b;
        slot->c = item->c;
        slot->d = item->d;
    }
    ++size;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_pushBack

// @f4 0x1417d0df0
namespace ns_hkDataObjectDict_readAccess {
class hkTypeManager {
public:
  enum SubType {
    TYPE_BYTE = 2,
    TYPE_REAL = 3,
    TYPE_INT = 4,
    TYPE_CSTRING = 5,
    TYPE_CLASS = 6,
    TYPE_POINTER = 7,
    TYPE_ARRAY = 8,
    TYPE_TUPLE = 9
  };
  struct Type {
    SubType m_subType;
    const Type *m_parent;
  };
};
struct _hkDataObject_MemberHandle {
  const char *name;
  void *owner;
  const hkTypeManager::Type *type;
  const void *defaultValue;
};
class hkDataRefCounted {
public:
  virtual ~hkDataRefCounted();
  unsigned short m_externalCount, m_memSize;
  int m_count;
};
class hkDataObject {
public:
  hkDataRefCounted *m_impl;
  hkDataObject(hkDataRefCounted *impl) : m_impl(impl) {
    if (m_impl) {
      ++m_impl->m_externalCount;
      ++m_impl->m_count;
    }
  }
  ~hkDataObject() {
    if (m_impl) {
      --m_impl->m_externalCount;
      if (!--m_impl->m_count)
        delete m_impl;
    }
  }
};
class hkDataClassImpl;
class hkDataWorld;
struct hkDataClass_MemberInfo;
struct hkStridedBasicArray;
class hkDataClass {
public:
  struct Cinfo;
  hkDataClassImpl *m_impl;
};
class hkDataArrayImpl : public hkDataRefCounted {
public:
  virtual hkTypeManager::Type *getType() const = 0;
  virtual void clear() = 0;
  virtual void reserve(int) = 0;
  virtual void setSize(int) = 0;
  virtual int getSize() const = 0;
  virtual hkDataClassImpl *getClass() const = 0;
  virtual hkDataWorld *getWorld() const = 0;
  virtual hkResult asStridedBasicArray(hkStridedBasicArray &) = 0;
  virtual int getUnderlyingIntegerSize() const;
  virtual hkDataArrayImpl *swizzleObjectMember(const char *) const;
  virtual const float *asVec(int) const;
  virtual void setVec(int, const float *);
  virtual const char *asString(int) const;
  virtual void setString(int, const char *);
  virtual float asReal(int) const;
  virtual void setReal(int, float);
};
class hkDataWorld : public hkReferencedObject {
public:
  enum DataWorldType { WORLD_DICT };
  virtual hkDataClassImpl *newClass(const hkDataClass::Cinfo &) = 0;
  virtual hkDataRefCounted *newObject(const hkDataClass &, bool) const = 0;
  virtual hkDataArrayImpl *newArray(hkDataObject &,
                                    const _hkDataObject_MemberHandle *,
                                    const hkDataClass_MemberInfo &) const = 0;
  virtual hkEnum<DataWorldType, int> getType() const = 0;
  virtual hkDataObject getContents() const = 0;
  virtual void findAllClasses(
      hkArray<hkDataClassImpl *, hkContainerTempAllocator> &) const = 0;
  virtual hkDataClassImpl *findClass(const char *) const = 0;
};
class hkDataWorldDict : public hkDataWorld {
public:
  void *m_tracker;
  hkMemoryAllocator *m_allocator;
};
class hkDataClassDict {
public:
  hkDataRefCounted m_base;
  hkDataWorldDict *m_world;
  hkDataWorldDict *getWorld() const { return m_world; }
};
extern hkDataArrayImpl *hkDataArrayDict_create_hkDataObjectDict(hkDataWorldDict *,
                                      const hkTypeManager::Type *, int);
extern int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type *);
extern const char *hkTypeManager_Type_getTypeName(const hkTypeManager::Type *);
extern char *hkString_strDup_char(const char *);

class hkDataObjectDict {
public:
  struct MemberData {
    const char *m_name;
    union {
      hkDataArrayImpl *array;
      hkDataRefCounted *object;
      hkInt64 integer;
      float real;
      char *string;
    } m_value;
    MemberData() : m_name(0) {}
  };
  struct MemberAccess {
    const _hkDataObject_MemberHandle *handle;
    int index;
  };
  hkDataRefCounted m_base;
  hkDataClassDict *m_class;
  hkArrayBase<MemberData> m_memberData;
  unsigned m_createdDuringPatching;
  MemberAccess _readAccess(const _hkDataObject_MemberHandle *,
                           hkTypeManager::SubType);
};
// src: PC_PDB_2019 0x1417d0df0
hkDataObjectDict::MemberAccess
hkDataObjectDict::_readAccess(const _hkDataObject_MemberHandle *handle,
                              hkTypeManager::SubType subType) {
  int index = -1;
  for (int i = 0; i < m_memberData.getSize(); ++i)
    if (m_memberData[i].m_name == handle->name)
      index = i;
  if (index == -1) {
    index = m_memberData.getSize();
    MemberData &member =
        m_memberData._expandOne(*m_class->getWorld()->m_allocator);
    member.m_name = handle->name;
    const hkTypeManager::Type *type = handle->type;
    if (type->m_subType == hkTypeManager::TYPE_ARRAY) {
      member.m_value.array =
          hkDataArrayDict_create_hkDataObjectDict(m_class->getWorld(), type->m_parent, 0u);
      ++member.m_value.array->m_count;
    } else if (type->m_subType == hkTypeManager::TYPE_TUPLE) {
      const hkTypeManager::Type *element = type->m_parent;
      member.m_value.array = hkDataArrayDict_create_hkDataObjectDict(m_class->getWorld(), element, 0);
      member.m_value.array->setSize(hkTypeManager_Type_getTupleSize(type));
      ++member.m_value.array->m_count;
      if (handle->defaultValue &&
          element->m_subType == hkTypeManager::TYPE_REAL) {
        int size = hkTypeManager_Type_getTupleSize(type);
        const float *values = static_cast<const float *>(handle->defaultValue);
        for (int i = 0; i < size; ++i)
          member.m_value.array->setReal(i, values[i]);
      }
    } else if (type->m_subType == hkTypeManager::TYPE_POINTER)
      member.m_value.object = 0;
    else if (type->m_subType == hkTypeManager::TYPE_CLASS) {
      hkDataClass dataClass = {
          m_class->getWorld()->findClass(hkTypeManager_Type_getTypeName(type))};
      hkDataObject object(m_class->getWorld()->newObject(dataClass, true));
      member.m_value.object = object.m_impl;
      ++member.m_value.object->m_count;
    } else if (handle->defaultValue) {
      if (type->m_subType == hkTypeManager::TYPE_BYTE ||
          type->m_subType == hkTypeManager::TYPE_INT)
        member.m_value.integer =
            *static_cast<const hkInt64 *>(handle->defaultValue);
      else if (type->m_subType == hkTypeManager::TYPE_REAL)
        member.m_value.real = *static_cast<const float *>(handle->defaultValue);
      else if (type->m_subType == hkTypeManager::TYPE_CSTRING)
        member.m_value.string =
            hkString_strDup_char(static_cast<const char *>(handle->defaultValue));
    } else
      member.m_value.object = 0;
  }
  MemberAccess result = {handle, index};
  return result;
}
}   // namespace ns_hkDataObjectDict_readAccess

// @f4 0x1417d11a0
namespace ns_hkArrayBase_float_reserve_hkDataObjectDict {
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

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArrayBase<float>::_reserve(hkMemoryAllocator& allocator, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil::hkArrayUtil_reserve(allocator, this, newCapacity, sizeof(float));
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkArrayBase_float_reserve_hkDataObjectDict

// @f4 0x1417d11f0
namespace ns_hkArrayBase_char_reserve_hkDataObjectDict {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_char_reserve_hkDataObjectDict(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_char_reserve_hkDataObjectDict

// @f4 0x1417d1240
namespace ns_hkArrayBase_hkDataArrayImpl_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkDataArrayImpl_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_reserve

// @f4 0x1417d1290
namespace ns_hkArrayBase_hkDataClassImpl_reserve {
struct ArrayAllocator;

struct ArrayResult
{
    enum Status { Success, Failure };
    Status status;
};

struct PointerArray
{
    void** entries;
    int32_t size;
    int32_t capacityAndFlags;

    ArrayResult* hkArrayBase_hkDataClassImpl_reserve(ArrayResult* result, ArrayAllocator* allocator, int32_t requestedCapacity);
};

void hkArrayUtil_reserve(ArrayResult* result, ArrayAllocator* allocator, PointerArray* array,
                   int32_t capacity, int32_t elementSize);

ArrayResult* PointerArray::hkArrayBase_hkDataClassImpl_reserve(ArrayResult* result, ArrayAllocator* allocator, int32_t requestedCapacity)
{
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < requestedCapacity)
    {
        const int32_t doubledCapacity = capacity * 2;
        hkArrayUtil_reserve(result, allocator, this,
            requestedCapacity < doubledCapacity ? doubledCapacity : requestedCapacity, sizeof(void*));
    }
    else
    {
        result->status = ArrayResult::Success;
    }
    return result;
}
}   // namespace ns_hkArrayBase_hkDataClassImpl_reserve

// @f4 0x1417d12e0
namespace ns_hkArrayBase_hkDataObjectImpl_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkDataObjectImpl_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_reserve

// @f4 0x1417d1330
namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkDataClass_Cinfo_Member_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_reserve

// @f4 0x1417d1380
namespace ns_hkArrayBase_int64_reserve {
struct MemoryAllocator;

// Success (0) or failure result of an operation.
struct OperationResult
{
    int value;

    OperationResult() {}
    explicit OperationResult(int v) : value(v) {}
};

struct DynamicArray;

OperationResult hkArrayUtil_reserve(MemoryAllocator* allocator, DynamicArray* array, int capacity, int elementSize);

// Dynamic array of 8-byte elements; the top two bits of the capacity word are flags.
struct DynamicArray
{
    void* data;
    int size;                // 0x08
    int capacityAndFlags;    // 0x0c

    OperationResult hkArrayBase_int64_reserve(MemoryAllocator* allocator, int capacity);
};

// Makes room for at least capacity elements, at least doubling when it has to grow.
OperationResult DynamicArray::hkArrayBase_int64_reserve(MemoryAllocator* allocator, int capacity)
{
    int current = capacityAndFlags & 0x3fffffff;
    if (current < capacity)
    {
        int doubled = current * 2;
        int newCapacity = capacity < doubled ? doubled : capacity;
        return hkArrayUtil_reserve(allocator, this, newCapacity, 8);
    }
    return OperationResult(0);
}
}   // namespace ns_hkArrayBase_int64_reserve

// @f4 0x1417d13e0
namespace ns_hkArrayBase_int_setSize_hkMemoryAllocator_int_int {
// Grows an int list to the given length (reserving at least double its capacity when it must grow) and fills the
// new slots with the given value.

struct GrowResult
{
    void* data;
    uint32_t capacity;
};

struct IntList
{
    int32_t* data;                  // 0x00
    int32_t  size;                  // 0x08
    uint32_t capacityAndFlags;      // 0x0c

    void hkArrayBase_int_setSize(void* context, int32_t newSize, const int32_t* value);
};

void hkArrayUtil_reserve(uint32_t* result, void* context, IntList* list, int32_t capacity, int32_t itemSize);

void IntList::hkArrayBase_int_setSize(void* context, int32_t newSize, const int32_t* value)
{
    int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        uint32_t result;
        int32_t doubled = capacity + capacity;
        hkArrayUtil_reserve(&result, context, this, newSize < doubled ? doubled : newSize, 4);
    }
    int32_t count = newSize - size;
    int32_t* slot = data + size;
    for (int32_t i = 0; i < count; ++i)
        slot[i] = *value;
    size = newSize;
}
}   // namespace ns_hkArrayBase_int_setSize_hkMemoryAllocator_int_int

// @f4 0x1417d1470
namespace ns_hkArrayBase_float_setSize_hkDataObjectDict {
// The container the count belongs to: the count is packed with flags at +0xC,
// the live count at +0x8.  src: reasoned name
struct CountedStore {
    char pad00[8];
    uint32_t count;      // +0x08
    uint32_t packed;     // +0x0C (low 30 bits are the capacity)
};

// Reallocates the store's backing block.  src: reasoned name
extern "C" void hkArrayUtil_reserve(uint32_t* context, void* owner, CountedStore* store,
                              uint32_t capacity, uint32_t itemSize);

// Sets the store's count, growing the backing block when needed.
// src: reasoned name
void hkArrayBase_float_setSize_hkMemoryAllocator_int(CountedStore* self, void* owner, int count)
{
    int capacity = static_cast<int>(self->packed & 0x3FFFFFFF);
    if (capacity < count)
    {
        int doubled = capacity + capacity;
        uint32_t context;
        int target = count < doubled ? doubled : count;
        hkArrayUtil_reserve(&context, owner, self, static_cast<uint32_t>(target), 4);
    }

    self->count = static_cast<uint32_t>(count);
}
}   // namespace ns_hkArrayBase_float_setSize_hkDataObjectDict

// @f4 0x1417d14d0
namespace ns_hkArrayBase_float_setSize_hkMemoryAllocator_int_float {
class hkMemoryAllocator;

// Havok's success-or-failure value, returned through memory.  src: Havok SDK naming
struct hkResult {
    hkResult();

    int m_enum;
};

// Grows an array's storage to hold at least the given number of elements of the given size.
hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int numElements, int elementSize);

// Havok's array storage for float elements: the elements, their count, and the capacity with its flags.
struct hkRealArray {
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }

    void hkArrayBase_float_setSize_hkMemoryAllocator_int_float(hkMemoryAllocator& allocator, int newSize, const float& fill);

    float* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Sets the number of elements, growing the storage when needed (to at least double the capacity) and giving every
// new element the fill value.
void hkRealArray::hkArrayBase_float_setSize_hkMemoryAllocator_int_float(hkMemoryAllocator& allocator, int newSize, const float& fill)
{
    int capacity = getCapacity();
    if (capacity < newSize) {
        int doubled = 2 * capacity;
        int newCapacity = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil_reserve(allocator, this, newCapacity, sizeof(float));
    }

    float* added = m_data + m_size;
    int count = newSize - m_size;
    for (int i = 0; i < count; ++i) {
        added[i] = fill;
    }
    m_size = newSize;
}
}   // namespace ns_hkArrayBase_float_setSize_hkMemoryAllocator_int_float

// @f4 0x1417d15a0
namespace ns_hkArrayBase_char_setSize_hkDataObjectDict {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_char_setSize(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_char_setSize_hkDataObjectDict

// @f4 0x1417d1630
namespace ns_hkArrayBase_hkDataArrayImpl_setSize {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_hkDataArrayImpl_setSize(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_setSize

// @f4 0x1417d16c0
namespace ns_hkArrayBase_hkDataObjectImpl_setSize {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_hkDataObjectImpl_setSize(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_setSize

// @f4 0x1417d1750
namespace ns_hkArrayBase_int64_setSize_hkMemoryAllocator_int {
class hkMemoryAllocator;

struct hkResult {
    int value;
};

struct HavokPointerArray {
    void** data;
    int size;
    int capacityAndFlags;
};

hkResult* hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator* allocator, HavokPointerArray* array,
                      int capacity, int elementSize);

// src: reasoned name from growing the Havok array and setting its logical size.
void ResizeHavokPointerArray(HavokPointerArray* array, hkMemoryAllocator* allocator, int size)
{
    const int capacityMask = 0x3fffffff;
    const int capacity = array->capacityAndFlags & capacityMask;
    if (capacity < size) {
        const int doubledCapacity = capacity * 2;
        const int newCapacity = size < doubledCapacity ? doubledCapacity : size;
        hkResult result;
        hkArrayUtil_reserve(&result, allocator, array, newCapacity, sizeof(*array->data));
    }
    array->size = size;
}
}   // namespace ns_hkArrayBase_int64_setSize_hkMemoryAllocator_int

// @f4 0x1417d17b0
namespace ns_hkArrayBase_int64_setSize_hkMemoryAllocator_int_int64 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_int64_setSize(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_int64_setSize_hkMemoryAllocator_int_int64

// @f4 0x1417d1840
namespace ns_hkDataObjectDict_writeAccess {
namespace hkTypeManager
{
    class Type;
    enum SubType
    {
        SUB_TYPE_VOID = 0
    };
}

struct _hkDataObject_MemberHandle;

class hkDataWorldDict : public hkReferencedObject
{
public:
    void* m_tracker;
    hkMemoryAllocator* m_allocator;

    hkMemoryAllocator& getAllocator() const { return *m_allocator; }
};

class hkDataClassDict : public hkReferencedObject
{
public:
    struct MemberInfo
    {
        const char* m_name;
        const void* m_valuePtr;
        hkTypeManager::Type* m_type;
    };

    hkDataWorldDict* m_world;
};

class hkDataObjectImpl : public hkReferencedObject
{
};

union hkDataObjectValueUnion
{
    hkInt64 i;
    double r;
    void* p;
};

void Union_clearArray(hkTypeManager::Type* type, hkDataObjectValueUnion* value, int count, int start);

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData
    {
        MemberData() : m_memberName(0) {}
        const char* m_memberName;
        hkDataObjectValueUnion m_value;
    };

    struct MemberAccess
    {
        const hkDataClassDict::MemberInfo* info;
        int index;
    };

    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType);

    hkRefPtr<const hkDataClassDict> m_class;
    hkArrayBase<MemberData> m_memberData;
    unsigned int m_createdDuringPatching;
};

// src: PC_PDB_2019 0x1417d1840
hkDataObjectDict::MemberAccess hkDataObjectDict::_writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType)
{
    const hkDataClassDict::MemberInfo* minfo = reinterpret_cast<const hkDataClassDict::MemberInfo*>(handle);
    MemberAccess access;
    for (int i = 0; i < m_memberData.getSize(); ++i)
    {
        if (m_memberData[i].m_memberName == minfo->m_name)
        {
            Union_clearArray(minfo->m_type, &m_memberData[i].m_value, 1, 0);
            access.info = minfo;
            access.index = i;
            return access;
        }
    }
    int index = m_memberData.getSize();
    MemberData& d = m_memberData._expandOne(m_class->m_world->getAllocator());
    d.m_memberName = minfo->m_name;
    d.m_value.p = 0;
    access.info = minfo;
    access.index = index;
    return access;
}
}   // namespace ns_hkDataObjectDict_writeAccess

// @f4 0x1417d1930
namespace ns_StructArrayImplementation_Object_accessByName {
// src: PC_PDB_2019 0x1417d1930 StructArrayImplementation::Object::accessByName (layouts from disasm)
struct hkDataObject_Value { void* m_impl; void* m_handle; };
struct Member { const char* name; char pad[0x18]; };
struct ClassDecl { char pad0[0x28]; ClassDecl* next; char pad1[0x10]; Member* members; int numMembers; };
struct World { char pad[0x78]; char map[1]; };
struct L3 { char pad[0x10]; World* world; };
struct L2 { char pad[0x10]; L3* l3; };
const char* hkString_strDup_char(const char* s);
const char* hkCachedHashMap_getWithDefault_hkStringMap(void* map, const char* key, const char* def);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void* map, const char* key, const char* val);
struct Obj { char pad[0x10]; struct Impl* m_impl; };
struct Impl { char pad[0x20]; ClassDecl* cls; };
struct ImplA { char pad[0x20]; struct ImplB* b; };
struct ImplB { char pad[0x10]; L3* l3; };
struct ObjA { char pad[0x10]; ImplA* m_impl; };
hkDataObject_Value* StructArrayImplementation_Object_accessByName(ObjA* self, hkDataObject_Value* ret, const char* nameIn)
{
  World* world = self->m_impl->b->l3->world;
  const char* key;
  if (nameIn) {
    key = hkCachedHashMap_getWithDefault_hkStringMap(&world->map, nameIn, 0);
    if (!key) {
      key = hkString_strDup_char(nameIn);
      hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&world->map, key, key);
    }
  } else {
    key = 0;
  }
  for (ClassDecl* c = (ClassDecl*)self->m_impl->b; c; c = c->next) {
    int idx = 0;
    for (int64_t i = 0; i < c->numMembers; i++) {
      if (c->members[i].name == key) {
        Member* m = (Member*)((char*)c->members + (int64_t)idx * 32);
        if (m) { ret->m_handle = m; ret->m_impl = self; return ret; }
        goto fail;
      }
      idx++;
    }
  }
fail:
  ret->m_impl = 0;
  ret->m_handle = 0;
  return ret;
}
}   // namespace ns_StructArrayImplementation_Object_accessByName

// @f4 0x1417d1a40
namespace ns_hkDataObjectDict_accessByName {
__int64 hkString_strDup_char(__int64);
__int64 hkCachedHashMap_getWithDefault_hkStringMap(__int64, __int64, int, __int64);
__int64 hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(__int64, __int64, __int64);

__int64 hkDataObjectDict_accessByName(__int64 obj, __int64 obj2, __int64 value)
{
    __int64 ptr;
    __int64 ptr2;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 ptr3;
    __int64 value8;
    unsigned int index;
    __int64 index2;
    __int64 cursor;
    __int64 value9;
    ptr = *(__int64*)((char*)obj + 0x10);
    ptr2 = *(__int64*)((char*)ptr + 0x10);
    value2 = *(__int64*)((char*)ptr2 + 0x10);
    if (value != 0) {
        ptr = hkCachedHashMap_getWithDefault_hkStringMap(value2 + 120, value, 0, ptr2);
        value3 = ptr;
        if (ptr != 0) goto done;
        value4 = hkString_strDup_char(value);
        value5 = value2 + 120;
        value6 = value4;
        value7 = value4;
        value3 = value4;
        ptr = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(value5, value7, value6);
        goto done;
    }
    value3 = 0;
    done:
    ptr3 = *(__int64*)((char*)obj + 0x10);
    if (ptr3 != 0) {
        do {
            value8 = *(int*)((char*)ptr3 + 0x48);
            index = 0;
            index2 = 0;
            if (value8 > 0) {
                cursor = *(__int64*)((char*)ptr3 + 0x40);
                do {
                    if (*(__int64*)cursor == value3) goto done2;
                    ++index2;
                    ++index;
                    cursor += 32;
                } while (index2 < value8);
            }
            ptr3 = *(__int64*)((char*)ptr3 + 0x28);
        } while (ptr3 != 0);
    }
    again:
    *(__int64*)obj2 = 0;
    *(__int64*)((char*)obj2 + 8) = 0;
    return obj2;
    done2:
    value9 = ((__int64)(int)index << 5) + *(__int64*)((char*)ptr3 + 0x40);
    if (value9 == 0) goto again;
    *(__int64*)((char*)obj2 + 8) = value9;
    *(__int64*)obj2 = obj;
    return obj2;
}
}   // namespace ns_hkDataObjectDict_accessByName

// @f4 0x1417d1b40
namespace ns_StructArrayImplementation_addMember_hkDataObject_MemberHandle {
class DispatchInterface_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t StructArrayImplementation_addMember_hkDataClassDict_MemberInfo_int(uint64_t, uint64_t, uint32_t);

uint64_t StructArrayImplementation_addMember_hkDataObject_MemberHandle(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_13*>(arg1)->Invoke();
    return StructArrayImplementation_addMember_hkDataClassDict_MemberInfo_int(arg1, arg2, static_cast<uint32_t>(callResult1));
}
}   // namespace ns_StructArrayImplementation_addMember_hkDataObject_MemberHandle

// @f4 0x1417d1b70
namespace ns_hkDataClassDict_addMember {
struct hkDataWorldDict;

namespace hkTypeManager
{
    struct Type;
}

namespace
{
    struct InternedString
    {
        void* m0;
    };
}

class hkDataClassDict
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        void* m4;
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };

    void addMember(InternedString name, hkTypeManager::Type* type, const void* valuePtr);

private:
    char pad00[16];
    hkDataWorldDict* m_world;
    char pad18[40];
    struct Array
    {
        MemberInfo* m_data;
        int m_size;
        int m_capacityAndFlags;
    } m_memberInfo;
    Array m_hiddenMemberInfo;
};

extern "C" void hkArrayUtil_reserveMore(void*, void*, int);

// src: PC_PDB_2019 0x1417d1b70
void hkDataClassDict::addMember(InternedString name, hkTypeManager::Type* type, const void* valuePtr)
{
    int capacity = m_memberInfo.m_capacityAndFlags & 0x3fffffff;
    Array* members = &m_memberInfo;
    InternedString memberName = name;
    hkTypeManager::Type* memberType = type;
    const void* memberValue = valuePtr;
    if (members->m_size == capacity)
    {
        void* allocator = *(void**)((char*)m_world + 0x18);
        hkArrayUtil_reserveMore(allocator, members, 0x20);
    }
    MemberInfo* slot = &members->m_data[members->m_size];
    if (slot)
    {
        slot->m_name = memberName;
        slot->m4 = 0;
        slot->m_type = memberType;
        slot->m_valuePtr = memberValue;
    }
    ++members->m_size;
}
}   // namespace ns_hkDataClassDict_addMember

// @f4 0x1417d1bf0
namespace ns_ArrayArrayImplementation_asArray {
struct hkDataWorldImpl;
struct hkDataTypeInfo { void* pad; void* typeData; };

class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    int pad08;
    int m_refCount;     // 0x0c (inc dword [+0xc])
};
extern "C" hkDataArrayImpl* hkDataArrayDict_create_hkDataObjectDict(hkDataWorldImpl* world, void* type, int a);

struct BaseArr
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual hkDataArrayImpl* asArray(int i) const;
    void* pad08;
    hkDataArrayImpl** m_data;                 // 0x10
    int m_size, m_cap;
    hkDataWorldImpl* m_world;       // 0x20
    hkDataTypeInfo* m_type;         // 0x28
};

// src: PC_PDB_2019 0x1417d1bf0
hkDataArrayImpl* BaseArr::asArray(int i) const
{
    hkDataArrayImpl* a = m_data[i];
    if (!a)
    {
        void* t = m_type->typeData; a = hkDataArrayDict_create_hkDataObjectDict(m_world, t, 0);
        a->m_refCount++;
        m_data[i] = a;
    }
    return a;
}
}   // namespace ns_ArrayArrayImplementation_asArray

// @f4 0x1417d1c50
namespace ns_ArrayOfTuplesImplementation_asArray {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_memSizeAndRefCount(0xFFFF0000), pad0c(0) {}
    virtual ~hkDataRefCounted() throw();

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }

    void* operator new(size_t, void* p) { return p; }

    uint32_t m_memSizeAndRefCount;      // 0x08
    uint32_t pad0c;
};

class ArrayOfTuplesImplementation
{
public:
    class View : public hkDataRefCounted
    {
    public:
        View(ArrayOfTuplesImplementation* i, uint32_t idx) : impl(i), index(idx) {}
        virtual ~View();
        virtual void Dummy10();
        virtual void Dummy18();
        virtual void Dummy20();
        virtual void Dummy28();
        virtual void Dummy30();
        virtual void Dummy38();
        virtual void Dummy40();
        virtual void Dummy48();
        virtual void Dummy50();
        virtual void Dummy58();

        ArrayOfTuplesImplementation* impl;  // 0x10
        uint32_t index;                     // 0x18
    };

    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual View* asArray(uint32_t n);    // slot 23

    char pad08[0x18];
    uint32_t stride;                    // 0x20
};

ArrayOfTuplesImplementation::View* ArrayOfTuplesImplementation::asArray(uint32_t n)
{
    void* memory = hkDataRefCounted::operator new(sizeof(View));
    if (memory)
        return new (memory) View(this, stride * n);
    return (View*)memory;
}
}   // namespace ns_ArrayOfTuplesImplementation_asArray

// @f4 0x1417d1cc0
namespace ns_StructArrayImplementation_Object_asArray {
extern "C" int StructArrayImplementation_findOrAdd(void* self);

struct StructArrayImplementation_Object_asArray_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" void StructArrayImplementation_Object_asArray(StructArrayImplementation_Object_asArray_Struct* self)
{
    int index = StructArrayImplementation_findOrAdd(self->unk10);
    uint8_t* base = reinterpret_cast<uint8_t*>(self->unk10);
    uint8_t* table = *reinterpret_cast<uint8_t**>(base + 0x10);
    void* entry = *reinterpret_cast<void**>(table + (static_cast<int64_t>(index) * 2) * 8 + 8);
    uint32_t arg = self->unk18;
    void** vtable = *reinterpret_cast<void***>(entry);
    typedef void (*Func)(void*, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x17]);
    func(entry, arg);
}
}   // namespace ns_StructArrayImplementation_Object_asArray

// @f4 0x1417d1d00
namespace ns_VecArrayImplementation_asArray {
extern "C" int hkTypeManager_Type_getTupleSize(void* self);
extern "C" void* (__stdcall *imp_TlsGetValue)(uint32_t);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" uint8_t RealArrayView_vftable[];

struct Cls {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[8];
    void* unk20;
    void* unk28;
};

struct Tls {
    uint8_t unk00[0x58];
    void* unk58;
};

struct Alloc {
    void** vtbl;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    uint32_t unk20;
};

extern "C" void* VecArrayImplementation_asArray(Cls* self, int count)
{
    void* owner = self->unk28;
    int stride = hkTypeManager_Type_getTupleSize(owner);
    void* tls = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Tls* t = static_cast<Tls*>(tls);
    void* obj = t->unk58;
    void** vtbl = *reinterpret_cast<void***>(obj);
    Alloc* mem = static_cast<Alloc*>(
        reinterpret_cast<void*(*)(void*, uint32_t)>(vtbl[1])(obj, 0x28));
    if (mem != nullptr) {
        int total = stride * count;
        void* end = reinterpret_cast<uint8_t*>(self->unk10) + static_cast<int64_t>(total) * 4;
        void* src = self->unk20;
        mem->unk08 = 0xffff0000U;
        mem->unk0c = 0;
        mem->vtbl = reinterpret_cast<void**>(RealArrayView_vftable);
        mem->unk10 = src;
        mem->unk18 = end;
        mem->unk20 = static_cast<uint32_t>(stride);
        return mem;
    }
    return nullptr;
}
}   // namespace ns_VecArrayImplementation_asArray

// @f4 0x1417d1da0
namespace ns_ArrayOfTuplesImplementation_View_asArray {
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void* Slot23(int index);
};

struct Owner {
    char unk00[0x18];
    Target* target;  // 18
};

struct View {
    void* unk00;            // 00
    void* unk08;            // 08
    Owner* owner; // 10
    int base;               // 18
};

// src: reasoned; slot 23 of the owner's target with the index offset by this view's base. Name unknown.
void* ArrayOfTuplesImplementation_View_asArray(const View* view, int index)
{
    return view->owner->target->Slot23(index + view->base);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asArray

// @f4 0x1417d1dc0
namespace ns_hkDataArrayImpl_asArray {
class hkDataArrayImpl
{
public:
    virtual hkDataArrayImpl* asArray(int index) const;
};

// src: PC_PDB_2019 0x1417d1dc0
hkDataArrayImpl* hkDataArrayImpl::asArray(int index) const
{
    return NULL;
}
}   // namespace ns_hkDataArrayImpl_asArray

// @f4 0x1417d1dd0
namespace ns_hkDataObjectDict_asArray {
struct SearchResult {
    uint64_t unk00;
    int32_t index;
};

struct Entry {
    uint64_t unk00;
    void* unk08;
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Entry* entries;
};

void hkDataObjectDict_readAccess(Container* self, SearchResult* result, void* arg, uint32_t count);

void* hkDataObjectDict_asArray(Container* self, void* arg)
{
    SearchResult result;
    hkDataObjectDict_readAccess(self, &result, arg, 8);
    return self->entries[result.index].unk08;
}
}   // namespace ns_hkDataObjectDict_asArray

// @f4 0x1417d1e10
namespace ns_StructArrayImplementation_Object_asHalf {
struct Value {
    Value(const Value& other);

    uint64_t data[2];
};

class Source {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual Value GetValue(uint32_t key);
};

struct SourceEntry {
    uint64_t unk00;
    Source* source;
};

struct SourceList {
    int32_t StructArrayImplementation_findOrAdd(void* id);

    uint8_t unk00[0x10];
    SourceEntry* entries;
};

struct SourceRef {
    Value StructArrayImplementation_Object_asHalf(void* id);

    uint8_t unk00[0x10];
    SourceList* list;
    uint32_t key;
};

// Reads the value from the source registered for id.
Value SourceRef::StructArrayImplementation_Object_asHalf(void* id) {
    int32_t index = list->StructArrayImplementation_findOrAdd(id);
    return list->entries[index].source->GetValue(key);
}
}   // namespace ns_StructArrayImplementation_Object_asHalf

// @f4 0x1417d1e60
namespace ns_VariableIntArrayImplementation_asHalf {
// src: reasoned; a 4-byte entry whose first 16 bits are returned
struct Entry {
    unsigned short id;    // 00
    unsigned short unk02; // 02
};

struct Table {
    char unk00[0x20];
    Entry* entries;  // 20
};

// src: reasoned; writes entry i's id to *result and returns result. Name unknown.
unsigned short* VariableIntArrayImplementation_asHalf(const Table* table, unsigned short* result, int i)
{
    *result = table->entries[i].id;
    return result;
}
}   // namespace ns_VariableIntArrayImplementation_asHalf

// @f4 0x1417d1e80
namespace ns_hkDataArrayImpl_asHalf {
// hkDataArrayImpl::asHalf, from the PDB 1.10.155 symbol.

class hkHalf
{
public:
    hkHalf() {}
    uint16_t m_value;
};

class hkDataArrayImpl
{
public:
    hkHalf* asHalf(hkHalf* dst);
};

hkHalf* hkDataArrayImpl::asHalf(hkHalf* dst)
{
    hkHalf value;
    *dst = value;
    return dst;
}
}   // namespace ns_hkDataArrayImpl_asHalf

// @f4 0x1417d1e90
namespace ns_ByteArrayImplementation_asInt64 {
uint32_t ByteArrayImplementation_asInt64(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))));
    return static_cast<uint32_t>(value2);
}
}   // namespace ns_ByteArrayImplementation_asInt64

// @f4 0x1417d1ea0
namespace ns_VariableIntArrayImplementation_asInt64 {
struct View {
    char unk00[0x18];
    int kind;           // 18
    int unk1c;          // 1c
    int* small;         // 20
    void* unk28;        // 28
    long long* large;   // 30
};

// src: reasoned; element i of the 32-bit table (kind 0, widened) or the 64-bit table (kind 1), else 0. Name unknown.
long long VariableIntArrayImplementation_asInt64(const View* view, int i)
{
    switch (view->kind) {
    case 0:
        return view->small[i];
    case 1:
        return view->large[i];
    }
    return 0;
}
}   // namespace ns_VariableIntArrayImplementation_asInt64

// @f4 0x1417d1ed0
namespace ns_ArrayOfTuplesImplementation_View_asInt64 {
// src: reasoned; the object the view forwards to
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void* Slot19(int index);
};

struct Owner {
    char unk00[0x18];
    Target* target;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 19 of the owner target with the index offset by this view base. Name unknown.
void* ArrayOfTuplesImplementation_View_asInt64(const View* view, int index)
{
    return view->owner->target->Slot19(index + view->base);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asInt64

// @f4 0x1417d1ef0
namespace ns_hkDataArrayImpl_asInt64 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual __int64 asInt64(int index) const;
};

// The base data array holds no typed values.
// src: PC_PDB_2019 0x1417d1ef0
__int64 hkDataArrayImpl::asInt64(int index) const
{
    return 0;
}
}   // namespace ns_hkDataArrayImpl_asInt64

// @f4 0x1417d1f00
namespace ns_ByteArrayImplementation_asInt {
uint32_t ByteArrayImplementation_asInt(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))));
    return static_cast<uint32_t>(value2);
}
}   // namespace ns_ByteArrayImplementation_asInt

// @f4 0x1417d1f10
namespace ns_StructArrayImplementation_Object_asInt {
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void* Slot19(int index);
};

struct Entry {
    void* unk00;            // 00
    Target* target;      // 08
};

struct Inner {
    void* unk00;              // 00
    void* unk08;              // 08
    Entry* entries;        // 10
};

int StructArrayImplementation_findOrAdd(void* inner);

struct View {
    void* unk00;           // 00
    void* unk08;           // 08
    Inner* inner;       // 10
    int index;             // 18
};

// src: reasoned; slot 19 of the current entry target (StructArrayImplementation_findOrAdd picks it) with this view index. Name unknown.
void* StructArrayImplementation_Object_asInt(const View* view)
{
    int current = StructArrayImplementation_findOrAdd(view->inner);
    return view->inner->entries[current].target->Slot19(view->index);
}
}   // namespace ns_StructArrayImplementation_Object_asInt

// @f4 0x1417d1f50
namespace ns_VariableIntArrayImplementation_asInt {
struct View {
    char unk00[0x18];
    int kind;           // 18
    int unk1c;          // 1c
    int* small;         // 20
    void* unk28;        // 28
    long long* large;   // 30
};

// src: reasoned; element i as 32 bits from the 32-bit table (kind 0) or the 64-bit table (kind 1), else 0. Name unknown.
int VariableIntArrayImplementation_asInt(const View* view, int i)
{
    switch (view->kind) {
    case 0:
        return view->small[i];
    case 1:
        return (int)view->large[i];
    }
    return 0;
}
}   // namespace ns_VariableIntArrayImplementation_asInt

// @f4 0x1417d1f80
namespace ns_ArrayOfTuplesImplementation_View_asInt {
// src: reasoned; the object the view forwards to
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void* Slot17(int index);
};

struct Owner {
    char unk00[0x18];
    Target* target;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 17 of the owner target with the index offset by this view base. Name unknown.
void* ArrayOfTuplesImplementation_View_asInt(const View* view, int index)
{
    return view->owner->target->Slot17(index + view->base);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asInt

// @f4 0x1417d1fa0
namespace ns_hkDataArrayImpl_asInt {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual int asInt(int index) const;
};

// The base data array holds no typed values.
// src: PC_PDB_2019 0x1417d1fa0
int hkDataArrayImpl::asInt(int index) const
{
    return 0;
}
}   // namespace ns_hkDataArrayImpl_asInt

// @f4 0x1417d1fb0
namespace ns_hkDataObjectDict_asInt {
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_VOID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4
    };

    struct Type
    {
        SubType m_subType;
    };
};

struct _hkDataObject_MemberHandle
{
    const char* m_name;
    const char* m_description;
    const hkTypeManager::Type* m_type;
    const void* m_defaultValue;
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

protected:
    hkUint16 m_externalCount;
    hkUint16 m_memSize;
    int m_count;
};

class hkDataClassDict;

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkInt64 asInt(const _hkDataObject_MemberHandle* handle) = 0;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    virtual hkInt64 asInt(const _hkDataObject_MemberHandle* handle);

    struct MemberAccess
    {
        const _hkDataObject_MemberHandle* m_member;
        int m_index;
    };

    MemberAccess _readAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType type);

private:
    struct MemberValue
    {
        const char* m_name;
        union
        {
            hkInt64 m_int;
            hkReal m_real;
            const void* m_ptr;
        };
    };

    hkDataClassDict* m_class;
    hkArrayBase<MemberValue> m_members;
};

// src: PC_PDB_2019 0x1417d1fb0
hkInt64 hkDataObjectDict::asInt(const _hkDataObject_MemberHandle* handle)
{
    const MemberAccess access = _readAccess(handle, hkTypeManager::SUB_TYPE_VOID);
    const hkInt64& integer = m_members[access.m_index].m_int;
    switch (access.m_member->m_type->m_subType) {
    case hkTypeManager::SUB_TYPE_BYTE:
    case hkTypeManager::SUB_TYPE_INT:
        return integer;
    default:
        return 0;
    }
}
}   // namespace ns_hkDataObjectDict_asInt

// @f4 0x1417d2000
namespace ns_StructArrayImplementation_Object_asObject {
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void* Slot21(int index);
};

struct Entry {
    void* unk00;            // 00
    Target* target;      // 08
};

struct Inner {
    void* unk00;              // 00
    void* unk08;              // 08
    Entry* entries;        // 10
};

int StructArrayImplementation_findOrAdd(void* inner);

struct View {
    void* unk00;           // 00
    void* unk08;           // 08
    Inner* inner;       // 10
    int index;             // 18
};

// src: reasoned; slot 21 of the current entry target (StructArrayImplementation_findOrAdd picks it) with this view index. Name unknown.
void* StructArrayImplementation_Object_asObject(const View* view)
{
    int current = StructArrayImplementation_findOrAdd(view->inner);
    return view->inner->entries[current].target->Slot21(view->index);
}
}   // namespace ns_StructArrayImplementation_Object_asObject

// @f4 0x1417d2040
namespace ns_PointerArrayImplementation_asObject {
// src: reasoned layout: an element array at +0x10
struct Array {
    void* unk00;  // 00
    void* unk08;  // 08
    void** elements;  // 10
};

// src: reasoned; pointer element i. Name unknown.
void* PointerArrayImplementation_asObject(const Array* array, int i)
{
    return array->elements[i];
}
}   // namespace ns_PointerArrayImplementation_asObject

// @f4 0x1417d2050
namespace ns_StructArrayImplementation_asObject {
extern "C" void* (__stdcall* imp_TlsGetValue)(unsigned long dwTlsIndex);   // TlsGetValue import
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(imp_TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
class hkReferencedObject {
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0000) {}
    virtual ~hkReferencedObject() {}
    uint32_t m_memSizeAndRefCount;   // 08 (low 16: reference count, high 16: memory size)
    int m_externalCount;             // 0c (hkDataObjectImpl's count, packed into the base's tail)
};
class hkDataObjectImpl : public hkReferencedObject {
public:
    hkDataObjectImpl() { m_externalCount = 0; }
    virtual ~hkDataObjectImpl() {}
};
class StructArrayImplementation {
public:
    virtual hkDataObjectImpl* asObject(int i) const;
    class Object : public hkDataObjectImpl {
    public:
        static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
        static void operator delete(void* p, size_t nbytes);
        Object(const StructArrayImplementation* impl, int index) : m_impl(impl), m_index(index) {}
        virtual ~Object();
        const StructArrayImplementation* m_impl;   // 10
        int m_index;                               // 18
    };
};

// src: PC_PDB_2019 0x1417d2050
hkDataObjectImpl* StructArrayImplementation::asObject(int i) const {
    return new Object(this, i);
}
}   // namespace ns_StructArrayImplementation_asObject

// @f4 0x1417d20c0
namespace ns_ArrayOfTuplesImplementation_View_asObject {
// src: reasoned; the object the view forwards to
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void* Slot21(int index);
};

struct Owner {
    char unk00[0x18];
    Target* target;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 21 of the owner target with the index offset by this view base. Name unknown.
void* ArrayOfTuplesImplementation_View_asObject(const View* view, int index)
{
    return view->owner->target->Slot21(index + view->base);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asObject

// @f4 0x1417d20e0
namespace ns_hkDataArrayImpl_asObject {
class hkDataObjectImpl;

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual hkDataObjectImpl* asObject(int index) const;
};

// The base data array holds no objects.
// src: PC_PDB_2019 0x1417d20e0
hkDataObjectImpl* hkDataArrayImpl::asObject(int index) const
{
    return NULL;
}
}   // namespace ns_hkDataArrayImpl_asObject

// @f4 0x1417d20f0
namespace ns_hkDataObjectDict_asObject {
struct LookupResult {
    uint64_t unk00;
    int32_t index;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** table;
};

void hkDataObjectDict_readAccess(Owner* owner, LookupResult* result, void* key, int count);

void* hkDataObjectDict_asObject(Owner* owner, void* key)
{
    LookupResult result;
    hkDataObjectDict_readAccess(owner, &result, key, 6);
    int64_t index = result.index;
    return owner->table[index * 2 + 1];
}
}   // namespace ns_hkDataObjectDict_asObject

// @f4 0x1417d2130
namespace ns_StructArrayImplementation_Object_asReal {
struct PropertyColumn
{
    const uintptr_t* dispatch;

    void AccessValue(uint32_t index)
    {
        typedef void (*AccessValueFn)(PropertyColumn*, uint32_t);
        return reinterpret_cast<AccessValueFn>(dispatch[15])(this, index);
    }
};

struct Property
{
    const char* name;
    PropertyColumn* column;
};

struct PropertyName
{
    const char* data;
};

struct StructArray
{
    void* context;
    void* schema;
    Property* properties;
};

struct ArrayObject
{
    const void* dispatch;
    void* owner;
    StructArray* array;
    uint32_t index;
};

int32_t StructArrayImplementation_findOrAdd(StructArray* array, const PropertyName& name);

void StructArrayImplementation_Object_asReal(ArrayObject* object, const PropertyName& name)
{
    const int32_t property = StructArrayImplementation_findOrAdd(object->array, name);
    return object->array->properties[property].column->AccessValue(object->index);
}
}   // namespace ns_StructArrayImplementation_Object_asReal

// @f4 0x1417d2170
namespace ns_RealArrayImplementation_asReal {
// src: reasoned layout: an element array at +0x10
struct Array {
    void* unk00;  // 00
    void* unk08;  // 08
    float* elements;  // 10
};

// src: reasoned; float element i. Name unknown.
float RealArrayImplementation_asReal(const Array* array, int i)
{
    return array->elements[i];
}
}   // namespace ns_RealArrayImplementation_asReal

// @f4 0x1417d2180
namespace ns_RealArrayView_asReal {
// src: reasoned layout: an element array at +0x18
struct Array {
    void* unk00;  // 00
    void* unk08;  // 08
    void* unk10;  // 10
    float* elements;  // 18
};

// src: reasoned; float element i. Name unknown.
float RealArrayView_asReal(const Array* array, int i)
{
    return array->elements[i];
}
}   // namespace ns_RealArrayView_asReal

// @f4 0x1417d2190
namespace ns_ArrayOfTuplesImplementation_View_asReal {
struct IndexedStore;


struct IndexedStoreDispatch
{
    void (*otherOperations[15])();
    void (*SelectEntry)(IndexedStore* store, uint32_t index);
};

struct IndexedStore
{
    const IndexedStoreDispatch* dispatch;
};

struct StoreBinding
{
    void* owner;
    void* source;
    void* runtime;
    IndexedStore* store;
};

struct StoreRange
{
    void* owner;
    void* descriptor;
    StoreBinding* binding;
    uint32_t firstIndex;
};

void ArrayOfTuplesImplementation_View_asReal(StoreRange* range, uint32_t index)
{
    StoreBinding* binding = range->binding;
    index += range->firstIndex;
    IndexedStore* store = binding->store;
    return store->dispatch->SelectEntry(store, index);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asReal

// @f4 0x1417d21b0
namespace ns_hkDataArrayImpl_asReal {
// src: PC_PDB_2019 0x1417d21b0  hkDataArrayImpl::asReal
struct hkDataArrayImpl
{
    void** vtbl;              // 0x00
    float asReal(int index) const;
};

float hkDataArrayImpl::asReal(int index) const
{
    return 0.0f;
}
}   // namespace ns_hkDataArrayImpl_asReal

// @f4 0x1417d21c0
namespace ns_hkDataObjectDict_asReal {
struct LookupResult;
struct Owner;

struct MatchResult {
    uint64_t unk00;
    int32_t index;
    uint32_t unk0c;
};

struct Element {
    uint64_t unk00;
    float value;
    uint32_t unk0c;
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Element* elements;
};
void hkDataObjectDict_readAccess(Owner*,LookupResult*,void*,int);

float hkDataObjectDict_asReal(Object* self, void* arg)
{
    MatchResult result;
    hkDataObjectDict_readAccess((Owner*)self, (LookupResult*)&result, arg, 3);
    int64_t index = result.index;
    return self->elements[index].value;
}
}   // namespace ns_hkDataObjectDict_asReal

// @f4 0x1417d2200
namespace ns_ArrayArrayImplementation_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object
{
    Result ArrayArrayImplementation_asStridedBasicArray();
};

// Always returns 1.
Result Object::ArrayArrayImplementation_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_ArrayArrayImplementation_asStridedBasicArray

// @f4 0x1417d2210
namespace ns_ArrayOfTuplesImplementation_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object
{
    Result ArrayOfTuplesImplementation_asStridedBasicArray();
};

// Always returns 1.
Result Object::ArrayOfTuplesImplementation_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_ArrayOfTuplesImplementation_asStridedBasicArray

// @f4 0x1417d2220
namespace ns_ByteArrayImplementation_asStridedBasicArray {
struct Arg2;
struct Object;
struct Arg1;

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg1
{
	unsigned int u0;
};

Arg1* ByteArrayImplementation_asStridedBasicArray(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apArg2->u0 = 4;
	unsigned int v0 = apThis->u18;
	apArg1->u0 = 0;
	apArg2->u10 = v0;
	unsigned __int64 v1 = apThis->u10;
	apArg2->u4 = 1;
	apArg2->u8 = v1;
	apArg2->u14 = 1;
	return apArg1;
}
}   // namespace ns_ByteArrayImplementation_asStridedBasicArray

// @f4 0x1417d2250
namespace ns_CstringArrayImplementation_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object
{
    Result CstringArrayImplementation_asStridedBasicArray();
};

// Always returns 1.
Result Object::CstringArrayImplementation_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_CstringArrayImplementation_asStridedBasicArray

// @f4 0x1417d2260
namespace ns_PointerArrayImplementation_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object
{
    Result PointerArrayImplementation_asStridedBasicArray();
};

// Always returns 1.
Result Object::PointerArrayImplementation_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_PointerArrayImplementation_asStridedBasicArray

// @f4 0x1417d2270
namespace ns_RealArrayImplementation_asStridedBasicArray {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

Arg1* RealArrayImplementation_asStridedBasicArray(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	unsigned __int64 v0 = apThis->u10;
	apArg1->u0 = 0;
	apArg2->u8 = v0;
	unsigned int v1 = apThis->u18;
	apArg2->u14 = 4;
	apArg2->u10 = v1;
	apArg2->u0 = 0xb;
	apArg2->u4 = 1;
	return apArg1;
}
}   // namespace ns_RealArrayImplementation_asStridedBasicArray

// @f4 0x1417d22a0
namespace ns_RealArrayView_asStridedBasicArray {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

Arg1* RealArrayView_asStridedBasicArray(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	unsigned __int64 v0 = apThis->u18;
	apArg1->u0 = 0;
	apArg2->u8 = v0;
	unsigned int v1 = apThis->u20;
	apArg2->u14 = 4;
	apArg2->u10 = v1;
	apArg2->u4 = 1;
	apArg2->u0 = 0xb;
	return apArg1;
}
}   // namespace ns_RealArrayView_asStridedBasicArray

// @f4 0x1417d22d0
namespace ns_StructArrayImplementation_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object
{
    Result StructArrayImplementation_asStridedBasicArray();
};

// Always returns 1.
Result Object::StructArrayImplementation_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_StructArrayImplementation_asStridedBasicArray

// @f4 0x1417d22e0
namespace ns_VariableIntArrayImplementation_asStridedBasicArray {
struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint64_t unk30;
    uint32_t unk38;
};

struct Result {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t value;
    uint32_t unk10;
    uint32_t unk14;
};

Result* VariableIntArrayImplementation_asStridedBasicArray(Source* source, Result* out, Result* result)
{
    if (source->unk18 == 0) {
        result->unk00 = 7;
        result->unk10 = source->unk28;
        result->value = source->unk20;
        result->unk14 = 4;
    } else {
        result->unk00 = 9;
        result->unk10 = source->unk38;
        result->value = source->unk30;
        result->unk14 = 8;
    }
    result->unk04 = 1;
    out->unk00 = 0;
    return out;
}
}   // namespace ns_VariableIntArrayImplementation_asStridedBasicArray

// @f4 0x1417d2340
namespace ns_VecArrayImplementation_asStridedBasicArray {
struct Source_VecArrayImplementation_asStridedBasicArray {
    void* field00;
    void* field08;
    void* data10;
    int32_t total18;
    uint32_t field1c;
    void* field20;
    void* group28;
};

struct Info_VecArrayImplementation_asStridedBasicArray {
    uint32_t kind00;
    uint32_t count04;
    void* data08;
    uint32_t perItem10;
    uint32_t bytes14;
};

int32_t hkTypeManager_Type_getTupleSize(void* group) throw();

uint32_t* VecArrayImplementation_asStridedBasicArray(Source_VecArrayImplementation_asStridedBasicArray* self, uint32_t* result, Info_VecArrayImplementation_asStridedBasicArray* info)
{
    info->data08 = self->data10;
    int32_t total = self->total18;
    info->perItem10 = total / hkTypeManager_Type_getTupleSize(self->group28);
    info->bytes14 = hkTypeManager_Type_getTupleSize(self->group28) << 2;
    info->kind00 = 0xb;
    info->count04 = hkTypeManager_Type_getTupleSize(self->group28);
    *result = 0;
    return result;
}
}   // namespace ns_VecArrayImplementation_asStridedBasicArray

// @f4 0x1417d23c0
namespace ns_ArrayOfTuplesImplementation_View_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object
{
    Result ArrayOfTuplesImplementation_View_asStridedBasicArray();
};

// Always returns 1.
Result Object::ArrayOfTuplesImplementation_View_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asStridedBasicArray

// @f4 0x1417d23d0
namespace ns_CstringArrayImplementation_asString {
// src: reasoned layout: an element array at +0x10
struct Array {
    void* unk00;  // 00
    void* unk08;  // 08
    void** elements;  // 10
};

// src: reasoned; pointer element i. Name unknown.
void* CstringArrayImplementation_asString(const Array* array, int i)
{
    return array->elements[i];
}
}   // namespace ns_CstringArrayImplementation_asString

// @f4 0x1417d23e0
namespace ns_StructArrayImplementation_Object_asString {
struct PropertyColumn
{
    const uintptr_t* dispatch;

    void AccessValue(uint32_t index)
    {
        typedef void (*AccessValueFn)(PropertyColumn*, uint32_t);
        return reinterpret_cast<AccessValueFn>(dispatch[13])(this, index);
    }
};

struct Property
{
    const char* name;
    PropertyColumn* column;
};

struct PropertyName
{
    const char* data;
};

struct StructArray
{
    void* context;
    void* schema;
    Property* properties;
};

struct ArrayObject
{
    const void* dispatch;
    void* owner;
    StructArray* array;
    uint32_t index;
};

int32_t StructArrayImplementation_findOrAdd(StructArray* array, const PropertyName& name);

void StructArrayImplementation_Object_asString(ArrayObject* object, const PropertyName& name)
{
    const int32_t property = StructArrayImplementation_findOrAdd(object->array, name);
    return object->array->properties[property].column->AccessValue(object->index);
}
}   // namespace ns_StructArrayImplementation_Object_asString

// @f4 0x1417d2420
namespace ns_ArrayOfTuplesImplementation_View_asString {
// A tuple-access interface.  src: RTTI (ArrayOfTuplesImplementation vtable)
struct TupleAccess {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void GetTuple(int index);
};

// Holds the tuple-access interface.  src: reasoned layout (tuple array implementation)
struct TupleAccessHolder {
    void* unk00;
    void* unk08;
    void* unk10;
    TupleAccess* access;
};

struct ArrayOfTuplesImplementation {
    // A bounded view over the tuple array.  src: RTTI (??_7View@ArrayOfTuplesImplementation@@6B@)
    struct View {
        void* vtable;
        void* unk08;
        TupleAccessHolder* holder;
        int firstIndex;

        void GetTuple(int index);
    };
};

// Forwards a tuple lookup to the underlying array, shifted by the view's start.
// src: RTTI (View vtable slot 13), reasoned name from the forwarded tuple index.
void ArrayOfTuplesImplementation::View::GetTuple(int index)
{
    holder->access->GetTuple(index + firstIndex);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asString

// @f4 0x1417d2440
namespace ns_hkDataArrayImpl_asString {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual const char* asString(int index) const;
};

// The base data array holds no strings.
// src: PC_PDB_2019 0x1417d2440
const char* hkDataArrayImpl::asString(int index) const
{
    return NULL;
}
}   // namespace ns_hkDataArrayImpl_asString

// @f4 0x1417d2450
namespace ns_hkDataObjectDict_asString {
struct Result {
    uint64_t unk00;
    int32_t index;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t* entries;
};

void hkDataObjectDict_readAccess(Owner* self, Result* result, void* arg, int count);

uint64_t hkDataObjectDict_asString(Owner* self, void* arg)
{
    Result result;
    hkDataObjectDict_readAccess(self, &result, arg, 5);
    int64_t index = result.index;
    uint64_t* entries = self->entries;
    return entries[index * 2 + 1];
}
}   // namespace ns_hkDataObjectDict_asString

// @f4 0x1417d2490
namespace ns_StructArrayImplementation_Object_asVec {
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void* Slot11(int index);
};

struct Entry {
    void* unk00;            // 00
    Target* target;      // 08
};

struct Inner {
    void* unk00;              // 00
    void* unk08;              // 08
    Entry* entries;        // 10
};

int StructArrayImplementation_findOrAdd(void* inner);

struct View {
    void* unk00;           // 00
    void* unk08;           // 08
    Inner* inner;       // 10
    int index;             // 18
};

// src: reasoned; slot 11 of the current entry target (StructArrayImplementation_findOrAdd picks it) with this view index. Name unknown.
void* StructArrayImplementation_Object_asVec(const View* view)
{
    int current = StructArrayImplementation_findOrAdd(view->inner);
    return view->inner->entries[current].target->Slot11(view->index);
}
}   // namespace ns_StructArrayImplementation_Object_asVec

// @f4 0x1417d24d0
namespace ns_VecArrayImplementation_asVec {
int hkTypeManager_Type_getTupleSize(void* layout);

// Vector array: element data at 0x10, layout description at 0x28.
struct VecArrayImplementation
{
    virtual void Unk00();
    void* unk08;
    float* data;    // 0x10
    void* unk18;
    void* unk20;
    void* layout;   // 0x28

    float* asVec(int index);
};

// Returns the first component of the vector at index.
float* VecArrayImplementation::asVec(int index)
{
    return &data[hkTypeManager_Type_getTupleSize(layout) * index];
}
}   // namespace ns_VecArrayImplementation_asVec

// @f4 0x1417d2510
namespace ns_ArrayOfTuplesImplementation_View_asVec {
// src: reasoned; the object the view forwards to
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void* Slot11(int index);
};

struct Owner {
    char unk00[0x18];
    Target* target;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 11 of the owner target with the index offset by this view base. Name unknown.
void* ArrayOfTuplesImplementation_View_asVec(const View* view, int index)
{
    return view->owner->target->Slot11(index + view->base);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asVec

// @f4 0x1417d2530
namespace ns_hkDataArrayImpl_asVec {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual const float* asVec(int index) const;
};

// The base data array holds no vectors.
// src: PC_PDB_2019 0x1417d2530
const float* hkDataArrayImpl::asVec(int index) const
{
    return NULL;
}
}   // namespace ns_hkDataArrayImpl_asVec

// @f4 0x1417d2540
namespace ns_hkDataObjectDict_asVec {
// addr: 0x1417d2540
// src: reasoned; reads vector member handle from dictionary object and returns vector data pointer

struct MemberAccess
{
    uint64_t unk00;
    int32_t index;
    int32_t unk0C;
};

struct MemberEntry
{
    uint64_t unk00;
    uintptr_t value;
};

struct ObjectDict
{
    uint8_t unk00[0x18];
    MemberEntry* entries;
};

extern "C" void hkDataObjectDict_readAccess(ObjectDict* self, MemberAccess* out, const void* handle, int32_t subType);
extern "C" __declspec(noalias) const float* hkRealArrayImplementation_getReals_hkDataObjectDict(uintptr_t value, int32_t count);

const float* hkDataObjectDict_asVec(ObjectDict* self, const void* handle, int32_t count)
{
    MemberAccess access;
    hkDataObjectDict_readAccess(self, &access, handle, 9);
    return hkRealArrayImplementation_getReals_hkDataObjectDict(self->entries[access.index].value, count);
}
}   // namespace ns_hkDataObjectDict_asVec

// @f4 0x1417d2590
namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_hkDataObject_Value {
extern "C" int32_t StructArrayImplementation_findOrAdd(void* self);
extern "C" void hkDataArrayImpl_set(void* self, uint32_t index, void* out);

struct StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_hkDataObject_Value_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" void StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_hkDataObject_Value(StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_hkDataObject_Value_Struct* self, void* unused, void* out)
{
    int32_t index = StructArrayImplementation_findOrAdd(self->unk10);
    uint32_t count = self->unk18;
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk10) + 0x10);
    void* entry = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(target) + (static_cast<int64_t>(index) * 2) * 8 + 8);
    hkDataArrayImpl_set(entry, count, out);
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_hkDataObject_Value

// @f4 0x1417d25e0
namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_signed_char {
extern "C" int32_t StructArrayImplementation_findOrAdd(void* self);

struct StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_signed_char_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" void StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_signed_char(StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_signed_char_Struct* self, int32_t unused, int8_t flag)
{
    int32_t index = StructArrayImplementation_findOrAdd(self->unk10);
    uint8_t* table = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self->unk10) + 0x10);
    int64_t idx = static_cast<int64_t>(index);
    void* obj = *reinterpret_cast<void**>(table + (idx * 2) * 8 + 8);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, int32_t, int32_t);
    Func func = reinterpret_cast<Func>(vtable[0x90 / 8]);
    func(obj, self->unk18, flag);
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_signed_char

// @f4 0x1417d2630
namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_short {
extern "C" int StructArrayImplementation_findOrAdd(void* self);

struct Cls {
    uint8_t unk00[0x10];
    void* ptr10;
    uint32_t unk18;
};

extern "C" void StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_short(Cls* self, uint32_t a2, int16_t a3)
{
    int idx = StructArrayImplementation_findOrAdd(self->ptr10);
    void* p = self->ptr10;
    void** table = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(p) + 0x10);
    void* obj = table[idx * 2 + 1];
    uint32_t edx = self->unk18;
    void** vtbl = *reinterpret_cast<void***>(obj);
    void (*fn)(void*, uint32_t, int) = reinterpret_cast<void (*)(void*, uint32_t, int)>(vtbl[0x90 / 8]);
    fn(obj, edx, a3);
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_short

// @f4 0x1417d2680
namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_int {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t StructArrayImplementation_findOrAdd(uint64_t);

void StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_int(int64_t argument1,uint64_t argument2,uint32_t argument3)

{
  int64_t *value1;
  int value2;

  value2 = (int)(StructArrayImplementation_findOrAdd((uint64_t)(*(uint64_t *)(argument1 + 0x10))));
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x10) + 8 + (int64_t)value2 * 0x10);


  (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x90)))((uint64_t)(value1), (uint64_t)(*(uint32_t *)(argument1 + 0x18)), (uint64_t)(argument3));
  return;
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_int

// @f4 0x1417d26d0
namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_float {
struct Elem {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void Apply(uint32_t a, float c);
};

struct Pair { void* a; Elem* e; };

struct Inner {
    char pad[0x10];
    Pair* items;
};

int StructArrayImplementation_findOrAdd(Inner* p);

struct Outer {
    char pad[0x8];
    Inner* inner;
    uint32_t value;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_float(uint64_t unused, float x);
};

void Outer::StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_float(uint64_t unused, float x)
{
    int idx = StructArrayImplementation_findOrAdd(inner);
    inner->items[idx].e->Apply(value, x);
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_float

// @f4 0x1417d2720
namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_hkDataArrayImpl {
extern "C" int32_t StructArrayImplementation_findOrAdd(void* self);

struct StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_hkDataArrayImpl_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" void StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_hkDataArrayImpl(StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_hkDataArrayImpl_Struct* self, void* param_rdx, void* param_r8)
{
    int32_t index = StructArrayImplementation_findOrAdd(self->unk10);
    uint8_t* base = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self->unk10) + 0x10);
    void* obj = *reinterpret_cast<void**>(base + (static_cast<int64_t>(index) * 2) * 8 + 8);
    void** vtable = *reinterpret_cast<void***>(obj);
    uint32_t value = self->unk18;
    reinterpret_cast<void(*)(void*, uint32_t, void*)>(vtable[0x18])(obj, value, param_r8);
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_hkDataArrayImpl

// @f4 0x1417d2770
namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_hkDataObjectImpl {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t StructArrayImplementation_findOrAdd(uint64_t);

void StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_hkDataObjectImpl(int64_t argument1,uint64_t argument2,uint64_t argument3)

{
  int64_t *value1;
  int value2;

  value2 = (int)(StructArrayImplementation_findOrAdd((uint64_t)(*(uint64_t *)(argument1 + 0x10))));
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x10) + 8 + (int64_t)value2 * 0x10);


  (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb0)))((uint64_t)(value1), (uint64_t)(*(uint32_t *)(argument1 + 0x18)), (uint64_t)(argument3));
  return;
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_hkDataObjectImpl

// @f4 0x1417d27c0
namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_char {
struct MemberValue;

// One column of a struct array: slot 14 writes the value of one element.
class MemberColumn
{
public:
    virtual ~MemberColumn();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual bool SetElementValue(uint32_t element, MemberValue* value);
};

// Column table entry: name key, column.
struct ColumnEntry
{
    uint64_t key;
    MemberColumn* column;  // 0x08
};

// Shared implementation of a struct array: the column table.
struct StructArrayData
{
    uint8_t unk00[0x10];
    ColumnEntry* columns;  // 0x10
};

// One element of a struct array (StructArrayImplementation::Object).
struct StructArrayObject
{
    void* vtable;
    uint64_t unk08;
    StructArrayData* array;  // 0x10
    uint32_t element;        // 0x18

    bool StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_char(const char* name, MemberValue* value);
};

int StructArrayImplementation_findOrAdd(StructArrayData* array, const char* name);

// Sets the named member of this element.
bool StructArrayObject::StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_char(const char* name, MemberValue* value)
{
    int column = StructArrayImplementation_findOrAdd(array, name);
    return array->columns[column].column->SetElementValue(element, value);
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_char

// @f4 0x1417d2810
namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_float_int {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t StructArrayImplementation_findOrAdd(uint64_t);

void StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_float_int(int64_t argument1,uint64_t argument2,uint64_t argument3)

{
  int64_t *value1;
  int value2;

  value2 = (int)(StructArrayImplementation_findOrAdd((uint64_t)(*(uint64_t *)(argument1 + 0x10))));
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x10) + 8 + (int64_t)value2 * 0x10);


  (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x60)))((uint64_t)(value1), (uint64_t)(*(uint32_t *)(argument1 + 0x18)), (uint64_t)(argument3));
  return;
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_float_int

// @f4 0x1417d2860
namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_hkHalf {
struct Options { uint16_t value; };

class Element
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void Apply(uint32_t index, Options options);
};

struct Slot { uint64_t pad; Element* element; };

struct Table
{
    char pad[0x10];
    Slot* slots;      // 0x10
};

int StructArrayImplementation_findOrAdd(Table* table);

class Object
{
public:
    char pad[0x10];
    Table* table;     // 0x10
    uint32_t index;             // 0x18
    void StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_hkHalf(void* unused, Options options);
};

void Object::StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_hkHalf(void* unused, Options options)
{
    int slot = StructArrayImplementation_findOrAdd(table);
    table->slots[slot].element->Apply(index, options);
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_hkHalf

// @f4 0x1417d28b0
namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_int64 {
struct DispatchTable
{
    uint8_t unk00[0x10];
    void* entries;
};

struct DispatchEntry
{
    uint8_t unk00[8];
    void* object;
};

struct DispatchObjectVtbl
{
    uint8_t unk00[0xa0];
    void* (*dispatch)(void* self, uint32_t value, void* arg);
};

struct DispatchObject
{
    DispatchObjectVtbl* vtbl;
};

struct DispatchHolder
{
    uint8_t unk00[0x10];
    DispatchTable* table;
    uint32_t value;
};

int StructArrayImplementation_findOrAdd(void* table, void* key);

void* StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_int64(DispatchHolder* self, void* key, void* arg)
{
    int index = StructArrayImplementation_findOrAdd(self->table, key);

    DispatchEntry* entries = (DispatchEntry*)self->table->entries;
    DispatchObject* object = (DispatchObject*)entries[index].object;

    return object->vtbl->dispatch(object, self->value, arg);
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkDataObject_MemberHandle_int64

// @f4 0x1417d2900
namespace ns_hkDataObjectDict_assign_hkDataObject_MemberHandle_hkDataObject_Value {
// src: PC_PDB_2019 0x1417d2900

struct _hkDataObject_MemberHandle;
class hkDataObject_Value;

namespace hkTypeManager
{
    enum SubType
    {
        SUB_TYPE_INVALID = 0,
        SUB_TYPE_VOID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4,
        SUB_TYPE_CSTRING = 5,
        SUB_TYPE_CLASS = 6,
        SUB_TYPE_POINTER = 7,
        SUB_TYPE_ARRAY = 8,
        SUB_TYPE_TUPLE = 9
    };

    struct Type
    {
        SubType m_subtype;                         // 0x00
    };
}

// hkDataClass::MemberDecl: declared member type lives at +0x10.
struct hkDataClass_MemberDecl
{
    void* unk00;                                   // 0x00
    void* unk08;                                   // 0x08
    hkTypeManager::Type* m_type;                   // 0x10
};

// Reference-counted base of Havok data dictionary objects and arrays.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const { m_referenceCount++; }

    unsigned short m_externalReferenceCount;       // 0x08
    unsigned short unk0A;                          // 0x0A
    mutable int m_referenceCount;                  // 0x0C
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataObjectImpl();
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value);
};

class hkDataObject_Value
{
public:
    hkDataObjectImpl* m_impl;                      // 0x00
    const _hkDataObject_MemberHandle* m_handle;    // 0x08
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberAccess
    {
        const hkDataClass_MemberDecl* m_decl;      // 0x00
        int m_offset;                              // 0x08
    };

    // Tagged-union payload stored in each member slot (Havok Union in hkDataObjectDict.cpp).
    union MemberValue
    {
        hkInt64 i;
        hkReal r;
        const char* s;
        hkDataRefCounted* rc;
    };

    struct MemberData
    {
        const _hkDataObject_MemberHandle* m_handle; // 0x00
        MemberValue m_value;                        // 0x08
    };

    // Q14: In hkDataObjectDict.cpp, _readAccess and _writeAccess are defined in the same translation unit, so the
    // compiler knows their hidden return-value buffers (&src and &dst) do not escape. Declaring them noalias here
    // preserves that intra-TU non-escape information (and drops out once all three share a unit).
    __declspec(noalias) MemberAccess _readAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType); // Q14:
    __declspec(noalias) MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType); // Q14:
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value);

    void* m_class;                                 // 0x10 hkRefPtr<hkDataClassDict const>
    hkArrayBase<MemberData> m_memberData;          // 0x18
    unsigned int m_createdDuringPatching;          // 0x28
};

// src: PC_PDB_2019 0x1417d2900
void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value)
{
    hkDataObjectDict* srcObject = static_cast<hkDataObjectDict*>(value.m_impl);
    MemberAccess src = srcObject->_readAccess(value.m_handle, hkTypeManager::SUB_TYPE_VOID);
    MemberAccess dst = _writeAccess(handle, hkTypeManager::SUB_TYPE_VOID);

    // Q14: Reading the source union value before the type pointers keeps it in rax while the member decls use rcx.
    MemberValue srcValue = srcObject->m_memberData[src.m_offset].m_value;
    hkTypeManager::Type* srcType = src.m_decl->m_type;
    hkTypeManager::Type* dstType = dst.m_decl->m_type;

    if (srcType->m_subtype == hkTypeManager::SUB_TYPE_ARRAY || srcType->m_subtype == hkTypeManager::SUB_TYPE_TUPLE)
    {
        if (dstType->m_subtype == hkTypeManager::SUB_TYPE_ARRAY || dstType->m_subtype == hkTypeManager::SUB_TYPE_TUPLE)
        {
            if (srcValue.rc)
            {
                srcValue.rc->addReference();
            }
        }
    }
    else if (srcType->m_subtype == hkTypeManager::SUB_TYPE_POINTER && dstType->m_subtype == hkTypeManager::SUB_TYPE_POINTER)
    {
        if (srcValue.rc)
        {
            srcValue.rc->addReference();
        }
    }
    else if (srcType->m_subtype == hkTypeManager::SUB_TYPE_CLASS && srcType == dstType)
    {
        if (srcValue.rc)
        {
            srcValue.rc->addReference();
        }
    }

    m_memberData[dst.m_offset].m_value = srcObject->m_memberData[src.m_offset].m_value;
}
}   // namespace ns_hkDataObjectDict_assign_hkDataObject_MemberHandle_hkDataObject_Value

// @f4 0x1417d29d0
namespace ns_hkDataObjectDict_assign_hkDataObject_MemberHandle_int {
// src: PC_PDB_2019 0x1417d29d0

struct _hkDataObject_MemberHandle;
struct hkDataClassDict;

namespace hkTypeManager
{
	enum SubType
	{
		SUB_TYPE_INVALID = 0,
	};
}

class hkDataObjectImpl
{
public:
	virtual ~hkDataObjectImpl();
	void* m_impl;
};

template <typename T>
class hkRefPtr
{
public:
	T* m_p;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
	struct MemberData
	{
		void* m_member;
		uint64_t m_value;
	};

	struct MemberAccess
	{
		_hkDataObject_MemberHandle* m_handle;
		int m_index;
		int _pad;
	};

	hkRefPtr<const hkDataClassDict> m_class;      // +0x10
	MemberData* m_memberData;                       // +0x18
	int m_memberDataSize;                           // +0x20
	int m_memberDataCapacity;                       // +0x24
	uint32_t m_createdDuringPatching;               // +0x28
	uint32_t _pad2c;                                // +0x2C

	virtual void assign(const _hkDataObject_MemberHandle* handle, int valueIn);
	MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType);
};

void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, int valueIn)
{
	MemberAccess mem = _writeAccess(handle, (hkTypeManager::SubType)1);
	int subType = *(int*)(*(uintptr_t*)((char*)mem.m_handle + 0x10));
	MemberData* data = &m_memberData[mem.m_index];
	switch (subType)
	{
	case 2:
	case 4:
		data->m_value = (int64_t)valueIn;
		break;
	case 3:
		*(float*)&data->m_value = (float)valueIn;
		break;
	}
}
}   // namespace ns_hkDataObjectDict_assign_hkDataObject_MemberHandle_int

// @f4 0x1417d2a40
namespace ns_hkDataObjectDict_assign_hkDataObject_MemberHandle_float {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkTypeManager {
enum SubType {
    TYPE_FLOAT = 3
};
}

struct _hkDataObject_MemberHandle;

struct Entry {
    uint64_t unknown000;
    float value;
};

class hkDataObjectDict {
public:
    struct MemberAccess {
        uint8_t unknown000[0x8];
        int index;
    };

    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType type);

    uint8_t unknown000[0x18];
    Entry* unknown018;

    void assign(const _hkDataObject_MemberHandle* handle, float value);
};

void hkDataObjectDict_assign_hkDataObject_MemberHandle_float(hkDataObjectDict* object, const _hkDataObject_MemberHandle* handle, float value)
{
    hkDataObjectDict::MemberAccess access = object->_writeAccess(handle, hkTypeManager::TYPE_FLOAT);
    object->unknown018[access.index].value = value;
}
}   // namespace ns_hkDataObjectDict_assign_hkDataObject_MemberHandle_float

// @f4 0x1417d2a90
namespace ns_hkDataObjectDict_assign_hkDataObject_MemberHandle_hkDataArrayImpl {
struct hkTypeManager {
    enum SubType { SUB_TYPE_ARRAY = 1 };
    struct Type {
        int m_subType;
        hkBool isEqual(const Type* other) const;
    };
};
const char* hkTypeManager_Type_getTypeName(const hkTypeManager::Type* t);   // hkTypeManager::Type::getTypeName (not in the symbol map)

struct hkDataRefCounted {
    virtual void dtor0();
    virtual const hkTypeManager::Type* getType();
    int pad;
    int m_refCount;
    void addReference() { ++m_refCount; }
};
struct hkDataArrayImpl : hkDataRefCounted {};
struct _hkDataObject_MemberHandle;

struct MemberInfo { void* a; const hkTypeManager::Type* type; };
struct MemberEntry { void* a; void* b; MemberInfo* info; };

struct hkDataObjectImpl { virtual void v0(); char pad[8]; };

struct hkDataObjectDict : hkDataObjectImpl {
    struct MemberAccess { MemberEntry* entry; int index; };
    struct MemberData { void* name; hkDataRefCounted* value; };
    void* m_class;
    MemberData* m_memberData;
    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType st);
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkDataArrayImpl* value);
};

// src: PC_PDB_2019 0x1417d2a90
void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, hkDataArrayImpl* value)
{
    value->addReference();
    MemberAccess mem = _writeAccess(handle, hkTypeManager::SUB_TYPE_ARRAY);
    const hkTypeManager::Type* vt = value->getType();
    const hkTypeManager::Type* mt = mem.entry->info->type;
    if (mt->isEqual(vt))
    {
        m_memberData[mem.index].value = value;
    }
    else if (mt->m_subType == 6 && hkTypeManager_Type_getTypeName(mt) == 0 && vt->m_subType == 6)
    {
        m_memberData[mem.index].value = value;
    }
}
}   // namespace ns_hkDataObjectDict_assign_hkDataObject_MemberHandle_hkDataArrayImpl

// @f4 0x1417d2b30
namespace ns_hkDataObjectDict_assign_hkDataObject_MemberHandle_hkDataObjectImpl {
struct RefCounter
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t count;
};

struct MatchResult
{
    uint64_t unk00;
    int32_t index;
};

struct Owner_1417d2b30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** entries;
};

void hkDataObjectDict_writeAccess(Owner_1417d2b30* self, MatchResult* result, void* value, int mode);

void hkDataObjectDict_assign_hkDataObject_MemberHandle_hkDataObjectImpl(Owner_1417d2b30* self, void* value, RefCounter* counted)
{
    if (counted != 0)
        ++counted->count;

    MatchResult result;
    hkDataObjectDict_writeAccess(self, &result, value, 6);

    int index = result.index;
    self->entries[index * 2 + 1] = counted;
}
}   // namespace ns_hkDataObjectDict_assign_hkDataObject_MemberHandle_hkDataObjectImpl

// @f4 0x1417d2cb0
namespace ns_hkDataObjectDict_assign_hkDataObject_MemberHandle_hkHalf {
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_REAL = 3
    };
};

struct _hkDataObject_MemberHandle;
class hkDataClassDict;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

protected:
    hkUint16 m_externalCount;
    hkUint16 m_memSize;
    int m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf value) = 0;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf value);

    struct MemberAccess
    {
        const _hkDataObject_MemberHandle* m_member;
        int m_index;
    };

    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType type);

private:
    struct MemberValue
    {
        const char* m_name;
        union
        {
            hkInt64 m_int;
            hkReal m_real;
            const void* m_ptr;
        };
    };

    hkDataClassDict* m_class;
    hkArrayBase<MemberValue> m_members;
};

// src: PC_PDB_2019 0x1417d2cb0
void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, hkHalf value)
{
    const MemberAccess access = _writeAccess(handle, hkTypeManager::SUB_TYPE_REAL);
    hkReal real;
    value.store(&real);
    m_members[access.m_index].m_real = real;
}
}   // namespace ns_hkDataObjectDict_assign_hkDataObject_MemberHandle_hkHalf

// @f4 0x1417d2d00
namespace ns_hkDataObjectDict_assign_hkDataObject_MemberHandle_int64 {
struct MatchResult;
struct Owner_1417d2b30;

struct TypeInfo
{
    int32_t type;
};

struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    TypeInfo* typeInfo;
};

struct LookupResult
{
    Node* node;
    int32_t index;
};

struct Object
{
    uint64_t unk00;
    uint64_t value;
};

struct Owner_1417d2d00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Object* entries;
};
void hkDataObjectDict_writeAccess(Owner_1417d2b30*,MatchResult*,void*,int);

void hkDataObjectDict_assign_hkDataObject_MemberHandle_int64(Owner_1417d2d00* owner, void* arg, int64_t value)
{
    LookupResult result;
    hkDataObjectDict_writeAccess((Owner_1417d2b30*)owner, (MatchResult*)&result, arg, 1);

    int32_t type = result.node->typeInfo->type;
    Object* entry = &owner->entries[result.index];

    switch (type)
    {
    case 2:
    case 4:
        entry->value = (uint64_t)value;
        break;
    case 3:
        *(float*)&entry->value = (float)value;
        break;
    }
}
}   // namespace ns_hkDataObjectDict_assign_hkDataObject_MemberHandle_int64

// @f4 0x1417d2d90
namespace ns_BasicArrayImplementation_unsigned_char_clear {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_unsigned_char_clear(Obj* self) { self->m_value = 0; }
}   // namespace ns_BasicArrayImplementation_unsigned_char_clear

// @f4 0x1417d2da0
namespace ns_BasicArrayImplementation_float_clear {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_float_clear(Obj* self) { self->m_value = 0; }
}   // namespace ns_BasicArrayImplementation_float_clear

// @f4 0x1417d2db0
namespace ns_BasicArrayImplementation_char_clear {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_char_clear(Obj* self) { self->m_value = 0; }
}   // namespace ns_BasicArrayImplementation_char_clear

// @f4 0x1417d2dc0
namespace ns_BasicArrayImplementation_hkDataArrayImpl_clear {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_hkDataArrayImpl_clear(Obj* self) { self->m_value = 0; }
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_clear

// @f4 0x1417d2dd0
namespace ns_BasicArrayImplementation_hkDataObjectImpl_clear {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_hkDataObjectImpl_clear(Obj* self) { self->m_value = 0; }
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_clear

// @f4 0x1417d2de0
namespace ns_hkArrayBase_hkDataClassDict_Enum_clear {
// src: REASONED sets the field to the observed constant.
void hkArrayBase_hkDataClassDict_Enum_clear(uint32_t* fields) {
    fields[2] = 0x0;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_clear

// @f4 0x1417d2df0
namespace ns_hkArrayBase_hkDataArrayImpl_clear {
struct Object
{
    void hkArrayBase_hkDataArrayImpl_clear();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 0.
void Object::hkArrayBase_hkDataArrayImpl_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_clear

// @f4 0x1417d2e00
namespace ns_hkArrayBase_hkDataClassDict_clear {
// src: REASONED sets the field to the observed constant.
void SetDwordAt8To0(uint32_t* fields) {
    fields[2] = 0x0;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_clear

// @f4 0x1417d2e10
namespace ns_hkArrayBase_hkDataObjectDict_clear {
// hkArrayBase_hkDataObjectDict_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkDataObjectDict_clear();
};

void Object::hkArrayBase_hkDataObjectDict_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_clear

// @f4 0x1417d2e20
namespace ns_hkArrayBase_hkDataObjectImpl_clear {
// hkArrayBase_hkDataObjectImpl_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkDataObjectImpl_clear();
};

void Object::hkArrayBase_hkDataObjectImpl_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_clear

// @f4 0x1417d2e30
namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_clear {
// hkArrayBase_hkDataClassDict_Enum_Item_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkDataClassDict_Enum_Item_clear();
};

void Object::hkArrayBase_hkDataClassDict_Enum_Item_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_clear

// @f4 0x1417d2e40
namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_clear {
struct Object
{
    void hkArrayBase_hkDataClass_Cinfo_Member_clear();

    uint64_t unk00;
    uint32_t count; // 0x08
};

// Resets the count.
void Object::hkArrayBase_hkDataClass_Cinfo_Member_clear()
{
    count = 0;
}
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_clear

// @f4 0x1417d2e50
namespace ns_hkArrayBase_StructArrayImplementation_MemberData_clear {
// hkArrayBase_StructArrayImplementation_MemberData_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_StructArrayImplementation_MemberData_clear();
};

void Object::hkArrayBase_StructArrayImplementation_MemberData_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_StructArrayImplementation_MemberData_clear

// @f4 0x1417d2e60
namespace ns_hkArrayBase_hkDataObjectDict_MemberData_clear {
// hkArrayBase_hkDataObjectDict_MemberData_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkDataObjectDict_MemberData_clear();
};

void Object::hkArrayBase_hkDataObjectDict_MemberData_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_MemberData_clear

// @f4 0x1417d2e70
namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_clear {
// hkArrayBase_hkDataClassDict_MemberInfo_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkDataClassDict_MemberInfo_clear();
};

void Object::hkArrayBase_hkDataClassDict_MemberInfo_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_clear

// @f4 0x1417d2e80
namespace ns_hkArrayBase_clear_hkDataObjectDict {
// hkArrayBase_clear_hkDataObjectDict: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_hkDataObjectDict();
};

void Object::hkArrayBase_clear_hkDataObjectDict()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_clear_hkDataObjectDict

// @f4 0x1417d2e90
namespace ns_hkArrayBase_clear_hkDataObjectDict_2 {
// hkArrayBase_clear_hkDataObjectDict_2: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_hkDataObjectDict_2();
};

void Object::hkArrayBase_clear_hkDataObjectDict_2()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_clear_hkDataObjectDict_2

// @f4 0x1417d2ea0
namespace ns_hkArrayBase_hkDataClass_MemberInfo_clear {
struct Object
{
    void hkArrayBase_hkDataClass_MemberInfo_clear();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 0.
void Object::hkArrayBase_hkDataClass_MemberInfo_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataClass_MemberInfo_clear

// @f4 0x1417d2eb0
namespace ns_hkArrayBase_int64_clear {
// hkArrayBase_int64_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_int64_clear();
};

void Object::hkArrayBase_int64_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_int64_clear

// @f4 0x1417d2ec0
namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_clear {
void hkMapBase_clear_hkMap();

void hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_clear(void)
{
    hkMapBase_clear_hkMap();
    return;
}
}   // namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_clear

// @f4 0x1417d2ed0
namespace ns_hkSerializeMultiMap_clear_hkDataObjectDict {
struct Member10
{
	char data[0x10];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x4];
	Member10 k10;
	unsigned int u20;
};
void hkMapBase_clear_hkMap(void* apThis);

void hkSerializeMultiMap_clear_hkDataObjectDict(Object* apThis)
{
	apThis->u8 = 0;
	hkMapBase_clear_hkMap(&apThis->k10);
	apThis->u20 = 0xffffffff;
}
}   // namespace ns_hkSerializeMultiMap_clear_hkDataObjectDict

// @f4 0x1417d2f00
namespace ns_ArrayArrayImplementation_clear {
struct Cls {
    uint8_t unk00[0x10];
    void** items;
    int32_t count;
};

struct RefObj {
    void** vtable;
    uint32_t unk08;
    uint32_t refCount;
};

extern "C" void ArrayArrayImplementation_clear(Cls* self)
{
    int32_t i = 0;
    if (self->count <= 0) {
        return;
    }
    do {
        RefObj* obj = static_cast<RefObj*>(self->items[i]);
        if (obj != nullptr) {
            if (--obj->refCount == 0) {
                void** vt = obj->vtable;
                typedef void (*DtorFn)(RefObj*, int);
                reinterpret_cast<DtorFn>(vt[0])(obj, 1);
            }
        }
        ++i;
    } while (i < self->count);
}
}   // namespace ns_ArrayArrayImplementation_clear

// @f4 0x1417d2f60
namespace ns_ArrayOfTuplesImplementation_clear {
// ArrayOfTuplesImplementation_clear: calls virtual function 2 of the object held at +0x18.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Inner* inner;  // 18

    void ArrayOfTuplesImplementation_clear();
};

void Object::ArrayOfTuplesImplementation_clear()
{
    inner->Unk02();
}
}   // namespace ns_ArrayOfTuplesImplementation_clear

// @f4 0x1417d2f70
namespace ns_InternedStringHandle_clear {
// The reference word: a 16-bit count with 16 bits of flags.  src: reasoned name
union RefWord
{
    volatile long m_iWord;
    struct
    {
        unsigned short m_uCount;
        unsigned short m_uFlags;
    };
};

// A reference-counted object.  src: reasoned name
struct RefObject
{
    virtual void m_vfunc00();
    virtual void m_vfunc08();
    virtual void m_vfunc10();
    virtual void m_vfunc18();

    RefWord m_uRef;  // 0x08
};

// The object holding the reference.  src: reasoned name
struct RefHolder
{
    RefObject* m_pField0;  // 0x00
};

extern "C" RefObject InternedNullRefCounted;

// Adds one to the low 16 bits, preserving the high 16.  src: reasoned name
inline void IncrementRef(volatile long* word)
{
    long old;
    long next;
    do
    {
        old = *word;
        next = (old & ~0xFFFFL) | ((old + 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(word, next, old) != old);
}

// Subtracts one from the low 16 bits, preserving the high 16.  src: reasoned name
inline long DecrementRef(volatile long* word)
{
    long old;
    long next;
    do
    {
        old = *word;
        next = (old & ~0xFFFFL) | ((old - 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(word, next, old) != old);
    return next;
}

// src: reasoned name — releases the held object and stores the empty sentinel.
void InternedStringHandle_clear(RefHolder* self)
{
    if (InternedNullRefCounted.m_uRef.m_uFlags != 0)
        IncrementRef(&InternedNullRefCounted.m_uRef.m_iWord);

    RefObject* target = self->m_pField0;
    if (target && target->m_uRef.m_uFlags != 0)
    {
        long next = DecrementRef(&target->m_uRef.m_iWord);
        if ((unsigned short)next == 0)
            target->m_vfunc18();
    }

    self->m_pField0 = &InternedNullRefCounted;
}
}   // namespace ns_InternedStringHandle_clear

// @f4 0x1417d3010
namespace ns_RealArrayView_clear {
class RealArrayView;

void RealArrayView_clear(RealArrayView*)
{
}
}   // namespace ns_RealArrayView_clear

// @f4 0x1417d3020
namespace ns_StructArrayImplementation_clear {
struct Entry {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
};

struct EntryPair {
    uint64_t unk00;
    Entry* entry;
};

struct Notifier {
    uint64_t unk00;
    uint64_t unk08;
    EntryPair* entries;
    int count;
    int unk1c;
    uint64_t unk20;
    uint64_t unk28;
    int state;
};

void StructArrayImplementation_clear(Notifier* notifier)
{
    int i = 0;
    if (notifier->count > 0) {
        do {
            notifier->entries[i].entry->unk10();
            ++i;
        } while (i < notifier->count);
    }
    notifier->state = 0;
}
}   // namespace ns_StructArrayImplementation_clear

// @f4 0x1417d30a0
namespace ns_VariableIntArrayImplementation_clear {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0xc];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};


void VariableIntArrayImplementation_clear(Object* apArg1)
{
    Object2* value = apArg1->m10;
    apArg1->m28 = 0;
    Object3* value3 = value->m18;
    int value2 = (&apArg1->m3c)[0];
    apArg1->m38 = 0;
    if (value2 >= 0)
    {
        value3->vf4(apArg1->m30, (value2 & 0x3fffffff) * 8);
    }
    apArg1->m30 = 0;
    apArg1->m3c = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m40 = 0;
}
}   // namespace ns_VariableIntArrayImplementation_clear

// @f4 0x1417d3100
namespace ns_VecArrayImplementation_clear {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void VecArrayImplementation_clear(Obj* self) { self->m_value = 0; }
}   // namespace ns_VecArrayImplementation_clear

// @f4 0x1417d3110
namespace ns_ArrayOfTuplesImplementation_View_clear {
// The inner object only needs the virtual slot at +0x10.  src: reasoned name
struct Target
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void* Call();   // vtable +0x10
};

struct Middle { unsigned char pad18[0x18]; Target* target; };
struct Outer { unsigned char pad10[0x10]; Middle* middle; };

// Calls the target's virtual method through the two levels of indirection.
extern "C" void* ArrayOfTuplesImplementation_View_clear(Outer* self)
{
    return self->middle->target->Call();
}
}   // namespace ns_ArrayOfTuplesImplementation_View_clear

// @f4 0x1417d3120
namespace ns_hkDataObjectDict_clear {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataArrayImpl;
class hkDataObjectImpl;
class hkDataWorldDict;

struct hkTypeManager
{
    struct Type;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkTypeManager::Type* typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkTypeManager::Type* typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

class hkDataClassImpl : public hkDataRefCounted
{
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData
    {
        InternedString m_memberName;
        Union m_value;
    };
    typedef hkDataClassDict::MemberInfo MemberInfo;

    void clear(int oindex, hkBool32 destroyStructs = false);

    hkRefPtr<const hkDataClassDict> m_class;
    hkArrayBase<MemberData> m_memberData;
    hkBool32 m_createdDuringPatching;
};

void hkDataObjectDict::clear(int oindex, hkBool32 destroyStructs)
{
    if (const MemberInfo* minfo = m_class->getMemberInfoByName(m_memberData[oindex].m_memberName))
    {
        Union& value = m_memberData[oindex].m_value;
        value.clear(minfo->m_type, destroyStructs);
    }
}
}   // namespace ns_hkDataObjectDict_clear

// @f4 0x1417d31b0
namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_clearAndDeallocate {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerTempAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataArrayImpl_hkContainerTempAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkDataArrayImpl_hkContainerTempAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerTempAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1417d3210
namespace ns_hkArray_hkDataClassDict_hkContainerHeapAllocator_clearAndDeallocate {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataClassDict_hkContainerHeapAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkDataClassDict_hkContainerHeapAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataClassDict_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417d3270
namespace ns_hkArray_hkDataObjectDict_hkContainerHeapAllocator_clearAndDeallocate {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataObjectDict_hkContainerHeapAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkDataObjectDict_hkContainerHeapAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataObjectDict_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417d32d0
namespace ns_hkArray_hkDataObjectImpl_hkContainerTempAllocator_clearAndDeallocate {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerTempAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataObjectImpl_hkContainerTempAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkDataObjectImpl_hkContainerTempAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerTempAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataObjectImpl_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1417d3330
namespace ns_hkArray_clearAndDeallocate_hkDataObjectDict {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hkDataObjectDict(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 24);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkDataObjectDict

// @f4 0x1417d3390
namespace ns_hkArray_clearAndDeallocate_hkDataObjectDict_2 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item1417d3390 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    Item1417d3390* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_hkDataObjectDict_2();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_hkDataObjectDict_2()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item1417d3390)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkDataObjectDict_2

// @f4 0x1417d33f0
namespace ns_hkArray_clearAndDeallocate_hkDataObjectDict_3 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item1417d33f0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    Item1417d33f0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_hkDataObjectDict_3();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_hkDataObjectDict_3()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item1417d33f0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkDataObjectDict_3

// @f4 0x1417d3450
namespace ns_hkArray_clearAndDeallocate_hkDataObjectDict_4 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerTempAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hkDataObjectDict_4(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerTempAllocator_s_alloc[4](&hkContainerTempAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkDataObjectDict_4

// @f4 0x1417d34b0
namespace ns_Union_clearArray {
// src: PC_PDB_2019 0x1417d34b0
// Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp

void hkString_strFree_char(char* s);

namespace hkTypeManager {

enum SubType
{
	SUBTYPE_VOID = 0,
	SUBTYPE_BYTE,
	SUBTYPE_INT,
	SUBTYPE_REAL,
	SUBTYPE_VEC_4,
	SUBTYPE_VEC_8,
	SUBTYPE_VEC_12,
	SUBTYPE_VEC_16,
	SUBTYPE_OBJECT,
	SUBTYPE_STRUCT,
	SUBTYPE_CSTRING,
	SUBTYPE_CLASS,
	SUBTYPE_POINTER,
	SUBTYPE_TUPLE
};

struct Type
{
	int m_subType;
	Type* m_parent;
	void* m_extra;
};

}

struct DictRefObject
{
	void** vfptr;
	int memSizeAndFlags;
	int referenceCount;
};

static void releaseOne(DictRefObject* obj)
{
	if (!obj)
		return;
	if (--obj->referenceCount == 0)
	{
		typedef void (__fastcall *DtorFn)(DictRefObject*, int);
		(*(DtorFn*)obj->vfptr)(obj, 1);
	}
}

namespace {

class Union
{
public:
	static void clearArray(hkTypeManager::Type* typeIn, Union* u, int n, unsigned int destroyStructs);
};

// src: PC_PDB_2019 0x1417d34b0
void Union::clearArray(hkTypeManager::Type* typeIn, Union* u, int n, unsigned int destroyStructs)
{
	int subType = typeIn->m_subType;
	if ((unsigned)(subType - 8) > 1u)
	{
		switch (subType)
		{
		case 7:
			for (int i = 0; i < n; ++i)
			{
				DictRefObject* obj = *((DictRefObject**)u + i);
				*((void**)u + i) = 0;
				if (obj)
				{
					if (--obj->referenceCount == 0)
					{
						typedef void (__fastcall *DtorFn)(DictRefObject*, int);
						(*(DtorFn*)obj->vfptr)(obj, 1);
					}
				}
			}
			break;
		case 6:
		{
			for (int i = 0; i < n; ++i)
			{
				DictRefObject* obj = *((DictRefObject**)u + i);
				*((void**)u + i) = 0;
				if (obj)
				{
					if (destroyStructs)
					{
						typedef void (__fastcall *DestroyFn)(DictRefObject*);
						(*(DestroyFn*)((char*)obj->vfptr + 0xe0))(obj);
					}
					if (--obj->referenceCount == 0)
					{
						typedef void (__fastcall *DtorFn)(DictRefObject*, int);
						(*(DtorFn*)obj->vfptr)(obj, 1);
					}
				}
			}
			break;
		}
		case 5:
			for (int i = 0; i < n; ++i)
			{
				char** slot = (char**)u + i;
				hkString_strFree_char(*slot);
				*slot = 0;
			}
			break;
		default:
			break;
		}
	}
	else
	{
		releaseOne(*(DictRefObject**)u);
		*(void**)u = 0;
	}
}

}
}   // namespace ns_Union_clearArray

// @f4 0x1417d35e0
namespace ns_StructArrayImplementation_Object_createdDuringPatching {
int StructArrayImplementation_Object_createdDuringPatching()
{
    return 0;
}
}   // namespace ns_StructArrayImplementation_Object_createdDuringPatching

// @f4 0x1417d35f0
namespace ns_hkDataObjectDict_createdDuringPatching {
// src: PC_PDB_2019 0x1417d35f0  virtual unsigned int hkDataObjectDict::createdDuringPatching() const
struct hkDataObjectDict_createdDuringPatching
{
    uint8_t pad0[0x28];   // 0x00
    int value;                // 0x28
    int get() const;
};

int hkDataObjectDict_createdDuringPatching::get() const
{
    return value;
}
}   // namespace ns_hkDataObjectDict_createdDuringPatching

// @f4 0x1417d3600
namespace ns_StructArrayImplementation_Object_destroy {
// Does nothing (an empty override or callback).
void StructArrayImplementation_Object_destroy()
{
}
}   // namespace ns_StructArrayImplementation_Object_destroy

// @f4 0x1417d3610
namespace ns_hkDataObjectDict_destroy {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorldDict;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;

protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    MapOps m_ops;
};

struct hkStringMapOperations
{
};

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkTypeManager.h
class hkTypeManager : public hkReferencedObject
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject
{
public:
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
};

class hkDataWorld : public hkReferencedObject
{
};

class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    inline InternedString intern(const char*);

private:
    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    char m_pad[0x78 - 0x20];
    hkStringMap<char*> m_interns;
};

// hkString::strDup (the shared map has no name at this address).
char* hkString_strDup_char(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = hkString_strDup_char(sin);
            m_interns.insert(s, s);
        }
        return InternedString(s);
    }
    else
    {
        return InternedString();
    }
}

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

class hkDataObject_Value
{
public:
    hkDataObjectImpl* m_impl;
    hkDataObject_MemberHandle m_handle;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    inline hkMemoryAllocator& getAllocator() { return *m_class->m_world->m_allocator; }

    struct MemberData
    {
        InternedString m_memberName;
        Union m_value;
    };
    typedef hkDataClassDict::MemberInfo MemberInfo;

    hkRefPtr<const hkDataClassDict> m_class;
    hkArrayBase<MemberData> m_memberData;
    hkBool32 m_createdDuringPatching;

    struct MemberAccess
    {
        MemberAccess(const MemberInfo* m, int i) : info(m), index(i) {}
        const MemberInfo* info;
        int index;
    };

    virtual void destroy();

    void clear(int oindex, hkBool32 destroyStructs = false)
    {
        if (const MemberInfo* minfo = m_class->getMemberInfoByName(m_memberData[oindex].m_memberName))
        {
            Union& value = m_memberData[oindex].m_value;
            value.clear(minfo->m_type, destroyStructs);
        }
    }

    MemberAccess _readAccess(MemberHandle handle, hkTypeManager::SubType subType);
    MemberAccess _writeAccess(MemberHandle handle, hkTypeManager::SubType subType);
};

void hkDataObjectDict::destroy()
{
    for (int i = 0; i < m_memberData.getSize(); ++i)
    {
        clear(i, true);
    }
    m_memberData._clearAndDeallocate(getAllocator());
}
}   // namespace ns_hkDataObjectDict_destroy

// @f4 0x1417d3700
namespace ns_StructArrayImplementation_Object_destroyMember {
// Does nothing (an empty override or callback).
void StructArrayImplementation_Object_destroyMember()
{
}
}   // namespace ns_StructArrayImplementation_Object_destroyMember

// @f4 0x1417d3710
namespace ns_hkDataObjectDict_destroyMember {
struct Container;

struct Inner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint8_t unk78;
};

struct Intermediate
{
    uint64_t unk00;
    uint64_t unk08;
    Inner* inner;
};

struct Mid
{
    uint64_t unk00;
    uint64_t unk08;
    Intermediate* intermediate;
};

struct Outer
{
    uint64_t unk00;
    uint64_t unk08;
    Mid* mid;
};
void* hkCachedHashMap_getWithDefault_hkStringMap(Container*,void*,void*);
void* hkString_strDup_char(void* key);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(Container*,void*,void*);
void hkDataObjectDict_removeMember(Outer* self, void* entry, bool flag);

void hkDataObjectDict_destroyMember(Outer* self, void* key)
{
    Inner* inner = self->mid->intermediate->inner;
    void* entry;

    if (key != 0)
    {
        entry = hkCachedHashMap_getWithDefault_hkStringMap((Container*)&inner->unk78, key, (void*)0);
        if (entry == 0)
        {
            void* created = hkString_strDup_char(key);
            entry = created;
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((Container*)&inner->unk78, created, created);
        }
    }
    else
    {
        entry = 0;
    }

    hkDataObjectDict_removeMember(self, entry, true);
}
}   // namespace ns_hkDataObjectDict_destroyMember

// @f4 0x1417d37b0
namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_expandBy {
// src: Havok (hkArray<T>::expandBy -> hkArrayBase<T>::_expandBy for a 8-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element
{
    char data[0x8];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1417d37b0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* hkArrayBase1417d37b0<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandBy)
template <class T>
class hkArray1417d37b0 : public hkArrayBase1417d37b0<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(hkContainerTempAllocator_s_alloc, n); }
};

template class hkArray1417d37b0<Element>;
}   // namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_expandBy

// @f4 0x1417d3820
namespace ns_hkArray_expandOne_hkDataObjectDict {
struct Entry
{
    uint8_t data[0x10];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArray_expandOne_hkDataObjectDict(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArray_expandOne_hkDataObjectDict

// @f4 0x1417d3870
namespace ns_hkArray_expandOne_hkDataObjectDict_2 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_expandOne_hkDataObjectDict_2(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace ns_hkArray_expandOne_hkDataObjectDict_2

// @f4 0x1417d38f0
namespace ns_hkDataWorldDict_ObjectTracker_findTrackedClasses {
extern unsigned char hkContainerTempAllocator_s_alloc[];
void hkArrayUtil_reserve(__int64, __int64, __int64, int, int);
__int64 hkCachedHashMap_getIterator_hkStringMap(__int64);
__int64 hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext(__int64, __int64);
__int64 hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue(__int64, __int64);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(__int64, __int64, __int64);

void hkDataWorldDict_ObjectTracker_findTrackedClasses(__int64 a0, __int64 a1)
{
    unsigned char valid;
    unsigned int cap = *(unsigned int*)((char*)a1 + 12) & (unsigned int)0x3fffffff;
    unsigned int rsrv = *(unsigned int*)((char*)a0 + 16);
    if ((int)cap < (int)rsrv) {
        unsigned int doubled = cap + cap;
        if ((int)rsrv < (int)doubled) {
            rsrv = doubled;
        }
        hkArrayUtil_reserve((__int64)&valid, (__int64)hkContainerTempAllocator_s_alloc, a1, (int)rsrv, 8);
    }
    __int64 map = a0 + 8;
    __int64 iter = hkCachedHashMap_getIterator_hkStringMap(map);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(map, (__int64)&valid, iter);
    if (valid != 0) {
        do {
            __int64 value = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue(map, iter);
            __int64* data = *(__int64**)a1;
            int index = *(int*)((char*)a1 + 8);
            data[index] = value;
            ++*(int*)((char*)a1 + 8);
            iter = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext(map, iter);
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(map, (__int64)&valid, iter);
        } while (valid != 0);
    }
    return;
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_findTrackedClasses

// @f4 0x1417d39b0
namespace ns_hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorldDict;
class hkStridedBasicArray;
class hkDataWorld;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    hkResult remove(hkUlong key);

protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    MapOps m_ops;
};

struct hkStringMapOperations
{
};

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    hkResult remove(const char* key) { return m_map.remove(hkUlong(key)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkSerializeMultiMap.h
template <typename KeyType, typename ItemType, typename IndexMapType = hkPointerMap<KeyType, int> >
class hkSerializeMultiMap
{
public:
    struct Value
    {
        ItemType value;
        int next;
    };

    int getFirstIndex(KeyType k) const;
    const ItemType& getValue(int i) const { return m_valueChain[i].value; }
    int getNextIndex(int i) const { return m_valueChain[i].next; }
    hkBool32 insert(KeyType k, const ItemType& v);

    hkArray<Value> m_valueChain;
    IndexMapType m_indexMap;
    int m_freeChainStart;
};

// hkTypeManager.h
class hkTypeManager : public hkReferencedObject
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject_Value;

class hkDataObject
{
public:
    typedef hkDataObject_Value Value;
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const { ++m_count; }

    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual const hkDataWorld* getWorld() const = 0;
    virtual const char* getName() const = 0;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
};

class hkDataWorld : public hkReferencedObject
{
};

class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        inline const char* getString() const { return m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
    virtual int getSize() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual hkDataWorld* getWorld() const = 0;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) = 0;
    virtual int getUnderlyingIntegerSize() const { return 0; }
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const { return 0; }
    virtual const hkReal* asVec(int index) const { return 0; }
    virtual void setVec(int index, const hkReal* val) {}
    virtual const char* asString(int index) const { return 0; }
    virtual void setString(int index, const char* val) {}
    virtual hkReal asReal(int index) const { return (hkReal)0; }
    virtual void setReal(int index, hkReal val) {}
    virtual int asInt(int index) const { return 0; }
    virtual void setInt(int index, int val) {}
    virtual hkInt64 asInt64(int index) const { return 0; }
    virtual void setInt64(int index, hkInt64 val) {}
    virtual hkDataObjectImpl* asObject(int index) const { return 0; }
};

class hkDataObjectDict : public hkDataObjectImpl
{
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*> ObjectsFromClassMap;
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*> DerivedClassFromParentMap;

    inline hkDataClassDict* findTrackedClass(const char* name) const
    {
        return name ? m_classes.getWithDefault(name, 0) : 0;
    }
    void retrackRenamedClass(const char* oldName, const char* newName);
    inline InternedString intern(const char*);
    void findTrackedObjectsByBase(const char* className, hkBool32 baseClass, hkBool32 addStructs, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const;

private:
    inline void replaceClassNameInInternHandle(const char* oldName, const char* newName);

    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    DerivedClassFromParentMap m_derivedFromParent;
    hkDataObjectDict* m_topLevelObject;
    ObjectsFromClassMap m_objectsFromClass;
    hkStringMap<char*> m_interns;
    hkStringMap<InternedStringRefCounted*> m_internedClassNames;

    typedef hkPointerMap<hkDataArrayImpl*, int> ArrayMap;
    typedef hkPointerMap<hkDataClassDict*, ArrayMap*> ClassToArraysMap;

    ClassToArraysMap m_arraysFromClass;
};

// hkString::strDup (the shared map has no name at this address).
char* hkString_strDup_char(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = hkString_strDup_char(sin);
            m_interns.insert(s, s);
        }
        return InternedString(s);
    }
    else
    {
        return InternedString();
    }
}

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

inline void hkDataWorldDict::ObjectTracker::replaceClassNameInInternHandle(const char* oldName, const char* newName)
{
    if (oldName != newName)
    {
        InternedStringRefCounted* interned = m_internedClassNames.getWithDefault(oldName, 0);
        m_internedClassNames.remove(oldName);
        interned->m_cachedString = newName;
        m_internedClassNames.insert(newName, interned);
    }
}

// hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*>::getFirstIndex and
// hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*>::getFirstIndex (the shared map has no name at these addresses).
int hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(const hkDataWorldDict::ObjectTracker::DerivedClassFromParentMap* map, hkDataClassDict* k);
int hkSerializeMultiMap_getFirstIndex_hkDataObjectDict_2(const hkDataWorldDict::ObjectTracker::ObjectsFromClassMap* map, hkDataClassDict* k);

void hkDataWorldDict::ObjectTracker::findTrackedObjectsByBase(const char* className, hkBool32 baseClass, hkBool32 addStructs, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const
{
    hkDataClassDict* c = findTrackedClass(className);
    if (c)
    {
        for (int i = hkSerializeMultiMap_getFirstIndex_hkDataObjectDict_2(&m_objectsFromClass, c); i != -1; i = m_objectsFromClass.getNextIndex(i))
        {
            objectsOut.pushBack(m_objectsFromClass.getValue(i));
        }
        if (addStructs)
        {
            ArrayMap* map = m_arraysFromClass.getWithDefault(c, 0);
            if (map && map->getSize() > 0)
            {
                ArrayMap::Iterator iter = map->getIterator();
                for (; map->isValid(iter); iter = map->getNext(iter))
                {
                    hkDataArrayImpl* a = map->getKey(iter);

                    for (int j = 0; j < a->getSize(); ++j)
                    {
                        objectsOut.pushBack(a->asObject(j));
                    }
                }
            }
        }
        if (baseClass)
        {
            for (int i = hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(&m_derivedFromParent, c); i != -1; i = m_derivedFromParent.getNextIndex(i))
            {
                findTrackedObjectsByBase(m_derivedFromParent.getValue(i)->getName(), baseClass, addStructs, objectsOut);
            }
        }
    }
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase

// @f4 0x1417d3c30
namespace ns_StructArrayImplementation_Object_getAllMemberHandles {
void StructArrayImplementation_Object_getAllMemberHandles(int64_t argument1,int64_t *argument2)

{

  int64_t value1;

  int64_t value2;

  int64_t value3;

  int64_t value4;

  int64_t value5;

  value1 = *argument2 + (int64_t)(int)argument2[1] * 8;

  for (value2 = *(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x20); value2 != 0;

      value2 = *(int64_t *)(value2 + 0x28)) {

    value5 = (int64_t)*(int *)(value2 + 0x48);

    value4 = *(int64_t *)(value2 + 0x40);

    value1 = value1 + value5 * -8;

    value3 = 0;

    if (0 < value5) {

      do {

        *(int64_t *)(value1 + value3 * 8) = value4;

        value3 = value3 + 1;

        value4 = value4 + 0x20;

      } while (value3 < value5);

    }

  }

  return;

}
}   // namespace ns_StructArrayImplementation_Object_getAllMemberHandles

// @f4 0x1417d3c90
namespace ns_hkDataObjectDict_getAllMemberHandles {
void hkDataObjectDict_getAllMemberHandles(int64_t argument1,int64_t *argument2)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;
  int64_t value4;
  int64_t value5;

  value1 = *argument2 + (int64_t)(int)argument2[1] * 8;
  for (value2 = *(int64_t *)(argument1 + 0x10); value2 != 0; value2 = *(int64_t *)(value2 + 0x28)) {
    value5 = (int64_t)*(int *)(value2 + 0x48);
    value4 = *(int64_t *)(value2 + 0x40);
    value1 = value1 + value5 * -8;
    value3 = 0;
    if (0 < value5) {
      do {
        *(int64_t *)(value1 + value3 * 8) = value4;
        value3 = value3 + 1;
        value4 = value4 + 0x20;
      } while (value3 < value5);
    }
  }
  return;
}
}   // namespace ns_hkDataObjectDict_getAllMemberHandles

// @f4 0x1417d3cf0
namespace ns_hkDataClassDict_getAllMemberInfo {
struct Record
{
    uint64_t unk00;
    void* owner;
    uint64_t unk10;
    uint64_t unk18;
};

struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Node* next;
    uint64_t unk30;
    uint64_t unk38;
    Record* records;
    int32_t count;
};

struct Context
{
    Record* records;
    int32_t index;
};

void hkDataClassDict_getAllMemberInfo(Node* head, Context* context)
{
    Record* dest = context->records + context->index;
    Node* current = head;
    while (current != 0)
    {
        int32_t count = current->count;
        Record* source = current->records;
        dest -= count;
        for (int32_t i = 0; i < count; ++i)
        {
            dest[i].unk00 = source[i].unk00;
            dest[i].owner = head;
            dest[i].unk10 = source[i].unk10;
            dest[i].unk18 = source[i].unk18;
        }
        current = current->next;
    }
}
}   // namespace ns_hkDataClassDict_getAllMemberInfo

// @f4 0x1417d3d80
namespace ns_BasicArrayImplementation_unsigned_char_getAllocator {
// src: reasoned - chained pointer 0x20 -> 0x18
void* BasicArrayImplementation_unsigned_char_getAllocator(void* self)
{
    void* inner = *(void**)((char*)self + 0x20);
    return *(void**)((char*)inner + 0x18);
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_getAllocator

// @f4 0x1417d3d90
namespace ns_BasicArrayImplementation_float_getAllocator {
struct Inner {
    uint8_t unk00[0x18];
    void *value;             // 0x18
};

struct Self {
    uint8_t unk00[0x20];
    Inner *inner;   // 0x20
};

void *BasicArrayImplementation_float_getAllocator(Self *self)
{
    return self->inner->value;
}
}   // namespace ns_BasicArrayImplementation_float_getAllocator

// @f4 0x1417d3da0
namespace ns_BasicArrayImplementation_char_getAllocator {
// BasicArrayImplementation_char_getAllocator: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner* inner;  // 20

    void* BasicArrayImplementation_char_getAllocator();
};

void* Object::BasicArrayImplementation_char_getAllocator()
{
    return inner->value;
}
}   // namespace ns_BasicArrayImplementation_char_getAllocator

// @f4 0x1417d3db0
namespace ns_BasicArrayImplementation_hkDataArrayImpl_getAllocator {
// BasicArrayImplementation_hkDataArrayImpl_getAllocator: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner* inner;  // 20

    void* BasicArrayImplementation_hkDataArrayImpl_getAllocator();
};

void* Object::BasicArrayImplementation_hkDataArrayImpl_getAllocator()
{
    return inner->value;
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_getAllocator

// @f4 0x1417d3dc0
namespace ns_BasicArrayImplementation_hkDataObjectImpl_getAllocator {
// BasicArrayImplementation_hkDataObjectImpl_getAllocator: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner* inner;  // 20

    void* BasicArrayImplementation_hkDataObjectImpl_getAllocator();
};

void* Object::BasicArrayImplementation_hkDataObjectImpl_getAllocator()
{
    return inner->value;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_getAllocator

// @f4 0x1417d3dd0
namespace ns_StructArrayImplementation_getAllocator {
// StructArrayImplementation_getAllocator: returns the pointer at +0x18 of the object held at +0x38.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner* inner;  // 38

    void* StructArrayImplementation_getAllocator();
};

void* Object::StructArrayImplementation_getAllocator()
{
    return inner->value;
}
}   // namespace ns_StructArrayImplementation_getAllocator

// @f4 0x1417d3de0
namespace ns_VecArrayImplementation_getAllocator {
// VecArrayImplementation_getAllocator: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner* inner;  // 20

    void* VecArrayImplementation_getAllocator();
};

void* Object::VecArrayImplementation_getAllocator()
{
    return inner->value;
}
}   // namespace ns_VecArrayImplementation_getAllocator

// @f4 0x1417d3df0
namespace ns_hkDataClassDict_getAllocator {
// hkDataClassDict_getAllocator: returns the pointer at +0x18 of the object held at +0x10.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void* hkDataClassDict_getAllocator();
};

void* Object::hkDataClassDict_getAllocator()
{
    return inner->value;
}
}   // namespace ns_hkDataClassDict_getAllocator

// @f4 0x1417d3e00
namespace ns_hkDataObjectDict_getAllocator {
// src: REASONED follows the stored pointers and returns the final field.
uint64_t ReadNestedQwordAt10And10And18(const void* const* fields) {
    const void* const* level1 = static_cast<const void* const*>(fields[2]);
    const uint64_t* level2 = static_cast<const uint64_t*>(level1[2]);
    return level2[3];
}
}   // namespace ns_hkDataObjectDict_getAllocator

// @f4 0x1417d3e10
namespace ns_hkArrayBase_hkDataClassDict_Enum_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClassDict_Enum_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_getCapacity

// @f4 0x1417d3e20
namespace ns_hkArrayBase_hkDataArrayImpl_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataArrayImpl_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_getCapacity

// @f4 0x1417d3e30
namespace ns_hkArrayBase_hkDataClassDict_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClassDict_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_getCapacity

// @f4 0x1417d3e40
namespace ns_hkArrayBase_hkDataObjectDict_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataObjectDict_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_getCapacity

// @f4 0x1417d3e50
namespace ns_hkArrayBase_hkDataObjectImpl_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataObjectImpl_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_getCapacity

// @f4 0x1417d3e60
namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClassDict_Enum_Item_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_getCapacity

// @f4 0x1417d3e70
namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClass_Cinfo_Member_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_getCapacity

// @f4 0x1417d3e80
namespace ns_hkArrayBase_StructArrayImplementation_MemberData_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_StructArrayImplementation_MemberData_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_StructArrayImplementation_MemberData_getCapacity

// @f4 0x1417d3e90
namespace ns_hkArrayBase_hkDataObjectDict_MemberData_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataObjectDict_MemberData_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_MemberData_getCapacity

// @f4 0x1417d3ea0
namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClassDict_MemberInfo_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_getCapacity

// @f4 0x1417d3eb0
namespace ns_hkArrayBase_getCapacity_hkDataObjectDict {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_hkDataObjectDict(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_getCapacity_hkDataObjectDict

// @f4 0x1417d3ec0
namespace ns_hkArrayBase_getCapacity_hkDataObjectDict_2 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_hkDataObjectDict_2(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_getCapacity_hkDataObjectDict_2

// @f4 0x1417d3ed0
namespace ns_hkArrayBase_hkDataClass_MemberInfo_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClass_MemberInfo_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClass_MemberInfo_getCapacity

// @f4 0x1417d3ee0
namespace ns_hkArrayBase_int64_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_int64_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_int64_getCapacity

// @f4 0x1417d3ef0
namespace ns_BasicArrayImplementation_unsigned_char_getClass {
class ByteArrayImplementation;

int BasicArrayImplementation_unsigned_char_getClass(const ByteArrayImplementation*)
{
    return 0;
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_getClass

// @f4 0x1417d3f00
namespace ns_BasicArrayImplementation_float_getClass {
class RealArrayImplementation;

int BasicArrayImplementation_float_getClass(const RealArrayImplementation*)
{
    return 0;
}
}   // namespace ns_BasicArrayImplementation_float_getClass

// @f4 0x1417d3f10
namespace ns_BasicArrayImplementation_char_getClass {
class CstringArrayImplementation;

int BasicArrayImplementation_char_getClass(const CstringArrayImplementation*)
{
    return 0;
}
}   // namespace ns_BasicArrayImplementation_char_getClass

// @f4 0x1417d3f20
namespace ns_BasicArrayImplementation_hkDataArrayImpl_getClass {
class ArrayArrayImplementation;

int BasicArrayImplementation_hkDataArrayImpl_getClass(const ArrayArrayImplementation*)
{
    return 0;
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_getClass

// @f4 0x1417d3f30
namespace ns_BasicArrayImplementation_hkDataObjectImpl_getClass {
class PointerArrayImplementation;

int BasicArrayImplementation_hkDataObjectImpl_getClass(const PointerArrayImplementation*)
{
    return 0;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_getClass

// @f4 0x1417d3f40
namespace ns_ArrayOfTuplesImplementation_getClass {
// Tuple metadata returned by the slot-1 accessor.  src: RTTI
struct TupleHeader {
    uint32_t elementCount;   // 6 selects the handled case
};

// Explicit callback table; the accept entry lives at offset 0x50.  src: RTTI
struct CallbackTable {
    void* slot00;
    void* slot01;
    void* slot02;
    void* slot03;
    void* slot04;
    void* slot05;
    void* slot06;
    void* slot07;
    void* slot08;
    void* slot09;
    void* (*accept)(void* self, void* value);
};

// A consumer whose first member points at its callback table.  src: RTTI
struct TupleConsumer {
    CallbackTable* callbacks;
};

// ArrayOfTuplesImplementation, virtual function slot 6.  src: RTTI
class ArrayOfTuplesImplementation {
public:
    virtual void* slot0();
    virtual TupleHeader* slot1();
    virtual void* slot2();
    virtual void* slot3();
    virtual void* slot4();
    virtual void* slot5();
    void* getClass();

private:
    void* m_ownedNode;
    TupleConsumer* m_consumer;
};

void* hkTypeManager_Type_getTypeName(void* tuple, TupleConsumer* consumer);

void* ArrayOfTuplesImplementation::getClass()
{
    TupleHeader* header = slot1();
    if (header->elementCount == 6) {
        CallbackTable* table = m_consumer->callbacks;
        void* value = hkTypeManager_Type_getTypeName(header, m_consumer);
        return table->accept(m_consumer, value);
    }
    return nullptr;
}
}   // namespace ns_ArrayOfTuplesImplementation_getClass

// @f4 0x1417d3f90
namespace ns_StructArrayImplementation_Object_getClass {
// StructArrayImplementation_Object_getClass: calls virtual function 6 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void StructArrayImplementation_Object_getClass();
};

void Object::StructArrayImplementation_Object_getClass()
{
    inner->Unk06();
}
}   // namespace ns_StructArrayImplementation_Object_getClass

// @f4 0x1417d3fa0
namespace ns_RealArrayView_getClass {
class RealArrayView;

int RealArrayView_getClass(const RealArrayView*)
{
    return 0;
}
}   // namespace ns_RealArrayView_getClass

// @f4 0x1417d3fb0
namespace ns_StructArrayImplementation_getClass {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* StructArrayImplementation_getClass(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_StructArrayImplementation_getClass

// @f4 0x1417d3fc0
namespace ns_VariableIntArrayImplementation_getClass {
class VariableIntArrayImplementation;

int VariableIntArrayImplementation_getClass(const VariableIntArrayImplementation*)
{
    return 0;
}
}   // namespace ns_VariableIntArrayImplementation_getClass

// @f4 0x1417d3fd0
namespace ns_VecArrayImplementation_getClass {
class VecArrayImplementation;

int VecArrayImplementation_getClass(const VecArrayImplementation*)
{
    return 0;
}
}   // namespace ns_VecArrayImplementation_getClass

// @f4 0x1417d3fe0
namespace ns_ArrayOfTuplesImplementation_View_getClass {
typedef uint64_t (*StoredCallback1)();
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t);
uint64_t hkTypeManager_Type_getTypeName(uint64_t);

uint64_t ArrayOfTuplesImplementation_View_getClass(int64_t *argument1)

{
  int64_t value1;
  int *destination2;
  uint64_t value3;

  destination2 = (int *)(*reinterpret_cast<const StoredCallback1*>((*argument1 + 8)))();
  if (*destination2 == 6) {
    value1 = **(int64_t **)(argument1[2] + 0x10);
    value3 = hkTypeManager_Type_getTypeName((uint64_t)(destination2));


    value3 = (*reinterpret_cast<const StoredCallback2*>((value1 + 0x50)))((uint64_t)(*(uint64_t *)(argument1[2] + 0x10)), (uint64_t)(value3));
    return value3;
  }
  return 0;
}
}   // namespace ns_ArrayOfTuplesImplementation_View_getClass

// @f4 0x1417d7020
namespace ns_VariableIntArrayImplementation_setAll_u_int64_int {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
};


void VariableIntArrayImplementation_setAll_u_int64_int(Object* apArg1)
{
    apArg1->vf30();
}
}   // namespace ns_VariableIntArrayImplementation_setAll_u_int64_int

// @f4 0x1417d7030
namespace ns_VecArrayImplementation_setAll_signed_char_int {
class VecArrayImplementation;

void VecArrayImplementation_setAll_signed_char_int(VecArrayImplementation*)
{
}
}   // namespace ns_VecArrayImplementation_setAll_signed_char_int

// @f4 0x1417d7040
namespace ns_VecArrayImplementation_setAll_char_int {
class VecArrayImplementation;

void VecArrayImplementation_setAll_char_int(VecArrayImplementation*)
{
}
}   // namespace ns_VecArrayImplementation_setAll_char_int

// @f4 0x1417d7050
namespace ns_VecArrayImplementation_setAll_u_char_int {
class VecArrayImplementation;

void VecArrayImplementation_setAll_u_char_int(VecArrayImplementation*)
{
}
}   // namespace ns_VecArrayImplementation_setAll_u_char_int

// @f4 0x1417d7060
namespace ns_VecArrayImplementation_setAll_short_int {
class VecArrayImplementation;

void VecArrayImplementation_setAll_short_int(VecArrayImplementation*)
{
}
}   // namespace ns_VecArrayImplementation_setAll_short_int

// @f4 0x1417d7070
namespace ns_VecArrayImplementation_setAll_u_short_int {
class VecArrayImplementation;

void VecArrayImplementation_setAll_u_short_int(VecArrayImplementation*)
{
}
}   // namespace ns_VecArrayImplementation_setAll_u_short_int

// @f4 0x1417d7080
namespace ns_VecArrayImplementation_setAll_int_int {
class VecArrayImplementation;

void VecArrayImplementation_setAll_int_int(VecArrayImplementation*)
{
}
}   // namespace ns_VecArrayImplementation_setAll_int_int

// @f4 0x1417d7090
namespace ns_VecArrayImplementation_setAll_u_int_int {
class VecArrayImplementation;

void VecArrayImplementation_setAll_u_int_int(VecArrayImplementation*)
{
}
}   // namespace ns_VecArrayImplementation_setAll_u_int_int

// @f4 0x1417d70a0
namespace ns_VecArrayImplementation_setAll_float_int {
namespace hkString
{
    void memCpy(void* dst, const void* src, int nbytes);
}

namespace hkTypeManager
{
    struct Type;
}

// Tuple size of an element type: the type's field at +0x10 when its tag (+0x00) is 9, otherwise -1.
int hkTypeManager_Type_getTupleSize(hkTypeManager::Type* type);

// hkDataWorldDict (Havok/Common/Serialize/Data/Dict/hkDataObjectDict.h): the dictionary that owns the array and
// allocates its storage. Only its start is known; the allocator pointer is what this function reads.
struct hkDataWorldDict
{
    void* vtable;                                   // 0x00
    unsigned short m_externalReferenceCount;        // 0x08  decremented by removeExternalReference
    unsigned short unk0A;                           // 0x0A
    int m_referenceCount;                           // 0x0C
    void* unk10;                                    // 0x10
    hkMemoryAllocator* m_allocator;                 // 0x18
};

// hkDataArrayImpl: the array interface of the data dictionaries (hkDataRefCounted with the two reference counts,
// then 38 more virtuals in the game's vtable; setAll(const float*, int) is its slot 28). The reference counts
// are all this function needs of it.
class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();

    unsigned short m_externalReferenceCount;        // 0x08
    unsigned short unk0A;                           // 0x0A
    int m_referenceCount;                           // 0x0C
};

// src: PC_PDB_2019 0x1417d70a0
class VecArrayImplementation : public hkDataArrayImpl
{
public:
    hkArrayBase<float> m_data;                      // 0x10
    hkDataWorldDict* m_world;                       // 0x20
    hkTypeManager::Type* m_type;                    // 0x28

    virtual void setAll(const float* data, int size);
};

// Replaces the array's contents with size tuples of floats (tupleSize floats each), copied from data. New elements
// are zero filled first: the inlined _setSize reserves (doubling the capacity) and appends the default value.
// src: PC_PDB_2019 0x1417d70a0
void VecArrayImplementation::setAll(const float* data, int size)
{
    const int tupleSize = hkTypeManager_Type_getTupleSize(m_type);

    // Q14: the element count is spelled out at both uses. With a named count the compiler keeps the capacity in
    // edx and loads the allocator only after the cmovl of the inlined reserve (the original: ecx, loads first).
    m_data._setSize(*m_world->m_allocator, tupleSize * size, 0.0f);
    hkString::memCpy(m_data.begin(), data, tupleSize * size * sizeof(float));
}
}   // namespace ns_VecArrayImplementation_setAll_float_int

// @f4 0x1417d7150
namespace ns_VecArrayImplementation_setAll_hkBool_int {
class VecArrayImplementation;

void VecArrayImplementation_setAll_hkBool_int(VecArrayImplementation*)
{
}
}   // namespace ns_VecArrayImplementation_setAll_hkBool_int

// @f4 0x1417d7160
namespace ns_VecArrayImplementation_setAll_hkHalf_int {
class VecArrayImplementation;

void VecArrayImplementation_setAll_hkHalf_int(VecArrayImplementation*)
{
}
}   // namespace ns_VecArrayImplementation_setAll_hkHalf_int

// @f4 0x1417d7170
namespace ns_VecArrayImplementation_setAll_int64_int {
class VecArrayImplementation;

void VecArrayImplementation_setAll_int64_int(VecArrayImplementation*)
{
}
}   // namespace ns_VecArrayImplementation_setAll_int64_int

// @f4 0x1417d7180
namespace ns_VecArrayImplementation_setAll_u_int64_int {
class VecArrayImplementation;

void VecArrayImplementation_setAll_u_int64_int(VecArrayImplementation*)
{
}
}   // namespace ns_VecArrayImplementation_setAll_u_int64_int

// @f4 0x1417d7190
namespace ns_ArrayOfTuplesImplementation_View_setAll_u_char_int {
struct VirtualObject;

struct Vtable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void (*unk90)(VirtualObject* self, uint32_t value, uint8_t code);
};

struct VirtualObject {
    Vtable* vtable;
};

struct Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    VirtualObject* unk18;
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    Inner* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

void ArrayOfTuplesImplementation_View_setAll_u_char_int(Container* container, uint8_t* data, int count)
{
    uint32_t offset = 0;
    int64_t i = 0;
    while (i < count) {
        VirtualObject* vobj = container->unk10->unk18;
        vobj->vtable->unk90(vobj, container->unk18 + offset, data[i]);
        ++i;
        ++offset;
    }
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setAll_u_char_int

// @f4 0x1417d7210
namespace ns_ArrayOfTuplesImplementation_View_setAll_int_int {
// src: reasoned (the backing array: Set in slot 18)
class Backing
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Set(int32_t index, int32_t value); // slot 18
};

// src: reasoned
struct Impl
{
    uint8_t            unk00[0x18];
    Backing* backing; // 0x18
};

// src: RTTI (ArrayOfTuplesImplementation::View)
struct ArrayOfTuplesView
{
    void ArrayOfTuplesImplementation_View_setAll_int_int(const int32_t* values, int32_t count);

    uint8_t         unk00[0x10];
    Impl* impl;  // 0x10
    int32_t         start; // 0x18
};

// Virtual slot 32: writes the values into the view's range of the backing array.
void ArrayOfTuplesView::ArrayOfTuplesImplementation_View_setAll_int_int(const int32_t* values, int32_t count)
{
    for (int32_t i = 0; i < count; ++i)
    {
        impl->backing->Set(start + i, values[i]);
    }
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setAll_int_int

// @f4 0x1417d7290
namespace ns_ArrayOfTuplesImplementation_View_setAll_float_int {
// The object that receives one value per tuple.  The called entry is vtable
// slot 16 (offset 0x80).  src: reasoned name
class TupleSink {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void SetValue(int32_t index, float value);
};

// The implementation object behind a tuple view; its +0x18 member is the sink.
// src: reasoned name
struct TupleImpl {
    uint8_t m_pad[0x18];
    TupleSink* m_sink;  // +0x18
};

// The tuple view, whose 29th virtual function (slot 28) is below.
// src: RTTI (ArrayOfTuplesImplementation::View)
class View {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void SetValues(const float* values, int32_t count);

    uint8_t m_pad[0x08];
    TupleImpl* m_impl;  // +0x10
    int32_t m_base;     // +0x18
};

// Writes count values through the tuple sink, starting at the view's base index.
// src: reasoned name
void View::SetValues(const float* values, int32_t count)
{
    for (int32_t i = 0; i < count; ++i) {
        TupleSink* sink = m_impl->m_sink;
        sink->SetValue(m_base + i, values[i]);
    }
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setAll_float_int

// @f4 0x1417d7310
namespace ns_hkDataArrayImpl_setAll_signed_char_int {
class hkDataArrayImpl
{
public:
    virtual void setAll(unsigned char const* p, int n);
};

// src: PC_PDB_2019 0x1417d7310
void hkDataArrayImpl::setAll(unsigned char const* p, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_signed_char_int

// @f4 0x1417d7320
namespace ns_hkDataArrayImpl_setAll_char_int {
class hkDataArrayImpl
{
public:
    virtual void setAll(char const* p, int n);
};

// src: PC_PDB_2019 0x1417d7320
void hkDataArrayImpl::setAll(char const* p, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_char_int

// @f4 0x1417d7330
namespace ns_hkDataArrayImpl_setAll_u_char_int {
class hkDataArrayImpl
{
public:
    virtual void setAll(unsigned short const* p, int n);
};

// src: PC_PDB_2019 0x1417d7330
void hkDataArrayImpl::setAll(unsigned short const* p, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_u_char_int

// @f4 0x1417d7340
namespace ns_hkDataArrayImpl_setAll_short_int {
class hkDataArrayImpl
{
public:
    virtual void setAll(short const* p, int n);
};

// src: PC_PDB_2019 0x1417d7340
void hkDataArrayImpl::setAll(short const* p, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_short_int

// @f4 0x1417d7350
namespace ns_hkDataArrayImpl_setAll_u_short_int {
class hkDataArrayImpl
{
public:
    virtual void setAll(unsigned int const* p, int n);
};

// src: PC_PDB_2019 0x1417d7350
void hkDataArrayImpl::setAll(unsigned int const* p, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_u_short_int

// @f4 0x1417d7360
namespace ns_hkDataArrayImpl_setAll_int_int {
class hkDataArrayImpl
{
public:
    virtual void setAll(int const* p, int n);
};

// src: PC_PDB_2019 0x1417d7360
void hkDataArrayImpl::setAll(int const* p, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_int_int

// @f4 0x1417d7370
namespace ns_hkDataArrayImpl_setAll_u_int_int {
// src: PC_PDB_2019 (hkBool), 1 byte
class hkBool {
public:
    uint8_t m_bValue;
};

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const hkBool* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7370
void hkDataArrayImpl::setAll(const hkBool* apValues, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_u_int_int

// @f4 0x1417d7380
namespace ns_hkDataArrayImpl_setAll_float_int {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const float* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7380
void hkDataArrayImpl::setAll(const float* apValues, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_float_int

// @f4 0x1417d7390
namespace ns_hkDataArrayImpl_setAll_hkBool_int {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const __int64* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7390
void hkDataArrayImpl::setAll(const __int64* apValues, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_hkBool_int

// @f4 0x1417d73a0
namespace ns_hkDataArrayImpl_setAll_hkHalf_int {
// src: PC_PDB_2019 (hkHalf), 2 bytes
class hkHalf {
public:
    uint16_t m_uiValue;
};

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const hkHalf* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d73a0
void hkDataArrayImpl::setAll(const hkHalf* apValues, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_hkHalf_int

// @f4 0x1417d73b0
namespace ns_hkDataArrayImpl_setAll_int64_int {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const unsigned __int64* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d73b0
void hkDataArrayImpl::setAll(const unsigned __int64* apValues, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_int64_int

// @f4 0x1417d73c0
namespace ns_hkDataArrayImpl_setAll_u_int64_int {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const unsigned __int64* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d73c0
void hkDataArrayImpl::setAll(const unsigned __int64* apValues, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_u_int64_int

// @f4 0x1417d73d0
namespace ns_ArrayArrayImplementation_setArray {
// hkDataRefCounted: base with vtable and reference count  // src: PDB 1.10.155
class hkDataRefCounted {
public:
    void *__vtable;
    char pad_8[4];
    int32_t m_count;  // offset 0xC
};

// hkDataArrayImpl: array of pointers  // src: PDB 1.10.155
class hkDataArrayImpl : public hkDataRefCounted {
public:
    hkDataArrayImpl **m_data;  // offset 0x10
};

// BasicArrayImplementation<hkDataArrayImpl*> base  // src: PDB 1.10.155
class BasicArrayImplementation_hkDataArrayImpl {
public:
    void *__vtable;
    char pad_8[4];
    int32_t m_count;
    hkDataArrayImpl **m_data;  // offset 0x10
};

// ArrayArrayImplementation  // src: PDB 1.10.155
class ArrayArrayImplementation : public BasicArrayImplementation_hkDataArrayImpl {
public:
    void __fastcall setArray(int index, hkDataArrayImpl *impl);
};

// ArrayArrayImplementation::setArray  // src: PDB 1.10.155
void __fastcall ArrayArrayImplementation::setArray(int index, hkDataArrayImpl *impl)
{
    if (impl != nullptr)
        ++impl->m_count;
    hkDataArrayImpl *old = this->m_data[index];
    if (old != nullptr)
    {
        if (--old->m_count == 0)
        {
            void (**vtable)(hkDataRefCounted *, int) = (void (**)(hkDataRefCounted *, int))old->__vtable;
            vtable[0](old, 1);
        }
    }
    this->m_data[index] = impl;
}
}   // namespace ns_ArrayArrayImplementation_setArray

// @f4 0x1417d7430
namespace ns_ArrayOfTuplesImplementation_setArray {
class hkDataClassImpl;
class hkDataObjectImpl;
class hkDataWorld;
class hkDataWorldDict;
class hkHalf;
class hkBool;
struct hkResult;
struct hkStridedBasicArray;

// src: PDB 1.10.155 for the type names. The subtype names describe the values copied below.
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER
    };

    struct Type
    {
        SubType m_subType;
    };
};

// src: RTTI and the reference-counted base layout.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

private:
    mutable int m_count;
    mutable int m_externalCount;
};

// src: PDB 1.10.155 for the accessors and mutators.
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual const hkTypeManager::Type* getType() const;
    virtual const hkDataClassImpl* getClass() const;
    virtual hkDataWorld* getWorld() const;
    virtual int getSize() const;
    virtual void clear();
    virtual void reserve(int size);
    virtual void setSize(int size);
    virtual const float* asVec(int index) const;
    virtual void setVec(int index, const float* value);
    virtual hkHalf asHalf(int index) const;
    virtual void setHalf(int index, hkHalf value);
    virtual hkResult asStridedBasicArray(hkStridedBasicArray& array);

    virtual const char* asString(int index) const;
    virtual void setString(int index, const char* value);
    virtual float asReal(int index) const;
    virtual void setReal(int index, float value);
    virtual int asInt(int index) const;
    virtual void setInt(int index, int value);
    virtual int64_t asInt64(int index) const;
    virtual void setInt64(int index, int64_t value);
    virtual hkDataObjectImpl* asObject(int index) const;
    virtual void setObject(int index, hkDataObjectImpl* value);
    virtual hkDataArrayImpl* asArray(int index) const;
    virtual void setArray(int index, hkDataArrayImpl* source);

    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const;
    virtual void setAll(const signed char* values, int size);
    virtual void setAll(const char* values, int size);
    virtual void setAll(const unsigned char* values, int size);
    virtual void setAll(const short* values, int size);
    virtual void setAll(const unsigned short* values, int size);
    virtual void setAll(const int* values, int size);
    virtual void setAll(const unsigned int* values, int size);
    virtual void setAll(const int64_t* values, int size);
    virtual void setAll(const uint64_t* values, int size);
    virtual void setAll(const float* values, int size);
    virtual void setAll(const hkBool* values, int size);
    virtual void setAll(const hkHalf* values, int size);
    virtual void reservedArraySlot();
    virtual int getUnderlyingIntegerSize() const;
};

// src: PC_PDB_2019 0x1417d7430 for the tuple array layout.
struct ArrayOfTuplesImplementation : public hkDataArrayImpl
{
    virtual void setArray(int idx, hkDataArrayImpl* src);

    hkDataWorldDict* m_world;
    hkDataArrayImpl* m_impl;
    int m_tupleCount;
    ArrayOfTuplesImplementation* m_swizzle;
};

// src: PC_PDB_2019 0x1417d7430
void ArrayOfTuplesImplementation::setArray(int idx, hkDataArrayImpl* src)
{
    // Q14: Keep a reference to the tuple width for the start calculation and the loop bounds.
    const int& tupleCount = m_tupleCount;
    // Q14: Use the same local for the incoming tuple index and each element loop.
    int element = idx;
    const int tupleStart = tupleCount * element;
    const int subtype = src->getType()->m_subType;
    switch (subtype)
    {
    case hkTypeManager::SUB_TYPE_BYTE:
        for (element = 0; element < tupleCount; ++element)
        {
            const int value = src->asInt(element);
            m_impl->setInt(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_REAL:
        for (element = 0; element < tupleCount; ++element)
        {
            const float value = src->asReal(element);
            m_impl->setReal(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_CLASS:
        for (element = 0; element < tupleCount; ++element)
        {
            hkDataObjectImpl* value = src->asObject(element);
            m_impl->setObject(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_CSTRING:
        for (element = 0; element < tupleCount; ++element)
        {
            const char* value = src->asString(element);
            m_impl->setString(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_POINTER:
        for (element = 0; element < tupleCount; ++element)
        {
            hkDataObjectImpl* value = src->asObject(element);
            m_impl->setObject(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_INT:
        for (element = 0; element < tupleCount; ++element)
        {
            if (src->getUnderlyingIntegerSize() == 0)
            {
                const int value = src->asInt(element);
                m_impl->setInt(tupleStart + element, value);
            }
            else
            {
                const int64_t value = src->asInt64(element);
                m_impl->setInt64(tupleStart + element, value);
            }
        }
        break;

    default:
        break;
    }
}
}   // namespace ns_ArrayOfTuplesImplementation_setArray

// @f4 0x1417d7650
namespace ns_ArrayOfTuplesImplementation_View_setArray {
// src: reasoned; the object the view forwards to
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24(int index, void* value);
};

struct Owner {
    char unk00[0x18];
    Target* target;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 24 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setArray(const View* view, int index, void* value)
{
    view->owner->target->Slot24(index + view->base, value);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setArray

// @f4 0x1417d7670
namespace ns_hkDataArrayImpl_setArray {
// src: PC_PDB_2019 (hkHalf), 2 bytes
class hkHalf {
public:
    uint16_t m_uiValue;
};

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setHalf(int index, hkHalf val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7670
void hkDataArrayImpl::setHalf(int index, hkHalf val)
{
}
}   // namespace ns_hkDataArrayImpl_setArray

// @f4 0x1417d7680
namespace ns_VariableIntArrayImplementation_setHalf {
// VariableIntArrayImplementation, virtual function slot 26: writes one element of the array this
// object holds data for, and says nothing back. The index is signed and is not checked, so the
// caller is trusted to stay inside the array; the element count is left alone, which is why this is
// a write into an array that already exists rather than an append.
// src: RTTI (VariableIntArrayImplementation, virtual function slot 26)
// The slot was measured, not taken: this address is the entry 26 slots into the table at
// 0x142dc7fc8, and the complete object locator in the slot before that table names the same class
// (its type descriptor reads ".?AUVariableIntArrayImplementation@@", so the class is a struct). The
// entry holds this address itself rather than a thunk. Nothing in the image words the operation - the
// only symbols for this class are its vtable and its descriptor - so the member keeps its
// placeholder name.

// What the caller hands over to be stored: one value. Only this field is read.
struct ShortValue
{
    uint16_t value;
};

// The array, as far as this write reaches: the data pointer, and nothing else. The bytes before it
// are not touched here, so they stay unnamed.
struct VariableIntArrayImplementation
{
    uint8_t unknown00[0x20];   // +0x00
    int* elements;             // +0x20

    void setHalf(int index, ShortValue value);
};

// Puts value into the element at index.
void VariableIntArrayImplementation::setHalf(int index, ShortValue value)
{
    elements[index] = value.value;
}
}   // namespace ns_VariableIntArrayImplementation_setHalf

// @f4 0x1417d7690
namespace ns_hkDataArrayImpl_setHalf {
// src: PC_PDB_2019 (hkHalf), 2 bytes
class hkHalf {
public:
    uint16_t m_uiValue;
};

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setHalf(int index, hkHalf val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7690
void hkDataArrayImpl::setHalf(int index, hkHalf val)
{
}
}   // namespace ns_hkDataArrayImpl_setHalf

// @f4 0x1417d76a0
namespace ns_ArrayOfTuplesImplementation_setImpl {
struct Cls;

struct RefCounted {
    virtual void Release(int flag);
    uint8_t unk08[4];
    long refCount;
};

struct Cls {
    uint8_t unk00[0x18];
    RefCounted* ptr18;
};

extern "C" void ArrayOfTuplesImplementation_setImpl(Cls* self, RefCounted* obj)
{
    if (obj != nullptr) {
        ++obj->refCount;
    }
    RefCounted* old = self->ptr18;
    if (old != nullptr) {
        if (--old->refCount == 0) {
            old->Release(1);
        }
    }
    self->ptr18 = obj;
}
}   // namespace ns_ArrayOfTuplesImplementation_setImpl

// @f4 0x1417d76f0
namespace ns_ByteArrayImplementation_setInt64 {
// src: reasoned layout: an element array at +0x10
struct Array {
    void* unk00;  // 00
    void* unk08;  // 08
    unsigned char* elements;  // 10
};

// src: reasoned; stores byte i. Name unknown.
void ByteArrayImplementation_setInt64(Array* array, int i, unsigned char value)
{
    array->elements[i] = value;
}
}   // namespace ns_ByteArrayImplementation_setInt64

// @f4 0x1417d7700
namespace ns_VariableIntArrayImplementation_setInt64 {
struct IndexedPointerTable {
    uint8_t unk00[0x18];
    int32_t state;
    uint8_t unk1C[0x14];
    void** entries;
    uint8_t unk38[0x08];
    uint8_t dirty;
};

void VariableIntArrayImplementation_reallocateArray(IndexedPointerTable* table);

void VariableIntArrayImplementation_setInt64(IndexedPointerTable* table, int index, void* value)
{
    IndexedPointerTable& ref = *table;
    if (ref.state != 1)
        VariableIntArrayImplementation_reallocateArray(table);
    ref.dirty = 1;
    void*** slot = &ref.entries;
    size_t offset = static_cast<size_t>(static_cast<int64_t>(index));
    (*slot)[offset] = value;
}
}   // namespace ns_VariableIntArrayImplementation_setInt64

// @f4 0x1417d7740
namespace ns_ArrayOfTuplesImplementation_View_setInt64 {
// src: reasoned; the object the view forwards to
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20(int index, void* value);
};

struct Owner {
    char unk00[0x18];
    Target* target;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 20 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setInt64(const View* view, int index, void* value)
{
    view->owner->target->Slot20(index + view->base, value);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setInt64

// @f4 0x1417d7760
namespace ns_hkDataArrayImpl_setInt64 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setInt64(int index, __int64 val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7760
void hkDataArrayImpl::setInt64(int index, __int64 val)
{
}
}   // namespace ns_hkDataArrayImpl_setInt64

// @f4 0x1417d7770
namespace ns_ByteArrayImplementation_setInt {
// src: reasoned layout: an element array at +0x10
struct Array {
    void* unk00;  // 00
    void* unk08;  // 08
    unsigned char* elements;  // 10
};

// src: reasoned; stores byte i (a second accessor). Name unknown.
void ByteArrayImplementation_setInt(Array* array, int i, unsigned char value)
{
    array->elements[i] = value;
}
}   // namespace ns_ByteArrayImplementation_setInt

// @f4 0x1417d7780
namespace ns_VariableIntArrayImplementation_setInt {
class DispatchInterface_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke(uint64_t, int64_t) = 0;
};

uint64_t VariableIntArrayImplementation_setInt(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
        *reinterpret_cast<uint32_t*>(value2 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 4)) = static_cast<uint32_t>(arg3);
        *reinterpret_cast<uint8_t*>(arg1 + 0x40) = 1;
        return value2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_2a*>(arg1)->Invoke(arg2, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))));
    *reinterpret_cast<uint8_t*>(arg1 + 0x40) = 1;
    return callResult1;
}
}   // namespace ns_VariableIntArrayImplementation_setInt

// @f4 0x1417d77c0
namespace ns_ArrayOfTuplesImplementation_View_setInt {
// src: reasoned; the object the view forwards to
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18(int index, void* value);
};

struct Owner {
    char unk00[0x18];
    Target* target;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 18 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setInt(const View* view, int index, void* value)
{
    view->owner->target->Slot18(index + view->base, value);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setInt

// @f4 0x1417d77e0
namespace ns_hkDataArrayImpl_setInt {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setInt(int index, int val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d77e0
void hkDataArrayImpl::setInt(int index, int val)
{
}
}   // namespace ns_hkDataArrayImpl_setInt

// @f4 0x1417d77f0
namespace ns_hkDataClassDict_setMemberDefault {
struct hkDataClassDict
{
    uint8_t pad0[0x40];
    void* m40;
    int m48;
};

struct Object2
{
    void* m0;
};

void hkDataClassDict_setMemberDefault(hkDataClassDict* apThis, void* name, void* valuePtr)
{
    int value7;
    int value;
    __int64 value2;
    void* value3;
    int cur;
    __int64 cur2;
    Object2* cur3;
    void* value8;
    value = apThis->m48 - 1;
    value2 = (__int64)value;
    value3 = (uint8_t*)apThis->m40 + (value2 << 5);
    if (value >= 0)
    {
        cur = value;
        cur2 = value2;
        cur3 = (Object2*)value3;
        do
        {
            if ((void*)cur3->m0 == (void*)name)
            {
                value7 = cur;
                goto L_35;
            }
            cur = cur - 1;
            cur2 = cur2 - 1;
            cur3 = (Object2*)((uint8_t*)cur3 - 0x20);
        } while ((cur2) >= 0);
    }
    value7 = -1;
L_35: ;
    value8 = apThis->m40;
    (*(void**)((uint8_t*)value8 + ((__int64)value7 << 5) + 0x18)) = valuePtr;
}
}   // namespace ns_hkDataClassDict_setMemberDefault

// @f4 0x1417d7840
namespace ns_PointerArrayImplementation_setObject {
struct Counted {
    virtual ~Counted();

    uint32_t unk08;
    uint32_t refCount;
};

struct Array {
    uint8_t unk00[0x10];
    Counted** items;
};

// Stores a counted object at the index, taking a reference to it and dropping the old one.
void PointerArrayImplementation_setObject(Array* array, int32_t index, Counted* object)
{
    if (object)
        ++object->refCount;
    Counted* old = array->items[index];
    if (old && --old->refCount == 0)
        delete old;
    array->items[index] = object;
}
}   // namespace ns_PointerArrayImplementation_setObject

// @f4 0x1417d78a0
namespace ns_StructArrayImplementation_setObject {
struct Entry {
    void* key;
    void* target;
};

struct Value {
    void* a;
    void* b;
    Value() {}
    Value(const Value& o) : a(o.a), b(o.b) {}
};

struct Visitor {
    virtual void Delete(uint32_t flags);
    virtual void v1();
    virtual void v2();
    virtual Value Get(void* key);

    uint32_t pad08;
    int32_t refCount;
};

void hkDataArrayImpl_set(void* target, uint32_t id, const Value& value);

class StructArrayImplementation {
public:
    char pad00[0x10];
    Entry* entries;
    int32_t count;

    void StructArrayImplementation_setObject(uint32_t id, Visitor* visitor);
};

void StructArrayImplementation::StructArrayImplementation_setObject(uint32_t id, Visitor* visitor)
{
    ++visitor->refCount;
    for (int i = 0; i < count; ++i) {
        Entry* e = &entries[i];
        hkDataArrayImpl_set(e->target, id, visitor->Get(e->key));
    }
    if (--visitor->refCount == 0)
        visitor->Delete(1);
}
}   // namespace ns_StructArrayImplementation_setObject

// @f4 0x1417d7950
namespace ns_ArrayOfTuplesImplementation_View_setObject {
// src: reasoned; the object the view forwards to
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22(int index, void* value);
};

struct Owner {
    char unk00[0x18];
    Target* target;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 22 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setObject(const View* view, int index, void* value)
{
    view->owner->target->Slot22(index + view->base, value);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setObject

// @f4 0x1417d7970
namespace ns_hkDataArrayImpl_setObject {
class hkDataObjectImpl;

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setObject(int index, hkDataObjectImpl* val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7970
void hkDataArrayImpl::setObject(int index, hkDataObjectImpl* val)
{
}
}   // namespace ns_hkDataArrayImpl_setObject

// @f4 0x1417d7980
namespace ns_hkDataClassDict_setParent {
struct Parent
{
    virtual ~Parent();
    int state;
    int references;
};
struct Node
{
    virtual ~Node();
    void* type;
    void* name;
    void* members;
    void* defaults;
    Parent* parent;
    void hkDataClassDict_setParent(Parent* replacement);
};
// src: New Vegas Havok reference-counted parent assignment.
void Node::hkDataClassDict_setParent(Parent* replacement)
{
    if (replacement)
        ++replacement->references;
    Parent* previous = parent;
    if (previous && --previous->references == 0)
        delete previous;
    parent = replacement;
}
}   // namespace ns_hkDataClassDict_setParent

// @f4 0x1417d79d0
namespace ns_RealArrayImplementation_setReal {
// src: reasoned layout: an element array at +0x10
struct Array {
    void* unk00;  // 00
    void* unk08;  // 08
    float* elements;  // 10
};

// src: reasoned; stores float element i. Name unknown.
void RealArrayImplementation_setReal(Array* array, int i, float value)
{
    array->elements[i] = value;
}
}   // namespace ns_RealArrayImplementation_setReal

// @f4 0x1417d79e0
namespace ns_RealArrayView_setReal {
// src: reasoned layout: an element array at +0x18
struct Array {
    void* unk00;  // 00
    void* unk08;  // 08
    void* unk10;  // 10
    float* elements;  // 18
};

// src: reasoned; stores float element i. Name unknown.
void RealArrayView_setReal(Array* array, int i, float value)
{
    array->elements[i] = value;
}
}   // namespace ns_RealArrayView_setReal

// @f4 0x1417d79f0
namespace ns_ArrayOfTuplesImplementation_View_setReal {
// src: reasoned; the object the view forwards to
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16(int index, float value);
};

struct Owner {
    char unk00[0x18];
    Target* target;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 16 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setReal(const View* view, int index, float value)
{
    view->owner->target->Slot16(index + view->base, value);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setReal

// @f4 0x1417d7a10
namespace ns_hkDataArrayImpl_setReal {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setReal(int index, float val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7a10
void hkDataArrayImpl::setReal(int index, float val)
{
}
}   // namespace ns_hkDataArrayImpl_setReal

// @f4 0x1417d7a20
namespace ns_BasicArrayImplementation_unsigned_char_setSize {
// Resizes the owner's byte array (+0x10) to n, zero-filling new entries, using the allocator its context (+0x20)
// keeps at +0x18. src: Havok (hkArrayBase<T>::_setSize(alloc, n, fill)); the owner's real name is unknown.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::construct with a fill value)
template <class T>
inline void Construct(T* p, int n, const T& fill)
{
    for (int i = 0; i < n; ++i)
        p[i] = fill;
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1417d7a20
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase1417d7a20<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    Construct(m_data + m_size, n - m_size, fill);
    m_size = n;
}

struct Context
{
    char unk00[0x18];
    hkMemoryAllocator* allocator;   // 18
};

struct Owner
{
    void Resize(int n);

    char unk00[0x10];
    hkArrayBase1417d7a20<uint8_t> values;   // 10
    Context* context;              // 20
};

void Owner::Resize(int n)
{
    values._setSize(*context->allocator, n, 0);
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_setSize

// @f4 0x1417d7aa0
namespace ns_BasicArrayImplementation_float_setSize {
// Resizes the owner's 32-bit array (+0x10) to n, zero-filling new entries, using the allocator its context (+0x20)
// keeps at +0x18. src: Havok (hkArrayBase<T>::_setSize(alloc, n, fill)); the owner's real name is unknown.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::construct with a fill value)
template <class T>
inline void Construct(T* p, int n, const T& fill)
{
    for (int i = 0; i < n; ++i)
        p[i] = fill;
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1417d7aa0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase1417d7aa0<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    Construct(m_data + m_size, n - m_size, fill);
    m_size = n;
}

struct Context
{
    char unk00[0x18];
    hkMemoryAllocator* allocator;   // 18
};

struct Owner
{
    void Resize(int n);

    char unk00[0x10];
    hkArrayBase1417d7aa0<uint32_t> values;  // 10
    Context* context;              // 20
};

void Owner::Resize(int n)
{
    values._setSize(*context->allocator, n, 0);
}
}   // namespace ns_BasicArrayImplementation_float_setSize

// @f4 0x1417d7b20
namespace ns_BasicArrayImplementation_char_setSize {
struct Array
{
    uint64_t* data;
    int32_t count;
    int32_t capacityAndFlags;
};

struct AllocatorHolder
{
    uint8_t unknown000[0x18];
    void* allocator;
};

struct Object
{
    uint8_t unknown000[0x10];
    Array array;
    AllocatorHolder* holder;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* allocator, Array* array, int32_t requiredCapacity, int32_t elementSize);

void BasicArrayImplementation_char_setSize(Object* object, int32_t count)
{
    Array* array = &object->array;
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < count) {
        int32_t required = count;
        int32_t doubled = capacity + capacity;
        if (count < doubled) required = doubled;
        uint32_t amount;
        void* allocator = object->holder->allocator;
        hkArrayUtil_reserve(&amount, allocator, array, required, 8);
    }
    int32_t oldCount = array->count;
    int32_t delta = count - oldCount;
    uint64_t* dest = array->data + oldCount;
    for (int32_t i = 0; i < delta; ++i)
        dest[i] = 0;
    array->count = count;
}
}   // namespace ns_BasicArrayImplementation_char_setSize

// @f4 0x1417d7ba0
namespace ns_BasicArrayImplementation_hkDataArrayImpl_setSize {
struct Array
{
    uint64_t* data;
    int32_t count;
    int32_t capacityAndFlags;
};

struct AllocatorHolder
{
    uint8_t unknown000[0x18];
    void* allocator;
};

struct Object
{
    uint8_t unknown000[0x10];
    Array array;
    AllocatorHolder* holder;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* allocator, Array* array, int32_t requiredCapacity, int32_t elementSize);

void BasicArrayImplementation_hkDataArrayImpl_setSize(Object* object, int32_t count)
{
    Array* array = &object->array;
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < count) {
        int32_t required = count;
        int32_t doubled = capacity + capacity;
        if (count < doubled) required = doubled;
        uint32_t amount;
        void* allocator = object->holder->allocator;
        hkArrayUtil_reserve(&amount, allocator, array, required, 8);
    }
    int32_t oldCount = array->count;
    int32_t delta = count - oldCount;
    uint64_t* dest = array->data + oldCount;
    for (int32_t i = 0; i < delta; ++i)
        dest[i] = 0;
    array->count = count;
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_setSize

// @f4 0x1417d7c20
namespace ns_BasicArrayImplementation_hkDataObjectImpl_setSize {
// Havok growable array base; the low 30 bits of m_capacityAndFlags hold the
// element capacity. // src: PDB 1.10.155
struct hkArrayBaseImpl {
	void** m_data;             // +0x00
	int m_size;                // +0x08
	int m_capacityAndFlags;    // +0x0c
};

struct hkResult {
	uint32_t code;
};

// hkArrayUtil::_reserve  // src: PDB 1.10.155
void hkArrayUtil_reserve(hkResult* result, void* allocator, void** ppData, uint32_t capacity, uint32_t itemSize);

struct WorldImpl {
	char pad[0x18];
	void* m_allocator;         // +0x18
};

struct BasicArrayImplementationImpl {
	char pad[0x10];
	hkArrayBaseImpl m_data;    // +0x10
	WorldImpl* m_world;        // +0x20
};

// BasicArrayImplementation<hkDataObjectImpl*>::setSize  // src: PDB 1.10.155
void BasicArrayImplementation_hkDataObjectImpl_setSize(BasicArrayImplementationImpl* thisPtr, int size)
{
	hkArrayBaseImpl* p_m_data = &thisPtr->m_data;
	int capacity = p_m_data->m_capacityAndFlags & 0x3FFFFFFF;
	if (capacity < size)
	{
		int doubled = capacity + capacity;
		int newCapacity = size;
		if (size < doubled)
			newCapacity = doubled;
		hkResult result;
		hkArrayUtil_reserve(&result, thisPtr->m_world->m_allocator, (void**)p_m_data, newCapacity, 8);
	}
	int oldSize = p_m_data->m_size;
	int added = size - oldSize;
	void** destination = p_m_data->m_data + oldSize;
	for (int i = 0; i < added; ++i)
		destination[i] = nullptr;
	p_m_data->m_size = size;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_setSize

// @f4 0x1417d7ca0
namespace ns_ArrayArrayImplementation_setSize {
// src: PC_PDB_2019 0x1417d7ca0

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}
    unsigned short m_memSize;
    unsigned short m_flags;
    mutable int m_count;

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }
};

class hkDataArrayImpl : public hkDataRefCounted
{
};

struct hkDataWorldDict
{
    char m_pad[0x18];
    hkMemoryAllocator* m_allocator;
};

template <class T>
struct BasicArrayImplementation : public hkDataRefCounted
{
    hkArrayBase<T> m_data;       // +0x10
    hkDataWorldDict* m_world;    // +0x20

    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void setSize(int n) {}
};

struct ArrayArrayImplementation : public BasicArrayImplementation<hkDataArrayImpl*>
{
    void* m_extra;               // +0x28 (size 48)
    virtual void setSize(int n);
};

void ArrayArrayImplementation::setSize(int n)
{
    int sz = m_data.getSize();
    if (n < sz)
    {
        for (int i = n; i < m_data.getSize(); ++i)
        {
            if (m_data[i])
            {
                m_data[i]->removeReference();
            }
        }
    }
    m_data._setSize(*m_world->m_allocator, n, (hkDataArrayImpl*)0);
}
}   // namespace ns_ArrayArrayImplementation_setSize

// @f4 0x1417d7d70
namespace ns_ArrayOfTuplesImplementation_setSize {
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04(int offset);
};

struct View {
    char unk00[0x18];
    Target* target;  // 18
    int stride;                // 20
};

// src: reasoned; slot 4 of the target with the index scaled by the stride. Name unknown.
void* ArrayOfTuplesImplementation_setSize(const View* view, int index)
{
    return view->target->Slot04(view->stride * index);
}
}   // namespace ns_ArrayOfTuplesImplementation_setSize

// @f4 0x1417d7d90
namespace ns_RealArrayView_setSize {
class RealArrayView;

void RealArrayView_setSize(RealArrayView*)
{
}
}   // namespace ns_RealArrayView_setSize

// @f4 0x1417d7da0
namespace ns_StructArrayImplementation_setSize {
struct ChildEntry {
    uint64_t unk00;
    void* node;
};

struct ChildContainer {
    uint64_t unk00;
    uint64_t unk08;
    ChildEntry* entries;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t mode;
    uint32_t unk34;
    uint32_t unk38;
};

struct ChildNodeVtable {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void (*apply)(void* self, uint32_t mode);
};

struct ChildNode {
    ChildNodeVtable* vtable;
};

void StructArrayImplementation_setSize(ChildContainer* container, uint32_t mode)
{
    container->mode = mode;
    for (int i = 0; i < (int)container->unk18; ++i) {
        ChildNode* node = (ChildNode*)container->entries[i].node;
        node->vtable->apply(node, mode);
    }
}
}   // namespace ns_StructArrayImplementation_setSize

// @f4 0x1417d7e10
namespace ns_VariableIntArrayImplementation_setSize {
// A growable array: element block, count and a capacity with flag bits.
struct IntArray
{
    void* data;              // 0x00
    int32_t size;            // 0x08
    uint32_t capacityFlags;  // 0x0c
};

// The variant array: a kind tag and one array per element width.
struct VariableIntArrayImplementation
{
    void* vtable;            // 0x00
    unsigned char pad08[8];
    void* allocatorOwner;    // 0x10
    int32_t kind;            // 0x18
    unsigned char pad1c[4];
    IntArray values32;       // 0x20
    IntArray values64;       // 0x30
    unsigned char empty;     // 0x40
};

// Grows the array to at least minCount elements of itemSize bytes.
extern "C" int32_t* hkArrayUtil_reserve(int32_t* result, void* functor, IntArray* array,
                                  int32_t minCount, uint32_t itemSize);

// Resizes one of the two arrays, zero-filling the new elements.
template <class T>
static __forceinline void ResizeArray(VariableIntArrayImplementation* self, IntArray& arrayRef, int32_t newSize)
{
    IntArray* array = &arrayRef;
    int32_t capacity = (int32_t)(array->capacityFlags & 0x3fffffff);
    if (capacity < newSize)
    {
        int32_t minCount = newSize;
        capacity += capacity;
        if (newSize < capacity)
            minCount = capacity;
        int32_t status;
        hkArrayUtil_reserve(&status, *(void**)((char*)self->allocatorOwner + 0x18), array, minCount, sizeof(T));
    }

    int32_t oldSize = array->size;
    int32_t count = newSize - oldSize;
    T* p = (T*)array->data + oldSize;
    for (int32_t i = 0; i < count; ++i)
        p[i] = 0;
    array->size = newSize;
}

// Sets the element count of the active array, growing it when needed.
extern "C" void VariableIntArrayImplementation_setSize(VariableIntArrayImplementation* self, int32_t newSize)
{
    switch (self->kind)
    {
    case 1:
        ResizeArray<int64_t>(self, self->values64, newSize);
        break;
    case 0:
        ResizeArray<int32_t>(self, self->values32, newSize);
        break;
    }

    if (newSize == 0)
        self->empty = 0;
}
}   // namespace ns_VariableIntArrayImplementation_setSize

// @f4 0x1417d7f10
namespace ns_VecArrayImplementation_setSize {
// VecArrayImplementation::setSize(int)
// src: PC_PDB_2019 0x1417d7f10 (function name, parameter names)
// src: PDB 1.10.155 (struct, class, member and method names, layouts and virtual slots of the stand-in types below)
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp (VecArrayImplementation: getAllocator, _getNumReal, setSize)

// src: Havok 2014.1.0 SDK, Common/Serialize/TypeManager/hkTypeManager.h (private stand-in until include/ has it)
class hkTypeManager
{
public:
    class Type;
};

// hkTypeManager::Type::getTupleSize (src: PDB 1.10.155)
int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);

// src: PDB 1.10.155 (class, member m_allocator)
class hkDataWorldDict
{
public:
    unsigned char unknown000[0x18];
    hkMemoryAllocator* m_allocator;
};

// src: Havok 2013.2.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (hkDataArrayImpl: its virtual slots up to setSize, in the SDK's order)
// src: PDB 1.10.155 (the class's layout; the 8 bytes after the table pointer are hkDataRefCounted's counts)
class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    virtual hkTypeManager::Type* getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int) = 0;
    virtual void setSize(int) = 0;

    unsigned char unknown008[8];
};

// src: PDB 1.10.155 (struct, base, members m_data, m_world and m_type); Havok 2013.2.0 SDK hkDataObjectDict.cpp
struct VecArrayImplementation : public hkDataArrayImpl
{
    virtual hkTypeManager::Type* getType() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int n);

    hkMemoryAllocator& getAllocator() const { return *m_world->m_allocator; }
    int _getNumReal() const { return hkTypeManager_Type_getTupleSize(m_type); }

    hkArrayBase<hkReal> m_data;
    hkDataWorldDict* m_world;
    hkTypeManager::Type* m_type;
};

void VecArrayImplementation::setSize(int n)
{
    m_data._setSize(getAllocator(), n * _getNumReal(), 0);
}
}   // namespace ns_VecArrayImplementation_setSize

// @f4 0x1417d7fb0
namespace ns_ArrayOfTuplesImplementation_View_setSize {
// Does nothing (an empty override or callback).
void ArrayOfTuplesImplementation_View_setSize()
{
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setSize

// @f4 0x1417d7fc0
namespace ns_CstringArrayImplementation_setString {
// A string array owned by an implementation object.  src: RTTI (CstringArrayImplementation)
class CstringArrayImplementation
{
public:
    void* m_unknown00;  // +0x00
    void* m_unknown08;  // +0x08
    char** m_pData;     // +0x10

    void SetAt(int aIndex, const char* apValue);  // virtual slot 14
};

extern "C" void hkString_strFree_char(void* apOld);
extern "C" char* hkString_strDup_char(const char* apValue);

// Replaces one entry, freeing the old string and duplicating the new one.
// src: reasoned name
void CstringArrayImplementation::SetAt(int aIndex, const char* apValue)
{
    hkString_strFree_char(m_pData[aIndex]);
    m_pData[aIndex] = apValue ? hkString_strDup_char(apValue) : 0;
}
}   // namespace ns_CstringArrayImplementation_setString

// @f4 0x142bfca90
namespace ns_atexit_InternedNullRefCounted {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkBaseObject_vftable;
extern void* InternedNullRefCounted;

void atexit_InternedNullRefCounted()
{
    InternedNullRefCounted = &hkBaseObject_vftable;
}
}   // namespace ns_atexit_InternedNullRefCounted
