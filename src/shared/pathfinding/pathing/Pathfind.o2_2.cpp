// Functions of shared/pathfinding/pathing/Pathfind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"

// @f4 0x14076c070
namespace ns_Pathing_GetPathingCell_Pathfind_2 {
// Pathing_GetPathingCell_Pathfind: 186 bytes.
// Real name (PC_PDB_2019): Pathing::GetPathingCell
// Declaration: bool Pathing::GetPathingCell(TESObjectREFR const* apRef, BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount>& aspRetCell)
// Decorated: ?GetPathingCell@Pathing@@QEAA_NPEBVTESObjectREFR@@AEAV?$BSTSmartPointer@VBSPathingCell@@UBSTSmartPointerIntrusiveRefCount@@@@@Z
// Locals: newCellInfo
// Original source file: Shared/Pathfinding/Pathing/Pathfind.cpp
// Tag it: // src: PC_PDB_2019 0x14076c070   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x14076c070` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: PC_PDB_2019 0x14076c070 (names, layouts and the callee names below)
extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiSaved; }

    uint32_t uiSaved;
};

class TESWorldSpace
{
public:
    static int GetKeyForWorldCoord(const NiPoint3& arPos) throw();

    char pad0[0x14];
    uint32_t formID;
};

class TESObjectCELL
{
public:
    char pad0[0x14];
    uint32_t formID;
};

class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldspace() throw();

    char pad0[0xb8];
    TESObjectCELL* parentCell;
    char pad1[0xd0 - 0xc0];
    NiPoint3 kPosition;
};

class BSPathingCell;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pObject;
};

struct PathingCellInfo
{
    PathingCellInfo() : uiWorldSpaceID(0), iCellKey(0) {}

    uint32_t uiWorldSpaceID;
    int iCellKey;
};

class Pathing
{
public:
    bool GetPathingCell(const PathingCellInfo& arInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) throw();
    bool GetPathingCell(const TESObjectREFR* apRef, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) throw();
};

bool Pathing::GetPathingCell(const TESObjectREFR* apRef, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell)
{
    MemoryContextScope kScope(0x47);
    PathingCellInfo kInfo;
    uint32_t uiWorldSpaceID = 0;
    if (const_cast<TESObjectREFR*>(apRef)->GetWorldspace())
        uiWorldSpaceID = const_cast<TESObjectREFR*>(apRef)->GetWorldspace()->formID;
    kInfo.uiWorldSpaceID = uiWorldSpaceID;
    bool bResult = false;
    if (uiWorldSpaceID) {
        kInfo.iCellKey = TESWorldSpace::GetKeyForWorldCoord(const_cast<TESObjectREFR*>(apRef)->kPosition);
        bResult = GetPathingCell(kInfo, aspRetCell);
    } else if (const_cast<TESObjectREFR*>(apRef)->parentCell) {
        kInfo.iCellKey = const_cast<TESObjectREFR*>(apRef)->parentCell->formID;
        bResult = GetPathingCell(kInfo, aspRetCell);
    }
    return bResult;
}
}   // namespace ns_Pathing_GetPathingCell_Pathfind_2

// @f4 0x14076c130
namespace ns_Pathing_GetPathingCell_Pathfind_3 {
// src: PC_PDB_2019 0x14076c130 (Pathing::GetPathingCell, Shared/Pathfinding/Pathing/Pathfind.cpp)

extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
	MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
	~MemoryContextScope() { etMemContextS_2 = saved; }
	uint32_t saved;
};

class TESWorldSpace
{
public:
	uint8_t pad00[0x14];
	uint32_t iFormID;   // 14
};

class TESObjectCELL
{
public:
	enum
	{
		CF_INTERIOR = 1,
	};

	bool IsInterior() const { return (sCellFlags & CF_INTERIOR) != 0; }
	TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }
	uint32_t GetWorldSpaceID() const
	{
		uint32_t iID = 0;
		if (GetWorldSpace())
			iID = GetWorldSpace()->iFormID;
		return iID;
	}
	void GetDataXandY(int& aiX, int& aiY) const throw();

	uint8_t pad00[0x14];
	uint32_t iFormID;              // 14
	uint8_t pad18[0x40 - 0x18];
	uint16_t sCellFlags;           // 40
	uint8_t pad42[0xC8 - 0x42];
	TESWorldSpace* pWorldSpace;    // C8
};

