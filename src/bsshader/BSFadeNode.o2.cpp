// Functions of bsshader/BSFadeNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1427d2190
namespace ns_BSFadeNode_KillSDM {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern Object* BSFadeNode_spFadeAlpha;
extern Object2* BSFadeNode_spNullFadeNode;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSFadeNode_pFadeNodeAnimName;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void BSFadeNode_KillSDM()
{
    if (BSFadeNode_spFadeAlpha != 0)
    {
        Object* value = BSFadeNode_spFadeAlpha;
        BSFadeNode_spFadeAlpha = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    void* value7 = BSFadeNode_pFadeNodeAnimName;
    if (BSFadeNode_pFadeNodeAnimName != 0)
    {
        void* value3 = BSFadeNode_pFadeNodeAnimName;
        BSFixedString_dtor(BSFadeNode_pFadeNodeAnimName);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value3, 0);
        value7 = value3;
    }
    BSFadeNode_pFadeNodeAnimName = 0;
    if (BSFadeNode_spNullFadeNode != 0)
    {
        Object2* value8 = BSFadeNode_spNullFadeNode;
        BSFadeNode_spNullFadeNode = 0;
        if (_InterlockedDecrement((long*)&value8->m8) == 0)
        {
            value8->vf1();
        }
    }
}
}   // namespace ns_BSFadeNode_KillSDM

// @f4 0x1427d2240
namespace ns_BSFadeNode_SetupSettings {
extern float fMeshLODLevel1FadeDist_uValue_str, fMeshLODLevel2FadeDist_uValue_str, fInteriorMeshLODLevel1FadeDefault_uValue_str, fInteriorMeshLODLevel2FadeDefault_uValue_str;
extern float fMeshLODLevel1FadeTreeDefault_uValue_str, fMeshLODLevel2FadeTreeDefault_uValue_str, fMeshLODFadeScalar_uValue_str;
extern float fMeshLODFadeBoundDefault_uValue_str, fMeshLODFadePercentDefault_uValue_str, fMeshLODFadeTimeDefault_uValue_str;
extern float BSFadeNode_fMeshLODFadeTime, BSFadeNode_fMeshLODFadeBound, BSFadeNode_fMeshLODFadePercent;
extern float BSFadeNode_fMeshLODLevel1Fade[12], BSFadeNode_fMeshLODLevel2Fade[12], BSFadeNode_fInteriorMeshLODLevel1Fade[12], BSFadeNode_fInteriorMeshLODLevel2Fade[12];

// src: reasoned from mesh LOD display settings
void UpdateMeshLODFadeSettings()
{
    // Exterior levels use tree-specific distances for category four.
    BSFadeNode_fMeshLODLevel1Fade[0] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[1] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[2] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[3] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[4] = fMeshLODLevel1FadeTreeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[5] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[6] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[7] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[8] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[9] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[10] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[0] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[1] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[2] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[3] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[4] = fMeshLODLevel2FadeTreeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[5] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[6] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[7] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[8] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[9] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[10] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;

    // Interior level two inherits the exterior distance for category eight.
    BSFadeNode_fInteriorMeshLODLevel1Fade[0] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[1] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[2] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[3] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[4] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[5] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[6] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[7] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[8] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[9] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[10] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[11] = -1.0f;
    BSFadeNode_fInteriorMeshLODLevel2Fade[0] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[1] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[2] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[3] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[4] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[5] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[6] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[7] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[8] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[9] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[10] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;

    // A positive fade time is required.
    BSFadeNode_fMeshLODFadeTime = fMeshLODFadeTimeDefault_uValue_str;
    if (!(BSFadeNode_fMeshLODFadeTime > 0.0f))
        BSFadeNode_fMeshLODFadeTime = 0.001f;
    BSFadeNode_fMeshLODFadeBound = fMeshLODFadeBoundDefault_uValue_str;
    BSFadeNode_fMeshLODFadePercent = fMeshLODFadePercentDefault_uValue_str;
}
}   // namespace ns_BSFadeNode_SetupSettings

