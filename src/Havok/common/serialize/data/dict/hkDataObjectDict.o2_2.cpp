// Functions of Havok/common/serialize/data/dict/hkDataObjectDict in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <limits.h>

// @f4 0x1417cb140
namespace ns_hkDataWorldDict_renameClass {
// src: PC_PDB_2019 0x1417cb140
// hkDataWorldDict::renameClass, Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp

typedef unsigned long long hkUint64;

class hkDataClassImpl {
public:
    virtual void unk00();
    virtual void unk08();
    virtual const char* getName() const;
};

class hkDataClass {
public:
    const char* getName() const { return m_impl->getName(); }

    hkDataClassImpl* m_impl;
};

class ObjectTracker;

class hkTypeManager {
public:
    void* unk00;
};

class hkDataWorldDict {
public:
    virtual void renameClass(hkDataClass& klass, char const* newName);

    void* m_unk08;
    ObjectTracker* m_tracker;
    void* m_allocator;
    hkTypeManager m_typeManager;
};

class ObjectTracker {
public:
    void* m_unk00;
    void* m_unk08;
    void* m_unk10;
    void* m_unk18;
    void* m_unk20;
    void* m_unk28;
    void* m_unk30;
    void* m_unk38;
    void* m_unk40;
    void* m_unk48;
    void* m_unk50;
    void* m_unk58;
    void* m_unk60;
    void* m_unk68;
    void* m_unk70;
    hkUint64 m_nameMap;
};

hkUint64 hkCachedHashMap_getWithDefault_hkStringMap(void const* map, hkUint64 key, hkUint64 def);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void* map, hkUint64 key, hkUint64 value);
char* hkString_strDup_char(char const* string);
void* hkTypeManager_getClass(void const* typeManager, char const* name);
void hkTypeManager_renameClass(void* typeManager, char const* oldName, char const* newName);
void hkDataWorldDict_ObjectTracker_retrackRenamedClass(ObjectTracker* tracker, char const* oldName, char const* newName);

void hkDataWorldDict::renameClass(hkDataClass& klass, char const* newName)
{
    char const* const oldName = klass.getName();
    ObjectTracker* tracker = m_tracker;
    char const* current;

    if (oldName)
    {
        current = (char const*)hkCachedHashMap_getWithDefault_hkStringMap(&tracker->m_nameMap, (hkUint64)oldName, 0);
        if (!current)
        {
            current = hkString_strDup_char(oldName);
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&tracker->m_nameMap, (hkUint64)current, (hkUint64)current);
        }
    }
    else
    {
        current = 0;
    }

    if (hkTypeManager_getClass(&m_typeManager, current))
    {
        hkTypeManager_renameClass(&m_typeManager, current, newName);
    }

    hkDataWorldDict_ObjectTracker_retrackRenamedClass(m_tracker, current, newName);
}
}   // namespace ns_hkDataWorldDict_renameClass

// @f4 0x1417cb200
namespace ns_hkDataWorldDict_removeClass {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void* vf2(Object*);
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

void hkDataWorldDict_ObjectTracker_untrackClass(void*, void*);
void hkTypeManager_removeClass(void*, void*);
void* hkTypeManager_getClass(void*, void*);

void hkDataWorldDict_removeClass(Object3* apArg1, Object* apArg2)
{
    void* result = apArg2->m0->vf2(apArg2);
    void* result2 = hkTypeManager_getClass(&apArg1->m20, result);
    if (result2 != 0)
    {
        hkTypeManager_removeClass(&apArg1->m20, result2);
    }
    Object2* value4 = apArg2->m0;
    apArg2->m0 = 0;
    hkDataWorldDict_ObjectTracker_untrackClass(apArg1->m10, value4);
    if (--value4->mc == 0)
    {
        value4->vf0(1);
    }
}
}   // namespace ns_hkDataWorldDict_removeClass

// @f4 0x1417cb280
namespace ns_hkDataWorldDict_setClassVersion {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};


void* hkDataWorldDict_setClassVersion(void* apArg1, Object* apArg2, int apArg3)
{
    void* value = apArg2->m0;
    apArg2->m0->m20 = apArg3;
    return value;
}
}   // namespace ns_hkDataWorldDict_setClassVersion

// @f4 0x1417cb290
namespace ns_hkDataWorldDict_setClassParent {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(Object*, void*);
    uint8_t pad8[0x20];
    Object5* m28; // +0x28
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object5
{
    virtual void vf0(int);
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object6
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkDataWorldDict_ObjectTracker_retrackDerivedClass(void*, void*, void*);

void hkDataWorldDict_setClassParent(Object6* apArg1, Object* apArg2, Object3* apArg3)
{
    void* result = apArg2->m0->vf4(apArg2, apArg3);
    void* value4 = apArg3->m0;
    Object2* value5 = apArg2->m0;
    if (apArg3->m0 != 0)
    {
        void* value2 = apArg3->m0;
        void* value3 = apArg2->m0;
        ++apArg3->m0->mc;
        value4 = value2;
        value5 = (Object2*)value3;
    }
    if (value5->m28 != 0)
    {
        Object5* value6 = value5->m28;
        if (--value5->m28->mc == 0)
        {
            value6->vf0(1);
        }
    }
    value5->m28 = (Object5*)value4;
    hkDataWorldDict_ObjectTracker_retrackDerivedClass(apArg1->m10, result, apArg2->m0);
}
}   // namespace ns_hkDataWorldDict_setClassParent

// @f4 0x1417cb320
namespace ns_hkDataWorldDict_addClassMember {
struct Result
{
    uint64_t unk00;
};

struct LookupContainer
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
    uint64_t unk78;
};

struct Outer
{
    uint64_t unk00;
    uint64_t unk08;
    LookupContainer* unk10;
};

struct TargetObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual int unk40(void* arg) = 0;
};

struct LocalValue
{
    uint64_t value;
};

Result* hkCachedHashMap_getWithDefault_hkStringMap(uint64_t* entry, void* arg, int flags);
Result* hkString_strDup_char(void* arg);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(uint64_t* entry, Result* first, Result* second);
void hkDataClassDict_removeMember(TargetObject* object, LocalValue* local, Result* result);
void hkDataClassDict_addMember(TargetObject* object, Result* result, void* arg4, void* arg5);

void hkDataWorldDict_addClassMember(Outer* outer, TargetObject** objectHolder, void* arg3, void* arg4, void* arg5)
{
    TargetObject* object = *objectHolder;
    LookupContainer* container = outer->unk10;
    Result* result;

    if (arg3 != 0) {
        result = hkCachedHashMap_getWithDefault_hkStringMap(&container->unk78, arg3, 0);
        if (result == nullptr) {
            result = hkString_strDup_char(arg3);
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&container->unk78, result, result);
        }
    } else {
        result = nullptr;
    }

    if (object->unk40(arg3) != -1) {
        LocalValue local;
        hkDataClassDict_removeMember(object, &local, result);
    }

    hkDataClassDict_addMember(object, result, arg4, arg5);
}
}   // namespace ns_hkDataWorldDict_addClassMember

// @f4 0x1417cb9f0
namespace ns_hkDataWorldDict_setClassMemberDefault {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

struct Object4
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    int m48; // +0x48
};

struct Object5
{
    void* m0; // +0x0
};

void* hkString_strDup_char(void*);
void* hkCachedHashMap_getWithDefault_hkStringMap(void*, void*, int, void*);
void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, void*, void*);

