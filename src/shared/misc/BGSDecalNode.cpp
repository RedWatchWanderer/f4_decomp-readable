// Functions of shared/misc/BGSDecalNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <immintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x14018a5d0
namespace ns_BGSDecalNode_CreateClone {
extern void* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
void BGSDecalManager_CreateDecalNode(void*, int, int);

void BGSDecalNode_CreateClone()
{
    BGSDecalManager_CreateDecalNode(BSTSingletonSDMBase_pinstanceS_BGSDecalManager, 0, 0);
}
}   // namespace ns_BGSDecalNode_CreateClone

// @f4 0x14018a5f0
namespace ns_BGSDecalNode_CopyMembers {
// Does nothing (an empty override or callback).
void BGSDecalNode_CopyMembers()
{
}
}   // namespace ns_BGSDecalNode_CopyMembers

// @f4 0x14018a8e0
namespace ns_BGSDecalNode_AttachChildEffect {
struct Obj
{
    void** m_pVt;
};

typedef void* (*VFunc)(Obj* self);

extern "C" void NiNode_AttachChild(void* a1, void* a2, bool a3);

void BGSDecalNode_AttachChildEffect(void* a1, Obj* a2, bool a3)
{
    NiNode_AttachChild(a1, ((VFunc)a2->m_pVt[0x2c])(a2), a3);
}
}   // namespace ns_BGSDecalNode_AttachChildEffect

// @f4 0x14018a920
namespace ns_BGSDecalNode_RemoveTempDecals {
void RemoveFromDecalsListsWithFunctor_RemoveTempDecalFunctor(uint64_t* object, uint64_t* source, uint64_t* output, uint8_t flag);

struct ObjectBlock
{
    uint8_t unknown000[0x140];
    uint64_t field140;
    uint8_t unknown148[0x10];
    uint64_t field158;
    uint8_t unknown160[0x10];
    uint8_t field170;
};

void BGSDecalNode_RemoveTempDecals(ObjectBlock* object, uint64_t value)
{
    uint64_t output = value;
    RemoveFromDecalsListsWithFunctor_RemoveTempDecalFunctor(&object->field140, &object->field158, &output, object->field170);
}
}   // namespace ns_BGSDecalNode_RemoveTempDecals

// @f4 0x14018a960
namespace ns_BGSDecalNode_RemoveFromDecalList {
void RemoveFromDecalsListsWithFunctor_RemoveDecalFunctor(uint64_t* object, uint64_t* source, uint64_t* output, uint8_t flag);

struct ObjectBlock
{
    uint8_t unknown000[0x140];
    uint64_t field140;
    uint8_t unknown148[0x10];
    uint64_t field158;
    uint8_t unknown160[0x10];
    uint8_t field170;
};

void BGSDecalNode_RemoveFromDecalList(ObjectBlock* object, uint64_t value)
{
    uint64_t output = value;
    RemoveFromDecalsListsWithFunctor_RemoveDecalFunctor(&object->field140, &object->field158, &output, object->field170);
}
}   // namespace ns_BGSDecalNode_RemoveFromDecalList

// @f4 0x14018a9a0
namespace ns_BGSDecalNode_DetachChildEffect {
struct Object;
struct BGSDecalNode;
struct BSTempEffect;
struct Object4;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    int m8;
    uint8_t padc[0xfc];
    __int64 m108;
};

struct BGSDecalNode
{
    uint8_t pad0[0x140];
    unsigned char m140;
    uint8_t pad141[0x17];
    unsigned char m158;
    uint8_t pad159[0x17];
    unsigned char m170;
};

struct BSTempEffect
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void* vf44();
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

void RemoveFromDecalsListsWithFunctor_RemoveDecalFunctor(void*, void*, void*, int);
void NiNode_DetachChild_NiPointer(void*, void*, void*);
Object* BSFadeNode_FindParentFadeNode(void*, void*);

