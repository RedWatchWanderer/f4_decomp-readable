// Functions of shared/misc/BGSDecalManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "TESForm.h"
#include "NiMatrix3.h"
#include "NiPoint3A.h"
#include "NiPointer_NiTexture.h"
#include "MemoryManager.h"
#include <emmintrin.h>
#include "Setting.h"

// @f4 0x140181900
namespace ns_BGSDecalManager_ProcessQueuedSkinnedDecals {
// BGSDecalManager::ProcessQueuedSkinnedDecals

class NiAVObject : public NiRefObject
{
};

class BSTempEffectGeometryDecal : public NiRefObject
{
public:
	void DecalProjection();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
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
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Attach();   // slot 41 (+0x148)
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject)
	{
		if (m_pObject)
			m_pObject->IncRefCount();
	}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	NiPointer& operator=(T* apObject)
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	NiPointer& operator=(const NiPointer& arPtr) { return operator=(arPtr.m_pObject); }
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <class T>
class BSTMessageQueue
{
public:
	virtual ~BSTMessageQueue();
	virtual bool Push(const T& arMessage);
	virtual bool TryPush(const T& arMessage);
	virtual bool Pop(T& arMessage);
	virtual bool TryPop(T& arMessage);
};

template <class T, unsigned int N>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T>
{
public:
	char cStorage[0x2100 - 8];
};

class BGSDecalManager
{
public:
	struct PendingSkinnedDecal
	{
		NiPointer<BSTempEffectGeometryDecal> spDecal;
		NiPointer<NiAVObject> spTarget;
		unsigned __int64 uiUnk10;   // 0x10, not touched here (an 8-byte field sizes the local to 0x18, the frame to 0x40)
	};

	void ProcessQueuedSkinnedDecals();

	unsigned int uiSingletonFlag;
	unsigned int uiDecalsThisFrame;
	unsigned int uiSkinnedDecalsThisFrame;
	unsigned int uiDecalCount;
	unsigned int uiSkinnedDecalCount;
	char unk14[0x6c];
	BSTCommonStaticMessageQueue<PendingSkinnedDecal, 128> PendingSkinnedDecalAttachQueue;
};

// src: PC_PDB_2019 0x140181900
void BGSDecalManager::ProcessQueuedSkinnedDecals()
{
	unsigned int uiCount = 2;
	PendingSkinnedDecal decal;
	while (uiCount && PendingSkinnedDecalAttachQueue.TryPop(decal))
	{
		--uiCount;
		if (decal.spTarget->GetRefCount() > 1)
		{
			decal.spDecal->DecalProjection();
			decal.spDecal->Attach();
		}
		else
		{
			decal.spDecal = 0;
			decal.spTarget = 0;
		}
	}
}
}   // namespace ns_BGSDecalManager_ProcessQueuedSkinnedDecals

// @f4 0x140182000
namespace ns_BGSDecalManager_SaveAllDecals {
class BGSSaveGameBuffer;
extern unsigned int BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer *self);
extern void BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(BGSSaveGameBuffer *self, unsigned int aiVariableValue, unsigned int aiPosition);
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void BSSaveGameAVObject_BGSSaveGameBuffer_NiAVObject_bool_bool_u_int(BGSSaveGameBuffer *apSaveGameBuffer, class NiAVObject const *apObject, bool aIgnoreDecal, bool aIgnoreSkinnedDecal, unsigned int aiUnusuedMetaDataArg);

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize, unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
  unsigned int StartVariableSizedValue() { return BGSSaveGameBuffer_StartVariableSizedValue(this); }
  void SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition) { BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(this, aiVariableValue, aiPosition); }
};

template <class T>
class NiPointer {
public:
  T *object;
  NiPointer(const NiPointer &other) : object(other.object) {
    if (object)
      object->IncRefCount();
  }
  ~NiPointer() {
    if (object)
      object->DecRefCount();
  }
};

class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
  BSTArrayIterator(T *apCurrent) : pCurrent(apCurrent) {}
  T &operator*() const { return *pCurrent; }
  BSTArrayIterator &operator++() {
    ++pCurrent;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const { return pCurrent != other.pCurrent; }
  T *pCurrent;
};

template <class T>
class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(!size ? 0 : static_cast<T *>(data)); }
  BSTArrayIterator<T> end() { return BSTArrayIterator<T>(!size ? 0 : static_cast<T *>(data) + size); }
};

class NiRTTI;
extern const NiRTTI NiNode_ms_RTTI;

class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
};

class NiAVObject : public NiObject {
public:
  char pad10[0x18];
  NiAVObject *m_pkParent;
};

struct NiTObjectArray {
  void *vtable;
  NiAVObject **m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
  char pad30[0x120 - 0x30];
  NiTObjectArray m_kChildren;
  unsigned int DirtyState;
  float fMeshLODFadeAmount;
};

class BGSDecalNode : public NiNode {
public:
  char pad140[0x170 - 0x140];
  bool bSkinned;
};

struct DecalInfo;

class BSTempEffect : public NiObject {
public:
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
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
  virtual void Slot29();
  virtual void Slot30();
  virtual void Slot31();
  virtual void Slot32();
  virtual void Slot33();
  virtual void Slot34();
  virtual void Slot35();
  virtual void Slot36();
  virtual void Slot37();
  virtual void Slot38();
  virtual void Slot39();
  virtual void Slot40();
  virtual void Slot41();
  virtual void Slot42();
  virtual void Slot43();
  virtual void Slot44();
  virtual void Slot45();
  virtual void Slot46();
  virtual void Slot47();
  virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
};

class BSTempEffectScreenSpaceDecal : public BSTempEffect {
public:
  char pad10[0x20];
  bool flag;
  DecalInfo *info;
};

class BGSDecalManager {
public:
  void SaveAllDecals(BGSSaveGameBuffer *apSaveGameBuffer);

  char pad[0x2198];
  NodeArray<NiPointer<BGSDecalNode> > DecalNodeA;
  char pad21b0[8];
  NodeArray<NiPointer<BSTempEffect> > kDecalA;
};

// src: PC_PDB_2019 0x140182000
void BGSDecalManager::SaveAllDecals(BGSSaveGameBuffer *apSaveGameBuffer) {
  unsigned int position = apSaveGameBuffer->StartVariableSizedValue();
  unsigned int decalCount = 0;
  for (NiPointer<BSTempEffect> spEffect : kDecalA) {
    BSTempEffectScreenSpaceDecal *pDecal = static_cast<BSTempEffectScreenSpaceDecal *>(spEffect.object);
    if (pDecal->info) {
      pDecal->SaveGame(apSaveGameBuffer);
      ++decalCount;
    }
  }
  apSaveGameBuffer->SaveVariableSizedValue(decalCount, position);
  unsigned int nodePosition = apSaveGameBuffer->StartVariableSizedValue();
  unsigned int nodes = 0;
  for (NiPointer<BGSDecalNode> &spNode : DecalNodeA) {
    NiAVObject *pParent = spNode.object->m_pkParent;
    bool skinned = spNode.object->bSkinned;
    apSaveGameBuffer->SaveData(&skinned, 1);
    BSSaveGameAVObject_BGSSaveGameBuffer_NiAVObject_bool_bool_u_int(apSaveGameBuffer, pParent, true, true, 0);
    unsigned int nodeCount = 0;
    unsigned int childCount = spNode.object->m_kChildren.m_usSize;
    for (unsigned int i = 0; i < childCount; ++i) {
      NiAVObject *pChild = spNode.object->m_kChildren.m_pBase[i];
      if (pChild && pChild->GetRTTI() == &NiNode_ms_RTTI)
        ++nodeCount;
    }
    apSaveGameBuffer->SaveData(&nodeCount, 4);
    ++nodes;
  }
  apSaveGameBuffer->SaveVariableSizedValue(nodes, nodePosition);
}
}   // namespace ns_BGSDecalManager_SaveAllDecals

// @f4 0x140183be0
namespace ns_lambda_b048149b_operator_call {
extern long NiRefObject_ms_uiObjects;
extern const void* BSTempEffectScreenSpaceDecal_ms_RTTI;

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct __declspec(align(16)) NiPoint3A
{
    float x;
    float y;
    float z;
    float pad;
};

struct __declspec(align(16)) NiMatrix3
{
    NiPoint3A row0;
    NiPoint3A row1;
    NiPoint3A row2;
};

class NiBound
{
public:
    NiPoint3 center;
    float radius;
};

class NiRefObject
{
public:
    long m_uiRefCount;

    virtual ~NiRefObject()
    {
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    }
};

class BSMultiBound;

class BSMultiBoundShape : public NiRefObject
{
public:
    enum BSMBIntersectResult
    {
        kNoIntersect = 0
    };

    uint32_t m_eCullResult;
    uint32_t m_pad14;
    uint64_t m_pad18;

    BSMultiBoundShape();
    virtual ~BSMultiBoundShape() {}
};

class BSMultiBoundOBB : public BSMultiBoundShape
{
public:
    NiPoint3A m_kCenter;
    NiPoint3A m_kSize;
    NiMatrix3 m_kRotation;

    BSMultiBoundOBB(const NiPoint3& center, const NiPoint3& size, const NiMatrix3& rotation)
    {
        m_kCenter.x = center.x;
        m_kCenter.y = center.y;
        m_kCenter.z = center.z;
        m_kSize.x = size.x;
        m_kSize.y = size.y;
        m_kSize.z = size.z;
        m_kRotation = rotation;
    }

    virtual ~BSMultiBoundOBB() {}
    virtual BSMBIntersectResult CheckBound(const BSMultiBound& bound) const;
    virtual BSMBIntersectResult CheckBound(const NiBound& bound) const;
};

struct __declspec(align(16)) BSDFDecal
{
    void* vftable;
    uint64_t refCount;
    uint64_t textureSlot0;
    uint64_t textureSlot1;
    uint64_t textureSlot2;
    uint64_t textureSlot3;
    uint64_t textureSlot4;
    uint64_t textureSlot5;
    uint64_t textureSlot6;
    uint64_t textureSlot7;
    uint64_t decalFlags;
    uint64_t decalState;
    void* spDynamicObject;
    void* pMultiBound;
    NiMatrix3 kProjection;
    NiPoint3 kOrigin;
    float originPad;
    float fDecalWidth;
    float fDecalHeight;
    float fDecalDepth;
};

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;

    uint64_t refCount;
    uint64_t lifetime;
    uint64_t cellPtr;
    uint64_t ageAndState;
    uint64_t flags;
    uint64_t ownerData;
    BSDFDecal* spDecal;
};

struct NiAVObject
{
    void* vftable;
    uint64_t refCount;
    uint64_t objectName;
    uint64_t controllers;
    uint64_t extraData;
    uint64_t extraDataCount;
    void* parentNode;
    uint64_t collisionObject;
    uint64_t localTransform0;
    uint64_t localTransform1;
    uint64_t localTransform2;
    uint64_t localTransform3;
    uint64_t localTransform4;
    uint64_t localTransform5;
    uint64_t worldTransform0;
    uint64_t worldTransform1;
    uint64_t worldTransform2;
    uint64_t worldTransform3;
    uint64_t worldTransform4;
    uint64_t worldTransform5;
    uint64_t worldTransform6;
    uint64_t worldTransform7;
    NiBound m_kWorldBound;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

struct DecalRemoveFunctor
{
    const BSMultiBound* pMultiBound;
    const NiAVObject* pObject;

