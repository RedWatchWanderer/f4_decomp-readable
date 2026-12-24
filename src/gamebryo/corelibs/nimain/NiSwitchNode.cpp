// Functions of gamebryo/corelibs/nimain/NiSwitchNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <math.h>
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ba72e0
namespace ns_NiSwitchNode_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x140];
	unsigned short u140;
	char pad142[0x2];
	unsigned int u144;
	char pad148[0x1a];
	unsigned short u162;
};

struct Member150_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x140];
	unsigned short u140;
	char pad142[0x2];
	unsigned int u144;
	char pad148[0x8];
	Member150_Arg1 k150;
};

void NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(void*, unsigned int);
void NiNode_CopyMembers(Object*, Arg1*, unsigned __int64);

void NiSwitchNode_CopyMembers(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(&apArg1->k150, apThis->u162);
	NiNode_CopyMembers(apThis, apArg1, auiArg2);
	apArg1->u140 = (unsigned short)apThis->u140;
	unsigned int v0 = apThis->u144;
	apArg1->u144 = v0;
}
}   // namespace ns_NiSwitchNode_CopyMembers

// @f4 0x141ba7350
namespace ns_NiSwitchNode_LoadBinary {
uint64_t NiNode_LoadBinary();
class DispatchInterface141ba7350_39 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141ba7350_5a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiSwitchNode_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiNode_LoadBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141ba7350_39*>(value2)->Invoke(arg1 + 0x140, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141ba7350_5a*>(value6)->Invoke(arg1 + 0x144, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    *reinterpret_cast<uint16_t*>(arg1 + 0x140) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x140) | 2);
    return callResult3;
}
}   // namespace ns_NiSwitchNode_LoadBinary

// @f4 0x141ba73e0
namespace ns_NiSwitchNode_LinkObject {
void NiNode_LinkObject();

void NiSwitchNode_LinkObject(void)
{
    NiNode_LinkObject();
    return;
}
}   // namespace ns_NiSwitchNode_LinkObject

// @f4 0x141ba73f0
namespace ns_NiSwitchNode_RegisterStreamables {
void NiNode_RegisterStreamables();

void NiSwitchNode_RegisterStreamables(void)
{
    NiNode_RegisterStreamables();
    return;
}
}   // namespace ns_NiSwitchNode_RegisterStreamables

// @f4 0x141ba7400
namespace ns_NiSwitchNode_SaveBinary {
class BinaryStream_141ba7400
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual size_t Write(const void* data, uint32_t size);

    size_t position;                // 0x08
};

struct Stream_141ba7400
{
    char pad000[0x3a0];
    BinaryStream_141ba7400* binary; // 0x3a0
};

class NiSwitchNode_NiNode_SaveBinary
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void NiSwitchNode_SaveBinary(Stream_141ba7400* stream);

    void NiNode_SaveBinary(Stream_141ba7400* stream);

    char pad08[0x140 - 0x8];
    uint16_t index;                 // 0x140
    uint16_t pad142;
    uint32_t updateFlags;           // 0x144
};

void NiSwitchNode_NiNode_SaveBinary::NiSwitchNode_SaveBinary(Stream_141ba7400* stream)
{
    NiNode_SaveBinary(stream);
    BinaryStream_141ba7400* out = stream->binary;
    out->position += out->Write(&index, 2);
    out = stream->binary;
    out->position += out->Write(&updateFlags, 4);
}
}   // namespace ns_NiSwitchNode_SaveBinary

// @f4 0x141ba7480
namespace ns_NiSwitchNode_IsEqual {
// Compares a switch node with another: equal when their node data are equal, they select the same child and bit
// 0 of their flags agrees.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
// src: RTTI (NiNode)
class NiNode : public NiObject
{
public:
    bool NiNode_IsEqual(NiObject* object);   // NiNode::IsEqual, the base class's own
};

// src: RTTI (NiSwitchNode); a private stand-in until include/ has the type.
class NiSwitchNode : public NiNode
{
public:
    bool NiSwitchNode_IsEqual(NiObject* object);

    unsigned char unknown010[0x130];
    uint16_t flags;
    unsigned char unknown142[0x2];
    int32_t index;
};

bool NiSwitchNode::NiSwitchNode_IsEqual(NiObject* object)
{
    if (NiNode::NiNode_IsEqual(object))
    {
        NiSwitchNode* other = static_cast<NiSwitchNode*>(object);
        if (index == other->index && !((other->flags ^ flags) & 1))
            return true;
    }
    return false;
}
}   // namespace ns_NiSwitchNode_IsEqual

// @f4 0x141ba7570
namespace ns_NiSwitchNode_ctor {
void* NiMalloc_uint64(size_t bytes);      // NiAlloc

// src: RTTI (vtable ??_7?$NiTMallocInterface@I@@)
template <class T>
class NiTMallocInterface
{
};

// Gamebryo NiTArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray(uint16_t initialSize, uint16_t grow) throw()
        : maxSize(initialSize), size(0), usedSize(0), growBy(grow)
    {
        if (initialSize)
            base = (T*)NiMalloc_uint64(initialSize * sizeof(T));
        else
            base = 0;
    }
    virtual ~NiTArray() {}

