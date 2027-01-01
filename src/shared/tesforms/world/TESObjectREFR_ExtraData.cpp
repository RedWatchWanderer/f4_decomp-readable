// Functions of shared/tesforms/world/TESObjectREFR_ExtraData in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSSoundHandle.h"
#include "BSReadWriteLock.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/DatabaseHandles.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/InitObject.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RefCounted.h"
#include "shared/ScatterTable.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/TableEntry.h"
#include "shared/HandleRefObject.h"
#include "BSExtraData.h"
#include "NiAVObject.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "shared/ScatterTableEntry.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "shared/Vector3.h"
#include "shared/Visitor.h"
#include "shared/TESLeveledList.h"
#include "shared/ReadWriteLock.h"
#include "types/ExtraDataList.h"
#include "types/BGSKeyword.h"
#include "types/ContainerItemExtra.h"
#include "types/BGSSoundKeywordMapping.h"
#include "types/TESObjectCELL.h"
#include "types/DoorTeleportData.h"
#include "Actor.h"
#include "types/ActorCause.h"
#include "types/BSMultiBoundRoom.h"
#include "types/BGSLocationRefType.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundShape.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "hknpCollisionTypes.h"
#include "enums/EXTRA_DATA_TYPE.h"
#include "types/ExtraLock.h"
#include "types/REFR_LOCK.h"
#include "types/ScrapHeap.h"
#include "types/TESBoundObject.h"
#include "layout/BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_TESObjectREFR.h"
#include "layout/BSTSmartPointer_ExtraDataList.h"
#include "layout/NiTFlags_unsigned_short_bhkNPCollisionObjectBase.h"
#include "layout/OBJ_REFR.h"
#include "layout/TESObjectREFR.h"
#include "layout/bhkNPCollisionObject.h"

namespace TESObjectACTIDefs { struct RadioReceiverData; }

// @f4 0x14047ba30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectREFR_ExtraData_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectREFR_ExtraData_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_3917b636_operator_call

// @f4 0x14047ba80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_ExtraData_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESObjectREFR_ExtraData_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_4b841932_operator_call

// @f4 0x14047baf0  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* bres;            // 0x00
    MaskResponder14b5* __this;    // 0x08
};

int TESObjectREFR_ExtraData_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->__this;
        unsigned char* flags = self->bres;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x14047bb50  bsmain/Setting.h:728
// TESObjectREFR_ExtraData_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              bres;   // 00
    Checker* __this;  // 08

    uint32_t TESObjectREFR_ExtraData_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESObjectREFR_ExtraData_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *bres &= __this->Unk04(a_item);
    }
    return 1;
}

// @f4 0x14047bb90  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:141
struct Buffer {
  uint64_t first;
  uint64_t second;
  uint64_t third;
  uint64_t fourth;
  uint64_t fifth;
  float value;
};

void TESObjectREFR_GetOrientation(void *object, Buffer *buffer);
float InteractionUtils_QUprightAngleCosine();

bool TESObjectREFR_QIsUpright(void *object) {
  Buffer orient;
  TESObjectREFR_GetOrientation(object, &orient);
  float value = orient.value;
  float limit = InteractionUtils_QUprightAngleCosine();
  return value >= limit;
}

// @f4 0x14047c3f0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:379
namespace ns_TESObjectREFR_HasFreeMarker {
struct Object;
int TESObjectREFR_GetFirstFreeMarkerIndex(Object* object, int start, bool flag);

// True when the search finds something.
bool TESObjectREFR_HasFreeMarker(Object* object, bool abIgnoreReservations)
{
    return TESObjectREFR_GetFirstFreeMarkerIndex(object, 0, abIgnoreReservations) != -1;
}
}   // namespace ns_TESObjectREFR_HasFreeMarker

// @f4 0x14047c780  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:605
namespace ns_TESObjectREFR_AllMarkerUsersInteracting {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void TESFurniture_ForEachEnabledMarkerIndex(void* self, void* arg);
extern "C" void BSReadWriteLock_UnlockRead(void* self);

class TESBoundObject;
struct TESObjectREFR {
    uint8_t unk00[0xe0];
    TESBoundObject* data_pObjectReference;
    uint8_t unk_e8[0x18];
    void* spExtraList;
};

struct Arg {
    void* rFurRef;
    uint8_t AllActorsReadyAndMarkersFull;
};

extern "C" uint8_t TESObjectREFR_AllMarkerUsersInteracting(TESObjectREFR* self)
{
    void* rbx = static_cast<uint8_t*>(self->spExtraList) + 0x20;
    BSReadWriteLock_LockForRead(rbx);
    void* pfurniture = self->data_pObjectReference;
    uint8_t dil = 0;
    if (pfurniture != nullptr) {
        uint8_t al = *(static_cast<uint8_t*>(pfurniture) + 0x1a);
        if (al == 0x2a || al == 0x37) {
            Arg functor;
            functor.rFurRef = self;
            functor.AllActorsReadyAndMarkersFull = 1;
            TESFurniture_ForEachEnabledMarkerIndex(pfurniture, &functor);
            dil = functor.AllActorsReadyAndMarkersFull;
        }
    }
    if (rbx != nullptr) {
        BSReadWriteLock_UnlockRead(rbx);
    }
    return dil;
}
}   // namespace ns_TESObjectREFR_AllMarkerUsersInteracting

// @f4 0x14047c800  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:560
namespace ns_TESObjectREFR_HasUsersOtherThan {
// addr: 0x14047c800
// src: public symbol name, PC_PDB_2019 0x14047c800
// TESObjectREFR::HasUsersOtherThan(apOtherThanThis, abIgnoreReservations)

struct BSExtraData;
struct Actor;
struct TESFurniture;

// BSReadWriteLock
struct LocalBSReadWriteLock { char pad[0x20]; };

// BSReadWriteLock::LockForRead
void BSReadWriteLock_LockForRead(LocalBSReadWriteLock* lock);
// BSReadWriteLock::UnlockRead
void BSReadWriteLock_UnlockRead(LocalBSReadWriteLock* lock);

// scoped read lock holder
struct ReadGuard { LocalBSReadWriteLock* pLock; };

// BaseExtraList
struct LocalBaseExtraList { char pad[0x18]; };

// BaseExtraList::GetExtraData
BSExtraData* BaseExtraList_GetExtraData(const LocalBaseExtraList* list, unsigned char type);

// ExtraDataList
struct ExtraDataList
{
  char pad00[0x08];
  LocalBaseExtraList ExtraData;
  LocalBSReadWriteLock ExtraRWLock;
};

// TESBoundObject
struct TESBoundObject { char pad[0x1a]; unsigned char cFormType; };

// TESObjectREFR
struct TESObjectREFR
{
  char pad00[0xe0];
  TESBoundObject* data_pObjectReference;
  char pad01[0x18];
  ExtraDataList* spExtraList;
    bool HasUsersOtherThan(Actor* apOtherThanThis, bool abIgnoreReservations) const;
};

// captured state for the furniture user walk
struct UsersFunctor
{
  const TESObjectREFR* __this;
  Actor** apOtherThanThis;
  bool* bresult;
  BSExtraData** preserved;
};

// furniture user walk
void TESFurniture_ForEachEnabledMarkerIndex_lambda_0f9d7db6(TESFurniture* furniture, UsersFunctor* functor);

bool TESObjectREFR::HasUsersOtherThan(Actor* apOtherThanThis, bool abIgnoreReservations) const
{
  bool bresult = false;
  const TESBoundObject* object = data_pObjectReference;
  if (object && (object->cFormType == 0x2a || object->cFormType == 0x37)) {
    ReadGuard preserved = { &spExtraList->ExtraRWLock };
    BSReadWriteLock_LockForRead(preserved.pLock);
    TESFurniture* furniture = (TESFurniture*)data_pObjectReference;
    BSExtraData* reservation;
    if (abIgnoreReservations) {
      reservation = 0;
    } else {
      ExtraDataList* list = spExtraList;
      ReadGuard guard = { &list->ExtraRWLock };
      BSReadWriteLock_LockForRead(guard.pLock);
      BSExtraData* extra = BaseExtraList_GetExtraData(&list->ExtraData, EXTRA_RESERVEDMARKERS);
      if (guard.pLock)
        BSReadWriteLock_UnlockRead(guard.pLock);
      reservation = extra;
    }
    UsersFunctor functor = { this, &apOtherThanThis, &bresult, &reservation };
    TESFurniture_ForEachEnabledMarkerIndex_lambda_0f9d7db6(furniture, &functor);
    if (preserved.pLock)
      BSReadWriteLock_UnlockRead(preserved.pLock);
  }
  return bresult;
}
}   // namespace ns_TESObjectREFR_HasUsersOtherThan

// @f4 0x14047c910  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:625
namespace ns_TESObjectREFR_FreeUpAllMarkers {

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct SubE0 {
    uint8_t unk00[0x1a];
    uint8_t cFormType;
};

struct ExtraDataList {
    uint8_t unk00[0x08];
    uint8_t unk08[0x18];
    BSReadWriteLock ExtraRWLock;
};

struct GlobalFlag {
    uint8_t unk00[0x360];
    uint32_t flags;
    bool IsBit1() const {
        return (flags >> 1) & 1;
    }
};

extern GlobalFlag* pSaveLoadGame;
extern "C" void TESFurniture_ForEachEnabledMarkerIndex_lambda_d6da41d1(SubE0* s, void** selfPtr);
extern "C" void BaseExtraList_RemoveExtra_uchar(void* target, uint8_t val);

struct TESObjectREFR {
    uint8_t unk00[0xe0];
    SubE0* data_pObjectReference;
    uint8_t unke8[0x18];
    ExtraDataList* spExtraList;

    void Fn();
};

void TESObjectREFR::Fn() {
    SubE0* pfurn = data_pObjectReference;
    if (pfurn && (pfurn->cFormType == 0x2a || pfurn->cFormType == 0x37)) {
        GlobalFlag* g = pSaveLoadGame;
        if (!g || !g->IsBit1()) {
            void* functor = this;
            TESFurniture_ForEachEnabledMarkerIndex_lambda_d6da41d1(pfurn, &functor);
        }
        ExtraDataList* s = spExtraList;
        AutoWriteLock guard(&s->ExtraRWLock);
        BaseExtraList_RemoveExtra_uchar(s->unk08, EXTRA_USEDMARKERS);
    }
}
}   // namespace ns_TESObjectREFR_FreeUpAllMarkers

// @f4 0x14047c9a0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:660
namespace ns_TESObjectREFR_IsFurniture {
struct TESBoundObject {
    uint8_t unk00[0x1a];
    uint8_t cFormType;
};

struct TESObjectREFR {
    uint8_t unk00[0xe0];
    TESBoundObject* data_pObjectReference;
};

extern "C" bool TESObjectREFR_IsFurniture(const TESObjectREFR* self)
{
    TESBoundObject* node = self->data_pObjectReference;
    if (node != nullptr)
    {
        uint8_t type = node->cFormType;
        if (type == 0x2A || type == 0x37)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_TESObjectREFR_IsFurniture

// @f4 0x14047c9d0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:666
namespace ns_TESObjectREFR_IsPerch {
struct Target
{
    uint8_t unknown000[0x1a];
    uint8_t cFormType;
    uint8_t unknown01b[0x161];
    uint32_t flags;
};

struct TESObjectREFR
{
    uint8_t unknown000[0xe0];
    Target* data_pObjectReference;
    uint8_t IsPerch();
};

uint8_t TESObjectREFR::IsPerch()
{
    uint8_t result = 0;
    Target* target = data_pObjectReference;
    if (target != NULL)
    {
        uint8_t type = target->cFormType;
        if (type == 0x2a || type == 0x37)
            result = (target->flags >> 0x1a) & 1;
    }
    return result;
}
}   // namespace ns_TESObjectREFR_IsPerch

// @f4 0x14047cb50  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:696
namespace ns_TESObjectREFR_GetRadioStation {
// Returns the value (+0x18) of the reference's extra data of type 0x64 (ExtraDataList at +0x100, looked up under its
// lock by BaseExtraList_GetExtraData), or the default (real_bf800000) when there is none. Real names unknown.

// src: modding community (BSReadWriteLock)
struct LocalBSReadWriteLock
{
    uint32_t uiWriterThread;   // 00
    uint32_t uiLock;      // 04
};

void BSReadWriteLock_LockForRead(LocalBSReadWriteLock* lock) throw();   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockRead(LocalBSReadWriteLock* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct LocalBSAutoWriteLock
{
    LocalBSAutoWriteLock(LocalBSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LocalBSAutoWriteLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    LocalBSReadWriteLock* lock;
};


struct BSExtraData
{
    char unk00[0x18];
    float value;   // 18
};

// src: modding community (BaseExtraList: the extra data chain)
struct LocalBaseExtraList
{
    BSExtraData* BaseExtraList_GetExtraData(uint8_t type) const throw();   // GetByType

    void* head;   // 00
};

// src: modding community (ExtraDataList)
struct ExtraDataList
{
    BSExtraData* GetByType(uint8_t type)
    {
        LocalBSAutoWriteLock locker(&ExtraRWLock);
        return ExtraData_pHead.BaseExtraList_GetExtraData(type);
    }

    void* vtable;                        // 00
    LocalBaseExtraList ExtraData_pHead;         // 08
    char unk10[0x20 - 0x10];
    LocalBSReadWriteLock ExtraRWLock;       // 20
};

struct TESObjectREFR
{
    float GetExtraValue();

    char unk000[0x100];
    ExtraDataList* spExtraList;   // 100
};

float TESObjectREFR::GetExtraValue()
{
    BSExtraData* extra = spExtraList->GetByType(0x64);
    if (extra)
        return extra->value;
    return -1.0f;
}
}   // namespace ns_TESObjectREFR_GetRadioStation

// @f4 0x14047cbc0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:740
namespace ns_TESObjectREFR_SetRadioIgnoreDistance {
// Sets the bool at +0x24 of the owner's radio extra data (type 0x64),
// adding a new ExtraRadioData to the extra list first when there is none.
// The list calls are declared throw(): the game was built without exception
// unwinding, so the lock guards need no unwind state.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);

class BSExtraData
{
public:
	BSExtraData(uint8_t a_type) : pNext(0), usFlags(0), cEtype(a_type) {}
	virtual ~BSExtraData();

	BSExtraData* pNext;
	uint16_t usFlags;
	uint8_t cEtype;
};

struct RADIO_DATA
{
	RADIO_DATA() : unk00(0), unk08(0) {}
	void* unk00;
	union
	{
		void* unk08;
		struct
		{
			uint32_t fMaxWeakSignalRange;
			bool bIgnoreDistanceCheck;
		};
	};
};

class ExtraRadioData : public BSExtraData
{
public:
	ExtraRadioData() : BSExtraData(0x64) {}
	virtual ~ExtraRadioData();

	RADIO_DATA info;
};

struct BaseExtraList
{
	BSExtraData* head;
	BSExtraData* BaseExtraList_GetExtraData(uint8_t a_type) throw();
	void AddExtra(BSExtraData* a_data) throw();
};

struct ReadLocker
{
	ReadLocker(void* a_lock) : lock(a_lock) { BSReadWriteLock_LockForRead(lock); }
	~ReadLocker() { if (lock) BSReadWriteLock_UnlockRead(lock); }
	void* lock;
};

struct WriteLocker
{
	WriteLocker(void* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
	~WriteLocker() { if (lock) BSReadWriteLock_UnlockWrite(lock); }
	void* lock;
};

struct ExtraDataList
{
	BSExtraData* GetByType(uint8_t a_type)
	{
		ReadLocker locker(lock);
		return list.BaseExtraList_GetExtraData(a_type);
	}

	void Add(BSExtraData* a_data)
	{
		WriteLocker locker(lock);
		list.AddExtra(a_data);
	}

	void* unk00;
	BaseExtraList list;
	char pad10[0x10];
	char lock[8];
};

struct TESObjectREFR
{
	char pad000[0x100];
	ExtraDataList* spExtraList;

	void TESObjectREFR_SetRadioIgnoreDistance(bool a_active);
};

void TESObjectREFR::TESObjectREFR_SetRadioIgnoreDistance(bool abVal)
{
	ExtraRadioData* data = static_cast<ExtraRadioData*>(spExtraList->GetByType(0x64));
	if (!data) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		ExtraRadioData* memory = (ExtraRadioData*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ExtraRadioData), 0, false);
		if (memory)
			data = new (memory) ExtraRadioData();
		else
			data = memory;
		spExtraList->Add(data);
	}
	data->info.bIgnoreDistanceCheck = abVal;
}
}   // namespace ns_TESObjectREFR_SetRadioIgnoreDistance

// @f4 0x14047ccd0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:729
namespace ns_TESObjectREFR_GetRadioIgnoreDistance {
// Returns the value (+0x24) of the reference's extra data of type 0x64 (ExtraDataList at +0x100, looked up under its
// lock by BaseExtraList_GetExtraData), or null when there is none. Real names unknown.

// src: modding community (BSReadWriteLock)
struct LocalBSReadWriteLock
{
    uint32_t uiWriterThread;   // 00
    uint32_t uiLock;      // 04
};

void BSReadWriteLock_LockForRead(LocalBSReadWriteLock* lock) throw();   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockRead(LocalBSReadWriteLock* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct LocalBSAutoWriteLock
{
    LocalBSAutoWriteLock(LocalBSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LocalBSAutoWriteLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    LocalBSReadWriteLock* lock;
};

struct BSExtraData
{
    char unk00[0x24];
    uint8_t value;   // 24
};

// src: modding community (BaseExtraList: the extra data chain)
struct LocalBaseExtraList
{
    BSExtraData* BaseExtraList_GetExtraData(uint8_t type) const throw();   // GetByType

    void* head;   // 00
};

// src: modding community (ExtraDataList)
struct ExtraDataList
{
    BSExtraData* GetByType(uint8_t type)
    {
        LocalBSAutoWriteLock locker(&ExtraRWLock);
        return ExtraData_pHead.BaseExtraList_GetExtraData(type);
    }

    void* vtable;                        // 00
    LocalBaseExtraList ExtraData_pHead;         // 08
    char unk10[0x20 - 0x10];
    LocalBSReadWriteLock ExtraRWLock;       // 20
};

struct TESObjectREFR
{
    uint8_t GetExtraValue();

    char unk000[0x100];
    ExtraDataList* spExtraList;   // 100
};

uint8_t TESObjectREFR::GetExtraValue()
{
    BSExtraData* extra = spExtraList->GetByType(0x64);
    if (extra)
        return extra->value;
    return 0;
}
}   // namespace ns_TESObjectREFR_GetRadioIgnoreDistance

// @f4 0x14047cd30  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:764
namespace ns_TESObjectREFR_SetRadioMinWeakSignalDistance {
// Sets the float at +0x1C of the owner's radio extra data (type 0x64),
// adding a new ExtraRadioData to the extra list first when there is none.
// The list calls are declared throw(): the game was built without exception
// unwinding, so the lock guards need no unwind state.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);

class BSExtraData
{
public:
	BSExtraData(uint8_t a_type) : pNext(0), usFlags(0), cEtype(a_type) {}
	virtual ~BSExtraData();

	BSExtraData* pNext;
	uint16_t usFlags;
	uint8_t cEtype;
};

struct RADIO_DATA
{
	RADIO_DATA() : unk00(0), unk08(0) {}
	union
	{
		void* unk00;
		struct
		{
			uint32_t fRadioStation;
			float fMinWeakSignalRange;
		};
	};
	union
	{
		void* unk08;
		struct
		{
			uint32_t fMaxWeakSignalRange;
			bool bIgnoreDistanceCheck;
		};
	};
};

class ExtraRadioData : public BSExtraData
{
public:
	ExtraRadioData() : BSExtraData(0x64) {}
	virtual ~ExtraRadioData();

	RADIO_DATA info;
};

struct BaseExtraList
{
	BSExtraData* head;
	BSExtraData* BaseExtraList_GetExtraData(uint8_t a_type) throw();
	void AddExtra(BSExtraData* a_data) throw();
};

struct ReadLocker
{
	ReadLocker(void* a_lock) : lock(a_lock) { BSReadWriteLock_LockForRead(lock); }
	~ReadLocker() { if (lock) BSReadWriteLock_UnlockRead(lock); }
	void* lock;
};

struct WriteLocker
{
	WriteLocker(void* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
	~WriteLocker() { if (lock) BSReadWriteLock_UnlockWrite(lock); }
	void* lock;
};

struct ExtraDataList
{
	BSExtraData* GetByType(uint8_t a_type)
	{
		ReadLocker locker(lock);
		return list.BaseExtraList_GetExtraData(a_type);
	}

	void Add(BSExtraData* a_data)
	{
		WriteLocker locker(lock);
		list.AddExtra(a_data);
	}

	void* unk00;
	BaseExtraList list;
	char pad10[0x10];
	char lock[8];
};

struct TESObjectREFR
{
	char pad000[0x100];
	ExtraDataList* spExtraList;

	void TESObjectREFR_SetRadioMinWeakSignalDistance(float a_frequency);
};

void TESObjectREFR::TESObjectREFR_SetRadioMinWeakSignalDistance(float afVal)
{
	ExtraRadioData* data = static_cast<ExtraRadioData*>(spExtraList->GetByType(0x64));
	if (!data) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		ExtraRadioData* memory = (ExtraRadioData*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ExtraRadioData), 0, false);
		if (memory)
			data = new (memory) ExtraRadioData();
		else
			data = memory;
		spExtraList->Add(data);
	}
	data->info.fMinWeakSignalRange = afVal;
}
}   // namespace ns_TESObjectREFR_SetRadioMinWeakSignalDistance

// @f4 0x14047ceb0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:790
namespace ns_TESObjectREFR_SetRadioMaxWeakSignalDistance {
// Sets the float at +0x20 of the owner's radio extra data (type 0x64),
// adding a new ExtraRadioData to the extra list first when there is none.
// The list calls are declared throw(): the game was built without exception
// unwinding, so the lock guards need no unwind state.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);

class BSExtraData
{
public:
	BSExtraData(uint8_t a_type) : pNext(0), usFlags(0), cEtype(a_type) {}
	virtual ~BSExtraData();

	BSExtraData* pNext;
	uint16_t usFlags;
	uint8_t cEtype;
};

struct RADIO_DATA
{
	RADIO_DATA() : unk00(0), unk08(0) {}
	union
	{
		void* unk00;
		struct
		{
			uint32_t fRadioStation;
			float fMinWeakSignalRange;
		};
	};
	union
	{
		void* unk08;
		struct
		{
			float fMaxWeakSignalRange;
			bool bIgnoreDistanceCheck;
		};
	};
};

class ExtraRadioData : public BSExtraData
{
public:
	ExtraRadioData() : BSExtraData(0x64) {}
	virtual ~ExtraRadioData();

	RADIO_DATA info;
};

struct BaseExtraList
{
	BSExtraData* head;
	BSExtraData* BaseExtraList_GetExtraData(uint8_t a_type) throw();
	void AddExtra(BSExtraData* a_data) throw();
};

struct ReadLocker
{
	ReadLocker(void* a_lock) : lock(a_lock) { BSReadWriteLock_LockForRead(lock); }
	~ReadLocker() { if (lock) BSReadWriteLock_UnlockRead(lock); }
	void* lock;
};

struct WriteLocker
{
	WriteLocker(void* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
	~WriteLocker() { if (lock) BSReadWriteLock_UnlockWrite(lock); }
	void* lock;
};

struct ExtraDataList
{
	BSExtraData* GetByType(uint8_t a_type)
	{
		ReadLocker locker(lock);
		return list.BaseExtraList_GetExtraData(a_type);
	}

	void Add(BSExtraData* a_data)
	{
		WriteLocker locker(lock);
		list.AddExtra(a_data);
	}

	void* unk00;
	BaseExtraList list;
	char pad10[0x10];
	char lock[8];
};

struct TESObjectREFR
{
	char pad000[0x100];
	ExtraDataList* spExtraList;

	void TESObjectREFR_SetRadioMaxWeakSignalDistance(float a_value);
};

void TESObjectREFR::TESObjectREFR_SetRadioMaxWeakSignalDistance(float afVal)
{
	ExtraRadioData* data = static_cast<ExtraRadioData*>(spExtraList->GetByType(0x64));
	if (!data) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		ExtraRadioData* memory = (ExtraRadioData*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ExtraRadioData), 0, false);
		if (memory)
			data = new (memory) ExtraRadioData();
		else
			data = memory;
		spExtraList->Add(data);
	}
	data->info.fMaxWeakSignalRange = afVal;
}
}   // namespace ns_TESObjectREFR_SetRadioMaxWeakSignalDistance

// @f4 0x14047cfc0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:777
namespace ns_TESObjectREFR_GetRadioMaxWeakSignalDistance {
// The locked container owned by the target.  src: PDB 1.10.155 (name)
struct ExtraDataList {
    char pad00[8];
    unsigned char ExtraData[0x18];      // +0x08
    
    BSSpinLock ExtraRWLock;   // +0x20
};

// The owner of the locked container.  src: PDB 1.10.155 (name)
struct TESObjectREFR {
    char pad00[0x100];
    ExtraDataList* spExtraList;  // +0x100
    float GetRadioMaxWeakSignalDistance();
};

// Takes the spin lock.  src: BSSpinLock
extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
// Releases the spin lock.  src: BSSpinLock
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Reads the value under the lock.  src: reasoned name
extern "C" void* BaseExtraList_GetExtraData(void* slot, uint8_t flag);

// The value used when the lookup finds nothing.  src: reasoned name

// A scoped spin lock: takes it on construction and releases it on destruction.
// src: reasoned name
struct LockGuard {
    BSSpinLock* m_pLock;  // +0x00

    LockGuard(BSSpinLock* pLock) : m_pLock(pLock)
    {
        BSReadWriteLock_LockForRead(pLock);
    }

    ~LockGuard()
    {
        if (m_pLock != NULL)
            BSReadWriteLock_UnlockRead(m_pLock);
    }
};

// Reads the holder's float value while holding its lock.
// src: PDB 1.10.155 (name)
float TESObjectREFR::GetRadioMaxWeakSignalDistance()
{
    ExtraDataList* holder = spExtraList;
    void* pextra;
    {
        LockGuard guard(&holder->ExtraRWLock);
        pextra = BaseExtraList_GetExtraData(holder->ExtraData, EXTRA_RADIO_DATA);
    }

    if (pextra != NULL)
        return *(float*)((char*)pextra + 0x20);
    return -1.0f;
}
}   // namespace ns_TESObjectREFR_GetRadioMaxWeakSignalDistance

// @f4 0x14047d4a0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:863
namespace ns_TESObjectREFR_GetBaseReceiverData {
struct Target
{
    char pad00[0x1a];
    uint8_t cFormType;               // 0x1a
    char pad1b[0x125];
    uint16_t flags;
    bool IsBit4() const { return (flags >> 4) & 1; }
};

void TESObjectACTI_QReceiverData(Target* target, TESObjectACTIDefs::RadioReceiverData&);

struct TESObjectREFR
{
    char pad00[0xe0];
    Target* data_pObjectReference;   // 0xe0

    bool TESObjectREFR_GetBaseReceiverData(TESObjectACTIDefs::RadioReceiverData& arOutData);
};

bool TESObjectREFR::TESObjectREFR_GetBaseReceiverData(TESObjectACTIDefs::RadioReceiverData& arOutData)
{
    Target* pbaseObj = data_pObjectReference;
    if (pbaseObj && pbaseObj->cFormType == 0x1b && pbaseObj->IsBit4())
    {
        TESObjectACTI_QReceiverData(pbaseObj, arOutData);
        return true;
    }
    return false;
}
}   // namespace ns_TESObjectREFR_GetBaseReceiverData

// @f4 0x14047d990  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:952
namespace ns_TESObjectREFR_GetReceiverActive {
struct TESObjectACTIDefs_RadioReceiverData {
  void *pOutputOverride;
  float fFrequency;
  float fVolume;
  bool bActive;
  bool NoStatic;
};
extern bool TESObjectREFR_GetCurrentReceiverData(void *owner, TESObjectACTIDefs_RadioReceiverData *query);
// src: reasoned — returns the query's acceptance flag after a successful
// unit-range query.
bool QueryUnitRangeAcceptance(void *owner) {
  bool bactive = false;
  TESObjectACTIDefs_RadioReceiverData receiverData = {0, 0.0f, 1.0f, true, false};
  if (TESObjectREFR_GetCurrentReceiverData(owner, &receiverData))
    bactive = receiverData.bActive;
  return bactive;
}
}   // namespace ns_TESObjectREFR_GetReceiverActive

// @f4 0x14047dc50  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1002
namespace ns_TESObjectREFR_GetReceiverFrequency {
// rewrite: w16 (insights R1880)

// src: PC_PDB_2019 0x14047dc50 (declaration types; members are read and written at byte offsets)

bool TESObjectREFR_GetCurrentReceiverData(uint8_t*, uint8_t*);
float RadioManager_QInvalidStation();

float TESObjectREFR_GetReceiverFrequency(uint8_t* self)
{
    uint64_t receiverData[3];
    float fretval;
    float t1;
    bool currentReceiverData;
    fretval = RadioManager_QInvalidStation();
    t1 = 1.0f;
    *(uint64_t*)(receiverData) = (uint64_t)0;
    *(uint8_t*)((uint8_t*)receiverData + 0x10) = (uint8_t)0x1; *(uint8_t*)(((uint8_t*)receiverData + 0x10) + 1) = (uint8_t)0x0;
    *(float*)((uint8_t*)receiverData + 0x8) = 0.0f;
    *(float*)((uint8_t*)receiverData + 0xc) = t1;
    currentReceiverData = TESObjectREFR_GetCurrentReceiverData(self, ((uint8_t*)receiverData));
    if (((uint8_t)currentReceiverData != (uint8_t)0x0)) {
        return *(float*)((uint8_t*)receiverData + 0x8);
    } else {
        return fretval;
    }
}
}   // namespace ns_TESObjectREFR_GetReceiverFrequency

// @f4 0x14047df30  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1052
namespace ns_TESObjectREFR_GetReceiverVolume {
class BGSSoundOutput;

namespace TESObjectACTIDefs {
// src: PC_PDB_2019 0x14047df30
struct RadioReceiverData {
    RadioReceiverData() : pOutputOverride(NULL), fFrequency(0.0f), fVolume(1.0f), bActive(true), NoStatic(false) {}

    BGSSoundOutput* pOutputOverride;
    float fFrequency;
    float fVolume;
    bool bActive;
    bool NoStatic;
};
}

// src: PC_PDB_2019 0x14047df30
class TESObjectREFR {
public:
    bool GetCurrentReceiverData(TESObjectACTIDefs::RadioReceiverData& arData) const;
    float GetReceiverVolume();
};

float TESObjectREFR::GetReceiverVolume()
{
    TESObjectACTIDefs::RadioReceiverData receiverData;
    if (GetCurrentReceiverData(receiverData))
        return receiverData.fVolume;
    return 0.0f;
}
}   // namespace ns_TESObjectREFR_GetReceiverVolume

// @f4 0x14047e1e0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1128
namespace ns_TESObjectREFR_RemoveAnimSound {
// addr: 0x14047e1e0
// src: reasoned

extern void BSReadWriteLock_LockForRead(void* lock);
extern void BSReadWriteLock_UnlockRead(void* lock);
extern void* BaseExtraList_GetExtraData(void* list, uint8_t type);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* crc, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_ConditionalRemoveAt_ExtraAnimSounds(void* table, void* entries, uint32_t crc, const uint64_t* key, void* out);
extern bool ExtraDataList_RemoveExtra_uchar(void* list, uint8_t type);

struct ReadGuard
{
    void* lock;
};

struct ExtraSet
{
    char pad00[0x20];
    uint32_t unk20;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad2C;
    uint64_t unk30;
    uint64_t unk38;
    void* entries;
};

struct ExtraDataList
{
    uint64_t unk00;
    char extras[0x18];
    char lock[0x8];
};

struct TESObjectREFR
{
    char pad000[0x100];
    ExtraDataList* spExtraList;
    void RemoveAnimSound(const uint64_t* key);
};

void TESObjectREFR::RemoveAnimSound(const uint64_t* arSoundKey)
{
    ExtraSet* pextra;
    {
        ExtraDataList* list = spExtraList;
        ReadGuard guard;
        guard.lock = list->lock;
        BSReadWriteLock_LockForRead(guard.lock);
        pextra = (ExtraSet*)BaseExtraList_GetExtraData(list->extras, EXTRA_ANIM_SOUNDS);
        if (guard.lock)
            BSReadWriteLock_UnlockRead(guard.lock);
    }
    if (pextra)
    {
        uint32_t crc;
        bool out;
        BSCRC32_GenerateCRC_uint64(&crc, *arSoundKey, 0);
        if (BSTScatterTableKernel_ConditionalRemoveAt_ExtraAnimSounds((char*)pextra + 0x20, pextra->entries, crc, arSoundKey, &out))
        {
            if (pextra->capacity - pextra->freeCount == 0)
                ExtraDataList_RemoveExtra_uchar(spExtraList, EXTRA_ANIM_SOUNDS);
        }
    }
}
}   // namespace ns_TESObjectREFR_RemoveAnimSound

// @f4 0x14047e380  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1191
namespace ns_TESObjectREFR_PlayWeaponFireSounds {

// Holds a read lock for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};


// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const throw();

    BSExtraData* pHead;
    void* ppTail;
    void* pFlags;
};

// src: PC_PDB_2019 (ExtraDataList: the base list at 0x8, its lock at 0x20)
class ExtraDataList
{
public:
    virtual ~ExtraDataList();

    BaseExtraList ExtraData;                    // 0x08
    mutable BSReadWriteLock ExtraRWLock;   // 0x20
};

// src: PC_PDB_2019 (ExtraRefWeaponSounds: the sound mapping at 0x18, the two fire sound handles at 0x20 and 0x28)
class ExtraRefWeaponSounds
{
public:
    char cExtraData[0x18];
    const BGSSoundKeywordMapping* pMapping;   // 0x18
    BSSoundHandle AttackHandle;                      // 0x20
    BSSoundHandle ReverbHandle;                    // 0x28
};

enum
{
    EXTRA_REF_WEAPON_SOUNDS = 0xd2,
};

namespace TESAudio
{
    void PlayWeaponFireSounds(const BGSSoundKeywordMapping& arMapping, NiAVObject& arObject, BSSoundHandle& arSound, BSSoundHandle& arSound2D) throw();
}

class TESObjectREFR;

ExtraRefWeaponSounds* SetupWeaponSounds(TESObjectREFR& arRef) throw();   // SetupWeaponSounds (anonymous namespace): adds the sounds extra data

// src: PC_PDB_2019 (TESObjectREFR: Get3D in vtable slot 140, the extra data list at 0x100)
class TESObjectREFR
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

    void PlayWeaponFireSounds();
    // The weapon sounds kept in the extra data, read under the list's lock.
    ExtraRefWeaponSounds* GetWeaponSounds() const
    {
        ExtraDataList* pList = spExtraList;
        BSAutoReadLock kLock(&pList->ExtraRWLock);
        return reinterpret_cast<ExtraRefWeaponSounds*>(pList->ExtraData.GetExtraData(EXTRA_REF_WEAPON_SOUNDS));
    }

    char cRefData[0x100 - 0x08];
    ExtraDataList* spExtraList;          // 0x100
};

// Plays the weapon fire sounds kept with the reference, setting them up first if needed.
// src: PC_PDB_2019 0x14047e380
void TESObjectREFR::PlayWeaponFireSounds()
{
    ExtraRefWeaponSounds* pextra = GetWeaponSounds();
    if (!pextra)
        pextra = SetupWeaponSounds(*this);
    NiAVObject* psoundNode = Get3D();
    if (pextra && psoundNode)
        TESAudio::PlayWeaponFireSounds(*pextra->pMapping, *psoundNode, pextra->AttackHandle, pextra->ReverbHandle);
}
}   // namespace ns_TESObjectREFR_PlayWeaponFireSounds

// @f4 0x14047e560  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1252
namespace ns_TESObjectREFR_GetHealth {

class ActorValueOwner {
public:
    virtual void v00();
    virtual float GetActorValue(void* info);
};

struct ActorValue {
    uint8_t unk00[0xd8];
    void* pHEALTH;
};
ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

struct TESForm {
    uint8_t unk000[0x1a];
    uint8_t cFormType;
    uint8_t unk01b[0x3d];
    ActorValueOwner valueOwner;
    uint8_t unk060[0x80];
    void* data_pObjectReference;
    uint8_t unk0e8[0x18];
    void* spExtraList;
    uint8_t unk108[0x28];
    uint32_t flags;
};

float ExtraDataList_GetHealth(void* extraList, void* baseForm);

// Returns the reference's health.
float TESObjectREFR_GetHealth(TESForm* form) {
    TESForm* actor = form->cFormType == 0x41 ? form : 0;
    if (actor) {
        if ((actor->flags & 0x1e0000) == 0xe0000) {
            return 100.0f;
        }
        void* health = BSTSingletonImplicit_ActorValue_QInstance()->pHEALTH;
        return actor->valueOwner.GetActorValue(health);
    }
    return ExtraDataList_GetHealth(form->spExtraList, form->data_pObjectReference);
}
}   // namespace ns_TESObjectREFR_GetHealth

// @f4 0x14047e5d0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1285
namespace ns_TESObjectREFR_SetHealth {
struct TESObjectREFR;

struct TESObjectREFR
{
	char pad00[0xe0];
	unsigned __int64 data_pObjectReference;
	char pade8[0x18];
	unsigned __int64 spExtraList;
    void SetHealth(float afArg1);
};

void ExtraDataList_SetHealth(unsigned __int64, unsigned __int64, float);

void TESObjectREFR::SetHealth(float afVal)
{
	ExtraDataList_SetHealth(spExtraList, data_pObjectReference, afVal);
}
}   // namespace ns_TESObjectREFR_SetHealth

// @f4 0x14047e5f0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1274
namespace ns_TESObjectREFR_GetItemHealthPercent {
// TESObjectREFR_GetItemHealthPercent: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_GetHealthPerc();
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    ExtraDataList* spExtraList;  // 100

    void TESObjectREFR_GetItemHealthPercent();
};

void TESObjectREFR::TESObjectREFR_GetItemHealthPercent()
{
    spExtraList->ExtraDataList_GetHealthPerc();
}
}   // namespace ns_TESObjectREFR_GetItemHealthPercent

// @f4 0x14047e770  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1373
#pragma push_macro("LocalExtraDataList")
#pragma push_macro("LocalFormTypeBits")
#pragma push_macro("LocalLOADED_REF_DATA")
#pragma push_macro("LocalTESForm")
#pragma push_macro("LocalTESObjectREFR")
namespace ns_TESObjectREFR_SetRadius {
// addr: 0x14047e770
// src: public symbol name, PC_PDB_2019 0x14047e770
// TESObjectREFR::SetRadius: stores a radius on the reference extra data and loaded data.

#define LocalFormTypeBits FormTypeBits
#define LocalTESForm TESForm
#define LocalLOADED_REF_DATA LOADED_REF_DATA
#define LocalExtraDataList ExtraDataList
#define LocalTESObjectREFR TESObjectREFR

struct LocalFormTypeBits
{
    unsigned int reserved : 16;
    unsigned int kind : 8;
    unsigned int rest : 8;
};

struct TESBoundObject
{
    char          padding0[0x10];
    unsigned int  iFormFlags;
    char          padding14[4];
    LocalFormTypeBits  typeBits;
    char          padding1c[0x130];
    unsigned int  cellRadiusValue;
};

struct LOADED_REF_DATA
{
    char  padding0[0x1c];
    float fCachedRadius;
};

struct ExtraDataList
{
    void SetRadius(float afVal);
};

extern TESBoundObject* pMapMarker;
extern int      iMapMarkerRevealDistance_uValue_str;

struct TESObjectREFR
{
    char              padding0[0x10];
    unsigned int      iFormFlags;
    char              padding14[0xcc];
    TESBoundObject*          data_pObjectReference;
    char              paddinge8[8];
    LOADED_REF_DATA*  pLoadedData;
    char              paddingf8[8];
    ExtraDataList*    spExtraList;