void BGSDecalNode_DetachChildEffect(BGSDecalNode* apThis, BSTempEffect* apDecal)
{
    Object4* spobject;
    void* tmp2;
    spobject = 0;
    Object* result = BSFadeNode_FindParentFadeNode(apThis, apDecal);
    if (result != 0)
    {
        _InterlockedIncrement((long*)&result->m8);
        result->m108 &= -0x40000001;
    }
    int value2 = apThis->m170;
    tmp2 = apDecal;
    RemoveFromDecalsListsWithFunctor_RemoveDecalFunctor(&apThis->m140, &apThis->m158, &tmp2, value2);
    void* result3 = apDecal->vf44();
    NiNode_DetachChild_NiPointer(apThis, result3, &spobject);
    if (result != 0)
    {
        long count0 = _InterlockedDecrement((long*)&result->m8);
        if (count0 == 0)
        {
            result->vf1();
        }
    }
    Object4* value5 = spobject;
    if (value5 != 0)
    {
        if (_InterlockedDecrement((long*)&value5->m8) == 0)
        {
            value5->vf1();
        }
    }
}
}   // namespace ns_BGSDecalNode_DetachChildEffect

// @f4 0x14018aa50
namespace ns_BGSDecalNode_DetachChildEffect_NiPointer {
class Arg1;
struct Object;
class Result0;
struct Local8;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual unsigned __int64 V44();
};

struct Member140_Object
{
	char data[0x18];
};

struct Member158_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
	Member158_Object k158;
	unsigned char u170;
};

class Result0
{

public:
	virtual void V0();
	virtual unsigned __int64 V1();
	volatile long u8;
	char pad0c[0xfc];
	unsigned __int64 u108;
};

struct Local8
{
	Arg1* p0;
};

Result0* BSFadeNode_FindParentFadeNode();
void RemoveFromDecalsListsWithFunctor_RemoveDecalFunctor(void*, void*, void*, unsigned int);
unsigned __int64 NiNode_DetachChild_NiPointer(Object*, unsigned __int64, unsigned __int64);

void BGSDecalNode_DetachChildEffect_NiPointer(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Local8 kLocal8;
	Result0* r0 = BSFadeNode_FindParentFadeNode();
	if (r0)
	{
	_InterlockedIncrement(&r0->u8);
	r0->u108 = r0->u108 & 0xffffffffbfffffff;
	}
	unsigned char v0 = apThis->u170;
	kLocal8.p0 = apArg1;
	RemoveFromDecalsListsWithFunctor_RemoveDecalFunctor(&apThis->k140, &apThis->k158, &kLocal8, v0);
	unsigned __int64 r2 = apArg1->V44();
	unsigned __int64 r3 = NiNode_DetachChild_NiPointer(apThis, r2, auiArg2);
	unsigned __int64 v2;
	v2 = r3;
	if (r0)
	{
	unsigned __int64 v1;
	v1 = r3;
	if (!_InterlockedDecrement(&r0->u8))
	{
	unsigned __int64 r4 = r0->V1();
	v1 = r4;
	}
	v2 = v1;
	}
}
}   // namespace ns_BGSDecalNode_DetachChildEffect_NiPointer

// @f4 0x14018ab00
namespace ns_BGSDecalNode_OnVisible {
// rewrite: select (insights buffy-p48)

// src: PC_PDB_2019 0x14018ab00 (declaration types; members are read and written at byte offsets)

void NiAVObject_Cull(uint8_t*, uint8_t*);

void BGSDecalNode_OnVisible(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint32_t v1;
    uint32_t v2;
    uint64_t v3;
    uint64_t v4;
    uint8_t* v5;
    uint64_t v6;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    if ((*(uint32_t*)(self + 0xbc) != 0)) {
        v0 = (((*(uint32_t*)(self + 0x150) == 0)) ? (0) : ((*(uint64_t*)(self + 0x140) + ((uint64_t)(*(uint32_t*)(self + 0x150) + 0xffffffffu) * (uint64_t)8))));
        v1 = (((*(uint32_t*)(self + 0x150) == 0)) ? (0) : (*(uint32_t*)(self + 0x150)));
        if ((v1 != 0)) {
            v2 = v1;
            v3 = (*(uint64_t*)(self + 0x140) - (uint64_t)8);
        } else {
            v2 = 0;
            v3 = 0;
        }
        if ((v0 != v3)) {
            v4 = v0;
            v5 = a1;
            do {
                t0 = *(uint64_t*)((uint8_t*)(uint8_t*)v4);
                t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
                r2 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x160))(t0);
                if ((r2 != (uint64_t)0)) {
                    NiAVObject_Cull((uint8_t*)r2, a1);
                }
                v4 = (v4 - (uint64_t)8);
            } while ((v4 != v3));
            v6 = v4;
        } else {
            v6 = v0;
        }
    }
}
}   // namespace ns_BGSDecalNode_OnVisible

// @f4 0x14018aba0
namespace ns_BGSDecalNode_ProcessClone {
// Does nothing (an empty override or callback).
void BGSDecalNode_ProcessClone()
{
}
}   // namespace ns_BGSDecalNode_ProcessClone