class BSPathingCell;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
	T* pPtr;
};

// The key of a loaded pathing cell: the worldspace (0 for interiors) and either the packed grid coordinates or the
// interior cell's form ID.
struct PathingCellInfo
{
	uint32_t iWorldSpaceID;
	uint32_t iCellKey;
};

class Pathing
{
public:
	bool GetPathingCell(const PathingCellInfo& arInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) throw();
	bool GetPathingCell(TESObjectCELL* apCell, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);
};

bool Pathing::GetPathingCell(TESObjectCELL* apCell, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell)
{
	MemoryContextScope kScope(0x47);
	if (apCell)
	{
		PathingCellInfo kInfo = { 0, 0 };
		kInfo.iWorldSpaceID = apCell->GetWorldSpaceID();
		if (kInfo.iWorldSpaceID)
		{
			int iX;
			int iY;
			apCell->GetDataXandY(iX, iY);
			kInfo.iCellKey = ((int16_t)iX << 16) | (uint16_t)iY;
		}
		else
		{
			kInfo.iCellKey = apCell->iFormID;
		}
		return GetPathingCell(kInfo, aspRetCell);
	}
	return false;
}
}   // namespace ns_Pathing_GetPathingCell_Pathfind_3

// @f4 0x14076c220
namespace ns_Pathing_GetPathingCell_Pathfind_4 {
struct Local18;
struct Arg2;

struct Local18
{
	unsigned int u0;
	unsigned int u4;
};

struct Arg2
{
	char pad00[0x14];
	unsigned int u14;
};

extern __declspec(thread) unsigned int etMemContextS_2;
unsigned int TESWorldSpace_GetKeyForWorldCoord(unsigned __int64);
void Pathing_GetPathingCell_Pathfind_6(unsigned __int64, void*, unsigned __int64);

void Pathing_GetPathingCell_Pathfind_3(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	Local18 kLocal18;
	kLocal18.u4 = 0;
	unsigned int v0 = etMemContextS_2;
	etMemContextS_2 = 0x47;
	kLocal18.u0 = apArg2->u14;
	unsigned int r0 = TESWorldSpace_GetKeyForWorldCoord(auiArg1);
	kLocal18.u4 = (unsigned int)r0;
	Pathing_GetPathingCell_Pathfind_6(auiArg0, &kLocal18, auiArg3);
	etMemContextS_2 = v0;
}
}   // namespace ns_Pathing_GetPathingCell_Pathfind_4

// @f4 0x14076c2b0
namespace ns_Pathing_GetPathingCell_Pathfind_5 {
// addr: 0x14076c2b0
// src: reasoned; PC_PDB_2019 0x14076c2b0 (Pathing::GetPathingCell)

extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

class NiPoint3_14076c2b0 { public: float x, y, z; };

struct BSTSmartPointerIntrusiveRefCount;
class BSPathingCell;
template <class T, class P> class BSTSmartPointer { public: T* pPtr; };

struct PathingCellInfo
{
    uint32_t worldID;
    int cellKey;
};

class TESForm
{
public:
    virtual void v0();
    char pad08[0xc];
    uint32_t formID;            // 0x14
};

class TESWorldSpace : public TESForm
{
public:
    static int TESWorldSpace_GetKeyForWorldCoord(const NiPoint3_14076c2b0& arLocation) throw();
};

class TESObjectCELL : public TESForm
{
public:
    void TESObjectCELL_GetDataXandY(int& x, int& y) const throw();

