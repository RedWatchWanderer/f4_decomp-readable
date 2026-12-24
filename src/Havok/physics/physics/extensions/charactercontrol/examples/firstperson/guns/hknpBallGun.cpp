// Functions of Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpBallGun in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f8b310
namespace ns_hknpBallGun_reset {
extern "C" void hknpWorld_removeBodies(void*, void*, int, int);

struct hknpWorld
{
};

struct hknpBodyQueue
{
    int* m0;
    int m8;
    int mc;
    uint8_t pad10[4];
    int m14;
};

struct hknpBallBody
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(int, hknpWorld*);
};

struct hknpBallGun
{
    void reset(hknpWorld* world);

    uint8_t pad0[0x28];
    hknpBallBody** m28;
    int m30;
    uint8_t pad34[0x3c];
    hknpBodyQueue* m70;
};

void hknpBallGun::reset(hknpWorld* world)
{
    hknpBodyQueue* queue = m70;
    if (queue->m14 == 0)
        return;

    int bodyId;
    do
    {
        bodyId = queue->m0[queue->mc];
        ++queue->mc;
        if (queue->mc == queue->m8)
            queue->mc = 0;
        --queue->m14;

        int lastBody = m30 - 1;
        int64_t bodyIndex = lastBody;
        if (lastBody >= 0)
        {
            do
            {
                hknpBallBody* body = m28[bodyIndex];
                body->vf5(bodyId, world);
                --bodyIndex;
            } while (bodyIndex >= 0);
        }

        hknpWorld_removeBodies(world, &bodyId, 1, 1);
        queue = m70;
    } while (queue->m14 != 0);
}
}   // namespace ns_hknpBallGun_reset

// @f4 0x141f8b3c0
namespace ns_hkAllocateChunk_hknpBodyId {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

class ChunkAllocator
{
public:
    virtual void unknown000();
    virtual int* unknown008(int size);
};

struct ThreadLocalStorage
{
    uint8_t unknown000[0x58];
    ChunkAllocator* unknown058;
};

int* hkAllocateChunk_hknpBodyId(int numberOfObjects, int cl)
{
    ThreadLocalStorage* storage = (ThreadLocalStorage*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return storage->unknown058->unknown008(numberOfObjects * 4);
}
}   // namespace ns_hkAllocateChunk_hknpBodyId

// @f4 0x141f8b3f0
namespace ns_hkDeallocateChunk_hknpBodyId {
extern uint32_t hkMemoryRouter_s_memoryRouter;

class Allocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(int* address, uint32_t size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

void hkDeallocateChunk_hknpBodyId(int* address, int count, int alignment)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = data->allocator;
    allocator->unknown010(address, count * 4);
}
}   // namespace ns_hkDeallocateChunk_hknpBodyId

// @f4 0x141f8b430
namespace ns_hkQueue_hknpBodyId_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* hkQueue_hknpBodyId_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_hkQueue_hknpBodyId_ctor

// @f4 0x141f8b450
namespace ns_hknpFirstPersonGun_SweepSphereOut_ctor {
class hknpFirstPersonGun {
public:
    struct SweepSphereOut {
        SweepSphereOut();
    };
};

// src: PC_PDB_2019 0x141f8b450
hknpFirstPersonGun::SweepSphereOut::SweepSphereOut() {
}
}   // namespace ns_hknpFirstPersonGun_SweepSphereOut_ctor

// @f4 0x141f8b460
namespace ns_hkQueue_hknpBodyId_dtor {
struct Object
{
    void* data;
    uint32_t size;
};

struct TlsHolder
{
    char unk00[0x58];
    void* unk58;
};

struct Vtable
{
    void* pad00;
    void* pad08;
    void (*unk10)(void* self, void* data, uint32_t bytes);
};

extern DWORD hkMemoryRouter_s_memoryRouter;

void hkQueue_hknpBodyId_dtor(Object* array)
{
    uint32_t count = array->size;
    if (count == 0)
        return;

    void* data = array->data;
    TlsHolder* holder = (TlsHolder*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* target = holder->unk58;
    Vtable* vt = *(Vtable**)target;
    vt->unk10(target, data, count * 4);
}
}   // namespace ns_hkQueue_hknpBodyId_dtor

// @f4 0x141f8b4b0
namespace ns_hkQueue_hknpBodyId_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkQueue_hknpBodyId_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace ns_hkQueue_hknpBodyId_operator_new

// @f4 0x141f8b4e0
namespace ns_hkQueue_hknpBodyId_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkQueue_hknpBodyId_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkQueue_hknpBodyId_operator_delete

// @f4 0x141f8b520
namespace ns_hknpBallGun_operator_delete {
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

void hknpBallGun_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpBallGun_operator_delete

// @f4 0x141f8b590
namespace ns_hkQueue_hknpBodyId_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkQueue_hknpBodyId_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkQueue_hknpBodyId_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkQueue_hknpBodyId_scalar_deleting_dtor

// @f4 0x141f8b5e0
namespace ns_hknpBallGun_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpBallGun_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpBallGun_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpBallGun_scalar_deleting_dtor

// @f4 0x141f8b670
namespace ns_hkQueue_hknpBodyId_enqueue {
// Havok 2014.1 hknpTypes.h
struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

// Havok 2014.1 hkQueue.h / hkQueue.inl

template <typename T>
class hkQueue
{
public:
	void setCapacity(int n);
	void enqueue(const T& element);

private:
	inline void increaseCapacity()
	{
		if (m_capacity == 0)
		{
			setCapacity(8);
		}
		else
		{
			setCapacity(m_capacity * 2);
		}
	}