// @f4 0x1427d24d0
namespace ns_BSFadeNode_QMeshLODLevel1Fade {
extern bool BSShaderManager_St_bInterior;
extern float BSFadeNode_fInteriorMeshLODLevel1Fade[];
extern float BSFadeNode_fMeshLODLevel1Fade[];

// Slot index of the alternate table when the flag at 0x146721bc4 is set, otherwise of the main one.
float BSFadeNode_QMeshLODLevel1Fade(int32_t index)
{
    if (BSShaderManager_St_bInterior) {
        return BSFadeNode_fInteriorMeshLODLevel1Fade[index];
    }
    return BSFadeNode_fMeshLODLevel1Fade[index];
}
}   // namespace ns_BSFadeNode_QMeshLODLevel1Fade

// @f4 0x1427d2500
namespace ns_BSFadeNode_QMeshLODLevel2Fade {
extern bool BSShaderManager_St_bInterior;
extern float BSFadeNode_fInteriorMeshLODLevel2Fade[];
extern float BSFadeNode_fMeshLODLevel2Fade[];

// Slot index of the alternate table when the flag at 0x146721bc4 is set, otherwise of the main one.
float BSFadeNode_QMeshLODLevel2Fade(int32_t index)
{
    if (BSShaderManager_St_bInterior) {
        return BSFadeNode_fInteriorMeshLODLevel2Fade[index];
    }
    return BSFadeNode_fMeshLODLevel2Fade[index];
}
}   // namespace ns_BSFadeNode_QMeshLODLevel2Fade

// @f4 0x1427d2570
namespace ns_BSFadeNode_FindParentFadeNode {
class BSFadeNode;
class NiNode;
class NiSwitchNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
struct NiRTTI;
namespace BSStringPool { struct Entry; }

class BSFixedString { BSStringPool::Entry* entry; };
template <class T> class NiPointer { T* object; };
struct NiBound { NiPoint3 center; float radius; };
class NiPoint3A;
class NiMatrix3 {
public:
    static void TransformNormals(const NiMatrix3& matrix, unsigned int count, const NiPoint3A* source, NiPoint3A* destination);

    __m128 rows[3];
};
class NiTransform {
public:
    NiMatrix3 rotation;
    __m128 translationAndScale;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
};

class NiObjectNET : public NiObject {
    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extraData;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* GetParent() const { return parent; }
    bool IsFadeNode() const { return (flags >> 14) & 1; }
    BSFadeNode* GetFadeNode() { return IsFadeNode() ? AsFadeNode() : 0; }

private:
    NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiPointer<NiCollisionObject> collisionObject;
    uint64_t flags;
};

class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* object);
};

// src: PC_PDB_2019 0x1427d2570
BSFadeNode* BSFadeNode::FindParentFadeNode(NiAVObject* object)
{
    BSFadeNode* fadeNode = 0;
    while (object) {
        fadeNode = object->GetFadeNode();
        object = fadeNode ? 0 : object->GetParent();
    }
    return fadeNode;
}
}   // namespace ns_BSFadeNode_FindParentFadeNode

// @f4 0x1427d25f0
namespace ns_BSFadeNode_AtomicUpdateGeomArray {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

class BSFadeNode
{
public:
    bool AtomicUpdateGeomArray(bool abBreak);
protected:
    void ComputeGeomArray();
public:
    bool IsFlagSet() const { return (uiFlags >> 29) & 1; }