// @f4 0x14018abb0
namespace ns_BGSDecalNode_AddDecal {
// A reference-counted engine object (refCount at +8); the third virtual returns its type descriptor.
class RefObject {
public:
    virtual ~RefObject();
    virtual void DeleteThis();
    virtual void* GetRTTI();

    long refCount;
};

// A heap array of pointers.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// A heap array of 32-bit values.
struct ValueArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct CounterBlock {
    char pad0[0x10];
    uint32_t count;
};

// The owner of the two parallel arrays.
struct ObjectList {
    char pad0[0x140];
    PointerArray objects;
    ValueArray stamps;
    bool countType;
};

extern char BSTempEffectGeometryDecal_ms_RTTI;
extern CounterBlock* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
extern uint32_t BGSDecalManager_iMaxSkinDecals_uValue_str;
extern uint32_t BSShaderManager_St_uiFrameCount;
void BGSDecalManager_FadeOldestSkinnedDecal();

void BGSDecalNode_AddDecal(ObjectList* list, RefObject* object)
{
    if (list->countType && object && object->GetRTTI() == &BSTempEffectGeometryDecal_ms_RTTI) {
        if (BSTSingletonSDMBase_pinstanceS_BGSDecalManager->count >= BGSDecalManager_iMaxSkinDecals_uValue_str) {
            BGSDecalManager_FadeOldestSkinnedDecal();
        }
        ++BSTSingletonSDMBase_pinstanceS_BGSDecalManager->count;
    }

    PointerArray* objects = &list->objects;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> objectFunctor(objects);
    uint32_t index = objects->AddUninitialized(objectFunctor, objects->capacity, 8);
    if (index != (uint32_t)-1) {
        RefObject** slot = (RefObject**)objects->data + index;
        if (slot) {
            *slot = object;
            if (object) {
                _InterlockedIncrement(&object->refCount);
            }
        }
    }

    uint32_t stamp = BSShaderManager_St_uiFrameCount;
    ValueArray* stamps = &list->stamps;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> stampFunctor(stamps);
    uint32_t stampIndex = stamps->AddUninitialized(stampFunctor, stamps->capacity, 4);
    uint32_t* stampSlot = (uint32_t*)stamps->data + stampIndex;
    if (stampSlot) {
        *stampSlot = stamp;
    }
}
}   // namespace ns_BGSDecalNode_AddDecal

// @f4 0x14018acc0
namespace ns_BGSDecalNode_GetOldestSkinnedDecalCreationFrameIndex {
struct NiRTTI
{
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

extern const NiRTTI BSTempEffectGeometryDecal_ms_RTTI;

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    uint8_t padding08[0xCA - 0x08];
    bool bInterfaceEffect;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

class NiNode
{
public:
    uint8_t padding00[0x140];
};

class BGSDecalNode : public NiNode
{
public:
    // src: PC_PDB_2019 0x14018acc0
    unsigned int GetOldestSkinnedDecalCreationFrameIndex(unsigned int& arCreationFrame);