	T* m_data;
	int m_capacity;
	int m_head;
	int m_tail;
	int m_elementsInUse;
};

// src: PC_PDB_2019 0x141f8b670
template <>
void hkQueue<hknpBodyId>::enqueue(const hknpBodyId& element)
{
	if (m_elementsInUse >= m_capacity)
	{
		increaseCapacity();
	}

	if (m_tail == m_capacity)
	{
		m_tail = 0;
	}

	m_data[m_tail++] = element;

	m_elementsInUse++;
}
}   // namespace ns_hkQueue_hknpBodyId_enqueue

// @f4 0x141f8b710
namespace ns_hknpFirstPersonGun_initGun {
// Empty stub: returns immediately without touching any state.
void hknpFirstPersonGun_initGun() {
}
}   // namespace ns_hknpFirstPersonGun_initGun

// @f4 0x141f8b720
namespace ns_hkQueue_hknpBodyId_isEmpty {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkQueue_hknpBodyId_isEmpty(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m14 == 0);
    return apArg2;
}
}   // namespace ns_hkQueue_hknpBodyId_isEmpty

// @f4 0x141f8b730
namespace ns_hkQueue_hknpBodyId_releaseMemory {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void hkQueue_hknpBodyId_releaseMemory(Object* apArg1)
{
    int value3 = apArg1->m8;
    if (apArg1->m8 != 0)
    {
        int value = apArg1->m8;
        void* value2 = apArg1->m0;
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(value2, value * 4);
        value3 = value;
    }
}
}   // namespace ns_hkQueue_hknpBodyId_releaseMemory

// @f4 0x141f8b780
namespace ns_hkQueue_hknpBodyId_setCapacity {
struct VObject {
    virtual void Unk_00();
    virtual __int64 Unk_01(int);
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02(__int64, int);
};
typedef __int64 (*Callback)(int);

extern unsigned char imp_TlsGetValue[];
extern unsigned char hkMemoryRouter_s_memoryRouter[];
void hkString_memCpy(__int64, __int64, int);

void hkQueue_hknpBodyId_setCapacity(__int64 obj, int value)
{
    unsigned int value3;
    unsigned int value4;
    unsigned int value5;
    __int64 value6;
    __int64 value7;
    unsigned int value8;
    unsigned int value9;
    __int64 value10;
    unsigned int value11;
    __int64 value12;
    __int64 value13;
    unsigned int value14;
    unsigned int value15;
    unsigned int value16;
    unsigned int value17;
    __int64 value18;
    unsigned int value2 = *(int*)((char*)obj + 8);
    if ((int)value2 < (int)(unsigned int)value) {
        value3 = *(int*)hkMemoryRouter_s_memoryRouter;
        value4 = value2 + value2;
        value5 = (int)value4 >= (int)(unsigned int)value ? value4 : value;
        value6 = ((VObject*)*(__int64*)((char*)((Callback)*(__int64*)imp_TlsGetValue)((int)value3) + 0x58))->Unk_01((int)(value5 << 2));
        if (value6 != 0) {
            value7 = *(__int64*)obj;
            if (value7 != 0) {
                value8 = *(int*)((char*)obj + 0x14);
                if (value8 != 0) {
                    value9 = *(int*)((char*)obj + 0x10);
                    value10 = *(int*)((char*)obj + 0xc);
                    if ((int)value9 <= (int)(unsigned int)value10) {
                        value11 = *(int*)((char*)obj + 8) - (unsigned int)value10;
                        hkString_memCpy(value6, value7 + (value10 << 2), value11 << 2);
                        value12 = *(__int64*)obj;
                        value13 = value6 + ((__int64)(int)value11 << 2);
                        value14 = value9 << 2;
                    } else {
                        value12 = value7 + (value10 << 2);
                        value14 = value8 << 2;
                        value13 = value6;
                    }
                    hkString_memCpy(value13, value12, value14);
                }
                value15 = *(int*)((char*)obj + 0x14);
                *(int*)((char*)obj + 0xc) = 0;
                *(int*)((char*)obj + 0x10) = value15;
            }
        }
        value16 = *(int*)((char*)obj + 8);
        if (value16 != 0) {
            value17 = *(int*)hkMemoryRouter_s_memoryRouter;
            value18 = *(__int64*)obj;
            ((VObject2*)*(__int64*)((char*)((Callback)*(__int64*)imp_TlsGetValue)((int)value17) + 0x58))->Unk_02(value18, (int)(value16 << 2));
        }
        *(__int64*)obj = value6;
        *(int*)((char*)obj + 8) = value5;
    }
}
}   // namespace ns_hkQueue_hknpBodyId_setCapacity

// @f4 0x141f8b890
namespace ns_hknpFirstPersonGun_stepGun {
// Empty stub: returns immediately without touching any state.
void hknpFirstPersonGun_stepGun() {
}
}   // namespace ns_hknpFirstPersonGun_stepGun