    char pad000[0x108];
    uint64_t uiFlags;                   // 0x108
    char pad110[0x138 - 0x110];
    volatile long lGeomArrayLock;       // 0x138
};

// src: PC_PDB_2019 0x1427d25f0
bool BSFadeNode::AtomicUpdateGeomArray(bool abBreak)
{
    bool bResult = false;
    if (IsFlagSet())
    {
        if (_InterlockedCompareExchange(&lGeomArrayLock, 1, 0) == 0)
        {
            ComputeGeomArray();
            _InterlockedDecrement(&lGeomArrayLock);
            bResult = true;
        }
        else
        {
            uint32_t spins = 0;
            while (_InterlockedCompareExchange(&lGeomArrayLock, 0, 0) == 1)
            {
                if (spins < 10000)
                {
                    ++spins;
                    Sleep(0);
                }
                else
                    Sleep(1);
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSFadeNode_AtomicUpdateGeomArray

// @f4 0x1427d26b0
namespace ns_BSFadeNode_UpdateGeomArray {
struct Entry;

struct EntryOwner
{
    uint8_t ownerState[0x108];
    uint64_t flags : 32;
    uint64_t extendedFlags : 32;
    uint8_t entryState[0x58];
    Entry* entries;
    uint64_t capacity;
    uint32_t count;
};

void BSFadeNode_ComputeGeomArray(EntryOwner* owner, uint32_t count);
void BSFadeNode_ClearGeomArray(EntryOwner* owner);
void BSFadeNode_MergeWorldBounds(EntryOwner* owner);

bool BSFadeNode_UpdateGeomArray(EntryOwner* owner, uint32_t count)
{
    if (count == owner->count && !(static_cast<uint8_t>(owner->flags >> 29) & 1))
        return false;

    if (count)
        BSFadeNode_ComputeGeomArray(owner, count);
    else
    {
        BSFadeNode_ClearGeomArray(owner);
        BSFadeNode_MergeWorldBounds(owner);
    }
    return true;
}
}   // namespace ns_BSFadeNode_UpdateGeomArray

// @f4 0x1427d2840
namespace ns_BSFadeNode_ComputeGeomArray {
struct Object2 {
    void* owner;
    void* array;
    uint32_t index;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
};

struct Element {
    uint8_t unk00[0x18];
    uint32_t flags;
};

struct Array {
    Element* data;
    uint8_t unk08[8];
    uint32_t count;
};

struct Object {
    uint8_t unk00[0x108];
    uint64_t flags;
    uint8_t unk110[0x58];
    Array array;
};

void BSFadeNode_ClearGeomArray(Object* object);
void DoBuildGeomArray_Recurse(Object2* iter, Object* object, uint32_t arg);
void BSFadeNode_MergeWorldBounds(Object* object);

void BSFadeNode_ComputeGeomArray(Object* object)
{
    BSFadeNode_ClearGeomArray(object);
    object->flags |= 0x4000;

    Object2 iter;
    iter.owner = object;
    iter.array = &object->array;
    iter.index = 0;
    iter.unk14 = 0;
    iter.unk15 = 0;
    iter.unk16 = 0;

    DoBuildGeomArray_Recurse(&iter, object, 0);

    if (iter.unk14 != 0)
    {
        Array* array = (Array*)iter.array;
        uint32_t index = array->count - 1;
        Element* element = (Element*)((uint8_t*)array->data + ((uint64_t)index << 5));
        element->flags |= 8;
    }

    object->flags &= 0xFFFFFFFFDFFFFFFF;
    BSFadeNode_MergeWorldBounds(object);
}
}   // namespace ns_BSFadeNode_ComputeGeomArray

// @f4 0x1427d28d0
namespace ns_BSFadeNode_ClearGeomArray {
// src: PC_PDB_2019 0x1427d28d0 (declaration types; members are read and written at byte offsets)

void BSFadeNode_ClearGeomArray(uint8_t* self)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    t0 = *(uint64_t*)(self + 0x168);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint32_t*)(self + 0x178) != 0)) {
            v0 = (t0 + (uint64_t)0x10);
            v1 = (uint64_t)*(uint32_t*)(self + 0x178);
            do {
                t1 = *(uint64_t*)((uint8_t*)(uint8_t*)v0);
                if ((t1 != (uint64_t)0)) {
                    r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
                    if ((r2 == 0)) {
                        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))(t1);
                    }
                }
                v0 = (v0 + (uint64_t)0x20);
                v1 = (v1 - (uint64_t)1);
            } while ((v1 != (uint64_t)0));
            v2 = v0;
        } else {
            v2 = t0;
        }
        *(uint16_t*)((uint8_t*)(self + 0x178) + 2) = (uint16_t)0x0; *(uint16_t*)(self + 0x178) = (uint16_t)0x0;
        return;
    } else {
        *(uint32_t*)(self + 0x178) = 0;
        return;
    }
}
}   // namespace ns_BSFadeNode_ClearGeomArray

// @f4 0x1427d2950
namespace ns_BSFadeNode_MergeWorldBounds {
// src: PC_PDB_2019 (NiBound: center and radius; Merge 0x141bc67a0), Gamebryo accessors
class NiBound
{
public:
    float GetRadius() const { return m_fRadius; }
    const NiPoint3& GetCenter() const { return m_kCenter; }
    // The center is copied member by member, as NiPoint3's operator= (kept copy 0x1400079e0) does; NiPoint3.h keeps
    // the trivial copy, which gives a different address base here.
    void SetCenterAndRadius(const NiPoint3& arCenter, float afRadius)
    {
        m_kCenter.x = arCenter.x;
        m_kCenter.y = arCenter.y;
        m_kCenter.z = arCenter.z;
        m_fRadius = afRadius;
    }
    void Merge(const NiBound* apBound);