    T* base;            // 0x08
    uint16_t maxSize;   // 0x10
    uint16_t size;      // 0x12
    uint16_t usedSize;  // 0x14
    uint16_t growBy;    // 0x16
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(uint16_t initialSize, uint16_t grow) throw()
        : NiTArray<T, NiTMallocInterface<T> >(initialSize, grow)
    {
    }
    virtual ~NiTPrimitiveArray() {}
};

template class NiTPrimitiveArray<uint32_t>;

// base class NiNode (ctor at 0x141b98920)
class __declspec(align(16)) NiNode_ctor_
{
public:
    explicit NiNode_ctor_(uint32_t childCount) throw();
    virtual ~NiNode_ctor_() throw();

    char data08[0x140 - 0x8];
};

struct NiTFlags_u16
{
    NiTFlags_u16() throw() : m_uiFlags(0) {}
    uint16_t m_uiFlags;
};

class NiSwitchNode : public NiNode_ctor_
{
public:
    NiSwitchNode() throw();
    virtual ~NiSwitchNode() throw();

    NiTFlags_u16 m_uFlags;                      // 0x140
    int m_iIndex;                               // 0x144
    float m_fSavedTime;                         // 0x148
    unsigned int m_uiRevID;                     // 0x14c
    NiTPrimitiveArray<uint32_t> m_kChildRevID;  // 0x150
};

// src: PC_PDB_2019 0x141ba7570
NiSwitchNode::NiSwitchNode() throw()
    : NiNode_ctor_(0), m_iIndex(-1), m_fSavedTime(0.0f), m_uiRevID(1), m_kChildRevID(1, 1)
{
    m_uFlags.m_uiFlags |= 3;
}
}   // namespace ns_NiSwitchNode_ctor

// @f4 0x141ba7600
namespace ns_NiSwitchNode_AttachChild {
class NiAVObject;

// src: modding community (Gamebryo NiTPrimitiveArray<unsigned int>: base, max size, size, used count, grow by)
struct NiUIntArray {
    void* vtable;            // 00
    uint32_t* base;          // 08
    uint16_t maxSize;        // 10
    uint16_t size;           // 12
    uint16_t usedCount;      // 14
    uint16_t growBy;         // 16

    void SetAt(uint32_t index, uint32_t element)
    {
        if (index >= size) {
            size = (uint16_t)(index + 1);
            if (element != 0) {
                ++usedCount;
            }
        } else if (element != 0) {
            if (base[index] == 0) {
                ++usedCount;
            }
        } else if (base[index] != 0) {
            --usedCount;
        }
        base[index] = element;
    }
};

void NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(NiUIntArray* array, uint32_t maxSize);  // NiTPrimitiveArray::SetSize

// src: RTTI (.?AVNiSwitchNode@@); fields from this function, names from the modding community (Gamebryo)
class NiSwitchNode {
public:
    virtual ~NiSwitchNode();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    uint32_t unk148;
    uint32_t updateControllers;    // 14C
    NiUIntArray childUpdateTimes;  // 150
};

void NiNode_AttachChild(NiSwitchNode* node, NiAVObject* child, bool firstAvailable);  // NiNode::AttachChild

// src: modding community (NiNode::AttachChild, slot 58, overridden by NiSwitchNode) and RTTI. Attaches the child,
// then grows the per-child update-time array by one cleared entry.
void AttachChild(NiSwitchNode* node, NiAVObject* child, bool firstAvailable)
{
    NiNode_AttachChild(node, child, firstAvailable);
    node->updateControllers = 1;
    NiUIntArray& times = node->childUpdateTimes;
    uint32_t index = times.size;
    if (index >= times.maxSize) {
        NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(&times, index + times.growBy);
    }
    times.SetAt(index, 0);
}
}   // namespace ns_NiSwitchNode_AttachChild

// @f4 0x141ba7680
namespace ns_NiSwitchNode_DetachChild {
typedef uint64_t (*MemberCallback141ba7680_15)(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141ba7680_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiSwitchNode_DetachChild(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141ba7680_15*>(value41 + 0x1e0))(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value271 = outputValue1;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<DispatchInterface141ba7680_2e*>(value271)->Invoke();
            return callResult461;
        }
    }
}
}   // namespace ns_NiSwitchNode_DetachChild

// @f4 0x141ba7800
namespace ns_NiSwitchNode_DetachChildAt {
typedef uint64_t (*MemberCallback141ba7800_15)(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141ba7800_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiSwitchNode_DetachChildAt(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141ba7800_15*>(value41 + 0x1f0))(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value271 = outputValue1;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<DispatchInterface141ba7800_2e*>(value271)->Invoke();
            return callResult461;
        }
    }
}
}   // namespace ns_NiSwitchNode_DetachChildAt

// @f4 0x141ba7840
namespace ns_NiSwitchNode_DetachChildAt_NiPointer {
// src: PC_PDB_2019 0x141ba7840

struct RefObject {
    void** vtbl;
    volatile long refCount;
};
struct NiAVObject { void** vtbl; volatile long refCount; };

static void ReleaseObj(NiAVObject* p)
{
    if (p) {
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&p->refCount);
        if (newRefCount == 0)
            ((void(**)(NiAVObject*))p->vtbl)[1](p);
    }
}

