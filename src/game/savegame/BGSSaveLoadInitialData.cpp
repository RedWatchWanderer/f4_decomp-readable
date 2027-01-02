// Functions of game/savegame/BGSSaveLoadInitialData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <utility>
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <io.h>
#include <intrin.h>
#include "shared/BGSChangeFlags.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "ENUM_FORM_ID.h"
#include "NiAVObject.h"
#include "types/BGSLightingTemplate.h"
#include "types/BGSSaveLoadFile.h"
#include "types/ExtraDataList.h"
#include "types/EXTERIOR_DATA.h"
#include "enums/INITIAL_DATA_TYPE.h"
#include "types/ReferenceInitialData.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x140cea690  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadInitialData_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadInitialData_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_BGSSaveLoadInitialData_lambda_3917b636_operator_call

// @f4 0x140cea6e0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadInitialData_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140cea730  game/savegame/BGSSaveLoadInitialData.cpp:74
namespace ns_CellInitialData_Initialize_ExteriorCellInitialDataChar {
struct ExteriorCellInitialDataChar
{
    uint16_t sWorldSpaceIDIndex;
    int8_t cCellX;
    int8_t cCellY;
    int32_t iDetachTime;
};

struct CellInitialData
{
    int32_t iWorldSpaceID;
    int32_t iCellX;
    int32_t iCellY;
    int32_t iDetachTime;
    void Initialize(ExteriorCellInitialDataChar* src);
};

struct Mgr { char pad[0x30]; char table[1]; };
extern Mgr* pSaveLoadGame;

int BGSSaveLoadFormIDMap_GetFormID(void* table, uint32_t id);

void CellInitialData::Initialize(ExteriorCellInitialDataChar* apExteriorCellInitialDataChar)
{
    iCellX = apExteriorCellInitialDataChar->cCellX;
    iCellY = apExteriorCellInitialDataChar->cCellY;
    iDetachTime = apExteriorCellInitialDataChar->iDetachTime;
    iWorldSpaceID = BGSSaveLoadFormIDMap_GetFormID(pSaveLoadGame->table, apExteriorCellInitialDataChar->sWorldSpaceIDIndex);
}
}   // namespace ns_CellInitialData_Initialize_ExteriorCellInitialDataChar

// @f4 0x140cea770  game/savegame/BGSSaveLoadInitialData.cpp:82
namespace ns_CellInitialData_Initialize_ExteriorCellInitialDataShort {
struct ExteriorCellInitialDataShort
{
    char pad0[0x2];
    short sCellX; // +0x2
    short sCellY; // +0x4
};

struct CellInitialData
{
    unsigned int iWorldSpaceID; // +0x0
};

uint32_t BGSSaveLoadFormIDMap_GetFormID(char*, uint16_t);
extern char* pSaveLoadGame;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CellInitialData_Initialize_ExteriorCellInitialDataShort(char* self, char* apExteriorCellInitialDataShort)
{
    ExteriorCellInitialDataShort* pExteriorCellInitialDataShort = reinterpret_cast<ExteriorCellInitialDataShort*>(apExteriorCellInitialDataShort);
    int16_t cellX = pExteriorCellInitialDataShort->sCellX;
    *reinterpret_cast<uint32_t*>((self + 0x4)) = cellX;
    int16_t cellY = pExteriorCellInitialDataShort->sCellY;
    *reinterpret_cast<uint32_t*>((self + 0x8)) = cellY;
    uint32_t detachTime = *reinterpret_cast<uint32_t*>((apExteriorCellInitialDataShort + 0x6));
    *reinterpret_cast<uint32_t*>((self + 0xC)) = detachTime;
    uint16_t worldSpaceIDIndex = *reinterpret_cast<uint16_t*>(apExteriorCellInitialDataShort);
    uint32_t result6 = BGSSaveLoadFormIDMap_GetFormID((pSaveLoadGame + 0x30), worldSpaceIDIndex);
    reinterpret_cast<CellInitialData*>(self)->iWorldSpaceID = result6;
}
}   // namespace ns_CellInitialData_Initialize_ExteriorCellInitialDataShort