    bool IsMarker() const;
    void SetRadius(float afVal);
};


void TESObjectREFR::SetRadius(float afVal)
{
    float radius = 0.0f;

    if (IsMarker() && ((unsigned char)(iFormFlags >> 13) & 1))
        radius = afVal;

    TESBoundObject* pParent = data_pObjectReference;
    switch (pParent->typeBits.kind)
    {
    case 0x22:
    {
        float cellRadius = (float)pParent->cellRadiusValue;
        bool same;
        if (cellRadius > afVal)
            same = !((cellRadius - afVal) >= 0.001f);
        else
            same = !((afVal - cellRadius) >= 0.001f);
        if (!same)
            radius = afVal - cellRadius;
        break;
    }
    case 0x24:
        if (pParent == pMapMarker)
        {
            radius = afVal;
            float worldRadius = (float)iMapMarkerRevealDistance_uValue_str;
            bool same;
            if (worldRadius > afVal)
                same = !((worldRadius - afVal) >= 0.001f);
            else
                same = !((afVal - worldRadius) >= 0.001f);
            if (same)
                radius = 0.0f;
        }
        break;
    }

    spExtraList->SetRadius(radius);
    if (pLoadedData)
        pLoadedData->fCachedRadius = radius;
}
}   // namespace ns_TESObjectREFR_SetRadius
#pragma pop_macro("LocalExtraDataList")
#pragma pop_macro("LocalFormTypeBits")
#pragma pop_macro("LocalLOADED_REF_DATA")
#pragma pop_macro("LocalTESForm")
#pragma pop_macro("LocalTESObjectREFR")

// @f4 0x14047e870  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1415
// Looks a value up on the owner.  src: traced callee
extern "C" float ExtraDataList_GetLightFOV(void* p);

// The effect object.  src: reasoned name
struct EffectObject {
    uint8_t m_pad000[0x1a];
    uint8_t cFormType;     // +0x1a
    uint8_t m_pad01b[0x141];
    float m_fField15c;      // +0x15c
};

// The owner.  src: reasoned name
struct EffectOwner {
    uint8_t m_pad000[0xe0];
    EffectObject* data_pObjectReference;   // +0xe0
    uint8_t m_pad0e8[0x18];
    void* spExtraList;           // +0x100
};

// Returns the object's base value plus the looked-up contribution.  src: reasoned name
float TESObjectREFR_GetFOV(EffectOwner* self)
{
    EffectObject* object = self->data_pObjectReference;
    float fVal = 0.0f;

    if (object->cFormType == 0x22)
    {
        fVal = object->m_fField15c;
        fVal += ExtraDataList_GetLightFOV(self->spExtraList);
    }

    return fVal;
}

// @f4 0x14047ea70  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1549
struct TESObjectREFR_GetShadowDepthBias_Form
{
    uint8_t unk00[0x1a];
    uint8_t cFormType; // 0x1a
};

struct TESObjectREFR_GetShadowDepthBias_Data;
float ExtraDataList_GetLightShadowDepthBias(TESObjectREFR_GetShadowDepthBias_Data* data);

// Reasoned: the value of the data at 0x100 when the form at 0xe0 is of type 0x22, else 0.
struct TESObjectREFR_GetShadowDepthBias_Object
{
    float TESObjectREFR_GetShadowDepthBias() const;

    uint8_t             unk00[0xe0];
    TESObjectREFR_GetShadowDepthBias_Form* form;   // 0xe0
    uint8_t             unkE8[0x18];
    TESObjectREFR_GetShadowDepthBias_Data* data;   // 0x100
};

float TESObjectREFR_GetShadowDepthBias_Object::TESObjectREFR_GetShadowDepthBias() const
{
    if (form->cFormType == 0x22)
        return ExtraDataList_GetLightShadowDepthBias(data);
    return 0.0f;
}

// @f4 0x14047eaa0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1566
namespace ns_TESObjectREFR_SetShadowDepthBias {
struct Tag {};

struct Object
{
    uint8_t pad0[0x1a];
    uint8_t cFormType;
};

class ExtraDataList;
struct TESObjectREFR
{
    uint8_t pad0[0xe0];
    Object* data_pObjectReference;
    uint8_t pade8[0x18];
    ExtraDataList* spExtraList;
    void SetShadowDepthBias(Tag);
};

void ExtraDataList_SetLightShadowDepthBias(void*);

void TESObjectREFR::SetShadowDepthBias(Tag)
{
    if (data_pObjectReference->cFormType == 0x22)
    {
        ExtraDataList_SetLightShadowDepthBias(spExtraList);
    }
}
}   // namespace ns_TESObjectREFR_SetShadowDepthBias

// @f4 0x14047ebc0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1648
namespace ns_TESObjectREFR_GetTimeLeft {
// addr: 0x14047ebc0
// src: reasoned from the PC_PDB_2019 name TESObjectREFR::GetTimeLeft at 0x14047ebc0

struct BSExtraData
{
    char pad00[0x18];
    float timeLeft;
};


struct ReadLockGuard
{
    BSReadWriteLock* lock;
};

struct ExtraDataList
{
    char pad00[0x08];
    char ExtraData[0x18];
    BSReadWriteLock ExtraRWLock;
};

struct TESBoundObject
{
    char pad000[0x1a];
    uint8_t cFormType;
    char pad01b[0x148 - 0x1b];
    int32_t timeLeft;
};

struct TESObjectREFR
{
    char pad000[0xe0];
    TESBoundObject* data_pObjectReference;
    char pad0e8[0x100 - 0xe8];
    ExtraDataList* spExtraList;
    float GetTimeLeft();
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
BSExtraData* BaseExtraList_GetExtraData(void* baseList, uint8_t type);

// Returns the time left stored on the reference, or the base object's default time.
float TESObjectREFR::GetTimeLeft()
{
    float result = -1.0f;
    if (data_pObjectReference->cFormType == 0x22) {
        TESBoundObject* base = data_pObjectReference;
        if (base) {
            ExtraDataList* list = spExtraList;
            BSExtraData* extra;
            {
                ReadLockGuard guard = { &list->ExtraRWLock };
                BSReadWriteLock_LockForRead(guard.lock);
                extra = BaseExtraList_GetExtraData(list->ExtraData, EXTRA_TIMELEFT);
                if (guard.lock)
                    BSReadWriteLock_UnlockRead(guard.lock);
            }
            if (extra)
                result = extra->timeLeft;
            else
                result = (float)base->timeLeft;
        }
    }
    return result;
}
}   // namespace ns_TESObjectREFR_GetTimeLeft

// @f4 0x14047ed20  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3545
namespace ns_TESObjectREFR_GetOwner {
struct TESObjectREFR;

struct TESObjectREFR
{
	char pad00[0x100];
	unsigned __int64 spExtraList;
    void GetOwner();
};

unsigned __int64 ExtraDataList_GetOwnerAsNPC(unsigned __int64);
void ExtraDataList_GetOwnerFaction(unsigned __int64);

void TESObjectREFR::GetOwner()
{
	unsigned __int64 u1002 = ExtraDataList_GetOwnerAsNPC(spExtraList);
	if (!u1002)
	{
	unsigned __int64 v0 = u1002;
	ExtraDataList_GetOwnerFaction(spExtraList);
	return;
	}
}
}   // namespace ns_TESObjectREFR_GetOwner

// @f4 0x14047ed60  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3531
namespace ns_TESObjectREFR_GetOwnerAsNPC {
// TESObjectREFR_GetOwnerAsNPC: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_GetOwnerAsNPC();
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    ExtraDataList* spExtraList;  // 100

    void TESObjectREFR_GetOwnerAsNPC();
};

void TESObjectREFR::TESObjectREFR_GetOwnerAsNPC()
{
    spExtraList->ExtraDataList_GetOwnerAsNPC();
}
}   // namespace ns_TESObjectREFR_GetOwnerAsNPC

// @f4 0x14047ed80  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3538
namespace ns_TESObjectREFR_GetOwnerAsFaction {
// TESObjectREFR_GetOwnerAsFaction: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_GetOwnerFaction();
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    ExtraDataList* spExtraList;  // 100

    void TESObjectREFR_GetOwnerAsFaction();
};

void TESObjectREFR::TESObjectREFR_GetOwnerAsFaction()
{
    spExtraList->ExtraDataList_GetOwnerFaction();
}
}   // namespace ns_TESObjectREFR_GetOwnerAsFaction

// @f4 0x14047eda0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3557
namespace ns_TESObjectREFR_GetOwnerRawForm {
struct NiRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;              // 0x08
};


struct BGSEncounterZone
{
    char pad00[0x1a];
    uint8_t cFormType;                 // 0x1a
    char pad1b[0x20 - 0x1b];
    TESForm* Data_pZoneOwner;                      // 0x20
};

struct DoorTeleportData
{
    char pad00[8];
    uint32_t hLinkedDoor;                  // 0x08
};

struct TESObjectREFR
{
    char pad00[0x1a];
    uint8_t cFormType;                                // 0x1a
    char pad1b[0x20 - 0x1b];
    NiRefObject handleRefObject;       // 0x20
    char pad30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;                                // 0xb8
    char padc0[0xe0 - 0xc0];
    BGSEncounterZone* baseForm;                        // 0xe0
    char pade8[0x100 - 0xe8];
    ExtraDataList* spExtraList;              // 0x100
    void* GetOwnerRawForm();
};

struct NiPointer_TESObjectREFR
{
    TESObjectREFR* m_pObject;
};

bool ResolveHandle(const uint32_t* handle, NiPointer_TESObjectREFR& out);
void* ExtraDataList_GetOwner(ExtraDataList* list);
DoorTeleportData* ExtraDataList_GetTeleport(ExtraDataList* list);
BGSEncounterZone* TESObjectREFR_GetEncounterZone(TESObjectREFR* ref);
void* TESObjectCELL_GetOwner(void* cell);
extern BGSEncounterZone* BGSEncounterZone_pNoZone;

static TESObjectREFR* LookupRef(uint32_t handle)
{
    NiPointer_TESObjectREFR sp;
    sp.m_pObject = 0;
    ResolveHandle(&handle, sp);
    return sp.m_pObject;
}

void* TESObjectREFR::GetOwnerRawForm()
{
    void* powner = ExtraDataList_GetOwner(spExtraList);
    TESObjectREFR* actor = cFormType == 0x41 ? this : 0;
    if (actor)
        return powner;
    if (!powner)
    {
        DoorTeleportData* ptel = ExtraDataList_GetTeleport(spExtraList);
        if (ptel)
        {
            TESObjectREFR* ref = LookupRef(ptel->hLinkedDoor);
            if (ref)
            {
                powner = ExtraDataList_GetOwner(ref->spExtraList);
                NiRefObject* o = &ref->handleRefObject;
                if (((_InterlockedExchangeAdd(&o->m_uiRefCount, -1) - 1) & 0x3ff) == 0)
                    o->DeleteThis();
            }
        }
        if (!powner)
        {
            BGSEncounterZone* base = baseForm;
            if (!(base && (base->cFormType == FURN_ID || base->cFormType == TERM_ID)))
            {
                uint8_t type = base->cFormType;
                if (!(type == 0x1b || type == 0x20 || type == 0x31))
                {
                    BGSEncounterZone* pzone = TESObjectREFR_GetEncounterZone(this);
                    if (pzone && pzone != BGSEncounterZone_pNoZone)
                        powner = pzone->Data_pZoneOwner;
                    if (!powner && pParentCell)
                        powner = TESObjectCELL_GetOwner(pParentCell);
                }
            }
        }
    }
    return powner;
}
}   // namespace ns_TESObjectREFR_GetOwnerRawForm

// @f4 0x14047eed0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3599
namespace ns_TESObjectREFR_GetOwnershipGlobal {
// addr: 0x14047eed0
// src: reasoned; PC_PDB_2019 0x14047eed0 (TESObjectREFR::GetOwnershipGlobal); RTTI (BSHandleRefObject)

struct TESGlobal;
struct TESObjectCELL;
struct DoorTeleportData;

struct NiRefObject
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;       // 0x08
};

class ExtraDataList;
struct TESObjectREFR
{
    char pad00[0x20];
    NiRefObject handleRefObject;   // 0x20
    char pad30[0x88];
    TESObjectCELL* pParentCell;          // 0xb8
    char padc0[0x40];
    ExtraDataList* spExtraList;                               // 0x100
    TESGlobal* GetOwnershipGlobal();
};

template <class T>
struct NiPointer
{
    T* m_pObject;

    ~NiPointer() throw()
    {
        if (m_pObject)
        {
            NiRefObject* o = &m_pObject->handleRefObject;
            if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

TESGlobal* ExtraDataList_GetGlobal(void* extraList) throw();
DoorTeleportData* ExtraDataList_GetTeleport(void* extraList) throw();
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, TESObjectREFR** out) throw();
void GetLinkedDoorFromTeleportData_DoorTeleportData_BSPointerHandleSmartPointer(DoorTeleportData* teleport, TESObjectREFR** out) throw();
TESGlobal* TESObjectCELL_GetOwnershipGlobal(TESObjectCELL* cell) throw();

TESGlobal* TESObjectREFR::GetOwnershipGlobal()
{
    TESGlobal* global = ExtraDataList_GetGlobal(spExtraList);
    if (!global)
    {
        {
            DoorTeleportData* ptel = ExtraDataList_GetTeleport(spExtraList);
            uint32_t handle = BSUntypedPointerHandle_21_5_hNull;
            TESObjectREFR* linked = 0;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &linked);
            GetLinkedDoorFromTeleportData_DoorTeleportData_BSPointerHandleSmartPointer(ptel, &linked);
            NiPointer<TESObjectREFR> spdoor;
            spdoor.m_pObject = linked;
            if (spdoor.m_pObject)
                global = ExtraDataList_GetGlobal(spdoor.m_pObject->spExtraList);
        }
        if (!global && pParentCell)
            global = TESObjectCELL_GetOwnershipGlobal(pParentCell);
    }
    return global;
}
}   // namespace ns_TESObjectREFR_GetOwnershipGlobal

// @f4 0x14047efb0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3632
namespace ns_TESObjectREFR_GetOwnershipRank {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};


class TESObjectREFR;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    int GetRank() const throw();
    DoorTeleportData* GetTeleport() const throw();
};

// A smart pointer looked up from a handle.  src: PC_PDB_2019 (BSPointerHandleSmartPointer)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ObjectRefSmartPointer;

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer
__declspec(noalias) void GetLinkedDoorFromTeleportData(DoorTeleportData* apTeleport, ObjectRefSmartPointer& arspdoor) throw();

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;   // the invalid reference handle

// src: PC_PDB_2019 (BGSEncounterZone: its owner rank at 0x30)
class BGSEncounterZone
{
public:
    char cData00[0x30];
    signed char Data_iOwnerRank;   // 0x30
};

extern BGSEncounterZone* BGSEncounterZone_pNoZone;   // the default encounter zone


// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: its BSHandleRefObject at 0x20, spExtraList at 0x100)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    __declspec(noalias) virtual bool AddChange(int aiChangeFlags) throw();   // slot 13 (+0x68)

    int GetOwnershipRank();
    BGSEncounterZone* GetEncounterZone() const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20 - 8];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0xb8 - 0x30];
    TESObjectCELL* pParentCell;           // 0xb8
    char cReferenceDataC0[0x100 - 0xc0];
    ExtraDataList* pExtraList;            // 0x100
};

// The reference's ownership rank: its own, else that of the door it links to, its encounter zone or its cell (0 when
// none has one).
// src: PC_PDB_2019 0x14047efb0
int TESObjectREFR::GetOwnershipRank()
{
    int irank = pExtraList->GetRank();
    if (irank == -1)
    {
        DoorTeleportData* ptel = pExtraList->GetTeleport();
        BSPointerHandle<TESObjectREFR> hDoor = BSUntypedPointerHandle_21_5_hNull;
        ObjectRefSmartPointer spdoor;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hDoor, spdoor);
        GetLinkedDoorFromTeleportData(ptel, spdoor);
        if (spdoor)
            irank = spdoor->pExtraList->GetRank();
    }
    if (irank == -1)
    {
        BGSEncounterZone* pzone = GetEncounterZone();
        if (pzone && pzone != BGSEncounterZone_pNoZone)
            irank = pzone->Data_iOwnerRank;
        if (irank == -1)
        {
            if (pParentCell)
                irank = pParentCell->GetOwnershipRank();
            if (irank == -1)
                irank = 0;
        }
    }
    return irank;
}
}   // namespace ns_TESObjectREFR_GetOwnershipRank