struct NiPointer {
    NiAVObject* p;
    NiPointer() : p(0) {}
    ~NiPointer() { ReleaseObj(p); }
    NiPointer& operator=(const NiPointer& other)
    {
        NiAVObject* old = p;
        if (old != other.p) {
            if (other.p) _InterlockedIncrement(&other.p->refCount);
            p = other.p;
            ReleaseObj(old);
        }
        return *this;
    }
};

struct SwitchNode {
    char pad0[0x128];
    NiAVObject** children;
    char pad130[2];
    unsigned short childCount;
    char pad134[0x10];
    int index;
    char pad148[4];
    int revID;
    char pad150[8];
    unsigned int* revData;
    char pad160[2];
    unsigned short revCount;
    unsigned short revCapacity;
};

extern "C" void NiNode_DetachChildAt_NiPointer(SwitchNode* self, unsigned int i, NiPointer& spObject);

extern "C" void NiSwitchNode_DetachChildAt_NiPointer(SwitchNode* self, unsigned int i, NiPointer& out)
{
    unsigned short* pCap = &self->revCapacity;
    unsigned short* pCnt = &self->revCount;
    self->revID = 1;
    if (i < self->childCount && i < self->revCount) {
        unsigned int id = self->revData[i];
        self->revData[i] = 0;
        if (id != 0)
            *pCap = (unsigned short)(*pCap - 1);
        unsigned short last = (unsigned short)(*pCnt - 1);
        if (i == last)
            *pCnt = (unsigned short)(*pCnt - 1);
    }

    NiPointer spObject;
    NiNode_DetachChildAt_NiPointer(self, i, spObject);

    if (self->index > -1) {
        if (self->index >= (int)self->childCount || self->children[(unsigned int)self->index] == 0)
            self->index = -1;
    }
    NiAVObject* oldOut = out.p;
    if (oldOut != spObject.p) {
        NiAVObject* newOut = spObject.p;
        if (newOut) _InterlockedIncrement(&newOut->refCount);
        out.p = newOut;
        ReleaseObj(oldOut);
    }
}
}   // namespace ns_NiSwitchNode_DetachChildAt_NiPointer

// @f4 0x141ba7960
namespace ns_NiSwitchNode_SetAt {
typedef uint64_t (*MemberCallback141ba7960_15)(uint64_t, uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141ba7960_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiSwitchNode_SetAt(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141ba7960_15*>(value41 + 0x200))(arg1, arg2, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value271 = outputValue1;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<DispatchInterface141ba7960_2e*>(value271)->Invoke();
            return callResult461;
        }
    }
}
}   // namespace ns_NiSwitchNode_SetAt

// @f4 0x141ba79a0
namespace ns_NiSwitchNode_SetAt_NiPointer {
// Per-child reference bookkeeping kept inside NiSwitchNode at offset 0x150.
struct SwitchChildCounts {
    char reserved[8];
    int* counts;
    uint16_t count1;
    uint16_t active;
    uint16_t total;
    uint16_t bias;
};

// NiSwitchNode, virtual function slot 64.  src: RTTI (NiSwitchNode vtable at 0x142e15628);
// reasoned from the per-child counts array and the total-reference counter it maintains.
class NiSwitchNode {
    char reserved[0x14c];
public:
    int reentrant;
    SwitchChildCounts children;

    void clearChildCount(uint32_t index, uint64_t arg3, uint64_t arg4);
};

void NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(void* counts, uint32_t count);
void NiNode_SetAt_NiPointer(NiSwitchNode* node, uint32_t index, uint64_t arg3, uint64_t arg4);

void NiSwitchNode::clearChildCount(uint32_t index, uint64_t arg3, uint64_t arg4)
{
    SwitchChildCounts& kids = children;
    reentrant = 1;
    if (index >= kids.count1)
        NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(&kids, index + kids.bias);
    if (index >= kids.active)
        kids.active = (uint16_t)(index + 1);
    else if (kids.counts[index] != 0)
        kids.total = (uint16_t)(kids.total - 1);
    kids.counts[index] = 0;
    NiNode_SetAt_NiPointer(this, index, arg3, arg4);
}
}   // namespace ns_NiSwitchNode_SetAt_NiPointer

// @f4 0x141ba7a50
namespace ns_NiSwitchNode_UpdateControllers {
// src: reasoned layout. The culling process (bit 0 of +0x10 asks for controller callbacks).
struct SwitchCullingProcess {
    void* unk00;
    void* unk08;
    uint8_t flags;  // 10
};

// src: RTTI (.?AVNiAVObject@@) seen through its visibility callback, vtable slot 40.
class SwitchChild {
public:
    virtual ~SwitchChild();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void OnVisible(SwitchCullingProcess& culler);
};

// src: reasoned. One entry of the node's controller list (next at +0x40); vtable slot 42 is told about visibility.
class SwitchController {
public:
    virtual ~SwitchController();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void OnVisible(SwitchCullingProcess& culler);