    BSTArray<BSTempEffect*, BSTArrayHeapAllocator> DecalA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> DecalCreationFrameA;
    bool bSkinnedNode;
};

unsigned int BGSDecalNode::GetOldestSkinnedDecalCreationFrameIndex(unsigned int& arCreationFrame)
{
    unsigned int uiOldestIndex = 0;
    arCreationFrame = 0xFFFFFFFF;
    if (bSkinnedNode)
    {
        for (unsigned int i = 0; i < DecalA.size; ++i)
        {
            BSTempEffect* pDecal = DecalA[i];
            if (pDecal && pDecal->GetRTTI() == &BSTempEffectGeometryDecal_ms_RTTI && !pDecal->bInterfaceEffect)
            {
                if (DecalCreationFrameA[i] < arCreationFrame)
                {
                    arCreationFrame = DecalCreationFrameA[i];
                    uiOldestIndex = i;
                }
            }
        }
    }
    return uiOldestIndex;
}
}   // namespace ns_BGSDecalNode_GetOldestSkinnedDecalCreationFrameIndex

// @f4 0x14018ada0
namespace ns_BGSDecalNode_FadeSkinnedDecalAtIndex {
extern "C" void* BSTempEffectGeometryDecal_ms_RTTI;
extern "C" void BSTempEffectGeometryDecal_StartFading(void* self);

struct Cls {
    uint8_t unk00[0x140];
    void** array140;
    uint8_t unk148[8];
    uint32_t count150;
    uint8_t unk154[0x1c];
    uint8_t flag170;
};

extern "C" void BGSDecalNode_FadeSkinnedDecalAtIndex(Cls* self, uint32_t index)
{
    if (self->flag170 == 0) {
        return;
    }
    if (self->count150 <= index) {
        return;
    }
    void** slot = &self->array140[index];
    void* obj = *slot;
    if (obj == nullptr) {
        return;
    }
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void* (__fastcall *Fn)(void*);
    void* result = reinterpret_cast<Fn>(vtable[2])(obj);
    if (result != &BSTempEffectGeometryDecal_ms_RTTI) {
        return;
    }
    BSTempEffectGeometryDecal_StartFading(*slot);
}
}   // namespace ns_BGSDecalNode_FadeSkinnedDecalAtIndex

// @f4 0x14018ae10
namespace ns_RemoveFromDecalsListsWithFunctor_RemoveDecalFunctor {
class NiRTTI;

// Reference count at +0x08; slot 1 of the vtable frees the object, slot 2 returns its run-time type.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSTempEffect : public NiObject {};

extern const NiRTTI BSTempEffectGeometryDecal_ms_RTTI;   // BSTempEffectGeometryDecal::ms_RTTI

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

class BGSDecalManager : public BSTSingletonSDM<BGSDecalManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    uint32_t uiDecalsThisFrame;
    uint32_t uiSkinnedDecalsThisFrame;
    uint32_t uiDecalCount;
    uint32_t uiSkinnedDecalCount;
};

extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;   // BGSDecalManager::pinstanceS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) const { return GetData()[auiIndex]; }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = GetData() + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            pEntry->~T();
            ++pEntry;
        }
    }
public:
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        uint32_t uiAfter = size - auiIndex - auiCount;
        if (uiAfter < uiMoveCount)
            uiMoveCount = uiAfter;
        DestructItems(auiIndex, auiCount);
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

};

// Gamebryo's NiIsExactKindOf(BSTempEffectGeometryDecal, apObject) test.
inline bool IsExactGeometryDecal(const BSTempEffect* apObject)
{
    return apObject && apObject->GetRTTI() == &BSTempEffectGeometryDecal_ms_RTTI;
}

namespace BSContainer
{
    enum ForEachResult { Stop, Continue };
}

namespace
{
    struct RemoveDecalFunctor
    {
        BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& arEffect, bool& abRemove) const
        {
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            if (arEffect == pDecal)
            {
                eResult = BSContainer::Stop;
                abRemove = true;
            }
            else
                abRemove = false;
            return eResult;
        }

        BSTempEffect* pDecal;
    };
}

// src: PC_PDB_2019 0x14018ae10
template <class Functor>
void RemoveFromDecalsListsWithFunctor(BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>& arDecalList,
                                      BSTArray<uint32_t, BSTArrayHeapAllocator>& arDecalCreationFrameList,
                                      Functor& arFunctor, bool bSkinnedNode)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (int i = static_cast<int>(arDecalList.size) - 1; i >= 0 && eResult == BSContainer::Continue; --i)
    {
        bool bRemove = false;
        eResult = arFunctor(arDecalList[i], bRemove);
        if (bRemove)
        {
            if (bSkinnedNode && IsExactGeometryDecal(arDecalList[i]))
                --BSTSingletonSDMBase_pinstanceS_BGSDecalManager->uiSkinnedDecalCount;
            arDecalList.RemoveFast(i, 1);
            arDecalCreationFrameList.RemoveFast(i, 1);
        }
    }
}

template void RemoveFromDecalsListsWithFunctor<const RemoveDecalFunctor>(
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>& arDecalList,
    BSTArray<uint32_t, BSTArrayHeapAllocator>& arDecalCreationFrameList,
    const RemoveDecalFunctor& arFunctor, bool bSkinnedNode);
}   // namespace ns_RemoveFromDecalsListsWithFunctor_RemoveDecalFunctor