// @f4 0x14047f0b0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3515
extern "C" {
    void* ExtraDataList_GetOwner(void* param_rcx);
}

extern "C" bool TESObjectREFR_GetHasOwner(void** self)
{
    struct TargetContainer {
        uint8_t unk00[0x100];
        void* target;
    };

    TargetContainer* container = (TargetContainer*)self;
    void* target = container->target;
    void* result = ExtraDataList_GetOwner(target);

    return (result != nullptr);
}

// @f4 0x14047f0e0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3670
namespace ns_TESObjectREFR_SetOwner {
struct RefCounted;
struct RefCountedVtbl {
    void* f00;
    void (*DeleteThis)(__int64 self); // +0x08 (takes the object address as an integer)
};
struct RefCounted {
    RefCountedVtbl* vtbl; // +0x00
    long refCount;        // +0x08 (low 10 bits are the count)
};
struct TESObjectREFR;
struct NodeVtbl {
    void* f00[13];
    int (*AddChange)(TESObjectREFR* self, int flag); // +0x68
};
struct TESObjectREFR {
    NodeVtbl* vtbl;    // +0x00
    char pad08[0x18];
    RefCounted handle; // +0x20
    char pad30[0xD0];
    __int64 spExtraList;     // +0x100
    void SetOwner(__int64 arg);
};

extern unsigned char BSUntypedPointerHandle_21_5_hNull_global[]; // int default handle value
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(int* handleValue, TESObjectREFR** outNode);
void ExtraDataList_SetOwnership(__int64 inner, __int64 arg, int flags);
__int64 ExtraDataList_GetTeleport(__int64 inner);
void GetLinkedDoorFromTeleportData_DoorTeleportData_BSPointerHandleSmartPointer(__int64 source, TESObjectREFR** outNode);

void TESObjectREFR::SetOwner(__int64 apOwner)
{
    ExtraDataList_SetOwnership(spExtraList, apOwner, 0);
    vtbl->AddChange(this, 64);
    __int64 source = ExtraDataList_GetTeleport(spExtraList);

    TESObjectREFR* linked;
    {   // Q14: address-taken locals live in a block that ends before the final call
        int handleValue = *(int*)BSUntypedPointerHandle_21_5_hNull_global;
        TESObjectREFR* spdoor = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handleValue, &spdoor);
        GetLinkedDoorFromTeleportData_DoorTeleportData_BSPointerHandleSmartPointer(source, &spdoor);
        linked = spdoor;
    }
    if (linked) {
        ExtraDataList_SetOwnership(linked->spExtraList, 0, 0);
        linked->vtbl->AddChange(linked, 64);
        RefCounted* handle = &linked->handle;
        if ((_InterlockedDecrement(&handle->refCount) & 1023) == 0)
            handle->vtbl->DeleteThis((__int64)handle); // Q14: tail call through a vtable function pointer; a pointer argument would cost the tail call
    }
}
}   // namespace ns_TESObjectREFR_SetOwner

// @f4 0x14047f1a0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3691
namespace ns_TESObjectREFR_SetGlobal {
struct RefCounted;
struct RefCountedVtbl {
    void* f00;
    void (*DeleteThis)(__int64 self); // +0x08 (takes the object address as an integer)
};
struct RefCounted {
    RefCountedVtbl* vtbl; // +0x00
    long refCount;        // +0x08 (low 10 bits are the count)
};
struct TESObjectREFR;
struct NodeVtbl {
    void* f00[13];
    int (*AddChange)(TESObjectREFR* self, int flag); // +0x68
};
struct TESObjectREFR {
    NodeVtbl* vtbl;    // +0x00
    char pad08[0x18];
    RefCounted handle; // +0x20
    char pad30[0xD0];
    __int64 spExtraList;     // +0x100
    void SetGlobal(__int64 arg);
};

extern unsigned char BSUntypedPointerHandle_21_5_hNull_global[]; // int default handle value
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(int* handleValue, TESObjectREFR** outNode);
void ExtraDataList_SetGlobal(__int64 inner, __int64 arg);
__int64 ExtraDataList_GetTeleport(__int64 inner);
void GetLinkedDoorFromTeleportData_DoorTeleportData_BSPointerHandleSmartPointer(__int64 source, TESObjectREFR** outNode);

void TESObjectREFR::SetGlobal(__int64 apGlobal)
{
    ExtraDataList_SetGlobal(spExtraList, apGlobal);
    vtbl->AddChange(this, 64);
    __int64 source = ExtraDataList_GetTeleport(spExtraList);

    TESObjectREFR* linked;
    {   // Q14: address-taken locals live in a block that ends before the final call
        int handleValue = *(int*)BSUntypedPointerHandle_21_5_hNull_global;
        TESObjectREFR* spdoor = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handleValue, &spdoor);
        GetLinkedDoorFromTeleportData_DoorTeleportData_BSPointerHandleSmartPointer(source, &spdoor);
        linked = spdoor;
    }
    if (linked) {
        ExtraDataList_SetGlobal(linked->spExtraList, 0);
        linked->vtbl->AddChange(linked, 64);
        RefCounted* handle = &linked->handle;
        if ((_InterlockedDecrement(&handle->refCount) & 1023) == 0)
            handle->vtbl->DeleteThis((__int64)handle); // Q14: tail call through a vtable function pointer; a pointer argument would cost the tail call
    }
}
}   // namespace ns_TESObjectREFR_SetGlobal

// @f4 0x14047f320  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3734
namespace ns_TESObjectREFR_RemoveOwner {
struct NiRefObject {
    virtual void Unknown00();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

class ExtraDataList;
class TESObjectREFR {
public:
    virtual void Slot00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot05();
    virtual void Slot06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void SetState(int state);

    void TESObjectREFR_RemoveOwner();
    void Reset();

    char unknown8[0x18];
    NiRefObject counter;
    char unknown30[0xd0];
    ExtraDataList* spExtraList;
};

void ExtraDataList_SetOwnership(void* widget, int first, int second);
void ExtraDataList_SetGlobal(void* widget, int value);
void ExtraDataList_SetRank(void* widget, int value);
void* ExtraDataList_GetTeleport(void* widget);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint32_t* handle, TESObjectREFR** result);
void GetLinkedDoorFromTeleportData_DoorTeleportData_BSPointerHandleSmartPointer(void* owner, TESObjectREFR** target);

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void TESObjectREFR::Reset()
{
    ExtraDataList_SetOwnership(spExtraList, 0, 0);
    ExtraDataList_SetGlobal(spExtraList, 0);
    ExtraDataList_SetRank(spExtraList, -1);
    SetState(0x40);
}

// Resets this object, then resets the object registered under the global handle after handing it the owner.
void TESObjectREFR::TESObjectREFR_RemoveOwner()
{
    Reset();
    void* ptel = ExtraDataList_GetTeleport(spExtraList);
    uint32_t handle = BSUntypedPointerHandle_21_5_hNull;
    TESObjectREFR* spdoor = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &spdoor);
    GetLinkedDoorFromTeleportData_DoorTeleportData_BSPointerHandleSmartPointer(ptel, &spdoor);
    TESObjectREFR* other = spdoor;
    if (other) {
        other->Reset();
        NiRefObject* held = &other->counter;
        if ((_InterlockedDecrement((long*)&held->m_uiRefCount) & 0x3ff) == 0) {
            held->DeleteThis();
        }
    }
}
}   // namespace ns_TESObjectREFR_RemoveOwner

// @f4 0x14047f420  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3759
namespace ns_TESObjectREFR_GetEncounterZone {
struct ReferenceBase;
struct ObjectTemplate;
struct ObjectInstance;
struct InstanceData;

struct TESObjectREFR
{
    void* vtable;
    uintptr_t SourceFiles;
    uintptr_t referenceData10;
    uintptr_t referenceData18;
    uintptr_t referenceData20;
    uintptr_t referenceData28;
    uintptr_t referenceData30;
    uintptr_t referenceData38;
    uintptr_t referenceData40;
    uintptr_t referenceData48;
    uintptr_t referenceData50;
    uintptr_t referenceData58;
    uintptr_t mLock;
    uintptr_t pSinksA_pBuffer;
    uintptr_t referenceData70;
    uintptr_t referenceData78;
    uintptr_t pPendingRegistersA_pBuffer;
    uintptr_t referenceData88;
    uintptr_t referenceData90;
    uintptr_t pPendingUnregistersA_pBuffer;
    uintptr_t referenceDataA0;
    uintptr_t referenceDataA8;
    uintptr_t referenceDataB0;
    ReferenceBase* pParentCell;
    uintptr_t referenceDataC0;
    uintptr_t referenceDataC8;
    uint64_t instanceKey;
    uintptr_t referenceDataD8;
    uintptr_t data_pObjectReference;
    uintptr_t referenceDataE8;
    uintptr_t pLoadedData;
    uintptr_t pInventoryList;
    ExtraDataList* spExtraList;
    InstanceData* GetEncounterZone();
};

InstanceData* ExtraDataList_GetEncounterZone(ExtraDataList* list);
ObjectInstance* ExtraDataList_GetLocation(ExtraDataList* list);
InstanceData* TESObjectCELL_GetEncounterZone(ReferenceBase* base);
ObjectTemplate* TESObjectREFR_GetWorldSpace(TESObjectREFR* reference);
ObjectInstance* TESWorldSpace_GetLocationForWorldCoord(ObjectTemplate* objectTemplate, const uint64_t* key);
InstanceData* BGSLocation_GetEncounterZone(ObjectInstance* instance, bool resolve);
InstanceData* TESWorldSpace_GetEncounterZone(ObjectTemplate* objectTemplate);

InstanceData*TESObjectREFR::GetEncounterZone()
{
    InstanceData* data = ExtraDataList_GetEncounterZone(spExtraList);
    if (data)
        return data;

    if (pParentCell)
    {
        data = TESObjectCELL_GetEncounterZone(pParentCell);
        if (data)
            return data;
    }

    ObjectTemplate* pworld = TESObjectREFR_GetWorldSpace(this);
    if (pworld)
    {
        ObjectInstance* ploc = TESWorldSpace_GetLocationForWorldCoord(pworld, &instanceKey);
        if (ploc)
        {
            InstanceData* resolved = BGSLocation_GetEncounterZone(ploc, true);
            if (resolved)
                return resolved;
        }
        return TESWorldSpace_GetEncounterZone(pworld);
    }

    ObjectInstance* ploc = ExtraDataList_GetLocation(spExtraList);
    if (ploc)
        return BGSLocation_GetEncounterZone(ploc, true);
    return data;
}
}   // namespace ns_TESObjectREFR_GetEncounterZone

// @f4 0x14047f500  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3798
namespace ns_TESObjectREFR_GetLocationEncounterZone {
class TESObjectREFR;
extern "C" void* TESObjectCELL_GetEncounterZone(void* self);
extern "C" void* TESObjectREFR_GetWorldSpace(void* self);
extern "C" void* TESWorldSpace_GetEncounterZone(void* self);

extern "C" void* TESObjectREFR_GetLocationEncounterZone(layout::TESObjectREFR* self)
{
    void* cell = self->pParentCell;
    if (cell != nullptr) {
        return TESObjectCELL_GetEncounterZone(cell);
    }
    void* pworld = TESObjectREFR_GetWorldSpace(self);
    if (pworld != nullptr) {
        return TESWorldSpace_GetEncounterZone(pworld);
    }
    return nullptr;
}
}   // namespace ns_TESObjectREFR_GetLocationEncounterZone

// @f4 0x14047f540  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3813
namespace ns_TESObjectREFR_SetEncounterZone {
class TESObjectREFR;

class TESObjectREFR
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange(unsigned int);
	char pad08[0xf8];
	unsigned __int64 spExtraList;
public:
    void SetEncounterZone();
};

void ExtraDataList_SetEncounterZone(unsigned __int64);

void TESObjectREFR::SetEncounterZone()
{
	ExtraDataList_SetEncounterZone(spExtraList);
	AddChange(0x20000000);
}
}   // namespace ns_TESObjectREFR_SetEncounterZone

// @f4 0x14047f570  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:4129
namespace ns_TESObjectREFR_GetCalcLevel_bool {
inline float FloatTrim(float afVal) { return static_cast<float>(static_cast<int>(afVal)); }
inline float FloatFloor(float afVal)
{
    float fTrim = FloatTrim(afVal);
    if (afVal - fTrim >= 0.0f)
        return fTrim;
    return fTrim - 1.0f;
}
inline int FloatToIntFloor(float afVal) { return static_cast<int>(FloatFloor(afVal)); }
inline int WorldToCellCoord(float afVal) { return FloatToIntFloor(afVal) >> 12; }
class BGSEncounterZone;
class TESWorldSpace;

extern BGSEncounterZone* BGSEncounterZone_pNoZone;
extern Actor* pPlayer;
extern unsigned short ileveladjust;
extern int iCalcLevelAdjustUp_uValue_str;
extern unsigned short iCalcLevelAdjustDown_uValue_str;


class BGSEncounterZone
{
public:
    unsigned char ucPad00[0x44];     // 0x00
    unsigned short GameData_sZoneLevel;          // 0x44

    unsigned short GetCalcedZoneLevel();
};

class TESWorldSpace
{
public:
    unsigned char ucPad00[0x2C0];    // 0x00
    void* pLvlDataCellA;                 // 0x2C0

    unsigned int GetDefaultLevelForCell(int iX, int iY) const;
};

class TESObjectREFR;

extern TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* pThis);

class TESObjectREFR
{
public:
    unsigned char ucPad00[0xD0];     // 0x00
    float data_Location_x;                     // 0xD0
    float data_Location_y;                     // 0xD4
    unsigned char ucPadD8[0x110 - 0xD8];

    BGSEncounterZone* GetEncounterZone() const;
    unsigned short GetCalcLevel(bool abAllowShift) const;
};


// src: PC_PDB_2019 0x14047f570
unsigned short TESObjectREFR::GetCalcLevel(bool abAllowShift) const
{
    unsigned short usLevel;
    BGSEncounterZone* pZone = GetEncounterZone();
    if (pZone && pZone != BGSEncounterZone_pNoZone)
    {
        if (pZone->GameData_sZoneLevel)
            usLevel = pZone->GameData_sZoneLevel;
        else
            usLevel = pZone->GetCalcedZoneLevel();
    }
    else
    {
        TESWorldSpace* pWorld = TESObjectREFR_GetWorldSpace(const_cast<TESObjectREFR*>(this));
        if (pWorld && pWorld->pLvlDataCellA)
            usLevel = (unsigned short)pWorld->GetDefaultLevelForCell(WorldToCellCoord(data_Location_x), WorldToCellCoord(data_Location_y));
        else
            usLevel = pPlayer->GetLevel();
    }

    if (abAllowShift)
    {
        unsigned short usShift = ++ileveladjust;
        if (usShift > iCalcLevelAdjustUp_uValue_str)
        {
            usShift = (unsigned short)-iCalcLevelAdjustDown_uValue_str;
            ileveladjust = usShift;
        }
        usLevel += usShift;
    }

    if (usLevel < 1)
        return 1;
    return usLevel;
}
}   // namespace ns_TESObjectREFR_GetCalcLevel_bool

// @f4 0x14047f6b0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3822
namespace ns_TESObjectREFR_SetSayToTopicInfo {
extern "C" {
    void ExtraDataList_SetExtraSayToTopicDialogueItem(void* param1);
}

struct TESObjectREFR {
    void* vtable;
    uint64_t SourceFiles;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t pParentCell;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t data_pObjectReference;
    uint64_t unk_field_29;
    uint64_t pLoadedData;
    uint16_t unk_field_31;
    ExtraDataList* spExtraList;
    void SetSayToTopicInfo();
};

void TESObjectREFR::SetSayToTopicInfo() {
    void* arg_rcx = spExtraList;
    ExtraDataList_SetExtraSayToTopicDialogueItem(arg_rcx);

    void* vtable = this->vtable;
    int32_t arg_edx = 0x80000000;

    typedef void (*VirtualFuncPtr)(TESObjectREFR*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(this, arg_edx);
}
}   // namespace ns_TESObjectREFR_SetSayToTopicInfo

// @f4 0x14047f6e0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3828
namespace ns_TESObjectREFR_SetSayToTopic {
extern "C" {
    void ExtraDataList_SetExtraSayToTopicOnExtra(void* param1);
}

struct TESObjectREFR {
    void* vtable;
    uint64_t SourceFiles;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t pParentCell;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t data_pObjectReference;
    uint64_t unk_field_29;
    uint64_t pLoadedData;
    uint16_t unk_field_31;
    ExtraDataList* spExtraList;
    void SetSayToTopic();
};

void TESObjectREFR::SetSayToTopic() {
    void* arg_rcx = spExtraList;
    ExtraDataList_SetExtraSayToTopicOnExtra(arg_rcx);

    void* vtable = this->vtable;
    int32_t arg_edx = 0x80000000;

    typedef void (*VirtualFuncPtr)(TESObjectREFR*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(this, arg_edx);
}
}   // namespace ns_TESObjectREFR_SetSayToTopic

// @f4 0x14047f710  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3845
namespace ns_TESObjectREFR_SetActorCause {
// Sets the reference's actor cause: stores it in the reference's extra data, then marks the change for saving
// (change flag 0x80000000).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// Bethesda's intrusive smart pointer (after CommonLibF4 BSTSmartPointer.h).
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};


// src: RTTI (TESObjectREFR); extraList after CommonLibF4 TESObjectREFRs.h.
class TESObjectREFR : public TESForm
{
public:
    void SetActorCause(ActorCause* cause);

    unsigned char unknown020[0xE0];
    BSTSmartPointer<ExtraDataList> spExtraList;
};

void TESObjectREFR::SetActorCause(ActorCause* apActorCause)
{
    spExtraList->SetActorCauseExtra(apActorCause);
    AddChange(0x80000000);
}
}   // namespace ns_TESObjectREFR_SetActorCause

// @f4 0x14047f740  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3836

BSExtraData* GetActorCauseExtraData(const ExtraDataList* list);

// The extra data this getter returns: its payload at +0x18.  src: PDB 1.10.155 (name) (registry getter)
struct ExtraActorCause {
    char unknown000[0x18];
    ActorCause* spActorCause;
};

// A reference with its extra data list at +0x100.  src: reasoned name
struct ReferenceWithExtra {
    char unknown000[0x100];
    ExtraDataList* spExtraList;

    ActorCause* TESObjectREFR_GetActorCause();
};

ActorCause* ReferenceWithExtra::TESObjectREFR_GetActorCause()
{
    ExtraActorCause* pextra = (ExtraActorCause*)GetActorCauseExtraData(spExtraList);
    if (pextra)
        return pextra->spActorCause;
    return 0;
}

// @f4 0x14047fac0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1292
namespace ns_TESObjectREFR_GetValue {
struct TESObjectREFR;

struct TESObjectREFR
{
	char pad00[0xe0];
	unsigned __int64 data_pObjectReference;
	char pade8[0x18];
	unsigned __int64 spExtraList;
    void GetValue();
};

unsigned __int64 ExtraDataList_GetInstanceData(unsigned __int64);
void TESValueForm_GetFormValue(unsigned __int64, unsigned __int64);

void TESObjectREFR::GetValue()
{
	unsigned __int64 u1002 = ExtraDataList_GetInstanceData(spExtraList);
	TESValueForm_GetFormValue(data_pObjectReference, u1002);
}
}   // namespace ns_TESObjectREFR_GetValue

// @f4 0x14047faf0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1299
namespace ns_TESObjectREFR_GetActorWidthOrRefDiameter {
class TESObjectREFR;

float TESObjectREFR_GetRadius(const TESObjectREFR* reference);

// src: CommonLibF4 TESObjectREFR::GetActorWidthOrRefDiameter, vtable slot 0x67.
float GetActorWidthOrRefDiameter(const TESObjectREFR* reference)
{
    return TESObjectREFR_GetRadius(reference) * 2.0f;
}
}   // namespace ns_TESObjectREFR_GetActorWidthOrRefDiameter

// @f4 0x14047fb10  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1306
void TESObjectREFR_GetModelBoundHeight();

void TESObjectREFR_GetActorHeightOrRefBound(void)
{
    TESObjectREFR_GetModelBoundHeight();
    return;
}

// @f4 0x14047fb20  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1711
namespace ns_TESObjectREFR_AddTeleport {
class TESObjectREFR;

class TESObjectREFR
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange(unsigned int);
	char pad08[0xf8];
	unsigned __int64 spExtraList;
public:
    unsigned __int64 AddTeleport();
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
unsigned __int64 ExtraDataList_GetTeleport(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 DoorTeleportData_ctor(unsigned __int64);
void ExtraDataList_SetTeleportPtr(unsigned __int64, unsigned __int64);

unsigned __int64 TESObjectREFR::AddTeleport()
{
	unsigned __int64 u1002 = ExtraDataList_GetTeleport(spExtraList);
	unsigned __int64 v1;
	v1 = u1002;
	if (!u1002)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
	unsigned __int64 v0;
	if (r2)
	{
	unsigned __int64 r3 = DoorTeleportData_ctor(r2);
	v0 = r3;
	}
	else
	{
	v0 = 0;
	}
	ExtraDataList_SetTeleportPtr(spExtraList, v0);
	AddChange(0x20000);
	v1 = v0;
	}
	return v1;
}
}   // namespace ns_TESObjectREFR_AddTeleport

// @f4 0x14047fbc0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1730
namespace ns_TESObjectREFR_RemoveTeleport {
class TESObjectREFR;

class BSExtraData {
public:
    char pad[0x18];
    void* target;
};

bool RemoveTeleportExtraData(ExtraDataList* list);
BSExtraData* GetNavmeshPortalExtraData(const ExtraDataList* list);
bool RemoveNavmeshPortalExtraData(ExtraDataList* list);
void NavMesh_DeleteDoorPortalFromTriangle_TESObjectREFR(void* target, TESObjectREFR* owner);

class TESObjectREFR {
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void Notify(uint32_t flags);
    char pad[0x100 - 8];
    ExtraDataList* spExtraList;

    void TESObjectREFR_RemoveTeleport();
};

void TESObjectREFR::TESObjectREFR_RemoveTeleport()
{
    RemoveTeleportExtraData(spExtraList);
    BSExtraData* portal = GetNavmeshPortalExtraData(spExtraList);
    if (portal) {
        void* pnavmesh = portal->target;
        if (pnavmesh)
            NavMesh_DeleteDoorPortalFromTriangle_TESObjectREFR(pnavmesh, this);
        RemoveNavmeshPortalExtraData(spExtraList);
    }
    Notify(0x20000);
}
}   // namespace ns_TESObjectREFR_RemoveTeleport

// @f4 0x14047fc20  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1704
namespace ns_TESObjectREFR_GetTeleport {
// TESObjectREFR_GetTeleport: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_GetTeleport();
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    ExtraDataList* spExtraList;  // 100

    void TESObjectREFR_GetTeleport();
};

void TESObjectREFR::TESObjectREFR_GetTeleport()
{
    spExtraList->ExtraDataList_GetTeleport();
}
}   // namespace ns_TESObjectREFR_GetTeleport

// @f4 0x14047fc40  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1776
extern "C" void* ExtraDataList_GetTeleport(void* self);
extern "C" void* GetLinkedTeleportData(void* self);
extern "C" void* DoorTeleportData_GetTeleportPosition(void* self);
extern "C" void* NiPoint3_ZERO;

extern "C" void* TESObjectREFR_GetLinkedDoorTeleportPosition(layout::TESObjectREFR* self)
{
    void* p = ExtraDataList_GetTeleport(self->spExtraList.pPtr);
    void* ptel = GetLinkedTeleportData(p);
    if (ptel != nullptr) {
        return DoorTeleportData_GetTeleportPosition(ptel);
    }
    return &NiPoint3_ZERO;
}

// @f4 0x14047fc80  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1785
namespace ns_TESObjectREFR_GetLinkedDoorTeleportRotation {
class TESObjectREFR;
extern "C" void* ExtraDataList_GetTeleport(void* self);
extern "C" void* GetLinkedTeleportData(void* self);
extern "C" void* DoorTeleportData_GetTeleportRotation(void* self);
extern "C" void* NiPoint3_ZERO;

extern "C" void* TESObjectREFR_GetLinkedDoorTeleportRotation(TESObjectREFR* self)
{
    void* p = ExtraDataList_GetTeleport(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x100));
    void* ptel = GetLinkedTeleportData(p);
    if (ptel != nullptr) {
        return DoorTeleportData_GetTeleportRotation(ptel);
    }
    return &NiPoint3_ZERO;
}
}   // namespace ns_TESObjectREFR_GetLinkedDoorTeleportRotation

// @f4 0x14047fcc0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1795
namespace ns_TESObjectREFR_GetMapMarkerData {
// TESObjectREFR_GetMapMarkerData: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_GetMapMarkerData();
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    ExtraDataList* spExtraList;  // 100

    void TESObjectREFR_GetMapMarkerData();
};

void TESObjectREFR::TESObjectREFR_GetMapMarkerData()
{
    spExtraList->ExtraDataList_GetMapMarkerData();
}
}   // namespace ns_TESObjectREFR_GetMapMarkerData

// @f4 0x14047fce0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1802
namespace ns_TESObjectREFR_GetMapMarkerName {
uint64_t ExtraDataList_GetMapMarkerData(uint64_t);
uint64_t MapMarkerData_GetLocationName(uint64_t);


uint64_t TESObjectREFR_GetMapMarkerName(TESObjectREFR* self)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(self->spExtraList.pPtr);
    const uint64_t callResult1 = ExtraDataList_GetMapMarkerData(value1);
    if (!(callResult1 == 0)) {
        return MapMarkerData_GetLocationName(callResult1);
    }
    return reinterpret_cast<uintptr_t>("");
}
}   // namespace ns_TESObjectREFR_GetMapMarkerName

// @f4 0x14047fd20  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1813
namespace ns_TESObjectREFR_AddLock {
extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void* ExtraDataList_GetLock(void*);
void MemoryManager_UpdateInitState(void*, void*);
void ExtraDataList_SetLockPtr(void*, void*);
}

struct REFR_LOCK {
    uint8_t cBaseLevel;
    uint64_t pKey;
    uint8_t cFlags;
    uint32_t uiNumTries;
};

struct TESObjectREFR {
    uint8_t pad0[0x100];
    ExtraDataList* spExtraList;
    void* AddLock();
};

void* TESObjectREFR::AddLock()
{
    void* existing = ExtraDataList_GetLock(spExtraList);
    if (existing)
    {
        return existing;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    REFR_LOCK* mem = (REFR_LOCK*)MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false);
    REFR_LOCK* blk;
    if (mem)
    {
        mem->cBaseLevel = 0;
        mem->pKey = 0;
        mem->cFlags = 0;
        mem->uiNumTries = 0;
        blk = mem;
    }
    else
    {
        blk = nullptr;
    }
    ExtraDataList_SetLockPtr(spExtraList, blk);
    return blk;
}
}   // namespace ns_TESObjectREFR_AddLock

// @f4 0x14047fee0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1851
namespace ns_TESObjectREFR_GetLock {
// addr: 0x14047fee0
// src: RTTI (BSHandleRefObject); Gamebryo (NiPointer<T>); reasoned

struct REFR_LOCK;
struct DoorTeleportData;

struct NiRefObject
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;       // 0x08
};

class ExtraDataList;
struct TESObjectREFR
{
    char pad00[0x20];
    NiRefObject handleRefObject;   // 0x20
    char pad30[0xd0];
    ExtraDataList* spExtraList;                               // 0x100
    REFR_LOCK* GetLock() const;
};

template <class T>
struct LocalNiPointer
{
    T* m_pObject;