    void* unk08[7];
    SwitchController* next;  // 40
};

// src: RTTI (.?AVNiSwitchNode@@) seen through the members this function reads; a separate stand-in name because
// another function of this file declares NiSwitchNode for AttachChild.
struct NiSwitchNodeView {
    void* vtable;
    void* unk08;
    void* unk10;
    SwitchController* controllers;  // 18
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    SwitchChild** children;         // 128
    void* unk130;
    void* unk138;
    uint16_t switchFlags;           // 140
    uint16_t unk142;
    int32_t index;                  // 144
};

void NiNode_UpdateControllers(NiSwitchNodeView* node, SwitchCullingProcess& culler);  // NiNode::OnVisible

// src: modding community (NiAVObject::OnVisible, slot 40, overridden by NiSwitchNode) and RTTI. When only the active
// child is shown, tells the controllers (if asked) and then just that child; otherwise the plain node pass runs.
void OnVisible(NiSwitchNodeView* node, SwitchCullingProcess& culler)
{
    if (node->switchFlags & 1) {
        if (node->index >= 0) {
            if (culler.flags & 1) {
                for (SwitchController* controller = node->controllers; controller; controller = controller->next) {
                    controller->OnVisible(culler);
                }
            }
            SwitchChild* child = node->children[(uint32_t)node->index];
            if (child) {
                child->OnVisible(culler);
            }
        }
    } else {
        NiNode_UpdateControllers(node, culler);
    }
}
}   // namespace ns_NiSwitchNode_UpdateControllers

// @f4 0x141ba7af0
namespace ns_NiSwitchNode_UpdateDownwardPass {
// Updates a switch node in a downward pass: records whether this update is a selective one (flag bit 1) and the
// update time; a switch node that shows only its selected child (flag bit 0) updates its controllers, its world
// data and that child, then takes the child's world bound; otherwise it updates as a plain node.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiUpdateData
{
public:
    float time;
    unsigned char unknown004[0xC];
    uint8_t flags;
};

class NiBound
{
public:
    void SetCenterAndRadius(const NiPoint3& newCenter, float newRadius)
    {
        center = newCenter;
        radius = newRadius;
    }

    NiPoint3 center;
    float radius;
};

class NiAlphaProperty;
class PerformOpFunc;
class BSFixedString;
class NiNode;

// src: RTTI (NiTimeController); next after the NIF format (NifTools nif.xml: Next Controller).
class NiTimeController : public NiObject
{
public:
    // Slots 0x140-0x148 are not used here; named by their offsets.
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150(NiUpdateData& data);   // updates the controller

    unsigned char unknown010[0x30];
    NiTimeController* next;
};

// NiAVObject's slots 28-34 after CommonLibF4 NiAVObject.h.
class NiAVObject : public NiObject
{
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void PerformOp(PerformOpFunc& operation);
    virtual void AttachProperty(NiAlphaProperty* property);
    virtual void SetMaterialNeedsUpdate(bool needsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool needsUpdate);
    virtual void SetAppCulled(bool appCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool selectiveUpdateTransforms, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* data);

    unsigned char unknown010[0x8];
    NiTimeController* controllers;       // NiObjectNET's controller list (src: CommonLibF4 NiObjectNET.h)
    unsigned char unknown020[0x90];
    NiBound worldBound;                  // src: CommonLibF4 NiAVObject.h
};

// Gamebryo's sparse array (layout after F4SE NiTypes.h).
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_data;
    uint16_t m_arrayBufLen;
    uint16_t m_emptyRunStart;
    uint16_t m_size;
    uint16_t m_growSize;
};

class RevisionTable
{
public:
    void NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAt(int32_t index, uint32_t* revision);
};

// src: RTTI (NiSwitchNode); flags and index as the NIF format names them (NifTools nif.xml), the update time and
// revision fields in own words.
class NiSwitchNode : public NiAVObject
{
public:
    void NiSwitchNode_UpdateDownwardPass(NiUpdateData& data, uint32_t updateFlags);
    void NiNode_UpdateDownwardPass(NiUpdateData& data, uint32_t updateFlags);   // NiNode::UpdateDownwardPass, the base class's own

    unsigned char unknown0C0[0x60];
    NiTArray<NiAVObject*> m_children;    // src: F4SE NiNodes.h
    unsigned char unknown138[0x8];
    uint16_t flags;
    unsigned char unknown142[0x2];
    int32_t index;
    float lastUpdateTime;
    uint32_t revision;
    RevisionTable childRevisions;
};

void NiSwitchNode::NiSwitchNode_UpdateDownwardPass(NiUpdateData& data, uint32_t updateFlags)
{
    if (data.flags & 1)
        flags |= 2;
    else
        flags &= ~2;
    lastUpdateTime = data.time;
    if (flags & 1)
    {
        ++revision;
        if (data.flags & 1)
        {
            for (NiTimeController* controller = controllers; controller; controller = controller->next)
                controller->unknown150(data);
        }
        UpdateWorldData(&data);
        int32_t selected = index;
        if (selected >= 0)
        {
            NiAVObject* child = m_children.m_data[static_cast<uint32_t>(selected)];
            if (child)
            {
                child->UpdateDownwardPass(data, updateFlags);
                childRevisions.NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAt(index, &revision);
                worldBound.SetCenterAndRadius(child->worldBound.center, child->worldBound.radius);
            }
        }
    }
    else
    {
        NiNode_UpdateDownwardPass(data, updateFlags);
    }
}
}   // namespace ns_NiSwitchNode_UpdateDownwardPass

