// Functions of bsshader/BSLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <DirectXMath.h>
#include <new>

// @f4 0x14285b250
namespace ns_BSLight_RemoveLightFromRoomAndPortals {
template <class T>
struct SceneLinks : BSTArrayHeapAllocator, BSTArrayBase {
    int find(T* item) const {
        int index = -1;
        for (unsigned i = 0; i < size && index == -1; ++i)
            if (static_cast<T**>(data)[i] == item)
                index = i;
        return index;
    }
    void removeAt(unsigned index) {
        unsigned remaining = size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        MoveItems(data, index, size - moved, moved, sizeof(T*));
        --size;
    }
};

struct SceneGroup;
struct SceneMember;
struct SceneOwner {
    char sceneState[0xf0];
    SceneLinks<SceneGroup> groups;
    SceneLinks<SceneMember> members;
};
struct SceneObject {
    char objectState[0x140];
    SceneLinks<SceneOwner> owners;
};
struct SceneMember {
    char memberState[0x140];
    SceneObject* object;
};
struct SceneLink {
    SceneLink* next;
    SceneLink* previous;
    SceneMember* member;
};
struct SceneGroup {
    char groupState[0x150];
    SceneLink* first;
    char listState[0x40];
    SceneLinks<SceneOwner> owners;
};
struct SceneFilter;
void* BSPortalGraphEntry_GetVisibilityFromMap(SceneFilter*, SceneObject*);

void BSLight_RemoveLightFromRoomAndPortals(SceneOwner* owner, SceneFilter* filter, SceneGroup* group)
{
    int ownerIndex = group->owners.find(owner);
    if (ownerIndex != -1)
        group->owners.removeAt(ownerIndex);
    int groupIndex = owner->groups.find(group);
    if (groupIndex != -1)
        owner->groups.removeAt(groupIndex);
    SceneLink* link = group->first;
    while (link) {
        SceneMember*& value = link->member;
        link = link->next;
        SceneMember* member = value;
        if (member && (!filter || !BSPortalGraphEntry_GetVisibilityFromMap(filter, member->object))) {
            int objectOwnerIndex = member->object->owners.find(owner);
            if (objectOwnerIndex != -1)
                member->object->owners.removeAt(objectOwnerIndex);
            int memberIndex = owner->members.find(member);
            if (memberIndex != -1)
                owner->members.removeAt(memberIndex);
        }
    }
}
}   // namespace ns_BSLight_RemoveLightFromRoomAndPortals

// @f4 0x14285b4c0
namespace ns_BSLight_AddObject {
// src: reasoned 0x14285b4c0
class BSCullingProcess;
class NiGeometry_x { public: char pad[0xbc]; int vertexCount; };
class NiAVObject {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual NiGeometry_x* AsGeometry();
    char pad[0x108 - 8];
    unsigned __int64 flags;
};
class NiRefObject { public: virtual ~NiRefObject(); virtual void v1(); virtual void v2(); };
class BSLight : public NiRefObject {
public:
    virtual bool IsDisabled();
    void AddObject(NiAVObject* apAVObject, BSCullingProcess* apCullingProcess, bool abActiveOnly);
    friend void BSLight_AddObject(BSLight*, NiAVObject*, BSCullingProcess*, bool);
protected:
    void ParseObjectAddRadius(NiAVObject* apAVObject, BSCullingProcess* apCullingProcess, bool abActiveOnly);
};
void BSLight_AddObject(BSLight* self, NiAVObject* obj, BSCullingProcess* cull, bool activeOnly)
{
    if (self->IsDisabled())
        return;
    if (!obj)
        return;
    NiGeometry_x* geom = obj->AsGeometry();
    if (!geom)
        return;
    if (activeOnly) {
        unsigned __int64 f = obj->flags;
        unsigned char b42 = (unsigned char)(f >> 42) & 1;
        if (!b42) {
            unsigned char b11 = (unsigned char)(f >> 11) & 1;
            if (!b11)
                return;
        }
    }
    if (obj->flags & 1)
        return;
    if (geom->vertexCount == 0)
        return;
    self->ParseObjectAddRadius((NiAVObject*)geom, cull, activeOnly);
}
}   // namespace ns_BSLight_AddObject

// @f4 0x14285b560
namespace ns_BSLight_AddObjectCullVis {
class NiNode;
class BSFadeNode;

class NiBound {
public:
    float fData[4];
};

class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* IsNode();          // 20
    virtual void Unk05();
    virtual BSFadeNode* IsFadeNode();  // 30

    bool GetFlag(unsigned int uiBit) const { return ((m_uFlags >> uiBit) & 1) != 0; }

