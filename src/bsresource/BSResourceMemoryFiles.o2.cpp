// Functions of bsresource/BSResourceMemoryFiles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>

// @f4 0x141b8ced0
namespace ns_BSResource_MemoryFileLocation_ctor {
extern unsigned char BSResource_MemoryFileLocation_vftable[];
extern unsigned char BSTScatterTableKernel_deadbeef_362[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
__int64 MemoryManager_Allocate(__int64, __int64, int, int);
void MemoryManager_UpdateInitState(__int64, __int64, int);
__int64 BSReadWriteLock_ctor(__int64);
void BSFixedString_ctor_char(__int64, __int64);

struct VolPointer
{
    void* volatile value; // +0x0
};

__int64 BSResource_MemoryFileLocation_ctor(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    __int64 v1027;
    unsigned int v1028;
    __int64 v1029;
    unsigned int v1030;
    __int64 v1035;
    unsigned int v1044;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1052;
    __int64 v1061;
    __int64 v1062;
    __int64 v1079;
    v1004 = (__int64)((__int64)BSResource_MemoryFileLocation_vftable);
    v1005 = (__int64)((__int64)(a1));
    v1006 = (__int64)((__int64)(a0));
    *(unsigned char*)((char*)((__int64)(a0)) + 8) = (unsigned char)((unsigned char)0);
    v1007 = (unsigned int)((int)1);
    v1008 = (unsigned int)((int)31);
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1004);
    L141b8cf00:;
    v1009 = (unsigned int)(v1008);
    v1008 = (unsigned int)(v1008 - (unsigned int)1);
    if (v1009 != (unsigned int)0) {
        v1007 = (unsigned int)(v1007 + v1007);
        if (v1007 < (unsigned int)16) goto L141b8cf00;
    }
    v1010 = (__int64)((__int64)BSTScatterTableKernel_deadbeef_362);
    *(int*)((char*)((__int64)(a0)) + 28) = (int)(v1007);
    *(int*)((char*)((__int64)(a0)) + 32) = (int)(v1007);
    *(__int64*)((char*)((__int64)(a0)) + 40) = (__int64)(v1010);
    *(int*)((char*)((__int64)(a0)) + 36) = (int)(v1007);
    if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
        v1011 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
        v1012 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
        MemoryManager_UpdateInitState((__int64)(v1012), (__int64)(v1011), (int)((int)(v1008)));
    }
    v1026 = (unsigned int)(v1007);
    v1027 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
    v1028 = (unsigned int)((unsigned int)0);
    v1029 = (__int64)(v1026 << (unsigned char)5);
    v1030 = (unsigned int)((unsigned int)0);
    v1035 = (__int64)MemoryManager_Allocate((__int64)(v1027), (__int64)(v1029), (int)((int)(v1030)), (int)((int)(v1028)));
    *(__int64*)((char*)(v1006) + 56) = (__int64)(v1035);
    if (v1035 != (__int64)0) {
        v1044 = (unsigned int)(*(int*)((char*)(v1006) + 28));
        if (v1044 != (unsigned int)0) {
            v1045 = (__int64)(v1035 + (__int64)24);
            v1046 = (unsigned int)((unsigned int)0);
            do {
                *(__int64*)((char*)(v1045)) = (__int64)(v1046);
                v1045 = (__int64)(v1045 + (__int64)32);
                v1044 = (unsigned int)(v1044 - (unsigned int)1);
            } while (v1044 != (unsigned int)0);
        }
    }
    v1047 = (__int64)(v1006 + (__int64)64);
    v1052 = (__int64)BSReadWriteLock_ctor((__int64)(v1047));
    v1061 = (__int64)(v1006 + (__int64)72);
    v1062 = (__int64)(v1005);
    ((VolPointer*)v1052)->value;
    BSFixedString_ctor_char((__int64)(v1061), (__int64)(v1062));
    v1079 = (__int64)(v1006);
    return (__int64)(v1079);
}
}   // namespace ns_BSResource_MemoryFileLocation_ctor