// @f4 0x141ba7c40
namespace ns_NiSwitchNode_UpdateSelectedDownwardPass {
// Updates a switch node in a selective downward pass: records the update time; a switch node that shows only its
// selected child (switch flag bit 0) updates its controllers under its own flag bit 3, its world data when the update
// asks for it and flag bit 2 is set, and that child by the child's own update kind, then takes the child's world
// bound; otherwise it updates as a plain node.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiUpdateData
{
public:
    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }
    bool IsFlagClear(uint32_t bit) const { return ((flags >> bit) & 1) ? false : true; }

    float time;
    unsigned char unknown004[0xC];
    uint32_t flags;
};

class NiBound
{
public:
    void SetCenterAndRadius(const NiPoint3& newCenter, float newRadius)
    {
        center = newCenter;
        radius = newRadius;
    }

    NiPoint3 center;
    float radius;
};

class NiAlphaProperty;
class PerformOpFunc;
class BSFixedString;
class NiNode;

// src: RTTI (NiTimeController); next after the NIF format (NifTools nif.xml: Next Controller).
class NiTimeController : public NiObject
{
public:
    // Slots 0x140-0x148 are not used here; named by their offsets.
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150(NiUpdateData& data);   // updates the controller

    unsigned char unknown010[0x30];
    NiTimeController* next;
};

// NiAVObject's slots 28-34 after CommonLibF4 NiAVObject.h.
class NiAVObject : public NiObject
{
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void PerformOp(PerformOpFunc& operation);
    virtual void AttachProperty(NiAlphaProperty* property);
    virtual void SetMaterialNeedsUpdate(bool needsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool needsUpdate);
    virtual void SetAppCulled(bool appCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool selectiveUpdateTransforms, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* data);

    unsigned char unknown010[0x8];
    NiTimeController* controllers;       // NiObjectNET's controller list (src: CommonLibF4 NiObjectNET.h)
    unsigned char unknown020[0x90];
    NiBound worldBound;                  // src: CommonLibF4 NiAVObject.h
    unsigned char unknown0C0[0x48];
    uint64_t flags;                      // src: CommonLibF4 NiAVObject.h

    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }
};

// Gamebryo's sparse array (layout after F4SE NiTypes.h).
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_data;
    uint16_t m_arrayBufLen;
    uint16_t m_emptyRunStart;
    uint16_t m_size;
    uint16_t m_growSize;
};

class RevisionTable
{
public:
    void NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAt(int32_t index, uint32_t* revision);
};

// src: RTTI (NiSwitchNode); flags and index as the NIF format names them (NifTools nif.xml), the update time and
// revision fields in own words.
class NiSwitchNode : public NiAVObject
{
public:
    void NiSwitchNode_UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t updateFlags);
    void NiNode_UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t updateFlags);   // NiNode::UpdateSelectedDownwardPass, the base class's own

    unsigned char unknown110[0x10];
    NiTArray<NiAVObject*> m_children;    // src: F4SE NiNodes.h
    unsigned char unknown138[0x8];
    uint16_t switchFlags;
    unsigned char unknown142[0x2];
    int32_t index;
    float lastUpdateTime;
    uint32_t revision;
    RevisionTable childRevisions;
};

void NiSwitchNode::NiSwitchNode_UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t updateFlags)
{
    lastUpdateTime = data.time;
    if (switchFlags & 1)
    {
        ++revision;
        bool selective = (data.flags & 1) != 0;
        if (TestFlag(3))
            data.flags |= 1;
        else
            data.flags &= ~1;
        if (data.flags & 1)
        {
            for (NiTimeController* controller = controllers; controller; controller = controller->next)
                controller->unknown150(data);
        }
        if (selective)
            data.flags |= 1;
        else
            data.flags &= ~1;
        if (data.IsFlagClear(1) && TestFlag(2))
            UpdateWorldData(&data);
        int32_t selected = index;
        if (selected >= 0)
        {
            NiAVObject* child = m_children.m_data[static_cast<uint32_t>(selected)];
            if (child)
            {
                if (child->TestFlag(1))
                {
                    if (child->TestFlag(4))
                        child->UpdateRigidDownwardPass(data, updateFlags);
                    else
                        child->UpdateSelectedDownwardPass(data, updateFlags);
                }
                childRevisions.NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAt(index, &revision);
                worldBound.SetCenterAndRadius(child->worldBound.center, child->worldBound.radius);
            }
        }
    }
    else
    {
        NiNode_UpdateSelectedDownwardPass(data, updateFlags);
    }
}
}   // namespace ns_NiSwitchNode_UpdateSelectedDownwardPass

// @f4 0x141ba7dd0
namespace ns_NiSwitchNode_UpdateRigidDownwardPass {
// Updates a switch node in a rigid downward pass: records the update time; a switch node that shows only its
// selected child (switch flag bit 0) updates its controllers under its own flag bit 3, its world data and that child
// (when the child takes part, its flag bit 1), then takes the child's world bound; otherwise it updates as a plain
// node.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiUpdateData
{
public:
    float time;
    unsigned char unknown004[0xC];
    uint32_t flags;
};

class NiBound
{
public:
    void SetCenterAndRadius(const NiPoint3& newCenter, float newRadius)
    {
        center = newCenter;
        radius = newRadius;
    }

    NiPoint3 center;
    float radius;
};

class NiAlphaProperty;
class PerformOpFunc;
class BSFixedString;
class NiNode;

// src: RTTI (NiTimeController); next after the NIF format (NifTools nif.xml: Next Controller).
class NiTimeController : public NiObject
{
public:
    // Slots 0x140-0x148 are not used here; named by their offsets.
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150(NiUpdateData& data);   // updates the controller

    unsigned char unknown010[0x30];
    NiTimeController* next;
};

// NiAVObject's slots 28-34 after CommonLibF4 NiAVObject.h.
class NiAVObject : public NiObject
{
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void PerformOp(PerformOpFunc& operation);
    virtual void AttachProperty(NiAlphaProperty* property);
    virtual void SetMaterialNeedsUpdate(bool needsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool needsUpdate);
    virtual void SetAppCulled(bool appCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool selectiveUpdateTransforms, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* data);

    unsigned char unknown010[0x8];
    NiTimeController* controllers;       // NiObjectNET's controller list (src: CommonLibF4 NiObjectNET.h)
    unsigned char unknown020[0x90];
    NiBound worldBound;                  // src: CommonLibF4 NiAVObject.h
    unsigned char unknown0C0[0x48];
    uint64_t flags;                      // src: CommonLibF4 NiAVObject.h

    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }
};

// Gamebryo's sparse array (layout after F4SE NiTypes.h).
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_data;
    uint16_t m_arrayBufLen;
    uint16_t m_emptyRunStart;
    uint16_t m_size;
    uint16_t m_growSize;
};

class RevisionTable
{
public:
    void NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAt(int32_t index, uint32_t* revision);
};

// src: RTTI (NiSwitchNode); flags and index as the NIF format names them (NifTools nif.xml), the update time and
// revision fields in own words.
class NiSwitchNode : public NiAVObject
{
public:
    void NiSwitchNode_UpdateRigidDownwardPass(NiUpdateData& data, uint32_t updateFlags);
    void NiNode_UpdateRigidDownwardPass(NiUpdateData& data, uint32_t updateFlags);   // NiNode::UpdateRigidDownwardPass, the base class's own

    unsigned char unknown110[0x10];
    NiTArray<NiAVObject*> m_children;    // src: F4SE NiNodes.h
    unsigned char unknown138[0x8];
    uint16_t switchFlags;
    unsigned char unknown142[0x2];
    int32_t index;
    float lastUpdateTime;
    uint32_t revision;
    RevisionTable childRevisions;
};

void NiSwitchNode::NiSwitchNode_UpdateRigidDownwardPass(NiUpdateData& data, uint32_t updateFlags)
{
    lastUpdateTime = data.time;
    if (switchFlags & 1)
    {
        ++revision;
        bool selective = (data.flags & 1) != 0;
        if (TestFlag(3))
            data.flags |= 1;
        else
            data.flags &= ~1;
        if (data.flags & 1)
        {
            for (NiTimeController* controller = controllers; controller; controller = controller->next)
                controller->unknown150(data);
        }
        if (selective)
            data.flags |= 1;
        else
            data.flags &= ~1;
        UpdateWorldData(&data);
        int32_t selected = index;
        if (selected >= 0)
        {
            NiAVObject* child = m_children.m_data[static_cast<uint32_t>(selected)];
            if (child)
            {
                if (child->TestFlag(1))
                    child->UpdateRigidDownwardPass(data, updateFlags);
                childRevisions.NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAt(index, &revision);
                worldBound.SetCenterAndRadius(child->worldBound.center, child->worldBound.radius);
            }
        }
    }
    else
    {
        NiNode_UpdateRigidDownwardPass(data, updateFlags);
    }
}
}   // namespace ns_NiSwitchNode_UpdateRigidDownwardPass

// @f4 0x141ba7f30
namespace ns_NiSwitchNode_UpdateWorldBound {
struct Point3
{
    float x;
    float y;
    float z;
};

struct SceneBound
{
    Point3 center;
    float radius;

    void CopyFrom(const SceneBound& other)
    {
        const float newRadius = other.radius;
        center = other.center;
        radius = newRadius;
    }
};

struct SceneObject
{
    unsigned char objectState[0xb0];
    SceneBound worldBound;
};

struct NiSwitchNode : SceneObject
{
    unsigned char nodeState[0x68];
    SceneObject** children;
    uint32_t childCapacity;
    uint32_t childCount;
    uint64_t childStorageState;
    uint32_t switchFlags;
    int32_t activeChild;
};

void NiNode_UpdateWorldBound(NiSwitchNode* node);

void NiSwitchNode_UpdateWorldBound(NiSwitchNode* node)
{
    if (node->switchFlags & 1)
    {
        SceneObject* child = node->activeChild >= 0 ? node->children[static_cast<uint32_t>(node->activeChild)] : 0;
        if (child)
            node->worldBound.CopyFrom(child->worldBound);
        else
            node->worldBound.radius = 0.0f;
    }
    else
        return NiNode_UpdateWorldBound(node);
}
}   // namespace ns_NiSwitchNode_UpdateWorldBound

// @f4 0x141ba7fb0
namespace ns_NiSwitchNode_OnVisible {
struct UpdateTarget;
struct UpdateOptions
{
    float weight;
    void* context;
    uint32_t enabled;
    uint32_t startOffset;
    uint32_t endOffset;
};

struct Animation;
struct AnimationDispatch
{
    void (*baseMethods[48])();
    void (*update)(Animation*, const UpdateOptions*, bool);
};

struct Animation
{
    AnimationDispatch* dispatch;
};

struct VersionArray
{
    void* allocator;
    uint32_t* values;
};

struct AnimationController
{
    unsigned char inheritedState[0x128];
    Animation** animations;
    uint64_t animationCapacity;
    uint64_t animationCount;
    uint16_t flags;
    int32_t activeIndex;
    float weight;
    uint32_t version;
    VersionArray versions;
};

void NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAt(VersionArray* versions, uint32_t index, const uint32_t& version);
void NiAVObject_Cull(Animation* animation, UpdateTarget* target);

void NiSwitchNode_OnVisible(AnimationController* controller, UpdateTarget* target)
{
    uint32_t index = controller->activeIndex;
    if (static_cast<int32_t>(index) < 0)
        return;

    Animation* animation = controller->animations[index];
    if (!animation)
        return;

    if (controller->versions.values[index] != controller->version)
    {
        NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAt(&controller->versions, index, controller->version);
        UpdateOptions options;
        options.weight = controller->weight;
        options.context = 0;
        options.enabled = (controller->flags & 2) ? true : false;
        options.startOffset = 0;
        options.endOffset = 0;
        animation->dispatch->update(animation, &options, false);
    }
    NiAVObject_Cull(animation, target);
}
}   // namespace ns_NiSwitchNode_OnVisible

// @f4 0x141ba8080
namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiSwitchNode {
class Stream
{
public:
    virtual void Close();
    virtual void Flush();
    virtual bool Seek(size_t offset);
    virtual size_t Size() const;
    virtual size_t Read(void* destination, size_t byteCount);
    virtual size_t Write(const void* source, size_t byteCount);

    size_t position;
};

void NiBinaryStreamLoad_NiTFlags_unsigned_short_NiSwitchNode(Stream* stream, const wchar_t* text, uint32_t length)
{
    stream->position += stream->Write(text, size_t(length) * sizeof(wchar_t));
}
}   // namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiSwitchNode

// @f4 0x141ba80a0
namespace ns_NiBinaryStreamSave_int {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<int>(NiBinaryStream& stream, int* values, uint32_t count)
{
    uint32_t elementSize = sizeof(int);
    stream.Write(values, count * elementSize);
}
}   // namespace ns_NiBinaryStreamSave_int

// @f4 0x141ba80d0
namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiSwitchNode {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// src: RTTI (class key)
class NiSwitchNode;

// Bit flags stored in a T, owned by class Owner.  src: modding community (Buffout 4 PDB)
template <class T, class Owner>
class NiTFlags {
public:
    T flags;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<NiTFlags<uint16_t, NiSwitchNode>>(NiBinaryStream& stream, NiTFlags<uint16_t, NiSwitchNode>* values, uint32_t count)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, NiSwitchNode>);
    stream.Write(values, count * elementSize);
}
}   // namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiSwitchNode

// @f4 0x141ba80f0
namespace ns_NiStreamLoadBinary_int_NiStream {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void NiStreamLoadBinary_int_NiStream(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadBinary_int_NiStream(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace ns_NiStreamLoadBinary_int_NiStream

// @f4 0x141ba8120
namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiSwitchNode {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void NiStreamLoadBinary_NiTFlags_unsigned_short_NiSwitchNode(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadBinary_NiTFlags_unsigned_short_NiSwitchNode(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiSwitchNode

// @f4 0x141ba8150
namespace ns_NiStreamSaveBinary_int_NiSwitchNode {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void NiStreamSaveBinary_int(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveBinary_int(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace ns_NiStreamSaveBinary_int_NiSwitchNode

// @f4 0x141ba8180
namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiSwitchNode {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void NiStreamSaveBinary_NiTFlags_unsigned_short_NiSwitchNode(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveBinary_NiTFlags_unsigned_short_NiSwitchNode(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiSwitchNode

// @f4 0x141ba81c0
namespace ns_NiSwitchNode_dtor {
uint64_t NiFree_NiMemoryDefines(uint64_t);
uint64_t NiNode_dtor(uint64_t);

extern unsigned char NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable[];

uint64_t NiSwitchNode_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x150) = reinterpret_cast<uintptr_t>(NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x158);
    NiFree_NiMemoryDefines(value2);
    return NiNode_dtor(arg1);
}
}   // namespace ns_NiSwitchNode_dtor

// @f4 0x141ba81f0
namespace ns_NiSwitchNode_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x150];
    void* m150; // +0x150
    void* m158; // +0x158
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_NiMemoryDefines(void*, int);
void* NiNode_dtor(void*);

void* NiSwitchNode_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m150 = NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable;
    NiFree_NiMemoryDefines(apArg1->m158, apArg2);
    NiNode_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_NiSwitchNode_scalar_deleting_dtor

// @f4 0x141ba82a0
namespace ns_NiSwitchNode_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiSwitchNode_ms_RTTI;

class NiSwitchNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSwitchNode::GetRTTI() const
{
    return &NiSwitchNode_ms_RTTI;
}
}   // namespace ns_NiSwitchNode_GetRTTI

// @f4 0x141ba82b0
namespace ns_NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_GetSize {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

unsigned int NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_GetSize(UnkObject* self) {
    return self->unk12;
}
}   // namespace ns_NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_GetSize

// @f4 0x141ba82c0
namespace ns_NiSwitchNode_GetUpdateControllers {
// An object with packed flags at +0x140.  src: reasoned name
struct Flags {
    char unknown000[0x140];
    uint16_t bits;

    uint32_t NiSwitchNode_GetUpdateControllers() const;
};

// The 1-bit field at bit 1.
uint32_t Flags::NiSwitchNode_GetUpdateControllers() const
{
    return (bits >> 1) & 1;
}
}   // namespace ns_NiSwitchNode_GetUpdateControllers

// @f4 0x141ba82d0
namespace ns_NiSwitchNode_GetUpdateOnlyActiveChild {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskWordAt140By1(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[160]) & 0x1;
}
}   // namespace ns_NiSwitchNode_GetUpdateOnlyActiveChild

// @f4 0x141ba82e0
namespace ns_NiSwitchNode_IsSwitchNode {
class NiSwitchNode;

NiSwitchNode* NiSwitchNode_IsSwitchNode(NiSwitchNode* self)
{
    return self;
}
}   // namespace ns_NiSwitchNode_IsSwitchNode

// @f4 0x141ba82f0
namespace ns_NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_RemoveAt {
// src: PC_PDB_2019 0x141ba82f0
template <class T>
class NiTMallocInterface {
};

// src: PC_PDB_2019 0x141ba82f0
template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();
    T RemoveAt(unsigned int uiIndex);

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T, class TAlloc>
T NiTArray<T, TAlloc>::RemoveAt(unsigned int uiIndex)
{
    if (uiIndex >= m_usSize)
        return T(0);

    T element = m_pBase[uiIndex];
    m_pBase[uiIndex] = T(0);

    if (element != T(0))
        m_usESize--;

    if (uiIndex == (unsigned int)(unsigned short)(m_usSize - 1))
        m_usSize--;

    return element;
}

template unsigned int NiTArray<unsigned int, NiTMallocInterface<unsigned int> >::RemoveAt(unsigned int uiIndex);
}   // namespace ns_NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_RemoveAt

// @f4 0x141ba8340
namespace ns_NiTFlags_unsigned_short_NiSwitchNode_SetBit {
// src: REASONED sets or clears the bits selected by the caller.
void UpdateWordBitsAt0(uint16_t* fields, bool enabled, uint16_t mask) {
    if (enabled) {
        fields[0] |= mask;
    } else {
        fields[0] &= ~mask;
    }
}
}   // namespace ns_NiTFlags_unsigned_short_NiSwitchNode_SetBit

// @f4 0x141ba8360
namespace ns_NiSwitchNode_SetBit {
// src: REASONED sets or clears the bits selected by the caller.
void UpdateWordBitsAt140(uint16_t* fields, bool enabled, uint16_t mask) {
    if (enabled) {
        fields[160] |= mask;
    } else {
        fields[160] &= ~mask;
    }
}
}   // namespace ns_NiSwitchNode_SetBit

// @f4 0x141ba8380
namespace ns_NiSwitchNode_SetUpdateControllers {
// An object with 16-bit flags at +0x140.  src: reasoned name
struct Flags {
    char unknown000[0x140];
    uint16_t bits;

    void NiSwitchNode_SetUpdateControllers(bool on);
};

// Turns flag 0x2 on or off.
void Flags::NiSwitchNode_SetUpdateControllers(bool on)
{
    if (on)
        bits |= 0x2;
    else
        bits &= ~0x2;
}
}   // namespace ns_NiSwitchNode_SetUpdateControllers

// @f4 0x141ba83a0
namespace ns_NiSwitchNode_UpdateOnlyActiveChild {
// An object with 16-bit flags at +0x140.  src: reasoned name
struct Flags {
    char unknown000[0x140];
    uint16_t bits;

    void NiSwitchNode_UpdateOnlyActiveChild(bool on);
};

// Turns flag 0x1 on or off.
void Flags::NiSwitchNode_UpdateOnlyActiveChild(bool on)
{
    if (on)
        bits |= 0x1;
    else
        bits &= ~0x1;
}
}   // namespace ns_NiSwitchNode_UpdateOnlyActiveChild

// @f4 0x142aeedb0
namespace ns_init_NiSwitchNode_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSwitchNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSwitchNode type by name.  src: STRING "NiSwitchNode"
void init_NiSwitchNode_ms_RTTI()
{
    NiRTTI_ctor(&NiSwitchNode_ms_RTTI, "NiSwitchNode", &NiNode_ms_RTTI);
}
}   // namespace ns_init_NiSwitchNode_ms_RTTI
