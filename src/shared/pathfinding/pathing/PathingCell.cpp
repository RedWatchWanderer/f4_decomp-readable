// Functions of shared/pathfinding/pathing/PathingCell in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include <stdlib.h>
#include <cstdint>
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/FactoryMapEntry.h"
#include "shared/IBSTCreator.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/OwnerStandIn.h"
#include "shared/PathingCellInfo.h"
#include "shared/PolymorphicObject.h"
#include "shared/Form.h"
#include "TESForm.h"
#include "types/BSPathingCell.h"
#include "types/PathingCell.h"
#include "shared/ScatterEntry.h"
#include "types/TESObjectCELL.h"
#include "types/MemoryManager.h"
#include "enums/BSCRC32.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingCell.h"

// @f4 0x140776160  shared/pathfinding/pathing/PathingCell.cpp:38
namespace ns_PathingCell_ctor {
struct PathingCellInfo {
    uint32_t WorldSpaceID;
    uint32_t y;
};

class CellBase {
public:
    CellBase()
    {
        zero = 0;
    }
    uint32_t zero;
    uint32_t spare;
};

class PathingCell : public CellBase {
public:
    PathingCell(const PathingCellInfo* pos);
    virtual ~PathingCell();
    uint32_t Info_WorldSpaceID;
    uint32_t top;
};

PathingCell::PathingCell(const PathingCellInfo* arInfo)
    : CellBase()
{
    Info_WorldSpaceID = arInfo->WorldSpaceID;
    top = arInfo->y;
}
}   // namespace ns_PathingCell_ctor

// @f4 0x140776190  shared/pathfinding/pathing/PathingCell.cpp:44
// The destructor of BSPathingCell: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)


BSPathingCell::~BSPathingCell()
{
}

