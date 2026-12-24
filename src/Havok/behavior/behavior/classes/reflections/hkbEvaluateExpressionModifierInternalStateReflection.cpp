// Functions of Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141de2330
namespace ns_finishLoadedObjecthkbEvaluateExpressionModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbEvaluateExpressionModifierInternalState_vftable;

void finishLoadedObjecthkbEvaluateExpressionModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbEvaluateExpressionModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbEvaluateExpressionModifierInternalState

// @f4 0x141de2350
namespace ns_cleanupLoadedObjecthkbEvaluateExpressionModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEvaluateExpressionModifierInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbEvaluateExpressionModifierInternalState

// @f4 0x141de2360
namespace ns_getVtablehkbEvaluateExpressionModifierInternalState {
extern unsigned char hkbEvaluateExpressionModifierInternalState_vftable[];

void* getVtablehkbEvaluateExpressionModifierInternalState()
{
    return hkbEvaluateExpressionModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbEvaluateExpressionModifierInternalState

// @f4 0x141de2370
namespace ns_hkArrayUtil_destruct_hkbEvaluateExpressionModifier {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hkbEvaluateExpressionModifier() {
}
}   // namespace ns_hkArrayUtil_destruct_hkbEvaluateExpressionModifier

// @f4 0x141de2380
namespace ns_hkArray_ctor_hkbEvaluateExpressionModifier {
struct Obj
{
    void* hkArray_ctor_hkbEvaluateExpressionModifier();
};

void* Obj::hkArray_ctor_hkbEvaluateExpressionModifier()
{
    return this;
}
}   // namespace ns_hkArray_ctor_hkbEvaluateExpressionModifier

// @f4 0x141de2390
namespace ns_hkArrayBase_hkbEvaluateExpressionModifier_InternalExpressionData_ctor {
struct Obj
{
    void* hkArrayBase_hkbEvaluateExpressionModifier_InternalExpressionData_ctor();
};

void* Obj::hkArrayBase_hkbEvaluateExpressionModifier_InternalExpressionData_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hkbEvaluateExpressionModifier_InternalExpressionData_ctor

// @f4 0x141de23a0
namespace ns_hkbEvaluateExpressionModifierInternalState_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbEvaluateExpressionModifierInternalState_vftable[];

Object* hkbEvaluateExpressionModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = hkbEvaluateExpressionModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbEvaluateExpressionModifierInternalState_ctor

// @f4 0x141de23b0
namespace ns_hkArray_dtor_hkbEvaluateExpressionModifier {
// src: PC_PDB_2019 0x141de23b0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

namespace hkbEvaluateExpressionModifier
{
	class InternalExpressionData;
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141de23b0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141de23b0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_dtor_hkbEvaluateExpressionModifier

// @f4 0x141de2420
namespace ns_hkbEvaluateExpressionModifierInternalState_dtor {
class Object;

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object hkContainerHeapAllocator_s_alloc;
extern char hkBaseObject_vftable;

struct HalfBuffer {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t field18;
    int32_t count;
};

void hkbEvaluateExpressionModifierInternalState_dtor(HalfBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = reinterpret_cast<const void* const*>(&hkBaseObject_vftable);
}
}   // namespace ns_hkbEvaluateExpressionModifierInternalState_dtor

// @f4 0x141de2490
namespace ns_hkbEvaluateExpressionModifierInternalState_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbEvaluateExpressionModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbEvaluateExpressionModifierInternalState_operator_delete

// @f4 0x141de2580
namespace ns_hkArrayBase_clearAndDeallocate_hkbEvaluateExpressionModifier {
// src: PC_PDB_2019 0x141de2580
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct StandIn
{
	unsigned short m_value;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141de2580
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<StandIn>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkbEvaluateExpressionModifier

// @f4 0x141de25f0
namespace ns_hkArray_clearAndDeallocate_hkbEvaluateExpressionModifier {
// src: PC_PDB_2019 0x141de25f0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

namespace hkbEvaluateExpressionModifier
{
	class InternalExpressionData;
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141de25f0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141de25f0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hkbEvaluateExpressionModifier

// @f4 0x142afb910
namespace ns_init_hkbEvaluateExpressionModifierInternalStateClass {
extern unsigned char hkbEvaluateExpressionModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbEvaluateExpressionModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEvaluateExpressionModifierInternalStateClass()
{
    hkClass_ctor(hkbEvaluateExpressionModifierInternalStateClass, "hkbEvaluateExpressionModifierInternalState", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkbEvaluateExpressionModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbEvaluateExpressionModifierInternalStateClass

// @f4 0x142afb980
namespace ns_init_hkbEvaluateExpressionModifierInternalStateTypeInfo {
extern const char* hkbEvaluateExpressionModifierInternalStateTypeInfo;
extern const char* hkbEvaluateExpressionModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbEvaluateExpressionModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbEvaluateExpressionModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbEvaluateExpressionModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbEvaluateExpressionModifierInternalStateTypeInfo_m_size;
void* getVtablehkbEvaluateExpressionModifierInternalState();
void finishLoadedObjecthkbEvaluateExpressionModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbEvaluateExpressionModifierInternalState(void* apObject);

void init_hkbEvaluateExpressionModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbEvaluateExpressionModifierInternalState();
	hkbEvaluateExpressionModifierInternalStateTypeInfo = "hkbEvaluateExpressionModifierInternalState";
	hkbEvaluateExpressionModifierInternalStateTypeInfo_m_scopedName = "!hkbEvaluateExpressionModifierInternalState";
	hkbEvaluateExpressionModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbEvaluateExpressionModifierInternalState;
	hkbEvaluateExpressionModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbEvaluateExpressionModifierInternalState;
	hkbEvaluateExpressionModifierInternalStateTypeInfo_m_vtable = pType;
	hkbEvaluateExpressionModifierInternalStateTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbEvaluateExpressionModifierInternalStateTypeInfo