// @f4 0x140cea7d0  game/savegame/BGSSaveLoadInitialData.cpp:99
uint32_t BGSNumericIDIndex_GetNumericID(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ReferenceInitialData_Initialize_ReferenceLocationInitialData(ReferenceInitialData* self, char* apReferenceLocationInitialData)
{
    uint32_t result1 = BGSNumericIDIndex_GetNumericID(apReferenceLocationInitialData);
    self->iLocationID = result1;
    self->iBoundID = 0;
    self->iOriginalLocationID = 0;
    self->iOriginalCellX = 0;
    self->iOriginalCellY = 0;
    char* value2 = *reinterpret_cast<char**>((apReferenceLocationInitialData + 0x3));
    *reinterpret_cast<char**>(&self->Location) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((apReferenceLocationInitialData + 0xB));
    *reinterpret_cast<uint32_t*>(&self->Location.z) = value3;
    char* value4 = *reinterpret_cast<char**>((apReferenceLocationInitialData + 0xF));
    *reinterpret_cast<char**>(&self->Angle) = value4;
    uint32_t value5 = *reinterpret_cast<uint32_t*>((apReferenceLocationInitialData + 0x17));
    *reinterpret_cast<uint32_t*>(&self->Angle.z) = value5;
    self->cCreatedReferenceFlags = 0;
}

// @f4 0x140cea830  game/savegame/BGSSaveLoadInitialData.cpp:111
namespace ns_ReferenceInitialData_Initialize_CreatedReferenceInitialData {
struct CreatedReferenceInitialData
{
    char pad0[0x1B];
    unsigned char cCreatedReferenceFlags; // +0x1B
};

uint32_t BGSNumericIDIndex_GetNumericID(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ReferenceInitialData_Initialize_CreatedReferenceInitialData(char* self, char* apCreatedReferenceInitialData)
{
    ReferenceInitialData* pThis = reinterpret_cast<ReferenceInitialData*>(self);
    CreatedReferenceInitialData* pCreatedReferenceInitialData = reinterpret_cast<CreatedReferenceInitialData*>(apCreatedReferenceInitialData);
    uint32_t result1 = BGSNumericIDIndex_GetNumericID(apCreatedReferenceInitialData);
    pThis->iLocationID = result1;
    uint32_t result2 = BGSNumericIDIndex_GetNumericID((apCreatedReferenceInitialData + 0x1C));
    pThis->iBoundID = result2;
    *reinterpret_cast<char**>((self + 0x8)) = 0;
    pThis->iOriginalCellY = 0;
    char* value3 = *reinterpret_cast<char**>((apCreatedReferenceInitialData + 0x3));
    *reinterpret_cast<char**>((self + 0x14)) = value3;
    uint32_t value4 = *reinterpret_cast<uint32_t*>((apCreatedReferenceInitialData + 0xB));
    reinterpret_cast<uint32_t&>(pThis->Location.z) = value4;
    char* value5 = *reinterpret_cast<char**>((apCreatedReferenceInitialData + 0xF));
    *reinterpret_cast<char**>((self + 0x20)) = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((apCreatedReferenceInitialData + 0x17));
    reinterpret_cast<uint32_t&>(pThis->Angle.z) = value6;
    uint8_t createdReferenceFlags = pCreatedReferenceInitialData->cCreatedReferenceFlags;
    pThis->cCreatedReferenceFlags = createdReferenceFlags;
}
}   // namespace ns_ReferenceInitialData_Initialize_CreatedReferenceInitialData

// @f4 0x140cea8a0  game/savegame/BGSSaveLoadInitialData.cpp:124
struct MovedReferenceInitialData
{
    char pad0[0x1E];
    short sOriginalCellX; // +0x1E
    short sOriginalCellY; // +0x20
};

uint32_t BGSNumericIDIndex_GetNumericID(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ReferenceInitialData_Initialize_MovedReferenceInitialData(char* self, char* apMovedReferenceInitialData)
{
    ReferenceInitialData* pThis = reinterpret_cast<ReferenceInitialData*>(self);
    MovedReferenceInitialData* pMovedReferenceInitialData = reinterpret_cast<MovedReferenceInitialData*>(apMovedReferenceInitialData);
    uint32_t result1 = BGSNumericIDIndex_GetNumericID(apMovedReferenceInitialData);
    pThis->iBoundID = 0;
    pThis->iLocationID = result1;
    uint32_t result2 = BGSNumericIDIndex_GetNumericID((apMovedReferenceInitialData + 0x1B));
    pThis->iOriginalLocationID = result2;
    int16_t originalCellX = pMovedReferenceInitialData->sOriginalCellX;
    pThis->iOriginalCellX = originalCellX;
    int16_t originalCellY = pMovedReferenceInitialData->sOriginalCellY;
    pThis->iOriginalCellY = originalCellY;
    char* value5 = *reinterpret_cast<char**>((apMovedReferenceInitialData + 0x3));
    *reinterpret_cast<char**>((self + 0x14)) = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((apMovedReferenceInitialData + 0xB));
    reinterpret_cast<uint32_t&>(pThis->Location.z) = value6;
    char* value7 = *reinterpret_cast<char**>((apMovedReferenceInitialData + 0xF));
    *reinterpret_cast<char**>((self + 0x20)) = value7;
    uint32_t value8 = *reinterpret_cast<uint32_t*>((apMovedReferenceInitialData + 0x17));
    reinterpret_cast<uint32_t&>(pThis->Angle.z) = value8;
    pThis->cCreatedReferenceFlags = 0;
}

// @f4 0x140cea910  game/savegame/BGSSaveLoadInitialData.cpp:136
namespace ns_ReferenceInitialData_GetLocationCellAndWorld {
// src: PC_PDB_2019 0x140cea910

class TESBoundObject;
class TESObjectCELL;
class TESObjectLAND;
class TESWorldSpace;
class NavMeshArray;
class LOADED_CELL_DATA;
class ExtraDataList;
struct INTERIOR_DATA;

namespace BGSWaterCollisionManager {
    class AutoWater;
    class BGSWaterUpdateI;
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};



class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BSFixedString fullName;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};


template <class Entry>
struct BSTScatterTableHeapAllocator {
    void* m_allocData;
    uint64_t m_allocState;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    uint32_t m_size;
    uint32_t m_capacity;
    uint32_t m_freeCount;
    uint32_t m_freeIdx;
    typename Traits::entry_type* m_sentinel;
    typename Traits::allocator_type m_allocator;
    typename Traits::entry_type* m_entries;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
};

template <class K, class HashPolicy>
class BSTSet : public BSTScatterTableBase<
    BSTScatterTableTraits<
        K,
        void*,
        BSTScatterTableDefaultKVStorage,
        HashPolicy,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, void*, BSTScatterTableDefaultKVStorage> >,
        8
    >
> {
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    bool IsInteriorCell() const { return (sCellFlags & 1) != 0; }

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    union {
        INTERIOR_DATA* pCellData;
        EXTERIOR_DATA* pCellDataExterior;
        INTERIOR_DATA* pCellDataInterior;
    };
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater, BSTSmartPointerIntrusiveRefCount> spAutoWater;
    BSTSet<
        BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount>,
        BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount> >
    > WaterSet;
    BSSpinLock kSpinLock;
    union {
        TESWorldSpace* pWorldSpace;
        uint32_t iTempDataOffset;
    };
    LOADED_CELL_DATA* pLoadedData;
    BGSLightingTemplate* pLightingTemplate;
    uint64_t hVisibilityData;
    uint32_t RootVisibilityCellID;
    uint16_t usVisCalcDate;
    uint16_t usPreCombineDate;
};

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(uint32_t auiKey) const;
};

// TESForm::GetFormByNumericID (absent from shared TESForm.h)
extern TESForm* TESForm_GetFormByNumericID(uint32_t auiFormID);
bool GetLocationCellOrWorld(TESForm* apForm, TESObjectCELL*& arpCell, TESWorldSpace*& arpWorld);

struct ReferenceInitialData {
    bool GetLocationCellAndWorld(TESObjectCELL*& arpCell, TESWorldSpace*& arpWorld);

    uint32_t iLocationID;
    uint32_t iBoundID;
    uint32_t iOriginalLocationID;
    int32_t iOriginalCellX;
    int32_t iOriginalCellY;
    NiPoint3 Location;
    NiPoint3 Angle;
    uint8_t cCreatedReferenceFlags;
};

static inline int32_t FastFloor(float afVal) {
    float fInt = static_cast<float>(static_cast<int32_t>(afVal));
    return static_cast<int32_t>((afVal - fInt >= 0.0f) ? fInt : (fInt - 1.0f));
}

bool ReferenceInitialData::GetLocationCellAndWorld(TESObjectCELL*& arpCell, TESWorldSpace*& arpWorld) {
    TESForm* plocation = TESForm_GetFormByNumericID(iLocationID);
    bool bresult = GetLocationCellOrWorld(plocation, arpCell, arpWorld);
    if (arpWorld) {
        int32_t icellX = FastFloor(Location.x) >> 12;
        int32_t icellY = FastFloor(Location.y) >> 12;
        uint32_t uiKey = static_cast<uint16_t>(icellY) | (static_cast<int16_t>(icellX) << 16);
        arpCell = arpWorld->GetCellFromKey(uiKey);
    }
    if (arpCell && (static_cast<uint8_t>(arpCell->iFormFlags >> 13) & 1)) {
        arpWorld = arpCell->IsInteriorCell() ? 0 : arpCell->pWorldSpace;
    }
    return bresult;
}
}   // namespace ns_ReferenceInitialData_GetLocationCellAndWorld

// @f4 0x140ceaa00  game/savegame/BGSSaveLoadInitialData.cpp:152
namespace ns_ReferenceInitialData_GetOriginalLocationCellAndWorld {
char* TESForm_GetFormByNumericID(uint32_t);
bool GetLocationCellOrWorld_TESForm_TESObjectCELL(char*, char*, char*);
char* TESWorldSpace_GetCellFromKey(char*, uint32_t, uint16_t);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
bool ReferenceInitialData_GetOriginalLocationCellAndWorld(char* self, char* arpCell, char* arpWorld)
{
    char* plocation = TESForm_GetFormByNumericID(*reinterpret_cast<uint32_t*>((self + 0x8)));
    bool bresult = GetLocationCellOrWorld_TESForm_TESObjectCELL(plocation, arpCell, arpWorld);
    char* world = *reinterpret_cast<char**>(arpWorld);
    if (world != 0) {
        int16_t value5 = *reinterpret_cast<int16_t*>((self + 0xC));
        uint16_t value6 = *reinterpret_cast<uint16_t*>((self + 0x10));
        uint32_t value7 = value5 << 0x10;
        uint32_t value8 = value7 | value6;
        *reinterpret_cast<char**>(arpCell) = TESWorldSpace_GetCellFromKey(world, value8, value6);
    }
    return bresult;
}
}   // namespace ns_ReferenceInitialData_GetOriginalLocationCellAndWorld

// @f4 0x140ceaa80  game/savegame/BGSSaveLoadInitialData.cpp:167
namespace ns_BGSSaveLoadInitialData_GetInitialDataType_TESForm {


// src: modding community (Buffout 4 PDB)
class BGSSaveLoadInitialData {
public:
    static uint32_t GetInitialDataType(TESForm* form, BGSChangeFlags flags);

    // BGSSaveLoadInitialData::GetInitialDataType(uint,ENUM_FORM_ID,BGSChangeFlags)  // src: modding community (Buffout 4
    // PDB)
    static uint32_t GetInitialDataType(uint32_t formID, ENUM_FORM_ID formType, BGSChangeFlags flags);
};

// The kind of initial data a changed form saves.  src: modding community (Buffout 4 PDB)
uint32_t BGSSaveLoadInitialData::GetInitialDataType(TESForm* apForm, BGSChangeFlags aiChangeFlags)
{
    ENUM_FORM_ID formType = static_cast<ENUM_FORM_ID>(apForm->cFormType);
    return GetInitialDataType(apForm->iFormID, formType, aiChangeFlags);
}
}   // namespace ns_BGSSaveLoadInitialData_GetInitialDataType_TESForm

// @f4 0x140ceaaa0  game/savegame/BGSSaveLoadInitialData.cpp:177
namespace ns_BGSSaveLoadInitialData_GetInitialDataType_uint {
// src: PC_PDB_2019 0x140ceaaa0
// Picks which initial-data payload type a form/change-flags pair needs.

enum ENUM_FORM_ID {
	CELL_ID = 0x3f
};

enum INITIAL_DATA_TYPE {
	INITIAL_DATA_NONE = 0,
	INITIAL_DATA_EXTERIOR_CELL_CHAR = 1,
	INITIAL_DATA_EXTERIOR_CELL_SHORT = 2,
	INITIAL_DATA_INTERIOR_CELL = 3,
	INITIAL_DATA_REFERENCE_LOCATION = 4,
	INITIAL_DATA_CREATED_REFERENCE = 5,
	INITIAL_DATA_MOVED_REFERENCE = 6
};

class BGSChangeFlags {
public:
	unsigned int iFlags;

	bool CheckFlags(unsigned int auiMask) const
	{
		return (iFlags & auiMask) != 0;
	}

	bool TestBit(unsigned int auiBit) const
	{
		return ((iFlags >> auiBit) & 1) != 0;
	}
};

class TESObjectREFR {
public:
	static bool IsReferenceFormType(ENUM_FORM_ID aeFormType);
};

class TESDataHandler {
public:
	bool IsFormIDCreated(unsigned int aiFormID);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class BGSSaveLoadInitialData {
public:
	static INITIAL_DATA_TYPE GetInitialDataType(
		unsigned int aiFormID,
		ENUM_FORM_ID aeFormType,
		BGSChangeFlags aiChangeFlags);
};

INITIAL_DATA_TYPE BGSSaveLoadInitialData::GetInitialDataType(
	unsigned int aiFormID,
	ENUM_FORM_ID aeFormType,
	BGSChangeFlags aiChangeFlags)
{
	if (TESObjectREFR::IsReferenceFormType(aeFormType)) {
		if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(aiFormID)) {
			return INITIAL_DATA_CREATED_REFERENCE;
		} else if (aiChangeFlags.CheckFlags(0x2000008)) {
			return INITIAL_DATA_MOVED_REFERENCE;
		} else if (aiChangeFlags.CheckFlags(6)) {
			return INITIAL_DATA_REFERENCE_LOCATION;
		}
	} else if (aeFormType == CELL_ID && aiChangeFlags.TestBit(30)) {
		if (aiChangeFlags.TestBit(29)) {
			return INITIAL_DATA_EXTERIOR_CELL_CHAR;
		} else if (aiChangeFlags.TestBit(28)) {
			return INITIAL_DATA_EXTERIOR_CELL_SHORT;
		} else {
			return INITIAL_DATA_INTERIOR_CELL;
		}
	}
	return INITIAL_DATA_NONE;
}
}   // namespace ns_BGSSaveLoadInitialData_GetInitialDataType_uint

// @f4 0x140ceab70  game/savegame/BGSSaveLoadInitialData.cpp:208
extern "C" {
    extern uint8_t BGSSaveLoadInitialData_iInitialDataTypeData[];
}

uint8_t BGSSaveLoadInitialData_GetInitialDataTypeDataSize(int32_t aeType) {
    int64_t offset = static_cast<int64_t>(aeType);
    offset += (offset * 2);
    return BGSSaveLoadInitialData_iInitialDataTypeData[offset];
}

// @f4 0x140ceab90  game/savegame/BGSSaveLoadInitialData.cpp:224
namespace ns_BGSSaveLoadInitialData_LoadInitialDataStruct_BGSSaveLoadFile {
// src: PC_PDB_2019 0x140ceab90
// Reads (and optionally decompresses) an initial-data blob from a save file, then dispatches it.

enum INITIAL_DATA_TYPE {
	INITIAL_DATA_NONE = 0
};

struct InitialDataTypeData {
	unsigned char ucDataSize;
	unsigned char bRefType;
	unsigned char bCellType;
};


class ScrapHeap {
public:
	void* Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment);
	void Deallocate(void* apMem);
};

class BGSSaveLoadInitialData;

class MemoryManager {
public:
	ScrapHeap* GetThreadScrapHeap();

protected:
	static void UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
	friend class BGSSaveLoadInitialData;
};

namespace BGSSaveLoadUtilities {
bool DecompressBuffer(
	void* apInputBuffer,
	unsigned int auiInputBufferSize,
	void* apOutputBuffer,
	unsigned int auiOutputBufferSize,
	bool abPartial);
}

class BGSSaveLoadInitialData {
public:
	static unsigned int LoadInitialDataStruct(
		BGSSaveLoadFile* apFile,
		unsigned int auiCompressedSize,
		INITIAL_DATA_TYPE aeType,
		void* apInitialDataBuffer);
	static unsigned int LoadInitialDataStruct(
		char* apBuffer,
		INITIAL_DATA_TYPE aeType,
		void* apInitialDataBuffer);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;
extern unsigned MemoryManager_Instance_uiinitFence_global;
extern InitialDataTypeData BGSSaveLoadInitialData_iInitialDataTypeData_global[];

unsigned int BGSSaveLoadInitialData::LoadInitialDataStruct(
	BGSSaveLoadFile* apFile,
	unsigned int auiCompressedSize,
	INITIAL_DATA_TYPE aeType,
	void* apInitialDataBuffer)
{
	char pbuffer[0x80];
	struct CompressedBuffer {
		char stack[0x1000];
		char* pData;
	} compressedBuffer;

	if (aeType == INITIAL_DATA_NONE) {
		return 0;
	}

	unsigned int uiDataSize = BGSSaveLoadInitialData_iInitialDataTypeData_global[aeType].ucDataSize;
	unsigned int uisize = uiDataSize;

	if (auiCompressedSize != 0) {
		if (auiCompressedSize > 0x1000) {
			if (MemoryManager_Instance_uiinitFence_global != 2) {
				MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
			}
			compressedBuffer.pData = static_cast<char*>(
				MemoryManager_Instance_cbuffer_global.GetThreadScrapHeap()->Allocate(auiCompressedSize, 8));
		} else {
			compressedBuffer.pData = compressedBuffer.stack;
		}

		apFile->Read(compressedBuffer.pData, auiCompressedSize);
		BGSSaveLoadUtilities::DecompressBuffer(
			compressedBuffer.pData,
			auiCompressedSize,
			pbuffer,
			uiDataSize,
			true);
		uisize = auiCompressedSize;

		if (compressedBuffer.pData != compressedBuffer.stack) {
			if (MemoryManager_Instance_uiinitFence_global != 2) {
				MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
			}
			MemoryManager_Instance_cbuffer_global.GetThreadScrapHeap()->Deallocate(compressedBuffer.pData);
		}
	} else {
		apFile->Read(pbuffer, uiDataSize);
	}

	LoadInitialDataStruct(pbuffer, aeType, apInitialDataBuffer);
	return uisize;
}
}   // namespace ns_BGSSaveLoadInitialData_LoadInitialDataStruct_BGSSaveLoadFile

// @f4 0x140cead00  game/savegame/BGSSaveLoadInitialData.cpp:255
namespace ns_BGSSaveLoadInitialData_LoadInitialDataStruct_BGSLoadFormBuffer {
extern uint8_t BGSSaveLoadInitialData_iInitialDataTypeData[];
void BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BGSSaveLoadInitialData_LoadInitialDataStruct_char(uint64_t, uint32_t, uint64_t);

uint64_t BGSSaveLoadInitialData_LoadInitialDataStruct_BGSLoadFormBuffer(uint64_t apLoadGameBuffer,int aeType,uint64_t apInitialDataBuffer)

{
  uint8_t pbuffer [128];

  if (aeType == INITIAL_DATA_NONE) {
    return 0;
  }
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer,(uint64_t)(pbuffer),(uint64_t)(*(uint8_t *)((int64_t)aeType * 3 + reinterpret_cast<uintptr_t>(BGSSaveLoadInitialData_iInitialDataTypeData))),(uint64_t)(1));
  uint64_t value1 = BGSSaveLoadInitialData_LoadInitialDataStruct_char((uint64_t)(pbuffer),(uint32_t)(aeType),apInitialDataBuffer);
  return value1;
}
}   // namespace ns_BGSSaveLoadInitialData_LoadInitialDataStruct_BGSLoadFormBuffer