    ~LocalNiPointer() throw()
    {
        if (m_pObject)
        {
            NiRefObject* o = &m_pObject->handleRefObject;
            if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

REFR_LOCK* ExtraDataList_GetLock(void* extraList) throw();
DoorTeleportData* ExtraDataList_GetTeleport(void* extraList) throw();
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, TESObjectREFR** out) throw();
void GetLinkedDoorFromTeleportData_DoorTeleportData_BSPointerHandleSmartPointer(DoorTeleportData* teleport, TESObjectREFR** out) throw();

REFR_LOCK*TESObjectREFR::GetLock() const
{
    REFR_LOCK* plock = ExtraDataList_GetLock(spExtraList);
    if (!plock)
    {
        DoorTeleportData* ptel = ExtraDataList_GetTeleport(spExtraList);
        uint32_t handle = BSUntypedPointerHandle_21_5_hNull;
        TESObjectREFR* spdoor = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &spdoor);
        GetLinkedDoorFromTeleportData_DoorTeleportData_BSPointerHandleSmartPointer(ptel, &spdoor);
        LocalNiPointer<TESObjectREFR> door;
        door.m_pObject = spdoor;
        if (door.m_pObject)
            plock = ExtraDataList_GetLock(door.m_pObject->spExtraList);
    }
    return plock;
}
}   // namespace ns_TESObjectREFR_GetLock

// @f4 0x14047ff90  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1827
namespace ns_TESObjectREFR_GetMyLock {
// TESObjectREFR_GetMyLock: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_GetLock();
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    ExtraDataList* spExtraList;  // 100

    void TESObjectREFR_GetMyLock();
};

void TESObjectREFR::TESObjectREFR_GetMyLock()
{
    spExtraList->ExtraDataList_GetLock();
}
}   // namespace ns_TESObjectREFR_GetMyLock

// @f4 0x14047ffb0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1867
namespace ns_TESObjectREFR_GetLockLevel {
class TESObjectREFR;
void REFR_LOCK_GetLevel(void*, void*);
void* TESObjectREFR_GetLock(void*);

void TESObjectREFR_GetLockLevel(TESObjectREFR* object)
{
    void* plock = TESObjectREFR_GetLock(object);
    if (plock != 0) {
        REFR_LOCK_GetLevel(plock, object);
    }
}
}   // namespace ns_TESObjectREFR_GetLockLevel

// @f4 0x14047ffe0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1938
extern "C" ExtraLock* TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(void* self);
extern "C" void REFR_LOCK_SetLocked(void* self, uint32_t flags);
extern "C" void TESObjectREFR_AddLockChange(void* self);

extern "C" void TESObjectREFR_UnLock(void* self)
{
    ExtraLock* plock = TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(self);
    if (plock != nullptr) {
        REFR_LOCK_SetLocked(plock->pLock, 0);
        TESObjectREFR_AddLockChange(self);
    }
}

// @f4 0x140480020  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1928
namespace ns_TESObjectREFR_Lock {
class TESObjectREFR;
extern "C" ExtraLock* TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(void* self);
extern "C" void REFR_LOCK_SetLocked(void* self, bool flag);
extern "C" void TESObjectREFR_AddLockChange(void* self);

extern "C" void TESObjectREFR_Lock(TESObjectREFR* self)
{
    ExtraLock* plock = TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(self);
    if (plock != nullptr) {
        REFR_LOCK_SetLocked(plock->pLock, true);
        TESObjectREFR_AddLockChange(self);
    }
}
}   // namespace ns_TESObjectREFR_Lock

// @f4 0x140480060  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1902
namespace ns_TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData {
void TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2();

void TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData(void)
{
    TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2();
    return;
}
}   // namespace ns_TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData

// @f4 0x140480130  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3973
namespace ns_TESObjectREFR_IsLeveledCreature {
class ExtraDataList;

// Whether the list holds the leveled-creature marker.  src: symbol in the executable
bool ContainsLeveledCreatureExtraData(const ExtraDataList* list);

// Tests the leveled list's entries for form type 0x2E (level -1: any).
bool TESActorBaseData_GetUsesLeveledTemplate(const TESLeveledList* list, int32_t level);

// src: RTTI (class name); the common form header.
class TESFileArray;
struct TESForm {
    const void* const* vtable;
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    const TESLeveledList* GetLeveledList() const { return reinterpret_cast<const TESLeveledList*>(reinterpret_cast<const uint8_t*>(this) + 0x68); }
};

// src: RTTI (class name); only the base object and the extra data list are read.
struct TESObjectREFR {
    TESForm* GetBaseObject() const { return *reinterpret_cast<TESForm* const*>(reinterpret_cast<const uint8_t*>(this) + 0xe0); }
    ExtraDataList* GetExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const uint8_t*>(this) + 0x100); }

    bool IsLeveledCreature();
};

// True when the base object is form type 0x2D and either the extra data carries the
// leveled-creature marker or the base's leveled list passes its entry test.
bool TESObjectREFR::IsLeveledCreature()
{
    bool bretval = false;
    if (GetBaseObject() && GetBaseObject()->formType == 0x2d) {
        if (ContainsLeveledCreatureExtraData(GetExtraList()))
            bretval = true;
        else if (TESActorBaseData_GetUsesLeveledTemplate(GetBaseObject()->GetLeveledList(), -1))
            bretval = true;
    }
    return bretval;
}
}   // namespace ns_TESObjectREFR_IsLeveledCreature

// @f4 0x1404801c0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3997
namespace ns_TESObjectREFR_HasLeveledCreatureCalced {
class ExtraDataList;
bool ContainsLeveledCreatureExtraData(const ExtraDataList* list);

struct TESBoundObject
{
    uint8_t unk00[0x1a];
    uint8_t cFormType; // 0x1a
};

// Reasoned: whether this NPC reference (base form type 0x2d) carries leveled creature data.
struct TESObjectREFR
{
    bool TESObjectREFR_HasLeveledCreatureCalced() const;

    uint8_t             unk00[0xe0];
    TESBoundObject* data_pObjectReference;  // 0xe0
    uint8_t             unkE8[0x18];
    ExtraDataList*      spExtraList; // 0x100
};

bool TESObjectREFR::TESObjectREFR_HasLeveledCreatureCalced() const
{
    if (data_pObjectReference && data_pObjectReference->cFormType == 0x2d)
        return ContainsLeveledCreatureExtraData(spExtraList);
    return false;
}
}   // namespace ns_TESObjectREFR_HasLeveledCreatureCalced

// @f4 0x1404801f0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:4007
class DispatchInterface_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void RemoveChange(uint32_t) = 0;
};
uint64_t ExtraDataList_SetLeveledCreature(ExtraDataList*, uint64_t, uint64_t);
uint64_t TESForm_ForceChange(uint64_t, uint32_t);

void TESObjectREFR_SetLeveledCreature(layout::TESObjectREFR* self, uint64_t apOriginalBase, uint64_t appTemplateA)
{
    TESBoundObject* value151 = self->data.pObjectReference;
    const uint8_t value281 = value151->cFormType;
    if (value281 != 0x2d) {
        return;
    } else {
        if ((apOriginalBase == 0) || (appTemplateA == 0)) {
            const uint64_t value591 = *reinterpret_cast<const uint64_t*>(self);
            reinterpret_cast<DispatchInterface_43*>(self)->RemoveChange(0x40000);
        } else {
            TESForm_ForceChange(reinterpret_cast<uint64_t>(self), 0x40000);
        }
        ExtraDataList* value701 = self->spExtraList.pPtr;
        ExtraDataList_SetLeveledCreature(value701, apOriginalBase, appTemplateA);
        return;
    }
}

// @f4 0x1404804a0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:4104
namespace ns_TESObjectREFR_CalcLooseModRank {
void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();

struct ScrapArray : BSScrapArrayAllocator
{
    BSTArrayBase base;
};

struct INSTANCE_FILTER
{
    int32_t uiLevelOverride;                 // 0x00
    uint16_t flags16;           // 0x04
    uint8_t bEpic;             // 0x06
    ScrapArray KeywordChanceA; // 0x08
};

struct TESBoundObject
{
    char pad[0x10];
    uint32_t iFormFlags;             // 0x10
    char pad14[6];
    uint8_t cFormType;               // 0x1a
};

struct Other;

class ExtraDataList;
class TESObjectREFR
{
public:
    virtual void v0();  virtual void GetFormComponentType();  virtual void InitializeDataComponent();  virtual void ClearDataComponent();
    virtual void InitComponent();  virtual void v5();  virtual void v6();  virtual void InitializeData();
    virtual void ClearData();  virtual void Load();  virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void SetFlags(uint32_t flags);
    void TESObjectREFR_CalcLooseModRank();

    char pad[0xe0 - 8];
    TESBoundObject* data_pObjectReference;     // 0xe0
    char padE8[0x100 - 0xe8];
    ExtraDataList* spExtraList;                // 0x100
};

void* TESObjectMISC_GetDefaultMod(TESBoundObject*) throw();
int16_t TESObjectREFR_GetCalcLevel(TESObjectREFR*) throw();
uint8_t BGSMod_Attachment_Mod_CalculateModRank(void*, void*, INSTANCE_FILTER*, void*) throw();
void ExtraDataList_SetModRank(void*, uint32_t) throw();

void TESObjectREFR::TESObjectREFR_CalcLooseModRank()
{
    TESBoundObject* c = data_pObjectReference;
    if (c->cFormType == MISC_ID && (bool)((c->iFormFlags >> 7) & 1))
    {
        void* pmod = TESObjectMISC_GetDefaultMod(c);
        if (pmod)
        {
            INSTANCE_FILTER filter;
            filter.uiLevelOverride = 0;
            filter.flags16 = 0;
            filter.bEpic = 0;
            filter.KeywordChanceA.heap = 0;
            filter.KeywordChanceA.data = 0;
            filter.KeywordChanceA.capacity = 0;
            BSTArrayBase_ctor(&filter.KeywordChanceA.base);
            filter.uiLevelOverride = TESObjectREFR_GetCalcLevel(this);
            uint8_t crank = BGSMod_Attachment_Mod_CalculateModRank(0, pmod, &filter, 0);
            ExtraDataList_SetModRank(spExtraList, crank);
            SetFlags(0x80000000);
            if (filter.KeywordChanceA.data)
            {
                filter.KeywordChanceA.Deallocate();
                filter.KeywordChanceA.base.size = 0;
            }
            BSTArrayBase_dtor(&filter.KeywordChanceA.base);
        }
    }
}
}   // namespace ns_TESObjectREFR_CalcLooseModRank

// @f4 0x140480580  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:4032
namespace ns_TESObjectREFR_IsValidLeveledItemBase {
extern "C" void TESLeveledList_ForEachNonListFormRecursive_lambda_62b214dc(void* self, void* pair);

struct Cls {
    uint8_t unk00[0x68];
    uint8_t unk68[0x10];
};

extern "C" uint8_t TESObjectREFR_IsValidLeveledItemBase(Cls* self, Cls* other)
{
    uint8_t flag = 1;
    typedef uint32_t (__fastcall *Fn)(void*);
    uint32_t result = reinterpret_cast<TESObjectREFR*>(self)->GetSavedFormType();
    struct {
        uint8_t* pFlag;
        uint32_t* pResult;
    } pair;
    pair.pFlag = &flag;
    pair.pResult = &result;
    TESLeveledList_ForEachNonListFormRecursive_lambda_62b214dc(other->unk68, &pair);
    return flag;
}
}   // namespace ns_TESObjectREFR_IsValidLeveledItemBase

// @f4 0x1404805d0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2153
namespace ns_TESObjectREFR_QBoundInsideMultibound {

struct Cls_b {
    uint8_t unk00[0xb0];
    uint32_t unk0b0;
    uint8_t unk0b4[0x8];
    uint32_t unk0bc;
};

struct BSMultiBound {
    uint8_t unk00[0x18];
    BSMultiBoundShape* spShape;
};

extern "C" bool TESObjectREFR_QBoundInsideMultibound(TESObjectREFR* self, BSMultiBound* apBound)
{
    Cls_b* p3D = static_cast<Cls_b*>(
        (void *)self->Get3D());
    if (p3D == nullptr || p3D->unk0bc == 0) {
        return false;
    }
    int r = reinterpret_cast<BSMultiBoundShape*>(apBound->spShape)->CheckBound(*reinterpret_cast<const NiBound*>(&p3D->unk0b0));
    return r == 2;
}
}   // namespace ns_TESObjectREFR_QBoundInsideMultibound

// @f4 0x140480620  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2191
namespace ns_TESObjectREFR_QCenterInsideMultibound {
class BSMultiBound;

extern "C" void BSMultiBound_GetPointWithin(void* self, NiPoint3* vec);

struct TESObjectREFR {
    uint8_t unk00[0xD0];
    float x;
    float y;
    float z;
};

extern "C" void TESObjectREFR_QCenterInsideMultibound(const TESObjectREFR* self, void* apBound)
{
    NiPoint3 pt;
    pt.x = self->x;
    pt.y = self->y;
    pt.z = self->z;
    BSMultiBound_GetPointWithin(apBound, &pt);
}
}   // namespace ns_TESObjectREFR_QCenterInsideMultibound

// @f4 0x140480680  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2345
extern "C" {
    struct TESObjectREFR_QVerticesInsideMultibound_VTable {
        uint8_t unk00[0x460];
        void (*Get3D)(void* self);
    };

    struct TESObjectREFR_QVerticesInsideMultibound_Base {
        TESObjectREFR_QVerticesInsideMultibound_VTable* vtable;
    };
}

uint8_t TESObjectREFR_QVerticesInsideMultibound(TESObjectREFR_QVerticesInsideMultibound_Base* self)
{
    self->vtable->Get3D(self);
    return 0;
}

// @f4 0x1404806a0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2355
namespace ns_TESObjectREFR_QWithinMultibound {
struct NiPoint3A
{
    float x;
    float y;
    float z;

    NiPoint3A(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct Bounds
{
    NiPoint3A center;
    uint32_t extent;
};

struct ObjectData
{
    uint8_t dataState[0xb0];
    Bounds bounds;
};

struct TESObjectREFR;
struct SceneObjectDispatch
{
    void* precedingMethods[0x8c];
    ObjectData* (*getData)(TESObjectREFR*);
};

struct BSMultiBoundShape;
struct VolumeDispatch
{
    void* precedingMethods[0x2b];
    uint32_t (*classify)(BSMultiBoundShape*, const Bounds&);
};

struct BSMultiBoundShape
{
    const VolumeDispatch* dispatch;
    bool Contains(const Bounds& bounds) { return dispatch->classify(this, bounds) == 2; }
};

struct BSMultiBound
{
    uint8_t regionState[0x18];
    BSMultiBoundShape* spShape;

    bool ContainsBounds(const ObjectData* data) const
    {
        if (!data || !data->bounds.extent)
            return false;
        return spShape->dispatch->classify(spShape, data->bounds) == 2 ? true : false;
    }
};

struct TESObjectREFR
{
    const SceneObjectDispatch* dispatch;
    uint8_t objectState[0xc8];
    NiPoint3A position;

    bool TESObjectREFR_QWithinMultibound(BSMultiBound* region, bool useBounds);
};

bool BSMultiBound_GetPointWithin(BSMultiBound*, const NiPoint3A&);

bool TESObjectREFR::TESObjectREFR_QWithinMultibound(BSMultiBound* apBound, bool abAllVertices)
{
    NiPoint3A point(position.x, position.y, position.z);
    const bool contains = BSMultiBound_GetPointWithin(apBound, point);
    if (contains)
    {
        if (!abAllVertices || apBound->ContainsBounds(dispatch->getData(this)))
            return true;
    }
    else if (abAllVertices)
        return false;

    dispatch->getData(this);
    return false;
}
}   // namespace ns_TESObjectREFR_QWithinMultibound

// @f4 0x140480770  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2380
uint64_t ExtraDataList_GetMultiBoundData(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t pBoundMarker;
extern uint64_t pRoomMarker;

uint64_t TESObjectREFR_GetMultiBoundData(uint64_t self, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xe0);
    const uint64_t value2 = pBoundMarker;
    if (!(value1 == value2)) {
        const uint64_t value3 = pRoomMarker;
        if (!(value1 == value3)) {
            return static_cast<uint64_t>(0);
        }
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x100);
        return ExtraDataList_GetMultiBoundData(value4, value1, arg3, arg4);
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x100);
    return ExtraDataList_GetMultiBoundData(value3, value1, arg3, arg4);
}

// @f4 0x140480850  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2423
namespace ns_TESObjectREFR_GetMultiBound {
struct Object;
struct BSPointerHandle_TESObjectREFR;
struct Object3;
struct Object4;
struct NiRefObject;

struct Object
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
    uint8_t pad14[0xcc];
    void* me0; // +0xe0
    uint8_t pade8[0x18];
    void* m100; // +0x100
};

struct BSPointerHandle_TESObjectREFR
{
    int iBits; // +0x0
};

struct Object3
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


class TESObjectSTAT;
extern TESObjectSTAT* pBoundMarker;
extern TESObjectSTAT* pRoomMarker;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* ExtraDataList_GetMultiBound(void*);
void* ExtraDataList_SetMultiBound(void*, void*);
void* MultiBoundMarkerData_CreateMultiBoundForRef(void*);

void* TESObjectREFR_GetMultiBound(BSPointerHandle_TESObjectREFR* ahRef)
{
    Object* spref;
    int tmp2;
    spref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, &spref);
    void* value9 = 0;
    Object4* value10 = (Object4*)spref;
    if (spref->me0 == pBoundMarker || spref->me0 == pRoomMarker)
    {
        void* value7 = 0;
        void* value8 = spref;
        if ((((uint8_t)(spref->m10 >> 5) & 1)) == 0)
        {
            Object3* value2 = (Object3*)spref;
            void* result2 = ExtraDataList_GetMultiBound(spref->m100);
            void* value6 = result2;
            if (result2 == 0)
            {
                tmp2 = ahRef->iBits;
                void* result3 = MultiBoundMarkerData_CreateMultiBoundForRef(&tmp2);
                ExtraDataList_SetMultiBound(value2->m100, result3);
                value6 = result3;
            }
            value7 = value6;
            value8 = value2;
        }
        value9 = value7;
        value10 = (Object4*)value8;
    }
    NiRefObject* sub = (NiRefObject*)&value10->m20;
    long result5 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
    if (((result5 - 1) & 0x3ff) == 0)
    {
        sub->DeleteThis();
    }
    return value9;
}
}   // namespace ns_TESObjectREFR_GetMultiBound

// @f4 0x140480910  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2444
namespace ns_TESObjectREFR_FreeMultiBound {
struct TESObjectREFR;

struct TESObjectREFR
{
	char pad00[0x100];
	unsigned __int64 spExtraList;
    void FreeMultiBound();
};

void ExtraDataList_SetMultiBound(unsigned __int64, unsigned int);

void TESObjectREFR::FreeMultiBound()
{
	ExtraDataList_SetMultiBound(spExtraList, 0);
}
}   // namespace ns_TESObjectREFR_FreeMultiBound

// @f4 0x140480930  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2451
namespace ns_TESObjectREFR_GetMultiBoundRoom {
// src: RTTI (BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int QRefCount() const { return const_cast<const long&>(m_uiRefCount) & 0x3ff; }

    volatile long m_uiRefCount;  // 08
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: 21 index bits, 5 age bits)
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& rhs) throw() : handle(rhs.handle) {}

    const uint32_t* GetBits() const { return &handle.iHandle; }

    Handle handle;
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESBoundObject;

// src: Gamebryo NiPointer<T> (for references released through the handle ref count)
template <class T>
class NiPointer
{
public:
    NiPointer() throw() : m_pObject(0) {}
    // Takes over a reference the caller already holds.
    struct Adopt {};
    NiPointer(T* apObject, Adopt) throw() : m_pObject(apObject) {}
    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (RoomRefData: the refs linked to a room marker)
class RoomRefData
{
public:
    char pad00[0x10];
    BSSimpleList<ObjectRefHandle> RefList;  // 10
};

// src: PC_PDB_2019 (ExtraDataList room accessors)
class ExtraDataList
{
public:
    BSMultiBoundRoom* GetRoom() throw();
    void SetRoom(BSMultiBoundRoom* apRoom) throw();
    void AddRoomLinkedRoomRef(ObjectRefHandle ahRef) throw();
    bool GetRoomIsMaster() throw();
    RoomRefData* GetRoomLinkedRefData() const throw();
};

// src: PC_PDB_2019 (TESObjectREFR; only the parts used here)
class TESObjectREFR
{
public:
    static BSMultiBoundRoom* GetMultiBoundRoom(ObjectRefHandle ahRef);

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    ObjectRefHandle GetHandle();

    char pad00[0x10];
    uint32_t iFormFlags;               // 10
    char pad14[0x0c];
    BSHandleRefObject handleRef;      // 20
    char pad30[0xb0];
    TESBoundObject* objectReference;  // e0 (data.objectReference)
    char pade8[0x18];
    ExtraDataList* spExtraList;       // 100
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject) throw();
    static BSPointerHandle<T> CreateHandle(T* apObject) throw();
};

struct NiPointer_TESObjectREFR
{
    NiPointer_TESObjectREFR() throw() : m_pObject(0) {}

    TESObjectREFR* m_pObject;
};

// src: shared symbol map (BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer)
bool ResolveHandle(const unsigned int* phHandle, NiPointer_TESObjectREFR& arspObject) throw();

// src: PC_PDB_2019 (MultiBoundMarkerData)
class MultiBoundMarkerData
{
public:
    static BSMultiBoundRoom* CreateRoomForRef(ObjectRefHandle ahRef) throw();
};

extern TESBoundObject* pBoundMarker;      // room marker
extern TESBoundObject* pRoomMarker;      // room marker (other kind)
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;  // the invalid handle

inline ObjectRefHandle TESObjectREFR::GetHandle()
{
    if (handleRef.QRefCount() == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
}

// src: PC_PDB_2019 0x140480930 (Shared/TESForms/World/TESObjectREFR_ExtraData.cpp)
BSMultiBoundRoom* TESObjectREFR::GetMultiBoundRoom(ObjectRefHandle ahRef)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref && (spref->objectReference == pBoundMarker || spref->objectReference == pRoomMarker) &&
        !spref->IsDeleted() && spref->spExtraList->GetRoomIsMaster())
    {
        BSMultiBoundRoom* pRoom = spref->spExtraList->GetRoom();
        if (!pRoom)
        {
            pRoom = MultiBoundMarkerData::CreateRoomForRef(ahRef);
            spref->spExtraList->SetRoom(pRoom);
            RoomRefData* pdata = spref->spExtraList->GetRoomLinkedRefData();
            if (pdata)
            {
                BSSimpleList<ObjectRefHandle>* preflist = &pdata->RefList;
                while (preflist && preflist->m_item.handle.iHandle)
                {
                    NiPointer_TESObjectREFR spLinked;
                    ResolveHandle(preflist->m_item.GetBits(), spLinked);
                    NiPointer<TESObjectREFR> spexref(spLinked.m_pObject, NiPointer<TESObjectREFR>::Adopt());
                    if (spexref)
                    {
                        spexref->spExtraList->AddRoomLinkedRoomRef(spref->GetHandle());
                        spref->spExtraList->AddRoomLinkedRoomRef(preflist->m_item);
                    }
                    preflist = preflist->m_pkNext;
                }
            }
        }
        return pRoom;
    }
    return 0;
}
}   // namespace ns_TESObjectREFR_GetMultiBoundRoom

// @f4 0x140480b00  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2520
namespace ns_TESObjectREFR_GetMultiBoundRef {
// TESObjectREFR_GetMultiBoundRef: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_GetMultiBoundRef();
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    ExtraDataList* spExtraList;  // 100

    void TESObjectREFR_GetMultiBoundRef();
};

void TESObjectREFR::TESObjectREFR_GetMultiBoundRef()
{
    spExtraList->ExtraDataList_GetMultiBoundRef();
}
}   // namespace ns_TESObjectREFR_GetMultiBoundRef

// @f4 0x140480b20  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2526
namespace ns_TESObjectREFR_SetMultiBoundRef {
class TESObjectSTAT;
extern TESObjectSTAT* pBoundMarker;
extern TESObjectSTAT* pRoomMarker;

void ExtraDataList_SetMultiBoundRef(void* arg);

class TESBoundObject;
struct TESObjectREFR
{
    uint8_t unk00[0xE0];
    TESBoundObject* data_pObjectReference;
    uint8_t unkE8[0x100 - 0xE8];
    ExtraDataList* spExtraList;
    void SetMultiBoundRef(TESObjectREFR* other);
};

void TESObjectREFR::SetMultiBoundRef(TESObjectREFR* apRef)
{
    if (apRef != 0)
    {
        void* typeInfo = apRef->data_pObjectReference;
        if (typeInfo != pBoundMarker && typeInfo != pRoomMarker)
            return;
    }

    if (this == apRef)
        return;

    ExtraDataList_SetMultiBoundRef(spExtraList);
}
}   // namespace ns_TESObjectREFR_SetMultiBoundRef

// @f4 0x140480b60  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2025
namespace ns_TESObjectREFR_GetSpawnContainer {
struct Object;

struct Object
{
	char pad00[0x100];
	unsigned __int64 spExtraList;
};

void ExtraDataList_GetSpawnContainer(unsigned __int64);

unsigned __int64 TESObjectREFR_GetSpawnContainer(Object* apThis, unsigned __int64 auiArg1)
{
	ExtraDataList_GetSpawnContainer(apThis->spExtraList);
	return auiArg1;
}
}   // namespace ns_TESObjectREFR_GetSpawnContainer

// @f4 0x140480c40  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1950
namespace ns_TESObjectREFR_GetBaseLocationRefType {
uint64_t TESForm_GetFormComponent_2(uint64_t, uint32_t);

uint64_t TESObjectREFR_GetBaseLocationRefType(const TESObjectREFR* self)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(self->data.pObjectReference);
    const uint64_t callResult1 = TESForm_GetFormComponent_2(value1, 0x524c4643);
    if (!(callResult1 == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x8);
        return value3;
    }
    return callResult1;
}
}   // namespace ns_TESObjectREFR_GetBaseLocationRefType

// @f4 0x140480d10  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1980
namespace ns_TESObjectREFR_HasLocationRefType {
class BGSForcedLocRefType : public BaseFormComponent {
public:
    BGSLocationRefType* forcedType;
};
extern "C" BaseFormComponent* TESForm_GetFormComponent_2(TESForm*, uint32_t);
class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm {
public:
    TESBoundObject* BaseObject() const {
        return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const char*>(this) + 0xe0);
    }
    const ExtraDataList* ExtraData() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
    bool HasLocationRefType(BGSLocationRefType* type) const;
};

// src: PC_PDB_2019 0x140480d10
bool TESObjectREFR::HasLocationRefType(BGSLocationRefType* apType) const
{
    TESBoundObject* object = BaseObject();
    if (object) {
        BGSForcedLocRefType* pforce = static_cast<BGSForcedLocRefType*>(TESForm_GetFormComponent_2(object, 'RLFC'));
        if (pforce && ((!apType && pforce->forcedType) || (apType && apType == pforce->forcedType)))
            return true;
    }
    return ExtraData()->HasLocationRefType(apType);
}
}   // namespace ns_TESObjectREFR_HasLocationRefType

// @f4 0x140480d80  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1995
namespace ns_TESObjectREFR_GetLocRefTypeArray {

struct ExtraDataList
{
    void* records;
    BSExtraData* presenceBits;
    void* recordPool;
    ReadWriteLock lock;
};

struct ExtraRecord
{
    void* vtable;
    ExtraRecord* next;
    uint8_t type;
    void* value;
};

struct ReferenceData
{
    void* owner;
    ExtraDataList extras;
};

struct TESObjectREFR
{
    uint8_t baseReference[0x100];
    ReferenceData* spExtraList;
    void** GetLocRefTypeArray();
};

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);
ExtraRecord* BaseExtraList_GetExtraData(ExtraDataList* extras, uint8_t type);

struct ReadLockScope
{
    ReadWriteLock* heldLock;

    void Enter(ReadWriteLock* lock)
    {
        heldLock = lock;
        BSReadWriteLock_LockForRead(heldLock);
    }

    void Leave()
    {
        if (heldLock)
            BSReadWriteLock_UnlockRead(heldLock);
    }
};