    BSContainer::ForEachResult lambda_b048149b_operator_call(BSTempEffect* peffect, bool& abRemove) const;
};

// src: PC_PDB_2019 0x140183be0
BSContainer::ForEachResult DecalRemoveFunctor::lambda_b048149b_operator_call(BSTempEffect* peffect, bool& abRemove) const
{
    if (peffect && peffect->GetRTTI() == &BSTempEffectScreenSpaceDecal_ms_RTTI)
    {
        BSDFDecal* decal = peffect->spDecal;
        if (decal && !decal->spDynamicObject)
        {
            BSMultiBoundOBB decalObb(
                decal->kOrigin,
                NiPoint3(decal->fDecalWidth * 0.5f, decal->fDecalHeight * 0.5f, decal->fDecalDepth * 0.5f),
                decal->kProjection);

            BSMultiBoundShape::BSMBIntersectResult res;
            if (pMultiBound)
                res = decalObb.CheckBound(*pMultiBound);
            else
                res = decalObb.CheckBound(pObject->m_kWorldBound);

            if (res != BSMultiBoundShape::kNoIntersect)
                abRemove = true;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_b048149b_operator_call

// @f4 0x140184280
namespace ns_BSTArray_ConditionalRemove_RemoveTempDecalNodeFunctor_bool {
class BSTempEffect;
template <class T> class NiPointer;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

};

class NiNode;

class NiAVObject : public NiRefObject
{
public:
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void DetachChild(NiAVObject* apChild);

    char pad10[0x18];
    NiNode* pParent;
};

class NiNode : public NiAVObject
{
};

class BSFadeNode : public NiNode
{
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* apObject);
    bool UpdateGeomArray(unsigned int auiFlags);

    char pad30[0xd8];
    unsigned long long uiFlags;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BGSDecalNode : public NiNode
{
public:
    void RemoveTempDecals(bool abForce);   // BGSDecalNode::RemoveFromDecalList (no decorated name in the shared map)

    char pad30[0x110];
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> DecalA;
};

namespace
{
// Detaches a temporary decal node that has no decals left (src: PC_PDB_2019 functor name; body from the game's code).
struct RemoveTempDecalNodeFunctor
{
    BSContainer::ForEachResult operator()(NiPointer<BGSDecalNode>& arspNode, bool& abShouldDelete) const
    {
        if (arspNode)
        {
            if (arspNode->pParent)
            {
                arspNode->RemoveTempDecals(false);
                if (arspNode->DecalA.size == 0)
                {
                    NiPointer<BSFadeNode> spFadeNode(BSFadeNode::FindParentFadeNode(arspNode));
                    arspNode->pParent->DetachChild(arspNode);
                    if (spFadeNode)
                    {
                        spFadeNode->uiFlags &= ~0x40000000ull;
                        spFadeNode->UpdateGeomArray(0xFFFFFFFF);
                    }
                    abShouldDelete = true;
                }
            }
            else
            {
                abShouldDelete = true;
            }
        }
        return BSContainer::kContinue;
    }
};
}

// src: PC_PDB_2019 0x140184280
template void BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::ConditionalRemove<const RemoveTempDecalNodeFunctor>(
    const RemoveTempDecalNodeFunctor& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_RemoveTempDecalNodeFunctor_bool

// @f4 0x140184460
namespace ns_BSTArray_ConditionalRemove_lambda_1a4c5243_bool {
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct bhkBlendCollisionObject;
struct bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
struct bhkNiCollisionObject;
struct bhkRigidBody;

class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual NiRTTI const * GetRTTI() const;
    virtual NiNode const * IsNode() const;
    virtual NiNode * IsNode();
    virtual NiSwitchNode * IsSwitchNode();
    virtual BSFadeNode * IsFadeNode();
    virtual BSMultiBoundNode * IsMultiBoundNode();
    virtual BSGeometry * IsGeometry();
    virtual NiTriStrips * IsTriStrips();
    virtual BSTriShape * IsTriShape();
    virtual BSDynamicTriShape * IsDynamicTriShape();
    virtual BSSegmentedTriShape * IsSegmentedTriShape();
    virtual BSSubIndexTriShape * IsSubIndexTriShape();
    virtual NiGeometry * IsNiGeometry();
    virtual NiTriBasedGeom * IsNiTriBasedGeom();
    virtual NiTriShape * IsNiTriShape();
    virtual NiParticles * IsParticlesGeom();
    virtual NiParticleSystem * IsParticleSystem();
    virtual BSLines * IsLinesGeom();
    virtual NiLight * IsLight();
    virtual bhkNiCollisionObject * IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject * IsBhkBlendCollisionObject();
    virtual bhkRigidBody * IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint * IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject * IsbhkNPCollisionObject();
    virtual NiObject * CreateClone(NiCloningProcess & __formal);
    virtual void LinkObject(NiStream & __formal);
    virtual void unresolved_vfunc_28();
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream & __formal);
    virtual bool IsEqual(NiObject * pObject);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void PostLinkObject(NiStream & __formal);
    virtual NiRTTI const * GetStreamableRTTI() const;
    virtual void SetGroup(NiObjectGroup * __formal);
    virtual NiObjectGroup * GetGroup() const;
    virtual NiControllerManager * IsNiControllerManager();
    virtual void unresolved_vfunc_39();
};
class NiAVObject;
class TESObjectCELL;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
enum TEMP_EFFECT_TYPE { TEMP_EFFECT_PARTICLE = 4 };

// src: PC_PDB_2019 0x140f15030
class BSTempEffect : public NiObject {
public:
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual bool Update(float);
    virtual NiAVObject* Get3D() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual TEMP_EFFECT_TYPE GetType() const;

    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    unsigned uiEffectID;
};

class NiAVObject : public NiObject {
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void unresolved_vfunc_44();
    virtual void SetAppCulled(bool);
};

template<class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* object) : m_pObject(object) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

class NiPoint4 { public: float x, y, z, w; };
class NiMatrix3 { public: NiPoint4 m_pEntry[3]; };
class BGSParticleObjectCloneTask;
class BSTempEffectParticle : public BSTempEffect {
public:
    NiPointer<NiAVObject> spParticleObject;
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;
    void* ModelHandle;
    NiPointer<NiNode> spParentNode;
    NiMatrix3 Rotation;
    NiPoint3 Position;
    float fScale;
    unsigned uiFlags;
    NiPointer<NiAVObject> spFollowObject;
};

extern "C" char BSTempEffectScreenSpaceDecal_ms_RTTI[];   // the RTTI object of the decal temp effect

namespace BSContainer { enum ForEachResult { Stop, Continue, SkipChildren }; }

// The decal manager's lambda: flags decal temp effects owned by the given cell.
struct RemoveDecalsInCell
{
    TESObjectCELL* const& rpCell;
    BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& arEffect, bool& abRemove) const
    {
        BSTempEffect* pEffect = arEffect.m_pObject;
        if (pEffect && pEffect->GetRTTI() == reinterpret_cast<const NiRTTI*>(BSTempEffectScreenSpaceDecal_ms_RTTI) && pEffect->pCell == rpCell)
            abRemove = true;
        return BSContainer::Continue;
    }
};

template<class T> class BSTArrayConstIterator {
public:
    const T* pCurrent;
    // src: PDB 1.10.155, destructor at 0x140185e50
    ~BSTArrayConstIterator() {}
    explicit BSTArrayConstIterator(const T* p) : pCurrent(p) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
};

template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    // src: PDB 1.10.155, destructor at 0x140185e80
    ~BSTArrayIterator() {}
    explicit BSTArrayIterator(T* p) : BSTArrayConstIterator<T>(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
    const BSTArrayIterator& operator=(const BSTArrayIterator& other) {
        pCurrent = other.pCurrent;
        return *this;
    }
    T& operator*() const { return *const_cast<T*>(pCurrent); }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    T* buffer() { return static_cast<T*>(data); }
    iterator at(unsigned index) {
        if (size == 0)
            return iterator(0);
        return iterator(buffer() + index);
    }
    iterator begin() { return iterator(size == 0 ? 0 : buffer()); }
    iterator end() { return iterator(size == 0 ? 0 : buffer() + size); }
    void Remove(unsigned index, unsigned count);
    iterator RemoveAt(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        Remove(index, 1);
        return at(index);
    }
    iterator RemoveFast(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        unsigned tail = size - index - 1;
        unsigned count = tail < 1 ? tail : 1;
        buffer()[index].~T();
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
        return at(index);
    }
    template<class Predicate> void BSTArray_ConditionalRemove_lambda_1a4c5243_bool(const Predicate&, bool);
};

// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ConditionalRemove<lambda_1a4c5243953402da975abf251f5e1129> (same body as 0x140184bd0)
// src: PC_PDB_2019 0x140184460
template<> template<>
void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::BSTArray_ConditionalRemove_lambda_1a4c5243_bool(
    const RemoveDecalsInCell& aFunctor, bool abRemoveFast) {
    iterator curr = begin();
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (result == BSContainer::Continue && curr != end()) {
        bool remove = false;
        result = aFunctor(*curr, remove);
        if (remove) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        } else {
            ++curr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_1a4c5243_bool

// @f4 0x1401845f0
namespace ns_BSTArray_ConditionalRemove_lambda_5b5d2d1a_bool {
// BSTArray<BGSDecalEmitter*,BSTArrayHeapAllocator>::ConditionalRemove over the cell test of
// BGSDecalManager::RemoveAllDecalsFromCell: every emitter whose particle effect belongs to the cell
// being unloaded loses its back pointer, is deleted, and is dropped from the array.
// src: PC_PDB_2019 0x1401845f0


class TESObjectCELL;
class BGSImpactData;
class BGSDecalEmitter;
class BGSParticleObjectCloneTask;

// Gamebryo's reference-counted base (after CommonLibF4 NiRefObject.h).  src: RTTI (vtable)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pPrevious = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class NiObject : public NiRefObject {
};

class NiAVObject : public NiObject {
};

class NiNode : public NiAVObject {
};

// src: PC_PDB_2019 NiMatrix3 / NiPoint3 / NiTransform
class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

class NiTransform {
public:
    NiMatrix3 Rotate;
    NiPoint3 Translate;
    float fScale;
};

class BSSoundHandle {
public:
    uint32_t uiID;
    bool bAssumeSuccess;
};

// src: PC_PDB_2019 BSTempEffect
class BSTempEffect : public NiObject {
public:
    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    uint32_t uiEffectID;
};

// src: PC_PDB_2019 BSTempEffectParticle
class BSTempEffectParticle : public BSTempEffect {
public:
    NiPointer<NiAVObject> spParticleObject;
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;
    void* ModelHandle;
    NiPointer<NiNode> spParentNode;
    NiMatrix3 Rotation;
    NiPoint3 Position;
    float fScale;
    uint32_t uiFlags;
    NiPointer<NiAVObject> spFollowObject;
    NiTransform kFollowOffset;
    BGSImpactData* pDecalImpactData;
    BGSDecalEmitter* pDecalEmitter;
    BSSoundHandle Sound1;
    BSSoundHandle Sound2;
};

// src: PC_PDB_2019 BGSDecalEmitter
class BGSDecalEmitter {
public:
    ~BGSDecalEmitter() { spParticleData = 0; }

    int iDecalsToEmit;
    bool bFinished;
    BGSImpactData* pDecalImpactData;
    NiPointer<BSTempEffectParticle> spParticleData;
};

// The game's allocator singleton: its buffer and the fence its initialisation state is read from.
class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* auiInitFence);
    friend struct DecalEmitterCellTest;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// The predicate of BGSDecalManager::RemoveAllDecalsFromCell over its emitter array: the cell is held by
// reference, as the captured parameter.  src: lambda_5b5d2d1a_operator_call (the predicate's own out-of-line body)
struct DecalEmitterCellTest {
    BSContainer::ForEachResult operator()(BGSDecalEmitter* apEmitter, bool& abRemove) const
    {
        if (apEmitter != 0) {
            BSTempEffectParticle* pParticle = apEmitter->spParticleData.m_pObject;
            if (pParticle != 0 && pParticle->pCell == pCell) {
                pParticle->pDecalEmitter = 0;
                apEmitter->~BGSDecalEmitter();
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(apEmitter, false);
                abRemove = true;
            }
        }
        return BSContainer::kContinue;
    }

    TESObjectCELL*& pCell;
};

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() {}
    BSTArrayIterator(T* apItem) : m_pItem(apItem) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& aOther) const { return m_pItem != aOther.m_pItem; }
    T& operator*() const { return *m_pItem; }
    BSTArrayIterator& operator++()
    {
        ++m_pItem;
        return *this;
    }

    T* m_pItem;
};

// The engine's dynamic array over the shared base types.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;

