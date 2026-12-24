// Functions of gamebryo/corelibs/nimain/BSFlattenedBoneTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint4.h"
#include "NiTransform.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "NiPointer_NiTexture.h"
#include "BSScrapArray.h"
#include <stddef.h>
#include <stdint.h>
#include <type_traits>
#include <windows.h>
#include <new>

// @f4 0x141ba13a0
namespace ns_BSFlattenedBoneTree_GetBoneByTransform {
struct RefCounted
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount;
};

struct Guard
{
    RefCounted* object;
    int32_t state;
};

struct DeferredContext
{
    void** valueSlot;
    Guard* guard;
};

void BSVisit_TraverseScenegraphAVObjects_lambda_697500f7(void* manager, DeferredContext* context);

struct Manager
{
    bool BSFlattenedBoneTree_GetBoneByTransform(void* value, Guard* guard);
};

bool Manager::BSFlattenedBoneTree_GetBoneByTransform(void* value, Guard* guard)
{
    void* manager = this;
    RefCounted* object = guard->object;
    if (object != nullptr)
    {
        guard->object = nullptr;
        long count0 = _InterlockedDecrement(&object->refCount);
        if (count0 == 0)
            object->unk08();
    }

    guard->state = -1;

    DeferredContext deferred;
    deferred.guard = guard;
    deferred.valueSlot = &value;

    BSVisit_TraverseScenegraphAVObjects_lambda_697500f7(manager, &deferred);

    return guard->object != nullptr;
}
}   // namespace ns_BSFlattenedBoneTree_GetBoneByTransform

// @f4 0x141ba1420
namespace ns_BSFlattenedBoneTree_GetBoneByName {
// src: PC_PDB_2019 (NiRefObject, reduced)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long count0 = _InterlockedDecrement(&m_uiRefCount);
        if (count0 == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    NiPointer& operator=(T* pObject)
    {
        T* old = m_pObject;
        if (old != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class BSFixedString;

// src: PC_PDB_2019 (NiAVObject, reduced)
class NiAVObject : public NiRefObject
{
public:
    char pad_10[0x108 - 0x10];
    unsigned __int64 m_uFlags;

    bool IsFlattened() const { return (m_uFlags >> 50) & 1; }
};

// src: PC_PDB_2019
class BSFlattenedBoneRef
{
public:
    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

// src: PC_PDB_2019
class BSFlattenedBoneTree : public NiAVObject
{
public:
    struct FlattenedBone
    {
        char pad_00[0x88];
        NiAVObject* pExternalObject;
        char pad_90[0x98 - 0x90];
        bool bExternal;
        char pad_99[0xa0 - 0x99];
    };

    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arOutRef);

    char pad_110[0x140 - 0x110];
    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;
};

// src: PC_PDB_2019 (the lambda of GetBoneByName, as a functor)
struct GetBoneByNameVisitor
{
    const BSFixedString& rName;
    BSFlattenedBoneRef& rOutRef;
    BSFlattenedBoneTree*& rpBoneTree;

    GetBoneByNameVisitor(const BSFixedString& arName, BSFlattenedBoneRef& arOutRef, BSFlattenedBoneTree*& arpBoneTree)
        : rName(arName), rOutRef(arOutRef), rpBoneTree(arpBoneTree) {}
    GetBoneByNameVisitor(const GetBoneByNameVisitor& arOther)
        : rName(arOther.rName), rOutRef(arOther.rOutRef), rpBoneTree(arOther.rpBoneTree) {}
};

extern "C" int BSVisit_TraverseScenegraphAVObjects_lambda_0a73bcf7(NiAVObject* apObject, GetBoneByNameVisitor aFunctor);

// src: PC_PDB_2019 0x141ba1420
bool BSFlattenedBoneTree::GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arOutRef)
{
    arOutRef.spBaseObj = 0;
    arOutRef.iBone = -1;
    BSFlattenedBoneTree* pboneTree = 0;
    BSVisit_TraverseScenegraphAVObjects_lambda_0a73bcf7(apRoot, GetBoneByNameVisitor(arName, arOutRef, pboneTree));
    if (pboneTree && !arOutRef.spBaseObj && pboneTree->IsFlattened()) {
        for (int i = 0; !arOutRef.spBaseObj && i < pboneTree->iBoneCount; ++i) {
            FlattenedBone& bone = pboneTree->pBoneA[i];
            if (bone.bExternal)
                GetBoneByName(bone.pExternalObject, arName, arOutRef);
        }
    }
    return arOutRef.spBaseObj != 0;
}
}   // namespace ns_BSFlattenedBoneTree_GetBoneByName

// @f4 0x141ba1510
namespace ns_BSFlattenedBoneTree_RemoveAVObjectFromScenegraph {
struct Arg1;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
};

unsigned __int64 BSFlattenedBoneTree_Find_2(unsigned __int64, unsigned int);
unsigned int BSFlattenedBoneTree_GetBoneIndex(unsigned __int64, void*);
void BSFlattenedBoneTree_RemoveBone(unsigned __int64, unsigned int);
void NiAVObject_DetachFromScenegraph(Arg1*);

unsigned char BSFlattenedBoneTree_RemoveAVObjectFromScenegraph(unsigned __int64 auiArg0, Arg1* apArg1)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	unsigned __int64 r0 = BSFlattenedBoneTree_Find_2(auiArg0, 1);
	if (r0)
	{
	unsigned int r1 = BSFlattenedBoneTree_GetBoneIndex(r0, &apArg1->k10);
	if ((int)((unsigned int)r1) < 0)
	{
	return 0;
	}
	BSFlattenedBoneTree_RemoveBone(r0, (unsigned int)r1);
	return 1;
	}
	NiAVObject_DetachFromScenegraph(apArg1);
	return 0;
	}
	}
	return 0;
}
}   // namespace ns_BSFlattenedBoneTree_RemoveAVObjectFromScenegraph

// @f4 0x141ba1590
namespace ns_BSFlattenedBoneTree_RemoveBone {
class NiNode;

// Stand-in for NiAVObject (PC_PDB_2019 size 0x120): the scene graph object, NiObjectNET's name and the transforms.
class NiAVObject : public NiRefObject
{
public:
    void DetachFromScenegraph();   // 0x141ba4720

    BSFixedString m_kName;                 // 0x10
    void* m_spControllers;                 // 0x18
    void* m_ppkExtra;                      // 0x20
    NiNode* m_pkParent;                    // 0x28
    NiTransform m_kLocal;                  // 0x30
    NiTransform m_kWorld;                  // 0x70
    NiPoint4 m_kWorldBound;                // 0xb0
    NiTransform m_kPreviousWorld;          // 0xc0
    void* m_spCollisionObject;             // 0x100
    uint64_t m_uFlags;                     // 0x108
    void* m_pUserData;                     // 0x110
    float m_fFadeAmount;                   // 0x118
    uint8_t m_eMultType;                   // 0x11c
    uint8_t m_ucMeshLODFadingLevel;        // 0x11d
    uint8_t m_ucCurrentMeshLODLevel;       // 0x11e
    uint8_t m_ucPreviousMeshLODLevel;      // 0x11f
};

// Stand-in for NiNode's child array (NiTObjectArray<NiPointer<NiAVObject>>, 0x18 bytes with its own vftable).
class NiAVObjectChildArray
{
public:
    virtual ~NiAVObjectChildArray();
    NiAVObject** m_pBase;                  // +0x08
    uint16_t m_usMaxSize;                  // +0x10
    uint16_t m_usSize;                     // +0x12
    uint16_t m_usESize;                    // +0x14
    uint16_t m_usGrowBy;                   // +0x16
};

// Stand-in for NiNode (PC_PDB_2019 size 0x140).
class NiNode : public NiAVObject
{
public:
    NiAVObjectChildArray m_kChildren;      // 0x120
    uint32_t DirtyState;                   // 0x138
    float fMeshLODFadeAmount;              // 0x13c
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& a_crc, uint64_t a_data, unsigned int a_seed);   // 0x141b10830
}

