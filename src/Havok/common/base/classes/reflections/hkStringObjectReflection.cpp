// Functions of Havok/common/base/classes/reflections/hkStringObjectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5e60
namespace ns_finishLoadedObjecthkStringObject {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hkStringObject_vftable[];

void finishLoadedObjecthkStringObject(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(hkStringObject_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((arg1 + 16));
    }
}
}   // namespace ns_finishLoadedObjecthkStringObject

// @f4 0x141de5e90
namespace ns_cleanupLoadedObjecthkStringObject {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkStringObject(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkStringObject

// @f4 0x141de5ea0
namespace ns_getVtablehkStringObject {
// src: PC_PDB_2019 0x141de5ea0
//
// A generated vtable getter for a type whose constructor is inline: the object is
// built with the finish-loaded flag clear and its first word is the table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkStringPtr
{
public:
	hkStringPtr(hkFinishLoadedObjectFlag flag);

	void* m_pString;   // +0
};

class hkStringObject
{
public:
	hkStringObject(hkFinishLoadedObjectFlag flag) : m_name(flag)
	{
	}

	virtual void ReservedVfunc();
	void* m_pUnused08;   // +8
	hkStringPtr m_name;  // +0x10
};

void* getVtablehkStringObject()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkStringObject obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehkStringObject

// @f4 0x141de5ed0
namespace ns_hkStringObject_ctor {
// src: PC_PDB_2019 0x141de5ed0
// hkStringObject constructor: installs the vtable and starts the string member empty.

class hkFinishLoadedObjectFlag
{
public:
	int m_finishing;
};

class __declspec(align(16)) hkStringPtr
{
public:
	hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkStringObject
{
public:
	hkStringObject(hkFinishLoadedObjectFlag flag);

	virtual ~hkStringObject();

	hkStringPtr m_string;   // 0x10
};

hkStringObject::hkStringObject(hkFinishLoadedObjectFlag flag)
	: m_string(flag)
{
}
}   // namespace ns_hkStringObject_ctor

// @f4 0x141de5f00
namespace ns_hkStringObject_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);

void* hkStringObject_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkStringObject_dtor

// @f4 0x141de5f40
namespace ns_hkStringObject_operator_delete {
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t);

extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    int16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
};

class hkStringObject : public hkReferencedObject {
public:
    hkStringPtr m_string;

    static void operator delete(void* p, unsigned __int64 nbytes);
};

// src: PC_PDB_2019 0x141de5f40
void hkStringObject::operator delete(void* p, unsigned __int64 nbytes)
{
    hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
    unsigned __int64 size = nbytes;
    uint16_t storedSize = object->m_memSizeAndFlags;
    if (storedSize != 0xffff) {
        size = storedSize;
    }
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        reinterpret_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
    heap->blockFree(p, static_cast<int>(size));
}
}   // namespace ns_hkStringObject_operator_delete

// @f4 0x142afe780
namespace ns_init_hkStringObjectClass {
extern unsigned char hkStringObjectClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkStringObjectClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkStringObjectClass()
{
    hkClass_ctor(hkStringObjectClass, "hkStringObject", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hkStringObjectClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkStringObjectClass

// @f4 0x142afe7f0
namespace ns_init_hkStringObjectTypeInfo {
extern const char* hkStringObjectTypeInfo;
extern const char* hkStringObjectTypeInfo_m_scopedName;
extern void* hkStringObjectTypeInfo_m_finishLoadedObjectFunction;
extern void* hkStringObjectTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkStringObjectTypeInfo_m_vtable;
extern unsigned __int64 hkStringObjectTypeInfo_m_size;
void* getVtablehkStringObject_hkStringObjectReflection();
void finishLoadedObjecthkStringObject(void* apObject);
void cleanupLoadedObjecthkStringObject(void* apObject);

void init_hkStringObjectTypeInfo()
{
	void* pType = getVtablehkStringObject_hkStringObjectReflection();
	hkStringObjectTypeInfo = "hkStringObject";
	hkStringObjectTypeInfo_m_scopedName = "!hkStringObject";
	hkStringObjectTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkStringObject;
	hkStringObjectTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkStringObject;
	hkStringObjectTypeInfo_m_vtable = pType;
	hkStringObjectTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkStringObjectTypeInfo
