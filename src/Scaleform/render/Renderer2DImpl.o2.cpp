// Functions of Scaleform/render/Renderer2DImpl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142325030
namespace ns_Scaleform_Render_VertexPath_GetLastX {
struct Scaleform_Render_VertexPath_GetLastX_Entry
{
    float    value;
    uint32_t unk04;
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct Scaleform_Render_VertexPath_GetLastX_Deque
{
    float Scaleform_Render_VertexPath_GetLastX() const;

    uint8_t          unk00[0x10];
    uint64_t         count; // 0x10
    uint8_t          unkPad[0x10];
    Scaleform_Render_VertexPath_GetLastX_Entry**   map;   // 0x28
};

float Scaleform_Render_VertexPath_GetLastX_Deque::Scaleform_Render_VertexPath_GetLastX() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace ns_Scaleform_Render_VertexPath_GetLastX

// @f4 0x142325060
namespace ns_Scaleform_Render_VertexPath_GetLastY {
struct Scaleform_Render_VertexPath_GetLastY_Entry
{
    float    first;
    float    value;
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct Scaleform_Render_VertexPath_GetLastY_Deque
{
    float Scaleform_Render_VertexPath_GetLastY() const;

    uint8_t          unk00[0x10];
    uint64_t         count; // 0x10
    uint8_t          unkPad[0x10];
    Scaleform_Render_VertexPath_GetLastY_Entry**   map;   // 0x28
};

float Scaleform_Render_VertexPath_GetLastY_Deque::Scaleform_Render_VertexPath_GetLastY() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace ns_Scaleform_Render_VertexPath_GetLastY

// @f4 0x142325090
namespace ns_Scaleform_Render_ComplexMesh_UpdateNode_GetMesh {
struct Member
{
    uint8_t unk00;
};

struct Owner
{
    uint8_t unk00[0xA0];
    Member member; // 0xA0
};

// The owner of the member (the member lives at 0xA0).
Owner* Scaleform_Render_ComplexMesh_UpdateNode_GetMesh(Member* member)
{
    return reinterpret_cast<Owner*>(reinterpret_cast<uint8_t*>(member) - 0xA0);
}
}   // namespace ns_Scaleform_Render_ComplexMesh_UpdateNode_GetMesh

// @f4 0x1423250a0
namespace ns_Scaleform_Render_VertexPath_GetMesh {
// Does nothing (an empty override or callback).
void Scaleform_Render_VertexPath_GetMesh()
{
}
}   // namespace ns_Scaleform_Render_VertexPath_GetMesh

// @f4 0x1423250b0
namespace ns_Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig {
struct Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig_Data
{
    uint64_t unk00;
    uint8_t  part[8]; // 0x08
};

class Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig_Source
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();    virtual Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig_Data* GetData(); // 0x1f0
};

// Reasoned: the part (0x08) of the source's (0x50) data, or none.
struct Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig_Object
{
    void* Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig() const;

    uint8_t               unk00[0x50];
    Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig_Source* source; // 0x50
};

void* Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig_Object::Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig() const
{
    Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig_Data* data = source->GetData();
    return data ? data->part : NULL;
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig

// @f4 0x1423250e0
namespace ns_Scaleform_Render_VertexPath_GetMeshCount {
// Returns zero.
int Scaleform_Render_VertexPath_GetMeshCount() { return 0; }
}   // namespace ns_Scaleform_Render_VertexPath_GetMeshCount

// @f4 0x1423250f0
namespace ns_Scaleform_Render_VertexPath_GetMeshTriangleCount {
// Returns zero.
int Scaleform_Render_VertexPath_GetMeshTriangleCount() { return 0; }
}   // namespace ns_Scaleform_Render_VertexPath_GetMeshTriangleCount

// @f4 0x142325100
namespace ns_Scaleform_Render_VertexPath_GetMeshVertexCount {
// Returns zero.
int Scaleform_Render_VertexPath_GetMeshVertexCount() { return 0; }
}   // namespace ns_Scaleform_Render_VertexPath_GetMeshVertexCount

// @f4 0x142325110
namespace ns_Scaleform_Render_TreeCacheRoot_GetThis {
// Returns its argument unchanged.
void* Scaleform_Render_TreeCacheRoot_GetThis(void* object)
{
    return object;
}
}   // namespace ns_Scaleform_Render_TreeCacheRoot_GetThis

// @f4 0x142325120
namespace ns_Scaleform_Render_HAL_GetThreadCommandQueue {
// Stand-in for the class that owns Scaleform_Render_HAL_GetThreadCommandQueue; its layout is not yet in the
// shared headers. Only the slot this getter reads is meaningful here.
class Unk {
public:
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

    void* Scaleform_Render_HAL_GetThreadCommandQueue();
};

// Returns the pointer stored at offset 0x78.
void* Unk::Scaleform_Render_HAL_GetThreadCommandQueue()
{
    return unk78;
}
}   // namespace ns_Scaleform_Render_HAL_GetThreadCommandQueue

// @f4 0x142325130
namespace ns_Scaleform_Render_VertexPath_GetTrianglesI16 {
// Does nothing (an empty override or callback).
void Scaleform_Render_VertexPath_GetTrianglesI16()
{
}
}   // namespace ns_Scaleform_Render_VertexPath_GetTrianglesI16

// @f4 0x142325140
namespace ns_Scaleform_Render_VertexPath_GetVertexCount {
// Returns zero.
int Scaleform_Render_VertexPath_GetVertexCount() { return 0; }
}   // namespace ns_Scaleform_Render_VertexPath_GetVertexCount

// @f4 0x142325150
namespace ns_Scaleform_Render_VertexPath_GetVertices {
// Returns zero.
int Scaleform_Render_VertexPath_GetVertices() { return 0; }
}   // namespace ns_Scaleform_Render_VertexPath_GetVertices

// @f4 0x142325160
namespace ns_Scaleform_Render_TreeRoot_NodeData_HasViewport {
struct TargetStruct
{
    uint8_t unk00[0xa0];
    uint32_t unk0a0;
    uint32_t unk0a4;
};

extern "C" bool Scaleform_Render_TreeRoot_NodeData_HasViewport(TargetStruct* self)
{
    if (self->unk0a0 != 0 && self->unk0a4 != 0)
    {
        return true;
    }

    return false;
}
}   // namespace ns_Scaleform_Render_TreeRoot_NodeData_HasViewport

// @f4 0x142325180
namespace ns_Scaleform_Render_Rect_int_IntersectRect {
uint8_t Scaleform_Render_Rect_int_IntersectRect(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg3 + 0x4);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>(value2) < static_cast<int32_t>(value1))) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg3 + 0xc);
        if (!(static_cast<int32_t>(value4) < static_cast<int32_t>(value3))) {
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1);
            const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg3 + 0x8);
            if (!(static_cast<int32_t>(value6) < static_cast<int32_t>(value5))) {
                const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg3);
                const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
                if (!(static_cast<int32_t>(value8) < static_cast<int32_t>(value7))) {
                    *reinterpret_cast<uint32_t*>(arg2) = (static_cast<int32_t>(value5) > static_cast<int32_t>(value7)) ? value5 : value7;
                    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
                    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg3 + 0x8);
                    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg3 + 0x8);
                    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = (static_cast<int32_t>(value10) > static_cast<int32_t>(value11)) ? value12 : value10;
                    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg3 + 0x4);
                    const uint32_t value15 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
                    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
                    *reinterpret_cast<uint32_t*>(arg2 + 0x4) = (static_cast<int32_t>(value15) > static_cast<int32_t>(value14)) ? value16 : value14;
                    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arg3 + 0xc);
                    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
                    *reinterpret_cast<uint32_t*>(arg2 + 0xc) = (static_cast<int32_t>(value19) > static_cast<int32_t>(value18)) ? value18 : value19;
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_Rect_int_IntersectRect