struct ScatterTableEntry;

// Stand-in for BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ...>>: the bookkeeping of the bone
// name map and the removal's `this` (0x141ba29f0 takes the entry array, the hash, the key and, by reference, a
// pointer to the int that receives the removed value). The names of the bookkeeping fields are reasoned from that
// function: the bucket count masks the hash, the sentinel ends every chain.
struct ScatterTableKernel
{
    uint32_t unk00;                                  // 0x00
    uint32_t m_uiBucketCount;                        // 0x04
    uint32_t m_uiFreeCount;                          // 0x08
    uint32_t unk0C;                                  // 0x0c
    ScatterTableEntry* m_pkSentinel;        // 0x10
    void* unk18;                                     // 0x18
    ScatterTableEntry* m_pkEntries;         // 0x20

    bool Remove(const BSFixedString& a_key, unsigned int* a_value);
    // Q14: the form that takes the caller's own pointer to the out value (the loop below sets it once, before it runs).
    bool Remove(const BSFixedString& a_key, unsigned int* a_value, unsigned int** a_functor);
};

// Stand-in for BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> (0x30 bytes): the bone name map.
struct ScatterTable
{
    virtual ~ScatterTable();

    ScatterTableKernel m_kernel;            // 0x08
};

bool BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_int(
    ScatterTableKernel* kernel,
    ScatterTableEntry* entries,
    unsigned int hash,
    const BSFixedString* key,
    unsigned int** functor);

inline bool ScatterTableKernel::Remove(const BSFixedString& a_key, unsigned int* a_value)
{
    // Q14: the key's string pointer is read before the out value is set: this order is what the game's code keeps.
    uint64_t data = reinterpret_cast<uint64_t>(a_key.pData);
    unsigned int crc;
    *a_value = 0xFFFFFFFF;
    BSCRC32::GenerateCRC(crc, data, 0);
    unsigned int* functor = a_value;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_int(this, m_pkEntries, crc, &a_key, &functor);
}

inline bool ScatterTableKernel::Remove(const BSFixedString& a_key, unsigned int* a_value, unsigned int** a_functor)
{
    // Q14: as above, the key's string pointer is read first.
    uint64_t data = reinterpret_cast<uint64_t>(a_key.pData);
    unsigned int crc;
    *a_value = 0xFFFFFFFF;
    BSCRC32::GenerateCRC(crc, data, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_int(this, m_pkEntries, crc, &a_key, a_functor);
}

class BSFlattenedBoneTree : public NiNode
{
public:
    struct FlattenedBone
    {
        NiTransform m_kLocal;               // 0x00
        NiTransform m_kWorld;               // 0x40
        int16_t sParentIndex;               // 0x80 (negative: no parent)
        int16_t sFirstChild;                // 0x82 (negative: no child)
        uint16_t usChildCount;              // 0x84
        int16_t sNextSibling;               // 0x86 (negative: last sibling)
        NiAVObject* m_spObject;             // 0x88
        BSFixedString m_kName;              // 0x90
        uint8_t ucPad98;                    // 0x98

        void Clear();   // 0x141ba2380
    };

    int iBoneCount;                         // 0x140
    int iExpandedBoneCount;                 // 0x144
    FlattenedBone* pBoneA;                  // 0x148
    ScatterTable BoneMap;          // 0x150

    void RemoveBone(unsigned int aBoneIndex);
};

// src: PC_PDB_2019 0x141ba1590
// Takes one bone out of the tree: unlinks it from its parent, then removes each of its children (scene graph
// object, name map entry) and clears it, and does the same with the bone itself.
void BSFlattenedBoneTree::RemoveBone(unsigned int aBoneIndex)
{
    FlattenedBone& bone = pBoneA[aBoneIndex];

    // Unlink the bone from its parent.
    if (bone.sParentIndex >= 0) {
        FlattenedBone& parent = pBoneA[bone.sParentIndex];
        if (parent.sFirstChild == aBoneIndex) {
            parent.sFirstChild = bone.sNextSibling;
        } else {
            for (unsigned int i = 0; i < parent.usChildCount; ++i) {
                FlattenedBone& firstChild = pBoneA[parent.sFirstChild];
                if (firstChild.sNextSibling == aBoneIndex) {
                    firstChild.sNextSibling = bone.sNextSibling;
                    break;
                }
            }
        }
        --parent.usChildCount;
    }

    // Remove the children. Q14: a guarded do-while with the pointer to the map's out value set up once, before
    // the loop: this is the shape the game's code has (the pointer's store sits in the loop preheader).
    unsigned int i = 0;
    unsigned int index;                    // the value the map hands back; not used
    int16_t child = bone.sFirstChild;
    if (i < bone.usChildCount) {
        unsigned int* pIndex = &index;
        do {
            FlattenedBone& childBone = pBoneA[child];
            child = childBone.sNextSibling;
            if (childBone.m_spObject) {
                childBone.m_spObject->DetachFromScenegraph();
            }
            BoneMap.m_kernel.Remove(childBone.m_kName, &index, &pIndex);
            childBone.Clear();
        } while (++i < bone.usChildCount);
    }

    // Remove the bone itself.
    if (bone.m_spObject) {
        bone.m_spObject->DetachFromScenegraph();
    }

    BoneMap.m_kernel.Remove(bone.m_kName, &index);
    bone.Clear();
}
}   // namespace ns_BSFlattenedBoneTree_RemoveBone

// @f4 0x141ba1790
namespace ns_BSFlattenedBoneTree_dtor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct NiRefObject {
    virtual ~NiRefObject() throw();
    virtual void DeleteThis();
    volatile long refCount;
};

struct BoneRef_BSFlattenedBoneTree_dtor
{
    ~BoneRef_BSFlattenedBoneTree_dtor() throw()
    {
        NiRefObject* n = node;
        if (n && AtomicDecrement(&n->refCount) == 0)
            n->DeleteThis();
    }
    NiRefObject* node;
};

struct BoneEntry
{
    ~BoneEntry() throw() {}
    char pad[0x88];
    BoneRef_BSFlattenedBoneTree_dtor node;     // 0x88
    BSFixedString name;             // 0x90
    char tail[0x08];
};

struct BSAVObjectBase_NiNode_dtor
{
    virtual ~BSAVObjectBase_NiNode_dtor() throw();
    char reserved[0x138];
};

struct BoneArrayMember_BSTScatterTableBase_dtor_BSFixedString_int
{
    ~BoneArrayMember_BSTScatterTableBase_dtor_BSFixedString_int() throw();
    char reserved[8];
};

// src: RTTI
class BSFlattenedBoneTree : public BSAVObjectBase_NiNode_dtor
{
public:
    virtual ~BSFlattenedBoneTree() throw();

    uint32_t boneCount;                 // 0x140
    uint32_t pad144;
    BoneEntry* bones;         // 0x148
    char pad150[8];
    BoneArrayMember_BSTScatterTableBase_dtor_BSFixedString_int member;   // 0x158
};

BSFlattenedBoneTree::~BSFlattenedBoneTree() throw()
{
    uint32_t count = boneCount;
    if (count)
    {
        if (bones)
        {
            BoneEntry* e = bones;
            for (uint32_t n = count; n != 0; --n, ++e)
                e->~BoneEntry();
            BoneEntry* array = bones;
            if (array)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(array, true);
            }
        }
    }
}
}   // namespace ns_BSFlattenedBoneTree_dtor