// @f4 0x140cead80  game/savegame/BGSSaveLoadInitialData.cpp:271
extern uint8_t BGSSaveLoadInitialData_iInitialDataTypeData[];
void BGSUnloadedFormBuffer_CopyData(uint64_t, uint64_t, uint64_t);
uint64_t BGSSaveLoadInitialData_LoadInitialDataStruct_char(uint64_t, uint32_t, uint64_t);

uint64_t BGSSaveLoadInitialData_LoadInitialDataStruct_BGSUnloadedFormBuffer(uint64_t arUnloadedFormBuffer,int aeType,uint64_t apInitialDataBuffer)

{
  uint8_t pbuffer [128];

  if (aeType == 0) {
    return 0;
  }
  BGSUnloadedFormBuffer_CopyData(arUnloadedFormBuffer,(uint64_t)(pbuffer),(uint64_t)(*(uint8_t *)((int64_t)aeType * 3 + reinterpret_cast<uintptr_t>(BGSSaveLoadInitialData_iInitialDataTypeData))));
  uint64_t value1 = BGSSaveLoadInitialData_LoadInitialDataStruct_char((uint64_t)(pbuffer),(uint32_t)(aeType),apInitialDataBuffer);
  return value1;
}

// @f4 0x140ceadf0  game/savegame/BGSSaveLoadInitialData.cpp:289
namespace ns_BGSSaveLoadInitialData_LoadInitialDataStruct_char {
struct RecordFormat {
  unsigned char size;
  unsigned char hasTransform;
  unsigned char hasIndex;
};
extern RecordFormat BGSSaveLoadInitialData_iInitialDataTypeData[];

struct ReferenceTable {
  unsigned BGSSaveLoadFormIDMap_GetFormID(unsigned index);
};
struct ReferenceManager {
  char state[0x30];
  ReferenceTable table;
};
extern ReferenceManager *pSaveLoadGame;

#pragma pack(push, 1)
struct PackedReference {
  unsigned char bytes[3];
  PackedReference() {
    bytes[0] = 0;
    bytes[1] = 0;
    bytes[2] = 0;
  }
};
struct RecordPoint {
  float x, y, z;
  RecordPoint &operator=(const RecordPoint &p) {
    memcpy(this, &p, sizeof(*this));
    return *this;
  }
};
struct ShortRecord {
  unsigned short index;
  signed char x, y;
  int value;
};
struct WideRecord {
  unsigned short index;
  short x, y;
  int value;
};
struct TransformRecord {
  PackedReference reference;
  RecordPoint position, rotation;
};
struct AttachedRecord {
  TransformRecord transform;
  unsigned char flags;
  PackedReference parent;
};
struct GridRecord {
  TransformRecord transform;
  PackedReference grid;
  short x, y;
};
#pragma pack(pop)
extern unsigned BGSNumericIDIndex_GetNumericID(const PackedReference *);
struct DecodedCell {
  unsigned reference;
  int gridX, gridY, value;
};
struct DecodedRecord {
  unsigned reference, parent, grid;
  int x, y;
  RecordPoint position, rotation;
  unsigned char flags;
};

unsigned BGSSaveLoadInitialData_LoadInitialDataStruct_char(const void *apBuffer, int type, void *apInitialDataBuffer) {

  const unsigned isize = BGSSaveLoadInitialData_iInitialDataTypeData[type].size;
  switch (type) {
  case 1: {
    DecodedCell *out = static_cast<DecodedCell *>(apInitialDataBuffer);
    ShortRecord r;
    memcpy(&r, apBuffer, isize);
    out->gridX = r.x;
    out->gridY = r.y;
    out->value = r.value;
    ReferenceTable &refs = pSaveLoadGame->table;
    out->reference = refs.BGSSaveLoadFormIDMap_GetFormID(r.index);
    break;
  }
  case 2: {
    DecodedCell *out = static_cast<DecodedCell *>(apInitialDataBuffer);
    WideRecord r;
    memcpy(&r, apBuffer, isize);
    out->gridX = r.x;
    out->gridY = r.y;
    out->value = r.value;
    ReferenceTable &refs = pSaveLoadGame->table;
    out->reference = refs.BGSSaveLoadFormIDMap_GetFormID(r.index);
    break;
  }
  case 3: {
    DecodedCell *out = static_cast<DecodedCell *>(apInitialDataBuffer);
    int value;
    memcpy(&value, apBuffer, isize);
    out->gridX = 0;
    out->value = value;
    out->gridY = 0;
    out->reference = 0;
    break;
  }
  case 4: {
    DecodedRecord *out = static_cast<DecodedRecord *>(apInitialDataBuffer);
    TransformRecord r;
    memcpy(&r, apBuffer, isize);
    out->reference = BGSNumericIDIndex_GetNumericID(&r.reference);
    out->parent = 0;
    out->grid = 0;
    out->x = 0;
    out->y = 0;
    out->position = r.position;
    out->rotation = r.rotation;
    out->flags = 0;
    break;
  }
  case 5: {
    DecodedRecord *out = static_cast<DecodedRecord *>(apInitialDataBuffer);
    AttachedRecord r;
    memcpy(&r, apBuffer, isize);
    out->reference = BGSNumericIDIndex_GetNumericID(&r.transform.reference);
    out->parent = BGSNumericIDIndex_GetNumericID(&r.parent);
    out->grid = 0;
    out->x = 0;
    out->y = 0;
    out->position = r.transform.position;
    out->rotation = r.transform.rotation;
    out->flags = r.flags;
    break;
  }
  case 6: {
    DecodedRecord *out = static_cast<DecodedRecord *>(apInitialDataBuffer);
    GridRecord r;
    memcpy(&r, apBuffer, isize);
    out->reference = BGSNumericIDIndex_GetNumericID(&r.transform.reference);
    out->parent = 0;
    out->grid = BGSNumericIDIndex_GetNumericID(&r.grid);
    out->x = r.x;
    out->y = r.y;
    out->position = r.transform.position;
    out->rotation = r.transform.rotation;
    out->flags = 0;
    break;
  }
  }
  return BGSSaveLoadInitialData_iInitialDataTypeData[type].size;
}
}   // namespace ns_BGSSaveLoadInitialData_LoadInitialDataStruct_char