    char pad18[0x28];
    uint16_t sCellFlags;        // 0x40
    char pad42[0x86];
    TESWorldSpace* pWorldSpace; // 0xc8
};

class Pathing_14076c2b0
{
public:
    bool Pathing_GetPathingCell_Pathfind_4(const NiPoint3_14076c2b0& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) throw();
    bool Pathing_GetPathingCell_Pathfind_6(const PathingCellInfo& info, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) throw();
};

struct Scope
{
    uint32_t saved;
    Scope(uint32_t v) throw() { saved = etMemContextS_2; etMemContextS_2 = v; }
    ~Scope() throw() { etMemContextS_2 = saved; }
};

// Pathing::GetPathingCell(arLocation, apCell, apWorldSpace, aspRetCell)
bool Pathing_14076c2b0::Pathing_GetPathingCell_Pathfind_4(const NiPoint3_14076c2b0& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell)
{
    Scope scope(0x47);
    PathingCellInfo newCellInfo = {0};
    bool valid = true;
    uint32_t worldID = newCellInfo.worldID;
    if (apWorldSpace)
        worldID = apWorldSpace->formID;
    if (worldID)
    {
        newCellInfo.worldID = worldID;
        newCellInfo.cellKey = TESWorldSpace::TESWorldSpace_GetKeyForWorldCoord(arLocation);
    }
    else
    {
        valid = apCell != 0;
        if (valid)
        {
            if (!(apCell->sCellFlags & 1) && apCell->pWorldSpace)
            {
                int icellx, icelly;
                newCellInfo.worldID = apCell->pWorldSpace->formID;
                apCell->TESObjectCELL_GetDataXandY(icellx, icelly);
                newCellInfo.cellKey = ((int)(short)icellx << 16) | (uint16_t)icelly;
            }
            else
                newCellInfo.cellKey = apCell->formID;
        }
    }
    return valid && Pathing_GetPathingCell_Pathfind_6(newCellInfo, aspRetCell);
}
}   // namespace ns_Pathing_GetPathingCell_Pathfind_5

// @f4 0x14076c780
namespace ns_Pathing_MakePathingSpace {
// A game form, as far as this lookup needs it.
struct Form {
    void* vtable;
    void* sourceFile;
    uint32_t flags;
    uint32_t id;
    uint16_t loadState;
    uint8_t type;
};

// An object with an intrusive reference count and a virtual release.
struct RefCountedObject {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Release(uint32_t freeMemory);

    uint32_t refCount;
};

// A counted pointer that releases what it used to hold when it is reassigned.
struct RefCountedPtr {
    RefCountedObject* object;
};

Form* TESForm_GetFormByNumericID(uint32_t formId);
void MemoryManager_UpdateInitState(void* lock, int* state);
void* MemoryManager_Allocate(void* lock, uint32_t size, uint32_t flags, uint32_t extra);
RefCountedObject* PathingSpace_ctor(void* owner, void* first, void* second);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Looks the form up, splits it into the two roles by type and stores the result.
void Pathing_MakePathingSpace(void* unused, uint32_t formId, RefCountedPtr* target)
{
    Form* secondary = 0;
    Form* primary = 0;
    Form* form = TESForm_GetFormByNumericID(formId);
    if (form->type == 0x3f)
        primary = form;
    else
        secondary = form;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* owner = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    RefCountedObject* created = owner ? PathingSpace_ctor(owner, secondary, primary) : 0;

    RefCountedObject* previous = target->object;
    if (created != previous)
    {
        if (created)
            _InterlockedIncrement(reinterpret_cast<long*>(&created->refCount));
        target->object = created;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0)
            previous->Release(1);
    }
}
}   // namespace ns_Pathing_MakePathingSpace

// @f4 0x14076c840
namespace ns_Pathing_GetCell {
extern void* PathingCell_GetCell(void* reference);

// src: REASONED resolves the referenced form when present.
void* ResolveOptionalFormReferenceAt0(const void*, void* const* fields) {
    if (fields[0]) {
        return PathingCell_GetCell(fields[0]);
    }
    return nullptr;
}
}   // namespace ns_Pathing_GetCell

// @f4 0x14076c860
namespace ns_Pathing_GetWorldSpace {
extern void* PathingCell_GetWorldSpace(void* reference);

// src: REASONED resolves the referenced form when present.
void* ResolveOptionalTaggedFormReferenceAt0(const void*, void* const* fields) {
    if (fields[0]) {
        return PathingCell_GetWorldSpace(fields[0]);
    }
    return nullptr;
}
}   // namespace ns_Pathing_GetWorldSpace