// @f4 0x14018af70
namespace ns_RemoveFromDecalsListsWithFunctor_RemoveTempDecalFunctor {
// The class names and the RTTI test are from the symbols; the field at +0x48 and the manager's counter at +0x10
// are reasoned names (guesses).
class NiRTTI;

// Reference count at +0x08; slot 1 of the vtable frees the object, slot 2 returns its run-time type.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&refCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long refCount;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class TESObjectCELL;

class BSTempEffect : public NiObject
{
    // Field names below are guesses (not used here).
public:
    float fLifetime;          // +0x10
    TESObjectCELL* pCell;     // +0x18
    float fAge;               // +0x20
    bool bInitialized;        // +0x24
    uint32_t uiEffectID;      // +0x28
};

class NiAVObject;
class NiNode;

class BSTempEffectGeometryDecal : public BSTempEffect
{
public:
    void DetachFromWorld();

    void* unk30;                // +0x30 unused placeholder
    void* unk38;                // +0x38 unused placeholder
    NiAVObject* pGeometry;      // +0x40 (guess: detached from pNode by DetachFromWorld)
    void* pTarget;              // +0x48 (guess: the object the decal was made for)
    void* unk50;                // +0x50 unused placeholder
    void* unk58;                // +0x58 unused placeholder
    NiNode* pNode;              // +0x60 (guess)
};

extern const NiRTTI BSTempEffectGeometryDecal_ms_RTTI;   // BSTempEffectGeometryDecal::ms_RTTI

// Only the count of skinned decals (+0x10) is changed here.
class BGSDecalManager
{
public:
    void* unk00;   // unused placeholder
    void* unk08;   // unused placeholder
    uint32_t uiSkinnedDecalCount;   // +0x10 (guess)
};

extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;   // BGSDecalManager::pinstanceS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) const { return GetData()[auiIndex]; }

    // Destroys the entries and fills their place with the ones from the end.
    void RemoveFast(uint32_t auiIndex, uint32_t auiNum = 1)
    {
        uint32_t uiCount = auiNum;
        uint32_t uiAfter = size - auiIndex - auiNum;
        if (uiAfter < uiCount)
            uiCount = uiAfter;
        for (uint32_t uiEntry = 0; uiEntry < auiNum; ++uiEntry)
            GetData()[auiIndex + uiEntry].~T();
        MoveItems(this->data, auiIndex, size - uiCount, uiCount, sizeof(T));
        size -= auiNum;
    }
};

// Gamebryo's NiIsExactKindOf(BSTempEffectGeometryDecal, apObject) test.
inline bool IsExactGeometryDecal(const BSTempEffect* apObject)
{
    return apObject && apObject->GetRTTI() == &BSTempEffectGeometryDecal_ms_RTTI;
}

namespace
{
    // Detaches every geometry decal, or only the ones made for the given target, and asks for its removal.
    struct RemoveTempDecalFunctor
    {
        bool operator()(NiPointer<BSTempEffect>& arspEffect) const
        {
            if (IsExactGeometryDecal(arspEffect))
            {
                BSTempEffectGeometryDecal* pDecal = static_cast<BSTempEffectGeometryDecal*>(static_cast<BSTempEffect*>(arspEffect));
                if (!pTarget || pTarget == pDecal->pTarget)
                {
                    pDecal->DetachFromWorld();
                    return true;
                }
            }
            return false;
        }

        void* pTarget;
    };
}

// src: PC_PDB_2019 0x14018af70
template <class Functor>
void RemoveFromDecalsListsWithFunctor(BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>& arDecalList,
                                      BSTArray<uint32_t, BSTArrayHeapAllocator>& arDecalCreationFrameList,
                                      Functor& arFunctor, bool bSkinnedNode)
{
    for (int i = static_cast<int>(arDecalList.size) - 1; i >= 0; --i)
    {
        if (arFunctor(arDecalList[i]))
        {
            if (bSkinnedNode && IsExactGeometryDecal(arDecalList[i]))
                --BSTSingletonSDMBase_pinstanceS_BGSDecalManager->uiSkinnedDecalCount;
            arDecalList.RemoveFast(i);
            arDecalCreationFrameList.RemoveFast(i);
        }
    }
}

template void RemoveFromDecalsListsWithFunctor<const RemoveTempDecalFunctor>(
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>& arDecalList,
    BSTArray<uint32_t, BSTArrayHeapAllocator>& arDecalCreationFrameList,
    const RemoveTempDecalFunctor& arFunctor, bool bSkinnedNode);
}   // namespace ns_RemoveFromDecalsListsWithFunctor_RemoveTempDecalFunctor