// @f4 0x140ceb030  game/savegame/BGSSaveLoadInitialData.cpp:371
namespace ns_BGSSaveLoadInitialData_SaveInitialData {
class TESObjectREFR;
class BGSChangeFlags {
public:
  int iFlags;
  bool GetFlag(unsigned bit) const {
    return (static_cast<unsigned>(iFlags) >> bit) & 1;
  }
};
enum INITIAL_DATA_TYPE {
  INITIAL_DATA_NONE,
  INITIAL_DATA_EXTERIOR_CELL_CHAR,
  INITIAL_DATA_EXTERIOR_CELL_SHORT,
  INITIAL_DATA_INTERIOR_CELL,
  INITIAL_DATA_REFERENCE_LOCATION,
  INITIAL_DATA_CREATED_REFERENCE,
  INITIAL_DATA_MOVED_REFERENCE
};
class TESFileArray;
class TESForm {
public:
  virtual void FormMethod0();
  virtual void FormMethod1();
  virtual void FormMethod2();
  virtual void FormMethod3();
  virtual void FormMethod4();
  virtual void FormMethod5();
  virtual void FormMethod6();
  virtual void FormMethod7();
  virtual void FormMethod8();
  virtual void FormMethod9();
  virtual void FormMethod10();
  virtual void FormMethod11();
  virtual void FormMethod12();
  virtual void FormMethod13();
  virtual void FormMethod14();
  virtual void FormMethod15();
  virtual void FormMethod16();
  virtual void FormMethod17();
  virtual void FormMethod18();
  virtual void FormMethod19();
  virtual void FormMethod20();
  virtual void FormMethod21();
  virtual void FormMethod22();
  virtual void FormMethod23();
  virtual void FormMethod24();
  virtual void FormMethod25();
  virtual void FormMethod26();
  virtual void FormMethod27();
  virtual void FormMethod28();
  virtual void FormMethod29();
  virtual void FormMethod30();
  virtual void FormMethod31();
  virtual void FormMethod32();
  virtual void FormMethod33();
  virtual void FormMethod34();
  virtual void FormMethod35();
  virtual void FormMethod36();
  virtual void FormMethod37();
  virtual void FormMethod38();
  virtual void FormMethod39();
  virtual void FormMethod40();
  virtual void FormMethod41();
  virtual void FormMethod42();
  virtual void FormMethod43();
  virtual void FormMethod44();
  virtual void FormMethod45();
  virtual void FormMethod46();
  virtual void FormMethod47();
  virtual void FormMethod48();
  virtual void FormMethod49();
  virtual void FormMethod50();
  virtual TESObjectREFR *AsReference();
  virtual void FormMethod52();
  virtual void FormMethod53();
  virtual void FormMethod54();
  virtual void FormMethod55();
  virtual void FormMethod56();
  virtual void FormMethod57();
  virtual const char *GetFormEditorID() const;
  virtual void FormMethod59();
  virtual void FormMethod60();
  virtual void FormMethod61();
  virtual void FormMethod62();
  virtual void FormMethod63();
  virtual void FormMethod64();
  virtual void FormMethod65();
  virtual void FormMethod66();
  virtual void FormMethod67();
  virtual void FormMethod68();
  virtual void FormMethod69();
  virtual void FormMethod70();
  virtual void FormMethod71();
  virtual void FormMethod72();
  virtual void FormMethod73();
  TESFileArray* SourceFiles;
  unsigned iFormFlags;
  unsigned iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
  bool GetFormFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
  ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)cFormType; }
  unsigned GetFormID() const { return iFormID; }
  static TESForm *GetFormByNumericID(unsigned aiSearchID);
  void SetInGameFormFlags(unsigned short ausFlags, bool abBool);
};

