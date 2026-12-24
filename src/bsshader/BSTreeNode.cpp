// Functions of bsshader/BSTreeNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>

// @f4 0x1427d3cc0
namespace ns_BSTreeNode_CreateClone {
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Clone;
struct ArrayState {void* field0;void* field8;void* field10;void BSTArray_CopyTo_BSTArray_NiAVObject_BSTArrayHeapAllocator(ArrayState*);};
struct Object {
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
void* field198;
void* field1a0;
void* field1a8;
void* field1b0;
void* field1b8;
void* field1c0;
void* field1c8;
void* field1d0;
void* field1d8;
int field1e0,field1e4,field1e8,field1ec;ArrayState first,second;Object* BSTreeNode_ctor();void BSLeafAnimNode_CopyMembers(Object*,Clone*);Object* BSTreeNode_CreateClone(Clone*);};
Object* Object::BSTreeNode_CreateClone(Clone* clone){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);Object* result=(Object*)MemoryManager_Instance_cbuffer.Allocate(sizeof(Object),16,true);if(result)result=result->BSTreeNode_ctor();else result=0;BSLeafAnimNode_CopyMembers(result,clone);first.BSTArray_CopyTo_BSTArray_NiAVObject_BSTArrayHeapAllocator(&result->first);second.BSTArray_CopyTo_BSTArray_NiAVObject_BSTArrayHeapAllocator(&result->second);result->field1e0=field1e0;result->field1e4=field1e4;result->field1e8=field1e8;return result;}
}   // namespace ns_BSTreeNode_CreateClone

// @f4 0x1427d3d90
namespace ns_BSTreeNode_CopyMembers {
// Copy the base subobject, the two trailing arrays and the three scalar fields.

void BSLeafAnimNode_CopyMembers(char* a, char* b);
void BSTArray_CopyTo_BSTArray_NiAVObject_BSTArrayHeapAllocator(char* a, char* b);

void BSTreeNode_CopyMembers(char* self, char* other)
{
    BSLeafAnimNode_CopyMembers(self, other);
    BSTArray_CopyTo_BSTArray_NiAVObject_BSTArrayHeapAllocator(self + 0x1f0, other + 0x1f0);
    BSTArray_CopyTo_BSTArray_NiAVObject_BSTArrayHeapAllocator(self + 0x208, other + 0x208);

    int* s = (int*)(self + 0x1e0);
    int* o = (int*)(other + 0x1e0);
    o[0] = s[0];
    o[1] = s[1];
    o[2] = s[2];
}
}   // namespace ns_BSTreeNode_CopyMembers

// @f4 0x1427d3e00
namespace ns_BSTreeNode_LoadBinary {
class NiStream;

class StreamBuffer
{
public:
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual uint64_t Read(void* dst, uint32_t size) = 0;

    uint64_t position; // +0x08
};

class NiStream
{
public:
    void ReadLinkID();

    char pad00[0x398];
    StreamBuffer* buffer; // +0x398
};

extern "C" bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* self, uint32_t count, uint32_t itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* self, uint32_t minCount, uint32_t frontCount,
    uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTreeNodeArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize)
    {
        bool result = true;
        if (newSize == 0) {
            if (this->data)
                size = 0;
        } else if (newSize != size) {
            if (newSize > this->capacity) {
                if (this->capacity == 0)
                    result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T));
                else
                    result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
                if (!result)
                    return false;
            }
        }
        size = newSize;
        return result;
    }
};

class BSLeafAnimNode
{
public:
    virtual void LoadBinary(NiStream& stream);

    char pad08[0x1e0];
};

class BSTreeNode : public BSLeafAnimNode
{
public:
    virtual void LoadBinary(NiStream& stream);

    uint32_t field1e8;
    BSTreeNodeArray<uint64_t, BSTArrayHeapAllocator> childArray;  // +0x1f0
    BSTreeNodeArray<uint64_t, BSTArrayHeapAllocator> extraArray;  // +0x208
};

// src: PC_PDB_2019 0x1427d3e00
void BSTreeNode::LoadBinary(NiStream& stream)
{
    BSLeafAnimNode::LoadBinary(stream);

    int count;
    StreamBuffer* buf = stream.buffer;
    buf->position += buf->Read(&count, sizeof(count));
    for (int i = 0; i < count; ++i)
        stream.ReadLinkID();
    childArray.SetSize(count);

    buf = stream.buffer;
    buf->position += buf->Read(&count, sizeof(count));
    for (int i = 0; i < count; ++i)
        stream.ReadLinkID();
    extraArray.SetSize(count);
    field1e8 = count;
}
}   // namespace ns_BSTreeNode_LoadBinary

// @f4 0x1427d3f80
namespace ns_BSTreeNode_LinkObject {
class NiStream;
class NiObject;
NiObject* NiStream_GetObjectFromLinkID(NiStream& stream);  // NiStream::GetObjectFromLinkID

// src: RTTI (.?AVBSTreeNode@@, a BSLeafAnimNode); its two bone lists, filled from link IDs
struct TreeNodeLinkView {
    uint8_t unk000[0x1f0];
    NiObject** bones1;       // 1F0
    void* unk1F8;
    uint32_t bones1Count;    // 200
    uint32_t unk204;
    NiObject** bones2;       // 208
    void* unk210;
    uint32_t bones2Count;    // 218
};

void BSLeafAnimNode_LinkObject(TreeNodeLinkView* node, NiStream& stream);  // the base node's LinkObject

// src: modding community (NiObject::LinkObject, slot 28, overridden by BSTreeNode) and RTTI. Links the base node, then
// resolves both bone lists from the stream's link IDs.
void LinkObject(TreeNodeLinkView* node, NiStream& stream)
{
    BSLeafAnimNode_LinkObject(node, stream);
    unsigned int i = 0;
    while (i < node->bones1Count) {
        NiObject** bones = node->bones1;
        bones[i++] = NiStream_GetObjectFromLinkID(stream);
    }
    for (unsigned int j = 0; j < node->bones2Count; ++j) {
        NiObject** bones = node->bones2;
        bones[j] = NiStream_GetObjectFromLinkID(stream);
    }
}
}   // namespace ns_BSTreeNode_LinkObject

// @f4 0x1427d4020
namespace ns_BSTreeNode_RegisterStreamables {
struct TreeUpdateContext;

// Scene node of the tree system; the thirtieth virtual function applies an update.
class BSTreeNodeBase
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual bool Update(TreeUpdateContext* context);
};

// BSTArray<BSTreeNodeBase*>.
struct TreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase
{
    BSTreeNodeBase* operator[](uint32_t index) const { return static_cast<BSTreeNodeBase**>(data)[index]; }
};

// Tree node with two lists of child nodes.
class BSTreeNode : public BSTreeNodeBase
{
public:
    bool RegisterStreamables(TreeUpdateContext* context);

    uint8_t pad008[0x1e8];
    TreeNodeArray branches;  // 0x1f0
    TreeNodeArray leaves;    // 0x208
};

bool BSLeafAnimNode_RegisterStreamables(BSTreeNode* node, TreeUpdateContext* context);

// Applies the update to this node, then to every branch and leaf.
bool BSTreeNode::RegisterStreamables(TreeUpdateContext* context)
{
    if (!BSLeafAnimNode_RegisterStreamables(this, context))
        return false;
    for (uint32_t i = 0; i < branches.size; ++i)
        branches[i]->Update(context);
    for (uint32_t i = 0; i < leaves.size; ++i)
        leaves[i]->Update(context);
    return true;
}
}   // namespace ns_BSTreeNode_RegisterStreamables

// @f4 0x1427d40d0
namespace ns_BSTreeNode_SaveBinary {
struct NiAVObject;

// Binary output with a running byte position.
struct NiBinaryWriter
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual uint64_t Write(const void* data, uint32_t size);  // slot 6

    uint64_t position;  // 0x08
};

// Stream that objects save themselves into.
struct NiStream
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void SaveLinkID(NiAVObject* object);  // slot 11

    uint8_t pad08[0x3a0 - 0x08];
    NiBinaryWriter* writer;  // 0x3a0
};

// BSTArray<NiAVObject*>.
struct NodeObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    NiAVObject* operator[](uint32_t index) const { return static_cast<NiAVObject**>(data)[index]; }
};

// Scene node of a tree, with its branch and leaf objects.
struct BSTreeNode
{
    void SaveBinary(NiStream* stream);

    uint8_t pad000[0x1f0];
    NodeObjectArray branches;  // 0x1f0
    NodeObjectArray leaves;    // 0x208
};

void BSLeafAnimNode_SaveBinary(BSTreeNode* node, NiStream* stream);

// Saves the base node, then the count and links of the branch objects and of the leaf objects.
void BSTreeNode::SaveBinary(NiStream* stream)
{
    BSLeafAnimNode_SaveBinary(this, stream);

    uint32_t count = branches.size;
    NiBinaryWriter* writer = stream->writer;
    writer->position += writer->Write(&count, 4);
    for (uint32_t i = 0; i < branches.size; ++i)
        stream->SaveLinkID(branches[i]);

    count = leaves.size;
    writer = stream->writer;
    writer->position += writer->Write(&count, 4);
    for (uint32_t i = 0; i < leaves.size; ++i)
        stream->SaveLinkID(leaves[i]);
}
}   // namespace ns_BSTreeNode_SaveBinary

// @f4 0x1427d41c0
namespace ns_BSTreeNode_IsEqual {
void BSLeafAnimNode_IsEqual();

void BSTreeNode_IsEqual(void)
{
    BSLeafAnimNode_IsEqual();
    return;
}
}   // namespace ns_BSTreeNode_IsEqual

// @f4 0x1427d41d0
namespace ns_BSTreeNode_CreateObject {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void*, int, int, bool);
void MemoryManager_UpdateInitState(void*, void*);
void BSTreeNode_ctor(void*);

void BSTreeNode_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 544, 16, true);
    if (result != 0) {
        BSTreeNode_ctor(result);
    }
}
}   // namespace ns_BSTreeNode_CreateObject

// @f4 0x1427d4230
namespace ns_BSTreeNode_ctor_void {
extern "C" void BSLeafAnimNode_ctor_void(void* self);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t a, uint32_t b);
extern "C" uint8_t BSTreeNode_vftable[];
extern "C" uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

struct Cls {
    uint8_t unk00[0x108];
    uint64_t unk108;
    uint8_t unk110[0xd0];
    uint64_t unk1e0;
    uint32_t unk1e8;
    uint8_t unk1ec[4];
    uint8_t unk1f0[0x18];
    uint8_t unk208[0x18];
};

extern "C" void* BSTreeNode_ctor(Cls* self)
{
    BSLeafAnimNode_ctor_void(self);
    *reinterpret_cast<void**>(self) = BSTreeNode_vftable;
    self->unk1e0 = 0;
    self->unk1e8 = 0;
    uint8_t* rbx = self->unk1f0;
    BSTArrayHeapAllocator_ctor(rbx);
    BSTArrayBase_ctor(rbx + 0x10);
    void* rbp = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    void* functor[2];
    functor[0] = rbp;
    functor[1] = rbx;
    BSTArrayBase_InitialReserve(rbx + 0x10, functor, 0, 8);
    uint8_t* rbx2 = self->unk208;
    BSTArrayHeapAllocator_ctor(rbx2);
    BSTArrayBase_ctor(rbx2 + 0x10);
    functor[0] = rbp;
    functor[1] = rbx2;
    BSTArrayBase_InitialReserve(rbx2 + 0x10, functor, 0, 8);
    self->unk108 &= 0xfffffffeffffffffULL;
    return self;
}
}   // namespace ns_BSTreeNode_ctor_void

// @f4 0x1427d4310
namespace ns_BSTreeNode_ctor_NiNode {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t capacity, uint32_t itemSize) throw();

template <class T>
struct PtrArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    explicit PtrArray(uint32_t capacity) throw()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(T));
    }
};

struct ArrayPair
{
    void* first;
    void* second;
    ArrayPair(void* a, void* b) throw() : first(a), second(b) {}
};

struct Field1e4
{
    uint32_t value[2];
    Field1e4() throw() { value[0] = value[1] = 0; }
};

#pragma pack(push, 1)
class BSTreeNodeBase_BSLeafAnimNode_ctor_NiNode
{
public:
    BSTreeNodeBase_BSLeafAnimNode_ctor_NiNode() throw();
    virtual ~BSTreeNodeBase_BSLeafAnimNode_ctor_NiNode();
    uint8_t pad08[0x100];
    uint64_t flags108;      // 0x108
    uint8_t pad110[0x1e4 - 0x110];
};

// src: RTTI (vtable ??_7BSTreeNode@@6B@)
class BSTreeNode : public BSTreeNodeBase_BSLeafAnimNode_ctor_NiNode
{
public:
    BSTreeNode() throw();
    virtual ~BSTreeNode();

    Field1e4 field1e4;        // 0x1e4
    uint32_t pad1ec;
    PtrArray<void*> first;    // 0x1f0
    PtrArray<void*> second;   // 0x208
};
#pragma pack(pop)

void BSVisit_TraverseScenegraphAVObjects_DoFindBones(BSTreeNode* self, const ArrayPair& pair) throw();

BSTreeNode::BSTreeNode() throw() : first(0), second(0)
{
    BSVisit_TraverseScenegraphAVObjects_DoFindBones(this, ArrayPair(&first, &second));
    flags108 &= 0xfffffffeffffffffULL;
}
}   // namespace ns_BSTreeNode_ctor_NiNode

// @f4 0x1427d44b0
namespace ns_BSTreeNode_OnVisible {
void BSLeafAnimNode_OnVisible();

void BSTreeNode_OnVisible(void)
{
    BSLeafAnimNode_OnVisible();
    return;
}
}   // namespace ns_BSTreeNode_OnVisible

// @f4 0x1427d44c0
namespace ns_BSTreeNode_KillSkinnedTreeData {
struct Object;

struct Object
{
	char pad00[0x1e8];
	unsigned int u1e8;
	char pad1ec[0x4];
	unsigned __int64 u1f0;
	char pad1f8[0x8];
	unsigned int u200;
	char pad204[0x14];
	unsigned int u218;
};

unsigned int BSTreeNode_KillSkinnedTreeData(Object* apThis)
{
	apThis->u1e8 = 0;
	if (apThis->u1f0)
	{
	apThis->u200 = 0;
	}
	apThis->u200 = 0;
	apThis->u218 = 0;
	return 0;
}
}   // namespace ns_BSTreeNode_KillSkinnedTreeData

// @f4 0x1427d44f0
namespace ns_BSTreeNode_GetMultiBoundNode {
class BSTreeNode_GetMultiBoundNode_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();    virtual void* Get(); // 0x38
};

// Reasoned: Get of the object behind the handle at 0x128, or NULL.
struct BSTreeNode_GetMultiBoundNode_Owner
{
    void* BSTreeNode_GetMultiBoundNode();

    uint8_t                 unk000[0x128];
    BSTreeNode_GetMultiBoundNode_Object** handle; // 0x128
};

void* BSTreeNode_GetMultiBoundNode_Owner::BSTreeNode_GetMultiBoundNode()
{
    if (BSTreeNode_GetMultiBoundNode_Object* o = *handle)
        return o->Get();
    return NULL;
}
}   // namespace ns_BSTreeNode_GetMultiBoundNode

// @f4 0x1427d4510
namespace ns_BSTreeNode_ProcessClone {
class NiObject;
class NiCloningProcess;
class NiNode;
class BSGeometry;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        auto uiKeyBits = reinterpret_cast<unsigned __int64>(akKey);
        BSCRC32::GenerateCRC(uiHash, uiKeyBits, 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

// src: PC_PDB_2019 (class name).  Only the slots this function calls are named (RTTI casts).
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual NiNode* IsNode();               // slot 4
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual BSGeometry* IsGeometry();       // slot 8
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);   // slot 26
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void ProcessClone(NiCloningProcess& kCloning);   // slot 32
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void PostLinkObject(NiObject* apObject);   // slot 42 (reasoned name)

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(const NiPointer& kPtr)
    {
        if (m_pObject != kPtr.m_pObject) {
            if (kPtr.m_pObject) {
                kPtr.m_pObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = kPtr.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class NiAVObject : public NiObject {
};

// src: PC_PDB_2019 (class name)
class NiNode : public NiAVObject {
public:
    void ProcessClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 (class and member names)
template <class T>
class BSTArrayOfPointers {
public:
    T* data;
    unsigned int capacity;
    uint32_t pad0C;
    unsigned int size;
    uint32_t pad14;
};

// src: PC_PDB_2019 (class and member names)
class BSTreeNode : public NiNode {
public:
    void ProcessClone(NiCloningProcess& kCloning);

    uint8_t unk10[0x1e0 - 0x10];
    float fDistanceBetweenLODTrees;
    unsigned int uiBranchAnimationRangeStart;
    unsigned int uiNumBranchesToAnimate;
    BSTArrayOfPointers<NiAVObject*> kTrunkBones;
    BSTArrayOfPointers<NiAVObject*> kBranchBones;
};

// src: PC_PDB_2019 0x1427d4510
void BSTreeNode::ProcessClone(NiCloningProcess& kCloning)
{
    NiNode::ProcessClone(kCloning);

    NiObject* pkClone = nullptr;
    if (kCloning.m_kCloneMap.GetAt(this, pkClone)) {
        BSTreeNode* pkDest = static_cast<BSTreeNode*>(pkClone);
        for (unsigned int i = 0; i < kTrunkBones.size; ++i) {
            if (kCloning.m_kCloneMap.GetAt(kTrunkBones.data[i], pkClone)) {
                pkDest->kTrunkBones.data[i] = static_cast<NiAVObject*>(pkClone);
            }
        }
        for (unsigned int i = 0; i < kBranchBones.size; ++i) {
            if (kCloning.m_kCloneMap.GetAt(kBranchBones.data[i], pkClone)) {
                pkDest->kBranchBones.data[i] = static_cast<NiAVObject*>(pkClone);
            }
        }
    }
}
}   // namespace ns_BSTreeNode_ProcessClone

// @f4 0x1427d4710
namespace ns_BSTreeNode_FindBones {
struct Object {
    char pad00[0x1f0];
    char first[0x18];   // 1F0
    char second[1];     // 208
};
struct Pair {
    void* first;
    void* second;
};
void* BSVisit_TraverseScenegraphAVObjects_DoFindBones(void* target, Pair* pair);

// Calls BSVisit_TraverseScenegraphAVObjects_DoFindBones for the target with the object's two members at +0x1f0 and +0x208.
void* BSTreeNode_FindBones(Object* object, void* target)
{
    Pair pair;
    pair.first = object->first;
    pair.second = object->second;
    return BSVisit_TraverseScenegraphAVObjects_DoFindBones(target, &pair);
}
}   // namespace ns_BSTreeNode_FindBones

// @f4 0x1427d4750
namespace ns_CreateNS_BSTreeNode_Create {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void*, int, int, bool);
void MemoryManager_UpdateInitState(void*, void*);
void BSTreeNode_ctor(void*);

void CreateNS_BSTreeNode_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 544, 16, true);
    if (result != 0) {
        BSTreeNode_ctor(result);
    }
}
}   // namespace ns_CreateNS_BSTreeNode_Create

// @f4 0x1427d47b0
namespace ns_FindFirstBoneWithCollision {
void BSVisit_TraverseScenegraphNodes_DoFindBoneWithCollision(void* object, void*** slot);

// Asks BSVisit_TraverseScenegraphNodes_DoFindBoneWithCollision for a pointer through a pointer to it, starting from null.
void* FindFirstBoneWithCollision(void* object)
{
    void* value = 0;
    void** slot = &value;
    BSVisit_TraverseScenegraphNodes_DoFindBoneWithCollision(object, &slot);
    return value;
}
}   // namespace ns_FindFirstBoneWithCollision

// @f4 0x1427d47e0
namespace ns_BSTArray_CopyTo_BSTArray_NiAVObject_BSTArrayHeapAllocator {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown_Item;

// A BSTArray of pointers on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown_Item* T;

    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown_Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_ExtraDataList(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_BSTArray_NiAVObject_BSTArrayHeapAllocator(const Unknown_Array* source, Unknown_Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_ExtraDataList(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_BSTArray_CopyTo_BSTArray_NiAVObject_BSTArrayHeapAllocator

// @f4 0x1427d4970
namespace ns_BSVisit_TraverseScenegraphAVObjects_DoFindBones {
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

int DoFindBones_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_DoFindBones(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = DoFindBones_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_DoFindBones(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_DoFindBones

// @f4 0x1427d4a40
namespace ns_BSVisit_TraverseScenegraphNodes_DoFindBoneWithCollision {
struct SceneNode;

struct SceneObject
{
    virtual void* GetType();
    virtual void* AsGeometry();
    virtual void* AsLight();
    virtual void* AsCamera();
    virtual SceneNode* AsNode();
};

struct SceneNode : SceneObject
{
    unsigned char objectState[0xf8];
    void* attachment;
    unsigned char nodeState[0x20];
    SceneObject** children;
    uint16_t childCapacity;
    uint16_t childSpan;
};

enum VisitResult
{
    ContinueVisit,
    StopVisit
};

struct AttachmentVisitor
{
    SceneNode** found;

    VisitResult Visit(SceneNode* node) const
    {
        if (node->attachment)
        {
            *found = node;
            return StopVisit;
        }
        return ContinueVisit;
    }
};

VisitResult BSVisit_TraverseScenegraphNodes_DoFindBoneWithCollision(SceneObject* object, const AttachmentVisitor& visitor)
{
    VisitResult result = ContinueVisit;
    if (object)
    {
        SceneNode* node = object->AsNode();
        if (node)
        {
            result = visitor.Visit(node);
            const uint32_t count = node->childSpan;
            for (uint32_t index = 0; index < count; ++index)
            {
                if (result == StopVisit)
                    break;
                SceneObject* child = node->children[index];
                if (child)
                    result = BSVisit_TraverseScenegraphNodes_DoFindBoneWithCollision(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_DoFindBoneWithCollision

// @f4 0x1427d4b10
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ctor_u_int {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_NiAVObject_BSTArrayHeapAllocator_ctor_u_int(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ctor_u_int

// @f4 0x1427d4bb0
namespace ns_DoFindBones_operator_call {
class Name_BSFixedString_QString
{
public:
    void* BSFixedString_QString();
};

class Node
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void* GetObject();      // 0x20

    char pad08[8];
    Name_BSFixedString_QString name;        // 0x10
};

void* BSstristr_BGSModelMaterialSwap(void* name, const char* key);
void BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_ExtraDataList(void* target, Node** node);

class Owner
{
public:
    int DoFindBones_operator_call(Node* node);

    void* first;                    // 0x00
    void* second;                   // 0x08
};

int Owner::DoFindBones_operator_call(Node* node)
{
    Node* n = node;
    if (n && n->GetObject())
    {
        void* str = n->name.BSFixedString_QString();
        bool trunk = BSstristr_BGSModelMaterialSwap(str, "trunk") != 0;
        bool branch = BSstristr_BGSModelMaterialSwap(str, "branch") != 0;
        bool bone = BSstristr_BGSModelMaterialSwap(str, "bone") != 0;
        if (trunk && bone)
            BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_ExtraDataList(first, &node);
        else if (branch && bone)
            BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_ExtraDataList(second, &node);
    }
    return 0;
}
}   // namespace ns_DoFindBones_operator_call

// @f4 0x1427d4c80
namespace ns_BSTreeNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSTreeNode_dtor(void*, int);

void* BSTreeNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTreeNode_scalar_deleting_dtor

// @f4 0x1427d4ce0
namespace ns_BSTreeNode_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSTreeNode_ms_RTTI;

class BSTreeNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTreeNode::GetRTTI() const
{
    return &BSTreeNode_ms_RTTI;
}
}   // namespace ns_BSTreeNode_GetRTTI

// @f4 0x1427d4cf0
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_NiAVObject_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_NiAVObject_BSTArrayHeapAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1427d4d30
namespace ns_BSTreeNode_IsTreeNode {
class BSTreeNode;

BSTreeNode* BSTreeNode_IsTreeNode(BSTreeNode* self)
{
    return self;
}
}   // namespace ns_BSTreeNode_IsTreeNode

// @f4 0x1427d4d40
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_SetAt {
struct Object {
    void** entries;
};

// Stores *value into entry index.
void BSTArray_NiAVObject_BSTArrayHeapAllocator_SetAt(Object* object, uint32_t index, void* const* value)
{
    object->entries[index] = *value;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_SetAt

// @f4 0x1427d4d50
namespace ns_BSFadeNode_SetMeshLODUseBoundScale {
struct Object {
    char pad00[0x108];
    uint64_t flags;  // 108
};

// Sets or clears bit 32 of the flags at +0x108.
void BSFadeNode_SetMeshLODUseBoundScale(Object* object, bool set)
{
    if (set) {
        object->flags |= 0x100000000ull;
    } else {
        object->flags &= ~0x100000000ull;
    }
}
}   // namespace ns_BSFadeNode_SetMeshLODUseBoundScale

// @f4 0x1427d4d80
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_begin_BSTreeNode {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_NiAVObject_BSTArrayHeapAllocator_begin_BSTreeNode(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_begin_BSTreeNode

// @f4 0x1427d4da0
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_end_BSTreeNode {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_NiAVObject_BSTArrayHeapAllocator_end_BSTreeNode(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_end_BSTreeNode

// @f4 0x142b4ad60
namespace ns_init_BSTreeNode_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTreeNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTreeNode type by name.  src: STRING "BSTreeNode"
void init_BSTreeNode_ms_RTTI()
{
    NiRTTI_ctor(&BSTreeNode_ms_RTTI, "BSTreeNode", &NiNode_ms_RTTI);
}
}   // namespace ns_init_BSTreeNode_ms_RTTI

// @f4 0x142c08990
namespace ns_atexit_BSTreeNode_fLeafAnimDampenDistEnd {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern void* BSTreeNode_fLeafAnimDampenDistEnd;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fLeafAnimDampenDistEnd:Display" (the key of the setting at BSTreeNode_fLeafAnimDampenDistEnd)
void DestroyINIPrefSetting_fLeafAnimDampenDistEnd_Display()
{
	BSTreeNode_fLeafAnimDampenDistEnd = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSTreeNode_fLeafAnimDampenDistEnd));
	Setting_dtor(&BSTreeNode_fLeafAnimDampenDistEnd);
}
}   // namespace ns_atexit_BSTreeNode_fLeafAnimDampenDistEnd

// @f4 0x142c089d0
namespace ns_atexit_BSTreeNode_fLeafAnimDampenDistStart {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern void* BSTreeNode_fLeafAnimDampenDistStart;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fLeafAnimDampenDistStart:Display" (the key of the setting at BSTreeNode_fLeafAnimDampenDistStart)
void DestroyINIPrefSetting_fLeafAnimDampenDistStart_Display()
{
	BSTreeNode_fLeafAnimDampenDistStart = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSTreeNode_fLeafAnimDampenDistStart));
	Setting_dtor(&BSTreeNode_fLeafAnimDampenDistStart);
}
}   // namespace ns_atexit_BSTreeNode_fLeafAnimDampenDistStart