    NiPoint3 m_kCenter;   // 0x00
    float m_fRadius;      // 0x0c
};

// src: PC_PDB_2019 (NiAVObject; only the world bound is read here)
class NiAVObject
{
public:
    void* unk00[22];       // 0x00-0xaf, not read here
    const NiBound& GetWorldBound() const { return kWorldBound; }

    NiBound kWorldBound;   // 0xb0
};

class NiNode : public NiAVObject
{
public:
    void* unkC0[16];       // 0xc0-0x13f, not read here
};

class BSGeometry : public NiAVObject
{
};

// A position in an array.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

class BSFadeNode : public NiNode
{
public:
    // src: PC_PDB_2019 (BSFadeNode::FlattenedGeometryData, 0x20)
    struct FlattenedGeometryData
    {
        NiBound kBound;            // 0x00
        BSGeometry* pGeometry;     // 0x10
        void* unk18;               // 0x18
    };

    void MergeWorldBounds();

    void* kLightData[5];                               // 0x140 BSShaderPropertyLightData, not read here
    BSTArray<FlattenedGeometryData> kGeomArray;        // 0x168
};

// src: PC_PDB_2019 0x1427d2950
void BSFadeNode::MergeWorldBounds()
{
    kWorldBound.m_fRadius = 0.0f;
    if (kGeomArray.size)
    {
        bool bMerged = false;
        for (BSTArray<FlattenedGeometryData>::iterator it = kGeomArray.begin(), itEnd = kGeomArray.end(); it != itEnd; ++it)
        {
            NiBound* pBound = &it->kBound;
            const NiBound& rWorldBound = it->pGeometry->GetWorldBound();
            const float fRadius = rWorldBound.GetRadius();
            pBound->SetCenterAndRadius(rWorldBound.GetCenter(), fRadius);
            if (fRadius > 0.0f)
            {
                if (bMerged)
                    kWorldBound.Merge(pBound);
                else
                {
                    bMerged = true;
                    kWorldBound.SetCenterAndRadius(pBound->GetCenter(), fRadius);
                }
            }
        }
    }
}
}   // namespace ns_BSFadeNode_MergeWorldBounds

// @f4 0x1427d2a50
namespace ns_RegisterBSFadeNode {
void NiNode_CreateObject();
void NiStream_RegisterLoader(const char*, void (*)());

void RegisterBSFadeNode()
{
    NiStream_RegisterLoader("BSFadeNode", NiNode_CreateObject);
}
}   // namespace ns_RegisterBSFadeNode

// @f4 0x1427d2a70
namespace ns_UnregisterBSFadeNode {
void NiStream_UnregisterLoader(const char*);

void UnregisterBSFadeNode()
{
    NiStream_UnregisterLoader("BSFadeNode");
}
}   // namespace ns_UnregisterBSFadeNode

// @f4 0x1427d2a90
namespace ns_CheckFlag {
bool CheckFlag_u_int_u_int(int a, int b) { return (a & b) != 0; }
}   // namespace ns_CheckFlag

// @f4 0x1427d2aa0
namespace ns_SetFlag {
// Sets or clears the mask bits in flags.
uint32_t SetFlag(uint32_t flags, uint32_t mask, bool set)
{
    if (set) {
        return flags | mask;
    }
    return ~mask & flags;
}
}   // namespace ns_SetFlag

// @f4 0x1427d2ac0
namespace ns_lambda_0eb890f7_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_0eb890f7_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_0eb890f7_ctor

// @f4 0x1427d2ad0
namespace ns_lambda_0eb890f7_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_23;

