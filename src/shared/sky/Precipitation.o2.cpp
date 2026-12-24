// Functions of shared/sky/Precipitation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14064b040
namespace ns_Precipitation_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void Precipitation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Precipitation_scalar_deleting_dtor(void* object, uint32_t flags)
{
    Precipitation_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_Precipitation_scalar_deleting_dtor

// @f4 0x14064b0a0
namespace ns_CullingJob_SubGroup_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void CullingJob_SubGroup_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* CullingJob_SubGroup_scalar_deleting_dtor(void* object, uint32_t flags)
{
    CullingJob_SubGroup_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_CullingJob_SubGroup_scalar_deleting_dtor

// @f4 0x14064b100
namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Allocate {
class BSCullingGroup {
public:
    struct CullerArenaAlloc;
};

struct CullState {
    bool planes[5];

    CullState()
    {
        planes[0] = false;
        planes[1] = false;
        planes[2] = false;
        planes[3] = false;
        planes[4] = false;
    }
};

class BSCuller {
    unsigned char frustumState[0x3060];
    CullState states[512];
    void* visibleSet;
    BSCullingGroup* cullingGroup;

public:
    BSCuller() : visibleSet(nullptr), cullingGroup(nullptr) {}
};

template <class T, class Allocator, unsigned PageSize> class BSTObjectArena {
    void* Reserve();

public:
    T* Allocate();
};

// src: PC_PDB_2019 0x14064b100
template <> BSCuller* BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Allocate()
{
    void* storage = Reserve();
    return storage ? new (storage) BSCuller : nullptr;
}
}   // namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Allocate

// @f4 0x14064b160
namespace ns_BSTObjectArena_Clear_Precipitation {
namespace BSCullingGroup {
    // The page allocator of the culling group's arenas.  src: PC_PDB_2019 (class name)
    struct CullerArenaAlloc {
        // BSCullingGroup::CullerArenaAlloc::Deallocate  // src: PC_PDB_2019 (static member)
        static void Deallocate(void* block);
    };
}

namespace CullingJob {
    // One group of objects a culling job tests (0x40 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned
    struct SubGroup {
        // CullingJob::SubGroup::~SubGroup  // src: PC_PDB_2019
        ~SubGroup();
        uint8_t pad00[0x40];
    };
}

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x14064b160
template <>
void BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Clear(bool freePages)
{
    while (size) {
        front->~SubGroup();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<CullingJob::SubGroup*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_Precipitation

// @f4 0x14064b2a0
namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Clear {
namespace BSCullingGroup {
    // The page allocator of the culling group's arenas.  src: PC_PDB_2019 (class name)
    struct CullerArenaAlloc {
        // BSCullingGroup::CullerArenaAlloc::Deallocate  // src: PC_PDB_2019 (static member)
        static void Deallocate(void* block);
    };
}

// A culler: tests objects against the view (0x3a70 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned
class BSCuller {
public:
    // BSCuller::~BSCuller  // src: PC_PDB_2019
    ~BSCuller();
    uint8_t pad0000[0x3a70];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x14064b2a0
template <>
void BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Clear(bool freePages)
{
    while (size) {
        front->~BSCuller();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BSCuller*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Clear

// @f4 0x14064b3e0
namespace ns_BSTObjectArena_ClearFront_Precipitation {
extern "C" void CullingJob_SubGroup_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_Precipitation(void* self, uint8_t flag);

struct BSTObjectArena_ClearFront_Precipitation_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" void BSTObjectArena_ClearFront_Precipitation(BSTObjectArena_ClearFront_Precipitation_Struct* self, uint8_t flag)
{
    CullingJob_SubGroup_dtor(reinterpret_cast<void*>(self->unk28));
    uint64_t base = self->unk00;
    self->unk28 += 0x40;
    if (self->unk28 >= base + 0x400) {
        BSTObjectArena_RemoveHeadPage_Precipitation(self, flag);
    }
    --self->unk30;
}
}   // namespace ns_BSTObjectArena_ClearFront_Precipitation

// @f4 0x14064b430
namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_ClearFront {
void BSCuller_dtor(void* p) throw();

struct Pool {
    char* base;
    char pad[0x20];
    char* cur;
    int32_t count;
    void BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_RemoveHeadPage(bool flag) throw();
    void BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_ClearFront(bool flag) throw();
};

void Pool::BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_ClearFront(bool flag) throw() {
    BSCuller_dtor(cur);
    cur += 0x3a70;
    if (cur >= base + 0x3a70) {
        BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_RemoveHeadPage(flag);
    }
    --count;
}
}   // namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_ClearFront

// @f4 0x14064b590
namespace ns_BSTObjectArena_RemoveHeadPage_Precipitation {
extern "C" void BSCullingGroup_CullerArenaAlloc_Deallocate();

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct List {
    Node* head;
    Node* unk08;
    Node* unk10;
    Node* unk18;
    Node* unk20;
    Node* unk28;
};

extern "C" void BSTObjectArena_RemoveHeadPage_Precipitation(List* self, uint8_t flag)
{
    Node* head = self->head;
    Node* saved = *reinterpret_cast<Node**>(reinterpret_cast<uint8_t*>(head) + 0x400);

    if (head == self->unk10) {
        self->unk08 = reinterpret_cast<Node*>(self);
        self->unk20 = nullptr;
        self->unk28 = nullptr;
        self->unk10 = nullptr;
    } else {
        self->unk28 = saved;
    }

    if (flag != 0) {
        BSCullingGroup_CullerArenaAlloc_Deallocate();
        self->head = saved;
        return;
    }

    Node* unk18 = self->unk18;
    *reinterpret_cast<Node**>(reinterpret_cast<uint8_t*>(head) + 0x400) = unk18;
    Node* oldHead = self->head;
    self->head = saved;
    self->unk18 = oldHead;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_Precipitation

// @f4 0x14064b600
namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_RemoveHeadPage {
uint64_t BSCullingGroup_CullerArenaAlloc_Deallocate(uint64_t);

uint64_t BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_RemoveHeadPage(uint64_t arg1, uint64_t arg2)
{
    uint64_t result;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value161 = *reinterpret_cast<const uint64_t*>(value131 + 0x3a70);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value131 != value231)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    } else {
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = value161;
    }
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        const uint64_t callResult571 = BSCullingGroup_CullerArenaAlloc_Deallocate(value131);
        *reinterpret_cast<uint64_t*>(arg1) = value161;
        result = callResult571;
    } else {
        const uint64_t value761 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        *reinterpret_cast<uint64_t*>(value131 + 0x3a70) = value761;
        const uint64_t value871 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint64_t*>(arg1) = value161;
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value871;
        result = value871;
    }
    return result;
}
}   // namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_RemoveHeadPage

// @f4 0x14064b670
namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Reserve {
struct Pool;

extern "C" void* BSCullingGroup_CullerArenaAlloc_Allocate(unsigned int size);

struct Block
{
    unsigned char data[0x3a70];
    Block* next;
};

struct Pool
{
    unsigned char pad_0[0x8];
    Block** tail;
    Block* current;
    Block* recycled;
    unsigned char* cursor;
    Block* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc(Pool* pool)
{
    Block* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x3a70)
    {
        Block* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block*)BSCullingGroup_CullerArenaAlloc_Allocate(0x3a78);
        }
        if (fresh != 0)
        {
            Block** link = &fresh->next;
            *link = 0;
            Block** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x3a70;
    return result;
}
}   // namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Reserve

// @f4 0x14064b710
namespace ns_BSCullingGroup_SetCamera {
// Frustum plane: out-of-line default ctor NiPlane_ctor_void.
class Plane_NiPlane_ctor_void {
public:
    Plane_NiPlane_ctor_void() throw();
    float normal[3];
    float constant;
};

struct FrustumPlanes {
    Plane_NiPlane_ctor_void planes[6];
    uint32_t activePlanes;
    uint32_t planeMask;
};

struct Camera {
    char prefix[0x70];
    char world;
    char padding[0xef];
    char frustum;
};

struct Owner {
    char prefix[0x160];
    Camera* camera;
};

void NiFrustumPlanes_Set_NiFrustum_NiTransform(FrustumPlanes* planes, void* frustum, void* world) throw();
void BSCullingGroup_SetClipPlanes(Owner* owner, FrustumPlanes* planes) throw();

void BSCullingGroup_SetCamera(Owner* owner, Camera* camera) throw()
{
    owner->camera = camera;
    FrustumPlanes planes;
    planes.activePlanes = 0x3f;
    planes.planeMask = 0x3f;
    NiFrustumPlanes_Set_NiFrustum_NiTransform(&planes, &camera->frustum, &camera->world);
    BSCullingGroup_SetClipPlanes(owner, &planes);
}
}   // namespace ns_BSCullingGroup_SetCamera

// @f4 0x14064b7d0
namespace ns_NiCullingProcess_SetCustomCullPlanes {
struct RecordState
{
    uint32_t values[28];
};

struct StateOwner
{
    void NiCullingProcess_SetCustomCullPlanes(const RecordState& source);

    RecordState& GetState()
    {
        return *reinterpret_cast<RecordState*>(reinterpret_cast<char*>(this) + 0xac);
    }
};

void StateOwner::NiCullingProcess_SetCustomCullPlanes(const RecordState& source)
{
    RecordState& destination = GetState();
    destination.values[0] = source.values[0];
    destination.values[1] = source.values[1];
    destination.values[2] = source.values[2];
    destination.values[3] = source.values[3];
    destination.values[4] = source.values[4];
    destination.values[5] = source.values[5];
    destination.values[6] = source.values[6];
    destination.values[7] = source.values[7];
    destination.values[8] = source.values[8];
    destination.values[9] = source.values[9];
    destination.values[10] = source.values[10];
    destination.values[11] = source.values[11];
    destination.values[12] = source.values[12];
    destination.values[13] = source.values[13];
    destination.values[14] = source.values[14];
    destination.values[15] = source.values[15];
    destination.values[16] = source.values[16];
    destination.values[17] = source.values[17];
    destination.values[18] = source.values[18];
    destination.values[19] = source.values[19];
    destination.values[20] = source.values[20];
    destination.values[21] = source.values[21];
    destination.values[22] = source.values[22];
    destination.values[23] = source.values[23];
    destination.values[24] = source.values[24];
    destination.values[25] = source.values[25];
    destination.values[26] = source.values[26];
    destination.values[27] = source.values[27];
}
}   // namespace ns_NiCullingProcess_SetCustomCullPlanes

// @f4 0x14064b8d0
namespace ns_BSParticleShaderCubeEmitter_SetOcclusionWorldViewProj {
struct SourceData
{
    __m128 data0;
    __m128 data1;
    __m128 data2;
    __m128 data3;
};

struct TargetData
{
    uint8_t unknown000[0xed0];
    __m128 data0;
    __m128 data1;
    __m128 data2;
    __m128 data3;
};

void BSParticleShaderCubeEmitter_SetOcclusionWorldViewProj(TargetData* object, const SourceData* source)
{
    object->data0 = source->data0;
    object->data1 = source->data1;
    object->data2 = source->data2;
    object->data3 = source->data3;
}
}   // namespace ns_BSParticleShaderCubeEmitter_SetOcclusionWorldViewProj

// @f4 0x14064b900
namespace ns_NiFrustumPlanes_SetPlane {
// A plane: its normal and its distance.  src: modding community (Buffout 4 PDB)
struct NiPlane {
    float normalX;
    float normalY;
    float normalZ;
    float constant;
};

// The planes of a view frustum.  src: modding community (Buffout 4 PDB)
class NiFrustumPlanes {
public:
    void SetPlane(uint32_t index, const NiPlane& plane);

    NiPlane planes[6];
};

// src: modding community (Buffout 4 PDB)
void NiFrustumPlanes::SetPlane(uint32_t index, const NiPlane& plane)
{
    planes[index].normalX = plane.normalX;
    planes[index].normalY = plane.normalY;
    planes[index].normalZ = plane.normalZ;
    planes[index].constant = plane.constant;
}
}   // namespace ns_NiFrustumPlanes_SetPlane

// @f4 0x14064b930
namespace ns_NiCullingProcess_SetUseCustomCullPlanes {
struct Obj {
    char m_pad[0x11f];
    unsigned char m_value;
};

void NiCullingProcess_SetUseCustomCullPlanes(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_NiCullingProcess_SetUseCustomCullPlanes

// @f4 0x14064b940
namespace ns_ShadowSceneNode_SetWetnessEnvMap {
struct RefCounted
{
    virtual void Unk00();
    virtual void Release();

    long refCount;
};

struct Holder
{
    uint8_t unk000[0x320];
    RefCounted* object;
};

void ShadowSceneNode_SetWetnessEnvMap(Holder* holder, RefCounted** source)
{
    RefCounted* incoming = *source;
    RefCounted* previous = holder->object;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        holder->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release();
    }
}
}   // namespace ns_ShadowSceneNode_SetWetnessEnvMap

// @f4 0x14064b980
namespace ns_BSCullingGroup_StartAdding {
// BSCullingGroup::StartAdding  // src: PDB 1.10.155

struct BSCuller;
struct BSCullingGroup;

extern "C" BSCuller* BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Reserve(void* arena);
extern "C" void BSCullingGroup_SetCamera(BSCullingGroup* group, const void* camera);

#pragma pack(push, 1)
struct GeometryFlags  // src: PDB 1.10.155 (BSCuller::GeometryFlags)
{
    bool bCullResults;
    bool bAlwaysRender;
    bool bBeginGroupingAlphas;
    bool bEndGroupingAlphas;
    bool bNoSortGroupedAlphas;
};
#pragma pack(pop)

struct BSCuller  // src: PDB 1.10.155
{
    char pad00[0x3060];
    GeometryFlags pFlags[512];
    void* pCompoundFrustum;
    unsigned int uiSize;
    bool bBeginGroupingAlphas;
    bool bEndGroupingAlphas;
    bool bNoSortGroupedAlphas;
    bool bIgnorePrecull;
};

struct CullerArena
{
    char arena[0x38];
};

struct BSCullingGroup  // src: PDB 1.10.155
{
    char pad00[0x60];
    CullerArena kP1SubGroupA;
    CullerArena kNodeCuller;
    BSCuller* pCurN;
    CullerArena kP1GeomCuller;
    BSCuller* pCurP1;
    CullerArena kP2GeomCuller;
    BSCuller* pCurP2;
    char pad158[0x12];
    bool bIgnorePrecull;
};

void BSCullingGroup_StartAdding(BSCullingGroup* group, const void* apCamera)
{
    BSCuller* culler = BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Reserve(&group->kNodeCuller);
    if (culler != nullptr)
    {
        int i = 511;
        for (bool* flags = &culler->pFlags[0].bBeginGroupingAlphas; i >= 0; --i)
        {
            flags[-2] = false;
            flags[-1] = false;
            flags[0] = false;
            flags[1] = false;
            flags[2] = false;
            flags += 5;
        }
        culler->pCompoundFrustum = nullptr;
        culler->uiSize = 0;
        culler->bBeginGroupingAlphas = false;
        culler->bEndGroupingAlphas = false;
        culler->bNoSortGroupedAlphas = false;
        culler->bIgnorePrecull = false;
    }
    else
    {
        culler = nullptr;
    }
    group->pCurN = culler;

    culler = BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Reserve(&group->kP1GeomCuller);
    if (culler != nullptr)
    {
        int i = 511;
        for (bool* flags = &culler->pFlags[0].bBeginGroupingAlphas; i >= 0; --i)
        {
            flags[-2] = false;
            flags[-1] = false;
            flags[0] = false;
            flags[1] = false;
            flags[2] = false;
            flags += 5;
        }
        culler->pCompoundFrustum = nullptr;
        culler->uiSize = 0;
        culler->bBeginGroupingAlphas = false;
        culler->bEndGroupingAlphas = false;
        culler->bNoSortGroupedAlphas = false;
        culler->bIgnorePrecull = false;
    }
    else
    {
        culler = nullptr;
    }
    group->pCurP1 = culler;

    culler = BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Reserve(&group->kP2GeomCuller);
    if (culler != nullptr)
    {
        int i = 511;
        for (bool* flags = &culler->pFlags[0].bBeginGroupingAlphas; i >= 0; --i)
        {
            flags[-2] = false;
            flags[-1] = false;
            flags[0] = false;
            flags[1] = false;
            flags[2] = false;
            flags += 5;
        }
        culler->pCompoundFrustum = nullptr;
        culler->uiSize = 0;
        culler->bBeginGroupingAlphas = false;
        culler->bEndGroupingAlphas = false;
        culler->bNoSortGroupedAlphas = false;
        culler->bIgnorePrecull = false;
    }
    else
    {
        culler = nullptr;
    }
    group->pCurP2 = culler;

    group->pCurN->bIgnorePrecull = group->bIgnorePrecull;
    group->pCurP1->bIgnorePrecull = group->bIgnorePrecull;
    group->pCurP2->bIgnorePrecull = group->bIgnorePrecull;
    BSCullingGroup_SetCamera(group, apCamera);
}
}   // namespace ns_BSCullingGroup_StartAdding

// @f4 0x14064bb00
namespace ns_DirectX_XMMatrixMultiplyTranspose {
struct Matrix4 {
    __m128 rows[4];
};

static inline __m128 TransformRow(__m128 row, const Matrix4& b)
{
    __m128 x = _mm_shuffle_ps(row, row, 0x00);
    __m128 y = _mm_shuffle_ps(row, row, 0x55);
    __m128 z = _mm_shuffle_ps(row, row, 0xaa);
    __m128 w = _mm_shuffle_ps(row, row, 0xff);
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(w, b.rows[3]), _mm_mul_ps(y, b.rows[1])), _mm_add_ps(_mm_mul_ps(z, b.rows[2]), _mm_mul_ps(x, b.rows[0])));
}

Matrix4 DirectX_XMMatrixMultiplyTranspose(const Matrix4& a, const Matrix4& b)
{
    __m128 r0 = TransformRow(a.rows[0], b);
    __m128 r1 = TransformRow(a.rows[1], b);
    __m128 r2 = TransformRow(a.rows[2], b);
    __m128 r3 = TransformRow(a.rows[3], b);
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
    Matrix4 result;
    result.rows[0] = r0;
    result.rows[1] = r1;
    result.rows[2] = r2;
    result.rows[3] = r3;
    return result;
}
}   // namespace ns_DirectX_XMMatrixMultiplyTranspose
