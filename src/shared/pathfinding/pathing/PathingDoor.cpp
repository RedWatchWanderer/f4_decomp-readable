// Functions of shared/pathfinding/pathing/PathingDoor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <cstdint>
#include "shared/FactoryMapEntry.h"
#include "shared/FixedString.h"
#include "shared/IBSTCreator.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "NiPoint3.h"
#include "shared/HandleManager.h"
#include "BSIntrusiveRefCounted.h"
#include "fields/PathingDoor.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingDoor.h"
#include "BSPathingLocation.h"
#include "types/BSPathingCell.h"
#include "types/PathingDoor.h"
#include "shared/ScatterEntry.h"
#include "enums/BSCRC32.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingDoor.h"

// @f4 0x1407779a0  shared/pathfinding/pathing/PathingDoor.cpp:54
namespace ns_PathingDoor_dtor {

struct Member48
{
	char data[0x8];
};

struct PathingDoor
{
	void** pVtable;
	char pad08[0x10];
	BSPathingLocation ThisSideDoorLoc;
	Member48 OtherSideDoorLoc;
};
extern void* PathingDoor_vftable[];
void BSPathingLocation_dtor(void* apThis);
extern void* BSPathingDoor_vftable[];

void PathingDoor_dtor(PathingDoor* apThis)
{
	apThis->pVtable = PathingDoor_vftable;
	BSPathingLocation_dtor(&apThis->OtherSideDoorLoc);
	BSPathingLocation_dtor(&apThis->ThisSideDoorLoc);
	apThis->pVtable = BSPathingDoor_vftable;
}
}   // namespace ns_PathingDoor_dtor

// @f4 0x140777a40  shared/pathfinding/pathing/PathingDoor.cpp:70

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* result, const char* name, uint32_t seed, uint32_t hash);

uint32_t PathingDoor::GetClassType()
{
    uint32_t hash;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "PathingDoor", BSCRC32::FORCE_CASE_NONE, 0);
    return hash;
}


// @f4 0x140777a70  shared/pathfinding/pathing/PathingDoor.cpp:80
namespace ns_PathingDoor_GetType {
namespace BSCRC32 {
// src: modding community (Buffout 4 PDB)
enum ForceCaseMode {
};

// BSCRC32::GenerateCRC(uint&,char*,ForceCaseMode,uint)  src: modding community (Buffout 4 PDB)
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t& crc, const char* text, ForceCaseMode mode, uint32_t seed);
}

// A door the pathing knows about.  src: modding community (Buffout 4 PDB)
class PathingDoor {
public:
    uint32_t GetType();
};

// The type id: the CRC of the class name.  src: modding community (Buffout 4 PDB, name); body src: reasoned
uint32_t PathingDoor::GetType()
{
    uint32_t type;
    BSCRC32::BSCRC32_GenerateCRC_char_ForceCaseMode(type, "PathingDoor", static_cast<BSCRC32::ForceCaseMode>(::BSCRC32::FORCE_CASE_NONE), 0);
    return type;
}
}   // namespace ns_PathingDoor_GetType

// @f4 0x140777aa0  shared/pathfinding/pathing/PathingDoor.cpp:88
// An object with a 32-bit field at 0x10; the words below it are not read here.
struct Word10Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t DoorID;   // 0x10
};

// Reads the object's 32-bit field at 0x10.
uint32_t PathingDoor_GetNumericID(Word10Holder* target)
{
    return target->DoorID;
}

// @f4 0x140777ab0  shared/pathfinding/pathing/PathingDoor.cpp:99
namespace ns_PathingDoor_Write {
// src: reasoned (a save stream with a 32-bit writer in slot 11)
class BSPathingStreamWrite
{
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
    virtual bool DoWriteNumericID(uint32_t value); // slot 11
};

// src: RTTI
class PathingDoor
{
public:
    virtual void Unk00();
    virtual void GetType();
    virtual void GetNumericID();
    virtual void Save(BSPathingStreamWrite* stream); // slot 3

    uint64_t unk08;
    uint32_t DoorID; // 0x10
};

// Virtual slot 3: writes the door id.
void PathingDoor::Save(BSPathingStreamWrite* arStream)
{
    arStream->DoWriteNumericID(DoorID);
}
}   // namespace ns_PathingDoor_Write

// @f4 0x140777ad0  shared/pathfinding/pathing/PathingDoor.cpp:107
namespace ns_PathingDoor_Read {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct PathingDoor
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x3];
    uint32_t hDoor;
    uint8_t unknown018[0x2a];
    uint8_t ThisSideDoorLoc_uiFlags;
    uint8_t unknown043[0x2f];
    uint8_t OtherSideDoorLoc_uiFlags;
};

struct BSPathingStreamRead
{
    virtual void unknown000() {}
    virtual void unknown008() {}
    virtual void unknown010() {}
    virtual void unknown018() {}
    virtual void unknown020() {}
    virtual void unknown028() {}
    virtual void unknown030() {}
    virtual void unknown038() {}
    virtual void unknown040() {}
    virtual void unknown048() {}
    virtual void unknown050() {}
    virtual void unknown058() {}
    virtual bool DoReadNumericID(uint8_t* data) {}
};