// @f4 0x141ba1860
namespace ns_BSFlattenedBoneTree_GetBoneIndex {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 aullData, unsigned int auiSeed);
}

struct BoneMapEntry {
    BSFixedString Key;
    int Value;
    BoneMapEntry* pNext;
};

class BoneMapTable {
public:
    uint32_t uiUnk00;
    uint32_t uiUnk04;
    uint32_t uiUnk08;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    BoneMapEntry* pTerminator;
    uint64_t ullUnk20;
    BoneMapEntry* pTable;

    unsigned int CalcHash(const BSFixedString& arKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiHash;
    }

    const BoneMapEntry* FindEntryInChain(const BoneMapEntry* apEntry, const BSFixedString& arKey) const {
        const BoneMapEntry* pResult = 0;
        if (apEntry != 0 && apEntry->pNext != 0) {
            do {
                if (apEntry->Key.pData == arKey.pData) {
                    pResult = apEntry;
                    break;
                }
                apEntry = apEntry->pNext;
            } while (apEntry != 0 && apEntry != pTerminator);
        }
        return pResult;
    }

    bool GetAt(const BSFixedString& arKey, int& arValue) const {
        unsigned int uiHash = CalcHash(arKey);
        const BoneMapEntry* pFound = 0;
        if (pTable != 0) {
            pFound = FindEntryInChain(&pTable[uiHash & (uiSize - 1)], arKey);
        }
        bool bFound = (pFound != 0);
        if (bFound) {
            arValue = pFound->Value;
        }
        return bFound;
    }
};

class NiNode {
public:
    uint64_t ullNodeData[40];
};

class BSFlattenedBoneTree : public NiNode {
public:
    struct FlattenedBone;

    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;
    BoneMapTable BoneMap;

    // src: PC_PDB_2019 0x141ba1860
    int GetBoneIndex(BSFixedString const& arBoneName) const;
};

// src: PC_PDB_2019 0x141ba1860
int BSFlattenedBoneTree::GetBoneIndex(BSFixedString const& arBoneName) const {
    int iResult = -1;
    int iIndex;
    if (BoneMap.GetAt(arBoneName, iIndex)) {
        if (iIndex >= 0 && iIndex < iBoneCount) {
            iResult = iIndex;
        }
    }
    return iResult;
}
}   // namespace ns_BSFlattenedBoneTree_GetBoneIndex

// @f4 0x141ba1bc0
namespace ns_BSFlattenedBoneTree_GetOrCreateBoneNode_BSFixedString {
extern "C" int BSFlattenedBoneTree_GetBoneIndex(void* self);
extern "C" void* BSFlattenedBoneTree_GetOrCreateBoneNode_int(void* self, uint32_t index, void* out);

extern "C" void* BSFlattenedBoneTree_GetOrCreateBoneNode_BSFixedString(void* self, void* out, void* out2)
{
    int index = BSFlattenedBoneTree_GetBoneIndex(self);
    if (index >= 0) {
        return BSFlattenedBoneTree_GetOrCreateBoneNode_int(self, static_cast<uint32_t>(index), out2);
    }
    return nullptr;
}
}   // namespace ns_BSFlattenedBoneTree_GetOrCreateBoneNode_BSFixedString

// @f4 0x141ba1c10
namespace ns_BSFlattenedBoneTree_GetBoneNode_int {
class NiNode {};

struct FlattenedBone
{
	char pad00[0x88];
	NiNode* object;
	char pad90[0x10];
};

class BSFlattenedBoneTree : public NiNode
{
	char pad0[0x148];
	FlattenedBone* pBoneA; // src: PDB 1.10.155

public:
	NiNode* GetBoneNode(int aiBone) const; // src: PC_PDB_2019 0x141ba1c10
};

NiNode* BSFlattenedBoneTree::GetBoneNode(int aiBone) const
{
	NiNode* pkNode = nullptr;
	BSFlattenedBoneTree* pkResult = const_cast<BSFlattenedBoneTree*>(this);
	if (aiBone < 0)
		return pkResult;
	FlattenedBone* bone = pkResult->pBoneA + aiBone;
	if (bone->object != nullptr)
		pkNode = bone->object;
	return pkNode;
}
}   // namespace ns_BSFlattenedBoneTree_GetBoneNode_int

// @f4 0x141ba1c50
namespace ns_BSFlattenedBoneTree_GetBoneNode_BSFixedString {
struct Slot
{
    char pad00[0x88];
    void* object;               // 0x88
    char pad90[0xa0 - 0x90];
};

class Owner
{
public:
    void* BSFlattenedBoneTree_GetBoneNode_BSFixedString();
    int BSFlattenedBoneTree_GetBoneIndex();

    char pad00[0x148];
    Slot* slots;      // 0x148
};

void* Owner::BSFlattenedBoneTree_GetBoneNode_BSFixedString()
{
    void* result = 0;
    int index = BSFlattenedBoneTree_GetBoneIndex();
    if (index >= 0)
    {
        Slot* slot = (Slot*)((char*)slots + (int64_t)index * sizeof(Slot));
        if (slot->object)
            result = slot->object;
    }
    return result;
}
}   // namespace ns_BSFlattenedBoneTree_GetBoneNode_BSFixedString

// @f4 0x141ba1d10
namespace ns_BSFlattenedBoneTree_UpdateDownwardPass {
void NiNode_UpdateDownwardPass(void*, void*, int);
void BSFlattenedBoneTree_UpdateBoneArray(void*);
void BSFlattenedBoneTree_AttachDeferredNodes(void*, void*, int);

void BSFlattenedBoneTree_UpdateDownwardPass(void* apArg1, void* apArg2, int apArg3)
{
    BSFlattenedBoneTree_AttachDeferredNodes(apArg1, apArg2, apArg3);
    NiNode_UpdateDownwardPass(apArg1, apArg2, apArg3);
    BSFlattenedBoneTree_UpdateBoneArray(apArg1);
}
}   // namespace ns_BSFlattenedBoneTree_UpdateDownwardPass

// @f4 0x141ba1d60
namespace ns_BSFlattenedBoneTree_UpdateSelectedDownwardPass {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

void BSFlattenedBoneTree_AttachDeferredNodes();
void NiNode_UpdateSelectedDownwardPass(unsigned __int64, Arg1*, unsigned int);
void BSFlattenedBoneTree_UpdateBoneArray(unsigned __int64);

void BSFlattenedBoneTree_UpdateSelectedDownwardPass(unsigned __int64 auiArg0, Arg1* apArg1, unsigned int auiArg2)
{
	if (!((unsigned char)(apArg1->u10 >> 1) & 1))
	{
	BSFlattenedBoneTree_AttachDeferredNodes();
	}
	NiNode_UpdateSelectedDownwardPass(auiArg0, apArg1, (unsigned int)auiArg2);
	BSFlattenedBoneTree_UpdateBoneArray(auiArg0);
}
}   // namespace ns_BSFlattenedBoneTree_UpdateSelectedDownwardPass

// @f4 0x141ba1dc0
namespace ns_BSFlattenedBoneTree_UpdateRigidDownwardPass {
void NiNode_UpdateRigidDownwardPass(void*, void*, int);
void BSFlattenedBoneTree_UpdateBoneArray(void*);
void BSFlattenedBoneTree_AttachDeferredNodes(void*, void*, int);

void BSFlattenedBoneTree_UpdateRigidDownwardPass(void* apArg1, void* apArg2, int apArg3)
{
    BSFlattenedBoneTree_AttachDeferredNodes(apArg1, apArg2, apArg3);
    NiNode_UpdateRigidDownwardPass(apArg1, apArg2, apArg3);
    BSFlattenedBoneTree_UpdateBoneArray(apArg1);
}
}   // namespace ns_BSFlattenedBoneTree_UpdateRigidDownwardPass

// @f4 0x141ba1e10
namespace ns_BSFlattenedBoneTree_UpdateTransformAndBounds {
void NiNode_UpdateTransformAndBounds(void*, void*);
void BSFlattenedBoneTree_AttachDeferredNodes(void*, void*);

void BSFlattenedBoneTree_UpdateTransformAndBounds(void* apArg1, void* apArg2)
{
    BSFlattenedBoneTree_AttachDeferredNodes(apArg1, apArg2);
    NiNode_UpdateTransformAndBounds(apArg1, apArg2);
}
}   // namespace ns_BSFlattenedBoneTree_UpdateTransformAndBounds

// @f4 0x141ba1e40
namespace ns_BSFlattenedBoneTree_GetObjectByName {
// Shared headers

// Forward declarations
class NiRefObject;
class NiObjectNET;
class NiAVObject;
class NiNode;
class BSFixedString;
class FlattenedBone;

// BSFixedString: a string reference (8 bytes)
class BSFixedString {
public:
    void* pData; // BSStringPool::Entry*
};

// NiRefObject: the base of the Ni hierarchy
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
};

// NiObject: empty extension of NiRefObject
// NiObjectNET: adds name and controllers
class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    void* m_spControllers; // NiPointer<NiTimeController>
    void* pExtra;          // NiExtraDataContainer*
};

// NiAVObject: adds transforms and bounds
class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    // Other fields not used in this function
};

// NiNode: adds children list
class NiNode : public NiAVObject {
public:
    virtual ~NiNode();
    virtual NiAVObject* GetObjectByName(const BSFixedString& arName);
};

// FlattenedBone: a bone entry (not used in this function)
class FlattenedBone {
};

// BSFlattenedBoneTree: the bone tree
class BSFlattenedBoneTree : public NiNode {
public:
    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;
    // BSTHashMap<BSFixedString,int,BSTDefaultScatterTable> BoneMap;

    int GetBoneIndex(const BSFixedString& name) const;
    NiNode* GetOrCreateBoneNode(int index, bool& bdefer);
    virtual NiAVObject* GetObjectByName(const BSFixedString& arName);
};

// src: PC_PDB_2019 0x141ba1e40
NiAVObject* BSFlattenedBoneTree::GetObjectByName(const BSFixedString& arName)
{
    bool bdefer = true;
    NiNode* result = nullptr;
    int index = GetBoneIndex(arName);
    if (index >= 0)
        result = GetOrCreateBoneNode(index, bdefer);
    NiNode* final_result = result;
    if (result == nullptr)
        final_result = (NiNode*)NiNode::GetObjectByName(arName);
    return final_result;
}
}   // namespace ns_BSFlattenedBoneTree_GetObjectByName

// @f4 0x141ba1eb0
namespace ns_BSFlattenedBoneTree_Find {
// Searches a scene graph, down to the given depth, for a flattened bone tree.

class NiNode;

// Run-time type information of a scene graph class.  src: modding community (class name)
class NiRTTI {
public:
    const char* name;
    const NiRTTI* baseRTTI;
};

// Base of the scene graph objects.  src: PC_PDB_2019 (class name)
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void Unk_01();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

// src: PC_PDB_2019 (class name)
class NiNode : public NiAVObject {
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    NiAVObject** children;
    uint16_t childCapacity;
    uint16_t childSize;
    uint16_t childEffectiveSize;
    uint16_t childGrowBy;
};

// The run-time type information of BSFlattenedBoneTree.  src: reasoned name
extern NiRTTI BSFlattenedBoneTree_ms_RTTI;

// src: PC_PDB_2019 (class name)
class BSFlattenedBoneTree : public NiNode {
public:
    // src: PC_PDB_2019 0x141ba1eb0
    static const BSFlattenedBoneTree* Find(const NiAVObject* object, int depth);
    // src: PC_PDB_2019 0x141ba1f70
    static BSFlattenedBoneTree* Find(NiAVObject* object, int depth);
};

// src: PC_PDB_2019 0x141ba1eb0
const BSFlattenedBoneTree* BSFlattenedBoneTree::Find(const NiAVObject* object, int depth)
{
    const BSFlattenedBoneTree* found = 0;
    if (object) {
        if (object->GetRTTI() == &BSFlattenedBoneTree_ms_RTTI) {
            found = static_cast<const BSFlattenedBoneTree*>(object);
        } else if (depth > 0) {
            const NiNode* node = object->IsNode();
            if (node) {
                uint32_t i = 0;
                do {
                    if (i >= node->childSize) {
                        break;
                    }
                    found = Find(node->children[i++], depth - 1);
                } while (!found);
            }
        }
    }
    return found;
}
}   // namespace ns_BSFlattenedBoneTree_Find