// @f4 0x1407761b0  shared/pathfinding/pathing/PathingCell.cpp:50
namespace ns_PathingCell_GetClassType {
extern int icrc_PathingCell;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingCell_GetClassType()
{
    if (icrc_PathingCell == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingCell, "PathingCell", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingCell;
}
}   // namespace ns_PathingCell_GetClassType

// @f4 0x1407761f0  shared/pathfinding/pathing/PathingCell.cpp:60
namespace ns_PathingCell_GetType {
extern int icrc_PathingCell;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingCell_GetType()
{
    if (icrc_PathingCell == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingCell, "PathingCell", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingCell;
}
}   // namespace ns_PathingCell_GetType

// @f4 0x140776230  shared/pathfinding/pathing/PathingCell.cpp:151
namespace ns_PathingCell_Write {
// PathingCell stand-in: only the two fields this function reads.
struct PathingCell {
    void* vtable_0;
    uint64_t field_8;
    int Info_WorldSpaceID;
    int Info_CellID;
};

// Stand-in for the visitor passed in: only the two virtual slots this function calls, in order.
struct BSPathingStreamWrite {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void DoWrite(int value);
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void DoWriteNumericID(int value);
};

void PathingCell_Write(const PathingCell* cell, BSPathingStreamWrite& arStream) {
    arStream.DoWriteNumericID(cell->Info_WorldSpaceID);
    if (cell->Info_WorldSpaceID != 0) {
        return arStream.DoWrite(cell->Info_CellID);
    }
    return arStream.DoWriteNumericID(cell->Info_CellID);
}
}   // namespace ns_PathingCell_Write

// @f4 0x140776280  shared/pathfinding/pathing/PathingCell.cpp:164
namespace ns_PathingCell_Read {
class PathingCell;
class PathingCellManager;

// A pathing stream as read here: slot 5 reads a form id, slot 11 a form id with a "none" flag, slot 12 a raw id,
// slot 17 gives the stream's type id.
class BSPathingStreamRead {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void DoRead(uint32_t* id);                     // 5
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void DoReadNumericID(uint32_t* id);                      // 12
    virtual void DoReadNumericID(uint32_t* id, bool* none);  // 11
    virtual void DoReadPathingRequest();
    virtual void DoReadPathingSolution();
    virtual void DoReadPlayIdleResult();
    virtual void Unk16();
    virtual uint32_t GetType();                              // 17
};

// The ids a pathing cell is keyed by.
struct PathingCell {
    char unk00[0x10];      // 00
    uint32_t Info_WorldSpaceID;      // 10
    uint32_t Info_iCellKey;       // 14
};

extern uint32_t PathingStreamMasterFileRead_GetClassType_icrc;                  // the "PathingStreamMasterFileRead" type id, made on first use
extern PathingCellManager* BSTSingletonSDMBase_pinstanceS_Pathing;       // the pathing cell manager

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // registers a stream type name
void* Pathing_GetFormByNumericID(PathingCellManager* manager, uint32_t id);                // a known pathing cell, or NULL

// The id of master-file pathing streams (registered on first use).
inline uint32_t PathingMasterFileReadType()
{
    if (!PathingStreamMasterFileRead_GetClassType_icrc) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&PathingStreamMasterFileRead_GetClassType_icrc, "PathingStreamMasterFileRead", NULL, NULL);
    }
    return PathingStreamMasterFileRead_GetClassType_icrc;
}

// src: RTTI .?AVPathingCell@@, virtual function slot 3; the real name is not known yet.
// Loads the cell's ids: an exterior cell (no worldspace) reads a raw cell id, an interior one a form id; when the
// stream is not a master-file stream, an id the cell manager does not know is cleared.
void PathingCell_Read(PathingCell* ids, BSPathingStreamRead& stream)
{
    bool bsavednonnull = false;
    uint32_t id;
    stream.DoReadNumericID(&id, &bsavednonnull);
    ids->Info_WorldSpaceID = id;
    uint32_t cellID;
    if (!id && !bsavednonnull) {
        stream.DoReadNumericID(&cellID);
        const uint32_t masterType = PathingMasterFileReadType();
        if (stream.GetType() != masterType && !Pathing_GetFormByNumericID(BSTSingletonSDMBase_pinstanceS_Pathing, cellID)) {
            ids->Info_iCellKey = 0;
            return;
        }
        ids->Info_iCellKey = cellID;
        return;
    }
    stream.DoRead(&cellID);
    ids->Info_iCellKey = cellID;
    const uint32_t masterType = PathingMasterFileReadType();
    if (stream.GetType() != masterType && !Pathing_GetFormByNumericID(BSTSingletonSDMBase_pinstanceS_Pathing, id)) {
        ids->Info_WorldSpaceID = 0;
    }
}
}   // namespace ns_PathingCell_Read

// @f4 0x1407763b0  shared/pathfinding/pathing/PathingCell.cpp:198
struct Cls {
    uint8_t unk00[0x10];
    uint32_t Info_WorldSpaceID;
    uint32_t field14;
};

struct BSPathingNumericIDVisitor {
    virtual void Unk00();
    virtual void FixupNumericID(uint32_t*);
};

extern "C" void PathingCell_FixupNumericID(Cls* self, void* arVisitor)
{
    uint32_t id = self->Info_WorldSpaceID;
    if (id != 0) {
        void** vtable = *reinterpret_cast<void***>(arVisitor);
        typedef void (*Fn)(void*, uint32_t*);
        reinterpret_cast<BSPathingNumericIDVisitor*>(arVisitor)->FixupNumericID(&id);
        self->Info_WorldSpaceID = id;
    } else {
        id = self->field14;
        void** vtable = *reinterpret_cast<void***>(arVisitor);
        typedef void (*Fn)(void*, uint32_t*);
        reinterpret_cast<BSPathingNumericIDVisitor*>(arVisitor)->FixupNumericID(&id);
        self->field14 = id;
    }
}