// @f4 0x14076c880
namespace ns_Pathing_MakePathingDoor_TESObjectREFR {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct CreatedObject;
CreatedObject* PathingDoor_ctor(void* memory, uint32_t id);

struct CreationSource {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t id;
};

// Creates a 0x78-byte object for source's id; null when out of memory.
CreatedObject* Pathing_MakePathingDoor_TESObjectREFR(void* unused, const CreationSource* source) {
    void* memory = GetMemoryManager().Allocate(0x78, 0, false);
    if (memory) {
        return PathingDoor_ctor(memory, source->id);
    }
    return 0;
}
}   // namespace ns_Pathing_MakePathingDoor_TESObjectREFR

// @f4 0x14076c8e0
namespace ns_Pathing_MakePathingDoor_u_int {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void PathingDoor_ctor(void* self, uint32_t flags);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

extern "C" void Pathing_MakePathingDoor_u_int(void* self, uint32_t flags)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* p = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x78, 0, 0);
    if (p != nullptr) {
        PathingDoor_ctor(p, flags);
    }
}
}   // namespace ns_Pathing_MakePathingDoor_u_int

// @f4 0x14076c940
namespace ns_Pathing_GetFormByNumericID {
struct Form;

Form* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form up by id on behalf of its owner.
Form* Pathing_GetFormByNumericID(void* owner, uint32_t formID)
{
    return TESForm_GetFormByNumericID(formID);
}
}   // namespace ns_Pathing_GetFormByNumericID

// @f4 0x14076c950
namespace ns_Pathing_GetPathingDoorFromCollision {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    uint8_t notifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { protected: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

class NiPoint3A {
    __m128 value;
public:
    const NiPoint3A& operator=(const NiPoint3A& rhs) {
        value = rhs.value;
        return *this;
    }
};

class TESBoundObject : public TESForm {};
class TESObjectDOOR : public TESBoundObject {
public:
    enum { kFormType = 0x20 };
};

template <class T> T* FormCast(TESForm* form)
{
    return form && form->formType == T::kFormType ? static_cast<T*>(form) : 0;
}
class TESObjectCELL;
class NiAVObject;
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};

// The base offsets are present in RTTI. The reference constructor at
// 0x1403eb590 initializes the event source before pParentCell and data.
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
    TESBoundObject* GetObjectReference() const { return data.objectReference; }
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

struct BSIntrusiveRefCounted {
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* p) { _InterlockedIncrement(&p->refCount); }
    template <class T> static void Release(T* p) {
        if (_InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pPtr;
public:
    BSTSmartPointer& operator=(T* next) {
        T* previous = pPtr;
        if (next != previous) {
            if (next)
                Policy::Acquire(next);
            pPtr = next;
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }
};

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
};
class PathingDoor : public BSPathingDoor {};
class Pathing {
public:
    PathingDoor* MakePathingDoor(TESObjectREFR* reference);
    virtual bool GetPathingDoorFromCollision(NiAVObject* object, BSTSmartPointer<BSPathingDoor>& door);
};

// src: PC_PDB_2019 0x14076c950
bool Pathing::GetPathingDoorFromCollision(NiAVObject* object, BSTSmartPointer<BSPathingDoor>& door)
{
    bool found = false;
    TESObjectREFR* reference = TESObjectREFR::FindReferenceFor3D(object);
    TESBoundObject* base = reference ? reference->GetObjectReference() : 0;
    if (FormCast<TESObjectDOOR>(base)) {
        door = MakePathingDoor(reference);
        found = true;
    }
    return found;
}
}   // namespace ns_Pathing_GetPathingDoorFromCollision

// @f4 0x14076ca50
namespace ns_Pathing_FindClosestLocationForSphere {
// The search object built on the stack.  src: RTTI (NavMeshSearchFitSphere)
struct NavMeshSearchFitSphere {
    uint8_t m_auData[0x1b0];
};

// Constructs the search object.  src: traced callee
extern "C" void NavMeshSearchFitSphere_ctor(NavMeshSearchFitSphere* pSelf);
// Runs the search with the caller's parameters.  src: traced callee
extern "C" bool NavMeshSearchFitSphere_FindClosestLocationForSphere(NavMeshSearchFitSphere* pSelf, void* pArg,
                              float f3, float f4, uint64_t ui5, uint64_t ui6,
                              uint8_t uc7, uint8_t uc8);
// Destroys the search object.  src: traced callee
extern "C" void NavMeshSearchFitSphere_dtor(NavMeshSearchFitSphere* pSelf);

// Builds the search object, runs it and destroys it.
// src: RTTI (NavMeshSearchFitSphere)
bool Pathing_FindClosestLocationForSphere(void* a1, void* pArg, float f3, float f4, uint64_t ui5,
                   uint64_t ui6, uint8_t uc7, uint8_t uc8)
{
    NavMeshSearchFitSphere search;
    NavMeshSearchFitSphere_ctor(&search);
    bool result = NavMeshSearchFitSphere_FindClosestLocationForSphere(&search, pArg, f3, f4, ui5, ui6, uc7, uc8);
    NavMeshSearchFitSphere_dtor(&search);
    return result;
}
}   // namespace ns_Pathing_FindClosestLocationForSphere

// @f4 0x14076caf0
namespace ns_Pathing_AddAvoidNodesForActorFunctor_ctor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xd0];
    int md0; // +0xd0
    int md4; // +0xd4
    int md8; // +0xd8
    uint8_t paddc[0x4c];
    unsigned char m128; // +0x128
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    float m20; // +0x20
    float m24; // +0x24
};