    char pad08[0xb0 - 0x08];
    NiBound m_kWorldBound;       // B0
    char padc0[0x108 - 0xc0];
    unsigned __int64 m_uFlags;   // 108
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* m_pBase;                  // 08
    unsigned short m_usMaxSize;  // 10
    unsigned short m_usSize;     // 12
    unsigned short m_usESize;    // 14
    unsigned short m_usGrowBy;   // 16
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiNode : public NiAVObject {
public:
    char pad110[0x120 - 0x110];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 120
};

class BSFadeNode : public NiNode {
};

class BSCullingProcess {
public:
    virtual void Unk00();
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
    virtual bool TestBaseVisibility(const NiBound& kBound);  // F8
};

class BSLight : public NiRefObject {
public:
    void AddObjectCullVis(NiAVObject* apAVObject, BSCullingProcess* apCullingProcess, bool abActiveOnly);
    void AddFadeNode(BSFadeNode* apFadeNode);
};

// src: PC_PDB_2019 0x14285b560
void BSLight::AddObjectCullVis(NiAVObject* apAVObject, BSCullingProcess* apCullingProcess, bool abActiveOnly)
{
    if (abActiveOnly && !apAVObject->GetFlag(42) && !apAVObject->GetFlag(11))
        return;
    if (!apAVObject)
        return;

    NiNode* pNode = apAVObject->IsNode();
    if (!pNode || !apCullingProcess->TestBaseVisibility(apAVObject->m_kWorldBound))
        return;

    unsigned int uiCount = pNode->m_kChildren.m_usSize;
    for (unsigned int i = 0; i < uiCount; ++i) {
        NiAVObject* pChild = pNode->m_kChildren.m_pBase[i];
        if (!pChild)
            continue;
        if (pChild->GetFlag(14)) {
            BSFadeNode* pFadeNode = pChild->IsFadeNode();
            if (pFadeNode) {
                if (apCullingProcess->TestBaseVisibility(apAVObject->m_kWorldBound))
                    AddFadeNode(pFadeNode);
                continue;
            }
        }
        AddObjectCullVis(pChild, apCullingProcess, abActiveOnly);
    }
}
}   // namespace ns_BSLight_AddObjectCullVis

// @f4 0x14285b860
namespace ns_BSLight_AddFadeNodeLocked {
extern "C" __declspec(dllimport) int __stdcall SwitchToThread();

struct Request;

struct GuardedQueue;
void BSLight_AddFadeNode(GuardedQueue* queue, Request* request);

// Queue guarded by a simple yield lock at 0x160.
struct GuardedQueue
{
    uint8_t pad000[0x160];
    long lock;  // 0x160

    void BSLight_AddFadeNodeLocked(Request* request);
};

// Runs the queue operation while holding the lock, yielding the thread while it is taken.
void GuardedQueue::BSLight_AddFadeNodeLocked(Request* request)
{
    while (_InterlockedCompareExchange(&lock, 1, 0) == 1)
        SwitchToThread();
    _mm_mfence();
    BSLight_AddFadeNode(this, request);
    lock = 0;
}
}   // namespace ns_BSLight_AddFadeNodeLocked

// @f4 0x14285b8d0
namespace ns_BSLight_RemoveObject {
class Item {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void* Get();  // slot 4
};
void BSLight_ParseObjectRemove(void* object, void* value);

// Passes the item's slot-4 value to BSLight_ParseObjectRemove when there is one.
void BSLight_RemoveObject(void* object, Item* item)
{
    if (item) {
        void* value = item->Get();
        if (value) {
            BSLight_ParseObjectRemove(object, value);
        }
    }
}
}   // namespace ns_BSLight_RemoveObject

// @f4 0x14285b910
namespace ns_BSLight_RemoveFadeNode {
// src: RTTI, the scene graph's primary inheritance chain.
class NiObject : public NiRefObject {};
class NiAVObject : public NiObject {};
class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {
    template <class T> friend class NiPointer;
};
class NiLight;

// src: PC_PDB_2019, reference-counted scene object pointer.
template <class T>
class NiPointer {
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    // src: reasoned name for initializing a lookup view.
    enum Borrowed { Borrow };
    NiPointer(T* object, Borrowed) : m_pObject(object) {}

    // Q14: Keep the pointer load in the deletion path after the reference-count update.
    ~NiPointer() throw()
    {
        if (m_pObject) {
            const long count = DecrementReference(m_pObject);
            if (count == 0)
                m_pObject->DeleteThis();
        }
    }

private:
    // src: reasoned name for the atomic reference count update.
    static long DecrementReference(T* object)
    {
        return _InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount));
    }

    T* m_pObject; // src: reasoned name for the retained object.
};