// @f4 0x14018b0d0
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Add_BSTempEffect {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Add_BSTempEffect(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Add_BSTempEffect

// @f4 0x14018b190
namespace ns_NiAVObject_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void NiAVObject_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_NiAVObject_operator_delete

// @f4 0x14018b230
namespace ns_RemoveTempDecalFunctor_operator_call {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual __int64 Unk_02();
};

extern unsigned char BSTempEffectGeometryDecal_ms_RTTI[];
void BSTempEffectGeometryDecal_DetachFromWorld(__int64);

int RemoveTempDecalFunctor_operator_call(__int64 obj, __int64 obj2, __int64 obj3)
{
    __int64 ptr;
    __int64 value;
    __int64 ptr2;
    unsigned int value2;
    ptr = *(__int64*)obj2;
    if (ptr != 0) {
        if (((VObject*)ptr)->Unk_02() == (__int64)BSTempEffectGeometryDecal_ms_RTTI) {
            value = *(__int64*)obj;
            ptr2 = *(__int64*)obj2;
            if (value != 0) {
                if (value != *(__int64*)((char*)ptr2 + 0x48)) {
                    value2 = 0;
                    goto done;
                }
            }
            value2 = 1;
            done:
            *(unsigned char*)obj3 = (unsigned char)value2;
            if ((unsigned char)value2 != 0) {
                BSTempEffectGeometryDecal_DetachFromWorld(ptr2);
            }
        }
    }
    return 1;
}
}   // namespace ns_RemoveTempDecalFunctor_operator_call

// @f4 0x14018b2a0
namespace ns_BGSDecalNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSDecalNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDecalNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSDecalNode_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSDecalNode_scalar_deleting_dtor

// @f4 0x14018b300
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_Add_BGSDecalNode {
// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(uint32_t&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t UintArray::Add(uint32_t&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint32_t));
    new (&static_cast<uint32_t*>(data)[index]) uint32_t(static_cast<uint32_t&&>(item));
    return index;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_Add_BGSDecalNode

// @f4 0x14018b370
namespace ns_BGSDecalNode_GetRTTI {
struct NiRTTI;
extern const NiRTTI BGSDecalNode_ms_RTTI;

class BGSDecalNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BGSDecalNode::GetRTTI() const
{
    return &BGSDecalNode_ms_RTTI;
}
}   // namespace ns_BGSDecalNode_GetRTTI

// @f4 0x14018b380
namespace ns_BSTempEffectGeometryDecal_IsFading {
// movzx eax, byte ptr [rcx + 0xca]. // src: reasoned name

unsigned char BSTempEffectGeometryDecal_IsFading(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xca);
}
}   // namespace ns_BSTempEffectGeometryDecal_IsFading

// @f4 0x14018b390
namespace ns_NiNode_IsNode_BGSDecalNode {
class BGSDecalNode;

BGSDecalNode* NiNode_IsNode_BGSDecalNode(BGSDecalNode* self)
{
    return self;
}
}   // namespace ns_NiNode_IsNode_BGSDecalNode

// @f4 0x14018b3a0
namespace ns_NiNode_IsNode_BGSDecalNode_2 {
class BGSDecalNode;

BGSDecalNode* NiNode_IsNode_BGSDecalNode_2(BGSDecalNode* self)
{
    return self;
}
}   // namespace ns_NiNode_IsNode_BGSDecalNode_2

// @f4 0x14018b3b0
namespace ns_NiAVObject_IsVisualObjectI {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    unsigned char padb8;
    unsigned char padb9;
    unsigned char padba;
    unsigned char padbb;
    unsigned int unkbc;
};

unsigned int NiAVObject_IsVisualObjectI(C* self)
{
    return self->unkbc;
}
}   // namespace ns_NiAVObject_IsVisualObjectI

// @f4 0x14018b3c0
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_MoveItems {
// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void UintArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(uint) */);
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_MoveItems

// @f4 0x14018b460
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_RemoveFast_BGSDecalNode {
// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_unsigned_int_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void UintArray::BSTArray_unsigned_int_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 4  /* sizeof(uint) */);
    size -= count;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_RemoveFast_BGSDecalNode

// @f4 0x1429ae0c0
namespace ns_init_BGSDecalNode_ms_RTTI {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BGSDecalNode_ms_RTTI;
extern uint8_t NiNode_ms_RTTI;
}

// src: string BGSDecalNode; registers this Gamebryo type.
void RegisterType_BGSDecalNode()
{
    NiRTTI_ctor(&BGSDecalNode_ms_RTTI, "BGSDecalNode", &NiNode_ms_RTTI);
}
}   // namespace ns_init_BGSDecalNode_ms_RTTI