void BSResource_Streamer_RescheduleEntry_TES_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_0eb890f7_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_TES_2((char*)BSTSingletonSDMBase_pinstanceS_23 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_0eb890f7_operator_call

// @f4 0x1427d2b60
namespace ns_lambda_eec004f9_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_eec004f9_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_eec004f9_operator_call

// @f4 0x1427d2b80
namespace ns_lambda_eec004f9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_eec004f9_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_eec004f9_helper_func_cdecl

// @f4 0x1427d2c20
namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_ctor

// @f4 0x1427d2c40
namespace ns_BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_ctor {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_ctor(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_ctor

// @f4 0x1427d2c80
namespace ns_BSShaderPropertyLightData_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The lights that touch one shader property.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSShaderPropertyLightData {
public:
    BSShaderPropertyLightData();

    int32_t lightCount;
    uint32_t shadowLightCount;
    uint32_t flags;
    BSTArray lights;
};

// src: modding community (Buffout 4 PDB)
BSShaderPropertyLightData::BSShaderPropertyLightData() : lightCount(-1), shadowLightCount(0), flags(0)
{
}
}   // namespace ns_BSShaderPropertyLightData_ctor

// @f4 0x1427d2cc0
namespace ns_DoBuildGeomArray_ctor {
// src: reasoned name
struct Node {
    char unknown000[0x108];
    uint64_t flags;
};

// src: reasoned name
struct Entry {
    char unknown000[0x18];
    uint32_t flags;
    char unknown01c[4];
};

// src: reasoned name
struct EntryList {
    Entry* data;
    char unknown008[8];
    uint32_t count;
};

struct Builder;
void DoBuildGeomArray_Recurse(Builder* builder, Node* node, void* a);

// Walks a node while it is marked busy, flagging the last entry when asked.  src: reasoned name
struct Builder {
    Node* node;
    EntryList* entries;
    uint32_t depth;
    bool markLast;
    bool unknown015;
    bool unknown016;

    Builder(Node* node, EntryList* entries);
};

Builder::Builder(Node* node, EntryList* entries)
    : node(node), entries(entries), depth(0), markLast(false), unknown015(false), unknown016(false)
{
    node->flags |= 0x4000;
    DoBuildGeomArray_Recurse(this, node, 0);
    if (markLast) {
        EntryList* list = this->entries;
        Entry* last = list->data + (list->count - 1);
        last->flags |= 8;
    }
    node->flags &= ~0x20000000ull;
}
}   // namespace ns_DoBuildGeomArray_ctor

// @f4 0x1427d2db0
namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_dtor {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class BSFadeNode
{
public:
    // An element of the array; its fields are not identified yet.
    struct FlattenedGeometryData
    {
        uint64_t unk00;
        uint64_t unk08;
        NiPointer<NiRefObject> unk10;
        uint64_t unk18;
    };
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1427d2db0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_dtor

// @f4 0x1427d2e30
namespace ns_BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_dtor {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_dtor

// @f4 0x1427d2e90
namespace ns_BSShaderPropertyLightData_dtor {
struct Array {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
struct Object {
    char pad00[0x10];
    Array array;  // 10
};
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Frees the array's block, then runs the base and allocator destructors.
inline void DestroyArray(Array* array)
{
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Destroys the array at +0x10.
void BSShaderPropertyLightData_dtor(Object* object)
{
    DestroyArray(&object->array);
}
}   // namespace ns_BSShaderPropertyLightData_dtor

// @f4 0x1427d2f20
namespace ns_BSFadeNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSFadeNode_dtor(void*, int);

void* BSFadeNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFadeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_BSFadeNode_scalar_deleting_dtor

// @f4 0x1427d2f80
namespace ns_BSFadeNode_FlattenedGeometryData_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x10];
	NiRefObject* p10;
};


Object* BSFadeNode_FlattenedGeometryData_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p10 = apThis->p10)
	{
		if (_InterlockedDecrement(&p10->m_uiRefCount) == 0)
			p10->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSFadeNode_FlattenedGeometryData_scalar_deleting_dtor

// @f4 0x1427d2ff0
namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_Add {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_10;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Type3_10* p10;
	unsigned int u18;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Type3_10* p10;
	unsigned int u18;
	char pad1c[0x4];
};

struct Type3_10
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_Add(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x20);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->u4 = apArg1->u4;
	v2->u8 = apArg1->u8;
	v2->uc = apArg1->uc;
	v2->uc = apArg1->uc;
	v2->p10 = apArg1->p10;
	Type3_10* v3 = (Type3_10*)apArg1->p10;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p10 = v3;
	v2->u18 = apArg1->u18;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_Add