void PathingDoor_Read(PathingDoor* object, BSPathingStreamRead& arStream)
{
    arStream.DoReadNumericID(&object->unknown010);
    object->ThisSideDoorLoc_uiFlags |= 2;
    object->OtherSideDoorLoc_uiFlags |= 2;
    object->hDoor = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_PathingDoor_Read

// @f4 0x140777b10  shared/pathfinding/pathing/PathingDoor.cpp:120
struct PathingDoor_FixupNumericID_Data;

class PathingDoor_FixupNumericID_Visitor
{
public:
    virtual void Unk00();
    virtual void FixupNumericID(PathingDoor_FixupNumericID_Data* data); // 0x08
};

// Reasoned: hands this object's data (at 0x10) to a visitor.
struct PathingDoor_FixupNumericID_Owner
{
    void PathingDoor_FixupNumericID(PathingDoor_FixupNumericID_Visitor* arVisitor);

    uint8_t unk00[0x10];
    uint8_t data[8]; // 0x10
};

void PathingDoor_FixupNumericID_Owner::PathingDoor_FixupNumericID(PathingDoor_FixupNumericID_Visitor* arVisitor)
{
    arVisitor->FixupNumericID(reinterpret_cast<PathingDoor_FixupNumericID_Data*>(data));
}

// @f4 0x140778020  shared/pathfinding/pathing/PathingDoor.cpp:228
namespace ns_PathingDoor_GetOtherSideDoorLoc {
class TESObjectCELL;
class TESWorldSpace;
class TESObjectREFR;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
  static BSPointerHandle<T> CreateHandle(T *apObject) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};


class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* SourceFiles;
  unsigned int iFormFlags;
  unsigned int iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
  TESObjectREFR *AsReference() { return cFormType == 0x40 ? reinterpret_cast<TESObjectREFR *>(this) : 0; }
};
class TESObjectREFR;
class DoorTeleportData {
public:
  char pad00[8];
  BSPointerHandle<TESObjectREFR> hLinkedDoor;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
extern DoorTeleportData *TESObjectREFR_GetTeleport(const TESObjectREFR *self) throw();
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(const TESObjectREFR *self) throw();
extern const NiPoint3 &TESObjectREFR_GetLinkedDoorTeleportPosition(TESObjectREFR *self) throw();


class BSPathingLocation {
public:
  float Location[3];
  const BSNavmeshInfo* pNavMesh;
  const void *pNavMeshes;
  BSPathingCell* spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  ~BSPathingLocation() throw();
  BSPathingLocation &operator=(const BSPathingLocation &arLoc) throw();
  bool IsUnused() const { return (uiFlags & 2) > 0; }
};
class Pathing {
public:
  TESForm *GetFormByNumericID(unsigned int aiFormID) const throw();
  BSPathingLocation MakePathingLocation(const NiPoint3 &arLocation, TESObjectCELL *apCell, TESWorldSpace *apWorldSpace) throw();
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
static inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR *apObject) {
  if (apObject && !(apObject->uiRefCount & 0x3ff))
    return BSPointerHandle<TESObjectREFR>();
  return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apObject);
}

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingDoor();
  virtual bool GetOtherSideDoorLoc(BSPathingLocation &arRetLocation) const = 0;
};
class PathingDoor : public BSPathingDoor {
public:
  unsigned int DoorID;
  BSPointerHandle<TESObjectREFR> hDoor;
  BSPathingLocation ThisSideDoorLoc;
  BSPathingLocation OtherSideDoorLoc;
  virtual bool GetOtherSideDoorLoc(BSPathingLocation &arRetLocation) const;
};

// src: PC_PDB_2019 0x140778020
bool PathingDoor::GetOtherSideDoorLoc(BSPathingLocation &arRetLocation) const {
  bool bret = !OtherSideDoorLoc.IsUnused();
  if (!bret) {
    PathingDoor *self = const_cast<PathingDoor *>(this);
    if (hDoor.uiHandle == BSUntypedPointerHandle_21_5_hNull) {
      TESForm *pform = BSTSingletonSDMBase_pinstanceS_Pathing->GetFormByNumericID(DoorID);
      self->hDoor = GetHandle(pform ? pform->AsReference() : 0);
    }
    BSPointerHandleSmartPointer<TESObjectREFR> spdoor(hDoor);
    if (spdoor) {
      DoorTeleportData *pteleportData = TESObjectREFR_GetTeleport(spdoor);
      BSPointerHandleSmartPointer<TESObjectREFR> spotherDoor(pteleportData ? pteleportData->hLinkedDoor : BSPointerHandle<TESObjectREFR>());
      if (spotherDoor) {
        TESObjectCELL *pcell = spotherDoor->parentCell;
        Pathing *ppathing = BSTSingletonSDMBase_pinstanceS_Pathing;
        self->OtherSideDoorLoc = ppathing->MakePathingLocation(TESObjectREFR_GetLinkedDoorTeleportPosition(spotherDoor), pcell, TESObjectREFR_GetWorldSpace(spotherDoor));
        bret = true;
      }
    }
  }
  arRetLocation = OtherSideDoorLoc;
  return bret;
}
}   // namespace ns_PathingDoor_GetOtherSideDoorLoc

// @f4 0x140778220  shared/pathfinding/pathing/PathingDoor.cpp:261
namespace ns_PathingDoor_GetThisSideHeading {
// The handle-counted part of a reference.  src: modding community (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    union {
        volatile long refCount;
        uint32_t refBits;
    };
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t unk08[0x12];
    uint8_t cFormType;
    uint8_t unk1b[5];
    BSHandleRefObject handleRef;
};

struct RefHolder {
    RefHolder() : object(0) {}
    ~RefHolder() {
        TESObjectREFR* held = object;
        if (held) {
            held->handleRef.DecRef();
        }
    }

    TESObjectREFR* object;
};

struct FormMap;
extern FormMap* BSTSingletonSDMBase_pinstanceS_Pathing;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
TESObjectREFR* Pathing_GetFormByNumericID(FormMap* map, uint32_t formID);
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* handle, TESObjectREFR* reference);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, TESObjectREFR** result);

struct RefData {
    uint64_t unk00;
    uint32_t value;
};
RefData* TESObjectREFR_GetLinkedDoorTeleportRotation(TESObjectREFR* reference);

struct PathingDoor {
    bool PathingDoor_GetThisSideHeading(uint32_t* value);

    uint8_t unk00[0x10];
    uint32_t DoorID;
    uint32_t hDoor;
};

// Resolves the cached handle once, then reads the referenced object's value.
bool PathingDoor::PathingDoor_GetThisSideHeading(uint32_t* arfOutHeading) {
    if (hDoor == BSUntypedPointerHandle_21_5_hNull) {
        TESObjectREFR* form = Pathing_GetFormByNumericID(BSTSingletonSDMBase_pinstanceS_Pathing, DoorID);
        TESObjectREFR* reference = 0;
        if (form) {
            reference = form->cFormType == 0x40 ? form : 0;
        }
        uint32_t created;
        if (reference && (reference->handleRef.refBits & 0x3ff) == 0) {
            created = BSUntypedPointerHandle_21_5_hNull;
        } else {
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&created, reference);
        }
        hDoor = created;
    }
    uint32_t current = hDoor;
    TESObjectREFR* spdoor = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&current, &spdoor);
    TESObjectREFR* reference = spdoor;
    if (reference) {
        *arfOutHeading = TESObjectREFR_GetLinkedDoorTeleportRotation(reference)->value;
        reference->handleRef.DecRef();
        return true;
    }
    return false;
}
}   // namespace ns_PathingDoor_GetThisSideHeading

// @f4 0x140778300  shared/pathfinding/pathing/PathingDoor.cpp:281
namespace ns_PathingDoor_GetOtherSideHeading {
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern void* BSTSingletonSDMBase_pinstanceS_Pathing;

struct TESForm
{
    unsigned char pad00[0x1a];
    unsigned char cFormType;
    unsigned char pad1b[0x0d];
    unsigned int flags28;
};

struct TESObjectREFR;
struct BSPointerHandleSmartPointer
{
    TESObjectREFR* m_pObject;
};

struct BSHandleRefObject
{
    void* vtable;
    long m_uiRefCount;
};

struct TESObjectREFR
{
    unsigned char pad00[0x20];
    BSHandleRefObject handleRef;
};

struct DoorTeleportData
{
    unsigned char pad00[8];
    unsigned int nextDoor;
};

TESForm* Pathing_GetFormByNumericID(void* manager, unsigned int formId);
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(unsigned int* handle, TESObjectREFR* object);
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned int* handle, BSPointerHandleSmartPointer& out);
DoorTeleportData* TESObjectREFR_GetTeleport(TESObjectREFR* object);
DoorTeleportData* TESObjectREFR_GetLinkedDoorTeleportRotation(TESObjectREFR* object);


class PathingDoor : public BSPathingDoor
{
public:
    unsigned int DoorID;
    unsigned int hDoor;
    unsigned char pad18[0x60];
};

// PathingDoor_GetOtherSideHeading: PathingDoor::GetOtherSideHeading  // src: PC_PDB_2019 0x140778300
bool PathingDoor_GetOtherSideHeading(PathingDoor* self, float& arfOutHeading)
{
    bool found = false;
    unsigned int nullBits;
    const long decrement = -1;
    TESObjectREFR* object = nullptr;

    if (self->hDoor == BSUntypedPointerHandle_21_5_hNull)
    {
        TESForm* form = Pathing_GetFormByNumericID(BSTSingletonSDMBase_pinstanceS_Pathing, self->DoorID);
        TESObjectREFR* candidate = object;
        if (form != nullptr)
            candidate = form->cFormType == 0x40 ? reinterpret_cast<TESObjectREFR*>(form) : nullptr;

        unsigned int bits;
        if (candidate != nullptr && (candidate->handleRef.m_uiRefCount & 0x3ff) == 0)
        {
            bits = BSUntypedPointerHandle_21_5_hNull;
        }
        else
        {
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&bits, candidate);
        }
        self->hDoor = bits;
    }

    unsigned int handleBits = self->hDoor;
    BSPointerHandleSmartPointer spdoor;
    spdoor.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handleBits, spdoor);
    TESObjectREFR* door = spdoor.m_pObject;
    if (door != nullptr)
    {
        DoorTeleportData* pteleportData = TESObjectREFR_GetTeleport(door);
        unsigned int* nextBits;
        unsigned int nextHandle;
        if (pteleportData != nullptr)
        {
            nextHandle = pteleportData->nextDoor;
            nextBits = &nextHandle;
        }
        else
        {
            nullBits = BSUntypedPointerHandle_21_5_hNull;
            nextBits = &nullBits;
        }
        unsigned int otherBits = *nextBits;

        BSPointerHandleSmartPointer spotherDoor;
        spotherDoor.m_pObject = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&otherBits, spotherDoor);
        TESObjectREFR* otherDoor = spotherDoor.m_pObject;
        if (otherDoor != nullptr)
        {
            arfOutHeading = *reinterpret_cast<float*>(&TESObjectREFR_GetLinkedDoorTeleportRotation(otherDoor)->pad00[8]);
            found = true;

            BSHandleRefObject* otherRef = &otherDoor->handleRef;
            long oldCount = _InterlockedDecrement(&otherRef->m_uiRefCount);
            if ((oldCount & 0x3ff) == 0)
            {
                void** vtable = reinterpret_cast<void**>(otherRef->vtable);
                reinterpret_cast<void (*)(BSHandleRefObject*)>(vtable[1])(otherRef);
            }
        }

        BSHandleRefObject* doorRef = &door->handleRef;
        long oldCount = _InterlockedDecrement(&doorRef->m_uiRefCount);
        if ((oldCount & 0x3ff) == 0)
        {
            void** vtable = reinterpret_cast<void**>(doorRef->vtable);
            reinterpret_cast<void (*)(BSHandleRefObject*)>(vtable[1])(doorRef);
        }
    }

    return found;
}
}   // namespace ns_PathingDoor_GetOtherSideHeading

// @f4 0x140778460  shared/pathfinding/pathing/PathingDoor.cpp:187
namespace ns_PathingDoor_GetApproachDistance {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct NiRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;              // 0x08
};

struct BaseForm
{
    char pad00[0x130];
    uint32_t flags;
};

class TESObjectREFR
{
public:
    virtual void Unknown00();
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
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual const char* GetName();    // 0x1d0

    char pad08[0x20 - 0x8];
    NiRefObject handleRefObject;   // 0x20
    char pad30[0xe0 - 0x30];
    BaseForm* data_pObjectReference;     // 0xe0
};

struct BSPointerHandleSmartPointer
{
    TESObjectREFR* m_pObject;
};

class TESForm
{
public:
    char pad00[0x1a];
    uint8_t type;                     // 0x1a
    char pad1b[0x28 - 0x1b];
    uint32_t refCount;                // 0x28
};


class PathingDoor
{
public:
    virtual void v0();
    virtual void GetType();
    virtual void GetNumericID();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsOpen();
    virtual void IsClosed();
    virtual void IsOpening();
    virtual void IsClosing();
    virtual void GetThisSideDoorLoc();
    virtual void GetOtherSideDoorLoc();
    virtual void GetThisSideHeading();
    virtual void GetOtherSideHeading();
    virtual float GetApproachDistance() const;

    char padBase[8];
    uint32_t DoorID;
    uint32_t hDoor;
};

class Pathing
{
public:
    TESForm* GetFormByNumericID(uint32_t id) const throw();
};
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern float fDistanceFadeActorAutoLoadDoor_uValue_str;
bool ResolveHandle(const uint32_t* handle, BSPointerHandleSmartPointer& out);
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* out, TESForm* ref) throw();

// src: PC_PDB_2019 0x140778460
float PathingDoor::GetApproachDistance() const
{
    PathingDoor* self = const_cast<PathingDoor*>(this);
    float result = 0.0f;
    if (hDoor == BSUntypedPointerHandle_21_5_hNull)
    {
        TESForm* form = BSTSingletonSDMBase_pinstanceS_Pathing->GetFormByNumericID(DoorID);
        TESForm* ref = 0;
        if (form)
            ref = form->type == 0x40 ? form : 0;
        uint32_t newHandle;
        if (ref && (ref->refCount & 0x3ff) == 0)
            newHandle = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&newHandle, ref);
        self->hDoor = newHandle;
    }
    uint32_t h = hDoor;
    BSPointerHandleSmartPointer spdoor;
    spdoor.m_pObject = 0;
    ResolveHandle(&h, spdoor);
    TESObjectREFR* refr = spdoor.m_pObject;
    if (refr)
    {
        BaseForm* pdoor = refr->data_pObjectReference;
        if (pdoor && (pdoor->flags & 2))
            result = fDistanceFadeActorAutoLoadDoor_uValue_str;
        NiRefObject* o = &refr->handleRefObject;
        if (((_InterlockedExchangeAdd(&o->m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            o->DeleteThis();
    }
    return result;
}
}   // namespace ns_PathingDoor_GetApproachDistance

// @f4 0x140778540  shared/pathfinding/pathing/PathingDoor.cpp:308
namespace ns_PathingDoor_GetAdditionalPathingCost {
struct TESForm
{
    char pad0[0x1A];
    unsigned char cFormType; // +0x1A
};

struct NiRefObject {
    virtual void Unk_00();
    virtual void DeleteThis();
};
typedef int (*Callback)(__int64, __int64, int);

extern float fExpensiveDoorCost_uValue_str;
extern int BSUntypedPointerHandle_21_5_hNull;
extern __int64 BSTSingletonSDMBase_pinstanceS_Pathing;
extern __int64 ExpensivePathingDoorDO_SC_pForm;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(__int64, __int64);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(__int64, __int64);
__int64 Pathing_GetFormByNumericID(__int64, int);

float PathingDoor_GetAdditionalPathingCost(__int64 obj)
{
    unsigned int value;
    float result;
    __int64 ptr;
    __int64 ptr2;
    unsigned int value2;
    int value3;
    unsigned int value4;
    __int64 value5;
    __int64 value6;
    int value7;
    __int64 spdoor;
    __int64 ptr4;
    __int64 ptr5;
    __int64 ptr6;
    value = BSUntypedPointerHandle_21_5_hNull;
    result = (float)0;
    if (*(int *)&((fields::PathingDoor *)obj)->hDoor_iBits == (int)value) {
        ptr = Pathing_GetFormByNumericID(BSTSingletonSDMBase_pinstanceS_Pathing, (unsigned int)*(int *)&((fields::PathingDoor *)obj)->DoorID);
        ptr2 = 0;
        if (ptr != 0) {
            ptr2 = ((TESForm*)ptr)->cFormType == 64 ? ptr : ptr2;
            if (ptr2 != 0) {
                if ((*(int*)(ptr2 + 0x28) & 1023) == 0) {
                    value2 = BSUntypedPointerHandle_21_5_hNull;
                    value3 = value2;
                    goto done;
                }
            }
        }
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle((__int64)&value3, ptr2);
        value2 = value3;
        done:
        *(int *)&((fields::PathingDoor *)obj)->hDoor_iBits = value2;
    }
    value4 = *(int *)&((fields::PathingDoor *)obj)->hDoor_iBits;
    value5 = (__int64)&spdoor;
    value6 = (__int64)&value7;
    value7 = value4;
    spdoor = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(value6, value5);
    ptr4 = spdoor;
    if (ptr4 != 0) {
        ptr5 = ExpensivePathingDoorDO_SC_pForm;
        if (ptr5 != 0) {
            if (((TESForm*)ptr5)->cFormType == 4) goto done2;
        }
        ptr5 = 0;
        done2:
        if ((unsigned char)((Callback)*(__int64*)((char*)*(__int64*)(ptr4 + 0x50) + 8))(ptr4 + 80, ptr5, 0) != 0) {
            result = fExpensiveDoorCost_uValue_str;
        }
        ptr6 = ptr4 + 32;
        if (((unsigned int)(int)_InterlockedDecrement((long*)(ptr6 + 8)) & 1023) == 0) {
            *(__int64*)ptr6;
            ((NiRefObject*)ptr6)->DeleteThis();
        }
    }
    return result;
}
}   // namespace ns_PathingDoor_GetAdditionalPathingCost

// @f4 0x140778810  shared/pathfinding/pathing/PathingDoor.cpp:351
namespace ns_PathingDoor_IsEqual {
// Stand-in declarations for the pathing door hierarchy (shared headers do not carry them yet).

namespace BSCRC32
{
	enum ForceCaseMode
	{
		kForceCaseNone = 0,
		kForceUpperCase = 1,
		kForceLowerCase = 2
	};

	unsigned int GenerateCRC(unsigned int& aeCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Release(T* apObject)
	{
		if (apObject && _InterlockedDecrement(&apObject->refCount) == 0)
			delete apObject;
	}
};

template <class T, class R>
class BSTSmartPointer
{
public:
	~BSTSmartPointer() { R::Release(pPtr); }
	T* operator->() const { return pPtr; }
	operator T*() const { return pPtr; }

	T* pPtr;
};

class BSPathingDoor
{
public:
	virtual ~BSPathingDoor();
	virtual unsigned int GetType() const;

	// Type CRC of a pathing door class: the CRC of its class name.
	static unsigned int GetTypeCRC()
	{
		unsigned int uiType;
		BSCRC32::GenerateCRC(uiType, "PathingDoor", BSCRC32::kForceCaseNone, 0);
		return uiType;
	}

	volatile long refCount;
	unsigned int  unk0C;
	unsigned int  DoorID;
};

class PathingDoor : public BSPathingDoor
{
public:
	virtual bool IsEqual(const BSTSmartPointer<const BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& aspOtherDoor) const;
};

// src: PC_PDB_2019 0x140778810
bool PathingDoor::IsEqual(const BSTSmartPointer<const BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& aspOtherDoor) const
{
	const BSPathingDoor* pOtherDoor = aspOtherDoor;
	if (!pOtherDoor || pOtherDoor->GetType() != GetTypeCRC())
		return false;

	if (DoorID == aspOtherDoor->DoorID)
		return true;
	return false;
}
}   // namespace ns_PathingDoor_IsEqual

// @f4 0x1407789b0  shared/pathfinding/pathing/PathingDoor.cpp:378
namespace ns_PathingDoor_QDoor {
// src: PC_PDB_2019 0x1407789b0

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    uint32_t QRefCount() const { return m_uiRefCount & 0x3ff; }
    long m_uiRefCount;
};

class TESForm {
public:
    virtual ~TESForm();
    uint8_t unk08[0x1a - 0x08];
    uint8_t cFormType;
    uint8_t unk1b[0x20 - 0x1b];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

extern BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    void Reset() { this->iHandle = BSUntypedPointerHandle_21_5_hNull.iHandle; }
    bool operator==(const BSUntypedPointerHandle<21, 5>& arOther) const { return this->iHandle == arOther.iHandle; }
};


template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    // A handle to the object, or the null handle when nothing references it yet.
    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && apObject->QRefCount() == 0) {
            BSPointerHandle<T> hNull;
            hNull.Reset();
            return hNull;
        }
        return CreateHandle(apObject);
    }
};

class Pathing {
public:
    TESForm* GetFormByNumericID(unsigned int auiID) const;
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;


class PathingDoor : public BSPathingDoor {
public:
    BSPointerHandle<TESObjectREFR> QDoor() const;

    unsigned int DoorID;
    mutable BSPointerHandle<TESObjectREFR> hDoor;
};

// The door reference, looked up from its form id the first time it is asked for.
BSPointerHandle<TESObjectREFR> PathingDoor::QDoor() const
{
    if (hDoor == BSUntypedPointerHandle_21_5_hNull) {
        TESForm* pform = BSTSingletonSDMBase_pinstanceS_Pathing->GetFormByNumericID(DoorID);
        TESObjectREFR* pdoor = 0;
        if (pform)
            pdoor = pform->cFormType == 0x40 ? static_cast<TESObjectREFR*>(pform) : 0;
        hDoor = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(pdoor);
    }
    return hDoor;
}
}   // namespace ns_PathingDoor_QDoor

// @f4 0x140778a40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PathingDoor_lambda_2fe95135_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PathingDoor_lambda_2fe95135_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_PathingDoor_lambda_2fe95135_operator_call

// @f4 0x140778ac0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PathingDoor_lambda_e5f6539b_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PathingDoor_lambda_e5f6539b_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_PathingDoor_lambda_e5f6539b_operator_call

// @f4 0x140778b70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathingDoor_lambda_37b7f8fb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PathingDoor_lambda_37b7f8fb_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PathingDoor_lambda_37b7f8fb_operator_call

// @f4 0x140778bc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathingDoor_lambda_37b7f8fb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PathingDoor_lambda_37b7f8fb_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PathingDoor_lambda_37b7f8fb_helper_func_cdecl

// @f4 0x140778c40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathingDoor_lambda_781539b9_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PathingDoor_lambda_781539b9_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PathingDoor_lambda_781539b9_operator_call

// @f4 0x140778c60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathingDoor_lambda_781539b9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool PathingDoor_lambda_781539b9_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PathingDoor_lambda_781539b9_helper_func_cdecl

// @f4 0x140778c90  bssystem/BSTSmartPointer.h:224
struct RefCounted
{
	virtual ~RefCounted();
	long uiRefCount;
};

RefCounted** BSTSmartPointer_operator_assign_PathingDoor(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* ptmp = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->uiRefCount);
	*apThis = pNew;
	if (ptmp && !_InterlockedDecrement(&ptmp->uiRefCount))
		delete ptmp;
	return apThis;
}

// @f4 0x140778cd0  bscore/BSTScatterTable.h:962
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable_BSPathingDoor(layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingDoor* self, VisitFn fn, bool resetCount)
{
    layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingDoor* base = self;
    uint8_t* entries = reinterpret_cast<uint8_t*>(base->pTable);
    if (entries != nullptr) {
        uint32_t cap = base->uiSize;
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            base->uiSize = 0;
            base->pTable = nullptr;
        }
    } else {
        base->uiSize = 0;
    }
    uint32_t cap = base->uiSize;
    base->uiFree = cap;
    base->uiLastFree = cap;
}

// @f4 0x140778d60  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_PathingDoor {
struct BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* pTerminator;
};

extern BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* BSTScatterTableKernel_GetNewEntry_BSPathingDoor(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* entry, BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* next, const uint32_t* key, const uintptr_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* start, const uint32_t* key)
{
    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_PathingDoor(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPathingDoor(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(freeEntry, phead->pNext, aKey, aValue);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
                        pcoll->pNext = freeEntry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_PathingDoor

// @f4 0x140778ed0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingDoor {
// BSTScatterTableBase for pathing-door creators  // src: PDB 1.10.155
struct BSTScatterTableBase
{
    char reserved[0x618];
    void* pTable; // src: PDB 1.10.155
};

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC_2(unsigned int* apCrc, unsigned int aKey, unsigned int aSeed);

// BSTScatterTableKernel::SetAt  // src: PDB 1.10.155
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_PathingDoor(void* apTableOwner, void* apTable, unsigned int aHash,
                   unsigned int* apKey, const void* apValue, void* apPreviousValue);

// BSTScatterTableBase::Rehash  // src: PDB 1.10.155
void BSTScatterTableBase_Rehash_BSPathingDoor(void* apTableOwner);

// BSTScatterTableBase::SetAtImpl<...>  // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingDoor(BSTScatterTableBase* this_, unsigned int* aKey,
                   const void* aValue, void* arPreviousValue)
{
    unsigned int crc;
    BSCRC32_GenerateCRC_2(&crc, *aKey, 0);
    unsigned int hash = crc;
    bool bresult;
    for (bresult = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_PathingDoor(this_, this_->pTable, hash, aKey, aValue, arPreviousValue);
         !bresult;
         bresult = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_PathingDoor(this_, this_->pTable, hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_BSPathingDoor(this_);
    }
    return bresult;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingDoor

// @f4 0x140778f70  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_PathingDoor {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_PathingDoor[];
extern const void* const AutoRegisterCreator_vftable_PathingDoor[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingDoor();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingDoor_2(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_PathingDoor(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_PathingDoor(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_PathingDoor;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingDoor_2(BSTSingletonImplicit_QInstance_BSPathingDoor()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_PathingDoor;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingDoor

// @f4 0x140778fc0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_PathingDoor {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingDoor_2(uint32_t& key, IBSTCreator<BSPathingDoor>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingDoor();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingDoor, BSPathingDoor >, BSTSmartPointerPathingFactoryManager<BSPathingDoor, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingDoor>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingDoor()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingDoor_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingDoor

// @f4 0x140779200  bscore/BSTScatterTable.h:1024
void BSTScatterTableKernel_NoOpFunctor_BSPathingDoor(char* entry, void** value);

// Destroys every occupied entry and resets the hash map to empty.
void BSTScatterTableBase_dtor_BSPathingDoor(layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingDoor* map)
{
    char* entry = reinterpret_cast<char*>(map->pTable);
    if (entry)
    {
        unsigned int count = map->uiSize;
        while (count)
        {
            --count;
            if (*(void**)(entry + 0x10))
            {
                BSTScatterTableKernel_NoOpFunctor_BSPathingDoor(entry, (void**)(entry + 8));
                *(void**)(entry + 0x10) = 0;
            }
            entry += 0x18;
        }
        map->uiSize = 0;
        map->uiFree = 0;
        map->pTable = nullptr;
        map->uiLastFree = 0;
    }
    else
    {
        map->uiSize = 0;
        map->uiFree = 0;
        map->uiLastFree = 0;
    }
}

// @f4 0x140779350
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingDoor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingDoor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_PathingDoor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingDoor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingDoor

// @f4 0x1407793a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingDoor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingDoor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingDoor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingDoor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingDoor

// @f4 0x1407793f0
namespace ns_BSTDerivedCreator_PathingDoor_BSPathingDoor_scalar_deleting_dtor {
// Forward declarations for MemoryManager globals and functions
extern void *IBSTCreator_BSPathingDoor_vftable;
extern void *MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(void *param1, unsigned int *param2);
extern void MemoryManager_Deallocate(void *param1, void *param2, int param3);

struct BSTDerivedCreator_PathingDoor {
    void *vtable;
};

// scalar deleting destructor // src: PDB 1.10.155
BSTDerivedCreator_PathingDoor *BSTDerivedCreator_PathingDoor_BSPathingDoor_scalar_deleting_dtor(BSTDerivedCreator_PathingDoor *thisPtr, char shouldDelete) {
    thisPtr->vtable = &IBSTCreator_BSPathingDoor_vftable;
    if (shouldDelete & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace ns_BSTDerivedCreator_PathingDoor_BSPathingDoor_scalar_deleting_dtor

// @f4 0x140779440
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPathingDoor {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSPathingDoor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPathingDoor

// @f4 0x140779490
namespace ns_IBSTCreator_BSPathingDoor_scalar_deleting_dtor {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (IBSTCreator<BSPathingDoor> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BSPathingDoor>* IBSTCreator_BSPathingDoor_ScalarDeletingDestructor(IBSTCreator<BSPathingDoor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingDoor>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_BSPathingDoor_scalar_deleting_dtor

// @f4 0x1407794e0
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSPathingDoor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSPathingDoor_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSPathingDoor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

// @f4 0x140779530
namespace ns_PathingDoor_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct BSPathingLocation
{
	~BSPathingLocation() throw();
	char data[0x10];
};

class BSPathingDoor
{
public:
	virtual ~BSPathingDoor() throw() {}
	char pad08[0x10];
};

// src: RTTI (class name)
class PathingDoor : public BSPathingDoor
{
public:
	virtual ~PathingDoor() throw() {}

	static void operator delete(void* memory)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
	}

	void* PathingDoor_scalar_deleting_dtor(uint32_t flags);

	BSPathingLocation first;     // 0x18
	char pad28[0x20];
	BSPathingLocation second;    // 0x48
};

void* PathingDoor::PathingDoor_scalar_deleting_dtor(uint32_t flags)
{
	this->PathingDoor::~PathingDoor();
	if (flags & 1)
		operator delete(this);
	return this;
}
}   // namespace ns_PathingDoor_scalar_deleting_dtor

// @f4 0x140779680  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingDoor_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_PathingDoor_BSPathingDoor_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingDoor_DESTRUCTOR_DECLARED
#define BSPathingDoor_DESTRUCTOR_DECLARED
class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
};
#endif

void BSTDerivedCreator_PathingDoor_BSPathingDoor_Destroy(void*, BSPathingDoor* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_PathingDoor_BSPathingDoor_Destroy
#pragma pop_macro("BSPathingDoor_DESTRUCTOR_DECLARED")

// @f4 0x1407796a0  bscore/BSTScatterTable.h:211
void BSTScatterTableKernel_DestructEntry_BSPathingDoor(void* apEntry)
{
    *(void**)((char*)apEntry + 0x10) = nullptr;
}

// @f4 0x1407796b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSPathingDoor {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr {
    uint64_t key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* pTerminator;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* BSTScatterTableKernel_GetNewEntry_BSPathingDoor(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* apTable)
{
    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* presult = NULL;
    const uint32_t freeCount = table->uiFree;
    if (freeCount) {
        const uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor__ptr* pentry = &apTable[table->uiLastFree];
            if (!pentry->pNext) {
                presult = pentry;
            }
        } while (!presult);
        table->uiFree = freeCount - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSPathingDoor

// @f4 0x140779770  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPathingDoor {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSPathingDoor()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPathingDoor

// @f4 0x140779780  bscore/bstsingleton.h:412
// src: PC_PDB_2019 0x140779780
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingDoor>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_BSPathingDoor;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_BSPathingDoor), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingDoor>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_BSPathingDoor;
extern uint32_t BSTSingletonImplicit_local_static_guard_BSPathingDoor;
extern FactoryInstance BSTSingletonImplicit_instance_BSPathingDoor;
void atexit_BSTSingletonImplicit_instance_BSPathingDoor();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int witness = BSTSingletonImplicit_initBarrier_BSPathingDoor;
    if (witness != 2)
    {
        witness = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_BSPathingDoor, 1, 0);
        if (witness == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                witness = BSTSingletonImplicit_initBarrier_BSPathingDoor;
            } while (witness == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_BSPathingDoor & 1))
    {
        BSTSingletonImplicit_local_static_guard_BSPathingDoor |= 1;
        new (&BSTSingletonImplicit_instance_BSPathingDoor) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_BSPathingDoor);
    }

    if (witness == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_BSPathingDoor = 2;
    }
    return BSTSingletonImplicit_instance_BSPathingDoor;
}

// @f4 0x1407798b0  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_BSPathingDoor {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_BSPathingDoor(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingDoor_2(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_BSPathingDoor(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingDoor_2(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_BSPathingDoor

// @f4 0x1407798d0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSPathingDoor {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_PathingDoor_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_BSPathingDoor(layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingDoor* self)
{
    layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingDoor* base = self;
    uint32_t oldCap = base->uiSize;
    uint8_t* oldEntries = reinterpret_cast<uint8_t*>(base->pTable);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = reinterpret_cast<uint8_t*>(base) + 0x18;
    base->uiSize = newCap;
    base->uiFree = newCap;
    base->pTable = reinterpret_cast<layout::BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingDoor*>(newEntries);
    base->uiLastFree = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t uioldsize = oldCap;
        do {
            --uioldsize;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_PathingDoor_2(self, base->pTable, hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (uioldsize != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSPathingDoor

// @f4 0x140779990  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_PathingDoor_2 {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPathingDoor(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_PathingDoor_2(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSPathingDoor(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_PathingDoor_2

// @f4 0x140779ae0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_PathingDoor(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash_BSPathingDoor(layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingDoor* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingDoor_2(layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingDoor* a_map, const uint32_t* a_key, void* a_value)
{
	uint32_t hashOut;
	BSCRC32_GenerateCRC_2(&hashOut, *a_key, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_PathingDoor(reinterpret_cast<char*>(a_map), a_map->pTable, hash, a_key, a_value, &inserted)) {
		BSTScatterTableBase_Rehash_BSPathingDoor(a_map);
	}
}

// @f4 0x142a65630  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PathingDoor[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PathingDoor()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PathingDoor, 0);
}

// @f4 0x142a65640  shared/pathfinding/pathing/PathingDoor.cpp:39
namespace ns_init_ExpensivePathingDoorDO_SC {
extern unsigned char ExpensivePathingDoorDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ExpensivePathingDoorDO_SC();

void init_ExpensivePathingDoorDO_SC()
{
    BGSDefaultObject_ctor(ExpensivePathingDoorDO_SC, "ExpensivePathingDoor_DO", 4, "Keyword that marks a door as expensive to path through");
    atexit_atonexit(atexit_ExpensivePathingDoorDO_SC);
}
}   // namespace ns_init_ExpensivePathingDoorDO_SC

// @f4 0x142a656f0  shared/pathfinding/pathing/PathingDoor.cpp:33
namespace ns_init_registerPathingDoor {
struct Object;
struct BSTScatterTableBase;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct BSTScatterTableBase
{
    uint8_t pad0[0x618];
    void* pTable; // +0x618
};

extern unsigned char AutoRegisterFactory_vftable_PathingDoor[];
extern unsigned char AutoRegisterCreator_vftable_PathingDoor[];
extern void* registerPathingDoor;
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_PathingDoor(BSTScatterTableBase*, void*, int, void*, void*, void*);
Object* BSTSingletonImplicit_QInstance_BSPathingDoor();
void* BSTScatterTableBase_Rehash_BSPathingDoor(BSTScatterTableBase*);
void* BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void* BSCRC32_GenerateCRC_2(void*, int, int);
void atexit_atonexit(void (*)());
void atexit_registerPathingDoor();

void init_registerPathingDoor()
{
    {
        int tmp;
        int tmp2;
        void* tmp3;
        int tmp4;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, "PathingDoor", BSCRC32::FORCE_CASE_NONE, 0);
        tmp2 = tmp;
        registerPathingDoor = AutoRegisterFactory_vftable_PathingDoor;
        tmp3 = &registerPathingDoor;
        Object* __restrict result2 = BSTSingletonImplicit_QInstance_BSPathingDoor();
        BSTScatterTableBase* sub = (BSTScatterTableBase*)&result2->m8;
        BSCRC32_GenerateCRC_2(&tmp4, tmp2, 0);
        int value5;
        value5 = tmp4;
        unsigned char result4;
        result4 = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_PathingDoor(sub, sub->pTable, tmp4, &tmp2, &tmp3, &tmp);
        if (0 == result4)
        {
            uint8_t result6;
            do
            {
                BSTScatterTableBase_Rehash_BSPathingDoor(sub);
                result6 = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_PathingDoor(sub, sub->pTable, value5, &tmp2, &tmp3, &tmp);
            } while (!result6);
        }
    }
    registerPathingDoor = AutoRegisterCreator_vftable_PathingDoor;
    atexit_atonexit(atexit_registerPathingDoor);
}
}   // namespace ns_init_registerPathingDoor

// @f4 0x142bbe070
// Object whose low 10 bits of the word at 0x08 count references.
class HandleObject
{
public:
    virtual void Slot00();
    virtual void DeleteThis();  // slot 1

    volatile long refCountAndFlags;  // 0x08
};

// One slot of the global handle table.
struct HandleEntry
{
    HandleObject* object;
    uint64_t data;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// Exit-time cleanup of the handle table: releases every slot's object, last slot first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PathingDoor()
{
    int remaining = 0x200000 - 1;
    HandleEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];
    for (; remaining >= 0; --remaining)
    {
        --entry;
        HandleObject* object = entry->object;
        if (object && (_InterlockedDecrement(&object->refCountAndFlags) & 0x3ff) == 0)
            object->DeleteThis();
    }
}

// @f4 0x142bbe100
namespace ns_atexit_ExpensivePathingDoorDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ExpensivePathingDoorDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_ExpensivePathingDoorDO_SC() { BGSDefaultObject_dtor(&ExpensivePathingDoorDO_SC); }
}   // namespace ns_atexit_ExpensivePathingDoorDO_SC

// @f4 0x142bbe110
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "fExpensiveDoorCost:Pathfinding".
extern SettingT<INISettingCollection> fExpensiveDoorCost;

// Exit-time destructor of the INI setting "fExpensiveDoorCost:Pathfinding".  src: STRING "fExpensiveDoorCost:Pathfinding" (the setting's key)
void DestroyINISetting_fExpensiveDoorCost_Pathfinding()
{
    fExpensiveDoorCost.~SettingT();
}

// @f4 0x142bbe150
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_PathingDoor;
void BSTScatterTableBase_dtor_BSPathingDoor(void *object);

void atexit_BSTSingletonImplicit_instance_BSPathingDoor() { BSTScatterTableBase_dtor_BSPathingDoor(&instance_at_8_PathingDoor); }

// @f4 0x142bbe160
namespace ns_atexit_registerPathingDoor {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingDoor_vftable;
extern void* registerPathingDoor;

void atexit_registerPathingDoor()
{
    registerPathingDoor = &IBSTCreator_BSPathingDoor_vftable;
}
}   // namespace ns_atexit_registerPathingDoor