// src: PC_PDB_2019, list type and specialization in the Remove symbol.
template <class T>
class NiTPointerAllocator;
template <class T>
class NiTListItem;

template <class Allocator, class T>
class NiTListBase {
protected:
    virtual ~NiTListBase();

    // src: reasoned names for the doubly linked list state.
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;
};

template <class Allocator, class T>
class NiTPointerListBase : public NiTListBase<Allocator, T> {
public:
    // src: PC_PDB_2019 0x14285f3a0
    T Remove(const T& item) throw(); // Q14: The removal call has no exception cleanup in this build.
    T RemovePos(void*& position) throw(); // src: PC_PDB_2019 0x14285f860
};

template <class T>
class FadeNodeListT : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {
public:
    // src: PC_PDB_2019 0x14285f7b0
    void RemoveItem(BSFadeNode* node, void* position) throw()
    {
        if (!position) {
            // Q14: The scoped reference owns the node while the list reads the lookup key.
            static_assert(sizeof(T) == sizeof(position), "Lookup key must fit in the cursor storage");
            static_assert(__alignof(T) <= __alignof(void*), "Lookup key must use pointer alignment");
            const T* key = ::new (&position) T(node, T::Borrow);
            const T retainedNode(node);
            const T removed = this->Remove(*key);
        } else {
            this->RemovePos(position);
        }
    }

};

// src: PC_PDB_2019, aligned position and rotation types in BSLight.
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class NiMatrix3 {
    NiPoint3A m_aafEntry[3]; // src: reasoned name for the matrix rows.
};

// src: PC_PDB_2019, BSLight layout through FadeNodeListLock.
class BSLight : public NiRefObject {
public:
    void RemoveFadeNode(BSFadeNode* apGeom);

private:
    float fLODDimmer;
    float fLuminance;
    unsigned int usFrustumCull;
    DirectX::XMFLOAT4X4A kGoboProjection;
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    union {
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];
    };
    NiPointer<NiLight> spLight;
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
    BSSpinLock FadeNodeListLock;
};

// src: PC_PDB_2019 0x14285b910
void BSLight::RemoveFadeNode(BSFadeNode* apGeom)
{
    BSAutoLock<BSSpinLock> lock(FadeNodeListLock);
    lFadeNodeList.RemoveItem(apGeom, nullptr);
}
}   // namespace ns_BSLight_RemoveFadeNode

// @f4 0x14285bb70
namespace ns_BSLight_InitSDM {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSLight_spFadeNodeListFenceObject;
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, unsigned char);
__int64 BSFadeNode_ctor_void(__int64);
__int64 BSFixedString_ctor_char(__int64, __int64);
void NiObjectNET_SetName_NiObjectNET_2(__int64, __int64);
void BSFixedString_dtor(__int64);
}

void BSLight_InitSDM(__int64 dummy)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    __int64 result = (__int64)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1c0, 0x10, 1);
    if (result != 0) {
        result = BSFadeNode_ctor_void(result);
    }
    __int64 old = (__int64)BSLight_spFadeNodeListFenceObject;
    if (old != result) {
        __int64 prev = old;
        if (result != 0) {
            _InterlockedIncrement((long*)((char*)result + 8));
        }
        old = result;
        BSLight_spFadeNodeListFenceObject = (void*)result;
        if (prev != 0) {
            if (_InterlockedDecrement((long*)((char*)prev + 8)) == 0) {
                ((vc0*)prev)->s1();
            }
            old = (__int64)BSLight_spFadeNodeListFenceObject;
        }
    }
    __int64 temp;
    __int64 str = BSFixedString_ctor_char((__int64)&temp, (__int64)"fence");
    NiObjectNET_SetName_NiObjectNET_2(old, str);
    BSFixedString_dtor((__int64)&temp);
}
}   // namespace ns_BSLight_InitSDM