    Iterator QItemPtr(uint32_t auiIndex)
    {
        if (size == 0)
            return Iterator(0);
        return Iterator(static_cast<T*>(this->data) + auiIndex);
    }
    Iterator QBegin() { return QItemPtr(0); }
    Iterator QEnd() { return QItemPtr(size); }

    void Clear(bool abFreeMemory)
    {
        if (this->data != 0) {
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

    void Remove(const Iterator& arPos, uint32_t auiCount, Iterator& arNext)
    {
        uint32_t auiIndex = static_cast<uint32_t>(arPos.m_pItem - static_cast<T*>(this->data));
        if (size == auiCount) {
            Clear(false);
        } else {
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
        if (size == 0)
            arNext.m_pItem = 0;
        else
            arNext.m_pItem = static_cast<T*>(this->data) + auiIndex;
    }

    void RemoveFast(const Iterator& arPos, uint32_t auiCount, Iterator& arNext)
    {
        uint32_t auiIndex = static_cast<uint32_t>(arPos.m_pItem - static_cast<T*>(this->data));
        uint32_t uiMove = auiCount;
        if (size - auiIndex - auiCount < uiMove)
            uiMove = size - auiIndex - auiCount;
        MoveItems(this->data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
        if (size == 0)
            arNext.m_pItem = 0;
        else
            arNext.m_pItem = static_cast<T*>(this->data) + auiIndex;
    }

    struct Cur {
        Cur(const Iterator& aStart) : it(aStart) {}
        Iterator it;
    };

    struct Next {
        Iterator fast;
        Iterator ordered;
    };

    void ConditionalRemove(const DecalEmitterCellTest& aFunctor, bool abRemoveFast);
};

template <class T, class Allocator>
void BSTArray<T, Allocator>::ConditionalRemove(const DecalEmitterCellTest& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    typename BSTArray<T, Allocator>::Cur kCur(QBegin());
    typename BSTArray<T, Allocator>::Next kNext;
    bool bRemove = false;
    while (kCur.it != QEnd() && eResult == BSContainer::kContinue) {
        bRemove = false;
        eResult = aFunctor(*kCur.it, bRemove);
        if (bRemove) {
            if (abRemoveFast) {
                RemoveFast(kCur.it, 1, kNext.fast);
                kCur.it = kNext.fast;
            } else {
                Remove(kCur.it, 1, kNext.ordered);
                kCur.it = kNext.ordered;
            }
        } else {
            ++kCur.it;
        }
    }
}

template void BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>::ConditionalRemove(
    const DecalEmitterCellTest& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_5b5d2d1a_bool

// @f4 0x140184a00
namespace ns_BSTArray_ConditionalRemove_lambda_b048149b_bool {
// ForEachResult, the iterator and the Remove helpers below are reasoned names (only ConditionalRemove, Remove and
// the lambda's operator() are from the symbols).
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// Reference count at +0x08; slot 1 of the vtable frees the object when the count reaches zero.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

class BSTempEffect : public NiRefObject
{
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

    T* pObject;
};

// The engine's array template; its iterator has a destructor (the loop test keeps a flag for the end() temporary).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        ~iterator() {}
        // Guess: the assignment operator is assumed to test for self-assignment.
        iterator& operator=(const iterator& aRhs) { if (this != &aRhs) pEntry = aRhs.pEntry; return *this; }
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    iterator IteratorAt(uint32_t auiIndex) { if (size == 0) return iterator(0); return iterator(GetData() + auiIndex); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Destroys the entry and fills its place with the last one.
    void RemoveFast(uint32_t auiIndex)
    {
        uint32_t uiCount = 1;
        uint32_t uiAfter = size - auiIndex - 1;
        if (uiAfter < uiCount)
            uiCount = uiAfter;
        GetData()[auiIndex].~T();
        MoveItems(this->data, auiIndex, size - uiCount, uiCount, sizeof(T));
        --size;
    }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveFast(uiIndex);
        return IteratorAt(uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// Stands in for the decal manager's lambda (its type has no source name); its operator() is not inlined here.
struct DecalRemoveTest;
BSContainer::ForEachResult lambda_b048149b_operator_call(const DecalRemoveTest* apThis, BSTempEffect* apEffect, bool& abRemove);

struct DecalRemoveTest
{
    BSContainer::ForEachResult operator()(BSTempEffect* apEffect, bool& abRemove) const { return lambda_b048149b_operator_call(this, apEffect, abRemove); }
};

// src: PC_PDB_2019 0x140184a00
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator curr = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (curr != end() && eResult == BSContainer::Continue)
    {
        // Guess: the raw pointer is read into a local before the flag is cleared; the original line is not known.
        BSTempEffect* pItem = *curr;
        bool bshouldDelete = false;
        eResult = aFunctor(pItem, bshouldDelete);
        if (bshouldDelete)
        {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        }
        else
        {
            ++curr;
        }
    }
}

template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ConditionalRemove<DecalRemoveTest>(const DecalRemoveTest& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_b048149b_bool

// @f4 0x140184bd0
namespace ns_BSTArray_ConditionalRemove_lambda_c8617226_bool {
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct bhkBlendCollisionObject;
struct bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
struct bhkNiCollisionObject;
struct bhkRigidBody;

class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual NiRTTI const * GetRTTI() const;
    virtual NiNode const * IsNode() const;
    virtual NiNode * IsNode();
    virtual NiSwitchNode * IsSwitchNode();
    virtual BSFadeNode * IsFadeNode();
    virtual BSMultiBoundNode * IsMultiBoundNode();
    virtual BSGeometry * IsGeometry();
    virtual NiTriStrips * IsTriStrips();
    virtual BSTriShape * IsTriShape();
    virtual BSDynamicTriShape * IsDynamicTriShape();
    virtual BSSegmentedTriShape * IsSegmentedTriShape();
    virtual BSSubIndexTriShape * IsSubIndexTriShape();
    virtual NiGeometry * IsNiGeometry();
    virtual NiTriBasedGeom * IsNiTriBasedGeom();
    virtual NiTriShape * IsNiTriShape();
    virtual NiParticles * IsParticlesGeom();
    virtual NiParticleSystem * IsParticleSystem();
    virtual BSLines * IsLinesGeom();
    virtual NiLight * IsLight();
    virtual bhkNiCollisionObject * IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject * IsBhkBlendCollisionObject();
    virtual bhkRigidBody * IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint * IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject * IsbhkNPCollisionObject();
    virtual NiObject * CreateClone(NiCloningProcess & __formal);
    virtual void LinkObject(NiStream & __formal);
    virtual void unresolved_vfunc_28();
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream & __formal);
    virtual bool IsEqual(NiObject * pObject);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void PostLinkObject(NiStream & __formal);
    virtual NiRTTI const * GetStreamableRTTI() const;
    virtual void SetGroup(NiObjectGroup * __formal);
    virtual NiObjectGroup * GetGroup() const;
    virtual NiControllerManager * IsNiControllerManager();
    virtual void unresolved_vfunc_39();
};
class NiAVObject;
class TESObjectCELL;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
enum TEMP_EFFECT_TYPE { TEMP_EFFECT_PARTICLE = 4 };

// src: PC_PDB_2019 0x140f15030
class BSTempEffect : public NiObject {
public:
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual bool Update(float);
    virtual NiAVObject* Get3D() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual TEMP_EFFECT_TYPE GetType() const;

    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    unsigned uiEffectID;
};

class NiAVObject : public NiObject {
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void unresolved_vfunc_44();
    virtual void SetAppCulled(bool);
};

template<class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* object) : m_pObject(object) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

class NiPoint4 { public: float x, y, z, w; };
class NiMatrix3 { public: NiPoint4 m_pEntry[3]; };
class BGSParticleObjectCloneTask;
class BSTempEffectParticle : public BSTempEffect {
public:
    NiPointer<NiAVObject> spParticleObject;
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;
    void* ModelHandle;
    NiPointer<NiNode> spParentNode;
    NiMatrix3 Rotation;
    NiPoint3 Position;
    float fScale;
    unsigned uiFlags;
    NiPointer<NiAVObject> spFollowObject;
};

extern "C" char BSTempEffectScreenSpaceDecal_ms_RTTI[];   // the RTTI object of the decal temp effect

namespace BSContainer { enum ForEachResult { Stop, Continue, SkipChildren }; }

// The decal manager's lambda: flags decal temp effects owned by the given cell.
struct RemoveDecalsInCell
{
    TESObjectCELL* const& rpCell;
    BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& arEffect, bool& abRemove) const
    {
        BSTempEffect* pEffect = arEffect.m_pObject;
        if (pEffect && pEffect->GetRTTI() == reinterpret_cast<const NiRTTI*>(BSTempEffectScreenSpaceDecal_ms_RTTI) && pEffect->pCell == rpCell)
            abRemove = true;
        return BSContainer::Continue;
    }
};

template<class T> class BSTArrayConstIterator {
public:
    const T* pCurrent;
    // src: PDB 1.10.155, destructor at 0x140185e50
    ~BSTArrayConstIterator() {}
    explicit BSTArrayConstIterator(const T* p) : pCurrent(p) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
};

template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    // src: PDB 1.10.155, destructor at 0x140185e80
    ~BSTArrayIterator() {}
    explicit BSTArrayIterator(T* p) : BSTArrayConstIterator<T>(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
    const BSTArrayIterator& operator=(const BSTArrayIterator& other) {
        pCurrent = other.pCurrent;
        return *this;
    }
    T& operator*() const { return *const_cast<T*>(pCurrent); }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    T* buffer() { return static_cast<T*>(data); }
    iterator at(unsigned index) {
        if (size == 0)
            return iterator(0);
        return iterator(buffer() + index);
    }
    iterator begin() { return iterator(size == 0 ? 0 : buffer()); }
    iterator end() { return iterator(size == 0 ? 0 : buffer() + size); }
    void Remove(unsigned index, unsigned count);
    iterator RemoveAt(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        Remove(index, 1);
        return at(index);
    }
    iterator RemoveFast(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        unsigned tail = size - index - 1;
        unsigned count = tail < 1 ? tail : 1;
        buffer()[index].~T();
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
        return at(index);
    }
    template<class Predicate> void BSTArray_ConditionalRemove_lambda_c8617226_bool(const Predicate&, bool);
};

// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ConditionalRemove<lambda_c8617226e8860518f994fb8>
// src: PC_PDB_2019 0x140184bd0
template<> template<>
void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::BSTArray_ConditionalRemove_lambda_c8617226_bool(
    const RemoveDecalsInCell& aFunctor, bool abRemoveFast) {
    iterator curr = begin();
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (result == BSContainer::Continue && curr != end()) {
        bool remove = false;
        result = aFunctor(*curr, remove);
        if (remove) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        } else {
            ++curr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_c8617226_bool

// @f4 0x140184dc0
namespace ns_BSTArray_ForEach_BSContainer_ArrayElementDeleter_BGSDecalEmitter {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
protected:
    static void UpdateInitState(char*,unsigned int*);
public:
    static MemoryManager& GetSingleton(){if(MemoryManager_Instance_uiinitFence!=2)UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer),&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer;}
    void Deallocate(void*,bool);
};
class NiRefObject {public: virtual ~NiRefObject();virtual void DeleteThis();long m_uiRefCount;void IncRefCount(){_InterlockedIncrement(&m_uiRefCount);}void DecRefCount(){const unsigned int count=_InterlockedDecrement(&m_uiRefCount);if(count==0)DeleteThis();}};
template<class T> class NiPointer {
    T* m_pObject;
public:
    ~NiPointer(){if(m_pObject)m_pObject->DecRefCount();}
    NiPointer& operator=(T* next){T* old=m_pObject;if(old!=next){if(next)next->IncRefCount();m_pObject=next;if(old)old->DecRefCount();}return *this;}
};
class BGSImpactData;
class BSTempEffectParticle : public NiRefObject {};
class BGSDecalEmitter {
public:
    int iDecalsToEmit;bool bFinished;BGSImpactData* pDecalImpactData;NiPointer<BSTempEffectParticle> spParticleData;
    ~BGSDecalEmitter(){spParticleData=0;}
    static void operator delete(void* memory){MemoryManager::GetSingleton().Deallocate(memory,false);}
};
namespace BSContainer {
    enum ForEachResult { Stop,Continue };
    template<class T> struct ArrayElementDeleter {ForEachResult operator()(T*& element){delete element;return Continue;}};
}
template<class T> class BSTArrayConstIterator {
protected: const T* pCurrent;
public:
    explicit BSTArrayConstIterator(const T* value=0):pCurrent(value){}
    BSTArrayConstIterator(const BSTArrayConstIterator& other):pCurrent(other.pCurrent){}
    ~BSTArrayConstIterator() {}
    const T& operator*()const{return *pCurrent;}
    BSTArrayConstIterator& operator++(){++pCurrent;return *this;}
    bool operator!=(const T* last)const{return pCurrent!=last;}
};
template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* value=0):BSTArrayConstIterator<T>(value){}
    BSTArrayIterator(const BSTArrayIterator& other):BSTArrayConstIterator<T>(other){}
    ~BSTArrayIterator() {}
    T& operator*()const{return const_cast<T&>(*this->pCurrent);}
    BSTArrayIterator& operator++(){++this->pCurrent;return *this;}
};
namespace BSContainer {
template<class Iterator,class End,class Functor> ForEachResult ForEach(Iterator& current,const End& end,Functor& functor) {
    for(;current!=end;++current) if(functor(*current)==Stop)return Stop;
    return Continue;
}
}
template<class T,class Allocator> class BSTArray : public Allocator,public BSTArrayBase {
public:
    BSTArrayIterator<T> begin(){return BSTArrayIterator<T>(size==0?0:static_cast<T*>(data));}
    T* EndPointer(){if(size==0)return 0;return static_cast<T*>(data)+size;}
    template<class Functor> BSContainer::ForEachResult ForEach(Functor& functor);
};
// src: PC_PDB_2019 0x140184dc0
template<> template<> BSContainer::ForEachResult BSTArray<BGSDecalEmitter*,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSDecalEmitter> >(BSContainer::ArrayElementDeleter<BGSDecalEmitter>& functor) {
    auto current=begin();
    const auto last=EndPointer();
    return BSContainer::ForEach(current,last,functor);
}
}   // namespace ns_BSTArray_ForEach_BSContainer_ArrayElementDeleter_BGSDecalEmitter

// @f4 0x140187a00
namespace ns_BSTempEffectScreenSpaceDecal_LoadGame {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class TESObjectCELL : public TESForm {};
class NiAVObject : public NiRefObject {};
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion() const;
    bool LoadFormID(unsigned &);
    void LoadDataEndian(void *, unsigned, unsigned);
    void LoadData(NiMatrix3 *, unsigned);
    void LoadData(NiPoint3A *, unsigned);
    template<class T> void Read(T &data) { LoadDataEndian(&data, sizeof(T), sizeof(T)); }
};
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern bool BSLoadGameAVObject(BGSLoadGameBuffer *, NiAVObject *&, bool, bool);
template<class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer(T *p = 0) : m_pObject(p) { if (p) p->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    void operator=(T *p) {
        T *old = m_pObject;
        if (old != p) {
            if (p) p->IncRefCount();
            m_pObject = p;
            if (old) old->DecRefCount();
        }
    }
    T *operator->() const { return m_pObject; }
};

struct BSSafeSleep {
    unsigned uiCount;
    BSSafeSleep() : uiCount(0) {}
    void Wait() {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else
            Sleep(1);
    }
};
struct BSSimpleSpinLock {
    volatile long iLock;
    void Lock() {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(&iLock, 1, 0))
            sleeper.Wait();
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }
};
struct BSSimpleAutoLock {
    BSSimpleSpinLock *pLock;
    BSSimpleAutoLock(BSSimpleSpinLock &arLock) : pLock(&arLock) { pLock->Lock(); }
    ~BSSimpleAutoLock() {
        if (pLock)
            pLock->Unlock();
    }
};
namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
struct EntryBase { unsigned ids[3]; unsigned state; void *data; EntryBase *pNext; };
class EntryDBBaseUtil { public: static bool ReleaseEntryAction(EntryBase *); };
template<class T> class EntryDB;
template<class T, class DB> struct EntryDBTraits { struct CArgs; };
template<class T, class Args> class Entry : public EntryBase {};
typedef EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits,TextureDB>::CArgs> TextureEntry;
struct EntryQueue {
    BSSimpleSpinLock Lock;
    EntryBase *pHead, **ppTail;
    void push(EntryBase *entry) {
        BSSimpleAutoLock guard(Lock);
        *ppTail = entry;
        ppTail = &entry->pNext;
    }
};
template<> class EntryDB<BSTextureDB::DBTraits> {
public:
    char cache[0x22700];
    EntryQueue releaseQueue[64];
    volatile unsigned step;
    void pushAbsolute(EntryBase *entry, unsigned index) { releaseQueue[index % 64].push(entry); }
    void release(EntryBase *entry) { pushAbsolute(entry, step + 63); }
};
}
extern BSResource::TextureDB *BSTSingletonSDMBase_pinstanceS_23;
namespace BSResource {
template<class T, class DB> class RHandleType {
public:
    T *pEntry;
    RHandleType() : pEntry(0) {}
    ~RHandleType() {
        T *entry = pEntry;
        if (entry) {
            DB *db = BSTSingletonSDMBase_pinstanceS_23;
            if (EntryDBBaseUtil::ReleaseEntryAction(entry))
                db->release(entry);
        }
    }
};
typedef RHandleType<TextureEntry,TextureDB> TextureHandle;
struct FileID { unsigned file, ext; FileID(unsigned, unsigned); };
struct ID : FileID {
    unsigned dir;
    ID(unsigned d, unsigned f, unsigned e) : FileID(f,e), dir(d) {}
};
}
extern int BSTextureDB_Request_BSTextureDB_2(const BSResource::ID &, BSResource::TextureHandle &, bool, unsigned, unsigned, bool, bool, bool);
namespace BSDeferredDecal {
class BSDFDecal : public NiRefObject {
public:
    BSResource::TextureHandle hTextureHandles[10];
    NiPointer<NiAVObject> spDynamicObject;
    void *pMultibound;
    NiMatrix3 kProjection;
    NiPoint3A kOrigin;
    float fDecalWidth, fDecalHeight, fDecalDepth, fParallaxOcclusionScale, fAlpha;
    unsigned short uiStencilRef;
    unsigned char ucSubTex, maxParralaxOcclusionSteps;
    bool bMultiplicative, bUseGBufferNormals, bIsFirstInstance, bIntersectFrustrum, bParallaxOcclusionShadows;
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size,16,true); }
    BSDFDecal(const NiPoint3 &, const NiMatrix3 &, float, float, float,
              BSResource::TextureHandle *const, unsigned char, unsigned short, NiAVObject *,
              float, bool, unsigned char);
};
}
class ShadowSceneNode { public: void AddDecal(BSDeferredDecal::BSDFDecal *); };
extern ShadowSceneNode *BSShaderManager_St;
class BSTempEffect : public NiRefObject {
public:
    float fLifetime;
    TESObjectCELL *pCell;
    float fAge;
    bool bInitialized;
    unsigned uiEffectID;
    virtual void LoadGame(BGSLoadGameBuffer *);
};
namespace {
class BSTempEffectScreenSpaceDecal : public BSTempEffect {
public:
    bool bPermanent;
    NiPointer<BSDeferredDecal::BSDFDecal> spDecal;
    virtual void LoadGame(BGSLoadGameBuffer *);
};
}