void* hkDataWorldDict_setClassMemberDefault(Object2* apArg1, Object* apArg2, void* apArg3, void* apArg4)
{
    Object3* tracker = apArg1->m10;
    void* arg2Value = (&apArg2->m0)[0];
    void* result2;
    void* value7;
    void* result;
    Object4* value11;
    void* value19;
    void* value10;
    if (apArg3)
    {
        result = hkCachedHashMap_getWithDefault_hkStringMap(&tracker->m78, apArg3, 0, apArg4);
        if (result != 0)
        {
            value10 = result;
            value11 = (Object4*)arg2Value;
            goto L_61;
        }
        result2 = hkString_strDup_char(apArg3);
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&tracker->m78, result2, result2);
        value7 = result2;
    }
    else
    {
        value7 = 0;
    }
    value10 = value7;
    value11 = (Object4*)arg2Value;
    L_61: ;
    int value18;
    for (value18 = value11->m48 - 1; value18 >= 0; --value18)
    {
        if (*(void**)((uint8_t*)value11->m40 + ((__int64)value18 << 5)) == value10)
            goto L_93;
    }
    value18 = -1;
    L_93: ;
    value19 = (&value11->m40)[0];
    (*(void**)((uint8_t*)value11->m40 + ((__int64)value18 << 5) + 0x18)) = apArg4;
    return value19;
}
}   // namespace ns_hkDataWorldDict_setClassMemberDefault