// @f4 0x1423251f0
namespace ns_Scaleform_Render_Rect_int_Intersects {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

unsigned char Scaleform_Render_Rect_int_Intersects(Object* apThis, Arg1* apArg1)
{
	if ((int)apThis->uc >= (int)apArg1->u4)
	{
	if ((int)apArg1->uc >= (int)apThis->u4)
	{
	if ((int)apArg1->u8 >= (int)apThis->u0)
	{
	unsigned int v0 = apArg1->u0;
	if ((int)apThis->u8 >= (int)v0)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_Scaleform_Render_Rect_int_Intersects

// @f4 0x142325220
namespace ns_Scaleform_HashsetCachedEntry_IsEmpty_Renderer2DImpl {
bool Scaleform_HashsetCachedEntry_IsEmpty_Renderer2DImpl(const uint64_t* self)
{
    return *self == 0xfffffffffffffffeULL;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_IsEmpty_Renderer2DImpl

// @f4 0x142325230
namespace ns_Scaleform_HashsetCachedEntry_IsEmpty_Renderer2DImpl_2 {
bool Scaleform_HashsetCachedEntry_IsEmpty_Renderer2DImpl_2(const uint64_t* self)
{
    return *self == 0xfffffffffffffffeULL;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_IsEmpty_Renderer2DImpl_2

// @f4 0x142325240
namespace ns_Scaleform_Render_TreeCacheNode_IsMaskNode {
// An object with packed flags at +0x4a.  src: reasoned name
struct Flags {
    char unknown000[0x4a];
    uint16_t bits;

    uint32_t Scaleform_Render_TreeCacheNode_IsMaskNode() const;
};

// The 1-bit field at bit 5.
uint32_t Flags::Scaleform_Render_TreeCacheNode_IsMaskNode() const
{
    return (bits >> 5) & 1;
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_IsMaskNode

// @f4 0x142325250
namespace ns_Scaleform_List_IsNull_Scaleform_Render_ComplexMesh_UpdateNode {
// Whether the two pointers are equal.
bool Scaleform_List_IsNull_Scaleform_Render_ComplexMesh_UpdateNode(const void* a, const void* b)
{
    return b == a;
}
}   // namespace ns_Scaleform_List_IsNull_Scaleform_Render_ComplexMesh_UpdateNode

// @f4 0x142325260
namespace ns_Scaleform_Render_Viewport_IsValid {
// Reasoned: whether both words are nonzero.
struct Scaleform_Render_Viewport_IsValid_Pair
{
    bool Scaleform_Render_Viewport_IsValid() const;

    uint32_t first;  // 0x00
    uint32_t second; // 0x04
};

bool Scaleform_Render_Viewport_IsValid_Pair::Scaleform_Render_Viewport_IsValid() const
{
    if (first && second)
        return true;
    return false;
}
}   // namespace ns_Scaleform_Render_Viewport_IsValid

// @f4 0x142325280
namespace ns_Scaleform_Render_Renderer2DImpl_OnHALEvent {
struct Widget {
    char pad0[0x18];
    void* field18;
    char pad1[0xce8 - 0x20];
    char block[0xb0];
    void* ref_d98;
    void* ref_da0;
};

extern void Scaleform_Render_GlyphCache_Initialize_Scaleform_Render_HAL_Scaleform_Render_PrimitiveFillManager(void*, void*, void*);
extern void Scaleform_Render_GlyphCache_Destroy(void*);
extern void Scaleform_Render_ContextImpl_RenderNotify_ReleaseAllContextData(void*);
extern void Scaleform_Render_MeshKeyManager_DestroyAllKeys(void*);

void Scaleform_Render_Renderer2DImpl_OnHALEvent(Widget* self, int mode) {
    switch (mode) {
    case 0:
    case 3:
        Scaleform_Render_GlyphCache_Initialize_Scaleform_Render_HAL_Scaleform_Render_PrimitiveFillManager(self->ref_da0, self->field18, self->block);
        break;
    case 1:
        Scaleform_Render_ContextImpl_RenderNotify_ReleaseAllContextData((char*)self - 0x38);
        Scaleform_Render_MeshKeyManager_DestroyAllKeys(self->ref_d98);
        Scaleform_Render_GlyphCache_Destroy(self->ref_da0);
        break;
    case 2:
        Scaleform_Render_GlyphCache_Destroy(self->ref_da0);
        break;
    }
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_OnHALEvent

// @f4 0x142325400
namespace ns_Scaleform_Render_Renderer2DImpl_SetGlyphCacheParam {
class DispatchInterface_8d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t Scaleform_Render_GlyphCache_Initialize_Scaleform_Render_HAL_Scaleform_Render_PrimitiveFillManager(uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_Render_Renderer2DImpl_SetGlyphCacheParam(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0xde0) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xde4) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0xde8) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xdec) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0xdf0) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0xdf4) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0xdf8) = value13;
    const uint32_t value15 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0xdfc) = value15;
    const uint32_t value17 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0xe00) = value17;
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0xe04) = value19;
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0xe08) = value21;
    const uint32_t value23 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2c);
    *reinterpret_cast<uint32_t*>(arg1 + 0xe0c) = value23;
    const uint32_t value25 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(arg1 + 0xe10) = value25;
    const uint32_t value27 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(arg1 + 0xe14) = value27;
    const uint64_t value29 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_8d*>(value29)->Invoke();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint64_t value32 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    const uint64_t value33 = *reinterpret_cast<const uint64_t*>(arg1 + 0xdd8);
    return Scaleform_Render_GlyphCache_Initialize_Scaleform_Render_HAL_Scaleform_Render_PrimitiveFillManager(value33, value32, arg1 + 0xd20);
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_SetGlyphCacheParam

// @f4 0x142325520
namespace ns_Scaleform_Render_VertexPath_StretchTo {
struct Arg1;

#pragma pack(push, 1)
struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)

Arg1* Scaleform_Render_VertexPath_StretchTo(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}
}   // namespace ns_Scaleform_Render_VertexPath_StretchTo

// @f4 0x142325540
namespace ns_Scaleform_Render_VertexPath_Transform {
// Does nothing (an empty override or callback).
void Scaleform_Render_VertexPath_Transform()
{
}
}   // namespace ns_Scaleform_Render_VertexPath_Transform

// @f4 0x142325550
namespace ns_Scaleform_Render_Renderer2DImpl_UpdateComplexMeshes {
// Win32 critical section (40 bytes on x64).
struct _RTL_CRITICAL_SECTION
{
    void*    DebugInfo;
    int32_t  LockCount;
    int32_t  RecursionCount;
    void*    OwningThread;
    void*    LockSemaphore;
    uint64_t SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section) throw();
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section) throw();

// Intrusive doubly linked list node (Scaleform style: prev, next).
struct ListNode
{
    ListNode* pPrev;  // 00
    ListNode* pNext;  // 08
};

// Scaleform-style lock: a critical section with a scoped locker.
class Lock
{
public:
    class Locker
    {
    public:
        Locker(Lock* lock) : pLock(lock) { EnterCriticalSection(&pLock->cs); }
        ~Locker() { LeaveCriticalSection(&pLock->cs); }

        Lock* pLock;
    };

    CRITICAL_SECTION cs;  // 00
};

struct SharedLock
{
    void*    pVtable;  // 00
    uint64_t uiOwner;  // 08
    Lock     lock;     // 10
};

struct ListedItem;
void Scaleform_Render_ComplexMesh_updateFills(ListedItem* item) throw();

struct ListedItem
{
    char     header[0xa0];
    ListNode node;  // A0
};

struct ItemOwner
{
    char        header[0xdd0];
    SharedLock* pLock;   // DD0
    char        gap[0x40];
    ListNode    items;   // E18
};

void Scaleform_Render_Renderer2DImpl_UpdateComplexMeshes(ItemOwner* owner)
{
    Lock::Locker guard(&owner->pLock->lock);
    for (ListNode* node = owner->items.pNext; node != &owner->items; node = node->pNext) {
        Scaleform_Render_ComplexMesh_updateFills((ListedItem*)((char*)node - 0xa0));
    }
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_UpdateComplexMeshes