struct Object3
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
    virtual float vf11(void*, Object*);
};


void* Pathing_AddAvoidNodesForActorFunctor_ctor(Object2* apArg1, void* apArg2, Object* apArg3, float apArg4)
{
    apArg1->m0 = apArg3->md0;
    apArg1->m4 = apArg3->md4;
    apArg1->m8 = apArg3->md8;
    (&apArg1->m10)[0] = apArg2;
    apArg1->m18 = apArg3;
    Object3* sub = (Object3*)&apArg3->m128;
    float result = sub->vf11(apArg2, apArg3);
    apArg1->m24 = apArg4;
    apArg1->m20 = result;
    return apArg1;
}
}   // namespace ns_Pathing_AddAvoidNodesForActorFunctor_ctor

// @f4 0x14076cee0
namespace ns_CheckNavmeshesConnectedRecursive {
class BSNavmesh;
class BSPathingDoor;
class BSCompressedNavmeshBounds;

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& arA, const T& arB) const
    {
        if (arA > arB)
        {
            return 1;
        }
        if (arB <= arA)
        {
            return 0;
        }
        return -1;
    }
};

template <class T, class TFunctor, class TAllocator>
inline bool FindSorted(const BSTArray<T, TAllocator>& arArray, const T& arValue, unsigned int& auiIndex, const TFunctor& arFunctor)
{
    int iFoundIndex = -1;
    bool bFound = false;
    unsigned int uiSize = arArray.size;
    if (uiSize == 0)
    {
        iFoundIndex = 0;
    }
    else
    {
        int iLo = 0;
        int iHi = static_cast<int>(uiSize) - 1;
        while (iLo <= iHi && iFoundIndex == -1)
        {
            int iMid = iLo + ((iHi - iLo) >> 1);
            const T* pItems = static_cast<const T*>(arArray.data);
            int iCmp = arFunctor(arValue, pItems[static_cast<unsigned int>(iMid)]);
            if (iCmp > 0)
            {
                iLo = iMid + 1;
            }
            else if (iCmp == 0)
            {
                iFoundIndex = iMid;
                bFound = true;
            }
            else
            {
                iHi = iMid - 1;
            }
        }
        if (iFoundIndex == -1)
        {
            iFoundIndex = iLo;
        }
    }
    auiIndex = static_cast<unsigned int>(iFoundIndex);
    return bFound;
}

template <class T, class TAllocator>
inline unsigned int SortedFind(const BSTArray<T, TAllocator>& arArray, const T& arValue)
{
    unsigned int uiIndex = static_cast<unsigned int>(-1);
    return FindSorted(arArray, arValue, uiIndex, ArrayQuickSortFunctor<T>()) ? uiIndex : static_cast<unsigned int>(-1);
}