// @f4 0x140776410  shared/pathfinding/pathing/PathingCell.cpp:219
namespace ns_PathingCell_GetParentSpace {
extern "C" TESForm* Pathing_GetFormByNumericID(void* self, uint32_t id);
extern "C" void* BSTSingletonSDMBase_pinstanceS_Pathing;

struct PathingCell {
    uint64_t unk00;
    uint32_t uiRefCount;
    uint32_t unk0c;
    uint32_t Info_WorldSpaceID;
    uint32_t Info_iCellKey;
};

extern "C" void* PathingCell_GetParentSpace(const PathingCell* self)
{
    uint32_t id = self->Info_WorldSpaceID;
    if (id == 0) {
        id = self->Info_iCellKey;
    }
    TESForm* pretForm = Pathing_GetFormByNumericID(BSTSingletonSDMBase_pinstanceS_Pathing, id);
    if (pretForm != nullptr) {
        uint8_t type = pretForm->cFormType;
        if (type != 0x3F && type != 0x4A) {
            pretForm = nullptr;
        }
    }
    return pretForm;
}
}   // namespace ns_PathingCell_GetParentSpace

// @f4 0x140776450  shared/pathfinding/pathing/PathingCell.cpp:238
namespace ns_PathingCell_GetWorldSpace {
struct PathingCellInfo { unsigned int WorldSpaceID; char pad04[0x4]; };   // the members used here
struct PathingCell { char pad00[0x10]; PathingCellInfo Info; };   // the members used here

TESForm* Pathing_GetFormByNumericID(uint64_t, uint32_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_Pathing;

uint64_t PathingCell_GetWorldSpace(PathingCell* self)
{
    const uint32_t value1 = self->Info.WorldSpaceID;
    const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_Pathing;
    TESForm* pform = Pathing_GetFormByNumericID(value2, value1);
    if (!(pform == 0)) {
        const uint8_t value4 = pform->cFormType;
        return (value4 == 0x4a) ? reinterpret_cast<uint64_t>(pform) : static_cast<uint64_t>(0);
    }
    return reinterpret_cast<uint64_t>(pform);
}
}   // namespace ns_PathingCell_GetWorldSpace

// @f4 0x140776490  shared/pathfinding/pathing/PathingCell.cpp:248
namespace ns_PathingCell_GetInteriorCell {
extern "C" TESForm* Pathing_GetFormByNumericID(void* self, uint32_t id);
extern "C" void* BSTSingletonSDMBase_pinstanceS_Pathing;

struct PathingCell {
    uint64_t unk00;
    uint32_t uiRefCount;
    uint32_t unk0c;
    uint32_t Info_WorldSpaceID;
    uint32_t Info_iCellKey;
};

extern "C" void* PathingCell_GetInteriorCell(const PathingCell* self)
{
    void* result = nullptr;
    if (self->Info_WorldSpaceID == 0) {
        TESForm* pform = Pathing_GetFormByNumericID(BSTSingletonSDMBase_pinstanceS_Pathing, self->Info_iCellKey);
        if (pform != nullptr && pform->cFormType == 0x3F) {
            result = pform;
        }
    }
    return result;
}
}   // namespace ns_PathingCell_GetInteriorCell

// @f4 0x1407764d0  shared/pathfinding/pathing/PathingCell.cpp:263
namespace ns_PathingCell_GetExteriorCell {

extern void* BSTSingletonSDMBase_pinstanceS_Pathing;

Form* Pathing_GetFormByNumericID(void* manager, uint32_t id);
void*           TESWorldSpace_GetCellFromKey(Form* form, uint32_t index);

struct PathingCell
{
    void* PathingCell_GetExteriorCell() const;

