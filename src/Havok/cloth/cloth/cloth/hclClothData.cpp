// Functions of Havok/cloth/cloth/cloth/hclClothData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "fields/hclClothData.h"

// @f4 0x141e18060  Havok/cloth/cloth/cloth/hclClothData.cpp:21
namespace ns_hclClothData_ctor_char {
// src: RTTI (hclClothData : hkReferencedObject) and Havok's class shape: default constructor with an empty name and
// six empty arrays (hkArray default: no data, size 0, DONT_DEALLOCATE capacity flag).


class hkStringPtr;
hkStringPtr* hkStringPtr_ctor_char(hkStringPtr* string) throw();   // hkStringPtr()

// src: Havok (hkStringPtr)
class hkStringPtr
{
public:
    hkStringPtr() { hkStringPtr_ctor_char(this); }

    const char* m_stringAndFlag;
};


// src: RTTI (hclClothData)
class hclClothData : public hkReferencedObject
{
public:
    hclClothData();
    virtual ~hclClothData();

    hkStringPtr m_name;                       // 10
    hkArray<void*> m_simClothDatas;           // 18
    hkArray<void*> m_bufferDefinitions;       // 28
    hkArray<void*> m_transformSetDefinitions; // 38
    hkArray<void*> m_operators;               // 48
    hkArray<void*> m_clothStateDatas;         // 58
    hkArray<void*> m_actions;                 // 68
};

hclClothData::hclClothData()
{
}
}   // namespace ns_hclClothData_ctor_char

// @f4 0x141e180f0  Havok/cloth/cloth/cloth/hclClothData.cpp:26
namespace ns_hclClothData_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
extern unsigned hkMemoryRouter_s_memoryRouter;
extern void* hclClothData_vftable[];extern void* hkBaseObject_vftable[];
struct Heap;struct HeapVtable{void* v0;void* v1;void* getClassType;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;
struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};
struct hkReferencedObject {virtual void Delete(unsigned);virtual void v1();virtual void getClassType();virtual void Release();union{long refs;struct{unsigned short count,flags;};};void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}};
inline void Reset(hkReferencedObject*& p){if(p)p->Drop();p=0;}
struct Pool {virtual void v0();virtual void v1();virtual void Free(void*,unsigned);};struct TLS {void* fields[11];Pool* pool;};
inline void PoolFree(void* p,unsigned bytes){((TLS*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->pool->Free(p,bytes);}
struct RefArray {hkReferencedObject** data;int count,capacity;void Clear(){count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*8);data=0;capacity=0x80000000u;}};
struct Part{void* m_stringAndFlag;void hkStringPtr_dtor();};
struct hclClothData{void** vtable;void* p8;Part m_name;RefArray m_simClothDatas,m_bufferDefinitions,m_transformSetDefinitions,m_operators,m_clothStateDatas,m_actions;void hclClothData_dtor();};
void hclClothData::hclClothData_dtor(){vtable=hclClothData_vftable;
for(int i=0;i<m_simClothDatas.count;++i)m_simClothDatas.data[i]->Drop();
for(int i=0;i<m_operators.count;++i)m_operators.data[i]->Drop();
for(int i=0;i<m_clothStateDatas.count;++i)m_clothStateDatas.data[i]->Drop();
for(int i=0;i<m_actions.count;++i)m_actions.data[i]->Drop();
for(int i=0;i<m_bufferDefinitions.count;++i)m_bufferDefinitions.data[i]->Drop();
for(int i=0;i<m_transformSetDefinitions.count;++i)m_transformSetDefinitions.data[i]->Drop();
m_actions.Clear();m_clothStateDatas.Clear();m_operators.Clear();m_transformSetDefinitions.Clear();m_bufferDefinitions.Clear();m_simClothDatas.Clear();m_name.hkStringPtr_dtor();vtable=hkBaseObject_vftable;}
}   // namespace ns_hclClothData_dtor