// src: PC_PDB_2019 0x140187a00
void BSTempEffectScreenSpaceDecal::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    BSTempEffect::LoadGame(apLoadGameBuffer);
    unsigned cellID = 0;
    apLoadGameBuffer->LoadFormID(cellID);
    TESObjectCELL *cell = dynamic_cast<TESObjectCELL *>(TESForm_GetFormByNumericID(cellID));
    pCell = cell;
    apLoadGameBuffer->Read(bPermanent);
    BSResource::TextureHandle htextureHandles[10];
    for (unsigned i = 0; i < 10; ++i) {
        bool validTexture;
        apLoadGameBuffer->Read(validTexture);
        if (validTexture) {
            unsigned dir, file, ext, loadLevel;
            bool isSRGB, isCubeMap;
            apLoadGameBuffer->Read(dir);
            apLoadGameBuffer->Read(file);
            apLoadGameBuffer->Read(ext);
            apLoadGameBuffer->Read(loadLevel);
            apLoadGameBuffer->Read(isSRGB);
            apLoadGameBuffer->Read(isCubeMap);
            BSResource::ID resource(dir,file,ext);
            BSTextureDB_Request_BSTextureDB_2(resource,htextureHandles[i],isCubeMap,loadLevel,0,false,isSRGB,true);
        }
    }
    NiMatrix3 projection;
    __declspec(align(16)) NiPoint3A origin;
    float decalWidth = 0, decalHeight = 0, decalDepth = 0;
    unsigned char subTex = 0;
    unsigned short stencilRef = 0;
    float alpha = 0;
    bool multiplicative = false, useGBufferNormals = true, isFirstInstance = false;
    bool intersectFrustrum = false, parralaxOcclusionShadows = true;
    float parallaxOcclusionScale = 0;
    unsigned char parallaxOcclusionMaxSteps = 72;
    bool isValidDecal;
    apLoadGameBuffer->Read(isValidDecal);
    if (isValidDecal) {
        bool hasCell = cell != 0;
        apLoadGameBuffer->LoadData(&projection,sizeof(projection));
        apLoadGameBuffer->LoadData(&origin,sizeof(origin));
        NiPointer<NiAVObject> object;
        NiAVObject *node = 0;
        BSLoadGameAVObject(apLoadGameBuffer,node,true,true);
        object = node;
        apLoadGameBuffer->Read(decalWidth);
        apLoadGameBuffer->Read(decalHeight);
        apLoadGameBuffer->Read(decalDepth);
        apLoadGameBuffer->Read(subTex);
        apLoadGameBuffer->Read(stencilRef);
        apLoadGameBuffer->Read(alpha);
        apLoadGameBuffer->Read(multiplicative);
        if (apLoadGameBuffer->GetVersion() >= 44)
            apLoadGameBuffer->Read(useGBufferNormals);
        else {
            bool dummy;
            apLoadGameBuffer->Read(dummy);
        }
        apLoadGameBuffer->Read(isFirstInstance);
        apLoadGameBuffer->Read(intersectFrustrum);
        apLoadGameBuffer->Read(parralaxOcclusionShadows);
        apLoadGameBuffer->Read(parallaxOcclusionScale);
        apLoadGameBuffer->Read(parallaxOcclusionMaxSteps);
        if (hasCell) {
            spDecal = new BSDeferredDecal::BSDFDecal(origin,projection,decalWidth,decalHeight,decalDepth,
                htextureHandles,subTex,stencilRef,object.m_pObject,parallaxOcclusionScale,
                parralaxOcclusionShadows,parallaxOcclusionMaxSteps);
            spDecal->fAlpha = alpha;
            spDecal->bMultiplicative = multiplicative;
            spDecal->bUseGBufferNormals = useGBufferNormals;
            spDecal->bIsFirstInstance = isFirstInstance;
            spDecal->bIntersectFrustrum = intersectFrustrum;
            BSShaderManager_St->AddDecal(spDecal.m_pObject);
        }
    }
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_LoadGame

