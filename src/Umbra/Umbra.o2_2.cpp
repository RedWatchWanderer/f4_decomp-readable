// Functions of Umbra/Umbra in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <new>
#include <process.h>

// @f4 0x14291b080
namespace ns_Umbra_normalize_Umbra_Vector4 {
// Reference: FNV niquaternion.cpp; target normalizes a separate input, preserving zero length.
extern float sqrtf_2(float);
extern const double real_3ff0000000000000;
struct Quaternion {float x,y,z,w;Quaternion(float a,float b,float c,float d):x(a),y(b),z(c),w(d){}Quaternion(const Quaternion& b):x(b.x),y(b.y),z(b.z),w(b.w){}Quaternion& operator=(const Quaternion& b){x=b.x;y=b.y;z=b.z;w=b.w;return *this;}Quaternion operator*(float scale)const{return Quaternion(scale*x,scale*y,scale*z,scale*w);}Quaternion& Umbra_normalize(const Quaternion&);};
Quaternion& Quaternion::Umbra_normalize(const Quaternion& other){Quaternion value(other);float length=sqrtf_2(value.y*value.y+value.x*value.x+value.z*value.z+value.w*value.w);if(length!=0.0f){float scale=(float)(real_3ff0000000000000/(double)length);value=value*scale;}*this=value;return *this;}
}   // namespace ns_Umbra_normalize_Umbra_Vector4

// @f4 0x14291bdf0
namespace ns_Umbra_callDestructor_Umbra_ImpCriticalSection {
extern void (*imp_DeleteCriticalSection)(void);

void Umbra_callDestructor_Umbra_ImpCriticalSection(void)
{
    imp_DeleteCriticalSection();
    return;
}
}   // namespace ns_Umbra_callDestructor_Umbra_ImpCriticalSection

// @f4 0x14291be00
namespace ns_Umbra_callDestructor_Umbra_ImpMutex {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* apHandle);

int Umbra_callDestructor_Umbra_ImpMutex(void** apThis)
{
	return CloseHandle(*apThis);
}
}   // namespace ns_Umbra_callDestructor_Umbra_ImpMutex

// @f4 0x14291be10
namespace ns_Umbra_callDestructor_Umbra_ImpThread {
class Allocator {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Free(void* block);  // slot 2
};
struct Object {
    char pad00[0x28];
    Allocator* allocator;  // 28
    CRITICAL_SECTION* lock;          // 30
};
void Umbra_ImpThread_waitToFinish(Object* object, int32_t timeout);

// Waits for the object (Umbra_ImpThread_waitToFinish, no timeout), then destroys and frees its lock.
void Umbra_callDestructor_Umbra_ImpThread(Object* object)
{
    Umbra_ImpThread_waitToFinish(object, -1);
    if (object->lock) {
        DeleteCriticalSection(object->lock);
        object->allocator->Free(object->lock);
    }
}
}   // namespace ns_Umbra_callDestructor_Umbra_ImpThread

// @f4 0x14291be50
namespace ns_Umbra_callDestructor_Umbra_Thread {
extern "C" void Umbra_ImpThread_waitToFinish(void* self, uint32_t flags);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* cs);
extern "C" void* imp_DeleteCriticalSection;

struct Cls {
    void* unk00;
    void* unk08;
};

struct Node {
    uint8_t unk00[0x28];
    void* unk28;
    void* unk30;
};

extern "C" void Umbra_callDestructor_Umbra_Thread(Cls* self)
{
    Node* node = static_cast<Node*>(self->unk08);
    if (node != nullptr) {
        Umbra_ImpThread_waitToFinish(node, 0xFFFFFFFF);
        void* cs = node->unk30;
        if (cs != nullptr) {
            DeleteCriticalSection(cs);
            void* a = node->unk28;
            void* b = node->unk30;
            void** vt = *reinterpret_cast<void***>(a);
            reinterpret_cast<void(*)(void*, void*)>(vt[2])(a, b);
        }
        void* p = self->unk00;
        void* q = self->unk08;
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vt[2])(p, q);
    }
}
}   // namespace ns_Umbra_callDestructor_Umbra_Thread

// @f4 0x14291c410
namespace ns_Umbra_ImpCriticalSection_scalar_deleting_dtor {
void operator_delete_void(void* memory);

// Destroys the critical section, freeing it when flags bit 0 is set.
CRITICAL_SECTION* Umbra_ImpCriticalSection_scalar_deleting_dtor(CRITICAL_SECTION* section, uint32_t flags)
{
    DeleteCriticalSection(section);
    if (flags & 1) {
        operator_delete_void(section);
    }
    return section;
}
}   // namespace ns_Umbra_ImpCriticalSection_scalar_deleting_dtor

// @f4 0x14291c440
namespace ns_Umbra_ImpMutex_scalar_deleting_dtor {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

void FreeDefaultAlignedAllocation(void* p);

class HandleOwner
{
public:
    ~HandleOwner() throw() { CloseHandle(handle); }

    static void operator delete(void* memory) { FreeDefaultAlignedAllocation(memory); }