class TESObjectCELL : public TESForm {
public:
  char cellData[0x20];
  unsigned char cCellFlags;
  char cellState[0x87];
  TESForm *pWorldSpace;
  TESForm *GetWorldSpace() const { return cCellFlags & 1 ? 0 : pWorldSpace; }
};
struct LOADED_REF_DATA {
  char state[0x20];
  unsigned char flags;
  bool HasHavok() const { return flags & 1; }
};
class BGSInventoryList;
class TESObjectREFR : public TESForm {
public:
  virtual void RefMethod74();
  virtual void RefMethod75();
  virtual void RefMethod76();
  virtual bool GetEditorLocation(NiPoint3 &, NiPoint3 &, TESForm *&, void *);
  virtual void RefMethod78();
  virtual void RefMethod79();
  virtual void Update3DPosition(bool abWarp);
  virtual void RefMethod81();
  virtual void RefMethod82();
  virtual void RefMethod83();
  virtual void RefMethod84();
  virtual void RefMethod85();
  virtual void RefMethod86();
  virtual void RefMethod87();
  virtual void RefMethod88();
  virtual void RefMethod89();
  virtual void RefMethod90();
  virtual void RefMethod91();
  virtual void RefMethod92();
  virtual void RefMethod93();
  virtual void RefMethod94();
  virtual void RefMethod95();
  virtual void RefMethod96();
  virtual void RefMethod97();
  virtual void RefMethod98();
  virtual void RefMethod99();
  virtual void RefMethod100();
  virtual void RefMethod101();
  virtual void RefMethod102();
  virtual void RefMethod103();
  virtual void RefMethod104();
  virtual void RefMethod105();
  virtual void RefMethod106();
  virtual void RefMethod107();
  virtual void RefMethod108();
  virtual void RefMethod109();
  virtual void RefMethod110();
  virtual void RefMethod111();
  virtual void RefMethod112();
  virtual void RefMethod113();
  virtual void RefMethod114();
  virtual void RefMethod115();
  virtual void RefMethod116();
  virtual void RefMethod117();
  virtual void RefMethod118();
  virtual void RefMethod119();
  virtual void RefMethod120();
  virtual void RefMethod121();
  virtual void RefMethod122();
  virtual void RefMethod123();
  virtual void RefMethod124();
  virtual void RefMethod125();
  virtual void RefMethod126();
  virtual void RefMethod127();
  virtual void RefMethod128();
  virtual void RefMethod129();
  virtual void RefMethod130();
  virtual void RefMethod131();
  virtual void RefMethod132();
  virtual void RefMethod133();
  virtual void RefMethod134();
  virtual void RefMethod135();
  virtual void Set3D(NiAVObject *apObject, bool abQueue3DTasks);
  virtual void RefMethod137();
  virtual void RefMethod138();
  virtual void RefMethod139();
  virtual NiAVObject *Get3D() const;