// @f4 0x1429adef0
namespace ns_init_fSprayDecalsDistance {
// src: PC_PDB_2019 0x1429adef0: fSprayDecalsDistance. One definition, two functions: its dynamic initializer 0x1429adef0 and its atexit
// destructor 0x142b58d00.
SettingT<GameSettingCollection> fSprayDecalsDistance("fSprayDecalsDistance", 64.0f);
}   // namespace ns_init_fSprayDecalsDistance

// @f4 0x1429adfd0
namespace ns_init_iSprayDecalsDebug {
// src: PC_PDB_2019 0x1429adfd0: iSprayDecalsDebug. One definition, two functions: its dynamic initializer 0x1429adfd0 and its atexit
// destructor 0x142b58d80.
SettingT<GameSettingCollection> iSprayDecalsDebug("iSprayDecalsDebug", 0);
}   // namespace ns_init_iSprayDecalsDebug

// @f4 0x142b58d00
namespace ns_atexit_fSprayDecalsDistance {
// src: PC_PDB_2019 0x1429adef0: fSprayDecalsDistance. One definition, two functions: its dynamic initializer 0x1429adef0 and its atexit
// destructor 0x142b58d00.
SettingT<GameSettingCollection> fSprayDecalsDistance("fSprayDecalsDistance", 64.0f);
}   // namespace ns_atexit_fSprayDecalsDistance

// @f4 0x142b58d40
namespace ns_atexit_fSprayDecalsGravity {
// src: PC_PDB_2019 0x1429adf60: fSprayDecalsGravity. One definition, two functions: its dynamic initializer 0x1429adf60 and its atexit
// destructor 0x142b58d40.
SettingT<GameSettingCollection> fSprayDecalsGravity("fSprayDecalsGravity", 128.0f);
}   // namespace ns_atexit_fSprayDecalsGravity

// @f4 0x142b58d80
namespace ns_atexit_iSprayDecalsDebug {
// src: PC_PDB_2019 0x1429adfd0: iSprayDecalsDebug. One definition, two functions: its dynamic initializer 0x1429adfd0 and its atexit
// destructor 0x142b58d80.
SettingT<GameSettingCollection> iSprayDecalsDebug("iSprayDecalsDebug", 0);
}   // namespace ns_atexit_iSprayDecalsDebug