    uint8_t  unk00[0x10];
    uint32_t Info_WorldSpaceID; // 0x10
    uint32_t Info_iCellKey;  // 0x14
};

void* PathingCell::PathingCell_GetExteriorCell() const
{
    if (Info_WorldSpaceID)
    {
        Form* form = Pathing_GetFormByNumericID(BSTSingletonSDMBase_pinstanceS_Pathing, Info_WorldSpaceID);
        if (form)
        {
            Form* pworldSpace = form->formType == 0x4a ? form : NULL;
            if (pworldSpace)
            {
                return TESWorldSpace_GetCellFromKey(pworldSpace, Info_iCellKey);
            }
        }
    }
    return NULL;
}
}   // namespace ns_PathingCell_GetExteriorCell

// @f4 0x140776520  shared/pathfinding/pathing/PathingCell.cpp:278


class TESWorldSpace : public TESForm
{
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

class Pathing
{
public:
    TESForm* GetFormByNumericID(unsigned int auiFormID) const;
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

template <typename T>
inline T* FormCast(TESForm* apForm, uint8_t acFormType)
{
    if (apForm)
    {
        return (apForm->cFormType == acFormType) ? static_cast<T*>(apForm) : 0;
    }
    return 0;
}



// src: PC_PDB_2019 0x140776520
TESObjectCELL* PathingCell::GetCell() const
{
    if (Info.uiWorldSpaceID != 0)
    {
        TESWorldSpace* pworldSpace = FormCast<TESWorldSpace>(BSTSingletonSDMBase_pinstanceS_Pathing->GetFormByNumericID(Info.uiWorldSpaceID), 0x4a);
        return pworldSpace ? pworldSpace->GetCellFromKey(Info.uiCellID) : 0;
    }
    return FormCast<TESObjectCELL>(BSTSingletonSDMBase_pinstanceS_Pathing->GetFormByNumericID(Info.uiCellID), 0x3f);
}

// @f4 0x1407765a0  shared/pathfinding/pathing/PathingCell.cpp:68
namespace ns_PathingCell_IsEqual {
extern uint32_t icrc_PathingCell;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* typeId, const char* name, uint32_t a, uint32_t b);

struct BSTSmartPointer_BSPathingCell;

class PathingCell {
public:
    virtual void cellSlot0() = 0;
    virtual uint32_t GetType() const = 0;

    int uiRefCount;
    int unk0C;
    int gridX;
    int gridY;

    bool operator==(const BSTSmartPointer_BSPathingCell& other) const;
};

struct BSTSmartPointer_BSPathingCell {
    PathingCell* pPtr;
};

// src: RTTI (slot 5 of ??_7PathingCell@@6B@); equality of two pathing cells.
bool PathingCell::operator==(const BSTSmartPointer_BSPathingCell& arspCell) const {
    PathingCell* p = arspCell.pPtr;
    if (p != this) {
        if (p) {
            uint32_t type = icrc_PathingCell;
            if (!type) {
                BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingCell, "PathingCell", BSCRC32::FORCE_CASE_NONE, 0);
                type = icrc_PathingCell;
            }
            if (p->GetType() != type || arspCell.pPtr->gridX != gridX || arspCell.pPtr->gridY != gridY)
                return false;
        } else {
            return false;
        }
    }
    return true;
}
}   // namespace ns_PathingCell_IsEqual

// @f4 0x1407766e0  shared/pathfinding/pathing/PathingCell.cpp:88
namespace ns_PathingCell_GetBhkWorld {
void* PathingCell_GetCell(void);
void TESObjectCELL_GetbhkWorld(void*);

void PathingCell_GetBhkWorld(void)
{
    void* pcell = PathingCell_GetCell();
    if (pcell != 0)
    {
        TESObjectCELL_GetbhkWorld(pcell);
    }
}
}   // namespace ns_PathingCell_GetBhkWorld

// @f4 0x140776710  shared/pathfinding/pathing/PathingCell.cpp:100
namespace ns_PathingCell_QValid {
// src: reasoned name
struct PathingCell {
    char unknown000[0x10];
    uint32_t Info_WorldSpaceID;
    uint32_t Info_iCellKey;