// @f4 0x141ba1f70
namespace ns_BSFlattenedBoneTree_Find_2 {
class NiRTTI;
class NiNode;

class NiAVObject
{
public:
    virtual void V00();
    virtual void V01();
    virtual const NiRTTI* GetRTTI() const;
    virtual void V03();
    virtual NiNode* GetAsNiNode();
};

class NiNode : public NiAVObject
{
public:
    unsigned char pad008[0x120];
    NiAVObject** m_pkChildren;
    unsigned short usMaxSize;
    unsigned short usSize;
};

extern const NiRTTI BSFlattenedBoneTree_ms_RTTI;

class BSFlattenedBoneTree : public NiNode
{
public:
    static BSFlattenedBoneTree* Find(NiAVObject* apRoot, int aDepth);
};

// src: PC_PDB_2019 0x141ba1f70
BSFlattenedBoneTree* BSFlattenedBoneTree::Find(NiAVObject* apRoot, int aDepth)
{
    BSFlattenedBoneTree* result = nullptr;
    if (apRoot != nullptr) {
        if (apRoot->GetRTTI() == &BSFlattenedBoneTree_ms_RTTI)
            result = (BSFlattenedBoneTree*)apRoot;
        else if (aDepth > 0) {
            NiNode* node = apRoot->GetAsNiNode();
            if (node != nullptr) {
                unsigned int index = 0;
                while (result == nullptr && index < node->usSize) {
                    NiAVObject* child = node->m_pkChildren[index];
                    result = Find(child, aDepth - 1);
                    ++index;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSFlattenedBoneTree_Find_2

// @f4 0x141ba2030
namespace ns_BSFlattenedBoneTree_ctor {
extern int BSTScatterTableKernel_deadbeef_BSFixedString_int;

// Stand-in for the NiNode base (no header in include/ yet). Only the virtual table pointer and the
// base size are modelled.
class NiNode {
public:
    NiNode(unsigned int flags);
    virtual ~NiNode();
    unsigned char unk08[0x138];
};

// Non-polymorphic second base laid out right after NiNode; its constructor runs before the
// derived vtable pointer is written.
struct BSFlattenedBoneTreeData {
    BSFlattenedBoneTreeData() : unk140(0), unk148(0) {}
    uint64_t unk140;
    uint64_t unk148;
};

// src: RTTI (class name); layout from the constructor's stores.
class BSFlattenedBoneTree : public NiNode, public BSFlattenedBoneTreeData {
public:
    BSFlattenedBoneTree(unsigned int flags) : NiNode(flags) {
        unk15c = 0;
        unk160 = 0;
        unk164 = 0;
        unk168 = &BSTScatterTableKernel_deadbeef_BSFixedString_int;
        unk178 = 0;
    }
    virtual const void* GetRTTI() const;

    unsigned char unk150[0x0c];
    uint32_t unk15c;
    uint32_t unk160;
    uint32_t unk164;
    void* unk168;
    unsigned char unk170[0x08];
    uint64_t unk178;
};


BSFlattenedBoneTree* BSFlattenedBoneTree_ctor(BSFlattenedBoneTree* self, unsigned int flags) {
    self->BSFlattenedBoneTree::BSFlattenedBoneTree(flags);
    return self;
}
}   // namespace ns_BSFlattenedBoneTree_ctor

// @f4 0x141ba2090
namespace ns_BSFlattenedBoneTree_UpdateBoneArray {
class __declspec(align(16)) NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &src) {
    Set(src.x, src.y, src.z, src.w);
    return *this;
  }
  void Set(float fX, float fY, float fZ, float fW) {
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
  }
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiTransform operator*(const NiTransform &arxform) const;
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiAVObject {
public:
  virtual ~NiAVObject();
  char pad8[0x68];
  NiTransform m_kWorld;
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};
class NiNode : public NiAVObject {};
class BSFlattenedBoneTree : public NiNode {
public:
  struct FlattenedBone {
    NiTransform Local, World;
    short iParent, iFirstChild;
    unsigned short uiChildCount;
    short iNextSibling;
    NiPointer<NiNode> spGBNode;
    BSFixedString Name;
    bool bDeferredAttach;
  };
  char padNode[0x140 - 0xb0];
  int iBoneCount;
  int iExpandedBoneCount;
  FlattenedBone *pBoneA;

protected:
  void UpdateBoneArray();
};

// src: PC_PDB_2019 0x141ba2090
void BSFlattenedBoneTree::UpdateBoneArray() {
  unsigned int uiCount = iBoneCount;
  for (unsigned int i = 0; i < uiCount; ++i) {
    FlattenedBone &rBone = pBoneA[i];
    if (!rBone.spGBNode) {
      const NiTransform &rParent =
          rBone.iParent >= 0 ? pBoneA[rBone.iParent].World : m_kWorld;
      rBone.World = rParent * rBone.Local;
    } else {
      rBone.World = rBone.spGBNode->m_kWorld;
    }
  }
}
}   // namespace ns_BSFlattenedBoneTree_UpdateBoneArray

// @f4 0x141ba2270
namespace ns_BSFlattenedBoneTree_AttachDeferredNodes {
class Target {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0a();
    virtual void Unk_0b();
    virtual void Unk_0c();
    virtual void Unk_0d();
    virtual void Unk_0e();
    virtual void Unk_0f();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1a();
    virtual void Unk_1b();
    virtual void Unk_1c();
    virtual void Unk_1d();
    virtual void Unk_1e();
    virtual void Unk_1f();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2a();
    virtual void Unk_2b();
    virtual void Unk_2c();
    virtual void Unk_2d();
    virtual void Unk_2e();
    virtual void Unk_2f();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Apply(void* data, bool flag);
};

struct Entry {
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    int16_t id80;
    uint16_t unk82;
    uint32_t unk84;
    void* data88;
    uint64_t unk90;
    uint8_t pending98;
    uint8_t unk99;
    uint16_t unk9a;
    uint32_t unk9c;
};

struct Owner {
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100;
    uint64_t flags108;
    uint64_t unk110, unk118, unk120, unk128;
    uint64_t unk130, unk138;
    int32_t entryCount;
    uint32_t unk144;
    Entry* entries;
};

Target* BSFlattenedBoneTree_GetOrCreateBoneNode_int(Owner* owner, int id, uint8_t* flag);

void BSFlattenedBoneTree_AttachDeferredNodes(Owner* owner)
{
    if ((uint8_t)(owner->flags108 >> 50) & 1) {
        uint8_t flag = 0;
        for (int i = 0; i < owner->entryCount; i++) {
            Entry* entry = &owner->entries[i];
            if (entry->pending98) {
                Target* target = BSFlattenedBoneTree_GetOrCreateBoneNode_int(owner, entry->id80, &flag);
                if (target && entry->data88)
                    target->Apply(entry->data88, true);
                entry->pending98 = 0;
            }
        }
        owner->flags108 &= ~(1ULL << 50);
    }
}
}   // namespace ns_BSFlattenedBoneTree_AttachDeferredNodes

// @f4 0x141ba2340
namespace ns_BSFlattenedBoneTree_FlattenedBone_dtor {
extern "C" void BSFixedString_dtor(void* self);

struct BSFlattenedBoneTree_FlattenedBone_dtor_Struct {
    uint64_t unk00[17];
    void* unk88;
    uint64_t unk90[2];
};

extern "C" void BSFlattenedBoneTree_FlattenedBone_dtor(BSFlattenedBoneTree_FlattenedBone_dtor_Struct* self)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x90);
    void* ref = self->unk88;
    if (ref != nullptr) {
        long* count = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8);
        if (_InterlockedDecrement(count) == 0) {
            void** vtable = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(void*)>(vtable[1])(ref);
        }
    }
}
}   // namespace ns_BSFlattenedBoneTree_FlattenedBone_dtor

// @f4 0x141ba2650
namespace ns_BSFlattenedBoneTree_lambda_697500f7_operator_call {
extern unsigned char BSFlattenedBoneTree_ms_RTTI[];

namespace BSVisit
{
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}

struct NiAVObject
{
    void** vtable;
    long refCount;
};

struct BSFlattenedBoneRef
{
    NiAVObject* spBaseObj;
    int32_t iBone;
};

struct GetBoneByTransformLambda
{
    uint64_t* pBoneTransform;
    BSFlattenedBoneRef* pResult;
};

typedef void* (*GetTypeFunction)(NiAVObject*);
typedef void (*ReleaseFunction)(NiAVObject*);

static void ReleaseReference(NiAVObject* pObject)
{
    long n = _InterlockedDecrement(&pObject->refCount);
    if (n == 0)
    {
        ((ReleaseFunction*)pObject->vtable)[1](pObject);
    }
}

BSVisit::BSVisitControl BSFlattenedBoneTree_lambda_697500f7_operator_call(
    GetBoneByTransformLambda* apThis,
    NiAVObject* apObject)
{
    if (apObject != 0)
    {
        if ((uint8_t*)apObject + 0x70 == (uint8_t*)*apThis->pBoneTransform)
        {
            BSFlattenedBoneRef* pResult = apThis->pResult;
            NiAVObject* pOldObject = pResult->spBaseObj;
            if (pOldObject != apObject)
            {
                _InterlockedIncrement(&apObject->refCount);
                pResult->spBaseObj = apObject;
                if (pOldObject != 0)
                {
                    ReleaseReference(pOldObject);
                }
            }
            return BSVisit::Stop;
        }

        void* type = ((GetTypeFunction*)apObject->vtable)[2](apObject);
        if (type == (void*)BSFlattenedBoneTree_ms_RTTI)
        {
            int32_t boneCount = *(int32_t*)(((uint8_t*)((uint8_t*)apObject)) + 0x140);
            auto t1 = apThis->pBoneTransform;
            uint64_t value = *t1;

            if (value >= ((uint64_t)(*(uint64_t*)(((uint8_t*)((uint8_t*)apObject)) + 0x148))) &&
                value < ((uint64_t)(*(uint64_t*)(((uint8_t*)((uint8_t*)apObject)) + 0x148))) + (int64_t)boneCount * 0xa0)
            {
                uint64_t index = (value - ((uint64_t)(*(uint64_t*)(((uint8_t*)((uint8_t*)apObject)) + 0x148)))) / 0xa0;
                if (value == ((uint64_t)(*(uint64_t*)(((uint8_t*)((uint8_t*)apObject)) + 0x148))) + index * 0xa0 + 0x40)
                {
                    int32_t iBone = (int32_t)index;
                    if (0 <= iBone)
                    {
                        if (((uint64_t)(*(uint64_t*)(((uint8_t*)((uint8_t*)apObject)) + 0x148))) + 0x40 + (int64_t)iBone * 0xa0 == value)
                        {
                            NiAVObject* pBoneObject =
                                *(NiAVObject**)(((uint64_t)(*(uint64_t*)(((uint8_t*)((uint8_t*)apObject)) + 0x148))) + (int64_t)iBone * 0xa0 + 0x88);
                            if (0 != pBoneObject)
                            {
                                BSFlattenedBoneRef* pResult = apThis->pResult;
                                NiAVObject* pOldObject = pResult->spBaseObj;
                                if (pOldObject != pBoneObject)
                                {
                                    _InterlockedIncrement(&pBoneObject->refCount);
                                    pResult->spBaseObj = pBoneObject;
                                    if (pOldObject != 0)
                                    {
                                        ReleaseReference(pOldObject);
                                    }
                                }
                            }
                            else
                            {
                                BSFlattenedBoneRef* pResult = apThis->pResult;
                                NiAVObject* pOldObject = pResult->spBaseObj;
                                if (pOldObject != apObject)
                                {
                                    _InterlockedIncrement(&apObject->refCount);
                                    pResult->spBaseObj = apObject;
                                    if (pOldObject != 0)
                                    {
                                        ReleaseReference(pOldObject);
                                    }
                                }
                                apThis->pResult->iBone = iBone;
                            }
                        }
                        return BSVisit::Stop;
                    }
                }
                return BSVisit::Continue;
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSFlattenedBoneTree_lambda_697500f7_operator_call

// @f4 0x141ba2810
namespace ns_BSFlattenedBoneTree_lambda_0a73bcf7_operator_call {
class NiRTTI;
extern const NiRTTI BSFlattenedBoneTree_ms_RTTI;

class NiAVObject : public NiRefObject {
  public:
    virtual const NiRTTI *GetRTTI() const;
    BSFixedString m_kName;
};

template <> class NiPointer<NiAVObject> {
  public:
    NiAVObject *m_pObject;
    void operator=(NiAVObject *object) {
        NiAVObject *previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
    }
};

class NiNode : public NiAVObject {};
template <> class NiPointer<NiNode> {
  public:
    NiNode *m_pObject;
};

class BSFlattenedBoneTree : public NiNode {
  public:
    struct FlattenedBone {
        NiTransform Local, World;
        short iParent, iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
    };
    char nodeState[0x128];
    int iBoneCount, iExpandedBoneCount;
    FlattenedBone *pBoneA;
    int GetBoneIndex(const BSFixedString &) const;
};

struct BoneHandle {
    NiPointer<NiAVObject> object;
    int boneIndex;
};

struct FindBoneVisitor {
    const BSFixedString &name;
    BoneHandle &result;
    BSFlattenedBoneTree *&tree;
    int operator()(NiAVObject *apObject) const;
};

// The callback receives the requested name, the output handle and the current tree through captures.
// src: PC_PDB_2019 0x141ba2810
int FindBoneVisitor::operator()(NiAVObject *apObject) const {
    int found = 0;
    if (apObject) {
        if (apObject->m_kName.pData == name.pData) {
            result.object = apObject;
            result.boneIndex = -1;
            found = 1;
        } else if (apObject->GetRTTI() == &BSFlattenedBoneTree_ms_RTTI) {
            tree = static_cast<BSFlattenedBoneTree *>(apObject);
            int index = tree->GetBoneIndex(name);
            if (index >= 0) {
                const BSFlattenedBoneTree::FlattenedBone &bone = tree->pBoneA[index];
                if (bone.spGBNode.m_pObject) {
                    result.object = bone.spGBNode.m_pObject;
                    result.boneIndex = -1;
                } else {
                    result.object = tree;
                    result.boneIndex = index;
                }
                found = 1;
            }
        }
    }
    return found;
}
}   // namespace ns_BSFlattenedBoneTree_lambda_0a73bcf7_operator_call

// @f4 0x141ba2960
namespace ns_BSFlattenedBoneTree_lambda_d2f6edba_operator_call {
class BSFixedString
{
public:
    const char* data;
};

struct ScatterTableEntry;
struct ScatterTable;

bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries,
                                   unsigned int hash, const BSFixedString* key, unsigned int** extract);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* name, uint32_t seed);
void NiAVObject_DetachFromScenegraph(void* node);
void BSFlattenedBoneTree_FlattenedBone_Clear(void* obj);

struct Item
{
    uint8_t pad00[0x88];
    void* node;                     // 0x88
    BSFixedString name;             // 0x90
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;                      // 0x04
    uint32_t free;                          // 0x08
    uint32_t pad0c;
    void* sentinel;                         // 0x10
    void* pad18;
    ScatterTableEntry* entries;    // 0x20

    bool Remove(const BSFixedString& key, unsigned int* out)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
        unsigned int* extract = out;
        return ScatterTable_Remove(this, entries, hash, &key, &extract);
    }
};

struct Manager
{
    uint8_t pad00[0x158];
    ScatterTable table;            // 0x158
};

struct Owner
{
    Manager* manager;

    void BSFlattenedBoneTree_lambda_d2f6edba_operator_call(Item* item, void* unused);
};

void Owner::BSFlattenedBoneTree_lambda_d2f6edba_operator_call(Item* item, void* unused)
{
    if (item->node)
        NiAVObject_DetachFromScenegraph(item->node);
    unsigned int index = 0xffffffff;
    manager->table.Remove(item->name, &index);
    BSFlattenedBoneTree_FlattenedBone_Clear(item);
}
}   // namespace ns_BSFlattenedBoneTree_lambda_d2f6edba_operator_call

// @f4 0x141ba29f0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_int {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry
{
    BSFixedString key;
    uint32_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const BSFixedString* key, uint32_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_int

// @f4 0x141ba2af0
namespace ns_BSTHashMapBase_CopyTo_int {
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,int,BSTDefaultScatterTable<BSFixedString,int> > >::CopyTo<...>
// src: PC_PDB_2019 0x141ba2af0
class BSFixedString
{
public:
    ~BSFixedString();
    void* pData;
};

struct Entry
{
    BSFixedString key;
    int value;
    Entry* pNext;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_int(const BSFixedString& arKey, const int& arValue); // BSTScatterTableKernel<...>::NoOpFunctor

struct HashMap;
struct LocalCopyKV
{
    HashMap& rTarget;
};

struct ScatterTable
{
    unsigned int uiPad08;
    unsigned int uiCapacity;   // +0x0c
    unsigned int uiFree;       // +0x10
    unsigned int uiGood;       // +0x14
    void* pSentinel;           // +0x18
    void* pAllocator;          // +0x20
    Entry* pEntries; // +0x28

    void BSTScatterTableBase_ForEachImpl_int_BSTDefaultScatterTable(const LocalCopyKV& arFunctor) const; // ForEachImpl<CopyKV>
    __forceinline void Clear()
    {
        Entry* pEntry = pEntries;
        if (pEntry)
        {
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_int(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                    pEntry->key.~BSFixedString();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }
};

struct HashMap
{
    void* pTraits;
    ScatterTable kTable;

    void BSTHashMapBase_CopyTo_int(HashMap& arRhs) const;
};

void HashMap::BSTHashMapBase_CopyTo_int(HashMap& arRhs) const
{
    if (this != &arRhs)
    {
        arRhs.kTable.Clear();
        LocalCopyKV functor = { arRhs };
        kTable.BSTScatterTableBase_ForEachImpl_int_BSTDefaultScatterTable(functor);
    }
}
}   // namespace ns_BSTHashMapBase_CopyTo_int

// @f4 0x141ba2ba0
namespace ns_BSTScatterTableBase_ForEachImpl_int_BSTDefaultScatterTable {
struct HashKey {
    uint32_t value;
};

struct HashEntry {
    uint64_t key;
    uint64_t value;
    uint64_t link;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    HashEntry* entries;
};

struct VisitState {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

struct VisitOwner {
    uint64_t field_00;
    VisitState state;
};

void BSCRC32_GenerateCRC_uint64(HashKey* hash, uint64_t key, uint32_t flags);
bool BSTScatterTableKernel_SetAt_BSFixedString_int_NoOpPreviousValueFunctor(VisitState* state, void* context, uint32_t hash, HashEntry* entry, uint64_t* value, void* out);
void BSTScatterTableBase_Rehash_BSFixedString_int(VisitState* state);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end) {
    return current < end && current->link == 0;
}

static inline void VisitEntry(VisitState* state, HashEntry* current, uint64_t* value) {
    HashKey hash;
    BSCRC32_GenerateCRC_uint64(&hash, current->key, 0);
    uint32_t hashValue = hash.value;
    uint8_t discarded;
    if (!BSTScatterTableKernel_SetAt_BSFixedString_int_NoOpPreviousValueFunctor(state, state->field_20, hashValue, current, value, &discarded)) {
        do {
            BSTScatterTableBase_Rehash_BSFixedString_int(state);
        } while (!BSTScatterTableKernel_SetAt_BSFixedString_int_NoOpPreviousValueFunctor(state, state->field_20, hashValue, current, value, &discarded));
    }
}

// Walks the occupied entries of a table, visiting each one.
void BSTScatterTableBase_ForEachImpl_int_BSTDefaultScatterTable(HashTable* table, VisitOwner** ownerRef) {
    HashEntry* last = 0;
    HashEntry* current = 0;
    HashEntry* end = 0;
    if (table->entries != 0) {
        current = table->entries;
        end = table->entries + table->capacity;
        while (IsEmpty(current, end)) {
            ++current;
        }
    }
    if (table->entries != 0) {
        last = table->entries + table->capacity;
    }
    while (current != last) {
        VisitEntry(&(*ownerRef)->state, current, &current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_int_BSTDefaultScatterTable

// @f4 0x141ba2cc0
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_0a73bcf7 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int BSFlattenedBoneTree_lambda_0a73bcf7_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_0a73bcf7(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = BSFlattenedBoneTree_lambda_0a73bcf7_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_0a73bcf7(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_0a73bcf7

// @f4 0x141ba2d90
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_697500f7 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int BSFlattenedBoneTree_lambda_697500f7_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_697500f7(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = BSFlattenedBoneTree_lambda_697500f7_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_697500f7(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_697500f7

// @f4 0x141ba2e60
namespace ns_BSScrapArray_ChildBoneAccum_ctor {
// BSScrapArray_ChildBoneAccum_ctor: initialises an empty scrap-heap array and reserves room for a_count
// 24-byte elements.

void BSTArrayBase_ctor(BSTArrayBase* a_base);
void BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count,
                   uint32_t a_itemSize);

struct ScrapEntryArray
{
    ScrapEntryArray* BSScrapArray_ChildBoneAccum_ctor(uint32_t a_count);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

ScrapEntryArray* ScrapEntryArray::BSScrapArray_ChildBoneAccum_ctor(uint32_t a_count)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 0x18);
    return this;
}
}   // namespace ns_BSScrapArray_ChildBoneAccum_ctor

// @f4 0x141ba2ed0
namespace ns_BSTArray_ChildBoneAccum_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::ChildBoneAccum, BSScrapArrayAllocator>
class Anonymous_namespace_ChildBoneAccumScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_ChildBoneAccumScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_ChildBoneAccumScrapBSTArray* Anonymous_namespace_ChildBoneAccumScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 24  /* sizeof(`anonymous_namespace'::ChildBoneAccum) */);
    return this;
}
}   // namespace ns_BSTArray_ChildBoneAccum_BSScrapArrayAllocator_ctor

// @f4 0x141ba2f80
namespace ns_BSFlattenedBoneTree_FlattenedBone_ctor {
void BSFixedString_ctor(void*);

void* BSFlattenedBoneTree_FlattenedBone_ctor(void* apArg1)
{
    uint8_t* pThis = (uint8_t*)apArg1;
    pThis += 0x3c;
    *(float*)pThis = 1.0f;
    pThis -= 0x3c;
    *(uintptr_t*)(pThis + 0x88) = 0;
    *(float*)(pThis + 0x7c) = 1.0f;
    pThis += 0x90;
    BSFixedString_ctor(pThis);
    return apArg1;
}
}   // namespace ns_BSFlattenedBoneTree_FlattenedBone_ctor

// @f4 0x141ba2fc0
namespace ns_BSScrapArray_ChildBoneAccum_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_ChildBoneAccum_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_ChildBoneAccum_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_ChildBoneAccum_dtor

// @f4 0x141ba2ff0
namespace ns_BSTArray_ChildBoneAccum_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_ChildBoneAccum_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_ChildBoneAccum_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_ChildBoneAccum_BSScrapArrayAllocator_dtor

// @f4 0x141ba3040
namespace ns_BSFlattenedBoneTree_FlattenedBone_operator_assign {
// One bone of a flattened skeleton: local and world transforms, the tree links, the scene graph node and the
// bone name. Copying it copies every member in order.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int uiNewRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

class NiNode : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& ptr)
    {
        return operator=(ptr.m_pObject);
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& src);

    const char* pString;
};

class NiPoint4
{
public:
    // Assignment goes through the by-value setter: the game copies the first component through a general
    // register and the other three through SSE registers, which is how this forwarding compiles.
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class BSFlattenedBoneTree
{
public:
    struct FlattenedBone
    {
        FlattenedBone& operator=(const FlattenedBone& src);

        NiTransform Local;
        NiTransform World;
        short iParent;
        short iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
    };
};

// src: PC_PDB_2019 0x141ba3040
BSFlattenedBoneTree::FlattenedBone& BSFlattenedBoneTree::FlattenedBone::operator=(const FlattenedBone& src)
{
    Local = src.Local;
    World = src.World;
    iParent = src.iParent;
    iFirstChild = src.iFirstChild;
    uiChildCount = src.uiChildCount;
    iNextSibling = src.iNextSibling;
    spGBNode = src.spGBNode;
    Name = src.Name;
    bDeferredAttach = src.bDeferredAttach;
    return *this;
}
}   // namespace ns_BSFlattenedBoneTree_FlattenedBone_operator_assign

// @f4 0x141ba3200
namespace ns_BSTHashMapBase_CopyKV_operator_call_int {
void BSTScatterTableBase_SetAtImpl_BSFixedString_int_BSTScatterTableHeapAllocator(void*);

int BSTHashMapBase_CopyKV_operator_call_int(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_BSFixedString_int_BSTScatterTableHeapAllocator(v1);
    return 1;
}
}   // namespace ns_BSTHashMapBase_CopyKV_operator_call_int

// @f4 0x141ba3230
namespace ns_BSFlattenedBoneTree_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSFlattenedBoneTree_dtor(void*, int);

void* BSFlattenedBoneTree_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFlattenedBoneTree_dtor(apArg1, apArg2);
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
}   // namespace ns_BSFlattenedBoneTree_scalar_deleting_dtor

// @f4 0x141ba3290
namespace ns_BSFlattenedBoneTree_FlattenedBone_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x88];
    Object2* m88; // +0x88
    unsigned char m90; // +0x90
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);

void* BSFlattenedBoneTree_FlattenedBone_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m90, apArg2);
    if (apArg1->m88 != 0)
    {
        Object2* value2 = apArg1->m88;
        if (_InterlockedDecrement((long*)&apArg1->m88->m8) == 0)
        {
            value2->vf1();
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSFlattenedBoneTree_FlattenedBone_scalar_deleting_dtor

// @f4 0x141ba3310
namespace ns_BSTArray_ChildBoneAccum_BSScrapArrayAllocator_Add {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_ChildBoneAccum_BSScrapArrayAllocator_Add();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_ChildBoneAccum_BSScrapArrayAllocator_Add()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace ns_BSTArray_ChildBoneAccum_BSScrapArrayAllocator_Add

// @f4 0x141ba3370
namespace ns_BSTArray_ChildBoneAccum_BSScrapArrayAllocator_AddUninitialized {
struct Anonymous_namespace_ChildBoneAccum;  // `anonymous_namespace'::ChildBoneAccum
class ScrapHeap;

// BSTArray<`anonymous_namespace'::ChildBoneAccum, BSScrapArrayAllocator>
struct Anonymous_namespace_ChildBoneAccumArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ChildBoneAccumArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(`anonymous_namespace'::ChildBoneAccum) */);
}
}   // namespace ns_BSTArray_ChildBoneAccum_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141ba33b0
namespace ns_CanBeCollapsed {
class NiCollisionObject;
class NiExtraData;
class NiNode;
class NiTimeController;

// src: RTTI for the object classes. Field names are reasoned from their roles.
template <class T>
class NiPointer {
public:
    T* object;
};

class NiObject : public NiRefObject {};

class BSReadWriteLock {
public:
    // src: PC_PDB_2019 0x141b10930
    void LockForRead();
    // src: PC_PDB_2019 0x141b10bf0
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

// src: PC_PDB_2019, read-lock policy for BSAutoLock.
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PC_PDB_2019, NiExtraDataContainer member symbols.
class NiExtraDataContainer {
public:
    uint32_t GetSize() const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(lock);
        return entries.size;
    }

private:
    struct ExtraDataArray : BSTArrayHeapAllocator, BSTArrayBase {};
    ExtraDataArray entries;
    mutable BSReadWriteLock lock;
};

class NiObjectNET : public NiObject {
public:
    uint16_t GetExtraDataSize() const
    {
        return extraData ? static_cast<uint16_t>(extraData->GetSize()) : 0;
    }

    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extraData;
};

// src: modding community, scene graph transform and bound layouts.
class NiMatrix3 {
public:
    float rows[3][4];
};

class NiTransform {
public:
    NiMatrix3 rotation;
    NiPoint3 translation;
    float scale;
};

class NiBound {
public:
    NiPoint3 center;
    float radius;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiTransform previousWorld;
    NiBound worldBound;
    NiPointer<NiCollisionObject> collisionObject;
};

class NiNode : public NiAVObject {};

namespace {

// src: PC_PDB_2019 0x141ba33b0
bool CanBeCollapsed(const NiNode& arNode)
{
    return !arNode.controllers.object && !arNode.collisionObject.object &&
           arNode.GetExtraDataSize() == 0;
}

}
}   // namespace ns_CanBeCollapsed

// @f4 0x141ba3410
namespace ns_BSTArray_ChildBoneAccum_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_ChildBoneAccum_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_ChildBoneAccum_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_ChildBoneAccum_BSScrapArrayAllocator_Clear

// @f4 0x141ba3490
namespace ns_BSFlattenedBoneTree_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSFlattenedBoneTree_ms_RTTI;

class BSFlattenedBoneTree {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFlattenedBoneTree::GetRTTI() const
{
    return &BSFlattenedBoneTree_ms_RTTI;
}
}   // namespace ns_BSFlattenedBoneTree_GetRTTI

// @f4 0x141ba34a0
namespace ns_BSTArray_ChildBoneAccum_BSScrapArrayAllocator_InitialReserve {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_ChildBoneAccum_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_ChildBoneAccum_BSScrapArrayAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 24);
}
}   // namespace ns_BSTArray_ChildBoneAccum_BSScrapArrayAllocator_InitialReserve

// @f4 0x141ba34e0
namespace ns_IsCollapsibleNodeType {
// Owner of the virtual slot that resolves the registered target object.
class TargetOwner {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
};

extern unsigned char NiNode_ms_RTTI;

bool IsCollapsibleNodeType(TargetOwner* self)
{
    if (self == nullptr) {
        return false;
    }
    if (self->v02() == &NiNode_ms_RTTI) {
        return true;
    }
    return false;
}
}   // namespace ns_IsCollapsibleNodeType

// @f4 0x141ba3510
namespace ns_NiObject_IsFinalKindOf_BSFlattenedBoneTree {
struct TypeInfo; struct Object { virtual void slot0(); virtual void slot1(); virtual const TypeInfo* GetType(); bool NiObject_IsFinalKindOf_BSFlattenedBoneTree(const TypeInfo* type); };
bool Object::NiObject_IsFinalKindOf_BSFlattenedBoneTree(const TypeInfo* type) { return GetType()==type; }
}   // namespace ns_NiObject_IsFinalKindOf_BSFlattenedBoneTree

// @f4 0x141ba3530
namespace ns_NiObject_IsFinalKindOf_BSFlattenedBoneTree_2 {
struct TypeInfo; struct Object { virtual void slot0(); virtual void slot1(); virtual const TypeInfo* GetType() const; };
bool NiObject_IsFinalKindOf_BSFlattenedBoneTree_2(const TypeInfo* type,const Object* object) { if(!object) return false; return object->GetType()==type; }
}   // namespace ns_NiObject_IsFinalKindOf_BSFlattenedBoneTree_2

// @f4 0x141ba35d0
namespace ns_BSTHashMapBase_RemoveAt_BSFixedString_int {
// BSTHashMapBase_RemoveAt_BSFixedString_int: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141ba35d0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_int(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_141ba35d0
{
	void*           vtbl;   // 00
	Table_141ba35d0 table;  // 08

	void BSTHashMapBase_RemoveAt_BSFixedString_int(void* const& a_key, void* a_value);
};
void Owner_141ba35d0::BSTHashMapBase_RemoveAt_BSFixedString_int(void* const& a_key, void* a_value)
{
	Table_141ba35d0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_int(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BSFixedString_int

// @f4 0x141ba3630
namespace ns_BSTScatterTableKernel_RemoveAt_BSFixedString_int {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_int(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BSFixedString_int(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_int(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSFixedString_int

// @f4 0x141ba3660
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSFixedString_int {
// BSTScatterTableBase_RemoveAtImpl_BSFixedString_int: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141ba3660
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_int(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_BSFixedString_int(void* const& a_key, void* a_value);
};

void Table_141ba3660::BSTScatterTableBase_RemoveAtImpl_BSFixedString_int(void* const& a_key, void* a_value)
{
	Table_141ba3660* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_int(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSFixedString_int

// @f4 0x142aeeb50
namespace ns_init_BSFlattenedBoneTree_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSFlattenedBoneTree_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFlattenedBoneTree type by name.  src: STRING "BSFlattenedBoneTree"
void init_BSFlattenedBoneTree_ms_RTTI()
{
    NiRTTI_ctor(&BSFlattenedBoneTree_ms_RTTI, "BSFlattenedBoneTree", &NiNode_ms_RTTI);
}
}   // namespace ns_init_BSFlattenedBoneTree_ms_RTTI