void** TESObjectREFR::GetLocRefTypeArray()
{
    ReferenceData* data = spExtraList;
    ReadLockScope scope;
    scope.Enter(&data->extras.lock);
    ExtraRecord* pextralrt = BaseExtraList_GetExtraData(&data->extras, EXTRA_LOCATIONREFTYPE);
    scope.Leave();
    return pextralrt ? &pextralrt->value : 0;
}
}   // namespace ns_TESObjectREFR_GetLocRefTypeArray

// @f4 0x140480de0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2009
namespace ns_TESObjectREFR_CleanUpNewSpecialRef {
struct DataHandler {
    uint8_t unk0000[0x100d];
    bool loading;
};
extern DataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct ExtraEntry {
    uint64_t unk00;
    void* value;
};

struct ExtraList;
ExtraEntry* TESForm_GetFormComponent_2(ExtraList* list, uint32_t signature);

struct Cell;
bool ExtraDataList_HasLocationRefType(Cell* cell, uint32_t flags);
struct CellManager;
CellManager* ExtraDataList_GetLocation(Cell* cell);

struct TESObjectREFR;
void BGSLocation_AddNewSpecialRef(CellManager* manager, TESObjectREFR* ref, uint32_t flags);

struct TESObjectREFR {
    void CleanUpNewSpecialRef();
    bool TESForm_IsCreated();

    uint8_t unk000[0x14];
    uint32_t iFormID;
    uint8_t flags;
    uint8_t unk019[0xc7];
    ExtraList* data_pObjectReference;
    uint8_t unk0e8[0x18];
    Cell* spExtraList;
};

// Registers the reference with its cell's manager when it qualifies.
void TESObjectREFR::CleanUpNewSpecialRef() {
    if (!iFormID || !(flags & 1) || !TESForm_IsCreated() || BSTSingletonSDMBase_pinstanceS_TESDataHandler->loading) {
        return;
    }
    if (data_pObjectReference) {
        ExtraEntry* entry = TESForm_GetFormComponent_2(data_pObjectReference, 0x524c4643);
        if (entry && entry->value) {
            goto add;
        }
    }
    if (!ExtraDataList_HasLocationRefType(spExtraList, 0)) {
        return;
    }
add:
    CellManager* ploc = ExtraDataList_GetLocation(spExtraList);
    if (ploc) {
        BGSLocation_AddNewSpecialRef(ploc, this, 0);
    }
}
}   // namespace ns_TESObjectREFR_CleanUpNewSpecialRef

// @f4 0x140480e80  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2107
namespace ns_TESObjectREFR_CheckUsesExternalEmittance {
// Private type for TESObjectREFR (not in shared headers yet, flagged Q5)
class TESBoundObject;
struct TESObjectREFR { // src: PDB 1.10.155
    void* vtable;              // +0x00
    char pad8[0xD8];           // +0x08 to +0xE0
    TESBoundObject* pObjectReference;    // +0xE0
    char padE8[0x18];          // +0xE8 to +0x100
    ExtraDataList* spExtraList;         // +0x100
};

// ExtraDataList::GetEmittanceSource  // src: PDB 1.10.155
extern "C" void* ExtraDataList_GetEmittanceSource(void* a1);

// FindEmittanceProperty  // src: PDB 1.10.155
extern "C" char FindEmittanceProperty(void* a1);

// TESObjectREFR::CheckUsesExternalEmittance  // src: PDB 1.10.155
char __fastcall TESObjectREFR_CheckUsesExternalEmittance(TESObjectREFR* self) {
    if (*(unsigned char*)((char*)self->pObjectReference + 0x1A) == 0x22) {
        void* emittanceSource = ExtraDataList_GetEmittanceSource(self->spExtraList);
        if (emittanceSource != nullptr) {
            return 1;
        }
    }

    void* p3D = ((::TESObjectREFR *)self)->Get3D();

    if (p3D != nullptr) {
        void* p3D_2 = ((::TESObjectREFR *)self)->Get3D();
        char bemits = FindEmittanceProperty(p3D_2);

        if (!bemits) {
            ExtraDataList_GetEmittanceSource(self->spExtraList);
        }

        return bemits;
    }

    return 0;
}
}   // namespace ns_TESObjectREFR_CheckUsesExternalEmittance

// @f4 0x140480f10  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2126
namespace ns_TESObjectREFR_GetEmittanceSource {
struct TESObjectREFR {
    uint8_t unk000[0x100];
    ExtraDataList* spExtraList;
    void GetEmittanceSource();
};

void ExtraDataList_GetEmittanceSource(void* object);

// Forwards the object held at +0x100 to the shared helper.
void TESObjectREFR::GetEmittanceSource()
{
    ExtraDataList_GetEmittanceSource(spExtraList);
}
}   // namespace ns_TESObjectREFR_GetEmittanceSource

// @f4 0x140480f30  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2133
struct TESObjectREFR_SetEmittanceSource_Form
{
    uint8_t unk00[0x1a];
    uint8_t cFormType; // 0x1a
};

struct TESObjectREFR_SetEmittanceSource_Extra;
void ExtraDataList_SetEmittanceSource(TESObjectREFR_SetEmittanceSource_Extra* extra);

// Reasoned: updates the extra data (0x100) unless the form is of another type than 0x22 / 0x3d.
struct TESObjectREFR_SetEmittanceSource_Ref
{
    void TESObjectREFR_SetEmittanceSource(const TESObjectREFR_SetEmittanceSource_Form* form);

    uint8_t              unk00[0x100];
    TESObjectREFR_SetEmittanceSource_Extra* spExtraList; // 0x100
};

void TESObjectREFR_SetEmittanceSource_Ref::TESObjectREFR_SetEmittanceSource(const TESObjectREFR_SetEmittanceSource_Form* form)
{
    if (form)
    {
        int32_t type = form->cFormType;
        if (type != 0x22 && type != 0x3d)
            return;
    }
    ExtraDataList_SetEmittanceSource(spExtraList);
}

// @f4 0x140480f60  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2534
namespace ns_TESObjectREFR_GetRandomTeleportMarker {
// TESObjectREFR_GetRandomTeleportMarker: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_GetRandomTeleportMarker();
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    ExtraDataList* spExtraList;  // 100

    void TESObjectREFR_GetRandomTeleportMarker();
};

void TESObjectREFR::TESObjectREFR_GetRandomTeleportMarker()
{
    spExtraList->ExtraDataList_GetRandomTeleportMarker();
}
}   // namespace ns_TESObjectREFR_GetRandomTeleportMarker

// @f4 0x140480f80  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2541
namespace ns_TESObjectREFR_SetRandomTeleportMarker {
// TESObjectREFR_SetRandomTeleportMarker: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_SetRandomTeleportMarker();
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    ExtraDataList* inner;  // 100

    void TESObjectREFR_SetRandomTeleportMarker();
};

void TESObjectREFR::TESObjectREFR_SetRandomTeleportMarker()
{
    inner->ExtraDataList_SetRandomTeleportMarker();
}
}   // namespace ns_TESObjectREFR_SetRandomTeleportMarker

// @f4 0x140480fa0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2615
namespace ns_TESObjectREFR_AreRefLinksCircular {
extern "C" void* ExtraDataList_GetLinkedRef(void* self, int a2, bool a3);

struct TESObjectREFR {
    uint8_t unk00[0x100];
    ExtraDataList* spExtraList;
};

extern "C" bool TESObjectREFR_AreRefLinksCircular(TESObjectREFR* self)
{
    void* plinkedref = ExtraDataList_GetLinkedRef(self->spExtraList, 0, true);
    if (plinkedref != nullptr) {
        do {
            if (self == plinkedref) {
                return true;
            }
            plinkedref = ExtraDataList_GetLinkedRef(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(plinkedref) + 0x100), 0, true);
        } while (plinkedref != nullptr);
    }
    return false;
}
}   // namespace ns_TESObjectREFR_AreRefLinksCircular

// @f4 0x140481000  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2548
namespace ns_TESObjectREFR_GetLinkedRef {

class TESObjectREFR;

TESObjectREFR* ExtraDataList_GetLinkedRef(ExtraDataList* list, BGSKeyword* keyword, bool unk);

// A placed object: its extra data list at 0x100.  src: modding community (F4SE TESObjectREFR)
class TESObjectREFR {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

    char unk00[0x100];
    ExtraDataList* spExtraList;
};

// The reference linked to this one under the keyword.  src: modding community (F4SE 0.6.23, GetLinkedRef_Native)
TESObjectREFR* TESObjectREFR::GetLinkedRef(BGSKeyword* apKeyword)
{
    return ExtraDataList_GetLinkedRef(spExtraList, apKeyword, true);
}
}   // namespace ns_TESObjectREFR_GetLinkedRef

// @f4 0x140481020  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2555
namespace ns_TESObjectREFR_SetLinkedRef {
class BGSDynamicPersistenceManager;
class BGSKeyword;
class ExtraDataList;
class ExtraLinkedRef;
class TESObjectREFR;
class BGSDynamicPersistenceManager {
public:
    bool PromoteReference(TESObjectREFR *, TESForm *);
    bool DemoteReference(TESObjectREFR *, TESForm *, bool);
};
class ExtraDataList {
public:
    bool HasExtra(unsigned char) const;
    TESObjectREFR * GetLinkedRef(BGSKeyword *, bool) const;
    void SetLinkedRefData(TESObjectREFR *, BGSKeyword *, bool);
};
class ExtraLinkedRef {
public:
    static bool IsTransientLinkedRefKeyword(BGSKeyword const *);
};
class TESObjectREFR {
public:
    bool GetPermanentlyPersistent() const;
    void SetLinkedRef(TESObjectREFR * apRef, BGSKeyword * apKeyword);
};

extern uint8_t * BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern int64_t pSplineEndpointMarker;

void ExtraDataList_AddLinkedRefChild(uint8_t *, uint8_t, uint8_t *);
void ExtraDataList_RemoveLinkedRefChild(uint8_t *, uint8_t, uint8_t *);

uint8_t * TESObjectREFR_GetHandle(uint8_t *, uint8_t *);
inline bool bit_3(uint32_t f) { return (f >> 3) & 1; }
inline bool bit_14(uint32_t f) { return (f >> 14) & 1; }

// src: PC_PDB_2019 0x140481020
void TESObjectREFR::SetLinkedRef(TESObjectREFR * apRef, BGSKeyword * apKeyword)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apRef;
    uint8_t * a2 = (uint8_t *)apKeyword;
    bool v1;
    uint8_t *this_00;

    this_00 = ((uint8_t *)(((ExtraDataList *)(*(uint8_t **)(self + 0x100)))->GetLinkedRef((BGSKeyword *)(a2), true)));
    if (this_00 != a1) {
        ((::TESObjectREFR *)self)->AddChange(0x100);
        ((ExtraDataList *)(*(uint8_t **)(self + 0x100)))->SetLinkedRefData((TESObjectREFR *)(a1), (BGSKeyword *)(a2), false);
        if ((bit_3(*(uint32_t *)(self + 0x10))) && ((!bit_14(*(uint32_t *)(self + 0x10)) || (*(int64_t *)(self + 0xe0) == pSplineEndpointMarker)))) {
            uint32_t hthis;
            uint32_t home_10;
            TESObjectREFR_GetHandle(self,(uint8_t *)&hthis);
            if ((this_00 != (uint8_t *)0x0) && ((!bit_14(*(uint32_t *)(this_00 + 0x10)) || (*(int64_t *)(this_00 + 0xe0) == pSplineEndpointMarker)))) {
                home_10 = hthis;
                ExtraDataList_RemoveLinkedRefChild(*(uint8_t **)(this_00 + 0x100),(uint8_t)(&home_10),0);
                v1 = ((TESObjectREFR *)(this_00))->GetPermanentlyPersistent();
                if (!v1) {
                    ((BGSDynamicPersistenceManager *)(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager))->DemoteReference((TESObjectREFR *)(this_00), (TESForm *)(self), false);
                }
            }
            if ((a1 != (uint8_t *)0x0) && ((!bit_14(*(uint32_t *)(a1 + 0x10)) || (*(int64_t *)(a1 + 0xe0) == pSplineEndpointMarker)))) {
                home_10 = hthis;
                ExtraDataList_AddLinkedRefChild(*(uint8_t **)(a1 + 0x100),(uint8_t)(&home_10),a2);
                v1 = ((TESObjectREFR *)(a1))->GetPermanentlyPersistent();
                if (!v1) {
                    v1 = ExtraLinkedRef::IsTransientLinkedRefKeyword((BGSKeyword const *)(a2));
                    if (!v1) {
                        ((BGSDynamicPersistenceManager *)(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager))->PromoteReference((TESObjectREFR *)(a1), (TESForm *)(self));
                        v1 = ((TESObjectREFR *)(self))->GetPermanentlyPersistent();
                        if (!v1) {
                            ((BGSDynamicPersistenceManager *)(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager))->PromoteReference((TESObjectREFR *)(self), (TESForm *)(self));
                        }
                    }
                }
            }
            v1 = ((TESObjectREFR *)(self))->GetPermanentlyPersistent();
            if (!v1) {
                v1 = ((ExtraDataList *)(*(uint8_t **)(self + 0x100)))->HasExtra('P');
                if (!v1) {
                    ((BGSDynamicPersistenceManager *)(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager))->DemoteReference((TESObjectREFR *)(self), (TESForm *)(self), false);
                }
            }
        }
    }
    return;
}
}   // namespace ns_TESObjectREFR_SetLinkedRef

// @f4 0x1404811e0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2047
namespace ns_TESObjectREFR_GetAcousticParent {
extern "C" {
    void ExtraDataList_GetAcousticParent(void* param1, void* param2);
}

struct TargetObject {
    uint64_t unk00[32];
};

void* TESObjectREFR_GetAcousticParent(TargetObject* self, void* param2) {
    TargetObject* obj = self;
    TargetObject* arg1 = (TargetObject*)obj->unk00[32];
    void* arg2 = param2;

    ExtraDataList_GetAcousticParent(arg1, arg2);
    return arg2;
}
}   // namespace ns_TESObjectREFR_GetAcousticParent

// @f4 0x140481210  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2054
namespace ns_TESObjectREFR_SetAcousticParent {
struct TESBoundObject
{
    uint8_t pad0[0x1a];
    unsigned char cFormType;
};

struct Object3
{
    uint8_t pad0[0xe0];
    TESBoundObject* me0;
};

struct BSPointerHandle_TESObjectREFR
{
    int iBits;
    BSPointerHandle_TESObjectREFR() {}
    BSPointerHandle_TESObjectREFR(const BSPointerHandle_TESObjectREFR& o) : iBits(o.iBits) {}
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

class ExtraDataList;
struct TESObjectREFR
{
    uint8_t pad0[0xe0];
    TESBoundObject* data_pObjectReference;
    uint8_t pade8[0x18];
    ExtraDataList* spExtraList_pPtr;

    void SetAcousticParent(BSPointerHandle_TESObjectREFR aParentSpace);
};

extern int BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void ExtraDataList_SetAcousticParent(void*, BSPointerHandle_TESObjectREFR);

void TESObjectREFR::SetAcousticParent(BSPointerHandle_TESObjectREFR aParentSpace)
{
    if (data_pObjectReference != 0 && data_pObjectReference->cFormType == SOUN_ID)
    {
        Object3* tmp = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&aParentSpace, &tmp);
        Object3* spref = tmp;
        Object6* value5 = (Object6*)spref;
        if (spref != 0 && spref->me0 != 0 && spref->me0->cFormType == ASPC_ID)
        {
            ExtraDataList_SetAcousticParent(spExtraList_pPtr, aParentSpace);
        }
        else
        {
            BSPointerHandle_TESObjectREFR empty;
            empty.iBits = BSUntypedPointerHandle_21_5_hNull;
            ExtraDataList_SetAcousticParent(spExtraList_pPtr, empty);
        }
        if (value5 != 0)
        {
            NiRefObject* sub = (NiRefObject*)&value5->m20;
            long result3 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
            if (((result3 - 1) & 0x3ff) == 0)
            {
                sub->DeleteThis();
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_SetAcousticParent

// @f4 0x140481820  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2637
namespace ns_TESObjectREFR_IsActivatingChildren {
class TESObjectREFR;
extern "C" float ExtraDataList_GetActivateChildrenTimer(void* param_rcx);

extern "C" bool TESObjectREFR_IsActivatingChildren(TESObjectREFR* param_rcx)
{
    struct Object {
        uint8_t unk00[0x100];
        void* member;
    };

    Object* self = (Object*)param_rcx;
    float fcurrentActivateChildrenTimer = ExtraDataList_GetActivateChildrenTimer(self->member);

    return (fcurrentActivateChildrenTimer > 0.0f);
}
}   // namespace ns_TESObjectREFR_IsActivatingChildren

// @f4 0x1404819b0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2683
namespace ns_TESObjectREFR_UpdateChildActivates {
extern float appTimer_fDelta;

struct Object
{
    uint32_t unk00;
    float timer;
};

struct ExtraDataList
{
    BSSimpleList<Object*>* ExtraDataList_GetActivateRefChildren();
    float ExtraDataList_GetActivateChildrenTimer();
    void ExtraDataList_SetActivateChildrenTimer(float timer);
};

struct NiRefObject
{
    virtual void unk00() {}
    virtual void DeleteThis() {}

    long m_uiRefCount;

    void DecRef()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    virtual void unk00() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual void Load() = 0;
    virtual void LoadPartial() = 0;
    virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0;
    virtual void AddChange() = 0;
    virtual void RemoveChange(uint32_t flags) = 0;

    uint8_t pad08[0x18];
    NiRefObject counted;
    uint8_t pad30[0xd0];
    ExtraDataList* spExtraList;

    bool TESObjectREFR_ActivateRef(TESObjectREFR* target, void* bound, int count,
                       bool flag1, bool flag2, bool flag3);
    bool UpdateChildActivates();
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Object* handle, TESObjectREFR*& child);

bool TESObjectREFR::UpdateChildActivates()
{
    bool bactive = false;
    float delta = appTimer_fDelta;
    BSSimpleList<Object*>* children = spExtraList->ExtraDataList_GetActivateRefChildren();
    float timer = spExtraList->ExtraDataList_GetActivateChildrenTimer();
    float fnewActivateChildrenTimer = timer + delta;

    BSSimpleList<Object*>* node = children;
    while (node != nullptr && (node->m_pkNext != nullptr || node->m_item != nullptr))
    {
        Object* pdata = node->m_item;
        float childTime = pdata->timer;
        if (childTime > timer)
        {
            if (!(childTime > fnewActivateChildrenTimer))
            {
                TESObjectREFR* spref = nullptr;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(pdata, spref);
                TESObjectREFR* child = spref;
                if (child != nullptr)
                {
                    child->TESObjectREFR_ActivateRef(this, nullptr, 1, false, false, false);
                    child->counted.DecRef();
                }
            }
            else
            {
                bactive = true;
            }
        }
        node = node->m_pkNext;
    }

    if (!bactive)
    {
        RemoveChange(0x4000000);
        fnewActivateChildrenTimer = 0.0f;
    }
    spExtraList->ExtraDataList_SetActivateChildrenTimer(fnewActivateChildrenTimer);
    return bactive;
}
}   // namespace ns_TESObjectREFR_UpdateChildActivates

// @f4 0x140481b10  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3192
namespace ns_TESObjectREFR_GetEnableStateParent {
extern "C" {
    void ExtraDataList_GetEnableStateParent(void* param1, void* param2);
}

struct TargetObject {
    uint64_t unk00[32];
};

void* TESObjectREFR_GetEnableStateParent(TargetObject* self, void* param2) {
    TargetObject* obj = self;
    TargetObject* arg1 = (TargetObject*)obj->unk00[32];
    void* arg2 = param2;

    ExtraDataList_GetEnableStateParent(arg1, arg2);
    return arg2;
}
}   // namespace ns_TESObjectREFR_GetEnableStateParent

// @f4 0x140481c40  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3213
namespace ns_TESObjectREFR_GetEnableStateInverse {
// TESObjectREFR_GetEnableStateInverse: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_IsEnableStateInverse();
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    ExtraDataList* spExtraList;  // 100

    void TESObjectREFR_GetEnableStateInverse();
};

void TESObjectREFR::TESObjectREFR_GetEnableStateInverse()
{
    spExtraList->ExtraDataList_IsEnableStateInverse();
}
}   // namespace ns_TESObjectREFR_GetEnableStateInverse

// @f4 0x140481c60  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3220
namespace ns_TESObjectREFR_SetEnableStateInverse {
// TESObjectREFR_SetEnableStateInverse: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_SetEnableStateInverse(bool);
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    ExtraDataList* inner;  // 100

    void TESObjectREFR_SetEnableStateInverse(bool abVal);
};

void TESObjectREFR::TESObjectREFR_SetEnableStateInverse(bool abVal)
{
    inner->ExtraDataList_SetEnableStateInverse(abVal);
}
}   // namespace ns_TESObjectREFR_SetEnableStateInverse

// @f4 0x140482070  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3430
namespace ns_TESObjectREFR_GetEnableStateChildList {
// TESObjectREFR_GetEnableStateChildList: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_GetEnableStateChildren();
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    ExtraDataList* spExtraList;  // 100

    void TESObjectREFR_GetEnableStateChildList();
};

void TESObjectREFR::TESObjectREFR_GetEnableStateChildList()
{
    spExtraList->ExtraDataList_GetEnableStateChildren();
}
}   // namespace ns_TESObjectREFR_GetEnableStateChildList

// @f4 0x1404827b0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3090
namespace ns_TESObjectREFR_AttachAllChildRef3D {
struct TESObjectREFR;
struct NiObject;
struct Object4;
struct Object5;
struct Object6;
struct LOADED_REF_DATA;
struct Object8;
struct NiRefObject;

struct NiObject
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void* IsNode();
};

struct Object4
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void* Get3D();
};

struct Object5
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void* Get3D();
    uint8_t pad8[0xe8];
    Object6* pLoadedData;
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned short iFlags;
};

struct LOADED_REF_DATA
{
    uint8_t pad0[0x20];
    unsigned short iFlags;
};

struct Object8
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct NiUpdateData
{
    float fTime;
    uint8_t pad4[0x4];
    void* pCamera;
    void* m10;
    int FadeNodeDepth;
};

extern uint32_t uGridsToLoad_uValue_str;
extern unsigned char bUseAttachRefController_uValue_str;
extern unsigned char FixedStrings_strRefAttachNode[];
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(BSSimpleList<uint32_t>*, void*);
BSSimpleList<uint32_t>* ExtraDataList_GetAttachRefChildren(void*);
void* ConfigureFadeNodeRange(void*, float, int);
void* TESObjectREFR_UnregisterFromPrecomputedVisibility(void*);
unsigned char TESObjectREFR_IsMarker(void*);
void* AttachRef3DToParent3D(void*, void*, void*, void*);
void* CreateAttachRefController(void*, void*, void*);
void* NiAVObject_Update(void*, void*);
NiObject* BSUtilities_GetObjectByName(void*, void*, unsigned char, bool);

class ExtraDataList;
struct TESObjectREFR
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void* Get3D();
    void AttachAllChildRef3D();
    uint8_t pad8[0xe8];
    LOADED_REF_DATA* pLoadedData;
    uint8_t padf8[0x8];
    ExtraDataList* spExtraList_pPtr;
};

void TESObjectREFR::AttachAllChildRef3D()
{
    BSSimpleList<uint32_t>* result = ExtraDataList_GetAttachRefChildren(this->spExtraList_pPtr);
    if (result && (result->m_pkNext || result->m_item))
    {
        NiObject* result3 = BSUtilities_GetObjectByName(this->Get3D(), FixedStrings_strRefAttachNode, 1, true);
        if (result3)
        {
            void* pattachnode = result3->IsNode();
            if (pattachnode)
            {
                do
                {
                    Object4* spchild = 0;
                    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(result, &spchild);
                    Object8* value16 = (Object8*)spchild;
                    if (spchild != 0)
                    {
                        Object5* value7 = (Object5*)spchild;
                        void* result6 = spchild->Get3D();
                        if (result6 != 0)
                        {
                            if (bUseAttachRefController_uValue_str != 0)
                            {
                                CreateAttachRefController(this, pattachnode, value7);
                            }
                            else
                            {
                                void* result8 = value7->Get3D();
                                AttachRef3DToParent3D(this, pattachnode, value7, result8);
                                if (value7->pLoadedData != 0)
                                {
                                    value7->pLoadedData->iFlags |= 0x2000;
                                }
                                TESObjectREFR_UnregisterFromPrecomputedVisibility(value7);
                                unsigned char result11 = TESObjectREFR_IsMarker(value7);
                                if (result11 != 0 && this->pLoadedData != 0)
                                {
                                    this->pLoadedData->iFlags |= 0x100;
                                }
                            }
                        }
                        value16 = (Object8*)value7;
                    }
                    BSSimpleList<uint32_t>* pkNext = result->m_pkNext;
                    if (value16 != 0)
                    {
                        NiRefObject* sub = (NiRefObject*)&value16->m20;
                        long result12 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
                        if (((result12 - 1) & 0x3ff) == 0)
                        {
                            sub->DeleteThis();
                        }
                    }
                    result = pkNext;
                } while (result != 0);
                void* result14 = this->Get3D();
                NiUpdateData ud;
                ud.pCamera = 0;
                ud.fTime = 0.0f;
                ud.m10 = 0;
                ud.FadeNodeDepth = 0;
                NiAVObject_Update(result14, &ud);
                ConfigureFadeNodeRange(result14, (float)((__int64)(uGridsToLoad_uValue_str)), 0);
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_AttachAllChildRef3D

// @f4 0x140482990  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3138
namespace ns_TESObjectREFR_DetachAllChildRef3D {
// addr: 0x140482990
// src: RTTI (BSHandleRefObject); Gamebryo (NiPointer<T>); reasoned

struct NiRefObject
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

class ExtraDataList;
struct TESObjectREFR
{
    char pad00[0x20];
    NiRefObject handleRefObject;
    char pad30[0xd0];
    ExtraDataList* spExtraList;
    void DetachAllChildRef3D();
};

template <class T>
struct LocalNiPointer
{
    T* m_pObject;

    ~LocalNiPointer() throw()
    {
        if (m_pObject)
        {
            NiRefObject* o = &m_pObject->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->m_uiRefCount, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
};

BSSimpleList<uint32_t>* ExtraDataList_GetAttachRefChildren(void* extraList) throw();
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, TESObjectREFR** out) throw();
void TESObjectREFR_DetachFromParentRef3D(TESObjectREFR* refr) throw();

void TESObjectREFR::DetachAllChildRef3D()
{
    BSSimpleList<uint32_t>* node = ExtraDataList_GetAttachRefChildren(spExtraList);
    if (node && (node->m_pkNext || node->m_item))
    {
        do
        {
            TESObjectREFR* spchild = 0;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&node->m_item, &spchild);
            LocalNiPointer<TESObjectREFR> refr;
            refr.m_pObject = spchild;
            if (refr.m_pObject)
                TESObjectREFR_DetachFromParentRef3D(refr.m_pObject);
            node = node->m_pkNext;
        } while (node);
    }
}
}   // namespace ns_TESObjectREFR_DetachAllChildRef3D

// @f4 0x140482a30  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2976
namespace ns_TESObjectREFR_StoreRefAttachNodeInitialPosition {
// src: Gamebryo (NiMatrix3: three 16-byte rows)
class __declspec(align(16)) NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arMatrix)
    {
        for (int i = 0; i < 3; ++i)
        {
            const float f3 = arMatrix.m_pEntry[i][3];
            const float f2 = arMatrix.m_pEntry[i][2];
            const float f1 = arMatrix.m_pEntry[i][1];
            const float f0 = arMatrix.m_pEntry[i][0];
            m_pEntry[i][0] = f0;
            m_pEntry[i][1] = f1;
            m_pEntry[i][2] = f2;
            m_pEntry[i][3] = f3;
        }
        return *this;
    }
    float m_pEntry[3][4];
};

// src: Gamebryo (NiTransform: rotation, translation, scale)
class __declspec(align(16)) NiTransform
{
public:
    NiTransform() { m_fScale = 1.0f; }
    // Copies the transform as four 16-byte rows; the scale default is written first and then overwritten
    // by the last row (translation and scale).
    NiTransform(const NiTransform& arTransform)
    {
        const float* pSource = &arTransform.m_Rotate.m_pEntry[0][0];
        float* pDest = &m_Rotate.m_pEntry[0][0];
        _mm_store_ps(pDest, _mm_load_ps(pSource));
        _mm_store_ps(pDest + 4, _mm_load_ps(pSource + 4));
        _mm_store_ps(pDest + 8, _mm_load_ps(pSource + 8));
        m_fScale = 1.0f;
        _mm_store_ps(pDest + 12, _mm_load_ps(pSource + 12));
    }

    NiTransform operator*(const NiTransform& arTransform) const;

    NiMatrix3 m_Rotate;      // 0x00
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3c
};


// src: PC_PDB_2019 (NiAVObject: its parent at 0x28, local transform at 0x30)
class NiNode;
class NiAVObject
{
public:
    char cData00[0x28];
    NiNode* m_pkParent;          // 0x28
    NiTransform m_kLocal;        // 0x30
};

class NiNode : public NiAVObject
{
};

// src: PC_PDB_2019 (BSUtilities)
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryCore, bool abDontAttach);
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetAttachNodeInitialTransform(const NiTransform& arTransform);
};

extern const BSFixedString FixedStrings_strRefAttachNode;   // the name of the attach node

// src: PC_PDB_2019 (TESObjectREFR; virtual slots from the class vtable)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)
    virtual void unresolved_vfunc_36();   // slot 36 (+0x120)
    virtual void unresolved_vfunc_37();   // slot 37 (+0x128)
    virtual void unresolved_vfunc_38();   // slot 38 (+0x130)
    virtual void unresolved_vfunc_39();   // slot 39 (+0x138)
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140)
    virtual void unresolved_vfunc_41();   // slot 41 (+0x148)
    virtual void unresolved_vfunc_42();   // slot 42 (+0x150)
    virtual void unresolved_vfunc_43();   // slot 43 (+0x158)
    virtual void unresolved_vfunc_44();   // slot 44 (+0x160)
    virtual void unresolved_vfunc_45();   // slot 45 (+0x168)
    virtual void unresolved_vfunc_46();   // slot 46 (+0x170)
    virtual void unresolved_vfunc_47();   // slot 47 (+0x178)
    virtual void unresolved_vfunc_48();   // slot 48 (+0x180)
    virtual void unresolved_vfunc_49();   // slot 49 (+0x188)
    virtual void unresolved_vfunc_50();   // slot 50 (+0x190)
    virtual void unresolved_vfunc_51();   // slot 51 (+0x198)
    virtual void unresolved_vfunc_52();   // slot 52 (+0x1a0)
    virtual void unresolved_vfunc_53();   // slot 53 (+0x1a8)
    virtual void unresolved_vfunc_54();   // slot 54 (+0x1b0)
    virtual void unresolved_vfunc_55();   // slot 55 (+0x1b8)
    virtual void unresolved_vfunc_56();   // slot 56 (+0x1c0)
    virtual void unresolved_vfunc_57();   // slot 57 (+0x1c8)
    virtual void unresolved_vfunc_58();   // slot 58 (+0x1d0)
    virtual void unresolved_vfunc_59();   // slot 59 (+0x1d8)
    virtual void unresolved_vfunc_60();   // slot 60 (+0x1e0)
    virtual void unresolved_vfunc_61();   // slot 61 (+0x1e8)
    virtual void unresolved_vfunc_62();   // slot 62 (+0x1f0)
    virtual void unresolved_vfunc_63();   // slot 63 (+0x1f8)
    virtual void unresolved_vfunc_64();   // slot 64 (+0x200)
    virtual void unresolved_vfunc_65();   // slot 65 (+0x208)
    virtual void unresolved_vfunc_66();   // slot 66 (+0x210)
    virtual void unresolved_vfunc_67();   // slot 67 (+0x218)
    virtual void unresolved_vfunc_68();   // slot 68 (+0x220)
    virtual void unresolved_vfunc_69();   // slot 69 (+0x228)
    virtual void unresolved_vfunc_70();   // slot 70 (+0x230)
    virtual void unresolved_vfunc_71();   // slot 71 (+0x238)
    virtual void unresolved_vfunc_72();   // slot 72 (+0x240)
    virtual void unresolved_vfunc_73();   // slot 73 (+0x248)
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void SetBiped3DLoading(unsigned int auiCount);   // slot 119 (+0x3b8) (name assumed)
    virtual void OnBipedLoaded();   // slot 120 (+0x3c0) (name assumed)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460) (name assumed)

    void StoreRefAttachNodeInitialPosition();

    char cData08[0x18 - 0x8];
    unsigned short sInGameFormFlags;   // 0x18
    char cData1A[0x100 - 0x1a];
    ExtraDataList* spExtraList;         // 0x100
};