// @f4 0x1417cbab0
namespace ns_hkDataWorldDict_findObject {
int64_t * hkDataWorldDict_findObject(uint64_t argument1,int64_t *argument2,int64_t *argument3)
{
  int64_t value1;

  value1 = *argument3;
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace ns_hkDataWorldDict_findObject

// @f4 0x1417cbad0
namespace ns_hkDataWorldDict_castObject {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkDataWorldDict_ObjectTracker_retractCastedObject(void*, void*, void*);

void hkDataWorldDict_castObject(Object3* apArg1, Object2* apArg2, Object* apArg3)
{
    hkDataWorldDict_ObjectTracker_retractCastedObject(apArg1->m10, apArg2->m0, apArg3->m0);
}
}   // namespace ns_hkDataWorldDict_castObject

// @f4 0x1417cbaf0
namespace ns_hkDataWorldDict_findObjectsByBaseClass {
struct OutArray {
    void* data;
    int size;
    int capacity;
};

// src: PC_PDB_2019 0x1417cbaf0 (hkDataWorldDict::findObjectsByExactClass; name unverified)
extern "C" void hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase(void* tracker, const char* className, int a, int b, OutArray* out);

void hkDataWorldDict_findObjectsByBaseClass(void* self, const char* className, OutArray* out)
{
    void* tracker = *(void**)((char*)self + 0x10);
    out->size = 0;
    hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase(tracker, className, 1, 1, out);
}
}   // namespace ns_hkDataWorldDict_findObjectsByBaseClass

// @f4 0x1417cbb20
namespace ns_hkDataWorldDict_findObjectsByExactClass {
struct ObjectTracker {
    unsigned long long opaque;
};

struct DataArray {
    void* data;   // +0x00
    int count;    // +0x08
};

struct DataWorldDict {
    unsigned long long pad00;  // +0x00
    unsigned long long pad08;  // +0x08
    ObjectTracker* m_tracker;  // +0x10
};

extern void hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase(ObjectTracker* tracker, const char* className,
                          int zero, int one, DataArray* objectsOut);

// src: PC_PDB_2019 0x1417cbb20
void hkDataWorldDict_findObjectsByExactClass(const DataWorldDict* self, const char* className,
                   DataArray* objectsOut)
{
    ObjectTracker* tracker = self->m_tracker;
    DataArray* out = objectsOut;
    out->count = 0;
    hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase(tracker, className, 0, 1, out);
}
}   // namespace ns_hkDataWorldDict_findObjectsByExactClass

// @f4 0x1417cbb50
namespace ns_hkDataArrayDict_create {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Creates the dictionary-world array implementation that stores elements of a given type.

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
};

// Per-thread allocator set: the stack allocator object, then the temp and heap allocators.
struct hkMemoryRouter
{
    char stackAllocator[0x50];
    hkMemoryAllocator* temp;
    hkMemoryAllocator* heap;
};

inline void* AllocateBlock(int32_t numBytes)
{
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return router->heap->BlockAlloc(numBytes);
}

enum SubType
{
    kSubType_Void = 0,
    kSubType_Invalid = 1,
    kSubType_Byte = 2,
    kSubType_Real = 3,
    kSubType_Int = 4,
    kSubType_Cstring = 5,
    kSubType_Class = 6,
    kSubType_Pointer = 7,
    kSubType_Array = 8,
    kSubType_Tuple = 9
};

struct DataType
{
    int32_t subType;
    DataType* parent;
};

int32_t hkTypeManager_Type_getTupleSize(const DataType* type);
const char* hkTypeManager_Type_getTypeName(const DataType* type);

class hkDataClassImpl;
class hkDataObjectImpl;

class hkDataWorldDict
{
public:
    virtual ~hkDataWorldDict();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual hkDataClassImpl* FindClass(const char* name);
};

template <typename T>
struct hkArray
{
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
};

class hkDataRefCounted
{
public:
    hkDataRefCounted() : memSizeAndRefCount(0xffff0000), externalCount(0) {}
    virtual ~hkDataRefCounted();

    uint32_t memSizeAndRefCount;
    int32_t externalCount;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void SetSize(int32_t size);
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
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void SetArray(int32_t index, hkDataArrayImpl* value);
};

template <typename T>
struct BasicArrayImplementation : public hkDataArrayImpl
{
    BasicArrayImplementation(hkDataWorldDict* world, const DataType* type) : world(world), type(type) {}

    hkArray<T> values;
    hkDataWorldDict* world;
    const DataType* type;
};

struct ArrayArrayImplementation : public BasicArrayImplementation<hkDataArrayImpl*>
{
    ArrayArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct ByteArrayImplementation : public BasicArrayImplementation<unsigned char>
{
    ByteArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct RealArrayImplementation : public BasicArrayImplementation<float>
{
    RealArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct CstringArrayImplementation : public BasicArrayImplementation<char*>
{
    CstringArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct PointerArrayImplementation : public BasicArrayImplementation<hkDataObjectImpl*>
{
    PointerArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct VecArrayImplementation : public hkDataArrayImpl
{
    VecArrayImplementation(hkDataWorldDict* world, const DataType* type) : world(world), type(type) {}

    hkArray<float> values;
    hkDataWorldDict* world;
    const DataType* type;
};

struct VariableIntArrayImplementation : public hkDataArrayImpl
{
    VariableIntArrayImplementation(hkDataWorldDict* world) : world(world), lastIndex(0), wide(false) {}

    hkDataWorldDict* world;
    int32_t lastIndex;
    hkArray<int32_t> narrowValues;
    hkArray<int64_t> wideValues;
    bool wide;
};

hkDataArrayImpl* ArrayOfTuplesImplementation_ctor(void* memory, hkDataWorldDict* world, hkDataArrayImpl* elements, int32_t tupleSize);
hkDataArrayImpl* StructArrayImplementation_ctor(void* memory, hkDataWorldDict* world, const DataType* type, hkDataClassImpl* klass,
                               int32_t size);

hkDataArrayImpl* hkDataArrayDict_create_hkDataObjectDict(hkDataWorldDict* world, const DataType* type, int32_t size)
{
    switch (type->subType)
    {
    case kSubType_Array:
    {
        void* memory = AllocateBlock(sizeof(ArrayArrayImplementation));
        ArrayArrayImplementation* arrays = memory ? new (memory) ArrayArrayImplementation(world, type) : 0;
        arrays->SetSize(size);
        for (int32_t i = 0; i < size; ++i)
        {
            hkDataArrayImpl* element = hkDataArrayDict_create_hkDataObjectDict(world, type->parent, 0);
            arrays->SetArray(i, element);
        }
        return arrays;
    }
    case kSubType_Tuple:
    {
        const DataType* elementType = type->parent;
        if (elementType->subType == kSubType_Real)
        {
            void* memory = AllocateBlock(sizeof(VecArrayImplementation));
            return memory ? new (memory) VecArrayImplementation(world, type) : 0;
        }
        hkDataArrayImpl* elements = hkDataArrayDict_create_hkDataObjectDict(world, elementType, 0);
        void* memory = AllocateBlock(0x30);
        return memory ? ArrayOfTuplesImplementation_ctor(memory, world, elements, hkTypeManager_Type_getTupleSize(type)) : 0;
    }
    case kSubType_Int:
    {
        void* memory = AllocateBlock(sizeof(VariableIntArrayImplementation));
        return memory ? new (memory) VariableIntArrayImplementation(world) : 0;
    }
    case kSubType_Cstring:
    {
        void* memory = AllocateBlock(sizeof(CstringArrayImplementation));
        return memory ? new (memory) CstringArrayImplementation(world, type) : 0;
    }
    case kSubType_Real:
    {
        void* memory = AllocateBlock(sizeof(RealArrayImplementation));
        return memory ? new (memory) RealArrayImplementation(world, type) : 0;
    }
    case kSubType_Byte:
    {
        void* memory = AllocateBlock(sizeof(ByteArrayImplementation));
        return memory ? new (memory) ByteArrayImplementation(world, type) : 0;
    }
    case kSubType_Pointer:
    {
        const DataType* targetType = type->parent;
        if (hkTypeManager_Type_getTypeName(targetType) && !world->FindClass(hkTypeManager_Type_getTypeName(targetType)))
            return 0;
        void* memory = AllocateBlock(sizeof(PointerArrayImplementation));
        return memory ? new (memory) PointerArrayImplementation(world, type) : 0;
    }
    case kSubType_Class:
    {
        hkDataClassImpl* klass = world->FindClass(hkTypeManager_Type_getTypeName(type));
        if (!klass)
            return 0;
        void* memory = AllocateBlock(0x40);
        return memory ? StructArrayImplementation_ctor(memory, world, type, klass, size) : 0;
    }
    }
    return 0;
}
}   // namespace ns_hkDataArrayDict_create

// @f4 0x1417cbf70
namespace ns_hkRealArrayImplementation_getReals {
uint64_t hkRealArrayImplementation_getReals_hkDataObjectDict(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    if (!(static_cast<int32_t>(value1) < static_cast<int32_t>(static_cast<uint32_t>(arg2)))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        return value2;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_hkRealArrayImplementation_getReals

// @f4 0x1417cc7f0
namespace ns_hkMemoryAllocator_bufAlloc_hkDataClass_MemberInfo {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc_hkDataClass_MemberInfo(Object* object, uint32_t& value)
{
    int scaled = value << 5;
    void* result = object->unknown018(&scaled);
    value = scaled / 32;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkDataClass_MemberInfo

// @f4 0x1417ccbf0
namespace ns_hkAllocateStack_hkDataClassDict {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hkDataClassDict;

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hkDataClassDict** hkAllocateStack<hkDataClassDict*>(int numElements, const char* what)
{
    return hkAllocateStackInline<hkDataClassDict*>(numElements);
}
}   // namespace ns_hkAllocateStack_hkDataClassDict

// @f4 0x1417ccc40
namespace ns_hkAllocateStack_hkDataObjectDict {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hkDataObjectDict;

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hkDataObjectDict** hkAllocateStack<hkDataObjectDict*>(int numElements, const char* what)
{
    return hkAllocateStackInline<hkDataObjectDict*>(numElements);
}
}   // namespace ns_hkAllocateStack_hkDataObjectDict

// @f4 0x1417ccc90
namespace ns_hkDeallocateStack_hkDataClassDict {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: RTTI (class key)
class hkDataClassDict;

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkDataClassDict*>(hkDataClassDict** elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkDataClassDict*)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkDataClassDict

// @f4 0x1417ccd00
namespace ns_hkDeallocateStack_hkDataObjectDict {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: RTTI (class key)
class hkDataObjectDict;

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkDataObjectDict*>(hkDataObjectDict** elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkDataObjectDict*)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkDataObjectDict

// @f4 0x1417cd200
namespace ns_hkLocalArray_hkDataClassDict_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ScratchAllocator
{
    void* dispatch;
    void* slab;
    int32_t maximumInlineSize;
    uintptr_t cursor;
    uintptr_t limit;
};

void* hkLifoAllocator_allocateFromNewSlab(ScratchAllocator* allocator, int32_t bytes);

inline void* AllocateScratch(uint32_t count)
{
    ScratchAllocator* allocator = static_cast<ScratchAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t bytes = (count * sizeof(void*) + 127u) & ~127u;
    const uintptr_t cursor = allocator->cursor;
    const uintptr_t next = cursor + bytes;
    if (bytes > allocator->maximumInlineSize || next > allocator->limit)
        return hkLifoAllocator_allocateFromNewSlab(allocator, bytes);
    allocator->cursor = next;
    return reinterpret_cast<void*>(cursor);
}

struct ScratchArray
{
    void* data;
    uint32_t size;
    int32_t capacityAndFlags;
    void* allocation;
    uint32_t initialCapacity;
};

ScratchArray* hkLocalArray_hkDataClassDict_ctor(ScratchArray* array, int32_t capacity)
{
    const int32_t externalStorage = INT32_MIN;
    array->capacityAndFlags = externalStorage;
    array->initialCapacity = capacity;
    array->data = 0;
    array->size = 0;

    void* storage = capacity ? AllocateScratch(capacity) : 0;
    array->data = storage;
    array->allocation = storage;
    array->capacityAndFlags = capacity | externalStorage;
    return array;
}
}   // namespace ns_hkLocalArray_hkDataClassDict_ctor

// @f4 0x1417cd290
namespace ns_hkLocalArray_hkDataObjectDict_ctor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long idx);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ScratchHeap {
    char pad[0x10];
    int limit;
    char* cursor;
    char* end;
};

void* hkLifoAllocator_allocateFromNewSlab(ScratchHeap* heap, int size);

enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct ScratchArray {
    void* data;
    int size;
    int capacityAndFlags;
    void* data2;
    int count;
};

ScratchArray* hkLocalArray_hkDataObjectDict_ctor(ScratchArray* t, int n) {
    t->capacityAndFlags = DONT_DEALLOCATE_FLAG;
    t->count = n;
    t->data = 0;
    t->size = 0;
    void* mem = 0;
    if (n != 0) {
        ScratchHeap* heap = (ScratchHeap*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (n * 8 + 0x7f) & ~0x7f;
        char* newCursor = heap->cursor + bytes;
        if (bytes <= heap->limit && newCursor <= heap->end) {
            mem = heap->cursor;
            heap->cursor = newCursor;
        } else {
            mem = hkLifoAllocator_allocateFromNewSlab(heap, bytes);
        }
    }
    t->data = mem;
    t->data2 = mem;
    t->capacityAndFlags = n | DONT_DEALLOCATE_FLAG;
    return t;
}
}   // namespace ns_hkLocalArray_hkDataObjectDict_ctor

// @f4 0x1417cd450
namespace ns_hkStringMap_char_hkContainerHeapAllocator_ctor_hkDataObjectDict {
// An empty tag passed by value.
struct Tag {
};
struct Object {
    Object* hkStringMap_char_hkContainerHeapAllocator_ctor();
};
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(Object* object, Tag tag);

Object* Object::hkStringMap_char_hkContainerHeapAllocator_ctor()
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(this, Tag());
    return this;
}
}   // namespace ns_hkStringMap_char_hkContainerHeapAllocator_ctor_hkDataObjectDict

// @f4 0x1417cd470
namespace ns_hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_ctor {
// An empty tag passed by value.
struct Tag {
};
struct Object {
    Object* hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_ctor();
};
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(Object* object, Tag tag);

Object* Object::hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_ctor()
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(this, Tag());
    return this;
}
}   // namespace ns_hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_ctor

// @f4 0x1417cd490
namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_ctor {
// An empty tag passed by value.
struct Tag {
};
struct Object {
    Object* hkStringMap_hkDataClassDict_hkContainerHeapAllocator_ctor();
};
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(Object* object, Tag tag);

Object* Object::hkStringMap_hkDataClassDict_hkContainerHeapAllocator_ctor()
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(this, Tag());
    return this;
}
}   // namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_ctor

// @f4 0x1417cd4e0
namespace ns_ArrayOfTuplesImplementation_ctor {
// ArrayOfTuplesImplementation_ctor: 54 bytes.
// Real name (PC_PDB_2019): ArrayOfTuplesImplementation::ArrayOfTuplesImplementation
// Declaration: ArrayOfTuplesImplementation::ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* arr, int tc)
// Decorated: ??0ArrayOfTuplesImplementation@@QEAA@PEAVhkDataWorldDict@@PEAVhkDataArrayImpl@@H@Z
// Original source file: Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp
// Tag it: // src: PC_PDB_2019 0x1417cd4e0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1417cd4e0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x1417cd4e0

class hkDataWorldDict;

class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_externalCount(0), m_memSize(0xffff), m_count(0) {}
    virtual ~hkDataRefCounted() {}

    void addReference() const { ++m_count; }

    unsigned short m_externalCount;
    unsigned short m_memSize;
    mutable int m_count;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataArrayImpl() {}
};

struct ArrayOfTuplesImplementation : public hkDataArrayImpl
{
    ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* arr, int tc);
    virtual ~ArrayOfTuplesImplementation();

    hkDataWorldDict* m_world;
    hkDataArrayImpl* m_impl;
    int m_tupleCount;
    ArrayOfTuplesImplementation* m_swizzle;
};

ArrayOfTuplesImplementation::ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* arr, int tc) :
    m_world(world), m_impl(arr), m_tupleCount(tc), m_swizzle(0)
{
    if (m_impl)
        m_impl->addReference();
}
}   // namespace ns_ArrayOfTuplesImplementation_ctor

// @f4 0x1417cd520
namespace ns_ByteArrayImplementation_ctor {
struct Cinfo;

struct Cinfo
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
    void* m20; // +0x20
    void* m28; // +0x28
};

extern unsigned char ByteArrayImplementation_vftable[];

Cinfo* ByteArrayImplementation_ctor(Cinfo* apThis, void* apArg1, void* apArg2)
{
    apThis->m8 = 0xffff0000;
    apThis->mc = 0;
    apThis->m10 = 0;
    apThis->m18 = 0;
    (&apThis->m1c)[0] = 0x80000000;
    apThis->m20 = apArg1;
    apThis->m0 = ByteArrayImplementation_vftable;
    apThis->m28 = apArg2;
    return apThis;
}
}   // namespace ns_ByteArrayImplementation_ctor

// @f4 0x1417cd550
namespace ns_hkDataClass_Cinfo_ctor {
struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
};


Object* hkDataClass_Cinfo_ctor(Object* apThis)
{
	apThis->u24 = 0x80000000;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace ns_hkDataClass_Cinfo_ctor

// @f4 0x1417cd570
namespace ns_CstringArrayImplementation_ctor {
extern uint8_t CstringArrayImplementation_vftable[];

uint64_t * CstringArrayImplementation_ctor(uint64_t *argument1,uint64_t argument2,uint64_t argument3)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0000;
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[4] = argument2;
  ((void **)argument1)[0] = (void *)&CstringArrayImplementation_vftable;
  argument1[5] = argument3;
  return argument1;
}
}   // namespace ns_CstringArrayImplementation_ctor

// @f4 0x1417cd5a0
namespace ns_InternedString_ctor_char {
void* InternedString_ctor_char(void** self, void* value) { *self = value; return self; }
}   // namespace ns_InternedString_ctor_char

// @f4 0x1417cd5b0
namespace ns_InternedString_ctor_void {
struct Pointer {
    void* ptr;
};

Pointer* InternedString_ctor_void(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_InternedString_ctor_void

// @f4 0x1417cd5c0
namespace ns_InternedStringHandle_ctor_InternedStringHandle {
class Shared
{
public:
    char pad00[8];
    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }
};

struct Ref
{
    Shared* object;
};

Ref* InternedStringHandle_ctor_InternedStringHandle(Ref* self, Ref* other)
{
    Shared* p = other->object;
    if (p)
        p->AddRef();
    self->object = other->object;
    return self;
}
}   // namespace ns_InternedStringHandle_ctor_InternedStringHandle

// @f4 0x1417cd600
namespace ns_InternedStringHandle_ctor_void {
// src: PC_PDB_2019 0x1417cd600
// `anonymous namespace'::InternedStringHandle::InternedStringHandle()

extern "C" {
    extern short InternedNullRefCounted_at_a;
    extern long InternedNullRefCounted_m_memSizeAndRefCount;
    extern char InternedNullRefCounted[];
}

struct InternedStringRefCounted
{
    void* vftable;      // +0x0
    union {
        long refCount;  // +0x8
        struct { short countLo; short flagsHi; };  // +0x8 / +0xa
    };
};

namespace {
struct InternedStringHandle
{
    InternedStringRefCounted* m_ptr;
    InternedStringHandle();
};

InternedStringHandle::InternedStringHandle()
{
    m_ptr = 0;
    if (InternedNullRefCounted_at_a)
    {
        long old, n;
        do {
            old = InternedNullRefCounted_m_memSizeAndRefCount;
            long t = (old + 1) ^ old;
            n = (t & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(&InternedNullRefCounted_m_memSizeAndRefCount, n, old) != old);
    }
    InternedStringRefCounted* p = m_ptr;
    if (p && p->flagsHi)
    {
        long old, n;
        do {
            old = p->refCount;
            long t = (old - 1) ^ old;
            n = (t & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(&p->refCount, n, old) != old);
        if ((short)n == 0)
        {
            typedef void (*Fn)(void*);
            Fn* vt = *(Fn**)p;
            vt[3](p);
        }
    }
    m_ptr = (InternedStringRefCounted*)InternedNullRefCounted;
}
}
}   // namespace ns_InternedStringHandle_ctor_void

// @f4 0x1417cda10
namespace ns_hkDataClassDict_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    uint32_t m48; // +0x48
    uint32_t m4c; // +0x4c
    void* __restrict m50; // +0x50
    int m58; // +0x58
    unsigned int m5c; // +0x5c
};

struct Object2
{
    uint8_t pad0[0x10];
    void* __restrict m10; // +0x10
};

extern unsigned char hkDataClassDict_vftable[];
void hkDataWorldDict_ObjectTracker_internClassNameHandle(void*, void*, void*, int) throw();
void* hkDataClassDict_ctor(Object* apArg1, Object2* apArg2, void* apArg3, uint32_t apArg4)
{
    apArg1->m8 = 0xffff0000;
    apArg1->mc = 0;
    apArg1->m0 = hkDataClassDict_vftable;
    apArg1->m10 = apArg2;
    auto t1 = apArg2->m10;
    hkDataWorldDict_ObjectTracker_internClassNameHandle(((t1)), &apArg1->m18, apArg3, apArg4);
    apArg1->m20 = apArg4;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    apArg1->m40 = 0;
    (&apArg1->m48)[0] = 0;
    (&apArg1->m4c)[0] = 0x80000000;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m5c = 0x80000000;
    return apArg1;
}
}   // namespace ns_hkDataClassDict_ctor

// @f4 0x1417cdb90
namespace ns_BasicArrayImplementation_unsigned_char_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* __restrict m0; // +0x0
    bool pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[24];
    Object3* __restrict m18; // +0x18
};

struct Object3
{
    virtual void vf1() throw();
    virtual void vf0() throw();
    virtual void vf2();
    virtual void vf3() throw();
    virtual void vf4(void*, unsigned int);
};

extern bool hkDataRefCounted_vftable[];
extern unsigned char BasicArrayImplementation_unsigned_char_vftable[];

void* BasicArrayImplementation_unsigned_char_dtor(Object* apArg1)
{
    apArg1->m0 = BasicArrayImplementation_unsigned_char_vftable;
    int value2;
    Object3* value3;
    value3 = apArg1->m20->m18;
    value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (0 <= value2)
    {
        value3->vf4((apArg1->m10), value2 & 0x3fffffff);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    (&apArg1->m0)[0] = hkDataRefCounted_vftable;
    return hkDataRefCounted_vftable;
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_dtor

// @f4 0x1417cdcb0
namespace ns_BasicArrayImplementation_hkDataArrayImpl_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    Object2* m20; // +0x20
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
    virtual void vf3() throw();
    virtual void* vf4(void*, int);
};

extern unsigned char hkDataRefCounted_vftable[];
extern unsigned char BasicArrayImplementation_hkDataArrayImpl_vftable[];

void* BasicArrayImplementation_hkDataArrayImpl_dtor(Object* apArg1)
{
    apArg1->m0 = BasicArrayImplementation_hkDataArrayImpl_vftable;
    Object3* value3 = apArg1->m20->m18;
    int value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (value2 >= 0)
    {
        auto t1 = apArg1->m10;
        value3->vf4(t1, 8 * (value2 & 0x3fffffff));
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = hkDataRefCounted_vftable;
    return hkDataRefCounted_vftable;
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_dtor

// @f4 0x1417cdd10
namespace ns_BasicArrayImplementation_hkDataObjectImpl_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    Object2* m20; // +0x20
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
    virtual void vf3() throw();
    virtual void* vf4(void*, int);
};

extern unsigned char hkDataRefCounted_vftable[];
extern unsigned char BasicArrayImplementation_hkDataObjectImpl_vftable[];

void* BasicArrayImplementation_hkDataObjectImpl_dtor(Object* apArg1)
{
    apArg1->m0 = BasicArrayImplementation_hkDataObjectImpl_vftable;
    Object3* value3 = apArg1->m20->m18;
    int value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (value2 >= 0)
    {
        auto t1 = apArg1->m10;
        value3->vf4(t1, 8 * (value2 & 0x3fffffff));
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = hkDataRefCounted_vftable;
    return hkDataRefCounted_vftable;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_dtor

// @f4 0x1417cdd70
namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_dtor {
extern unsigned __int64 hkContainerTempAllocator_s_alloc;

// Havok array: data buffer, element count, capacity/flags word.
struct HkArrayDataArrayImpl
{
    void* m_data;             // 0x0
    int m_size;               // 0x8
    int m_capacityAndFlags;   // 0xc
};

struct HkContainerTempAllocatorVtable
{
    void* reserved[4];        // 0x00 .. 0x1f
    void (*bufFree)(void* allocator, void* data, unsigned int byteCount); // 0x20
};

// hkArray<hkDataArrayImpl *, hkContainerTempAllocator>::~hkArray  // src: PDB 1.10.155
void hkArray_hkDataArrayImpl_hkContainerTempAllocator_dtor(HkArrayDataArrayImpl* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        ((HkContainerTempAllocatorVtable*)hkContainerTempAllocator_s_alloc)->bufFree(
            &hkContainerTempAllocator_s_alloc, array->m_data, (capacityAndFlags & 0x3fffffff) * 8);
        array->m_data = nullptr;
        array->m_capacityAndFlags = 0x80000000;
    }
    else
    {
        array->m_data = nullptr;
        array->m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_dtor

// @f4 0x1417cddd0
namespace ns_hkArray_hkDataClassDict_hkContainerHeapAllocator_dtor {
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
    void hkArray_hkDataClassDict_hkContainerHeapAllocator_dtor();
};

void BufferStub::hkArray_hkDataClassDict_hkContainerHeapAllocator_dtor()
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
}   // namespace ns_hkArray_hkDataClassDict_hkContainerHeapAllocator_dtor

// @f4 0x1417cde30
namespace ns_hkArray_hkDataObjectDict_hkContainerHeapAllocator_dtor {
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
    void hkArray_hkDataObjectDict_hkContainerHeapAllocator_dtor();
};

void BufferStub::hkArray_hkDataObjectDict_hkContainerHeapAllocator_dtor()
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
}   // namespace ns_hkArray_hkDataObjectDict_hkContainerHeapAllocator_dtor

// @f4 0x1417cde90
namespace ns_hkArray_hkDataObjectImpl_hkContainerTempAllocator_dtor {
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
    void hkArray_hkDataObjectImpl_hkContainerTempAllocator_dtor();
};

void BufferStub::hkArray_hkDataObjectImpl_hkContainerTempAllocator_dtor()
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
}   // namespace ns_hkArray_hkDataObjectImpl_hkContainerTempAllocator_dtor

// @f4 0x1417cdef0
namespace ns_hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_dtor {
struct _1417cdef0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _1417cdef0_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1417cdef0_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1417cdef0_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x18);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace ns_hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_dtor

// @f4 0x1417cdf50
namespace ns_hkArray_dtor_hkDataObjectDict {
struct ScratchAllocator
{
    virtual ~ScratchAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Reset();
    virtual void Trim();
    virtual void Release(void* memory, uint32_t bytes);
};

extern ScratchAllocator hkContainerHeapAllocator_s_alloc;

struct ScratchArray
{
    void* entries;
    uint32_t size;
    int32_t capacityAndFlags;

    void hkArray_dtor_hkDataObjectDict();
};

inline void ReleaseScratchBuffer(void* buffer, uint32_t bytes)
{
    ScratchAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Release(buffer, bytes);
}

void ScratchArray::hkArray_dtor_hkDataObjectDict()
{
    int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        ReleaseScratchBuffer(entries, (capacity & 0x3fffffff) * 16u);
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hkDataObjectDict

// @f4 0x1417cdfb0
namespace ns_hkArray_dtor_hkDataObjectDict_2 {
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
struct Item1417cdfb0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    Item1417cdfb0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_dtor_hkDataObjectDict_2();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_dtor_hkDataObjectDict_2()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item1417cdfb0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_dtor_hkDataObjectDict_2

// @f4 0x1417ce010
namespace ns_hkArray_hkDataClass_MemberInfo_hkContainerTempAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerTempAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hkDataClass_MemberInfo_hkContainerTempAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerTempAllocator_s_alloc[4](&hkContainerTempAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkDataClass_MemberInfo_hkContainerTempAllocator_dtor

// @f4 0x1417ce2d0
namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_dtor

// @f4 0x1417ce300
namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_dtor

// @f4 0x1417ce330
namespace ns_hkPointerMap_dtor_hkDataObjectDict {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_dtor_hkDataObjectDict(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkDataObjectDict

// @f4 0x1417ce360
namespace ns_hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict {
struct VirtualObject
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x4];
    uint32_t refCount;
};

struct ObjectHolder
{
    VirtualObject* object;
};

void hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict(ObjectHolder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
    {
        if (--object->refCount == 0)
            object->unknown000(1);
    }
    holder->object = NULL;
}
}   // namespace ns_hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict

// @f4 0x1417ce390
namespace ns_hkRefPtr_InternedStringRefCounted_dtor {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_InternedStringRefCounted_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_hkRefPtr_InternedStringRefCounted_dtor

// @f4 0x1417ce3f0
namespace ns_hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict_2 {
struct VirtualObject
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x4];
    uint32_t refCount;
};

struct ObjectHolder
{
    VirtualObject* object;
};

void hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict_2(ObjectHolder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
    {
        if (--object->refCount == 0)
            object->unknown000(1);
    }
    holder->object = NULL;
}
}   // namespace ns_hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict_2

// @f4 0x1417ce420
namespace ns_hkSerializeMultiMap_dtor_hkDataObjectDict {
extern unsigned __int64 hkContainerHeapAllocator_s_alloc;

extern void hkMapBase_clearAndDeallocate_hkMap(void* map, void* allocator);   // src: PDB 1.10.155 hkMapBase::clearAndDeallocate
extern void hkMapBase_dtor_hkMap(void* map);                    // src: PDB 1.10.155 hkMapBase::~hkMapBase

typedef long long (*BufFreeFn)(void* self, void* data, unsigned int byteCount);

struct HkSerializeMultiMap {
    void* m_valueChainData;         // 0x00
    int m_valueChainSize;           // 0x08
    int m_valueChainCapacity;       // 0x0c
    char m_indexMap[0x10];          // 0x10
};

// hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int> >::~hkSerializeMultiMap  // src: PDB 1.10.155
void hkSerializeMultiMap_dtor_hkDataObjectDict(HkSerializeMultiMap* self)
{
    hkMapBase_clearAndDeallocate_hkMap(&self->m_indexMap, (void*)&hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(&self->m_indexMap);

    int capacity = self->m_valueChainCapacity;
    self->m_valueChainSize = 0;
    if (capacity >= 0) {
        long long vtable = *(long long*)&hkContainerHeapAllocator_s_alloc;
        ((BufFreeFn*)vtable)[4]((void*)&hkContainerHeapAllocator_s_alloc, self->m_valueChainData,
                                (unsigned int)((capacity & 0x3FFFFFFF) * 16));
    }
    self->m_valueChainData = nullptr;
    self->m_valueChainCapacity = (int)0x80000000;
}
}   // namespace ns_hkSerializeMultiMap_dtor_hkDataObjectDict

// @f4 0x1417ce530
namespace ns_ArrayArrayImplementation_dtor {
struct ArrayDispatch;
extern const ArrayDispatch ArrayArrayImplementation_vftable;
extern const ArrayDispatch BasicArrayImplementation_hkDataArrayImpl_vftable;
extern const ArrayDispatch hkDataRefCounted_vftable;

struct Heap
{
    virtual ~Heap();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Release(void* block, int32_t bytes);
};

struct AllocationContext
{
    void* temporaryHeap;
    void* debugHeap;
    void* stackHeap;
    Heap* heap;
};

struct DataArray
{
    virtual ~DataArray();
    uint32_t referenceFlags;
    int32_t references;
};

struct ArrayStorage
{
    DataArray** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Release(Heap* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->Release(entries, (capacity & 0x3fffffff) * int32_t(sizeof(*entries)));
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct NestedArray
{
    const ArrayDispatch* dispatch;
    uint64_t referenceState;
    ArrayStorage storage;
    AllocationContext* context;

    void ClearStorage()
    {
        dispatch = &BasicArrayImplementation_hkDataArrayImpl_vftable;
        storage.Release(context->heap);
        dispatch = &hkDataRefCounted_vftable;
    }
};

void ArrayArrayImplementation_dtor(NestedArray* array)
{
    array->dispatch = &ArrayArrayImplementation_vftable;
    int32_t index = 0;
    if (index < array->storage.count)
    {
        size_t offset = 0;
        do
        {
            DataArray* const* slot = reinterpret_cast<DataArray* const*>(
                reinterpret_cast<const uint8_t*>(array->storage.entries) + offset);
            DataArray* entry = *slot;
            if (entry && --entry->references == 0)
                delete entry;
            ++index;
            offset += sizeof(*slot);
        } while (index < array->storage.count);
    }
    array->ClearStorage();
}
}   // namespace ns_ArrayArrayImplementation_dtor

// @f4 0x1417ce5f0
namespace ns_ArrayOfTuplesImplementation_dtor {
struct DataImplementation
{
    virtual void Delete(uint32_t flags) = 0;
    uint32_t dataFlags;
    uint32_t referenceCount;

    void Release()
    {
        if (--referenceCount == 0)
        {
            Delete(1);
        }
    }
};

struct HeldData
{
    DataImplementation* implementation;
    size_t elementOffset;

    void Release()
    {
        if (implementation)
        {
            implementation->Release();
        }
    }
};

struct ArrayOfTuplesImplementation
{
    const void* vtable;
    uint32_t dataFlags;
    uint32_t referenceCount;
    size_t tupleWidth;
    HeldData values;
    HeldData indices;
};

extern const void* ArrayOfTuplesImplementation_vftable;
extern const void* hkDataRefCounted_vftable;

void ArrayOfTuplesImplementation_dtor(ArrayOfTuplesImplementation* array)
{
    array->vtable = &ArrayOfTuplesImplementation_vftable;
    array->values.Release();
    array->indices.Release();
    array->vtable = &hkDataRefCounted_vftable;
}
}   // namespace ns_ArrayOfTuplesImplementation_dtor

// @f4 0x1417ce650
namespace ns_ByteArrayImplementation_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* __restrict m0; // +0x0
    bool pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[24];
    Object3* __restrict m18; // +0x18
};

struct Object3
{
    virtual void vf1() throw();
    virtual void vf0() throw();
    virtual void vf2();
    virtual void vf3() throw();
    virtual void vf4(void*, unsigned int);
};

extern bool hkDataRefCounted_vftable[];
extern unsigned char BasicArrayImplementation_unsigned_char_vftable[];

void* ByteArrayImplementation_dtor(Object* apArg1)
{
    apArg1->m0 = BasicArrayImplementation_unsigned_char_vftable;
    int value2;
    Object3* value3;
    value3 = apArg1->m20->m18;
    value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (0 <= value2)
    {
        value3->vf4((apArg1->m10), value2 & 0x3fffffff);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    (&apArg1->m0)[0] = hkDataRefCounted_vftable;
    return hkDataRefCounted_vftable;
}
}   // namespace ns_ByteArrayImplementation_dtor

// @f4 0x1417ce6b0
namespace ns_hkDataClass_Cinfo_dtor {
struct ScratchAllocator
{
    virtual ~ScratchAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Reset();
    virtual void Trim();
    virtual void Release(void* memory, uint32_t bytes);
};

extern ScratchAllocator hkContainerHeapAllocator_s_alloc;

struct ScratchArray
{
    const void* dispatch;
    uint64_t referenceState;
    void* allocationContext;
    void* entries;
    uint32_t size;
    int32_t capacityAndFlags;

    void hkDataClass_Cinfo_dtor();
};

inline void ReleaseScratchBuffer(void* buffer, uint32_t bytes)
{
    ScratchAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Release(buffer, bytes);
}

void ScratchArray::hkDataClass_Cinfo_dtor()
{
    const int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
        ReleaseScratchBuffer(entries, (capacity & 0x3fffffff) * 24u);
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkDataClass_Cinfo_dtor

// @f4 0x1417ce720
namespace ns_CstringArrayImplementation_dtor {
struct ArrayDispatch;
extern const ArrayDispatch CstringArrayImplementation_vftable;
extern const ArrayDispatch BasicArrayImplementation_char_vftable;
extern const ArrayDispatch hkDataRefCounted_vftable;

struct Heap
{
    virtual ~Heap();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Release(void* block, int32_t bytes);
};

struct AllocationContext
{
    void* temporaryHeap;
    void* debugHeap;
    void* stackHeap;
    Heap* heap;
};

struct StringStorage
{
    char** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Release(Heap* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->Release(entries, (capacity & 0x3fffffff) * int32_t(sizeof(*entries)));
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct CStringArray
{
    const ArrayDispatch* dispatch;
    uint64_t referenceState;
    StringStorage storage;
    AllocationContext* context;

    void ClearStorage()
    {
        dispatch = &BasicArrayImplementation_char_vftable;
        storage.Release(context->heap);
        dispatch = &hkDataRefCounted_vftable;
    }
};
void hkString_strFree_char(char* text);

void CstringArrayImplementation_dtor(CStringArray* array)
{
    array->dispatch = &CstringArrayImplementation_vftable;
    int32_t index = 0;
    if (index < array->storage.count)
    {
        size_t offset = 0;
        do
        {
            char* const* entry = reinterpret_cast<char* const*>(
                reinterpret_cast<const uint8_t*>(array->storage.entries) + offset);
            hkString_strFree_char(*entry);
            ++index;
            offset += sizeof(*entry);
        }
        while (index < array->storage.count);
    }
    array->ClearStorage();
}
}   // namespace ns_CstringArrayImplementation_dtor

// @f4 0x1417ce7e0
namespace ns_InternedStringHandle_dtor {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void InternedStringHandle_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_InternedStringHandle_dtor

// @f4 0x1417ce860
namespace ns_PointerArrayImplementation_dtor {
struct ArrayDispatch;
extern const ArrayDispatch PointerArrayImplementation_vftable;
extern const ArrayDispatch BasicArrayImplementation_hkDataObjectImpl_vftable;
extern const ArrayDispatch hkDataRefCounted_vftable;

struct Heap
{
    virtual ~Heap();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Release(void* block, int32_t bytes);
};

struct AllocationContext
{
    void* temporaryHeap;
    void* debugHeap;
    void* stackHeap;
    Heap* heap;
};

struct DataArray
{
    virtual ~DataArray();
    uint32_t referenceFlags;
    int32_t references;
};

struct ArrayStorage
{
    DataArray** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Release(Heap* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->Release(entries, (capacity & 0x3fffffff) * int32_t(sizeof(*entries)));
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct NestedArray
{
    const ArrayDispatch* dispatch;
    uint64_t referenceState;
    ArrayStorage storage;
    AllocationContext* context;

    void ClearStorage()
    {
        dispatch = &BasicArrayImplementation_hkDataObjectImpl_vftable;
        storage.Release(context->heap);
        dispatch = &hkDataRefCounted_vftable;
    }
};

void PointerArrayImplementation_dtor(NestedArray* array)
{
    array->dispatch = &PointerArrayImplementation_vftable;
    int32_t index = 0;
    if (index < array->storage.count)
    {
        size_t offset = 0;
        do
        {
            DataArray* const* slot = reinterpret_cast<DataArray* const*>(
                reinterpret_cast<const uint8_t*>(array->storage.entries) + offset);
            DataArray* entry = *slot;
            if (entry && --entry->references == 0)
                delete entry;
            ++index;
            offset += sizeof(*slot);
        } while (index < array->storage.count);
    }
    array->ClearStorage();
}
}   // namespace ns_PointerArrayImplementation_dtor

// @f4 0x1417ce920
namespace ns_RealArrayImplementation_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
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
    virtual ~hkDataRefCounted() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};

class hkDataAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

struct hkDataWorldHolder
{
    char pad00[0x18];
    hkDataAllocator* allocator;         // 0x18
};

template <class T>
struct hkArrayBase
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkDataAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.Free(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;                          // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1C
};

template <class T>
class BasicArrayImplementation : public hkDataRefCounted
{
public:
    virtual ~BasicArrayImplementation() throw()
    {
        m_array._clearAndDeallocate(*m_world->allocator);
    }

    hkArrayBase<T> m_array;   // 0x10
    hkDataWorldHolder* m_world;         // 0x20
    char pad28[0x8];
};

struct RealArrayImplementation : public BasicArrayImplementation<float>
{
    virtual ~RealArrayImplementation() throw();
};

// src: PC_PDB_2019 0x1417ce920
RealArrayImplementation::~RealArrayImplementation() throw()
{
}
}   // namespace ns_RealArrayImplementation_dtor

// @f4 0x1417ce990
namespace ns_StructArrayImplementation_dtor {
// src: PC_PDB_2019 0x1417ce990
// StructArrayImplementation::~StructArrayImplementation() (Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp):
// releases each member's value array, takes this array out of the world tracker's per-class array set, frees the
// member table through the world's allocator and releases the class.

// src: Havok (hkResult)
struct hkResult
{
    int m_enum;
};

// src: Havok (hkMemoryAllocator: slot 4 bufFree)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok (hkMapOperations / hkMapBase<hkUlong,hkUlong>)
template <class KEY>
struct hkMapOperations
{
};

template <class KEY, class VAL, class OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkResult remove(KEY key);

    void* m_elem;      // 00
    int m_numElems;    // 08
    int m_hashMod;     // 0c
};

typedef hkMapBase<unsigned __int64, unsigned __int64> hkUlongMap;

// src: Havok (hkDataRefCounted)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void removeReference() const
    {
        if (--m_count == 0)
            delete this;
    }

    int m_externalCount;           // 08
    mutable int m_count;           // 0c
};

class hkDataClassImpl;

// src: Havok (hkDataArrayImpl, slot 6 getClass)
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual int getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
    virtual int getSize() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
};

// src: Havok (hkDataClassDict, reduced)
class hkDataClassDict : public hkDataRefCounted
{
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: Havok (the world's object tracker, reduced: per-class sets of the arrays made for that class)
struct hkDataObjectTracker
{
    void removeArray(hkDataArrayImpl* arr)
    {
        hkUlongMap* arrays = (hkUlongMap*)m_arraysFromClass.getWithDefault((unsigned __int64)arr->getClass(), 0);
        arrays->remove((unsigned __int64)arr);
    }

    char m_unk00[0xa8];
    hkUlongMap m_arraysFromClass;   // a8
};

// src: Havok (hkDataWorldDict, reduced)
class hkDataWorldDict
{
public:
    char m_unk00[0x10];
    hkDataObjectTracker* m_tracker;    // 10
    hkMemoryAllocator* m_allocator;    // 18
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: PC_PDB_2019 (StructArrayImplementation, 64 bytes)
struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData
    {
        const char* m_name;           // 00
        hkDataArrayImpl* m_values;    // 08
    };

    virtual ~StructArrayImplementation() throw();
    virtual const hkDataClassImpl* getClass() const;

    hkArrayBase<MemberData> m_memberData;   // 10
    hkRefPtr<const hkDataClassDict> m_class;  // 20
    void* m_type;                           // 28 hkTypeManager::Type*
    int m_size;                             // 30
    hkDataWorldDict* m_world;               // 38
};

StructArrayImplementation::~StructArrayImplementation() throw()
{
    for (int i = 0; i < m_memberData.getSize(); ++i)
        m_memberData[i].m_values->removeReference();
    m_world->m_tracker->removeArray(this);
    m_memberData._clearAndDeallocate(*m_world->m_allocator);
}
}   // namespace ns_StructArrayImplementation_dtor

// @f4 0x1417cea90
namespace ns_VariableIntArrayImplementation_dtor {
// Havok memory allocator; slot 4 frees a block of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void Function02();
    virtual void Function03();
    virtual void blockFree(void* p, int numBytes) throw();
};

// Owner of the data objects; holds their allocator.
struct hkDataWorld
{
    uint8_t pad00[0x18];
    hkMemoryAllocator* allocator;  // 0x18
};

// Havok array: data, size and capacity with the "don't deallocate" flag in bit 31.
template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate(hkMemoryAllocator* allocator)
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            allocator->blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

// Reference-counted Havok data object.  src: RTTI
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    uint32_t m_memSizeAndFlags;  // 0x08
};

// Variable-size integer array of a Havok data world.  src: RTTI
class VariableIntArrayImplementation : public hkDataRefCounted
{
public:
    __forceinline ~VariableIntArrayImplementation() throw()
    {
        m_small.clearAndDeallocate(m_world->allocator);
        m_large.clearAndDeallocate(m_world->allocator);
    }

    void VariableIntArrayImplementation_dtor();

    hkDataWorld* m_world;              // 0x10
    uint8_t pad18[8];
    hkArray<int32_t> m_small;          // 0x20
    hkArray<int64_t> m_large;          // 0x30
};

// Destructor: frees both arrays, then tears down to the reference-counted base.
void VariableIntArrayImplementation::VariableIntArrayImplementation_dtor()
{
    this->VariableIntArrayImplementation::~VariableIntArrayImplementation();
}
}   // namespace ns_VariableIntArrayImplementation_dtor

// @f4 0x1417ceb30
namespace ns_VecArrayImplementation_dtor {
class HavokAllocator
{
public:
    virtual ~HavokAllocator();
    virtual void* BlockAllocate(int size);
    virtual void BlockFree(void* memory, int size);
    virtual void* BufferAllocate(int& size);
    virtual void BufferFree(void* memory, int size);
};

struct AllocatorRouter
{
    void* stackAllocator;
    HavokAllocator* debug;
    HavokAllocator* temporary;
    HavokAllocator* heap;
};

struct HavokIndexArray
{
    uint32_t* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void ClearAndDeallocate(HavokAllocator* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->BufferFree(entries, (capacity & 0x3fffffff) * 4);
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct VecArrayImplementation
{
    const void* const* dispatch;
    uint32_t referenceCount;
    uint32_t memoryFlags;
    HavokIndexArray indices;
    AllocatorRouter* router;
};

extern const void* const VecArrayImplementation_vftable[];
extern const void* const hkDataRefCounted_vftable[];

void VecArrayImplementation_dtor(VecArrayImplementation* array)
{
    array->dispatch = VecArrayImplementation_vftable;
    array->indices.ClearAndDeallocate(array->router->heap);
    array->dispatch = hkDataRefCounted_vftable;
}
}   // namespace ns_VecArrayImplementation_dtor

// @f4 0x1417cebe0
namespace ns_hkDataClassDict_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x4];
    int mc; // +0xc
};


extern unsigned char hkDataRefCounted_vftable[];
extern unsigned char hkDataClassDict_vftable[];
void hkDataClassDict_selfDestruct(Object*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkDataClassDict_dtor(Object* apArg1)
{
    apArg1->m0 = hkDataClassDict_vftable;
    hkDataClassDict_selfDestruct(apArg1);
    if (apArg1->m28 != 0)
    {
        Object2* value2 = apArg1->m28;
        if (--apArg1->m28->mc == 0)
        {
            value2->vf0(1);
        }
    }
    (&apArg1->m28)[0] = 0;
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = 0;
    apArg1->m0 = hkDataRefCounted_vftable;
    return hkDataRefCounted_vftable;
}
}   // namespace ns_hkDataClassDict_dtor

// @f4 0x1417cec80
namespace ns_hkDataObjectDict_dtor {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
extern uint8_t hkDataRefCounted_vftable[];
extern uint8_t hkDataObjectDict_vftable[];
void hkDataObjectDict_selfDestruct();

void hkDataObjectDict_dtor(uint64_t *argument1)

{
  int *destination1;
  uint64_t *value2;

  *argument1 = (uint64_t)hkDataObjectDict_vftable;
  hkDataObjectDict_selfDestruct();
  value2 = (uint64_t *)argument1[2];
  if (value2 != (uint64_t *)0x0) {
    destination1 = (int *)((int64_t)value2 + 0xc);
    *destination1 = *destination1 + -1;
    if (*destination1 == 0) {
      (*reinterpret_cast<const StoredCallback1*>(*value2))((uint64_t)(value2), (uint64_t)(1));
    }
  }
  argument1[2] = 0;
  *argument1 = (uint64_t)hkDataRefCounted_vftable;
  return;
}
}   // namespace ns_hkDataObjectDict_dtor

// @f4 0x1417ced00
namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_operator_new

// @f4 0x1417ced30
namespace ns_InternedStringRefCounted_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* InternedStringRefCounted_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_InternedStringRefCounted_operator_new

// @f4 0x1417ced60
namespace ns_hkDataWorldDict_ObjectTracker_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkDataWorldDict_ObjectTracker_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xb8);
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_operator_new

// @f4 0x1417ced90
namespace ns_hkDataRefCounted_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkDataRefCounted_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkDataRefCounted_operator_new

// @f4 0x1417cedc0
namespace ns_hkPointerMap_operator_delete_hkDataObjectDict {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkPointerMap_operator_delete_hkDataObjectDict(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hkPointerMap_operator_delete_hkDataObjectDict

// @f4 0x1417cee00
namespace ns_hkDataClassDict_Enum_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkDataClassDict_Enum_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkDataClassDict_Enum_operator_delete

// @f4 0x1417cee40
namespace ns_InternedStringRefCounted_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void InternedStringRefCounted_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_InternedStringRefCounted_operator_delete

// @f4 0x1417cee90
namespace ns_hkDataWorldDict_ObjectTracker_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkDataWorldDict_ObjectTracker_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xb8);
    }
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_operator_delete

// @f4 0x1417ceed0
namespace ns_hkDataRefCounted_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkDataRefCounted_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkDataRefCounted_operator_delete

// @f4 0x1417cef20
namespace ns_hkDataWorld_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkDataWorld_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkDataWorld_operator_delete

// @f4 0x1417cef70
namespace ns_hkDataWorldDict_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkDataWorldDict_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkDataWorldDict_operator_delete

// @f4 0x1417cefc0
namespace ns_hkRefPtr_InternedStringRefCounted_operator_assign {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_InternedStringRefCounted_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_InternedStringRefCounted_operator_assign