class BSNavmeshInfo;

unsigned int SortedInsert_BSNavmeshInfo_BSScrapArrayAllocator(BSScrapArray<const BSNavmeshInfo*>& arArray, const BSNavmeshInfo* const& arValue)
{
    unsigned int uiIndex = static_cast<unsigned int>(-1);
    if (!FindSorted(arArray, arValue, uiIndex, ArrayQuickSortFunctor<const BSNavmeshInfo*>()) &&
        uiIndex != static_cast<unsigned int>(-1))
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(&arArray);
        if (arArray.InsertUninitialized(kFunctor, arArray.data, uiIndex, 1, sizeof(const BSNavmeshInfo*)))
        {
            static_cast<const BSNavmeshInfo**>(arArray.data)[uiIndex] = arValue;
        }
    }
    return uiIndex;
}

class BSNavmeshInfo
{
public:
    unsigned short QAdjacentMeshCount() const
    {
        return static_cast<unsigned short>(usAdjacentMeshCount + AdjacentDynamicMeshesA.size);
    }

    unsigned int QAdjacentMesh(unsigned short ausIndex) const
    {
        unsigned int uiMeshID = 0;
        if (ausIndex < usAdjacentMeshCount)
        {
            if (pAdjacentMeshesA)
            {
                uiMeshID = pAdjacentMeshesA[ausIndex];
            }
        }
        else
        {
            unsigned short usDynamicIndex = static_cast<unsigned short>(ausIndex - usAdjacentMeshCount);
            if (usDynamicIndex < AdjacentDynamicMeshesA.size)
            {
                uiMeshID = static_cast<const unsigned int*>(AdjacentDynamicMeshesA.data)[usDynamicIndex];
            }
        }
        return uiMeshID;
    }

    bool HasNavMesh() const { return pNavMesh != 0; }

    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount;
    unsigned short usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usPreferredStartIndex;
    unsigned char uiFlags;
};

class BSNavmeshInfoMap
{
public:
    class IVisitor;
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int) = 0;
    virtual BSNavmeshInfo* GetNavmeshInfo(unsigned int auiNavMeshID) = 0;
    virtual void GetAllNavMeshInfo(BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*) = 0;
    virtual void BuildListOfConnectedInfos(const BSNavmeshInfo*, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*) = 0;
    virtual void ForEach(IVisitor&) = 0;
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

namespace
{
    // src: PC_PDB_2019 0x14076cee0
    bool CheckNavmeshesConnectedRecursive(const BSNavmeshInfo* apNavmesh1, const BSNavmeshInfo* apNavmesh2,
                                          BSScrapArray<const BSNavmeshInfo*>& arVisitedNavmeshArray)
    {
        bool bConnected = false;
        SortedInsert_BSNavmeshInfo_BSScrapArrayAllocator(arVisitedNavmeshArray, apNavmesh1);
        for (unsigned short usIndex = 0; usIndex < apNavmesh1->QAdjacentMeshCount() && !bConnected; ++usIndex)
        {
            bConnected = (apNavmesh1->QAdjacentMesh(usIndex) == apNavmesh2->NavMeshID);
        }
        if (!bConnected)
        {
            for (unsigned short usIndex = 0; usIndex < apNavmesh1->QAdjacentMeshCount() && !bConnected; ++usIndex)
            {
                BSNavmeshInfoMap* pNavmeshInfoMap = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
                const BSNavmeshInfo* pAdjacentInfo = pNavmeshInfoMap->GetNavmeshInfo(apNavmesh1->QAdjacentMesh(usIndex));
                if (pAdjacentInfo && pAdjacentInfo->HasNavMesh() &&
                    SortedFind(arVisitedNavmeshArray, pAdjacentInfo) == static_cast<unsigned int>(-1))
                {
                    bConnected = CheckNavmeshesConnectedRecursive(pAdjacentInfo, apNavmesh2, arVisitedNavmeshArray);
                }
            }
        }
        return bConnected;
    }
}
}   // namespace ns_CheckNavmeshesConnectedRecursive
