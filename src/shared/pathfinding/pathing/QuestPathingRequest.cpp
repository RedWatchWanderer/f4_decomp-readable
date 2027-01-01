// Functions of shared/pathfinding/pathing/QuestPathingRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include "BSSimpleList.h"
#include <stdint.h>
#include "shared/Factory.h"
#include "shared/FactoryMapEntry.h"
#include "shared/IBSTCreator.h"
#include "shared/Member8_Object.h"
#include "shared/PolymorphicObject.h"
#include "BSPathingLocation.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSPathingRequest.h"
#include "fields/QuestPathingRequest.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "BSTSingletonImplicit.h"
#include "shared/ScatterEntry.h"
#include "types/TeleportPath.h"
#include "enums/BSCRC32.h"
#include "layout/BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingRequest.h"
#include "layout/BSTScatterTableBase_unsigned_int_IPathBuilderFactoryBase.h"

// @f4 0x140288920  shared/pathfinding/pathing/QuestPathingRequest.cpp:33
namespace ns_QuestPathingRequest_ctor {
class QuestPathingRequest;
extern "C" void BSPathingRequest_ctor(void* self);
extern "C" void TeleportPath_ctor(void* self);
extern "C" void TeleportPath_Clear(void* self);
extern "C" void* QuestPathingRequest_vftable;

extern "C" void* QuestPathingRequest_ctor(QuestPathingRequest* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSPathingRequest_ctor(p);
    *reinterpret_cast<void**>(p) = &QuestPathingRequest_vftable;
    TeleportPath_ctor(p + 0x140);
    TeleportPath_Clear(p + 0x140);
    return p;
}
}   // namespace ns_QuestPathingRequest_ctor

// @f4 0x140288970  shared/pathfinding/pathing/QuestPathingRequest.cpp:39
namespace ns_QuestPathingRequest_dtor {

struct QuestPathingRequest
{
	void** pVtable;
	char pad08[0x138];
	TeleportPath TelPath;
};
extern void* QuestPathingRequest_vftable[];
void TeleportPath_dtor(void* apThis);
void BSPathingRequest_dtor(QuestPathingRequest* apThis);

void QuestPathingRequest_dtor(QuestPathingRequest* apThis)
{
	apThis->pVtable = QuestPathingRequest_vftable;
	TeleportPath_dtor(&apThis->TelPath);
	BSPathingRequest_dtor(apThis);
}
}   // namespace ns_QuestPathingRequest_dtor