  char referenceData[0xa0];
  NiPoint3 Angle;
  unsigned angleAlignment;
  NiPoint3 INITIAL_DATA_REFERENCE_LOCATION;
  unsigned locAlignment;
  TESForm *data_pObjectReference;
  void *renderState;
  LOADED_REF_DATA *pLoadedData;
  BGSInventoryList* pInventoryList;
  ExtraDataList *spExtraList;
};
class BGSSaveGameBuffer {
public:
  void *vtable;
  unsigned char *pBuffer;
  unsigned uiBufferSize, uiPosition;
  void SaveDataEndian(const void *, unsigned, unsigned, unsigned);
  void EnsureCapacity(unsigned end) {
    if (end > uiBufferSize)
      ExpandBuffer(end);
  }

protected:
  void ExpandBuffer(unsigned);

public:
  template <class T> void SaveSimpleData(T value) {
    unsigned end = uiPosition + sizeof(T);
    EnsureCapacity(end);
    *(pBuffer + uiPosition) = value;
    uiPosition = end;
  }
  void SaveData(const unsigned char *data, unsigned count,
                unsigned metadata = 0) {
    if (count == 1)
      SaveSimpleData(*data);
    else
      SaveDataEndian(data, count, 1, metadata);
  }
  unsigned StartVariableSizedValue();
  void SaveVariableSizedValue(unsigned, unsigned);
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
  char fileData[8];
  unsigned char Header_cVersion;
};
class BGSSaveLoadFormIDMap {
public:
  unsigned AddFormID(unsigned);
  unsigned AddForm(const TESForm *form) { return AddFormID(form->GetFormID()); }
};
class BGSSaveLoadGame {
public:
  char saveState[0x30];
  BGSSaveLoadFormIDMap WorldspaceFormIDMap;
};
extern BGSSaveLoadGame *pSaveLoadGame;
class BGSLoadGameSubBuffer {
public:
  void *Buffer;
  void SaveGame(BGSSaveGameBuffer *);
};
#pragma pack(push, 1)
class BGSNumericIDIndex {
public:
  unsigned char cData1, cData2, cData3;
  BGSNumericIDIndex() : cData1(0), cData2(0), cData3(0) {}
  void SetNumericID(unsigned);
};
template <class T> struct ExteriorCellData {
  unsigned short world;
  T x, y;
  unsigned detach;
};
struct ReferenceLocationInitialData {
  BGSNumericIDIndex LocationIDIndex;
  NiPoint3 INITIAL_DATA_REFERENCE_LOCATION, Angle;
};
struct CreatedReferenceInitialData : ReferenceLocationInitialData {
  unsigned char cCreatedReferenceFlags;
  BGSNumericIDIndex BoundIDIndex;
};
struct MovedReferenceInitialData : ReferenceLocationInitialData {
  BGSNumericIDIndex OriginalLocationIDIndex;
  short sOriginalCellX, sOriginalCellY;
};
#pragma pack(pop)
extern int TESObjectCELL_GetDataX(TESObjectCELL const *);
extern int TESObjectCELL_GetDataY(TESObjectCELL const *);
extern unsigned TESObjectCELL_GetDetachTime(TESObjectCELL *);
extern TESForm *GetSaveLocationFormForRef_TESObjectREFR(TESObjectREFR *);
extern TESForm *TESObjectREFR_GetOriginalObjectReference(TESObjectREFR const *);
extern bool TESObjectREFR_GetRefPersists(TESObjectREFR const *);
extern bool TESObjectREFR_GetPermanentlyPersistent(TESObjectREFR const *);
extern int WorldToCellCoord(float);
extern bool TESObjectREFR_CanBeMoved(TESObjectREFR *);
extern void SaveGameWarning(const char *, ...);
extern BGSLoadGameSubBuffer const &ExtraDataList_GetSavedHavokData(ExtraDataList const *);
extern void TESObjectREFR_SaveHavokData(TESObjectREFR *, BGSSaveFormBuffer *);
class BGSSaveLoadInitialData {
public:
  static INITIAL_DATA_TYPE GetInitialDataType(unsigned, ENUM_FORM_ID,
                                              BGSChangeFlags);
  static INITIAL_DATA_TYPE SaveInitialData(BGSSaveFormBuffer *, TESForm *,
                                           BGSChangeFlags);
};
// src: PC_PDB_2019 0x140ceb030
INITIAL_DATA_TYPE
BGSSaveLoadInitialData::SaveInitialData(BGSSaveFormBuffer *apSaveGameBuffer,
                                        TESForm *apForm,
                                        BGSChangeFlags aiChangeFlags) {
  INITIAL_DATA_TYPE eType = GetInitialDataType(
      apForm->GetFormID(), apForm->GetFormType(), aiChangeFlags);

  switch (eType) {
  case INITIAL_DATA_EXTERIOR_CELL_CHAR: {
    TESObjectCELL *cell = static_cast<TESObjectCELL *>(apForm);
    ExteriorCellData<signed char> exteriorCellDataChar;
    exteriorCellDataChar.world =
        (unsigned short)pSaveLoadGame->WorldspaceFormIDMap.AddForm(
            cell->GetWorldSpace());
    exteriorCellDataChar.x = (signed char)TESObjectCELL_GetDataX(cell);
    exteriorCellDataChar.y = (signed char)TESObjectCELL_GetDataY(cell);
    exteriorCellDataChar.detach = TESObjectCELL_GetDetachTime(cell);
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&exteriorCellDataChar),
        sizeof(exteriorCellDataChar));
    break;
  }
  case INITIAL_DATA_EXTERIOR_CELL_SHORT: {
    TESObjectCELL *cell = static_cast<TESObjectCELL *>(apForm);
    ExteriorCellData<short> exteriorCellDataShort;
    exteriorCellDataShort.world =
        (unsigned short)pSaveLoadGame->WorldspaceFormIDMap.AddForm(
            cell->GetWorldSpace());
    exteriorCellDataShort.x = (short)TESObjectCELL_GetDataX(cell);
    exteriorCellDataShort.y = (short)TESObjectCELL_GetDataY(cell);
    exteriorCellDataShort.detach = TESObjectCELL_GetDetachTime(cell);
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&exteriorCellDataShort),
        sizeof(exteriorCellDataShort));
    break;
  }
  case INITIAL_DATA_INTERIOR_CELL: {
    TESObjectCELL *cell = static_cast<TESObjectCELL *>(apForm);
    unsigned interiorCellData = TESObjectCELL_GetDetachTime(cell);
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&interiorCellData),
        sizeof(interiorCellData));
    break;
  }
  case INITIAL_DATA_REFERENCE_LOCATION: {
    TESObjectREFR *ref = static_cast<TESObjectREFR *>(apForm);
    TESForm *plocation = GetSaveLocationFormForRef_TESObjectREFR(ref);
    ReferenceLocationInitialData refLocationData;
    refLocationData.LocationIDIndex.SetNumericID(plocation->iFormID);
    refLocationData.INITIAL_DATA_REFERENCE_LOCATION = ref->INITIAL_DATA_REFERENCE_LOCATION;
    refLocationData.Angle = ref->Angle;
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&refLocationData),
        sizeof(refLocationData));
    break;
  }
  case INITIAL_DATA_CREATED_REFERENCE: {
    TESObjectREFR *ref = static_cast<TESObjectREFR *>(apForm);
    TESForm *plocation = GetSaveLocationFormForRef_TESObjectREFR(ref);
    CreatedReferenceInitialData createdRefData;
    createdRefData.LocationIDIndex.SetNumericID(plocation->iFormID);
    createdRefData.INITIAL_DATA_REFERENCE_LOCATION = ref->INITIAL_DATA_REFERENCE_LOCATION;
    createdRefData.Angle = ref->Angle;
    createdRefData.BoundIDIndex.SetNumericID(TESObjectREFR_GetOriginalObjectReference(ref)->iFormID);
    createdRefData.cCreatedReferenceFlags = 1;
    if (TESObjectREFR_GetRefPersists(ref)) {
      createdRefData.cCreatedReferenceFlags |= 2;
      if (TESObjectREFR_GetPermanentlyPersistent(ref))
        createdRefData.cCreatedReferenceFlags |= 8;
    }
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&createdRefData),
        sizeof(createdRefData));
    break;
  }
  case INITIAL_DATA_MOVED_REFERENCE: {
    TESObjectREFR *ref = static_cast<TESObjectREFR *>(apForm);
    TESForm *plocation = GetSaveLocationFormForRef_TESObjectREFR(ref);
    MovedReferenceInitialData movedRefData;
    movedRefData.LocationIDIndex.SetNumericID(plocation->iFormID);
    movedRefData.INITIAL_DATA_REFERENCE_LOCATION = ref->INITIAL_DATA_REFERENCE_LOCATION;
    movedRefData.Angle = ref->Angle;
    NiPoint3 editorLoc, editorAngle;
    TESForm *peditorLocationForm = 0;
    if (ref->GetEditorLocation(editorLoc, editorAngle, peditorLocationForm,
                               0)) {
      movedRefData.OriginalLocationIDIndex.SetNumericID(peditorLocationForm->iFormID);
      movedRefData.sOriginalCellX = (short)WorldToCellCoord(editorLoc.x);
      movedRefData.sOriginalCellY = (short)WorldToCellCoord(editorLoc.y);
    } else {
      movedRefData.sOriginalCellX = 0;
      movedRefData.sOriginalCellY = 0;
      TESForm *baseObject = ref->data_pObjectReference;
      unsigned refID = ref->GetFormID();
      unsigned baseID = baseObject->GetFormID();
      SaveGameWarning("Could not get editor location for reference '%s' (%08X) of type '%s' (%08X), %s", ref->GetFormEditorID(), refID,
                      baseObject->GetFormEditorID(), baseID,
                      TESObjectREFR_CanBeMoved(ref) ? "true" : "false");
    }
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&movedRefData),
        sizeof(movedRefData));
    break;
  }
  }
  TESObjectREFR *ref = apForm->AsReference();
  if (ref && aiChangeFlags.GetFlag(2)) {
    BGSLoadGameSubBuffer savedHavokData = ExtraDataList_GetSavedHavokData(ref->spExtraList);
    if ((ref->Get3D() &&
         (ref->pLoadedData ? ref->pLoadedData->HasHavok() : false)) ||
        !savedHavokData.Buffer) {
      unsigned char ucversion = apSaveGameBuffer->Header_cVersion;
      apSaveGameBuffer->SaveData(&ucversion, 1);
      unsigned isizePosition = apSaveGameBuffer->StartVariableSizedValue();
      unsigned iposition1 = apSaveGameBuffer->uiPosition;
      TESObjectREFR_SaveHavokData(ref, apSaveGameBuffer);
      apSaveGameBuffer->SaveVariableSizedValue(
          apSaveGameBuffer->uiPosition - iposition1, isizePosition);
    } else
      savedHavokData.SaveGame(apSaveGameBuffer);
  }
  return eType;
}
}   // namespace ns_BGSSaveLoadInitialData_SaveInitialData