// @f4 0x141b8cfb0
namespace ns_BSResource_MemoryFileLocation_dtor {
extern "C" void* BSResource_MemoryFileLocation_vftable;
extern "C" void* BSResource_Location_vftable;
extern "C" void* lambda_b53adc36_operator_call_data;
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTScatterTableBase_KillTable_BSResourceMemoryFiles(void* self, void* fn, bool flag);
extern "C" void BSTScatterTableKernel_NoOpFunctor_BSResourceMemoryFiles(void);

struct Location {
    void* vtable;
    uint8_t unk08;
    uint8_t unk09[0x0f];
    uint8_t unk18[0x30];
};

extern "C" void BSResource_MemoryFileLocation_dtor(Location* self)
{
    self->vtable = &BSResource_MemoryFileLocation_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x48);
    BSTScatterTableBase_KillTable_BSResourceMemoryFiles(reinterpret_cast<uint8_t*>(self) + 0x18, reinterpret_cast<void*>(&BSTScatterTableKernel_NoOpFunctor_BSResourceMemoryFiles), true);
    bool flag = self->unk08 != 0;
    self->vtable = &BSResource_Location_vftable;
    if (flag) {
        reinterpret_cast<void(*)(void*)>(lambda_b53adc36_operator_call_data)(self);
    }
}
}   // namespace ns_BSResource_MemoryFileLocation_dtor

// @f4 0x141b8d3f0
namespace ns_BSResource_MemoryFileLocation_DoCreateStream {
typedef uint64_t vfunc_t(...);

uint64_t BSResource_ID_ctor_char(uint8_t *, char *);
uint32_t BSResource_MemoryFileLocation_CreateStream(uint8_t *, uint8_t *, uint8_t *);

uint32_t BSResource_MemoryFileLocation_DoCreateStream(uint8_t *self,char *a1, uint8_t *a2, uint8_t **a3,bool a4,uint8_t *a5)
{
    uint32_t EVar1;
    uint8_t *v2;
    uint8_t s18[16];

    if (a4) {
        EVar1 = 8;
    }
    else {
        v2 = (uint8_t *)BSResource_ID_ctor_char(s18,a1);
        EVar1 = BSResource_MemoryFileLocation_CreateStream(self,v2,a2);
        if (EVar1 == 0) {
            *a3 = (uint8_t *)self;
            if (a5 != (uint8_t *)0x0) {
                (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a5 + 8)))(a5,a1,self);
            }
        }
    }
    return EVar1;
}
}   // namespace ns_BSResource_MemoryFileLocation_DoCreateStream

