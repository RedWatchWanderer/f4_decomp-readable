// Functions of bshavok/BSConnectPoint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141d6c0b0
namespace ns_BSTScatterTableBase_SetAtImpl_NiPointer_NiAVObject_BSFlattenedBoneRef {
extern "C" {
void __fastcall BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t val, uint32_t seed);
bool __fastcall BSTScatterTableKernel_SetAt_BSConnectPoint(void* self, void* entries, uint32_t hash, const void* key, const void* val, void* functor);
void __fastcall BSTScatterTableBase_Rehash_BSConnectPoint(void* self);
}

struct ScatterBaseNode {
    uint8_t pad00[0x2018];
    void* entries;

    // src: PC_PDB_2019 0x141d6c0b0
    bool SetAtImpl(const uint64_t* key, const void* val);
};

bool ScatterBaseNode::SetAtImpl(const uint64_t* key, const void* val) {
    uint32_t hash;
    uint8_t functor;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    uint32_t h = hash;
    bool ok = BSTScatterTableKernel_SetAt_BSConnectPoint(this, entries, h, key, val, &functor);
    while (!ok) {
        BSTScatterTableBase_Rehash_BSConnectPoint(this);
        ok = BSTScatterTableKernel_SetAt_BSConnectPoint(this, entries, h, key, val, &functor);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiPointer_NiAVObject_BSFlattenedBoneRef

// @f4 0x141d6c1e0
namespace ns_BSTArray_SetSize_BSConnectPoint {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void __fastcall MemoryManager_UpdateInitState(char*, uint32_t*);
void __fastcall MemoryManager_Deallocate(void*, void*, bool);
void __fastcall BSFixedString_dtor(void*);
bool __fastcall BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems_Workshop_7(void*, uint32_t, uint32_t);
}

struct RefObj {
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr() : ptr(0) {}
    __forceinline ~SmartPtr() {
        RefObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                BSFixedString_dtor(reinterpret_cast<char*>(p) + 0x10);
                BSFixedString_dtor(reinterpret_cast<char*>(p) + 0x8);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
            }
        }
    }
};

struct SmartPtrHeapAlloc {
    SmartPtr* data;
    uint32_t capacity;
    uint32_t pad;
};

struct SmartPtrArray : public SmartPtrHeapAlloc {
    uint32_t size;

    __forceinline void ConstructItems(uint32_t start, uint32_t count) {
        SmartPtr* p = &data[start];
        if (count != 0) {
            size_t i = count;
            do {
                new (p) SmartPtr();
                ++p;
            } while (--i);
        }
    }

    __forceinline void Clear() {
        if (data) {
            SmartPtr* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~SmartPtr();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // src: PC_PDB_2019 0x141d6c1e0
    bool BSTArray_SetSize_BSConnectPoint(uint32_t newSize);
};

bool SmartPtrArray::BSTArray_SetSize_BSConnectPoint(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(SmartPtr));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(SmartPtr));
        }
        if (ok) {
            ConstructItems(size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_Workshop_7(this, newSize, size - newSize);
    } else {
        ConstructItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BSConnectPoint

// @f4 0x141d6c3c0
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BSFlattenedBoneRef {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// The source of the copy: a reference-counted pointer and a 32-bit value.
struct PointerWithValueSource6c3c0
{
	NiPointer<NiRefObject> m_object;  // 00
	unsigned int           m_value;   // 08
};

// A reference-counted pointer at +8 and a 32-bit value at +0x10; BSTScatterTableDefaultKVStorage_SetValue_BSFlattenedBoneRef copies both from a source, the pointer
// as a counted assignment written out (new reference taken before the old one is dropped).
struct PointerWithValue6c3c0
{
	void*                  unk00;     // 00
	NiPointer<NiRefObject> m_object;  // 08
	unsigned int           m_value;   // 10

	void BSTScatterTableDefaultKVStorage_SetValue_BSFlattenedBoneRef(const PointerWithValueSource6c3c0& a_source);
};

void PointerWithValue6c3c0::BSTScatterTableDefaultKVStorage_SetValue_BSFlattenedBoneRef(const PointerWithValueSource6c3c0& a_source)
{
	NiRefObject* object = a_source.m_object.m_object;
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_source.m_value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BSFlattenedBoneRef

// @f4 0x141d6c420
namespace ns_BSTScatterTableEntry_SetValue_BSFlattenedBoneRef {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// The source of the copy: a reference-counted pointer and a 32-bit value.
struct PointerWithValueSource6c420
{
	NiPointer<NiRefObject> m_object;  // 00
	unsigned int           m_value;   // 08
};

// A reference-counted pointer at +8 and a 32-bit value at +0x10; BSTScatterTableEntry_SetValue_BSFlattenedBoneRef copies both from a source, the pointer
// as a counted assignment written out (new reference taken before the old one is dropped).
struct PointerWithValue6c420
{
	void*                  unk00;     // 00
	NiPointer<NiRefObject> m_object;  // 08
	unsigned int           m_value;   // 10

	void BSTScatterTableEntry_SetValue_BSFlattenedBoneRef(const PointerWithValueSource6c420& a_source);
};

void PointerWithValue6c420::BSTScatterTableEntry_SetValue_BSFlattenedBoneRef(const PointerWithValueSource6c420& a_source)
{
	NiRefObject* object = a_source.m_object.m_object;
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_source.m_value;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_BSFlattenedBoneRef

// @f4 0x141d6c480
namespace ns_BSConnectPoint_ConnectPointName_SuffixEqual {
struct NamedObject;

// Returns the name stored inside object.
inline const char* GetName(const NamedObject* object) {
    return reinterpret_cast<const char*>(object) + 0x80;
}

// True when either name is empty or both name the same thing, ignoring case.
bool BSConnectPoint_ConnectPointName_SuffixEqual(const NamedObject* first, const NamedObject* second) {
    const char* firstName = GetName(first);
    if (*firstName) {
        const char* secondName = GetName(second);
        if (*secondName) {
            return _stricmp(firstName, secondName) == 0;
        }
    }
    return true;
}
}   // namespace ns_BSConnectPoint_ConnectPointName_SuffixEqual