// @f4 0x140cebf80  game/savegame/BGSSaveLoadInitialData.cpp:41
namespace ns_GetSaveLocationFormForRef {
// src: reasoned (field offset only)
class TESForm {
public:
    bool GetFlag13() const { return (formFlags >> 13) & 1; }  // src: reasoned

    char pad[0x10];
    uint32_t formFlags;
};

class TESWorldSpace : public TESForm {
};

class TESObjectCELL : public TESForm {
};

// src: PC_PDB_2019 0x140cebf80
class TESObjectREFR {
public:
    TESWorldSpace* GetWorldspace();

    char pad[0xb8];
    TESObjectCELL* pParentCell;
};

namespace {

// src: PC_PDB_2019 0x140cebf80
TESForm* GetSaveLocationFormForRef(TESObjectREFR* apRef)
{
    if (apRef) {
        TESWorldSpace* worldSpace = apRef->GetWorldspace();
        TESObjectCELL* cell = apRef->pParentCell;
        if (worldSpace) {
            if (!cell)
                return worldSpace;
            if (!cell->GetFlag13())
                return worldSpace;
        }
        return cell;
    }
    return NULL;
}

}
}   // namespace ns_GetSaveLocationFormForRef

// @f4 0x140cebff0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadInitialData_lambda_1ca5882a_operator_call {
struct Resource;
struct ResourceCache;