// @f4 0x141b8d480
namespace ns_BSResource_MemoryFileLocation_DoCreateAsyncStream {
template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileLocation;
class AsyncStream;
class Location;
class LocationTraverser;

// DoCreateAsyncStream is unsupported for this stream or location.
ErrorCode BSResource_MemoryFileLocation_DoCreateAsyncStream(MemoryFileLocation*, const char*, BSTSmartPointer<AsyncStream>&, Location*&, bool, LocationTraverser*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_MemoryFileLocation_DoCreateAsyncStream

// @f4 0x141b8d490
namespace ns_BSResource_MemoryFileLocation_DoTraversePrefix {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileLocation;
class LocationTraverser;

// DoTraversePrefix is unsupported for this stream or location.
ErrorCode BSResource_MemoryFileLocation_DoTraversePrefix(MemoryFileLocation*, const char*, LocationTraverser&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_MemoryFileLocation_DoTraversePrefix

// @f4 0x141b8d4a0
namespace ns_BSResource_MemoryFileLocation_DoGetInfo_char_BSResource_Info_BSResource_LocationTraverser {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileLocation;
class Info;
class LocationTraverser;

// DoGetInfo is unsupported for this stream or location.
ErrorCode BSResource_MemoryFileLocation_DoGetInfo_char_BSResource_Info_BSResource_LocationTraverser(MemoryFileLocation*, const char*, Info&, LocationTraverser*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_MemoryFileLocation_DoGetInfo_char_BSResource_Info_BSResource_LocationTraverser

// @f4 0x141b8d4b0
namespace ns_BSResource_MemoryFileLocation_DoGetInfo_char_BSResource_Info_BSResource_Location {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileLocation;
class Info;
class Location;

// DoGetInfo is unsupported for this stream or location.
ErrorCode BSResource_MemoryFileLocation_DoGetInfo_char_BSResource_Info_BSResource_Location(MemoryFileLocation*, const char*, Info&, Location*&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_MemoryFileLocation_DoGetInfo_char_BSResource_Info_BSResource_Location

// @f4 0x141b8d4c0
namespace ns_BSResource_MemoryFileLocation_DoDelete {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileLocation;

// DoDelete is unsupported for this stream or location.
ErrorCode BSResource_MemoryFileLocation_DoDelete(MemoryFileLocation*, const char*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_MemoryFileLocation_DoDelete

// @f4 0x141b8d4d0
namespace ns_BSResource_MemoryFileLocation_DoGetName {
int BSResource_MemoryFileLocation_DoGetName()
{
    return 0;
}
}   // namespace ns_BSResource_MemoryFileLocation_DoGetName

// @f4 0x141b8d4e0
namespace ns_BSResource_MkBuffer {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);

uint32_t * BSResource_MkBuffer(int64_t argument1,uint64_t argument2)

{
  uint32_t *destination1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination1 = (uint32_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(argument1 + 0x18),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint32_t *)0x0) {
    *destination1 = 0;
    *(int64_t *)(destination1 + 2) = argument1;
    BSFixedString_ctor_BSFixedString((uint64_t)(destination1 + 4),(uint64_t)(argument2));
    return destination1;
  }
  return (uint32_t *)0x0;
}
}   // namespace ns_BSResource_MkBuffer

// @f4 0x141b8d570
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSResourceMemoryFiles {
extern "C" {
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    void __fastcall BSFixedString_dtor(void* str);
    void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void __fastcall BSTScatterTableEntry_scalar_deleting_dtor_BSResourceMemoryFiles(void* entry, uint32_t flags);
}

struct ResID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;

    __forceinline bool operator==(const ResID& o) const {
        uint64_t a = (static_cast<uint64_t>(ext) << 32) | file;
        uint64_t b = (static_cast<uint64_t>(o.ext) << 32) | o.file;
        return (a == b) & (dir == o.dir);
    }
};

struct RefObj {
    volatile long refCount;
    uint8_t pad04[0x0c];
    void* str10;
};

struct SmartPtr {
    RefObj* ptr;

    __forceinline void operator=(const SmartPtr& o) {
        RefObj* np = o.ptr;
        RefObj* op = ptr;
        if (np != op) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    BSFixedString_dtor(&op->str10);
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, op, false);
                }
            }
        }
    }
};

struct RmEntry {
    ResID key;
    uint32_t pad0c;
    SmartPtr val;
    RmEntry* next;
};

struct OutFunctor {
    SmartPtr* outVal;
};

struct RmTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry* sentinel;

    // Removes a matching resource ID entry from the scatter table and extracts its smart-pointer value.
    // src: PC_PDB_2019 0x141b8d570
    bool ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const ResID& key, OutFunctor& out);
};

bool RmTable::ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const ResID& key, OutFunctor& out) {
    bool removed = false;
    if (entries) {
        RmEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ResID k = key;
            RmEntry* prev = 0;
            do {
                if (cur->key == k) {
                    *out.outVal = cur->val;
                    RmEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        BSTScatterTableEntry_scalar_deleting_dtor_BSResourceMemoryFiles(cur, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_BSResourceMemoryFiles(cur, 0);
                        memcpy_s(cur, sizeof(RmEntry), next, sizeof(RmEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSResourceMemoryFiles

// @f4 0x141b8d700
namespace ns_BSTScatterTableKernel_GetAt_BSResourceMemoryFiles {
// Looks up the object for the first three arguments.  src: reasoned name
extern "C" void* BSTScatterTableKernel_GetAt_BSResourceMemoryFiles_2(void* a1, void* a2, void* a3);

// Applies the object's sub-record.  src: reasoned name
extern "C" void BSTSmartPointer_operator_assign_BSResourceMemoryFiles(void* a5, void* aSub);

// Applies the sub-record when the lookup succeeds.
// src: reasoned name
bool BSTScatterTableKernel_GetAt_BSResourceMemoryFiles(void* a1, void* a2, void* a3, void* a4, void* a5)
{
    void* obj = (void*)BSTScatterTableKernel_GetAt_BSResourceMemoryFiles_2(a1, a2, a3);
    bool ok = obj != NULL;
    if (ok)
        BSTSmartPointer_operator_assign_BSResourceMemoryFiles(a5, (char*)obj + 0x10);

    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSResourceMemoryFiles

// @f4 0x141b8d730
namespace ns_BSTScatterTableBase_KillTable_BSResourceMemoryFiles {
struct OwnedObject;

struct RefCounted;
struct SlotEntry;
struct SlotTable;
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);
void MemoryManager_UpdateInitState(uint64_t*, int*);
void BSFixedString_dtor(void*);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct RefCounted {
    long refCount;
    uint32_t unk04;
    uint64_t unk08;
    void* unk10;
};

struct SlotEntry {
    uint64_t unk00;
    uint64_t unk08;
    RefCounted* ref;
    int64_t unk18;
};

struct SlotTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    SlotEntry* entries;
};

int BSTScatterTableBase_KillTable_BSResourceMemoryFiles(SlotTable* self, void (*callback)(SlotEntry*, void*), bool freeAll)
{
    SlotEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk18 != 0)
            {
                callback(entry, &entry->ref);
                RefCounted* ref = entry->ref;
                entry->unk18 = 0;
                if (ref != nullptr)
                {
                    if (_InterlockedDecrement(&ref->refCount) == 0)
                    {
                        BSFixedString_dtor(&ref->unk10);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)ref, 0);
                    }
                }
            }
            ++entry;
        }
        if (freeAll)
        {
            SlotEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSResourceMemoryFiles

// @f4 0x141b8d840
namespace ns_BSTScatterTableKernel_SetAt_BSResourceMemoryFiles {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void __fastcall BSFixedString_dtor(void*);
void __fastcall MemoryManager_UpdateInitState(char*, uint32_t*);
void __fastcall MemoryManager_Deallocate(void*, void*, bool);
}

struct MemBufObj {
    volatile long refCount;
    uint8_t pad04[0xc];
    const char* name;
};
struct SmartBufPtr {
    MemBufObj* ptr;
    __forceinline SmartBufPtr(const SmartBufPtr& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }
    __forceinline SmartBufPtr& operator=(const SmartBufPtr& o) {
        MemBufObj* np = o.ptr;
        MemBufObj* op = ptr;
        if (np != op) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    BSFixedString_dtor(&op->name);
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, op, false);
                }
            }
        }
        return *this;
    }
};
struct ScatterKey {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
    __forceinline ScatterKey(const ScatterKey& o) : file(o.file), ext(o.ext), dir(o.dir) {}
};
typedef SmartBufPtr ScatterVal;
struct ScatterEntry {
    ScatterKey key;
    uint32_t pad0c;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const ScatterKey& k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall BSTScatterTableKernel_GetNewEntry_BSResourceMemoryFiles(void* table, ScatterEntry* entries);
void __fastcall BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t* outHash, const void* buf, uint32_t len, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x141b8d840
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool result = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, val, sentinel);
            --freeCount;
            result = true;
        } else {
            uint64_t k01 = (static_cast<uint64_t>(key.ext) << 32) | key.file;
            uint32_t k2 = key.dir;
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if ((static_cast<uint8_t>(((static_cast<uint64_t>(cur->key.ext) << 32) | cur->key.file) == k01) & static_cast<uint8_t>(cur->key.dir == k2))) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                result = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_BSResourceMemoryFiles(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&homeHash, &slot->key, 12, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, val, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSResourceMemoryFiles

// @f4 0x141b8daa0
namespace ns_BSTScatterTableBase_SetAtImpl_BSResourceMemoryFiles {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(void*, void*, int, int);
unsigned char BSTScatterTableKernel_SetAt_BSResourceMemoryFiles(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_BSResourceMemoryFiles(void*);

void BSTScatterTableBase_SetAtImpl_BSResourceMemoryFiles(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    int tmp;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&tmp, apArg2, 0 + 0xc, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt_BSResourceMemoryFiles(apArg1, apArg1->m20, tmp, apArg2, apArg3, apArg4)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_BSResourceMemoryFiles(apArg1);
        } while ((BSTScatterTableKernel_SetAt_BSResourceMemoryFiles(apArg1, apArg1->m20, value, apArg2, apArg3, apArg4)) == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSResourceMemoryFiles

// @f4 0x141b8db30
namespace ns_BSTDefaultScatterTable_ctor_BSResourceMemoryFiles {
void BSTScatterTableBase_ctor_BSResourceMemoryFiles(void* apThis);

void* BSTDefaultScatterTable_ctor_BSResourceMemoryFiles(void* apThis)
{
	BSTScatterTableBase_ctor_BSResourceMemoryFiles(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_ctor_BSResourceMemoryFiles

// @f4 0x141b8db50
namespace ns_BSTHashMap_ctor_BSResourceMemoryFiles {
void BSTScatterTableBase_ctor_BSResourceMemoryFiles(void*);

void* BSTHashMap_ctor_BSResourceMemoryFiles(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSResourceMemoryFiles(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMap_ctor_BSResourceMemoryFiles

// @f4 0x141b8db70
namespace ns_BSTHashMapBase_ctor_BSResourceMemoryFiles {
void BSTScatterTableBase_ctor_BSResourceMemoryFiles(void*);

void* BSTHashMapBase_ctor_BSResourceMemoryFiles(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSResourceMemoryFiles(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSResourceMemoryFiles

// @f4 0x141b8db90
namespace ns_BSTScatterTable_ctor_BSResourceMemoryFiles {
void BSTScatterTableBase_ctor_BSResourceMemoryFiles(void* apThis);

void* BSTScatterTable_ctor_BSResourceMemoryFiles(void* apThis)
{
	BSTScatterTableBase_ctor_BSResourceMemoryFiles(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_BSResourceMemoryFiles

// @f4 0x141b8dbb0
namespace ns_BSTScatterTableBase_ctor_BSResourceMemoryFiles {
class BGSObjectInstance
{
public:
    void* pForm;
    void* pInstanceData;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    uint32_t uiPad14;
    BSTScatterTableEntry* pNext;
};

extern uint32_t BSTScatterTableKernel_deadbeef_362;
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apInitFence);
extern void* MemoryManager_Allocate(void* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline void* AllocateMemory(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, auiSize, 0, false);
}

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint8_t ucPad;

    Entry* Allocate(uint32_t auiSize)
    {
        return static_cast<Entry*>(AllocateMemory(static_cast<size_t>(auiSize) * sizeof(Entry)));
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::entry_type entry_type;

    static uint32_t NextPowerOfTwo(uint32_t auiSize)
    {
        if (auiSize)
        {
            uint32_t uiPower = 1;
            uint32_t uiShift = 31;
            while (uiPower < auiSize && uiShift--)
            {
                uiPower <<= 1;
            }
            return uiPower;
        }
        return 0;
    }

    BSTScatterTableKernel(uint32_t auiSize)
    {
        uint32_t uiCap = NextPowerOfTwo(auiSize);
        uiSize = uiCap;
        uiFreeCount = uiCap;
        uiFreeOffset = uiCap;
        pSentinel = reinterpret_cast<entry_type*>(&BSTScatterTableKernel_deadbeef_362);
    }

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;

protected:
    BSTScatterTableBase(uint32_t auiSize);

    entry_type* pTable;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* p;
};

namespace BSResource
{
    struct ID
    {
        uint32_t uiValue;
    };
    class MemoryFileBuffer;
}

typedef BSTScatterTableTraits<
    BSResource::ID,
    BSTSmartPointer<BSResource::MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSResource::ID>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSTSmartPointer<BSResource::MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
    8>
    ObjectInstanceTableTraits;

// src: PC_PDB_2019 0x141049ae0
template <>
BSTScatterTableBase<ObjectInstanceTableTraits>::BSTScatterTableBase(unsigned int auiSize)
    : BSTScatterTableKernel<ObjectInstanceTableTraits>(auiSize),
      pTable(auiSize ? Allocate(uiSize) : 0)
{
    if (auiSize && pTable)
    {
        uint32_t uiCount = uiSize;
        entry_type* pEntry = pTable;
        while (uiCount--)
        {
            pEntry->pNext = 0;
            ++pEntry;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSResourceMemoryFiles

// @f4 0x141b8dda0
namespace ns_BSResource_MemoryFileBuffer_ctor {
// src: reasoned name (builds a form-attribute entry bound to a name).

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& source) throw();

    uint8_t m_auData[0x08];
};

struct AttributeEntry
{
    int32_t m_iType;         // 0x00
    uint8_t m_auGap04[0x04];
    void* m_pOwner;          // 0x08
    BSFixedString m_kName;   // 0x10

    AttributeEntry(void* owner, const BSFixedString& name);
};

AttributeEntry::AttributeEntry(void* owner, const BSFixedString& name)
    : m_iType(0)
    , m_pOwner(owner)
    , m_kName(name)
{
}
}   // namespace ns_BSResource_MemoryFileBuffer_ctor

// @f4 0x141b8ded0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSResourceMemoryFiles {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x10];
    void* ptr10;
};

struct RefCounted {
    volatile long refCount;
    uint8_t unk04[0xc];
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_BSResourceMemoryFiles(Cls* self)
{
    RefCounted* obj = static_cast<RefCounted*>(self->ptr10);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSResourceMemoryFiles

// @f4 0x141b8df30
namespace ns_BSTScatterTableEntry_dtor_BSResourceMemoryFiles {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x10];
    void* ptr10;
    void* ptr18;
};

struct RefCounted {
    volatile long refCount;
    uint8_t unk04[0xc];
};

extern "C" void BSTScatterTableEntry_dtor_BSResourceMemoryFiles(Cls* self)
{
    RefCounted* obj = static_cast<RefCounted*>(self->ptr10);
    self->ptr18 = nullptr;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSResourceMemoryFiles

// @f4 0x141b8dfb0
namespace ns_BSTSmartPointer_dtor_BSResourceMemoryFiles {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTSmartPointer_dtor_BSResourceMemoryFiles(RefCounted** self)
{
    RefCounted* obj = *self;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
}
}   // namespace ns_BSTSmartPointer_dtor_BSResourceMemoryFiles