    void* Umbra_ImpMutex_scalar_deleting_dtor(uint32_t flags);

    void* handle;       // 0x00
};

void* HandleOwner::Umbra_ImpMutex_scalar_deleting_dtor(uint32_t flags)
{
    this->HandleOwner::~HandleOwner();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_Umbra_ImpMutex_scalar_deleting_dtor

// @f4 0x14291c480
namespace ns_Umbra_ImpSemaphore_scalar_deleting_dtor {
struct Object {
    HANDLE handle;
};
void operator_delete_void(void* memory);

// Closes the handle, freeing the object when flags bit 0 is set.
Object* Umbra_ImpSemaphore_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    CloseHandle(object->handle);
    object->handle = 0;
    if (flags & 1) {
        operator_delete_void(object);
    }
    return object;
}
}   // namespace ns_Umbra_ImpSemaphore_scalar_deleting_dtor

// @f4 0x14291c4c0
namespace ns_Umbra_ImpThread_scalar_deleting_dtor {
extern "C" void Umbra_ImpThread_waitToFinish(void* self, int32_t flags);
extern "C" void* imp_DeleteCriticalSection;
extern "C" void operator_delete_void(void* ptr);

struct Cls {
    uint8_t unk00[0x28];
    void* allocator;
    void* criticalSection;
};

extern "C" Cls* Umbra_ImpThread_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    Umbra_ImpThread_waitToFinish(self, -1);
    if (self->criticalSection != nullptr) {
        typedef void(__stdcall* DeleteCriticalSectionFn)(void*);
        reinterpret_cast<DeleteCriticalSectionFn>(imp_DeleteCriticalSection)(self->criticalSection);
        void** vtable = *reinterpret_cast<void***>(self->allocator);
        typedef void(__fastcall* FreeFn)(void*, void*);
        reinterpret_cast<FreeFn>(vtable[2])(self->allocator, self->criticalSection);
    }
    if (flags & 1) {
        operator_delete_void(self);
    }
    return self;
}
}   // namespace ns_Umbra_ImpThread_scalar_deleting_dtor

// @f4 0x14291c510
namespace ns_Umbra_Runnable_scalar_deleting_dtor {
void operator_delete_void(void *object);

extern void *Umbra_Runnable_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Umbra_Runnable_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &Umbra_Runnable_vftable;
    if (flags & 1)
        operator_delete_void(object);
    return object;
}
}   // namespace ns_Umbra_Runnable_scalar_deleting_dtor

// @f4 0x14291c540
namespace ns_Umbra_Thread_scalar_deleting_dtor {
uint64_t operator_delete_void(uint64_t);
uint64_t Umbra_ImpThread_waitToFinish(uint64_t, uint32_t);
class DispatchInterface_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t Umbra_Thread_scalar_deleting_dtor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value151 == 0)) {
        Umbra_ImpThread_waitToFinish(value151, (arg2 | 0xffffffffu));
        const uint64_t value401 = *reinterpret_cast<const uint64_t*>(value151 + 0x30);
        if (!(value401 == 0)) {
            DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(value401));
            const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value151 + 0x28);
            const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value151 + 0x30);
            const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value551);
            reinterpret_cast<DispatchInterface_42*>(value551)->Invoke(value591);
        }
        const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value761 = *reinterpret_cast<const uint64_t*>(value691);
        reinterpret_cast<DispatchInterface_4f*>(value691)->Invoke(value721);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        operator_delete_void(arg1);
    }
    return arg1;
}
}   // namespace ns_Umbra_Thread_scalar_deleting_dtor

// @f4 0x14291ce00
namespace ns_Umbra_crc32Hash_u_char_u_int64 {
extern const uint32_t Umbra_crc32Hash_data[256];

// CRC-32 of the buffer.
uint32_t Umbra_crc32Hash_u_char_u_int64(const void* buffer, size_t length) {
    const uint8_t* data = static_cast<const uint8_t*>(buffer);
    uint32_t crc = 0xffffffff;
    while (length--) {
        crc = Umbra_crc32Hash_data[(static_cast<uint64_t>(*data++) ^ crc) & 0xff] ^ (crc >> 8);
    }
    return ~crc;
}
}   // namespace ns_Umbra_crc32Hash_u_char_u_int64

// @f4 0x14291ce50
namespace ns_Umbra_crc32Hash_u_int_u_int64 {
extern const unsigned int Umbra_crc32Hash_data[256];

namespace Umbra
{
// src: PDB 1.10.155 0x14291ce50 (Umbra::crc32Hash)
unsigned int crc32Hash(const unsigned int* data, size_t size)
{
    unsigned int crc = 0xffffffff;
    for (; size; size -= 4)
    {
        unsigned int word = *data++;
        for (int i = 0; i < 4; i++)
        {
            crc = Umbra_crc32Hash_data[(crc ^ word) & 0xff] ^ (crc >> 8);
            word >>= 8;
        }
    }
    return ~crc;
}
}
}   // namespace ns_Umbra_crc32Hash_u_int_u_int64