// @f4 0x141e184d0  Havok/cloth/cloth/cloth/hclClothData.cpp:60
namespace ns_hclClothData_findMeshBufferIndex {
extern "C" int hkString_strCasecmp(void* a, uint64_t b);

struct hclClothData {
    uint8_t unk00[0x28];
    void** m_bufferDefinitions_m_data;
    int m_bufferDefinitions_m_size;
};

struct Elem {
    uint8_t unk00[0x10];
    uint64_t unk10;
    int m_type;
    int m_subType;
};

extern "C" int hclClothData_findMeshBufferIndex(const hclClothData* self, void* meshName, int meshType, int meshSubType)
{
    int ebx = 0;
    if (self->m_bufferDefinitions_m_size > 0) {
        int esi = 0;
        do {
            Elem* rdi = reinterpret_cast<Elem*>(self->m_bufferDefinitions_m_data[esi]);
            uint64_t rdxv = rdi->unk10 & 0xfffffffffffffffeULL;
            if (hkString_strCasecmp(meshName, rdxv) == 0 &&
                rdi->m_type == meshType &&
                rdi->m_subType == meshSubType) {
                return ebx;
            }
            ++ebx;
            ++esi;
        } while (ebx < self->m_bufferDefinitions_m_size);
    }
    return -1;
}
}   // namespace ns_hclClothData_findMeshBufferIndex

// @f4 0x141e18570  Havok/cloth/cloth/cloth/hclClothData.cpp:82
struct hclClothState
{
    char pad[0x10];
    uint64_t m_name;       // 0x10
};

struct hclClothData
{
    char pad[0x58];
    hclClothState** m_clothStateDatas_m_data;   // 0x58
    int m_clothStateDatas_m_size;                   // 0x60
    int findClothState(void* ctx);
};

int hkString_strCasecmp(void* ctx, uint64_t value);

int hclClothData::findClothState(void* ctx)
{
    for (int i = 0; i < m_clothStateDatas_m_size; ++i) {
        if (!hkString_strCasecmp(ctx, m_clothStateDatas_m_data[i]->m_name & ~1ull))
            return i;
    }
    return -1;
}