// Saves the attach node's transform relative to the root of the reference's 3D in its extra data.
// src: PC_PDB_2019 0x140482a30
void TESObjectREFR::StoreRefAttachNodeInitialPosition()
{
    if (static_cast<unsigned char>(sInGameFormFlags >> 2) & 1)
    {
        NiAVObject* pAttachNode = BSUtilities::GetObjectByName(Get3D(), FixedStrings_strRefAttachNode, true, true);
        if (pAttachNode)
        {
            NiTransform trans(pAttachNode->m_kLocal);
            for (NiNode* pParent = pAttachNode->m_pkParent; pParent; pParent = pParent->m_pkParent)
                trans = pParent->m_kLocal * trans;
            spExtraList->SetAttachNodeInitialTransform(trans);
        }
    }
}
}   // namespace ns_TESObjectREFR_StoreRefAttachNodeInitialPosition

// @f4 0x140482d70  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3439
namespace ns_TESObjectREFR_SetDroppedItemData {
uint64_t TESObjectREFR_GetRefPersists(layout::TESObjectREFR*);
uint64_t TESObjectREFR_GetQuestObject(layout::TESObjectREFR*);
uint64_t ExtraDataList_AddDroppedItem(ExtraDataList*, layout::TESObjectREFR*);
uint64_t TESObjectREFR_GetHandle(layout::TESObjectREFR*, uint64_t);
uint64_t ExtraDataList_SetItemDropper(ExtraDataList*, uint64_t);
class TESForm {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t AddChange(uint32_t) = 0;
};

extern uint64_t TESObjectREFR_pPlayerRefr;

void TESObjectREFR_SetDroppedItemData(layout::TESObjectREFR* apDropper, layout::TESObjectREFR* apDroppedItem)
{
    uint32_t hdroppedRef;
    uint32_t outputValue2;
    if (!(apDroppedItem == 0)) {
        if (!(apDropper == 0)) {
            const uint64_t value301 = TESObjectREFR_pPlayerRefr;
            if (!(reinterpret_cast<uint64_t>(apDropper) == value301)) {
                const uint64_t callResult421 = TESObjectREFR_GetRefPersists(apDroppedItem);
                if (!(static_cast<uint8_t>(callResult421) != 0)) {
                    const uint64_t callResult541 = TESObjectREFR_GetQuestObject(apDroppedItem);
                    if (!(static_cast<uint8_t>(callResult541) != 0)) {
                        ExtraDataList* value631 = apDropper->spExtraList.pPtr;
                        ExtraDataList_AddDroppedItem(value631, apDroppedItem);
                        TESObjectREFR_GetHandle(apDropper, reinterpret_cast<uintptr_t>(&hdroppedRef));
                        const uint32_t value911 = hdroppedRef;
                        ExtraDataList* value951 = apDroppedItem->spExtraList.pPtr;
                        outputValue2 = value911;
                        ExtraDataList_SetItemDropper(value951, reinterpret_cast<uintptr_t>(&outputValue2));
                        const uint64_t value1161 = *reinterpret_cast<const uint64_t*>(apDroppedItem);
                        reinterpret_cast<TESForm*>(apDroppedItem)->AddChange(0x80000000u);
                    }
                }
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_SetDroppedItemData

// @f4 0x140482e10  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3466
namespace ns_TESObjectREFR_GetPackageStartLocationWorld {
extern void **ExtraDataList_GetPackageStartLocation(void *extraData);
// src: reasoned — resolves an extra-data form only when its type matches.
void *GetTypedExtraForm74(const layout::TESObjectREFR* object) {
  void *extraData = object->spExtraList.pPtr;
  void **holder = ExtraDataList_GetPackageStartLocation(extraData);
  if (holder && *holder) {
    void *form = *holder;
    if (*(static_cast<const uint8_t *>(form) + 0x1A) == 74)
      return form;
  }
  return 0;
}
}   // namespace ns_TESObjectREFR_GetPackageStartLocationWorld

// @f4 0x140482e40  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3479
// src: PDB 1.10.155 name TESObjectREFR::GetPackageStartLocationInteriorCell.
extern void **ExtraDataList_GetPackageStartLocation(void *extraData);
// src: reasoned — resolves an extra-data form only when its type matches.
void *TESObjectREFR_GetPackageStartLocationInteriorCell(const layout::TESObjectREFR* object) {
  void *extraData = object->spExtraList.pPtr;
  void **holder = ExtraDataList_GetPackageStartLocation(extraData);
  if (holder && *holder) {
    void *form = *holder;
    if (*(static_cast<const uint8_t *>(form) + 0x1A) == 63)
      return form;
  }
  return 0;
}

// @f4 0x140482e70  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3492
namespace ns_TESObjectREFR_GetPackageStartLocationCoord {
extern "C" void* ExtraDataList_GetPackageStartLocation(void* self);

class ExtraDataList;
struct TESObjectREFR {
    uint8_t unk00[0xd0];
    uint64_t unkD0;
    uint8_t unkD8[0x28];
    ExtraDataList* spExtraList;
};

extern "C" void* TESObjectREFR_GetPackageStartLocationCoord(TESObjectREFR* self)
{
    void* pLoc = ExtraDataList_GetPackageStartLocation(self->spExtraList);
    if (pLoc != nullptr) {
        return reinterpret_cast<uint8_t*>(pLoc) + 8;
    }
    return &self->unkD0;
}
}   // namespace ns_TESObjectREFR_GetPackageStartLocationCoord

// @f4 0x140482eb0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3506
struct Self
{
    void**   m_pVt;
    uint8_t  m_auGap08[0xf8];
    void*    spExtraList;
};

typedef void (*VFunc)(Self* self, int arg);

extern "C" void ExtraDataList_SetPackageStartLocation(void* p, void* a2, void* a3, void* a4, float a5);

void TESObjectREFR_SetPackageStartLocation(Self* self, void* apWorld, void* apIntCell, void* aPt, float afzrotation)
{
    ExtraDataList_SetPackageStartLocation(self->spExtraList, apWorld, apIntCell, aPt, afzrotation);
    ((VFunc)self->m_pVt[13])(self, 0x800);
}

// @f4 0x140482f40  game/ai/AIProcess.h:1380
namespace ns_TESObjectREFR_ExtraData_lambda_81e17b85_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESObjectREFR_ExtraData_lambda_81e17b85_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_81e17b85_operator_call

// @f4 0x140482f70  game/ai/AIProcess.h:1395
namespace ns_TESObjectREFR_ExtraData_lambda_6698efe1_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESObjectREFR_ExtraData_lambda_6698efe1_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_6698efe1_operator_call

// @f4 0x1404830a0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:495
namespace ns_CheckFurnitureInteractingStateFunctor_operator_call {
// addr: 0x1404830a0

// A reference-counted header: vtable at +0x00, count at +0x08.
// src: PDB 1.10.155 (name)
class NiRefObject
{
public:
    virtual void Slot0() throw();        // 0x00
    virtual void DeleteThis() throw();   // 0x08

    uint32_t m_uiRefCount;       // 0x08
};

// The object the lookup returns: reference header at +0x20, flags at +0x134,
// another pointer at +0x300.  src: reasoned name
struct LookupObject
{
    uint8_t pad000[0x20];
    NiRefObject m_kRef;      // +0x20
    uint8_t pad030[0x104];
    uint32_t field134;      // +0x134
    uint8_t pad138[0x1c8];
    void* field300;         // +0x300
};

// The holder whose byte at +0x08 accumulates the result.  src: reasoned name
struct Holder
{
    void* rFurRef;          // +0x00
    bool  AllActorsReadyAndMarkersFull;          // +0x08
};

// src: reasoned name
extern "C" void* TESObjectREFR_GetMarkerUser(void* handle, uint32_t* outId, uint32_t a3, bool a4) throw();
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void* handle, void** outObject) throw();
extern "C" bool AIProcess_IsInstantInteractionInProgress(void* object) throw();

struct Ptr
{
    LookupObject* p;
    ~Ptr() throw()
    {
        if (p)
        {
            NiRefObject* ref = &p->m_kRef;
            if (((_InterlockedExchangeAdd((long*)&ref->m_uiRefCount, -1) - 1) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
};

// src: reasoned name
int32_t CheckFurnitureInteractingStateFunctor_operator_call(Holder* self, uint32_t aiIndex) throw()
{
    uint32_t id;
    void* handle = TESObjectREFR_GetMarkerUser(self->rFurRef, &id, aiIndex, true);
    void* spuser = NULL;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, &spuser);
    Ptr ptr;
    ptr.p = (LookupObject*)spuser;
    if (ptr.p)
    {
        LookupObject* object = ptr.p;
        bool matched = object->field300 != NULL
                    && !AIProcess_IsInstantInteractionInProgress(object->field300)
                    && (object->field134 & 0xc0000) == 0x80000;
        self->AllActorsReadyAndMarkersFull &= matched;
        return BSContainer::Continue;
    }
    self->AllActorsReadyAndMarkersFull = false;
    return BSContainer::Stop;
}
}   // namespace ns_CheckFurnitureInteractingStateFunctor_operator_call

// @f4 0x140483290  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:635
namespace ns_TESObjectREFR_ExtraData_lambda_d6da41d1_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct NiRefObject;

struct Object
{
    void* __this;
};

struct Object2
{
    uint8_t pad0[0xb8];
    Object3* mb8;
};

struct Object3
{
    uint8_t pad0[0x44];
    uint8_t m44;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

class TaskQueueInterface;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
void TESObjectREFR_GetMarkerUser(void*, void*, int, unsigned char);
void TaskQueueInterface_QueueStopInteractingQuick(void*, void*, unsigned char, int);

int TESObjectREFR_ExtraData_lambda_d6da41d1_operator_call(Object* apArg1, int aiIndex)
{
    int huser;
    Object2* spuser;
    int tmp;
    TESObjectREFR_GetMarkerUser(apArg1->__this, &huser, aiIndex, 1);
    spuser = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&huser, &spuser);
    if (spuser != 0)
    {
        Object4* value6 = (Object4*)spuser;
        if (spuser->mb8 != 0)
        {
            uint8_t value5 = spuser->mb8->m44;
            if (((uint8_t)(value5 - 4) & 0xfb) == 0)
            {
                tmp = huser;
                TaskQueueInterface_QueueStopInteractingQuick(TaskQueueInterface_pInstance, &tmp, 1, 0);
            }
        }
        NiRefObject* sub = (NiRefObject*)&value6->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_d6da41d1_operator_call

// @f4 0x140483340  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1143
namespace ns_TESObjectREFR_ExtraData_lambda_22e5717a_operator_call {
struct BSTSmartPointer_ExtraAnimSounds_SoundData;
struct Object;
struct ExtraAnimSounds_SoundData;

struct BSTSmartPointer_ExtraAnimSounds_SoundData
{
	ExtraAnimSounds_SoundData* pPtr;
};

struct Object
{
	unsigned __int64 __this;
};

struct Member8_Type2_0
{
	char pData[0x8];
};

struct ExtraAnimSounds_SoundData
{
	char pad00[0x8];
	Member8_Type2_0 NodeName;
	unsigned int DescriptorID;
};

void BGSAnimSoundStateManager_StartSavedSound(unsigned __int64, unsigned __int64, void*, unsigned int);

unsigned int TESObjectREFR_ExtraData_lambda_22e5717a_operator_call(Object* apThis, unsigned __int64 aKey, BSTSmartPointer_ExtraAnimSounds_SoundData* aspData)
{
	BGSAnimSoundStateManager_StartSavedSound(apThis->__this, aKey, &aspData->pPtr->NodeName, aspData->pPtr->DescriptorID);
	return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_22e5717a_operator_call

// @f4 0x1404834a0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2070
namespace ns_FindEmittanceProperty {
class NiNode;
class BSGeometry;

template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_pBase;                    // 0x08
    unsigned short m_usMaxSize;    // 0x10
    unsigned short m_usSize;       // 0x12
    unsigned short m_usESize;      // 0x14
    unsigned short m_usGrowBy;     // 0x16

    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T& operator[](unsigned int uiIndex) const { return m_pBase[uiIndex]; }
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiAVObject : public NiObject
{
public:
    char pad_008[0x118];
};

class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

class NiProperty
{
public:
    char pad_000[0x30];
};

class BSShaderProperty : public NiProperty
{
public:
    unsigned __int64 ulFlags;    // 0x30
};

class BSGeometry : public NiAVObject
{
public:
    char pad_120[0x10];
    NiPointer<NiProperty> spEffectState;     // 0x130
    NiPointer<BSShaderProperty> spShaderProperty;   // 0x138
};

// src: PC_PDB_2019 0x1404834a0
bool FindEmittanceProperty(NiAVObject* apObj)
{
    bool bResult = false;
    if (apObj)
    {
        BSGeometry* pgeom = apObj->IsGeometry();
        if (pgeom)
        {
            BSShaderProperty* pprop = pgeom->spShaderProperty;
            if (pprop && (pprop->ulFlags & 0x20000000) > 0)
                bResult = true;
        }
        else if (NiNode* pnode = apObj->IsNode())
        {
            unsigned int icount = pnode->m_kChildren.m_usSize;
            for (unsigned int i = 0; i < icount; ++i)
            {
                if (FindEmittanceProperty(pnode->m_kChildren[i]))
                {
                    bResult = true;
                    break;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_FindEmittanceProperty

// @f4 0x140483570  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2729
namespace ns_TESObjectREFR_ExtraDataNS_AttachToParentPhysics {

enum COL_LAYER
{
    L_UNIDENTIFIED = 0
};

class CFilter
{
public:
    uint32_t GetSystemGroup() const { return uiFilter >> 16; }

private:
    uint32_t uiFilter;
};

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
};

namespace bhkUtilFunctions
{
bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* object);
void SetLayerAndGroup(NiAVObject* object, COL_LAYER layer, uint32_t group);
}

struct MotionTypeFunctor
{
};

void BSVisit_TraverseScenegraphNPCollision_lambda_bd2b512d(NiAVObject* object, const MotionTypeFunctor& functor);

namespace TESObjectREFR_ExtraDataNS
{
void AttachToParentPhysics(NiAVObject* parent, NiAVObject* child);
}

// src: PC_PDB_2019 0x140483570
void TESObjectREFR_ExtraDataNS::AttachToParentPhysics(NiAVObject* apParent3D, NiAVObject* apChild3D)
{
    if (bhkUtilFunctions::FindFirstCollisionObject(apChild3D)) {
        BSVisit_TraverseScenegraphNPCollision_lambda_bd2b512d(apChild3D, MotionTypeFunctor());
        bhkNPCollisionObject* pparentColObj = bhkUtilFunctions::FindFirstCollisionObject(apParent3D);
        if (pparentColObj) {
            bhkUtilFunctions::SetLayerAndGroup(apChild3D, L_UNIDENTIFIED, pparentColObj->GetCollisionFilterInfo().GetSystemGroup());
        }
    }
}
}   // namespace ns_TESObjectREFR_ExtraDataNS_AttachToParentPhysics

// @f4 0x1404835e0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2735
namespace ns_TESObjectREFR_ExtraData_lambda_bd2b512d_operator_call {
void bhkNPCollisionObject_SetMotionType(void*, uint32_t);
uint8_t bhkNPCollisionObject_IsBodyConstrainedChild(void*);

int TESObjectREFR_ExtraData_lambda_bd2b512d_operator_call(void*, void* apColObj)
{
    if (bhkNPCollisionObject_IsBodyConstrainedChild(apColObj) == 0) {
        bhkNPCollisionObject_SetMotionType(apColObj, hknpMotionPropertiesId::PRESET_KEYFRAMED);
    }
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_bd2b512d_operator_call

// @f4 0x140483610  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2739
void bhkNPCollisionObject_SetMotionType(void*, uint32_t);
uint8_t bhkNPCollisionObject_IsBodyConstrainedChild(void*);

int TESObjectREFR_ExtraData_lambda_bd2b512d_helper_func_cdecl(void* apColObj)
{
    if (bhkNPCollisionObject_IsBodyConstrainedChild(apColObj) == 0) {
        bhkNPCollisionObject_SetMotionType(apColObj, hknpMotionPropertiesId::PRESET_KEYFRAMED);
    }
    return 0;
}

// @f4 0x140484360  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2925
namespace ns_TESObjectREFR_ExtraData_lambda_4361ad20_operator_call {
uint64_t bhkNPCollisionObject_IsBodyStaticOrKeyframed(layout::bhkNPCollisionObject*);

uint32_t TESObjectREFR_ExtraData_lambda_4361ad20_operator_call(uint64_t self, layout::bhkNPCollisionObject* apColObj)
{
    const uint64_t callResult1 = bhkNPCollisionObject_IsBodyStaticOrKeyframed(apColObj);
    if (static_cast<uint8_t>(callResult1) != 0) {
        return BSVisit::Continue;
    }
    apColObj->m_uFlags.Flags = (apColObj->m_uFlags.Flags | 8);
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_4361ad20_operator_call

// @f4 0x140484390  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2929
namespace ns_TESObjectREFR_ExtraData_lambda_4361ad20_helper_func_cdecl {
uint64_t bhkNPCollisionObject_IsBodyStaticOrKeyframed();

uint32_t TESObjectREFR_ExtraData_lambda_4361ad20_helper_func_cdecl(layout::bhkNPCollisionObject* apColObj)
{
    const uint64_t callResult1 = bhkNPCollisionObject_IsBodyStaticOrKeyframed();
    if (static_cast<uint8_t>(callResult1) != 0) {
        return BSVisit::Continue;
    }
    apColObj->m_uFlags.Flags = (apColObj->m_uFlags.Flags | 8);
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_4361ad20_helper_func_cdecl

// @f4 0x1404843d0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2938
namespace ns_RemoveAttachedRefController {
class NiRTTI;
class NiTimeController;
class NiExtraData;

class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot3();
    virtual void Slot4();
    virtual void IsSwitchNode();
    virtual BSFadeNode* IsFadeNode() throw();

    char pad08[0x08];
};

class NiObjectNET : public NiObject {
public:
    NiTimeController* GetController(const NiRTTI* apRTTI) const throw();
    void RemoveController(NiTimeController* apController) throw();
    NiExtraData* GetExtraData(const BSFixedString& arName) const throw();

    char pad10[0x20];
};

class __declspec(align(16)) NiPoint4 {
public:
    NiPoint4& operator=(const NiPoint4& src) { Set(src.x, src.y, src.z, src.w); return *this; }
    void Set(float fX, float fY, float fZ, float fW) { x = fX; y = fY; z = fZ; w = fW; }
    float x, y, z, w;
};

class NiMatrix3 { public: NiPoint4 m_pEntry[3]; };
class NiTransform { public: NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };

class NiAVObject : public NiObjectNET {
public:
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    char padB0[0x108 - 0xb0];
    uint64_t flags : 32;
};

struct LOADED_REF_DATA {
    char pad[0x20];
    uint16_t iFlags;
};

class NiExtraData {
public:
    char pad[0x18];
    uint32_t flags;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot50();
    virtual void Slot51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Slot76();
    virtual void Slot77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Slot112();
    virtual void Slot113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Slot139();
    virtual NiAVObject* Get3D() throw();

    void CheckAnimsNeedTransformUpdates(BSFadeNode& arNode) const throw();

    char pad08[0xf0 - 8];
    LOADED_REF_DATA* pLoadedData;
};

extern NiRTTI BSAttachRefController_ms_RTTI;
extern BSFixedString BSXFlags_TagS;

namespace {

// src: PC_PDB_2019 0x1404843d0
void RemoveAttachedRefController(TESObjectREFR& arRef) throw()
{
    NiAVObject* p3d = arRef.Get3D();
    if (!p3d)
        return;
    NiTimeController* pcontroller = p3d->GetController(&BSAttachRefController_ms_RTTI);
    if (!pcontroller)
        return;
    p3d->RemoveController(pcontroller);
    p3d->m_kLocal = p3d->m_kWorld;
    if (arRef.pLoadedData)
        arRef.pLoadedData->iFlags &= 0xdfff;
    NiExtraData* extra = p3d->GetExtraData(BSXFlags_TagS);
    if (extra)
        extra->flags &= 0xfffffeff;
    if ((uint8_t)(p3d->flags >> 14) & 1) {
        BSFadeNode* pfade = p3d->IsFadeNode();
        if (pfade)
            arRef.CheckAnimsNeedTransformUpdates(*pfade);
    }
}

}
}   // namespace ns_RemoveAttachedRefController

// @f4 0x140484550  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:4038
namespace ns_TESObjectREFR_ExtraData_lambda_62b214dc_operator_call {
struct lambda_62b214dc { bool* bvalid; int* esavetype; };   // the members used here

uint64_t TESObjectREFR_GetRefSavedFormTypeForBaseObject(uint64_t);

uint64_t TESObjectREFR_ExtraData_lambda_62b214dc_operator_call(lambda_62b214dc* self, uint64_t apForm)
{
    const uint64_t callResult221 = reinterpret_cast<TESForm*>(apForm)->IsBoundObject();
    if (!(static_cast<uint8_t>(callResult221) == 0)) {
        const uint64_t callResult351 = TESObjectREFR_GetRefSavedFormTypeForBaseObject(apForm);
        const uint64_t value401 = reinterpret_cast<uint64_t>(self->esavetype);
        const uint32_t value441 = *reinterpret_cast<const uint32_t*>(value401);
        const uint64_t value461 = reinterpret_cast<uint64_t>(self->bvalid);
        *reinterpret_cast<uint8_t*>(value461) = static_cast<uint8_t>(((value401 & 0xffffffffffffff00ULL) | static_cast<uint8_t>(static_cast<uint32_t>(callResult351) == value441)));
    } else {
        const uint64_t value561 = reinterpret_cast<uint64_t>(self->bvalid);
        *reinterpret_cast<uint8_t*>(value561) = 0;
    }
    const uint64_t value621 = reinterpret_cast<uint64_t>(self->bvalid);
    const uint8_t value721 = *reinterpret_cast<const uint8_t*>(value621);
    return static_cast<uint8_t>(value721 != static_cast<uint8_t>(0));
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_62b214dc_operator_call

// @f4 0x1404845c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectREFR_ExtraData_lambda_153a8837_operator_call {
struct EventTarget;

// Global manager; its event queue sits at 0x200.
struct EventManager
{
    uint8_t headerData[0x200];
    uint8_t queue[0x40];  // 0x200
};

extern EventManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, EventTarget* target, uint32_t event);

// Queues the event for the target when there is one; never stops the enumeration.
bool TESObjectREFR_ExtraData_lambda_153a8837_operator_call(const uint32_t* event, EventTarget* const* aHandle)
{
    if (*aHandle)
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->queue, *aHandle, *event);
    return false;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_153a8837_operator_call

// @f4 0x140484640  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectREFR_ExtraData_lambda_829baad3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectREFR_ExtraData_lambda_829baad3_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_829baad3_operator_call

// @f4 0x140484710  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_ExtraData_lambda_550f6f7a_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESObjectREFR_ExtraData_lambda_550f6f7a_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_550f6f7a_operator_call

// @f4 0x140484760  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectREFR_ExtraData_lambda_550f6f7a_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1404847e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_ExtraData_lambda_91d32187_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectREFR_ExtraData_lambda_91d32187_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_91d32187_operator_call

// @f4 0x140484800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_ExtraData_lambda_91d32187_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESObjectREFR_ExtraData_lambda_91d32187_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_91d32187_helper_func_cdecl

// @f4 0x140484870  game/ai/AIProcess.h:1441
namespace ns_TESObjectREFR_ExtraData_lambda_4b9f91bb_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_4b9f91bb_operator_call

// @f4 0x1404848b0  game/ai/AIProcess.h:1453
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESObjectREFR_ExtraData_lambda_39d903ad_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}

// @f4 0x1404848d0  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_TESObjectREFR_ExtraData_lambda_24564d09_operator_call {
class MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* TESObjectREFR_ExtraData_lambda_24564d09_operator_call()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_24564d09_operator_call

// @f4 0x140484930  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_TESObjectREFR_ExtraData_lambda_24564d09_helper_func_cdecl {
struct MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BSXFlags* BSXFlags_ctor(void* storage);

BSXFlags* TESObjectREFR_ExtraData_lambda_24564d09_helper_func_cdecl()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t flagsSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, flagsSize, 0, false);
    return storage ? BSXFlags_ctor(storage) : 0;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_24564d09_helper_func_cdecl

// @f4 0x1404849c0  game/ai/AIProcess.h:1441
namespace ns_TESObjectREFR_ExtraData_lambda_ebe2d5c9_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESObjectREFR_ExtraData_lambda_ebe2d5c9_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_ebe2d5c9_operator_call

// @f4 0x1404849f0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ExtraAnimSounds {

extern void BSTScatterTableEntry_dtor_ExtraAnimSounds(ScatterTableEntry* entry);   // entry destructor

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (pentry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* pfree = pentry->next;
                    if (pfree == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        BSTScatterTableEntry_dtor_ExtraAnimSounds(pentry);
                    } else {
                        BSTScatterTableEntry_dtor_ExtraAnimSounds(pentry);
                        memcpy_s(pentry, sizeof(*pentry), pfree, sizeof(*pentry));
                        pfree->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = pentry;
                    pentry = pentry->next;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ExtraAnimSounds

// @f4 0x140484f50  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_22e5717a {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
    }
};
}


// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

// A reference in the world.  src: RTTI

// The extra data of a reference's animation sounds.  src: modding community (Buffout 4 PDB, name)
class ExtraAnimSounds {
public:
    // One saved sound.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (its count, then the sound
    // name at +8 and a value at +0x10)
    struct SoundData {
        uint32_t refCount;
        BSFixedString sound;
        uint32_t value;
    };
};

// Plays the sounds of animation states.  src: modding community (Buffout 4 PDB, name)
class BGSAnimSoundStateManager {
public:
    // BGSAnimSoundStateManager::StartSavedSound  // src: modding community (Buffout 4 PDB)
    static void StartSavedSound(TESObjectREFR& ref, BSFixedString& name, BSFixedString& sound, uint32_t value);
};

// A hash table: names to saved animation sounds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BSTScatterTableBase {
public:
    struct Entry {
        BSFixedString Key;
        BSTSmartPointer<ExtraAnimSounds::SoundData> Value;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_22e5717ae323e4562b8d33e92ee5c8ae_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_22e5717a(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

// _lambda_22e5717ae323e4562b8d33e92ee5c8ae_: starts each saved sound on the reference (its type has no name in C++).
struct StartSounds {
    BSContainer::ForEachResult operator()(BSFixedString& name, BSTSmartPointer<ExtraAnimSounds::SoundData>& data)
    {
        BGSAnimSoundStateManager::StartSavedSound(ref, name, data->sound, data->value);
        return BSContainer::Continue;
    }

    TESObjectREFR& ref;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BSTScatterTableBase::BSTScatterTableBase_ForEachImpl_lambda_22e5717a<StartSounds>(StartSounds& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (entry != stop && result == BSContainer::Continue) {
        result = functor(entry->Key, entry->Value);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_22e5717a

// @f4 0x140485000  shared/formcomponents/TESLeveledList.h:245
namespace ns_TESLeveledList_ForEachNonListFormRecursive_lambda_62b214dc {
// src: PC_PDB_2019 0x140485000
// TESLeveledList::ForEachNonListFormRecursive<lambda>: walks a leveled list's base entries, descending into nested
// leveled lists, and runs the functor on every other form until it asks to stop. This instantiation's functor
// (from TESObjectREFR_ExtraData.cpp) checks that each form is a bound object of a given projectile source category.

namespace BSContainer {
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}


int GetProjectileSourceCategory(const TESForm* apForm);

// src: PC_PDB_2019 (LEVELED_OBJECT)
struct LEVELED_OBJECT
{
    TESForm* pForm;             // 00
    ContainerItemExtra* pItemExtra;           // 08
    unsigned short sCount;     // 10
    unsigned short sLevel;     // 12
    signed char cChanceNone;    // 14
};


// src: PC_PDB_2019 (TESLeveledList)
class TESGlobal;
class TESLeveledList : public BaseFormComponent
{
public:
    static TESLeveledList* GetFormAsLeveledList(TESForm* apForm);

    template <class Func>
    BSContainer::ForEachResult ForEachNonListFormRecursive(const Func& arFunc) const;

    TESGlobal* pChanceGlobal;                // 08
    void* pKeywordChanceA;              // 10
    LEVELED_OBJECT* pLeveledListA;      // 18
    LEVELED_OBJECT** pScriptAddedListA; // 20
    unsigned char ucScriptListCount;    // 28
    unsigned char ucBaseListCount;      // 29
};

template <class Func>
BSContainer::ForEachResult TESLeveledList::ForEachNonListFormRecursive(const Func& arFunc) const
{
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    for (unsigned int i = 0; i < ucBaseListCount && eresult == BSContainer::Continue; ++i)
    {
        if (pLeveledListA[i].pForm)
        {
            TESLeveledList* plist = GetFormAsLeveledList(pLeveledListA[i].pForm);
            if (plist)
                eresult = plist->ForEachNonListFormRecursive(arFunc);
            else
                eresult = arFunc(pLeveledListA[i].pForm);
        }
    }
    return eresult;
}

// The lambda of the original: every form must be a bound object of the wanted projectile source category.
struct MatchesProjectileSourceCategory
{
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        if (apForm->IsBoundObject())
            rbMatches = GetProjectileSourceCategory(apForm) == riCategory;
        else
            rbMatches = false;
        return rbMatches ? BSContainer::Continue : BSContainer::Stop;
    }

    bool& rbMatches;
    const int& riCategory;
};

template BSContainer::ForEachResult TESLeveledList::ForEachNonListFormRecursive<MatchesProjectileSourceCategory>(const MatchesProjectileSourceCategory&) const;
}   // namespace ns_TESLeveledList_ForEachNonListFormRecursive_lambda_62b214dc

// @f4 0x140485130  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData {
struct BSTScatterTableEntry_TESObjectREFR_ptr_bool
{
    uint64_t Key;
    uint8_t Value;
    uint8_t unknown009[7];
    BSTScatterTableEntry_TESObjectREFR_ptr_bool* pNext;
};

struct BSTScatterTableKernel
{
    uint8_t unknown000[4];
    uint32_t uiSize;
    uint8_t unknown008[8];
    BSTScatterTableEntry_TESObjectREFR_ptr_bool* pTerminator;
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData(BSTScatterTableKernel* table, BSTScatterTableEntry_TESObjectREFR_ptr_bool* apTable, uint32_t auiHashValue, uint64_t* aKey, uint8_t* aValue)
{
    BSTScatterTableEntry_TESObjectREFR_ptr_bool* found = NULL;
    if (apTable != NULL)
    {
        uint64_t index = (uint64_t)(table->uiSize - 1) & auiHashValue;
        BSTScatterTableEntry_TESObjectREFR_ptr_bool* node = &apTable[index];
        if (node != NULL && node->pNext != NULL)
        {
            uint64_t searchKey = *aKey;
            do
            {
                if (node->Key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->pNext;
            }
            while (node != NULL && node != table->pTerminator);
        }
    }
    bool result = (found != NULL);
    if (result)
        *aValue = found->Value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData

// @f4 0x140485260  gamebryo/corelibs/nimain/NiObjectNET.h:107
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_24564d09 {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_24564d09(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag() {
        etMemContextS = prev;
    }
};

struct NiObjectNET {
    uint64_t unk00[4];
    SubMap* pExtra;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void NiObjectNET::Dispatch(void* arKey, void* arFunc) {
    AutoTag tag(0x3c);
    if (!pExtra) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&pExtra), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_24564d09(pExtra, arKey, arFunc);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_24564d09

// @f4 0x1404853a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESObjectREFR_ExtraData {
struct BSTScatterTableEntry_unsigned_int_bool
{
    uint32_t Key;    // 00
    uint32_t value;  // 04
    BSTScatterTableEntry_unsigned_int_bool* pNext;  // 08
};

struct BSTScatterTableBase
{
    uint32_t unk00;          // 00
    uint32_t uiSize;       // 04
    uint32_t uiFree;      // 08
    uint32_t uiLastFree;     // 0C
    uint64_t pTerminator;          // 10
    void* pThreadScrapHeap;         // 18
    BSTScatterTableEntry_unsigned_int_bool* pTable;   // 20
};

typedef void (*ScatterEntryFunc)(BSTScatterTableEntry_unsigned_int_bool* entry, uint32_t* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_TESObjectREFR_ExtraData(BSTScatterTableBase* table, ScatterEntryFunc aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry_unsigned_int_bool* pentry = table->pTable;
    if (pentry) {
        for (uint32_t uisize = table->uiSize; uisize-- != 0;) {
            if (pentry->pNext) {
                aFunctor(pentry, &pentry->value);
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
            table->uiSize = 0;
            table->pTable = 0;
        }
    } else {
        table->uiSize = 0;
    }
    table->uiFree = table->uiSize;
    table->uiLastFree = table->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESObjectREFR_ExtraData

// @f4 0x140485440  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESObjectREFR_BSTScatterTableScrapAllocator {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct BSTScatterTableEntry_TESObjectREFR_ptr_bool {
    uint64_t key;
    uint64_t val;
    BSTScatterTableEntry_TESObjectREFR_ptr_bool* pNext;
};
struct BSTScatterTableBase {
    uint32_t u0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    void* pThreadScrapHeap;
    BSTScatterTableEntry_TESObjectREFR_ptr_bool* pTable;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_TESObjectREFR_BSTScatterTableScrapAllocator(BSTScatterTableBase* m, DestroyFn aFunctor, bool abFreeMemory) {
    BSTScatterTableEntry_TESObjectREFR_ptr_bool* pentry = m->pTable;
    if (pentry) {
        uint32_t uisize = m->uiSize;
        while (uisize) {
            --uisize;
            if (pentry->pNext) {
                aFunctor(&pentry->key, &pentry->val);
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(m->pThreadScrapHeap, m->pTable);
            m->uiSize = 0;
            m->pTable = 0;
        }
    } else {
        m->uiSize = 0;
    }
    m->uiFree = m->uiSize;
    m->uiLastFree = m->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESObjectREFR_BSTScatterTableScrapAllocator

// @f4 0x1404854e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_unsigned_int_bool {
    uint32_t Key;
    uint8_t Value;
    BSTScatterTableEntry_unsigned_int_bool* pNext;

    void Set(const uint32_t& newKey, const uint8_t& newValue, BSTScatterTableEntry_unsigned_int_bool* nextEntry) {
        Key = newKey;
        Value = newValue;
        pNext = nextEntry;
    }
};

struct ScatterTable;
extern BSTScatterTableEntry_unsigned_int_bool* BSTScatterTableKernel_GetNewEntry_uint_bool_BSTScatterTableScrapAllocator(ScatterTable* table, BSTScatterTableEntry_unsigned_int_bool* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry_unsigned_int_bool* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(BSTScatterTableEntry_unsigned_int_bool* entries, uint32_t hash, const uint32_t* key, const uint8_t* value);
};

bool ScatterTable::InsertEntry(BSTScatterTableEntry_unsigned_int_bool* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint8_t* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_bool* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry_unsigned_int_bool* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry_unsigned_int_bool* pentry = BSTScatterTableKernel_GetNewEntry_uint_bool_BSTScatterTableScrapAllocator(this, entries);
                if (pentry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_bool* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        pentry->Set(*aKey, *aValue, phead->pNext);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry_unsigned_int_bool), phead, sizeof(BSTScatterTableEntry_unsigned_int_bool));
                        pcoll->pNext = pentry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor

// @f4 0x140485650  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData {
struct BSTScatterTableEntry_TESObjectREFR_ptr_bool
{
    uint64_t Key;
    uint8_t Value;
    BSTScatterTableEntry_TESObjectREFR_ptr_bool* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_TESObjectREFR_ptr_bool* pTerminator;
};

extern BSTScatterTableEntry_TESObjectREFR_ptr_bool* BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableScrapAllocator(BSTScatterTableKernel* table, BSTScatterTableEntry_TESObjectREFR_ptr_bool* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_TESObjectREFR_ptr_bool* entry, BSTScatterTableEntry_TESObjectREFR_ptr_bool* next, const uint64_t* key, const uint8_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_TESObjectREFR_ptr_bool* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_TESObjectREFR_ptr_bool* start, const uint64_t* key)
{
    BSTScatterTableEntry_TESObjectREFR_ptr_bool* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData(BSTScatterTableKernel* table, BSTScatterTableEntry_TESObjectREFR_ptr_bool* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint8_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_TESObjectREFR_ptr_bool* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_TESObjectREFR_ptr_bool* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_TESObjectREFR_ptr_bool* pentry = BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableScrapAllocator(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_TESObjectREFR_ptr_bool* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData

// @f4 0x1404857c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_bool_BSTScatterTableScrapAllocator_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_bool_BSTScatterTableScrapAllocator(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_bool_BSTScatterTableScrapAllocator_BSTScatterTableKernel(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_bool_BSTScatterTableScrapAllocator(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_bool_BSTScatterTableScrapAllocator_BSTScatterTableKernel

// @f4 0x140485850  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_bool_BSTScatterTableScrapAllocator_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableScrapAllocator(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESObjectREFR_bool_BSTScatterTableScrapAllocator_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableScrapAllocator(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_bool_BSTScatterTableScrapAllocator_BSTScatterTableKernel

// @f4 0x1404858e0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4361ad20 {
struct PhysicsBody;
struct NiNode;

struct CollisionObject
{
    typedef PhysicsBody* (*GetBodyMethod)(CollisionObject* object);

    bool HasBody()
    {
        return reinterpret_cast<GetBodyMethod>(methods[25])(this) != 0;
    }

    const void* const* methods;
    uint32_t referenceCount;
    void* sceneObject;
    uint16_t flags;
};

bool bhkNPCollisionObject_IsBodyStaticOrKeyframed(CollisionObject* object);


struct MatrixRow
{
    Vector3 axis;
    float padding;
};

struct Transform
{
    MatrixRow right;
    MatrixRow forward;
    MatrixRow up;
    Vector3 translation;
    float scale;
};

struct Bound
{
    Vector3 center;
    float radius;
};

class NiTimeController;
class NiExtraDataContainer;
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual void* AsGeometry();
    virtual NiNode* AsNode();

    uint32_t m_uiRefCount;
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    Transform m_kLocal;
    Transform m_kWorld;
    Transform previousWorld;
    Bound worldBound;
    CollisionObject* m_spCollisionObject;
    void* m_uFlags;
    uint64_t uiUserData;
    void* userData;
};

struct SceneChild
{
    NiAVObject* object;

    NiAVObject* Get() const { return object; }
};

struct ChildArray
{
    void* allocator;
    SceneChild* entries;
    uint16_t capacity;
    uint16_t endIndex;

    const SceneChild& GetAt(unsigned int index) const { return entries[index]; }
};

struct NiNode : NiAVObject
{
    ChildArray children;
};

int BSVisit_TraverseScenegraphNPCollision_lambda_4361ad20(NiAVObject* apAVObject, void* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject)
    {
        CollisionObject* collision = apAVObject->m_spCollisionObject;
        if (collision && collision->HasBody() && !bhkNPCollisionObject_IsBodyStaticOrKeyframed(collision))
            collision->flags |= 8;

        NiNode* node = apAVObject->AsNode();
        if (node)
        {
            const unsigned int endIndex = node->children.endIndex;
            for (; index < endIndex && result != 1; ++index)
                result = BSVisit_TraverseScenegraphNPCollision_lambda_4361ad20(node->children.GetAt(index).Get(), visitor);
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4361ad20

// @f4 0x1404859b0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_bd2b512d {
// addr: 0x1404859b0
// src: public symbol PC_PDB_2019 0x1404859b0
// BSVisit::TraverseScenegraphNPCollision, visitor body inlined

struct NiCollisionObject {
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual void v04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void* IsbhkNPCollisionObject();
};

// collision object query, bhkNPCollisionObject::SetMotionType
extern bool bhkNPCollisionObject_IsBodyConstrainedChild(NiCollisionObject* apCollision);
extern void bhkNPCollisionObject_SetMotionType(const NiCollisionObject* apCollision, int aePreset);

struct NiNode;

struct NiAVObject {
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual NiNode* IsNode();

    uint8_t pad08[0xf8];
    NiCollisionObject* m_spCollisionObject;
};

struct NiNode : NiAVObject {
    uint8_t pad108[0x20];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t childCount;
};


int BSVisit_TraverseScenegraphNPCollision_lambda_bd2b512d(NiAVObject* apAVObject, Visitor& visitor)
{
    uint32_t i = 0;
    int econtrol = 0;
    if (apAVObject) {
        NiCollisionObject* pcolObj = apAVObject->m_spCollisionObject;
        if (pcolObj && pcolObj->IsbhkNPCollisionObject() && !bhkNPCollisionObject_IsBodyConstrainedChild(pcolObj)) {
            bhkNPCollisionObject_SetMotionType(pcolObj, hknpMotionPropertiesId::PRESET_KEYFRAMED);
        }
        NiNode* pnode = apAVObject->IsNode();
        if (pnode) {
            uint32_t icount = pnode->childCount;
            for (; i < icount; ++i) {
                if (econtrol == 1) {
                    break;
                }
                NiAVObject** children = pnode->children;
                NiAVObject* child = children[i];
                econtrol = BSVisit_TraverseScenegraphNPCollision_lambda_bd2b512d(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_bd2b512d

// @f4 0x140485a80  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_unsigned_int_bool_ctor {
extern unsigned char BSTScatterTableKernel_deadbeef_uint_bool_BSTScatterTableScrapAllocator[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* cbuffer);

struct ScatterEntry;

// BSTDefaultScrapScatterTable<uint, bool> // src: PDB 1.10.155
struct ScatterKernel
{
    char           gap0;
    unsigned int   uiSize;
    unsigned int   uiFree;
    unsigned int   uiLastFree;
    ScatterEntry*  pTerminator;
};

struct ScrapAllocator
{
    void* pThreadScrapHeap;
};

struct BSTDefaultScrapScatterTable_unsigned_int_bool : ScatterKernel, ScrapAllocator
{
    ScatterEntry* volatile pTable;

    BSTDefaultScrapScatterTable_unsigned_int_bool();
};

// BSTDefaultScrapScatterTable<unsigned int,bool>::BSTDefaultScrapScatterTable<unsigned int,bool>  // src: PDB 1.10.155
BSTDefaultScrapScatterTable_unsigned_int_bool::BSTDefaultScrapScatterTable_unsigned_int_bool()
{
    pTerminator = (ScatterEntry*)BSTScatterTableKernel_deadbeef_uint_bool_BSTScatterTableScrapAllocator;
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    pThreadScrapHeap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    pTable = nullptr;
}
}   // namespace ns_BSTDefaultScrapScatterTable_unsigned_int_bool_ctor

// @f4 0x140485ae0  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_TESObjectREFR_bool_ctor {
extern const char BSTScatterTableKernel_deadbeef_TESObjectREFR_bool_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTDefaultScrapScatterTable_TESObjectREFR_ptr_bool {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTDefaultScrapScatterTable_TESObjectREFR_ptr_bool* BSTDefaultScrapScatterTable_TESObjectREFR_bool_ctor(BSTDefaultScrapScatterTable_TESObjectREFR_ptr_bool* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_TESObjectREFR_bool_BSTScatterTableScrapAllocator;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_TESObjectREFR_bool_ctor

// @f4 0x140485b40  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_bool_BSTDefaultScrapScatterTable {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_uint_bool_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_bool_BSTDefaultScrapScatterTable(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_uint_bool_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->uiLastFree = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_bool_BSTDefaultScrapScatterTable

// @f4 0x140485ba0  bscore/bsthashmap.h:151
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_TESObjectREFR_bool_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_TESObjectREFR_bool(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_TESObjectREFR_bool_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->uiLastFree = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}

// @f4 0x140485c00  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_bool_BSTScatterTableScrapAllocator {
extern const char BSTScatterTableKernel_deadbeef_uint_bool_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTScatterTableBase {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTScatterTableBase* BSTScatterTableBase_ctor_bool_BSTScatterTableScrapAllocator(BSTScatterTableBase* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_uint_bool_BSTScatterTableScrapAllocator;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_bool_BSTScatterTableScrapAllocator

// @f4 0x140485c60  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_TESObjectREFR_bool {
extern const char BSTScatterTableKernel_deadbeef_TESObjectREFR_bool_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTScatterTableBase {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTScatterTableBase* BSTScatterTableBase_ctor_TESObjectREFR_bool(BSTScatterTableBase* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_TESObjectREFR_bool_BSTScatterTableScrapAllocator;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_TESObjectREFR_bool

// @f4 0x140485d40  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_uint_bool {
struct BSTScatterTableScrapAllocator { ScrapHeap* pThreadScrapHeap; };   // the members used here

void* BSTScatterTableScrapAllocator_ctor_uint_bool(BSTScatterTableScrapAllocator* apArg1)
{
    apArg1->pThreadScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_uint_bool

// @f4 0x140485d80  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_TESObjectREFR_bool {
struct BSTScatterTableScrapAllocator { ScrapHeap* pThreadScrapHeap; };   // the members used here

void* BSTScatterTableScrapAllocator_ctor_TESObjectREFR_bool(BSTScatterTableScrapAllocator* apArg1)
{
    apArg1->pThreadScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_TESObjectREFR_bool

// @f4 0x140485dc0  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_unsigned_int_bool_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_uint_bool_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_unsigned_int_bool_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_uint_bool_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->uiLastFree = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_unsigned_int_bool_ctor

// @f4 0x140485e20  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_TESObjectREFR_bool_ctor {
struct MemoryManager;
struct ScrapHeap;
struct ScatterEntry;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const ScatterEntry BSTScatterTableKernel_deadbeef_TESObjectREFR_bool_BSTScatterTableScrapAllocator;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

struct ScratchStorage
{
    ScrapHeap* heap;
    ScatterEntry* entries;

    explicit ScratchStorage(ScrapHeap* heap) : heap(heap), entries(0) {}
};

struct BSTScrapHashMap_TESObjectREFR_ptr_bool
{
    uint32_t policyState[3];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const ScatterEntry* pTerminator;
    ScratchStorage storage;

    BSTScrapHashMap_TESObjectREFR_ptr_bool* BSTScrapHashMap_TESObjectREFR_bool_ctor();
};

BSTScrapHashMap_TESObjectREFR_ptr_bool* BSTScrapHashMap_TESObjectREFR_ptr_bool::BSTScrapHashMap_TESObjectREFR_bool_ctor()
{
    pTerminator = &BSTScatterTableKernel_deadbeef_TESObjectREFR_bool_BSTScatterTableScrapAllocator;
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    storage = ScratchStorage(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer));
    return this;
}
}   // namespace ns_BSTScrapHashMap_TESObjectREFR_bool_ctor

// @f4 0x140485f80  shared/extradata/ExtraDataObjects.h:3847
namespace ns_ExtraAnimSounds_SoundData_ctor_BSFixedString {
// src: reasoned — constructs a tagged name/value record with a copied fixed
// string.
struct ExtraAnimSounds_SoundData {
  uint32_t uiRefCount;
  BSFixedString NodeName;
  uint32_t DescriptorID;
  ExtraAnimSounds_SoundData(const BSFixedString &source, uint32_t initialValue);
};
ExtraAnimSounds_SoundData::ExtraAnimSounds_SoundData(const BSFixedString &arNodeName,
                                   uint32_t aDescriptorID)
    : uiRefCount(0), NodeName(arNodeName), DescriptorID(aDescriptorID) {}
}   // namespace ns_ExtraAnimSounds_SoundData_ctor_BSFixedString

// @f4 0x140485ff0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_bool_BSTScatterTableScrapAllocator {
struct HashEntry
{
	uint32_t key;
	uint32_t value;
	HashEntry* next;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	HashEntry* pTerminator;
	void* pThreadScrapHeap;
	HashEntry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_uint_bool_BSTScatterTableScrapAllocator(HashEntry* entry, uint32_t* value);
void ScrapHeap_Deallocate(void* allocator, HashEntry* entries);

// Destroys every used entry, frees the entry block and resets the counts.
void BSTScatterTableBase_dtor_uint_bool_BSTScatterTableScrapAllocator(BSTScatterTableBase* table)
{
	HashEntry* entry = table->pTable;
	if (entry)
	{
		uint32_t remaining = table->uiSize;
		while (remaining)
		{
			--remaining;
			if (entry->next)
			{
				BSTScatterTableKernel_NoOpFunctor_uint_bool_BSTScatterTableScrapAllocator(entry, &entry->value);
				entry->next = NULL;
			}
			++entry;
		}
		ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
		table->uiSize = 0;
		table->uiFree = 0;
		table->pTable = NULL;
	}
	else
	{
		table->uiSize = 0;
		table->uiFree = 0;
	}
	table->uiLastFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_bool_BSTScatterTableScrapAllocator

// @f4 0x140486090  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESObjectREFR_bool_BSTScatterTableScrapAllocator {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    Entry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_bool_BSTScatterTableScrapAllocator(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_TESObjectREFR_bool_BSTScatterTableScrapAllocator(BSTScatterTableBase* table)
{
    Entry* entry = table->pTable;
    if (entry) {
        for (uint32_t remaining = table->uiSize; remaining-- != 0;) {
            if (entry->field_10) {
                BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_bool_BSTScatterTableScrapAllocator(entry, &entry->field_08);
                entry->field_10 = 0;
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = 0;
        table->uiLastFree = 0;
        return;
    }
    table->uiSize = 0;
    table->uiFree = 0;
    table->uiLastFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESObjectREFR_bool_BSTScatterTableScrapAllocator

// @f4 0x1404861c0  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void DeleteThis(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSXFlags_operator_assign(RefCell42a* self, RefCounted42a* apObject)
{
    RefCounted42a* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->DeleteThis(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}

// @f4 0x140486250
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectREFR_ExtraData {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<TESObjectREFR*, bool>: one slot of the hash table.
struct BSTScatterTableEntry_TESObjectREFR_ptr_bool {
    void* Key;
    bool Value;
    BSTScatterTableEntry_TESObjectREFR_ptr_bool* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_TESObjectREFR_ptr_bool* BSTScatterTableEntry_scalar_deleting_dtor_TESObjectREFR_ExtraData(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry_TESObjectREFR_ptr_bool* BSTScatterTableEntry_TESObjectREFR_ptr_bool::BSTScatterTableEntry_scalar_deleting_dtor_TESObjectREFR_ExtraData(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectREFR_ExtraData

// @f4 0x140486300  bscore/BSTScatterTable.h:1176
namespace ns_BSTScatterTableBase_ClearImpl_uint {
extern "C" void BSTScatterTableKernel_NoOpFunctor_uint_bool_BSTScatterTableScrapAllocator(void* a, void* b);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t unk10[0x8];
    void* pThreadScrapHeap;
    void* pTable;
};

struct Node {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

extern "C" uint32_t BSTScatterTableBase_ClearImpl_uint(BSTScatterTableBase* self, uint8_t abFreeMemory)
{
    Node* node = static_cast<Node*>(self->pTable);
    uint32_t result;
    if (node != nullptr) {
        for (uint32_t count = self->uiSize; count-- != 0;) {
            if (node->unk08 != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_uint_bool_BSTScatterTableScrapAllocator(node, &node->unk04);
                node->unk08 = nullptr;
            }
            node = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(node) + 0x10);
        }
        if (abFreeMemory != 0) {
            ScrapHeap_Deallocate(self->pThreadScrapHeap, self->pTable);
            self->uiSize = 0;
            self->pTable = nullptr;
        }
    } else {
        self->uiSize = 0;
    }
    result = self->uiSize;
    self->uiFree = result;
    self->uiLastFree = result;
    return result;
}
}   // namespace ns_BSTScatterTableBase_ClearImpl_uint

// @f4 0x1404864b0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData_2

// @f4 0x140486510  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_bool_BSTScatterTableScrapAllocator {
// One entry of the hash bucket chain.  src: reasoned name
struct HashEntry
{
    int m_iKey;                 // +0x00
    unsigned char m_ucField4;   // +0x04
    char pad5[3];
    HashEntry* m_pNext;         // +0x08
};

// The hash map.  src: reasoned name
struct HashMap
{
    char pad0[0x04];
    unsigned int m_uiCount;     // +0x04
    char pad8[0x08];
    HashEntry* m_pSentinel;     // +0x10
    char pad18[0x08];
    HashEntry* m_pEntries;      // +0x20
};

// Computes the hash of the key.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC_2(unsigned int* aHash, int aKey, int aSeed);

// Looks the key up and returns its flag byte.
// src: reasoned name
bool BSTScatterTableBase_GetAtImpl_uint_bool_BSTScatterTableScrapAllocator(HashMap* self, int* aKey, unsigned char* aValue, void* aUnused)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    HashEntry* found = NULL;
    if (self->m_pEntries != NULL)
    {
        unsigned long long index = (unsigned long long)(self->m_uiCount - 1) & hash;
        HashEntry* entry = (HashEntry*)((char*)self->m_pEntries + index * 16);
        if (entry != NULL && entry->m_pNext != NULL)
        {
            do
            {
                if (entry->m_iKey == *aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->m_pNext;
                if (entry == NULL)
                    break;
            } while (entry != self->m_pSentinel);
        }
    }

    bool result = found != NULL;
    if (result)
        *aValue = (unsigned char)found->m_ucField4;
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_bool_BSTScatterTableScrapAllocator

// @f4 0x1404865a0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESObjectREFR_bool_BSTScatterTableScrapAllocator {
struct Form;
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const Form* form, uint32_t seed);

struct FormFlagEntry
{
    const Form* form;
    bool flag;
    FormFlagEntry* next;
};

struct FormFlagTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    FormFlagEntry* chainEnd;
    void* allocator;
    FormFlagEntry* entries;

    void Find(const FormFlagEntry*& found, const Form* const& key, uint32_t hash) const
    {
        FormFlagEntry* buckets = entries;
        found = 0;
        if (buckets)
        {
            const FormFlagEntry* entry = buckets + (static_cast<size_t>(capacity - 1) & hash);
            if (entry && entry->next)
            {
                do
                {
                    if (entry->form == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
    }

    bool BSTScatterTableBase_GetAtImpl_TESObjectREFR_bool_BSTScatterTableScrapAllocator(const Form* const& key, bool& flag) const;
};

bool FormFlagTable::BSTScatterTableBase_GetAtImpl_TESObjectREFR_bool_BSTScatterTableScrapAllocator(const Form* const& aKey, bool& aValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
    const FormFlagEntry* entry;
    Find(entry, aKey, hash);
    const bool found = entry != 0;
    if (found)
        aValue = entry->flag;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESObjectREFR_bool_BSTScatterTableScrapAllocator

// @f4 0x140486670  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1837
namespace ns_GetLinkedDoorFromTeleportData {
struct DoorTeleportData
{
    char pad0[0x8];
    uint32_t hLinkedDoor; // +0x8
};

class DoorTeleportData;
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, void** out);

struct Obj {
    uint8_t unk00[0x28];
    volatile long refCount;
};

extern "C" void GetLinkedDoorFromTeleportData_DoorTeleportData_BSPointerHandleSmartPointer(DoorTeleportData* self, layout::BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_TESObjectREFR* arDoor)
{
    if (self != nullptr) {
        uint32_t handle = self->hLinkedDoor;
        void* resolved = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &resolved);
        void* old = arDoor->m_pObject;
        void* ptr = resolved;
        if (old != ptr) {
            if (ptr != nullptr) {
                Obj* obj = reinterpret_cast<Obj*>(ptr);
                _InterlockedIncrement(&obj->refCount);
                ptr = resolved;
            }
            arDoor->m_pObject = reinterpret_cast<TESObjectREFR*>(ptr);
            if (old != nullptr) {
                RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(old) + 0x20);
                long prev = _InterlockedDecrement(&rc->refCount);
                long val = prev;
                if ((val & 0x3ff) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(rc);
                    reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
                }
            }
            ptr = resolved;
        }
        if (ptr != nullptr) {
            RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
            long prev = _InterlockedDecrement(&rc->refCount);
            long val = prev;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    } else {
        void* old = arDoor->m_pObject;
        if (old != nullptr) {
            RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(old) + 0x20);
            arDoor->m_pObject = nullptr;
            long prev = _InterlockedDecrement(&rc->refCount);
            long val = prev;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace ns_GetLinkedDoorFromTeleportData

// @f4 0x140486730  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1755
namespace ns_GetLinkedTeleportData {
class TESObjectCELL;
class DoorTeleportData
{
public:
    TESObjectCELL* pTransitionCell;
    uint32_t hLinkedDoor;
    float position[3];
    float rotation[3];
    uint8_t cFlags;
};

class TESObjectREFR;

class ExtraDataList
{
public:
    DoorTeleportData* GetTeleport() const;
};


class TESObjectREFR
{
public:
    char pad00[0x20];
    HandleRefObject handleRefObject;
    char pad30[0xD0];
    ExtraDataList* spExtraList;
};

struct BSPointerHandleSmartPointer
{
    TESObjectREFR* m_pObject;
};

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, BSPointerHandleSmartPointer& out);

// src: PC_PDB_2019 0x140486730
DoorTeleportData* GetLinkedTeleportData(DoorTeleportData* apTel)
{
    DoorTeleportData* result = nullptr;
    if (apTel) {
        uint32_t handle = apTel->hLinkedDoor;
        BSPointerHandleSmartPointer spdoorRef;
        spdoorRef.m_pObject = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, spdoorRef);
        TESObjectREFR* spdoor = spdoorRef.m_pObject;
        if (spdoor) {
            DoorTeleportData* teleport = spdoor->spExtraList->GetTeleport();
            HandleRefObject* refObject = &spdoor->handleRefObject;
            long count = _InterlockedExchangeAdd(&refObject->refCount, -1) - 1;
            if ((count & 0x3FF) == 0)
                refObject->DeleteThis();
            result = teleport;
        }
    }
    return result;
}
}   // namespace ns_GetLinkedTeleportData

// @f4 0x1404867c0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_bool_BSTScatterTableScrapAllocator {
struct BSTScatterTableEntry_unsigned_int_bool
{
    uint64_t value;     // 00
    BSTScatterTableEntry_unsigned_int_bool* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry_unsigned_int_bool* BSTScatterTableKernel_GetNewEntry_uint_bool_BSTScatterTableScrapAllocator(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_bool* apTable)
{
    BSTScatterTableEntry_unsigned_int_bool* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry_unsigned_int_bool* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_bool_BSTScatterTableScrapAllocator

// @f4 0x140486810  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableScrapAllocator {
// BSTScatterTableEntry<TESObjectREFR*, bool>: one slot of the hash table.
struct BSTScatterTableEntry_TESObjectREFR_ptr_bool {
    void* Key;
    bool Value;
    BSTScatterTableEntry_TESObjectREFR_ptr_bool* pNext;
};

// BSTScatterTableKernel for keys TESObjectREFR* and values bool: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_TESObjectREFR_ptr_bool* BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableScrapAllocator(BSTScatterTableEntry_TESObjectREFR_ptr_bool* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_TESObjectREFR_ptr_bool* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableScrapAllocator(BSTScatterTableEntry_TESObjectREFR_ptr_bool* apTable)
{
    BSTScatterTableEntry_TESObjectREFR_ptr_bool* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableScrapAllocator

// @f4 0x140486970  shared/tesforms/world/TESObjectREFR.h:665
namespace ns_TESObjectREFR_IsSkyMarker {
struct TESObjectREFR
{
    char pad00[0x10];
    uint32_t iFormFlags;                 // 0x10

    bool TESObjectREFR_IsMarker();
    bool TESObjectREFR_IsSkyMarker();

    inline bool HasFlag() const { return (iFormFlags >> 13) & 1; }
};

bool TESObjectREFR::TESObjectREFR_IsSkyMarker()
{
    if (TESObjectREFR_IsMarker() && HasFlag())
        return true;
    return false;
}
}   // namespace ns_TESObjectREFR_IsSkyMarker

// @f4 0x1404869b0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_bool_BSTScatterTableScrapAllocator()
{
}

// @f4 0x1404869c0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_bool_BSTScatterTableScrapAllocator {
void BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_bool_BSTScatterTableScrapAllocator(TESObjectREFR* const&, const bool&)
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_bool_BSTScatterTableScrapAllocator

// @f4 0x1404869d0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:482
struct CheckFurnitureInteractingStateFunctor {
    uint64_t rFurRef;
    uint8_t AllActorsReadyAndMarkersFull;
    unsigned int QAllActorsReadyAndMarkersFull();
};

unsigned int CheckFurnitureInteractingStateFunctor::QAllActorsReadyAndMarkersFull() {
    return AllActorsReadyAndMarkersFull;
}

// @f4 0x1404869e0  shared/formcomponents/BGSForcedLocRefType.h:42
struct BGSForcedLocRefType {
    uint64_t unk00;
    BGSLocationRefType* pForcedType;
    BGSLocationRefType* QForcedType();
};

BGSLocationRefType* BGSForcedLocRefType::QForcedType() {
    return pForcedType;
}

// @f4 0x1404869f0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:395
// Stand-in for the pointed-to type until include/ defines it.
struct CalculateFirstFreeMarkerFunctor {
    uint8_t unknown0[16];
    int uiMarkerid;
    int QFoundMarker();
};

// Reads the value through argument 1.
int CalculateFirstFreeMarkerFunctor::QFoundMarker() { return uiMarkerid; }

// @f4 0x140486a00  shared/tesforms/world/TESWorldSpace.h:646
namespace ns_TESWorldSpace_QHasDefaultLeveledData {
struct TESWorldSpace {
    char m_pad_0x0[0x2c0];
    void* pLvlDataCellA;
    bool QHasDefaultLeveledData();
};

bool TESWorldSpace::QHasDefaultLeveledData() { return pLvlDataCellA != 0; }
}   // namespace ns_TESWorldSpace_QHasDefaultLeveledData

// @f4 0x140486a10  shared/tesforms/objects/TESFurniture.h:119
namespace ns_TESFurniture_QIsPerch {
struct TESFurniture {
    char m_pad_0x0[0x17c];
    unsigned iFurnFlags;
    unsigned QIsPerch();
};

unsigned TESFurniture::QIsPerch() { return (iFurnFlags >> 26) & 1; }
}   // namespace ns_TESFurniture_QIsPerch

// @f4 0x140486a20  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_TESObjectREFR_bool_QKey_TESObjectREFR_ExtraData(void* self) { return self; }

// @f4 0x140486a30  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESObjectREFR_ExtraData(void* self) { return self; }

// @f4 0x140486a40  shared/tesforms/world/BGSEncounterZone.h:105
struct BGSEncounterZone {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t Data_pZoneOwner;
    uint64_t Data_pLocation;
    uint8_t Data_iOwnerRank;
    unsigned int QOwnerFactionRank();
};

unsigned int BGSEncounterZone::QOwnerFactionRank() {
    return Data_iOwnerRank;
}

// @f4 0x140486a50  shared/misc/BSAttachRefController.h:63
struct BSAttachRefController {
    char m_pad_0x0[0x98];
    NiAVObject* spParentNode;
    NiAVObject* QParentNode();
};

NiAVObject* BSAttachRefController::QParentNode() { return spParentNode; }

// @f4 0x140486a60  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_uint_bool_BSTScatterTableScrapAllocator[];

void* BSTScatterTableKernel_QTerminatorAddr_bool_BSTScatterTableScrapAllocator()
{
    return BSTScatterTableKernel_deadbeef_uint_bool_BSTScatterTableScrapAllocator;
}

// @f4 0x140486a70  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESObjectREFR_bool_BSTScatterTableScrapAllocator {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_TESObjectREFR_bool_BSTScatterTableScrapAllocator[];

void* BSTScatterTableKernel_QTerminatorAddr_TESObjectREFR_bool_BSTScatterTableScrapAllocator()
{
    return BSTScatterTableKernel_deadbeef_TESObjectREFR_bool_BSTScatterTableScrapAllocator;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESObjectREFR_bool_BSTScatterTableScrapAllocator

// @f4 0x140486a80  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESObjectREFR_bool_QValue_TESObjectREFR_ExtraData {
struct BSTScatterTableDefaultKVStorage_TESObjectREFR_ptr_bool {
    uint64_t Key;
    uint8_t Value;
};

void* BSTScatterTableDefaultKVStorage_TESObjectREFR_bool_QValue_TESObjectREFR_ExtraData(BSTScatterTableDefaultKVStorage_TESObjectREFR_ptr_bool* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESObjectREFR_bool_QValue_TESObjectREFR_ExtraData

// @f4 0x140486a90  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TESObjectREFR_ExtraData {
struct BSTScatterTableEntry_TESObjectREFR_ptr_bool {
    uint64_t Key;
    uint8_t Value;
};

void* BSTScatterTableEntry_QValue_TESObjectREFR_ExtraData(BSTScatterTableEntry_TESObjectREFR_ptr_bool* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESObjectREFR_ExtraData

// @f4 0x140486aa0  shared/tesforms/world/BGSEncounterZone.h:126
// Reasoned: runs the setup only while the 16-bit count at 0x44 is 0.
struct BGSEncounterZone_QZoneLevel_Object
{
    void BGSEncounterZone_GetCalcedZoneLevel();
    void BGSEncounterZone_QZoneLevel();

    uint8_t  unk00[0x44];
    volatile uint16_t GameData_sZoneLevel; // 0x44, updated by other threads
};

void BGSEncounterZone_QZoneLevel_Object::BGSEncounterZone_QZoneLevel()
{
    if (GameData_sZoneLevel == 0)
        BGSEncounterZone_GetCalcedZoneLevel();
}

// @f4 0x140486ab0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint_bool_BSTScatterTableScrapAllocator {
struct BSTScatterTableEntry_unsigned_int_bool
{
    uint32_t Key;
    void* pNext;
};

struct HashAllocator;

struct HashTable
{
    uint32_t used;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    BSTScatterTableEntry_unsigned_int_bool* chainEnd;
    HashAllocator* allocator;
    BSTScatterTableEntry_unsigned_int_bool* entries;

    void BSTScatterTableBase_Rehash_uint_bool_BSTScatterTableScrapAllocator();
};

BSTScatterTableEntry_unsigned_int_bool* ScrapHeap_Allocate(HashAllocator* allocator, size_t size, uint32_t alignment);
void ScrapHeap_Deallocate(HashAllocator* allocator, BSTScatterTableEntry_unsigned_int_bool* entries);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTScatterTableKernel_SetAt_bool_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(HashTable* table, BSTScatterTableEntry_unsigned_int_bool* entries, uint32_t hash, BSTScatterTableEntry_unsigned_int_bool* entry);

void HashTable::BSTScatterTableBase_Rehash_uint_bool_BSTScatterTableScrapAllocator()
{
    uint32_t uioldsize = capacity;
    BSTScatterTableEntry_unsigned_int_bool* poldTable = entries;
    uint32_t newCapacity = uioldsize ? uioldsize * 2 : 8;

    BSTScatterTableEntry_unsigned_int_bool* newEntries = ScrapHeap_Allocate(allocator, sizeof(BSTScatterTableEntry_unsigned_int_bool) * newCapacity, 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeHint = newCapacity;

    if (newEntries)
    {
        for (; newCapacity != 0; --newCapacity, ++newEntries)
            newEntries->pNext = 0;
    }

    if (poldTable)
    {
        BSTScatterTableEntry_unsigned_int_bool* pentry = poldTable;
        for (; uioldsize != 0; ++pentry)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_bool_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(this, entries, hash, pentry);
            }
        }
        ScrapHeap_Deallocate(allocator, poldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_bool_BSTScatterTableScrapAllocator

// @f4 0x140486b80  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableScrapAllocator {
// Element of the hashed array (0x18 bytes).
struct BSTScatterTableEntry_TESObjectREFR_ptr_bool {
    void* Key;
    void* f08;
    void* pNext;
};

// Stand-in (Q5 flagged until include/ has the class).
class BSTScatterTableBase {
public:
    uint32_t unk00;         // +0x00
    uint32_t uiSize;           // +0x04 count
    uint32_t uiFree;           // +0x08
    uint32_t uiLastFree;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* pThreadScrapHeap;              // +0x18 allocator context
    BSTScatterTableEntry_TESObjectREFR_ptr_bool* pTable;     // +0x20 data

    void BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableScrapAllocator();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData_2(BSTScatterTableBase*, BSTScatterTableEntry_TESObjectREFR_ptr_bool*, int, BSTScatterTableEntry_TESObjectREFR_ptr_bool*);
extern void ScrapHeap_Deallocate(void*, void*);

void BSTScatterTableBase::BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableScrapAllocator()
{
    uint32_t count = uiSize;
    BSTScatterTableEntry_TESObjectREFR_ptr_bool* poldTable = pTable;
    uint32_t uinewsize = count ? count * 2 : 8;
    BSTScatterTableEntry_TESObjectREFR_ptr_bool* data = (BSTScatterTableEntry_TESObjectREFR_ptr_bool*)ScrapHeap_Allocate(pThreadScrapHeap, (uint64_t)uinewsize * sizeof(BSTScatterTableEntry_TESObjectREFR_ptr_bool), 16);
    uiSize = uinewsize;
    uiFree = uinewsize;
    pTable = data;
    uiLastFree = uinewsize;
    if (data) {
        BSTScatterTableEntry_TESObjectREFR_ptr_bool* q = data;
        for (uint32_t i = uinewsize; i != 0; --i) {
            q->pNext = 0;
            ++q;
        }
    }
    if (poldTable) {
        BSTScatterTableEntry_TESObjectREFR_ptr_bool* pentry = poldTable;
        uint32_t uioldsize = count;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->pNext) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData_2(this, pTable, h, pentry);
            }
            ++pentry;
        }
        ScrapHeap_Deallocate(pThreadScrapHeap, poldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableScrapAllocator

// @f4 0x140486c70  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_ExtraAnimSounds {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_ExtraAnimSounds(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_ExtraAnimSounds(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_ExtraAnimSounds(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_ExtraAnimSounds

// @f4 0x140486cc0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_ExtraAnimSounds {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_ExtraAnimSounds(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_ExtraAnimSounds(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_ExtraAnimSounds(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_ExtraAnimSounds

// @f4 0x140486ce0  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_TESObjectREFR_RemoveHead {
struct BSSimpleList_TESObjectREFR_ptr
{
    void* m_item;
    BSSimpleList_TESObjectREFR_ptr* m_pkNext;
};

typedef void (*NodeDisposer)(BSSimpleList_TESObjectREFR_ptr* node, void* context);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSSimpleList_TESObjectREFR_RemoveAll(BSSimpleList_TESObjectREFR_ptr* head, NodeDisposer dispose, void* context);

void BSSimpleList_TESObjectREFR_RemoveHead(BSSimpleList_TESObjectREFR_ptr* head, NodeDisposer apDeallocateFn, void* apArg)
{
    BSSimpleList_TESObjectREFR_ptr* pkNext = head->m_pkNext;
    if (pkNext)
    {
        head->m_pkNext = pkNext->m_pkNext;
        head->m_item = pkNext->m_item;
        pkNext->m_pkNext = 0;
        if (apDeallocateFn)
            return apDeallocateFn(pkNext, apArg);

        BSSimpleList_TESObjectREFR_RemoveAll(pkNext, 0, 0);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkNext, false);
    }
    head->m_item = 0;
}
}   // namespace ns_BSSimpleList_TESObjectREFR_RemoveHead

// @f4 0x140486d70  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_ExtraAnimSounds {
struct BSTScatterTableBase
{
    void* header[4];
    void* pTable;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_ExtraAnimSounds(BSTScatterTableBase* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName(BSTScatterTableBase* table, const char** aKey)
{
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt_ExtraAnimSounds(table, table->pTable, hash, aKey, &inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_ExtraAnimSounds

// @f4 0x140486de0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_bool_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_bool_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!phead->next) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
    SetEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = phead->next;
        phead->next = freeEntry;
    } else {
        while (pcoll->next != phead) {
            pcoll = pcoll->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->next = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_bool_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator

// @f4 0x140486f70  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableScrapAllocator(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(hash) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), entry, sizeof(*entry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableScrapAllocator(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = phead->next;
                phead->next = freeEntry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
                pcoll->next = freeEntry;
                memcpy_s(phead, sizeof(*phead), entry, sizeof(*entry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}

// @f4 0x1404870c0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_bool {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_bool_BSTScatterTableScrapAllocator(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_bool(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_uint_bool_BSTScatterTableScrapAllocator(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_bool

// @f4 0x140487150  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESObjectREFR_bool {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableScrapAllocator(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESObjectREFR_bool(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableScrapAllocator(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESObjectREFR_bool

// @f4 0x1429ce390  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_ExtraData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_ExtraData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_ExtraData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_ExtraData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_ExtraData

// @f4 0x1429ce3c0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectREFR_ExtraData()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429ce3d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_ExtraData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_ExtraData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_ExtraData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_ExtraData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_ExtraData

// @f4 0x1429ce3e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR_ExtraData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR_ExtraData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR_ExtraData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR_ExtraData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR_ExtraData

// @f4 0x1429ce3f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_ExtraData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_ExtraData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_ExtraData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_ExtraData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_ExtraData

// @f4 0x1429ce400  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR_ExtraData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR_ExtraData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR_ExtraData);
}

// @f4 0x1429ce410  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR_ExtraData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR_ExtraData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR_ExtraData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR_ExtraData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR_ExtraData

// @f4 0x1429ce420  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_ExtraData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_ExtraData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_ExtraData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_ExtraData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_ExtraData

// @f4 0x1429ce430  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESObjectREFR_ExtraData {
extern float DEG_1_TESObjectREFR_ExtraData;
extern float DEG_15_TESObjectREFR_ExtraData;

void init_DEG_15_TESObjectREFR_ExtraData()
{
	DEG_15_TESObjectREFR_ExtraData = 15.0f * DEG_1_TESObjectREFR_ExtraData;
}
}   // namespace ns_init_DEG_15_TESObjectREFR_ExtraData

// @f4 0x1429ce450  bscore/bscoremath.h:44
extern float DEG_TO_RAD_TESObjectREFR_ExtraData;
extern float DEG_1_TESObjectREFR_ExtraData;

void init_DEG_1_TESObjectREFR_ExtraData()
{
    DEG_1_TESObjectREFR_ExtraData = DEG_TO_RAD_TESObjectREFR_ExtraData;
}

// @f4 0x1429ce470  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESObjectREFR_ExtraData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectREFR_ExtraData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESObjectREFR_ExtraData, 0);
}

// @f4 0x1429ce480  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:4169
namespace ns_init_WaterCurrentGeometryNodeName {
class BSFixedString;

extern BSFixedString WaterCurrentGeometryNodeName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_WaterCurrentGeometryNodeName();
extern int atexit_atonexit(void (*cleanup)());

void init_WaterCurrentGeometryNodeName()
{
    BSFixedString_ctor_char(&WaterCurrentGeometryNodeName, "WaterCurrentGeometryNode");
    atexit_atonexit(atexit_WaterCurrentGeometryNodeName);
}
}   // namespace ns_init_WaterCurrentGeometryNodeName

// @f4 0x1429ce4b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectREFR_ExtraData {
extern float fHk2BSScaleSC_TESObjectREFR_ExtraData;
extern float fBS2HkScaleSC_TESObjectREFR_ExtraData;

void init_bhkConvert_fBS2HkScaleSC_TESObjectREFR_ExtraData()
{
    fBS2HkScaleSC_TESObjectREFR_ExtraData = 1.0f / fHk2BSScaleSC_TESObjectREFR_ExtraData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectREFR_ExtraData

// @f4 0x1429ce4d0  bspathfinding/MovementDefines.h:247
extern float DEG_15_TESObjectREFR_ExtraData;
extern float fMaxAngleToConsiderForwardC_TESObjectREFR_ExtraData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectREFR_ExtraData()
{
    fMaxAngleToConsiderForwardC_TESObjectREFR_ExtraData = DEG_15_TESObjectREFR_ExtraData;
}

// @f4 0x1429ce4f0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectREFR_ExtraData {
extern float DEG_15_TESObjectREFR_ExtraData;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectREFR_ExtraData;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectREFR_ExtraData()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectREFR_ExtraData = DEG_15_TESObjectREFR_ExtraData;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectREFR_ExtraData

// @f4 0x1429ce510  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectREFR_ExtraData {
extern float DEG_1_TESObjectREFR_ExtraData;
extern float fSmallAngleS_TESObjectREFR_ExtraData;

void init_Movement_Constants_fSmallAngleS_TESObjectREFR_ExtraData()
{
    fSmallAngleS_TESObjectREFR_ExtraData = DEG_1_TESObjectREFR_ExtraData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectREFR_ExtraData

// @f4 0x1429ce530  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectREFR_ExtraData {
extern float DEG_1_TESObjectREFR_ExtraData;
extern float fSmallAngleSpeedS_TESObjectREFR_ExtraData;

void init_Movement_Constants_fSmallAngleSpeedS_TESObjectREFR_ExtraData()
{
    fSmallAngleSpeedS_TESObjectREFR_ExtraData = DEG_1_TESObjectREFR_ExtraData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectREFR_ExtraData

// @f4 0x1429ce610  bshavok/bhkconvert.h:61
extern "C" float fBS2HkScaleSC_TESObjectREFR_ExtraData;
extern "C" float vBS2HkScaleSC_TESObjectREFR_ExtraData;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESObjectREFR_ExtraData;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESObjectREFR_ExtraData;

// Original: dynamic initializer for 'bhkConvert::vBS2HkScaleSC'. src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESObjectREFR_ExtraData()
{
    float v = fBS2HkScaleSC_TESObjectREFR_ExtraData;
    vBS2HkScaleSC_TESObjectREFR_ExtraData = v;
    vBS2HkScaleSC_m128_f32_1_TESObjectREFR_ExtraData = v;
    vBS2HkScaleSC_m128_f32_2_TESObjectREFR_ExtraData = v;
}

// @f4 0x1429ce640  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectREFR_ExtraData {
extern "C" float fHk2BSScaleSC_TESObjectREFR_ExtraData;
extern "C" float vHk2BSScaleSC_TESObjectREFR_ExtraData;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESObjectREFR_ExtraData;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESObjectREFR_ExtraData;

// Original: dynamic initializer for 'bhkConvert::vHk2BSScaleSC'. src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESObjectREFR_ExtraData()
{
    float v = fHk2BSScaleSC_TESObjectREFR_ExtraData;
    vHk2BSScaleSC_TESObjectREFR_ExtraData = v;
    vHk2BSScaleSC_m128_f32_1_TESObjectREFR_ExtraData = v;
    vHk2BSScaleSC_m128_f32_2_TESObjectREFR_ExtraData = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectREFR_ExtraData

// @f4 0x142b6aa10
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b6aa70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_ExtraData {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_ExtraData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_ExtraData

// @f4 0x142b6aa80
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR_ExtraData()
{
}

// @f4 0x142b6aa90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_ExtraData {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_ExtraData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_ExtraData

// @f4 0x142b6aaa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR_ExtraData {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR_ExtraData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR_ExtraData

// @f4 0x142b6aab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR_ExtraData {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR_ExtraData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR_ExtraData

// @f4 0x142b6aac0
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_ExtraData()
{
}

// @f4 0x142b6aad0
namespace ns_atexit_WaterCurrentGeometryNodeName {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::WaterCurrentGeometryNodeName'

extern char WaterCurrentGeometryNodeName;
void BSFixedString_dtor(void *object);

void atexit_WaterCurrentGeometryNodeName() { BSFixedString_dtor(&WaterCurrentGeometryNodeName); }
}   // namespace ns_atexit_WaterCurrentGeometryNodeName