// @f4 0x14285bc30
namespace ns_BSLight_KillSDM {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* BSLight_spFadeNodeListFenceObject;

void BSLight_KillSDM()
{
	RefCounted* pObject = BSLight_spFadeNodeListFenceObject;
	if (pObject)
	{
		BSLight_spFadeNodeListFenceObject = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSLight_KillSDM

// @f4 0x14285bc60
namespace ns_BSLight_SetLight {
struct NiRTTI {
    const char* m_pcName;           // src: reasoned name from the type descriptor
    const NiRTTI* m_pkBaseRTTI;     // src: reasoned name from the base type chain
};

extern const NiRTTI NiPointLight_ms_RTTI;
extern const NiRTTI NiAmbientLight_ms_RTTI;

class NiRefObject { // src: RTTI
public:
    virtual ~NiRefObject();
    virtual void DeleteThis(); // src: reasoned name from the reference release

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount() {
        const unsigned int count = static_cast<unsigned int>(_InterlockedDecrement(&m_uiRefCount));
        if (count == 0)
            DeleteThis();
    }

private:
    volatile long m_uiRefCount; // src: reasoned name from the atomic reference count
};

template <class T>
class NiPointer { // src: PC_PDB_2019, BSLight::spLight
public:
    NiPointer& operator=(T* object) {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_pObject; // src: reasoned name from the reference assignment
};

class NiObject : public NiRefObject { // src: RTTI
public:
    virtual const NiRTTI* GetRTTI() const; // src: PC_PDB_2019, NiLight vtable slot 2

    static bool IsKindOf(const NiRTTI* type, const NiObject* object) {
        if (!object)
            return false;
        return object->IsKindOf(type);
    }

    bool IsKindOf(const NiRTTI* type) const { // src: reasoned name from the base type search
        for (const NiRTTI* current = GetRTTI(); current; current = current->m_pkBaseRTTI) {
            if (current == type)
                return true;
        }
        return false;
    }
};

class NiExtraData;
class NiTimeController;
class NiNode;

class NiObjectNET : public NiObject { // src: RTTI
    const char* m_kName;                      // src: modding community
    NiPointer<NiTimeController> m_spControllers;
    NiExtraData** m_ppkExtraData;
};

__declspec(align(16)) struct NiPoint3A { // src: PC_PDB_2019, BSLight::bPointPosition
    float x;
    float y;
    float z;

    NiPoint3A& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

struct NiMatrix3 { // src: PC_PDB_2019, BSLight::kShapeRotation
    NiPoint3A rows[3]; // src: reasoned name from the matrix layout
};

struct NiTransform { // src: modding community
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiAVObject : public NiObjectNET { // src: RTTI
public:
    NiNode* m_pkParent;     // src: modding community
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiLight : public NiAVObject {}; // src: RTTI

namespace DirectX {
__declspec(align(16)) struct XMFLOAT4X4A { // src: PC_PDB_2019, BSLight::kGoboProjection
    float m[4][4];
};
}

class BSFadeNode;
class BSMultiBoundNode;
class BSPortal;
class BSPortalGraph;
class BSCullingProcess;
class BSGeometry;
class NiCamera;
class NiTexture;

template <class T>
class FadeNodeListT { // src: PC_PDB_2019, BSLight::lFadeNodeList
    struct Node {
        T item;
        Node* next;
    };

    Node* head; // src: reasoned names for the list state
    Node* tail;
    Node* freeNodes;
    unsigned int size;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {}; // src: PC_PDB_2019, BSLight::kPortals

class BSLight : public NiRefObject { // src: PC_PDB_2019, BSLight layout
public:
    virtual void SetLight(NiLight* apLight);

private:
    float fLODDimmer;
    float fLuminance;
    unsigned int usFrustumCull;
    DirectX::XMFLOAT4X4A kGoboProjection;
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    union {
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];
    };
    NiPointer<NiLight> spLight;
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
    BSSpinLock FadeNodeListLock;
    void* kGeomListFence;
    BSTArray<BSMultiBoundNode*, BSTArrayHeapAllocator> kMultiboundRooms;
    BSTArray<BSPortal*, BSTArrayHeapAllocator> kPortals;
    BSTArray<NiNode*, BSTArrayHeapAllocator> kProcessedNodes;
    BSPortalGraph* pPortalGraph;
    BSCullingProcess* pCullingProcess;
    NiPointer<BSGeometry> spGeometry;
    NiPointer<NiCamera> spCamera;
    NiPointer<NiTexture> spGoboTexture;
    unsigned int uiAddFadeNodeLock;
    unsigned int LensFlareLastFrame;
    unsigned int LensFlareFrameCount;
    unsigned int LensFlareIndex;
    bool bPointLight;
    bool bAmbientLight;
    bool bDynamicLight;
};

// src: PC_PDB_2019 0x14285bc60
void BSLight::SetLight(NiLight* apLight) {
    spLight = apLight;
    bPointLight = NiObject::IsKindOf(&NiPointLight_ms_RTTI, apLight);
    if (bPointLight && bDynamicLight)
        bPointPosition = apLight->m_kWorld.translate;
    if (!bPointLight)
        fLODDimmer = 1.0f;
    if (!apLight) {
        bAmbientLight = false;
        return;
    }
    bAmbientLight = apLight->IsKindOf(&NiAmbientLight_ms_RTTI);
}
}   // namespace ns_BSLight_SetLight