    bool PathingCell_QValid() const;
};

// True when either count is non-zero.
bool PathingCell::PathingCell_QValid() const
{
    return Info_WorldSpaceID != 0 || Info_iCellKey != 0;
}
}   // namespace ns_PathingCell_QValid

// @f4 0x140776730  shared/pathfinding/pathing/PathingCell.cpp:111
namespace ns_PathingCell_QAttached {
struct TESObjectCELL;

struct TESObjectCELL
{
	char pad00[0x44];
	unsigned char cCellState;
};

TESObjectCELL* PathingCell_GetCell();

unsigned char PathingCell_QAttached()
{
	TESObjectCELL* pcell = PathingCell_GetCell();
	TESObjectCELL* v0 = pcell;
	if (v0)
	{
	if (v0->cCellState == 8)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_PathingCell_QAttached

// @f4 0x140776760  shared/pathfinding/pathing/PathingCell.cpp:122
namespace ns_PathingCell_QLoaded {
// Returns the current object.  src: reasoned name
extern "C" void* PathingCell_GetCell();

// The object being tested.  src: PDB 1.10.155 (name)
struct TESObjectCELL
{
    char pad000[0x44];
    unsigned char cCellState;  // 0x44
};

// Reports whether the object's type is one of the accepted kinds.
// src: reasoned name
bool PathingCell_QLoaded()
{
    TESObjectCELL* pcell = (TESObjectCELL*)PathingCell_GetCell();
    if (pcell != NULL)
    {
        unsigned char type = pcell->cCellState;
        if (type == 4 || (unsigned char)(type - 7) <= 1)
            return true;
    }
    return false;
}
}   // namespace ns_PathingCell_QLoaded

// @f4 0x140776790  shared/pathfinding/pathing/PathingCell.cpp:132
namespace ns_PathingCell_IsInSameSpace {
// src: PC_PDB_2019 0x140776790

namespace BSCRC32
{
    enum ForceCaseMode
    {
        FORCE_CASE_NONE = 0
    };
    unsigned int GenerateCRC(unsigned int& aruiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

extern "C" unsigned int icrc_PathingCell;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* pPtr;
};

class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType() const;
    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell>& aspOtherCell) const = 0;
    volatile long uiRefCount;
};

class PathingCell : public BSPathingCell
{
public:
    static unsigned int QClassType()
    {
        if (!icrc_PathingCell) {
            BSCRC32::GenerateCRC(icrc_PathingCell, "PathingCell", BSCRC32::FORCE_CASE_NONE, 0);
        }
        return icrc_PathingCell;
    }

    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell>& aspOtherCell) const;

    PathingCellInfo Info;   // +0x10
};

template <class T>
__forceinline const T* PathingCellCast(const BSTSmartPointer<BSPathingCell>& arspCell)
{
    if (arspCell.get() && arspCell.get()->GetType() == T::QClassType()) {
        return static_cast<const T*>(arspCell.get());
    }
    return 0;
}

bool PathingCell::IsInSameSpace(const BSTSmartPointer<BSPathingCell>& aspOtherCell) const
{
    const PathingCell* potherCell = PathingCellCast<PathingCell>(aspOtherCell);
    bool bret = potherCell != 0;
    if (bret) {
        if (!Info.uiWorldSpaceID) {
            bret = Info.uiCellID == potherCell->Info.uiCellID;
        } else {
            bret = Info.uiWorldSpaceID == potherCell->Info.uiWorldSpaceID;
        }
    }
    return bret;
}
}   // namespace ns_PathingCell_IsInSameSpace

// @f4 0x140776850  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PathingCell_lambda_c8697ea4_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PathingCell_lambda_c8697ea4_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_PathingCell_lambda_c8697ea4_operator_call

// @f4 0x1407768e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathingCell_lambda_8f4dbfb6_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PathingCell_lambda_8f4dbfb6_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PathingCell_lambda_8f4dbfb6_operator_call

// @f4 0x140776900  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathingCell_lambda_8f4dbfb6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool PathingCell_lambda_8f4dbfb6_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PathingCell_lambda_8f4dbfb6_helper_func_cdecl

// @f4 0x140776970  bssystem/BSTSmartPointer.h:224
struct RefCounted {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Release(int flags);
    long uiRefCount;
};

extern "C" RefCounted** BSTSmartPointer_operator_assign_BSPathingSpace(RefCounted** self, RefCounted** src)
{
    RefCounted* incoming = *src;
    RefCounted* ptmp = *self;
    if (incoming != nullptr) {
        _InterlockedIncrement(&incoming->uiRefCount);
    }
    *self = incoming;
    if (ptmp != nullptr) {
        if (_InterlockedDecrement(&ptmp->uiRefCount) == 0) {
            ptmp->Release(1);
        }
    }
    return self;
}

// @f4 0x1407769c0  bscore/BSTScatterTable.h:962
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable_BSPathingCell(layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingCell* self, VisitFn fn, bool resetCount)
{
    layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingCell* base = self;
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

// @f4 0x140776a60  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell {
struct BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* pTerminator;
};

extern BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* BSTScatterTableKernel_GetNewEntry_BSPathingCell(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* entry, BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* next, const uint32_t* key, const uintptr_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* start, const uint32_t* key)
{
    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPathingCell(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell

// @f4 0x140776bd0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell(char* map, void* entries, unsigned int hash, unsigned int* key, void* value, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingCell(layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingCell* map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell(layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingCell* map, unsigned int* aKey, void* aValue, bool* arPreviousValue)
{
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, *aKey, 0);
    const unsigned int hash = hashOut;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell(reinterpret_cast<char*>(map), map->pTable, hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_BSPathingCell(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell

// @f4 0x140776c80  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_PathingCell {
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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2(uint32_t& key, IBSTCreator<BSPathingCell>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingCell();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingCell, BSPathingCell >, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > > : public BSTDerivedCreator<PathingCell, BSPathingCell > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingCell>* creator = this;
        BSTSingletonImplicit_QInstance_BSPathingCell()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingCell, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingCell, BSPathingCell >, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingCell, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingCell, BSPathingCell >, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingCell

// @f4 0x140776cd0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_PathingCell {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingCell;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2(uint32_t& key, IBSTCreator<BSPathingCell>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingCell();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingCell, BSPathingCell >, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingCell>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingCell()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingCell

// @f4 0x140776f20  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSPathingCell {
void BSTScatterTableKernel_NoOpFunctor_BSPathingCell(char* entry, void** value);

// Destroys every occupied entry and resets the hash map to empty.
void BSTScatterTableBase_dtor_BSPathingCell(layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingCell* map)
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
                BSTScatterTableKernel_NoOpFunctor_BSPathingCell(entry, (void**)(entry + 8));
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
}   // namespace ns_BSTScatterTableBase_dtor_BSPathingCell

// @f4 0x140777050
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingCell {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingCell_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_PathingCell(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingCell_vftable;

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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingCell

// @f4 0x1407770a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingCell {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingCell_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingCell(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingCell_vftable;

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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingCell

// @f4 0x1407770f0
namespace ns_BSTDerivedCreator_PathingCell_BSPathingCell_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingCell_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTDerivedCreator_PathingCell_BSPathingCell_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingCell_vftable;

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
}   // namespace ns_BSTDerivedCreator_PathingCell_BSPathingCell_scalar_deleting_dtor

// @f4 0x140777140
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPathingCell {
class HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* block, bool aligned);

// A small heap object whose teardown only clears the pointer at +0x10.
struct BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr {
    void* unk00;
    void* Value;
    void* pNext;

    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* BSTScatterTableEntry_scalar_deleting_dtor_BSPathingCell(uint32_t flags);
};

// Scalar deleting destructor: clears the held pointer, then frees the block when bit 0 of flags is set.
BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr::BSTScatterTableEntry_scalar_deleting_dtor_BSPathingCell(uint32_t flags)
{
    pNext = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPathingCell

// @f4 0x140777190
namespace ns_IBSTCreator_BSPathingCell_scalar_deleting_dtor {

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

// src: RTTI (IBSTCreator<BSPathingCell> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BSPathingCell>* IBSTCreator_BSPathingCell_ScalarDeletingDestructor(IBSTCreator<BSPathingCell>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingCell>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_BSPathingCell_scalar_deleting_dtor

// @f4 0x1407771e0
namespace ns_BSPathingCell_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSPathingCell_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSPathingCell_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSPathingCell_vftable;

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
}   // namespace ns_BSPathingCell_scalar_deleting_dtor

// @f4 0x140777230
namespace ns_PathingCell_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSPathingCell_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* PathingCell_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSPathingCell_vftable;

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
}   // namespace ns_PathingCell_scalar_deleting_dtor

// @f4 0x1407772b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_PathingCell_BSPathingCell_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class BSPathingCell {
public:
    BSPathingCell() : refCount(0) {}
    virtual ~BSPathingCell();
    long refCount;
};

struct PathingCellInfo {
    PathingCellInfo() : cellID(0), worldspaceID(0) {}
    unsigned cellID;
    unsigned worldspaceID;
};

class PathingCell : public BSPathingCell {
public:
    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    PathingCell() {}
    virtual ~PathingCell();
    PathingCellInfo Info;
};

template <class Derived, class Base>
class BSTDerivedCreator {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x1407772b0
BSPathingCell* BSTDerivedCreator<PathingCell, BSPathingCell>::Create() const
{
    return new PathingCell;
}
}   // namespace ns_BSTDerivedCreator_PathingCell_BSPathingCell_Create

// @f4 0x140777320  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingCell_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingCell_DESTRUCTOR_DECLARED
#define BSPathingCell_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_PathingCell_BSPathingCell_Destroy(void*, BSPathingCell* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("BSPathingCell_DESTRUCTOR_DECLARED")

// @f4 0x140777340  bscore/BSTScatterTable.h:211
void BSTScatterTableKernel_DestructEntry_BSPathingCell(void* apEntry)
{
    *(void**)((char*)apEntry + 0x10) = nullptr;
}

// @f4 0x140777350  shared/pathfinding/pathing/PathingStreamMasterFile.h:50
namespace ns_PathingStreamMasterFileRead_GetClassType {
extern int PathingStreamMasterFileRead_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingStreamMasterFileRead_GetClassType()
{
    if (PathingStreamMasterFileRead_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&PathingStreamMasterFileRead_GetClassType_icrc, "PathingStreamMasterFileRead", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return PathingStreamMasterFileRead_GetClassType_icrc;
}
}   // namespace ns_PathingStreamMasterFileRead_GetClassType

// @f4 0x140777390  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSPathingCell {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr {
    uint64_t key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* pTerminator;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* BSTScatterTableKernel_GetNewEntry_BSPathingCell(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* apTable)
{
    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* presult = NULL;
    const uint32_t freeCount = table->uiFree;
    if (freeCount) {
        const uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell__ptr* pentry = &apTable[table->uiLastFree];
            if (!pentry->pNext) {
                presult = pentry;
            }
        } while (!presult);
        table->uiFree = freeCount - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSPathingCell

// @f4 0x140777440  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPathingCell {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSPathingCell()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPathingCell

// @f4 0x140777450  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_BSPathingCell {
// src: PC_PDB_2019 0x140777450
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingCell>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_BSPathingCell;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_BSPathingCell), pEntries(0) {}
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

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingCell>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_BSPathingCell;
extern uint32_t BSTSingletonImplicit_local_static_guard_BSPathingCell;
extern FactoryInstance BSTSingletonImplicit_instance_BSPathingCell;
void atexit_BSTSingletonImplicit_instance_BSPathingCell();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int witness = BSTSingletonImplicit_initBarrier_BSPathingCell;
    if (witness != 2)
    {
        witness = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_BSPathingCell, 1, 0);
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
                witness = BSTSingletonImplicit_initBarrier_BSPathingCell;
            } while (witness == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_BSPathingCell & 1))
    {
        BSTSingletonImplicit_local_static_guard_BSPathingCell |= 1;
        new (&BSTSingletonImplicit_instance_BSPathingCell) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_BSPathingCell);
    }

    if (witness == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_BSPathingCell = 2;
    }
    return BSTSingletonImplicit_instance_BSPathingCell;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_BSPathingCell

// @f4 0x1407775b0  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_BSPathingCell {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_BSPathingCell(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_BSPathingCell(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_BSPathingCell

// @f4 0x1407775d0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSPathingCell {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_BSPathingCell(layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingCell* self)
{
    layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingCell* base = self;
    uint32_t oldCap = base->uiSize;
    uint8_t* oldEntries = reinterpret_cast<uint8_t*>(base->pTable);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = reinterpret_cast<uint8_t*>(base) + 0x18;
    base->uiSize = newCap;
    base->uiFree = newCap;
    base->pTable = reinterpret_cast<layout::BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingCell*>(newEntries);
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
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell_2(self, base->pTable, hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (uioldsize != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSPathingCell

// @f4 0x1407776b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell_2 {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPathingCell(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell_2(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSPathingCell(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell_2

// @f4 0x140777800  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2 {
void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash_BSPathingCell(layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingCell* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2(layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingCell* a_map, const uint32_t* aKey, void* aValue)
{
	uint32_t hashOut;
	BSCRC32_GenerateCRC_2(&hashOut, *aKey, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell(reinterpret_cast<char*>(a_map), a_map->pTable, hash, aKey, aValue, &inserted)) {
		BSTScatterTableBase_Rehash_BSPathingCell(a_map);
	}
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2

// @f4 0x142a65490  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingCell();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingCell()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingCell);
}

// @f4 0x142a654a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathingCell {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathingCell();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathingCell()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathingCell);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathingCell

// @f4 0x142a654b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathingCell {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathingCell();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathingCell()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathingCell);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathingCell

// @f4 0x142a654c0  shared/pathfinding/pathing/PathingCell.cpp:26
// src: PC_PDB_2019 0x142a654c0

extern "C" {
    extern uint32_t icrc_PathingCell;
    extern void* registerPathingCell;
    extern const void* AutoRegisterFactory_vftable_PathingCell[];
    extern const void* AutoRegisterCreator_vftable_PathingCell[];
    extern const void* atexit_registerPathingCell;
    int atexit_atonexit(const void* func);
    void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* outId, const char* name, int a, int b);
    BSTFactoryManager& BSTSingletonImplicit_QInstance_BSPathingCell();
    void BSCRC32_GenerateCRC_2(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_BSPathingCell(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, const uint32_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_BSPathingCell(table);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell(table, table->entries, hh, key, value, functor));
    }
}

int init_registerPathingCell() {
    {
        if (icrc_PathingCell == 0) {
            BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingCell, "PathingCell", BSCRC32::FORCE_CASE_NONE, 0);
        }
        uint32_t key = icrc_PathingCell;
        registerPathingCell = const_cast<void*>(static_cast<const void*>(AutoRegisterFactory_vftable_PathingCell));
        void* creator = &registerPathingCell;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_BSPathingCell();
        InsertEntry(&mgr.table, key, creator);
        registerPathingCell = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_PathingCell));
    }
    return atexit_atonexit(&atexit_registerPathingCell);
}

// @f4 0x142bbe020
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingCell {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingCell()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingCell

// @f4 0x142bbe030
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathingCell {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathingCell()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathingCell

// @f4 0x142bbe040
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathingCell {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathingCell()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathingCell

// @f4 0x142bbe050
namespace ns_atexit_BSTSingletonImplicit_instance_BSPathingCell {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingCell>,64,BSTSingletonImplicit> >::QInstance:...'

extern char instance_at_8_PathingCell;
void BSTScatterTableBase_dtor_BSPathingCell(void *object);

void atexit_BSTSingletonImplicit_instance_BSPathingCell() { BSTScatterTableBase_dtor_BSPathingCell(&instance_at_8_PathingCell); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BSPathingCell

// @f4 0x142bbe060
namespace ns_atexit_registerPathingCell {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'registerPathingCell'

extern char IBSTCreator_BSPathingCell_vftable;
extern void* registerPathingCell;

void atexit_registerPathingCell()
{
    registerPathingCell = &IBSTCreator_BSPathingCell_vftable;
}
}   // namespace ns_atexit_registerPathingCell