struct ResourceManager
{
    ResourceCache* Cache()
    {
        return reinterpret_cast<ResourceCache*>(reinterpret_cast<char*>(this) + 0x200);
    }
};

struct RequestPriority
{
    uint32_t value;
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(ResourceCache* cache, Resource* resource, uint32_t priority);

bool BGSSaveLoadInitialData_lambda_1ca5882a_operator_call(const RequestPriority& priority, Resource* const& aHandle)
{
    Resource* resource = aHandle;
    if (resource)
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->Cache(), resource, priority.value);
    return false;
}
}   // namespace ns_BGSSaveLoadInitialData_lambda_1ca5882a_operator_call

// @f4 0x140cec070  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadInitialData_lambda_23f73547_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadInitialData_lambda_23f73547_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadInitialData_lambda_23f73547_operator_call

// @f4 0x140cec140  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSSaveLoadInitialData_lambda_f7ef9679_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}

// @f4 0x140cec160  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadInitialData_lambda_f7ef9679_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSSaveLoadInitialData_lambda_f7ef9679_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSSaveLoadInitialData_lambda_f7ef9679_helper_func_cdecl

// @f4 0x140cec1b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadInitialData_lambda_73d13b16_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSSaveLoadInitialData_lambda_73d13b16_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSSaveLoadInitialData_lambda_73d13b16_operator_call

// @f4 0x140cec200  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadInitialData_lambda_73d13b16_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x142a9cd30  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSSaveLoadInitialData {
extern float DEG_1_BGSSaveLoadInitialData;
extern float DEG_15_BGSSaveLoadInitialData;

void init_DEG_15_BGSSaveLoadInitialData()
{
	DEG_15_BGSSaveLoadInitialData = 15.0f * DEG_1_BGSSaveLoadInitialData;
}
}   // namespace ns_init_DEG_15_BGSSaveLoadInitialData

// @f4 0x142a9cd50  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSSaveLoadInitialData;
extern float DEG_1_BGSSaveLoadInitialData;

void init_DEG_1_BGSSaveLoadInitialData()
{
    DEG_1_BGSSaveLoadInitialData = DEG_TO_RAD_BGSSaveLoadInitialData;
}

// @f4 0x142a9cd70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSSaveLoadInitialData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSaveLoadInitialData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSaveLoadInitialData, 0);
}

// @f4 0x142a9cd80  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSSaveLoadInitialData;
extern float fBS2HkScaleSC_BGSSaveLoadInitialData;

void init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadInitialData()
{
    fBS2HkScaleSC_BGSSaveLoadInitialData = 1.0f / fHk2BSScaleSC_BGSSaveLoadInitialData;
}

// @f4 0x142a9cda0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadInitialData {
extern float DEG_15_BGSSaveLoadInitialData;
extern float fMaxAngleToConsiderForwardC_BGSSaveLoadInitialData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadInitialData()
{
    fMaxAngleToConsiderForwardC_BGSSaveLoadInitialData = DEG_15_BGSSaveLoadInitialData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadInitialData

// @f4 0x142a9cdc0  bspathfinding/MovementDefines.h:205
extern float DEG_1_BGSSaveLoadInitialData;
extern float fSmallAngleS_BGSSaveLoadInitialData;

void init_Movement_Constants_fSmallAngleS_BGSSaveLoadInitialData()
{
    fSmallAngleS_BGSSaveLoadInitialData = DEG_1_BGSSaveLoadInitialData;
}

// @f4 0x142a9cde0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadInitialData {
extern float DEG_1_BGSSaveLoadInitialData;
extern float fSmallAngleSpeedS_BGSSaveLoadInitialData;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadInitialData()
{
    fSmallAngleSpeedS_BGSSaveLoadInitialData = DEG_1_BGSSaveLoadInitialData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadInitialData

// @f4 0x142a9ce00  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BGSSaveLoadInitialData;
extern float vBS2HkScaleSC_BGSSaveLoadInitialData;
extern float vBS2HkScaleSC_m128_f32_1_BGSSaveLoadInitialData;
extern float vBS2HkScaleSC_m128_f32_2_BGSSaveLoadInitialData;

void init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadInitialData()
{
	vBS2HkScaleSC_BGSSaveLoadInitialData = fBS2HkScaleSC_BGSSaveLoadInitialData;
	vBS2HkScaleSC_m128_f32_1_BGSSaveLoadInitialData = fBS2HkScaleSC_BGSSaveLoadInitialData;
	vBS2HkScaleSC_m128_f32_2_BGSSaveLoadInitialData = fBS2HkScaleSC_BGSSaveLoadInitialData;
}

// @f4 0x142a9ce30  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadInitialData {
extern float fHk2BSScaleSC_BGSSaveLoadInitialData;
extern float vHk2BSScaleSC_BGSSaveLoadInitialData;
extern float vHk2BSScaleSC_m128_f32_1_BGSSaveLoadInitialData;
extern float vHk2BSScaleSC_m128_f32_2_BGSSaveLoadInitialData;

void init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadInitialData()
{
	vHk2BSScaleSC_BGSSaveLoadInitialData = fHk2BSScaleSC_BGSSaveLoadInitialData;
	vHk2BSScaleSC_m128_f32_1_BGSSaveLoadInitialData = fHk2BSScaleSC_BGSSaveLoadInitialData;
	vHk2BSScaleSC_m128_f32_2_BGSSaveLoadInitialData = fHk2BSScaleSC_BGSSaveLoadInitialData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadInitialData

// @f4 0x142bd8320
extern "C" extern NiPtrElem BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[1 << 21];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = (1 << 21) - 1;
    NiPtrElem* p = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + (1 << 21);
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