// @f4 0x1402889b0  shared/pathfinding/pathing/QuestPathingRequest.cpp:44
namespace ns_QuestPathingRequest_GetType {
extern int crc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int QuestPathingRequest_GetType()
{
    if (crc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "QuestPathingRequest", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return crc;
}
}   // namespace ns_QuestPathingRequest_GetType

// @f4 0x1402889f0  shared/pathfinding/pathing/QuestPathingRequest.cpp:51
namespace ns_QuestPathingRequest_GetClassType {
extern int crc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int QuestPathingRequest_GetClassType()
{
    if (crc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "QuestPathingRequest", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return crc;
}
}   // namespace ns_QuestPathingRequest_GetClassType

// @f4 0x140288a30  shared/pathfinding/pathing/QuestPathingRequest.cpp:61
namespace ns_QuestPathingRequest_SetStraightLinePath {
struct QuestPathingRequest {
    char m_pad[0x139];
    unsigned char bRequiresPathStartIdle;
    void SetStraightLinePath(bool v);
};

void QuestPathingRequest::SetStraightLinePath(bool aStraightLine) { bRequiresPathStartIdle = aStraightLine; }
}   // namespace ns_QuestPathingRequest_SetStraightLinePath

// @f4 0x140288a40  shared/pathfinding/pathing/QuestPathingRequest.cpp:68
// movzx eax, byte ptr [rcx + 0x139]. // src: reasoned name

unsigned char QuestPathingRequest_GetStraightLinePath(void* self, void* a2)
{
    return *(unsigned char *)&((fields::QuestPathingRequest *)self)->bRequiresPathStartIdle;
}

// @f4 0x140288a50  shared/pathfinding/pathing/QuestPathingRequest.cpp:74
// Does nothing (an empty override or callback).
void QuestPathingRequest_AddOptionalStart()
{
}

// @f4 0x140288a60  shared/pathfinding/pathing/QuestPathingRequest.cpp:85
extern "C" void BSPathingRequest_AddOptionalStart(void* self, void* a, uint32_t b, float c, uint8_t d);

extern "C" void QuestPathingRequest_SetFallbackStartAndEnd(void* self, void* aFallbackStart, void* aFallbackEnd)
{
    BSPathingRequest_AddOptionalStart(self, aFallbackStart, 0, -1.0f, 0);
    BSPathingRequest_AddOptionalStart(self, aFallbackEnd, 0, -1.0f, 0);
}

// @f4 0x140288ac0  shared/pathfinding/pathing/QuestPathingRequest.cpp:93
extern "C" void BSPathingRequest_Write(void* self, void* stream);
// src: PC_PDB_2019 0x140288ac0
void QuestPathingRequest_Write(void* self, void* arStream) { BSPathingRequest_Write(self, arStream); }

// @f4 0x140288ad0  shared/pathfinding/pathing/QuestPathingRequest.cpp:100
void BSPathingRequest_Read();

void QuestPathingRequest_Read(void)
{
    BSPathingRequest_Read();
    return;
}

// @f4 0x140288ae0  shared/pathfinding/pathing/QuestPathingRequest.cpp:109
namespace ns_QuestPathingRequestBuilder_BuildPath {
struct BSPathingNodeEntry : BSPathingLocation { uint64_t unk30; };

struct QuestPathingRequest {
    uint64_t unk00;
    uint64_t unk08;
    BSPathingLocation kStart;
    uint64_t unk40[3];
    BSPathingLocation kEnd;
    uint64_t unk88[0x13];
    BSPathingNodeEntry* pEntries;
    uint64_t unk128;
    uint32_t uiCount;
    uint32_t unk134;
    bool bShouldMotionCorrectStartIdle;
    bool bFlag139;
    uint8_t unk13a[0x4e];
    bool bResult;
};

struct BSVirtualPathingNodeArray {
    uint64_t unk00;
};
void BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(BSVirtualPathingNodeArray* apArray, const BSPathingLocation* apValue);

struct BSPathingSolution {
    uint64_t unk00;
    BSVirtualPathingNodeArray kNodes;
    uint8_t unk10[0x9c];
    bool bFlag;
};

template <class T> struct BSTSmartPointer { T* pPtr; };
struct BSTSmartPointerIntrusiveRefCount;

typedef BSTSmartPointer<QuestPathingRequest> ReqPtr;
typedef BSTSmartPointer<BSPathingSolution> SolPtr;

class QuestPathingRequestBuilder {
public:
    bool BuildPath(const ReqPtr& arspRequest, const SolPtr& arspSolution) const;
};

bool QuestPathingRequestBuilder_BuildPathInternal(const QuestPathingRequestBuilder* apBuilder, const ReqPtr& arspRequest, BSPathingLocation& arStart, BSPathingLocation& arEnd, bool abFlag);
BSPathingLocation* BSPathingLocation_ctor_2(BSPathingLocation* apThis, const BSPathingLocation& arSource);


// src: PC_PDB_2019 0x140288ae0
bool QuestPathingRequestBuilder::BuildPath(const ReqPtr& arspRequest, const SolPtr& arspSolution) const
{
    bool buseStraightLinePath = arspRequest.pPtr->bFlag139;
    BSPathingLocation* pStart = &arspRequest.pPtr->kStart;
    BSPathingLocation* pEnd = &arspRequest.pPtr->kEnd;
    bool retValue = false;
    if (QuestPathingRequestBuilder_BuildPathInternal(this, arspRequest, *pStart, *pEnd, buseStraightLinePath)) {
        retValue = true;
        arspRequest.pPtr->bResult = false;
    } else if (arspRequest.pPtr->uiCount >= 2) {
        retValue = QuestPathingRequestBuilder_BuildPathInternal(this, arspRequest, *arspRequest.pPtr->pEntries, *pEnd, buseStraightLinePath);
        if (!retValue)
            retValue = QuestPathingRequestBuilder_BuildPathInternal(this, arspRequest, *pStart, arspRequest.pPtr->pEntries[arspRequest.pPtr->uiCount - 1], buseStraightLinePath);
        arspRequest.pPtr->bResult = retValue;
    }
    if (retValue) {
        BSPathingLocation kTemp;
        BSPathingSolution* pSolution = arspSolution.pPtr;
        BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(&pSolution->kNodes, BSPathingLocation_ctor_2(&kTemp, arspRequest.pPtr->kStart));
        pSolution = arspSolution.pPtr;
        BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(&pSolution->kNodes, BSPathingLocation_ctor_2(&kTemp, arspRequest.pPtr->kStart));
    }
    arspSolution.pPtr->bFlag = false;
    return retValue;
}
}   // namespace ns_QuestPathingRequestBuilder_BuildPath

// @f4 0x140288c30  shared/pathfinding/pathing/QuestPathingRequest.cpp:170
namespace ns_QuestPathingRequestBuilder_BuildPathInternal {
// src: PC_PDB_2019 0x140288c30

class BSPathingLocation;
class BSPathingCell;
namespace BSPathing { enum DOOR_LOCK_DISPOSITION; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Traits>
class BSTSmartPointer {
public:
    T* pPtr;
};

typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> BSPathingCellPtr;


class QuestPathingRequest {
public:
    char pad000[0xd0];
    BSPathingLockData* pLockData;
    unsigned int flags;
    bool IsLocked() const { return (flags & 0xc) == 4; }
    char pad0dc[0x64];
    TeleportPath teleportPath;
};

class BSPathingLocation {
public:
    float Location[3];
    void const* pNavMesh;
    void const* pNavMeshes;
    char pad020[0x10];
    BSPathingCellPtr spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;