// @f4 0x141e185f0  Havok/cloth/cloth/cloth/hclClothData.cpp:204
namespace ns_hclClothData_addAction {
// The 32-bit word at +0x08 holds a 16-bit reference count and a 16-bit flag
// word in its halves.  src: reasoned name
union CountWord
{
    volatile long m_iWord;
    struct
    {
        volatile int16_t m_sRefCount;
        int16_t          m_sFlags;
    } m_parts;
};

// The per-object counters.  src: reasoned name
struct hclAction
{
    uint8_t   m_auGap00[0x08];
    CountWord m_memSizeAndRefCount;        // +0x08
};

// The append-only list at +0x68: data, element count and capacity with flags.
// src: reasoned name
struct hkArray_hclAction_ptr
{
    void**   m_data;         // +0x00
    int32_t  m_size;         // +0x08
    uint32_t m_capacityAndFlags;    // +0x0c
};

// The owning object.  src: reasoned name
struct hclClothData
{
    uint8_t    m_auGap00[0x68];
    hkArray_hclAction_ptr m_actions;        // +0x68
    void addAction(hclAction* pObject);
};

// The shared allocator the list grows through.  src: reasoned name
extern "C" char hkContainerHeapAllocator_s_alloc[];

extern "C" void hkArrayUtil_reserveMore(void* pAllocator, void* pList, uint32_t uiItemSize);

// Adds one to the low 16 bits of *pCounter, keeping the word above it intact.
// src: reasoned name
static __forceinline void IncrementRef16(volatile long* pCounter)
{
    for (;;)
    {
        int32_t iOld = *pCounter;
        int32_t iNext = (iOld & ~0xffff) | ((iOld + 1) & 0xffff);
        if (_InterlockedCompareExchange(pCounter, iNext, iOld) == iOld)
            break;
    }
}

// Keeps a reference on the object and appends it to the owner's list.
// src: PDB 1.10.155 (name)
void hclClothData::addAction(hclAction* action)
{
    if (action->m_memSizeAndRefCount.m_parts.m_sFlags != 0)
        IncrementRef16(&action->m_memSizeAndRefCount.m_iWord);

    hkArray_hclAction_ptr* pList = &m_actions;
    if (pList->m_size == (int32_t)(pList->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, pList, 8);

    pList->m_data[pList->m_size++] = action;
}
}   // namespace ns_hclClothData_addAction

// @f4 0x141e18700  Havok/cloth/cloth/cloth/hclClothData.cpp:97
// The four 16-byte default rows copied into the record.  src: reasoned name
extern "C" __m128 g_vectorfConstants_29_m128_f32_0;
extern "C" __m128 g_vectorfConstants_30_m128_f32_0;
extern "C" __m128 g_vectorfConstants_31_m128_f32_0;
extern "C" __m128 g_vectorfConstants_32_m128_f32_0;

// One 16-byte row: two doubles (8-byte alignment, so the copies are unaligned stores).
// src: reasoned name
struct Row {
    double a;
    double b;
};

// A record with a state word, a flag byte, a count and four 16-byte rows.
// src: reasoned name
struct Record {
    uint32_t m_initialState;    // 0x00
    uint8_t m_setPose;      // 0x04
    uint8_t pad005[3];
    uint32_t m_poseIndex;    // 0x08
    Row m_transform_m_rotation_m_col0;          // 0x10
    Row m_transform_m_rotation_m_col1;          // 0x20
    Row m_transform_m_rotation_m_col2;          // 0x30
    Row m_transform_m_translation;          // 0x40
};

// Initialises the record with its default rows.  src: reasoned name
Record* hclClothData_InstanceOptions_ctor(Record* self)
{
    uint8_t& flag = self->m_setPose;
    self->m_initialState = 0;
    flag = 1;
    self->m_poseIndex = 0;
    self->m_transform_m_rotation_m_col0 = *(const Row*)&g_vectorfConstants_29_m128_f32_0;
    self->m_transform_m_rotation_m_col1 = *(const Row*)&g_vectorfConstants_30_m128_f32_0;
    self->m_transform_m_rotation_m_col2 = *(const Row*)&g_vectorfConstants_31_m128_f32_0;
    self->m_transform_m_translation = *(const Row*)&g_vectorfConstants_32_m128_f32_0;
    return self;
}

// @f4 0x141e18750  Havok/cloth/cloth/cloth/hclClothData.cpp:122
namespace ns_hclClothData_createInstance {
struct hclSimClothPose
{
    char pad0[0x18];
    int64_t m_positions_m_data; // +0x18
};

struct hclSimClothData
{
    char pad0[0x40];
    int m_particleDatas_m_size; // +0x40
};

extern int32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* (*imp_TlsGetValue)(unsigned long);

int64_t hclClothInstance_ctor(int64_t, int64_t, uint32_t, void*);
void hkVector4f_setTransformedPos_hkTransformf(float*, float*, float*);
void hclSimClothInstance_updateAabbs(int64_t);

struct hkMemoryAllocator
{
    virtual int64_t vf0();
    virtual int64_t blockAlloc(int size);
};

int64_t hclClothData_createInstance(int64_t aThis, uint32_t* options)
{
    void* tls = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* router = *(hkMemoryAllocator**)((uint8_t*)tls + 0x58);
    int64_t block = router->blockAlloc(0x60);
    int64_t inst = (block != 0) ? hclClothInstance_ctor(block, aThis, *options, (uint32_t*)((uint8_t*)options + 0x10)) : block;
    if (*((uint8_t*)options + 4) != 0)
    {
        int32_t i = 0;
        if (0 < ((fields::hclClothData *)aThis)->m_simClothDatas_m_size)
        {
            int64_t off = 0;
            do
            {
                int64_t sim = *(int64_t*)(*(int64_t*)(inst + 0x20) + off);
                if (sim != 0)
                {
                    int j = 0;
                    int64_t sd = *(int64_t*)(*(int64_t *)&((fields::hclClothData *)aThis)->m_simClothDatas_m_data + off);
                    int64_t table = *(int64_t*)(*(int64_t*)(sd + 0xd8) + (int64_t)*(int32_t*)((uint8_t*)options + 8) * 8);
                    uint32_t n = reinterpret_cast<hclSimClothData*>(sd)->m_particleDatas_m_size;
                    if (n != 0)
                    {
                        do
                        {
                            int64_t o = (int64_t)j * 0x10;
                            hkVector4f_setTransformedPos_hkTransformf((float*)(*(int64_t*)(sim + 0x18) + o), (float*)((uint8_t*)options + 0x10), (float*)(*(int64_t*)(table + 0x18) + o));
                            hkVector4f_setTransformedPos_hkTransformf((float*)(*(int64_t*)(sim + 0x28) + o), (float*)((uint8_t*)options + 0x10), (float*)(reinterpret_cast<hclSimClothPose*>(table)->m_positions_m_data + o));
                            j++;
                        } while ((uint32_t)j < n);
                    }
                    hclSimClothInstance_updateAabbs(sim);
                }
                i++;
                off += 8;
            } while (i < ((fields::hclClothData *)aThis)->m_simClothDatas_m_size);
        }
    }
    return inst;
}
}   // namespace ns_hclClothData_createInstance

// @f4 0x141e189f0  Havok/cloth/cloth/cloth/hclClothInstance.h:32
namespace ns_hclClothInstance_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclClothInstance_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclClothInstance_operator_new