    BSPathingCellPtr const& GetCell() const;
};

class BSPathingCell {
public:
    virtual void V0();
    virtual void GetType();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsEqual();
    virtual void GetSpace();
    virtual void GetBhkWorld();
    virtual void QValid();
    virtual void QAttached();
    virtual void QLoaded();
    virtual bool IsInSameSpace(BSPathingCellPtr const&);
};

extern void* BSTSingletonSDMBase_pinstanceS_Pathing;

bool Pathing_BuildLowStraightLinePath(void*, BSPathingLocation&, BSPathingLocation&, TeleportPath*);
bool Pathing_BuildLowPath(void*, BSPathingLocation&, BSPathingLocation&, TeleportPath*,
                   BSPathingLockData*, BSPathing::DOOR_LOCK_DISPOSITION, bool);

class QuestPathingRequestBuilder {
public:
    bool BuildPathInternal(
        BSTSmartPointer<QuestPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest,
        BSPathingLocation& arPathingStart,
        BSPathingLocation& arPathingEnd,
        bool aUseStraightLinePath) const;
};

bool QuestPathingRequestBuilder::BuildPathInternal(
    BSTSmartPointer<QuestPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest,
    BSPathingLocation& arPathingStart,
    BSPathingLocation& arPathingEnd,
    bool aUseStraightLinePath) const {
    arspRequest.pPtr->teleportPath.Clear();

    if (aUseStraightLinePath) {
        if (arPathingStart.GetCell().pPtr != 0 && arPathingEnd.GetCell().pPtr != 0) {
            if (arPathingStart.GetCell().pPtr->IsInSameSpace(arPathingEnd.GetCell())) {
                return Pathing_BuildLowStraightLinePath(
                    BSTSingletonSDMBase_pinstanceS_Pathing, arPathingStart, arPathingEnd, &arspRequest.pPtr->teleportPath);
            }
        }
    }

    void* lockData = arspRequest.pPtr->pLockData;
   return Pathing_BuildLowPath(
        BSTSingletonSDMBase_pinstanceS_Pathing, arPathingStart, arPathingEnd, &arspRequest.pPtr->teleportPath,
        (BSPathingLockData*)lockData, (BSPathing::DOOR_LOCK_DISPOSITION)(arspRequest.pPtr->IsLocked() ? 1 : 2), true);
}
}   // namespace ns_QuestPathingRequestBuilder_BuildPathInternal

// @f4 0x140288e00  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSVirtualPathingNode_112_BSPathingLocation {
class BSPathingLocation;

extern void BSPathingLocation_dtor(BSPathingLocation*) throw();

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation {
public:
    ~BSPathingLocation() { BSPathingLocation_dtor(this); }

    float Location[3];
    BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        unsigned char local[N];
        void* heap;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

class BSVirtualPathingNode;
extern void BSVirtualPathingNode_ctor_BSPathingLocation(BSVirtualPathingNode*, const BSPathingLocation&) throw();
class BSVirtualPathingNode {
    BSPathingLocation Location;
    unsigned char spActionAtNode[8];
public:
    explicit BSVirtualPathingNode(const BSPathingLocation& source) throw() {
        BSVirtualPathingNode_ctor_BSPathingLocation(this, source);
    }
};

template<> template<>
// src: PC_PDB_2019 0x140288e00
void BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >::ConstructItems<BSPathingLocation>(
    unsigned aiStartIndex, unsigned aiCount, BSPathingLocation aP0)
{
    void* storage = capacityAndFlags & 0x80000000u ? local : heap;
    BSVirtualPathingNode* ploc = static_cast<BSVirtualPathingNode*>(storage) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) BSVirtualPathingNode(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSVirtualPathingNode_112_BSPathingLocation

// @f4 0x140288e70  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPathingRequest_64 {
struct BSTScatterTableEntry {
    uint64_t header;
    void* Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t unk10[0x608];
    BSTScatterTableEntry* pTable;
};

void BSTScatterTableBase_KillTable_BSPathingRequest_64(BSTScatterTableBase* self, void (*aFunctor)(void*, void*), bool abFreeMemory) {
    BSTScatterTableEntry* pentry = self->pTable;
    if (pentry != nullptr) {
        uint32_t uisize = self->uiSize;
        while (uisize != 0) {
            --uisize;
            if (pentry->pNext != nullptr) {
                aFunctor(pentry, &pentry->Value);
                pentry->pNext = nullptr;
            }
            ++pentry;
        }
        if (abFreeMemory) {
            self->uiSize = 0;
            self->pTable = nullptr;
        }
    } else {
        self->uiSize = 0;
    }
    self->uiFree = self->uiSize;
    self->uiLastFree = self->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPathingRequest_64

// @f4 0x140288f00  bscore/BSTScatterTable.h:962
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable_IPathBuilderFactoryBase(layout::BSTScatterTableBase_unsigned_int_IPathBuilderFactoryBase* self, VisitFn fn, bool resetCount)
{
    layout::BSTScatterTableBase_unsigned_int_IPathBuilderFactoryBase* base = self;
    uint8_t* entries = reinterpret_cast<uint8_t*>(base->pTable);
    if (entries != nullptr) {
        uint32_t cap = base->uiSize;
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 8);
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

// @f4 0x140288f90  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_QuestPathingRequest {
struct BSTScatterTableEntry
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSPathingRequest_64(BSTScatterTableKernel* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry* entry, BSTScatterTableEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry* Find(BSTScatterTableKernel* table, BSTScatterTableEntry* start, const uint32_t* key)
{
    BSTScatterTableEntry* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPathingRequest_64(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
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
}   // namespace ns_BSTScatterTableKernel_SetAt_QuestPathingRequest

// @f4 0x140289100  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_QuestPathingRequest_2 {
struct BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* pTerminator;
};

extern BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* BSTScatterTableKernel_GetNewEntry_IPathBuilderFactoryBase(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* entry, BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* next, const uint32_t* key, const uintptr_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* start, const uint32_t* key)
{
    BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* freeEntry = BSTScatterTableKernel_GetNewEntry_IPathBuilderFactoryBase(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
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
}   // namespace ns_BSTScatterTableKernel_SetAt_QuestPathingRequest_2

// @f4 0x140289270  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest {
// BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest: inserts a key and its value into a scatter table keyed by 32-bit values, growing the table until the
// insertion succeeds; the caller's out flag is passed on to each attempt.

typedef unsigned int uint32_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class BSTScatterTableBase
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt_QuestPathingRequest(Entry* table, uint32_t hash, const uint32_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash_BSPathingRequest_64();  // grows the table
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest(const uint32_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x618];
    Entry* pTable;
};

void BSTScatterTableBase::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest(const uint32_t& aKey, const TableValue& aValue, bool& arPreviousValue)
{
    uint32_t hash = HashKey(aKey);
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(pTable, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSPathingRequest_64();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest

// @f4 0x140289310  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_QuestPathingRequest {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* map, void* entries, unsigned int hash, unsigned int* key, void* value, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(layout::BSTScatterTableBase_unsigned_int_IPathBuilderFactoryBase* map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_QuestPathingRequest(layout::BSTScatterTableBase_unsigned_int_IPathBuilderFactoryBase* map, unsigned int* aKey, void* aValue, bool* arPreviousValue)
{
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, *aKey, 0);
    const unsigned int hash = hashOut;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(reinterpret_cast<char*>(map), map->pTable, hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_QuestPathingRequest

// @f4 0x1402893b0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_QuestPathingRequest {
// vtable of AutoRegisterFactory<BSTDerivedCreator<QuestPathingRequest, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
extern const void* const AutoRegisterFactory_vftable_QuestPathingRequest;
// vtable of AutoRegisterCreator<QuestPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
extern const void* const AutoRegisterCreator_vftable_QuestPathingRequest;

void* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<QuestPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the BSPathingRequest
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_QuestPathingRequest(const void** creator, const unsigned int& arIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_QuestPathingRequest;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(static_cast<char*>(BSTSingletonImplicit_QInstance_BSPathingRequest()) + 8, arIdentifier, &self);
    *creator = &AutoRegisterCreator_vftable_QuestPathingRequest;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_QuestPathingRequest

// @f4 0x140289400  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_QuestPathingRequest {
// vtable of AutoRegisterFactory<BSTDerivedCreator<QuestPathingRequest, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
extern const void* const AutoRegisterFactory_vftable_QuestPathingRequest;

void* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<QuestPathingRequest, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// (constructor): registers the creator under its key with the BSPathingRequest factory manager.
const void** AutoRegisterFactory_QuestPathingRequest(const void** creator, const unsigned int& aIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_QuestPathingRequest;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(static_cast<char*>(BSTSingletonImplicit_QInstance_BSPathingRequest()) + 8, aIdentifier, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_QuestPathingRequest

// @f4 0x140289450  bspathfinding/BSPathfind.h:553
class QuestPathingRequest;
class QuestPathingRequestBuilder;

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<QuestPathingRequest, QuestPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
}

template AutoRegisterPathBuilderFactory<QuestPathingRequest, QuestPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);

// @f4 0x140289510  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_QuestPathingRequest {
extern const uint8_t AutoRegisterFactory_vftable_QuestPathingRequest;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_QuestPathingRequest;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* pTable;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_QuestPathingRequest(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_QuestPathingRequest;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->pTable, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_QuestPathingRequest;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_QuestPathingRequest

// @f4 0x140289970  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSPathingRequest_64 {
void BSTScatterTableKernel_NoOpFunctor_BSPathingRequest_64(char* entry, void** value);

// Destroys every occupied entry and resets the hash map to empty.
void BSTScatterTableBase_dtor_BSPathingRequest_64(layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingRequest* map)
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
                BSTScatterTableKernel_NoOpFunctor_BSPathingRequest_64(entry, (void**)(entry + 8));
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
}   // namespace ns_BSTScatterTableBase_dtor_BSPathingRequest_64

// @f4 0x140289a00  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_IPathBuilderFactoryBase {
void BSTScatterTableKernel_NoOpFunctor_IPathBuilderFactoryBase(char* entry, void** value);

// Destroys every occupied entry and resets the hash map to empty.
void BSTScatterTableBase_dtor_IPathBuilderFactoryBase(layout::BSTScatterTableBase_unsigned_int_IPathBuilderFactoryBase* map)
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
                BSTScatterTableKernel_NoOpFunctor_IPathBuilderFactoryBase(entry, (void**)(entry + 8));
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
}   // namespace ns_BSTScatterTableBase_dtor_IPathBuilderFactoryBase

// @f4 0x140289be0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_QuestPathingRequest {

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

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<QuestPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_QuestPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_QuestPathingRequest

// @f4 0x140289c30
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_QuestPathingRequest {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<QuestPathingRequest, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterFactory_BSTDerivedCreator_QuestPathingRequest_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_QuestPathingRequest

// @f4 0x140289c80
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_QuestPathingRequest {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_QuestPathingRequest(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPathBuilderFactoryBase_vftable;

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
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_QuestPathingRequest

// @f4 0x140289cd0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_QuestPathingRequest {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_QuestPathingRequest(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_QuestPathingRequest

// @f4 0x140289d20
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_QuestPathingRequest {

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

// src: RTTI (BSTDerivedCreator<QuestPathingRequest, BSPathingRequest> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_QuestPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_QuestPathingRequest

// @f4 0x140289d70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IBSTCreator_BSPathingRequest {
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

// BSTScatterTableEntry<uint, IBSTCreator<BSPathingRequest>*>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_IBSTCreator_BSPathingRequest(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry* BSTScatterTableEntry::BSTScatterTableEntry_scalar_deleting_dtor_IBSTCreator_BSPathingRequest(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IBSTCreator_BSPathingRequest

// @f4 0x140289dc0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IPathBuilderFactoryBase {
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

// BSTScatterTableEntry<uint, IPathBuilderFactoryBase*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* BSTScatterTableEntry_scalar_deleting_dtor_IPathBuilderFactoryBase(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr::BSTScatterTableEntry_scalar_deleting_dtor_IPathBuilderFactoryBase(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IPathBuilderFactoryBase

// @f4 0x140289e10
namespace ns_IBSTCreator_BSPathingRequest_scalar_deleting_dtor {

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

// src: RTTI (IBSTCreator<BSPathingRequest> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BSPathingRequest>* IBSTCreator_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_BSPathingRequest_scalar_deleting_dtor

// @f4 0x140289e60
namespace ns_IPathBuilderFactoryBase_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IPathBuilderFactoryBase_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPathBuilderFactoryBase_vftable;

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
}   // namespace ns_IPathBuilderFactoryBase_scalar_deleting_dtor

// @f4 0x140289eb0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t QuestPathingRequest_vftable[];
void TeleportPath_dtor(void* ptr);
void BSPathingRequest_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* QuestPathingRequest_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = QuestPathingRequest_vftable;
    TeleportPath_dtor(reinterpret_cast<uint8_t*>(self) + 0x140);
    BSPathingRequest_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140289f40  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSVirtualPathingNode {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x70>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSVirtualPathingNode();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSVirtualPathingNode()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x70> > functor(this);
    return AddUninitialized(functor, oldCapacity, 56);
}
}   // namespace ns_BSTArray_AddUninitialized_BSVirtualPathingNode

// @f4 0x140289f80  bspathfinding/BSPathingSolution.h:311
namespace ns_BSPathingSolution_AddVirtualPathingNode_BSPathingLocation {
struct Localm38;
struct BSPathingSolution;

struct Localm38
{
	char pad00[0x30];
};

struct BSPathingSolution
{
	char pad00[0x8];
	Member8_Object k8;
    void AddVirtualPathingNode();
};

unsigned __int64 BSPathingLocation_ctor_2(void*);
void BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(void*, unsigned __int64);

void BSPathingSolution::AddVirtualPathingNode()
{
	Localm38 kLocalm38;
	unsigned __int64 r0 = BSPathingLocation_ctor_2(&kLocalm38);
	BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(&k8, r0);
}
}   // namespace ns_BSPathingSolution_AddVirtualPathingNode_BSPathingLocation

// @f4 0x140289fd0  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_QuestPathingRequest {
typedef uint64_t vfunc_t(...);

class MemoryManager;
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestClosestGoal(uint8_t *self,int64_t *a1, uint8_t *a3);
class MemoryManager {
    friend bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestClosestGoal(uint8_t *self,int64_t *a1, uint8_t *a3);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t crc;
bool QuestPathingRequestBuilder_BuildPath(uint8_t *, uint8_t *, uint8_t *);

void BSPathingSolution_dtor(uint8_t *);

bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestClosestGoal(uint8_t *self,int64_t *aspRequest, uint8_t *aspRetSolution)
{
    int *v1;
    int64_t *v2;
    uint64_t *v3;
    uint8_t *this_00;
    int v4;
    bool bret;
    int v6;
    uint64_t *spreq;

    v2 = (int64_t *)*aspRequest;
    if (v2 != (int64_t *)0x0) {
        if (crc == 0) {
            BSCRC32::GenerateCRC(*(unsigned int *)((uint32_t *)&crc), (char const *__restrict)("QuestPathingRequest"), (BSCRC32::ForceCaseMode)(0), 0);
        }
        v4 = crc;
        v6 = (int)((*(vfunc_t *)(*(vfunc_t **)(*v2 + 8)))(v2));
        if (v6 == v4) {
            v3 = (uint64_t *)*aspRequest;
            spreq = v3;
            if (v3 != (uint64_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 1));
            }
            bret = QuestPathingRequestBuilder_BuildPath((uint8_t *)(self + 8), (uint8_t *)&spreq,aspRetSolution);
            if (v3 != (uint64_t *)0x0) {
                v1 = (int *)(v3 + 1);
                if (_InterlockedDecrement((long *)&*v1) == 0) {
                    (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
                }
            }
            goto LAB;
        }
    }
    bret = false;
LAB:
    this_00 = *(uint8_t **)aspRetSolution;
    if (this_00 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*this_00) == 0) {
            BSPathingSolution_dtor(this_00);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(this_00), false);
        }
    }
    return bret;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_QuestPathingRequest

// @f4 0x14028a120  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_QuestPathingRequest_BSPathingRequest_Create {
struct Result1;

struct Member140_Result1
{
	char Spaces_pBuffer[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x138];
	Member140_Result1 k140;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* QuestPathingRequest_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingRequest_ctor(Result1*);
void TeleportPath_ctor(void*);
void TeleportPath_Clear(void*);

Result1* BSTDerivedCreator_QuestPathingRequest_BSPathingRequest_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x190, 0, false));
	if (r1)
	{
	BSPathingRequest_ctor(r1);
	r1->pVtable = QuestPathingRequest_vftable;
	TeleportPath_ctor(&r1->k140);
	TeleportPath_Clear(&r1->k140);
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_QuestPathingRequest_BSPathingRequest_Create

// @f4 0x14028a1d0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_QuestPathingRequest_BSPathingRequest_Destroy {
class QuestPathingRequest
{
public:
    virtual ~QuestPathingRequest();
};

class QuestPathingRequestCreator
{
public:
    void BSTDerivedCreator_QuestPathingRequest_BSPathingRequest_Destroy(QuestPathingRequest* item);
};

void QuestPathingRequestCreator::BSTDerivedCreator_QuestPathingRequest_BSPathingRequest_Destroy(QuestPathingRequest* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_QuestPathingRequest_BSPathingRequest_Destroy

// @f4 0x14028a1f0  bscore/BSTScatterTable.h:211
void BSTScatterTableKernel_DestructEntry_BSPathingRequest(void* apEntry)
{
    *(void**)((char*)apEntry + 0x10) = nullptr;
}

// @f4 0x14028a200  bscore/BSTScatterTable.h:211
void BSTScatterTableKernel_DestructEntry_IPathBuilderFactoryBase(void* apEntry)
{
    *(void**)((char*)apEntry + 0x10) = nullptr;
}

// @f4 0x14028a210  bspathfinding/BSPathingRequest.h:164
namespace ns_BSPathingRequest_GetActorLockData {
    struct BSPathingRequest { char m_pad[1];
    BSPathingRequest* GetActorLockData();
};
BSPathingRequest* BSPathingRequest::GetActorLockData() { return (BSPathingRequest*)(this + 0xd0); }
}   // namespace ns_BSPathingRequest_GetActorLockData

// @f4 0x14028a220  bscore/BSTArray.inl:519
void *BSTArray_BSPathingStart_BSTArrayHeapAllocator_GetFirst(void **self)
{
    return *self;
}

// @f4 0x14028a230  bspathfinding/BSPathingRequest.h:247
// Reasoned: whether the 2-bit state in bits 2-3 of the flags at 0xd8 is 1.
struct BSPathingRequest_GetIgnoreLocks_Object
{
    bool BSPathingRequest_GetIgnoreLocks() const;

    uint8_t           unk00[0xd8];
    volatile uint32_t ActorAttributes_uiData; // 0xd8, updated by other threads
};

bool BSPathingRequest_GetIgnoreLocks_Object::BSPathingRequest_GetIgnoreLocks() const
{
    return (ActorAttributes_uiData & 0xC) == 4;
}

// @f4 0x14028a240  bscore/BSTArray.inl:546
struct BSTArray_BSPathingStart_BSTArrayHeapAllocator_GetLast_Entry
{
    uint8_t data[0x38];
};

// Reasoned: a BSTArray (data at 0x00, size at 0x10); its last entry.
struct BSTArray_BSPathingStart_BSTArrayHeapAllocator_GetLast_Array
{
    BSTArray_BSPathingStart_BSTArrayHeapAllocator_GetLast_Entry* BSTArray_BSPathingStart_BSTArrayHeapAllocator_GetLast();

    BSTArray_BSPathingStart_BSTArrayHeapAllocator_GetLast_Entry* pBuffer;     // 0x00
    uint64_t      capacity; // 0x08
    uint32_t      iSize;     // 0x10
};

BSTArray_BSPathingStart_BSTArrayHeapAllocator_GetLast_Entry* BSTArray_BSPathingStart_BSTArrayHeapAllocator_GetLast_Array::BSTArray_BSPathingStart_BSTArrayHeapAllocator_GetLast()
{
    return &pBuffer[iSize - 1];
}

// @f4 0x14028a250  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSPathingRequest_64 {
// BSTScatterTableEntry<uint, IBSTCreator<BSPathingRequest>*>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<BSPathingRequest>*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSPathingRequest_64(BSTScatterTableEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_BSPathingRequest_64(BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSPathingRequest_64

// @f4 0x14028a2b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_IPathBuilderFactoryBase {
// BSTScatterTableEntry<uint, IPathBuilderFactoryBase*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* pNext;
};

// BSTScatterTableKernel for keys uint and values IPathBuilderFactoryBase*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* BSTScatterTableKernel_GetNewEntry_IPathBuilderFactoryBase(BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_IPathBuilderFactoryBase(BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* apTable)
{
    BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase_ptr* presult = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_IPathBuilderFactoryBase

// @f4 0x14028a3f0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPathingRequest_64 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSPathingRequest_64()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPathingRequest_64

// @f4 0x14028a400  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_IPathBuilderFactoryBase {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_IPathBuilderFactoryBase()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_IPathBuilderFactoryBase

// @f4 0x14028a410  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_BSPathingRequest {
// src: PC_PDB_2019 0x14028a410
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingRequest>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSPathingRequest;

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_BSPathingRequest_64;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_BSPathingRequest_64), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingRequest>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_BSPathingRequest;
extern uint32_t BSTSingletonImplicit_local_static_guard_BSPathingRequest;
extern FactoryInstance BSTSingletonImplicit_instance_BSPathingRequest;
void atexit_BSTSingletonImplicit_instance_BSPathingRequest();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int witness = BSTSingletonImplicit_initBarrier_BSPathingRequest;
    if (witness != 2)
    {
        witness = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_BSPathingRequest, 1, 0);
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
                witness = BSTSingletonImplicit_initBarrier_BSPathingRequest;
            } while (witness == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_BSPathingRequest & 1))
    {
        BSTSingletonImplicit_local_static_guard_BSPathingRequest |= 1;
        new (&BSTSingletonImplicit_instance_BSPathingRequest) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_BSPathingRequest);
    }

    if (witness == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_BSPathingRequest = 2;
    }
    return BSTSingletonImplicit_instance_BSPathingRequest;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_BSPathingRequest

// @f4 0x14028a4f0  bscore/bstsingleton.h:412
// src: PC_PDB_2019 0x14028a4f0
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IPathBuilderFactoryBase,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_IPathBuilderFactoryBase;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_IPathBuilderFactoryBase), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=1?1:N<=2?2:N<=4?4:N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};


typedef BSTFactoryManager<unsigned int, IPathBuilderFactoryBase, 48, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_IPathBuilderFactoryBase;
extern uint32_t BSTSingletonImplicit_local_static_guard_IPathBuilderFactoryBase;
extern FactoryInstance BSTSingletonImplicit_instance_IPathBuilderFactoryBase;
void atexit_BSTSingletonImplicit_instance_IPathBuilderFactoryBase();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int witness = BSTSingletonImplicit_initBarrier_IPathBuilderFactoryBase;
    if (witness != 2)
    {
        witness = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_IPathBuilderFactoryBase, 1, 0);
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
                witness = BSTSingletonImplicit_initBarrier_IPathBuilderFactoryBase;
            } while (witness == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_IPathBuilderFactoryBase & 1))
    {
        BSTSingletonImplicit_local_static_guard_IPathBuilderFactoryBase |= 1;
        new (&BSTSingletonImplicit_instance_IPathBuilderFactoryBase) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_IPathBuilderFactoryBase);
    }

    if (witness == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_IPathBuilderFactoryBase = 2;
    }
    return BSTSingletonImplicit_instance_IPathBuilderFactoryBase;
}

// @f4 0x14028a690  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_BSPathingRequest {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_BSPathingRequest(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_BSPathingRequest(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_BSPathingRequest

// @f4 0x14028a6b0  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_IPathBuilderFactoryBase {
struct IPathBuilderFactoryBase;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_IPathBuilderFactoryBase(IPathBuilderFactoryBase* first, IPathBuilderFactoryBase* second);
};

void BSTScatterTableBase_SetAtImpl_QuestPathingRequest_2(Member* member, IPathBuilderFactoryBase* first, IPathBuilderFactoryBase** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_IPathBuilderFactoryBase(IPathBuilderFactoryBase* arName, IPathBuilderFactoryBase* apFactory)
{
    BSTScatterTableBase_SetAtImpl_QuestPathingRequest_2(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_IPathBuilderFactoryBase

// @f4 0x14028a6d0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSPathingRequest_64 {
// A bucket in the hash table: a 32-bit key, an associated value and the next bucket in the chain.
// src: reasoned from the table layout in the binary (0x18-byte stride).
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t unk04;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};

// The table keeps an inline array of 64 buckets and a pointer to the bucket array in use.
// src: reasoned from the 0x600-byte inline array and the pointer at offset 0x618.
struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    BSTScatterTableEntry Buffer[64];
    BSTScatterTableEntry* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, uint32_t seed);
void BSTScatterTableKernel_SetAt_QuestPathingRequest_3(BSTScatterTableBase* self, BSTScatterTableEntry* table, uint32_t hash, BSTScatterTableEntry* item);

void BSTScatterTableBase_Rehash_BSPathingRequest_64(BSTScatterTableBase* self) {
    uint32_t oldCount = self->uiSize;
    BSTScatterTableEntry* oldBuckets = self->pTable;

    uint32_t newCap = oldCount ? oldCount + oldCount : 0x40;

    BSTScatterTableEntry* base = self->Buffer;
    self->uiSize = newCap;
    self->uiFree = newCap;
    self->pTable = base;
    self->uiLastFree = newCap;

    uint32_t n;
    if (self->pTable && newCap) {
        n = newCap;
        BSTScatterTableEntry* p = base;
        while (n--) {
            p->pNext = nullptr;
            ++p;
        }
    }

    if (oldBuckets) {
        n = oldCount;
        BSTScatterTableEntry* b = oldBuckets;
        while (n--) {
            if (b->pNext) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, b->Key, 0);
                BSTScatterTableKernel_SetAt_QuestPathingRequest_3(self, self->pTable, hash, b);
            }
            ++b;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSPathingRequest_64

// @f4 0x14028a780  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_IPathBuilderFactoryBase {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_QuestPathingRequest_4(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(layout::BSTScatterTableBase_unsigned_int_IPathBuilderFactoryBase* self)
{
    layout::BSTScatterTableBase_unsigned_int_IPathBuilderFactoryBase* base = self;
    uint32_t oldCap = base->uiSize;
    uint8_t* oldEntries = reinterpret_cast<uint8_t*>(base->pTable);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = reinterpret_cast<uint8_t*>(base) + 0x18;
    base->uiSize = newCap;
    base->uiFree = newCap;
    base->pTable = reinterpret_cast<layout::BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase*>(newEntries);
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
                BSTScatterTableKernel_SetAt_QuestPathingRequest_4(self, base->pTable, hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (uioldsize != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_IPathBuilderFactoryBase

// @f4 0x14028a870  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_QuestPathingRequest_3 {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPathingRequest_64(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_3(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSPathingRequest_64(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_QuestPathingRequest_3

// @f4 0x14028a9c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_QuestPathingRequest_4 {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_IPathBuilderFactoryBase(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_4(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_IPathBuilderFactoryBase(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_QuestPathingRequest_4

// @f4 0x14028ab10  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2 {
void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingRequest* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(layout::BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingRequest* a_map, const uint32_t* aKey, void* aValue)
{
	uint32_t hashOut;
	BSCRC32_GenerateCRC_2(&hashOut, *aKey, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(reinterpret_cast<char*>(a_map), a_map->pTable, hash, aKey, aValue, &inserted)) {
		BSTScatterTableBase_Rehash_BSPathingRequest_64(a_map);
	}
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2

// @f4 0x14028aba0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_QuestPathingRequest_2 {
void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(layout::BSTScatterTableBase_unsigned_int_IPathBuilderFactoryBase* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_QuestPathingRequest_2(layout::BSTScatterTableBase_unsigned_int_IPathBuilderFactoryBase* a_map, const uint32_t* aKey, void* aValue)
{
	uint32_t hashOut;
	BSCRC32_GenerateCRC_2(&hashOut, *aKey, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(reinterpret_cast<char*>(a_map), a_map->pTable, hash, aKey, aValue, &inserted)) {
		BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(a_map);
	}
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_QuestPathingRequest_2

// @f4 0x1429bf4b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_QuestPathingRequest {
extern float DEG_1_QuestPathingRequest;
extern float DEG_15_QuestPathingRequest;

void init_DEG_15_QuestPathingRequest()
{
	DEG_15_QuestPathingRequest = 15.0f * DEG_1_QuestPathingRequest;
}
}   // namespace ns_init_DEG_15_QuestPathingRequest

// @f4 0x1429bf4d0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_QuestPathingRequest {
extern float DEG_TO_RAD_QuestPathingRequest;
extern float DEG_1_QuestPathingRequest;

void init_DEG_1_QuestPathingRequest()
{
    DEG_1_QuestPathingRequest = DEG_TO_RAD_QuestPathingRequest;
}
}   // namespace ns_init_DEG_1_QuestPathingRequest

// @f4 0x1429bf4f0  shared/pathfinding/pathing/QuestPathingRequest.cpp:27
namespace ns_init_autoRegisterQuestPathBuilder {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* object, const char* name, void* context, void* reserved);
void AutoRegisterPathBuilderFactory_ctor_QuestPathingRequest(unsigned char* object, uint32_t value);
int atexit_atonexit(void* destructor);

extern uint32_t crc;
extern unsigned char autoRegisterQuestPathBuilder[];
extern unsigned char atexit_autoRegisterQuestPathBuilder[];

void init_autoRegisterQuestPathBuilder()
{
    if (crc == 0)
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "QuestPathingRequest", nullptr, nullptr);
    AutoRegisterPathBuilderFactory_ctor_QuestPathingRequest(autoRegisterQuestPathBuilder, crc);
    atexit_atonexit(atexit_autoRegisterQuestPathBuilder);
}
}   // namespace ns_init_autoRegisterQuestPathBuilder

// @f4 0x1429bf540  shared/pathfinding/pathing/QuestPathingRequest.cpp:24
namespace ns_init_autoRegisterQuestPathingRequest {
extern int crc;
extern unsigned char autoRegisterQuestPathingRequest[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_QuestPathingRequest(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterQuestPathingRequest();

void init_autoRegisterQuestPathingRequest()
{
    if (crc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "QuestPathingRequest", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_QuestPathingRequest(autoRegisterQuestPathingRequest, crc);
    atexit_atonexit(atexit_autoRegisterQuestPathingRequest);
}
}   // namespace ns_init_autoRegisterQuestPathingRequest

// @f4 0x1429bf590  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_QuestPathingRequest {
extern float DEG_15_QuestPathingRequest;
extern float fMaxAngleToConsiderForwardC_QuestPathingRequest;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_QuestPathingRequest()
{
    fMaxAngleToConsiderForwardC_QuestPathingRequest = DEG_15_QuestPathingRequest;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_QuestPathingRequest

// @f4 0x1429bf5b0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_QuestPathingRequest {
extern float DEG_1_QuestPathingRequest;
extern float fSmallAngleS_QuestPathingRequest;

void init_Movement_Constants_fSmallAngleS_QuestPathingRequest()
{
    fSmallAngleS_QuestPathingRequest = DEG_1_QuestPathingRequest;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_QuestPathingRequest

// @f4 0x1429bf5d0  bspathfinding/MovementDefines.h:208
extern float DEG_1_QuestPathingRequest;
extern float fSmallAngleSpeedS_QuestPathingRequest;

void init_Movement_Constants_fSmallAngleSpeedS_QuestPathingRequest()
{
    fSmallAngleSpeedS_QuestPathingRequest = DEG_1_QuestPathingRequest;
}

// @f4 0x142b61c00
namespace ns_atexit_autoRegisterQuestPathBuilder {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::autoRegisterQuestPathBuilder'

extern char IPathBuilderFactoryBase_vftable;
extern void* autoRegisterQuestPathBuilder;

void atexit_autoRegisterQuestPathBuilder()
{
    autoRegisterQuestPathBuilder = &IPathBuilderFactoryBase_vftable;
}
}   // namespace ns_atexit_autoRegisterQuestPathBuilder

// @f4 0x142b61c10
namespace ns_atexit_autoRegisterQuestPathingRequest {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::autoRegisterQuestPathingRequest'

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterQuestPathingRequest;

void atexit_autoRegisterQuestPathingRequest()
{
    autoRegisterQuestPathingRequest = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterQuestPathingRequest

// @f4 0x142b61c20
namespace ns_atexit_BSTSingletonImplicit_instance_BSPathingRequest {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingRequest>,64,BSTSingletonImplicit> >::QInstan...'

extern char instance_at_8_QuestPathingRequest_2;
void BSTScatterTableBase_dtor_BSPathingRequest_64(void *object);

void atexit_BSTSingletonImplicit_instance_BSPathingRequest() { BSTScatterTableBase_dtor_BSPathingRequest_64(&instance_at_8_QuestPathingRequest_2); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BSPathingRequest

// @f4 0x142b61c30
namespace ns_atexit_BSTSingletonImplicit_instance_IPathBuilderFactoryBase {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSTSingletonImplicit<BSTFactoryManager<unsigned int,IPathBuilderFactoryBase,48,BSTSingletonImplicit> >::QInstance::in...'

extern char instance_at_8_QuestPathingRequest;
void BSTScatterTableBase_dtor_IPathBuilderFactoryBase(void *object);

void atexit_BSTSingletonImplicit_instance_IPathBuilderFactoryBase() { BSTScatterTableBase_dtor_IPathBuilderFactoryBase(&instance_at_8_QuestPathingRequest); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_IPathBuilderFactoryBase
