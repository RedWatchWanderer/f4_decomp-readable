// Functions of shared/misc/BGSObjectVisibilityManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include "MemoryManager.h"
#include <emmintrin.h>

// @f4 0x1401b8850
namespace ns_BGSObjectVisibilityManager_ctor {
struct VisibilityEntry;

struct VisibilityTable
{
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const VisibilityEntry* endMarker;
    void* allocator;
    VisibilityEntry* entries;
    void* storageContext;

    void Initialize(const VisibilityEntry* marker)
    {
        capacity = 0;
        freeCount = 0;
        freeHint = 0;
        entries = 0;
        endMarker = marker;
    }
};

struct BGSObjectVisibilityManager
{
    const void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t version;
    uint8_t formType;
    uint64_t singletonState;
    VisibilityTable hiddenObjects;
    VisibilityTable visibleObjects;
};

extern const void* const BGSObjectVisibilityManager_vftable[];
extern const VisibilityEntry BSTScatterTableKernel_deadbeef_42;
extern const VisibilityEntry BSTScatterTableKernel_deadbeef_43;

void TESForm_ctor(BGSObjectVisibilityManager* form);
void TESForm_SetFormID(BGSObjectVisibilityManager* form, uint32_t formId, bool releaseOldId);

BGSObjectVisibilityManager* BGSObjectVisibilityManager_ctor(BGSObjectVisibilityManager* manager)
{
    TESForm_ctor(manager);
    manager->vtable = BGSObjectVisibilityManager_vftable;
    manager->hiddenObjects.Initialize(&BSTScatterTableKernel_deadbeef_42);
    manager->visibleObjects.Initialize(&BSTScatterTableKernel_deadbeef_43);
    manager->formType = 0x9e;
    TESForm_SetFormID(manager, 0x27, true);
    return manager;
}
}   // namespace ns_BGSObjectVisibilityManager_ctor

// @f4 0x1401b88c0
namespace ns_BGSObjectVisibilityManager_dtor {
struct Member28
{
	char data[0x30];
};

struct Member58
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
	Member58 k58;
};
extern void* BGSObjectVisibilityManager_vftable[];
void BGSObjectVisibilityManager_ClearData(Object* apThis);
void BSTScatterTableBase_dtor_BGSObjectVisibilityManager_2(void* apThis);
void BSTScatterTableBase_dtor_BGSObjectVisibilityManager(void* apThis);
void TESForm_dtor(Object* apThis);

void BGSObjectVisibilityManager_dtor(Object* apThis)
{
	apThis->pVtable = BGSObjectVisibilityManager_vftable;
	BGSObjectVisibilityManager_ClearData(apThis);
	BSTScatterTableBase_dtor_BGSObjectVisibilityManager_2(&apThis->k58);
	BSTScatterTableBase_dtor_BGSObjectVisibilityManager(&apThis->k28);
	TESForm_dtor(apThis);
}
}   // namespace ns_BGSObjectVisibilityManager_dtor

// @f4 0x1401b8900
namespace ns_BGSObjectVisibilityManager_Load {
template<class K, class V> struct BSTScatterTableDefaultKVStorage;
template<class K> struct BSTScatterTableDefaultHashPolicy {};
template<class E> struct BSTScatterTableHeapAllocator {};
template<class K, class V, template<class, class> class S> struct BSTScatterTableEntry;
template<class K, class V, template<class, class> class S, class Hash, class Alloc, int InitialSize>
struct BSTScatterTableTraits {
    typedef Hash HashPolicy;
    typedef Alloc Allocator;
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};

template<class Traits> class BSTScatterTableKernel : public Traits, public Traits::HashPolicy {
public:
    struct NoOpPreviousValueFunctor {};
    template<class F> bool SetAt(typename Traits::Entry*, unsigned, const typename Traits::Key&,
                                 const typename Traits::Value&, F&);
    unsigned uiSize, uiFree, uiLastFree;
    typename Traits::Entry* pTerminator;
};

template<class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::Allocator {
    friend class BGSObjectVisibilityManager;
    void Rehash();
public:
    typename Traits::Entry* pTable;
};

template<class K, class V> struct BSTDefaultScatterTable : BSTScatterTableBase<
    BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
};

template<class K, class V, class Table> struct BSTHashMapTraits {};
template<class K, class V, template<class, class> class Table> class BSTHashMap {
public:
    BSTHashMapTraits<K, V, Table<K, V> > traits;
    Table<K, V> table;
};

struct FORM {
    unsigned form, length, flags, iFormID, iVersionControl;
    unsigned short sFormVersion, sVCVersion;
};

class TESObjectCELL;
class TESFile {
public:
    unsigned m_lastError;
    TESFile* pThreadSafeParent;
    BSTHashMap<unsigned, TESFile*, BSTDefaultScatterTable> ThreadSafeFileMap;
    void *spPageCache, *m_pLockedFile, *m_pFile, *pFormUserDataBitArray, *pFormVersionBitArray, *pFormIDBitArray;
    char m_Filename[260], m_Path[260];
    char* m_pBuffer;
    unsigned m_uiBufferAllocSize, m_firstCellOffset, m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    unsigned m_currRefOffset;
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    unsigned m_actualChunkSize;

    ENUM_FORM_ID GetTESForm();
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void*, unsigned);
    bool NextChunk();
};

namespace BSStreamer {
    class ScrapAllocator {
    public:
        unsigned char* BufferA;
        unsigned uiSize;
    protected:
        void Allocate();
        void Free();
    };
    template<class Allocator> class BaseT : public Allocator {
    public:
        unsigned char* pLoc;
        unsigned short usVersion;
    };
    class ScrapStreamer : public BaseT<ScrapAllocator> {
    public:
        using ScrapAllocator::Allocate;
        using ScrapAllocator::Free;
    };
}

namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned, unsigned); }
extern float NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
extern void TESForm_LoadForm(TESForm*, TESFile*);
extern void TESForm_SetInitialized(TESForm*, bool);
extern void TESForm_AddCompileIndex(unsigned&, TESFile*);

class BGSObjectVisibilityManager : public TESForm {
public:
    struct ObjectVisibilityData {
        NiPoint3 Min, Max;
    };
    BSTHashMap<unsigned, ObjectVisibilityData, BSTDefaultScatterTable> ObjectVisibilityMap;
    virtual bool Load(TESFile*);
};

// src: PC_PDB_2019 0x1401b8900
bool BGSObjectVisibilityManager::Load(TESFile* apFile)
{
    bool loaded = true;
    if (static_cast<unsigned char>(apFile->GetTESForm()) != 0x9e) {
        loaded = false;
    } else {
        TESForm_LoadForm(this, apFile);
        TESForm_SetInitialized(this, false);
        unsigned uicurrentObjectID = 0;
        CHUNK_ID chunk;
        while ((chunk = apFile->GetTESChunk()) != 0) {
            switch (chunk) {
            case 'XDNI':
                apFile->GetChunkData(&uicurrentObjectID, sizeof(uicurrentObjectID));
                TESForm_AddCompileIndex(uicurrentObjectID, apFile);
                break;
            case 'ATAD': {
                ObjectVisibilityData data = {
                    {NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z},
                    {NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z}
                };
                BSStreamer::ScrapStreamer reader;
                reader.uiSize = apFile->m_actualChunkSize;
                reader.Allocate();
                reader.pLoc = reader.BufferA;
                reader.usVersion = apFile->m_currentform.sFormVersion;
                if (apFile->GetChunkData(reader.BufferA, reader.uiSize)) {
                    unsigned char* dest = reinterpret_cast<unsigned char*>(&data.Min);
                    for (size_t n = sizeof(data.Min); n; --n)
                        *dest++ = *reader.pLoc++;
                    dest = reinterpret_cast<unsigned char*>(&data.Max);
                    for (size_t n = sizeof(data.Max); n; --n)
                        *dest++ = *reader.pLoc++;
                }
                reader.Free();
                unsigned crc;
                BSCRC32::GenerateCRC(crc, uicurrentObjectID, 0);
                const unsigned hash = crc;
                auto& table = ObjectVisibilityMap.table;
                BSTDefaultScatterTable<unsigned, ObjectVisibilityData>::NoOpPreviousValueFunctor functor;
                while (!table.SetAt(table.pTable, hash, uicurrentObjectID, data, functor))
                    table.Rehash();
                break;
            }
            }
            if (!apFile->NextChunk())
                break;
        }
    }
    return loaded;
}
}   // namespace ns_BGSObjectVisibilityManager_Load

// @f4 0x1401b8b10
namespace ns_BGSObjectVisibilityManager_InitItemImpl {
// src: PC_PDB_2019 0x1401b8b10

void SetDwordBitAt10Mask8(uint32_t* apFlagsOwner, bool abSet);

// Result of walking the visibility table (returned through a hidden pointer, unused here).
struct VisibilityWalkResult
{
    VisibilityWalkResult();
    uint32_t uiVisited;
};

struct ObjectVisibilityTable
{
    VisibilityWalkResult BSTScatterTableBase_ForEachImpl_lambda_731d8674();
};

class BGSObjectVisibilityManager
{
public:
    virtual void InitItemImpl();

    bool IsInitialized() const { return ((uiFormFlags >> 3) & 1) != 0; }

    void* pTESFormPadding08;
    uint32_t uiFormFlags;                         // 0x10
    uint32_t uiFormID;                            // 0x14
    uint64_t uiFormData18;                        // 0x18
    uint64_t uiSingleton20;                       // 0x20
    ObjectVisibilityTable ObjectVisibilityMap;    // 0x28
};

void BGSObjectVisibilityManager::InitItemImpl()
{
    if (!IsInitialized())
    {
        ObjectVisibilityMap.BSTScatterTableBase_ForEachImpl_lambda_731d8674();
        SetDwordBitAt10Mask8(reinterpret_cast<uint32_t*>(this), true);
    }
}
}   // namespace ns_BGSObjectVisibilityManager_InitItemImpl

// @f4 0x1401b8b50
namespace ns_BGSObjectVisibilityManager_ClearData {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct EntryValue;

// One slot of the table; an unused slot has no next pointer.
struct TableEntry
{
    uint32_t key;
    uint32_t value[7];
    TableEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_u_int_BGSObjectVisibilityManager_ObjectVisibilityData(TableEntry* entry, uint32_t* value);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct TableOwner
{
    uint8_t reserved00[0x28];
    uint32_t reserved28;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t growth;
    TableEntry* sentinel;
    uint64_t allocator;
    TableEntry* entries;

    void BGSObjectVisibilityManager_ClearData();
};

// Destroys every used entry, releases the entry storage and leaves the table empty.
void TableOwner::BGSObjectVisibilityManager_ClearData()
{
    if (entries)
    {
        TableEntry* entry = entries;
        for (uint32_t remaining = capacity; remaining;)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_u_int_BGSObjectVisibilityManager_ObjectVisibilityData(entry, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeMemory(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
    }
    growth = 0;
}
}   // namespace ns_BGSObjectVisibilityManager_ClearData

// @f4 0x1401b9080
namespace ns_BGSObjectVisibilityManager_RemoveReference {
struct Def {
	char pad[0x18];
	uint16_t flag0 : 1;
	uint16_t enabled : 1;
	bool IsEnabled() const { return enabled; }
};
struct Source {
	char pad[0xe0];
	Def* def;
};

struct Table {
	int x;
};

uint32_t* TESObjectREFR_GetHandle(Source* src, uint32_t* out);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t id, int flag);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectVisibilityManager(Table* table, void* a, uint32_t b, uint32_t* c, uint8_t* out);

struct Owner {
	char pad0[0x58];
	Table table;
	char pad1[0x78 - 0x58 - sizeof(Table)];
	void* member78;

	void BGSObjectVisibilityManager_RemoveReference(Source* src);
};

void Owner::BGSObjectVisibilityManager_RemoveReference(Source* src)
{
	if (src->def->IsEnabled()) {
		uint32_t tmp1;
		uint32_t* id = TESObjectREFR_GetHandle(src, &tmp1);
		uint32_t converted;
		BSCRC32_GenerateCRC_u_int_u_int_u_int(&converted, *id, 0);
		uint8_t tmp2;
		BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectVisibilityManager(&table, member78, converted, id, &tmp2);
	}
}
}   // namespace ns_BGSObjectVisibilityManager_RemoveReference

// @f4 0x1401b9100
namespace ns_BGSObjectVisibilityManager_CalculateVisibilityCount {
struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(const Point3& source) : x(source.x), y(source.y), z(source.z) {}
};

struct SegmentQuery
{
    Point3 origin;
    Point3 direction;
    float lengthSquared;

    SegmentQuery(const Point3& start, const Point3& end)
        : origin(start)
    {
        direction.x = end.x - origin.x;
        direction.y = end.y - origin.y;
        direction.z = end.z - origin.z;
        lengthSquared = (direction.y * direction.y + direction.x * direction.x)
                      + direction.z * direction.z;
    }
};

struct SegmentVisitor
{
    const SegmentQuery* query;
    uint32_t* result;
    const uint32_t* filter;
};

struct SegmentTable;
struct SegmentIndex
{
    uint32_t BGSObjectVisibilityManager_CalculateVisibilityCount(const Point3& start, const Point3& end, uint32_t filter);
};

void BSTScatterTableBase_ForEachImpl_lambda_66bfe804(SegmentTable* table, const SegmentVisitor& visitor);

uint32_t SegmentIndex::BGSObjectVisibilityManager_CalculateVisibilityCount(const Point3& start, const Point3& end, uint32_t filter)
{
    const SegmentQuery query(start, end);
    uint32_t result = 0;
    const SegmentVisitor visitor = { &query, &result, &filter };
    const size_t segmentTableOffset = 0x58;
    SegmentTable* table = reinterpret_cast<SegmentTable*>(reinterpret_cast<uint8_t*>(this)
                                                         + segmentTableOffset);
    BSTScatterTableBase_ForEachImpl_lambda_66bfe804(table, visitor);
    return result;
}
}   // namespace ns_BGSObjectVisibilityManager_CalculateVisibilityCount

// @f4 0x1401b91b0
namespace ns_BGSObjectVisibilityManager_ObjectVisibilityData_LoadFrom {
// Nothing names this function: it reads no data and no string, it has no symbol
// of its own, and neither has the routine it does its work through, so it keeps
// its address.
//
// It fills two consecutive blocks of the object it is given, twelve bytes apart,
// by handing each position to the routine that does the reading.  That routine
// keeps its own place - it steps over the bytes it has taken one at a time - and
// hands the reader back for the next block, so the second read picks up where the
// first one stopped and the pair reads as one chain.  Nothing the routine reports
// about the object is looked at here: only the reader is passed along, and what
// the second read ends with is what this function hands back.
//
// The reader is only ever handed along and never inspected, so it is an
// incomplete type rather than a modelled layout.  The object is only ever pointed
// into: nothing is read from it or written to it here, twelve bytes is all the
// spacing of the two positions says about each block, and which fields of the
// object those positions belong to is not visible from here.
struct Stream;

extern Stream* BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiPoint3(Stream* stream, void* position);

Stream* BGSObjectVisibilityManager_ObjectVisibilityData_LoadFrom(char* object, Stream* stream)
{
    return BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiPoint3(BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiPoint3(stream, object), object + 0xc);
}
}   // namespace ns_BGSObjectVisibilityManager_ObjectVisibilityData_LoadFrom

// @f4 0x1401b9210
namespace ns_lambda_731d8674_operator_call {
// Stand-in for the form class used here: the check is the virtual at table offset 0x170,
// the forty-seventh slot.
class FormObject
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual bool Unk170();
};

FormObject* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_SetInGameFormFlags(FormObject* form, int16_t kind, bool flag);

// Resolves the form, asks it whether it may be handled, and passes it on with mode 2.
int32_t lambda_731d8674_operator_call(void* context, uint32_t formID)
{
    FormObject* form = TESForm_GetFormByNumericID(formID);
    if (form && form->Unk170())
        TESForm_SetInGameFormFlags(form, 2, true);
    return 1;
}
}   // namespace ns_lambda_731d8674_operator_call

// @f4 0x1401b9260
namespace ns_lambda_731d8674_helper_func_cdecl {
class FormObject
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual bool Unk170();
};

FormObject* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_SetInGameFormFlags(FormObject* form, int16_t kind, bool flag);

int32_t lambda_731d8674_helper_func_cdecl(uint32_t formID)
{
    FormObject* form = TESForm_GetFormByNumericID(formID);
    if (form && form->Unk170())
        TESForm_SetInGameFormFlags(form, 2, true);
    return 1;
}
}   // namespace ns_lambda_731d8674_helper_func_cdecl

// @f4 0x1401b92e0
namespace ns_lambda_66bfe804_operator_call {
struct SphereQuery {
    uint16_t flags;
    uint8_t layer;
    uint8_t mode;
    float x;
    float y;
    float z;
    float radius;
};

struct QueryTarget {
    char pad[0x40];
    float x;
    float y;
    float z;
    char pad4c[0x14];
    float radius;
};

struct CountingVisitor {
    void* context;
    uint32_t* found;
    uint32_t* limit;

    int Visit(void* unused, QueryTarget& target);
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_LineSegment_CombatMathUtilities_Sphere(void* context, SphereQuery* query);
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_LineSegment_CombatMathUtilities_Box(void* context, QueryTarget* target);

// src: reasoned name (counts targets that pass both tests; keeps going while under the limit)
int CountingVisitor::Visit(void* unused, QueryTarget& target)
{
    SphereQuery query;
    query.flags = 0;
    query.layer = CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
    query.mode = 0;
    query.x = target.x;
    query.y = target.y;
    query.z = target.z;
    query.radius = target.radius;
    if (CombatMathUtilities_CheckIntersection_CombatMathUtilities_LineSegment_CombatMathUtilities_Sphere(context, &query) && CombatMathUtilities_CheckIntersection_CombatMathUtilities_LineSegment_CombatMathUtilities_Box(context, &target))
        ++*found;
    return *found < *limit;
}
}   // namespace ns_lambda_66bfe804_operator_call

// @f4 0x1401b93a0
namespace ns_lambda_7e33fe44_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_7e33fe44_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_7e33fe44_operator_call

// @f4 0x1401b9420
namespace ns_lambda_1b74511e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1b74511e_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_1b74511e_operator_call

// @f4 0x1401b94b0
namespace ns_lambda_e1b13c7c_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e1b13c7c_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_e1b13c7c_operator_call

// @f4 0x1401b9500
namespace ns_lambda_e1b13c7c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e1b13c7c_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_e1b13c7c_helper_func_cdecl

// @f4 0x1401b9580
namespace ns_lambda_786b970c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_786b970c_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_786b970c_operator_call

// @f4 0x1401b95a0
namespace ns_lambda_786b970c_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_786b970c_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_786b970c_helper_func_cdecl

// @f4 0x1401b95d0
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiPoint3 {
struct Stream
{
    char pad00[0x10];
    const uint8_t* cursor;              // 0x10

    Stream* BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiPoint3(uint8_t* dst);
};

Stream* Stream::BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiPoint3(uint8_t* dst)
{
    for (int i = 0; i < 2; ++i)
    {
        dst[0] = *cursor;
        ++cursor;
        dst[1] = *cursor;
        ++cursor;
        dst[2] = *cursor;
        ++cursor;
        dst[3] = *cursor;
        ++cursor;
        dst[4] = *cursor;
        ++cursor;
        dst[5] = *cursor;
        ++cursor;
        dst += 6;
    }
    return this;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiPoint3

// @f4 0x1401b9650
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectVisibilityManager {
struct VisibilityEntry {
    uint32_t handle;
    uint8_t visibilityData[0x7c];
    VisibilityEntry* next;
    uint64_t storage;
};

struct VisibilityTable {
    uint32_t capacityMask;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    VisibilityEntry* chainEnd;

    bool BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectVisibilityManager(VisibilityEntry* entries, uint32_t hash,
                       const uint32_t& handle, const void* predicate);
};

bool VisibilityTable::BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectVisibilityManager(VisibilityEntry* entries, uint32_t hash,
                                    const uint32_t& handle, const void*) {
    bool removed = false;
    if (entries) {
        VisibilityEntry* entry = entries + ((capacity - 1) & hash);
        if (entry->next) {
            const uint32_t key = handle;
            VisibilityEntry* previous = 0;
            do {
                if (entry->handle == key) {
                    VisibilityEntry* next = entry->next;
                    removed = true;
                    if (next == chainEnd) {
                        if (previous)
                            previous->next = chainEnd;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectVisibilityManager

// @f4 0x1401b9750
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_66bfe804 {
// src: PC_PDB_2019 0x1401b9750

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct QueryTarget
{
    float fData[28];
};

struct CountingVisitor
{
    int Visit(void* apUnused, QueryTarget& arTarget);
};

// src: PC_PDB_2019 (BSTScatterTableEntry of a handle/box pair)
struct VisibilityBoxEntry
{
    unsigned int uiHandle;
    __declspec(align(16)) float fBoxData[28];
    VisibilityBoxEntry* pNext;
};

// src: PC_PDB_2019 (BSTScatterTableBase), the fields ForEachImpl reads
class VisibilityBoxTable
{
public:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    char pad08[0x20 - 0x08];
    VisibilityBoxEntry* pTable;
};

static bool IsEmpty(const VisibilityBoxEntry* cur, const VisibilityBoxEntry* end)
{
    return cur < end && cur->pNext == 0;
}

void BSTScatterTableBase_ForEachImpl_lambda_66bfe804(const VisibilityBoxTable* t, CountingVisitor& aFunctor)
{
    VisibilityBoxEntry* end = 0;
    VisibilityBoxEntry* it = 0;
    VisibilityBoxEntry* pEnd = 0;
    if (t->pTable) {
        it = t->pTable;
        pEnd = t->pTable + t->uiCapacity;
        while (IsEmpty(it, pEnd))
            ++it;
    }
    if (t->pTable)
        end = t->pTable + t->uiCapacity;

    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (it != end) {
        if (eResult != BSContainer::kContinue)
            break;
        char cUnused;
        eResult = static_cast<BSContainer::ForEachResult>(
            aFunctor.Visit(&cUnused, *reinterpret_cast<QueryTarget*>(&it->fBoxData)));
        do {
            ++it;
        } while (it < pEnd && !it->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_66bfe804

// @f4 0x1401b9810
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_731d8674 {
struct Form
{
    typedef bool (*Predicate)(Form*);
    static const size_t EligibilitySlot = 0x170 / sizeof(Predicate);
    const Predicate* vtable;

    bool IsEligible()
    {
        return vtable[EligibilitySlot](this);
    }
};

Form* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_SetInGameFormFlags(Form* form, uint16_t flags, bool enabled);

struct Entry
{
    uint32_t formID;
    uint32_t changeFlags;
    void* data;
    void* previousData;
    void* auxiliaryData;
    Entry* next;
};

struct EntryIterator
{
    Entry* current;
    Entry* end;

    void SkipEmpty()
    {
        bool found = false;
        while (!found && current < end)
        {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance()
    {
        do
        {
            ++current;
        } while (current < end && !current->next);
    }
};

struct ChangeTable
{
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    EntryIterator Begin() const
    {
        EntryIterator iterator = { 0, 0 };
        if (entries)
        {
            iterator.current = entries;
            iterator.end = entries + capacity;
            iterator.SkipEmpty();
        }
        return iterator;
    }

    Entry* End() const
    {
        return entries ? entries + capacity : 0;
    }

    void BSTScatterTableBase_ForEachImpl_lambda_731d8674();
};

void ChangeTable::BSTScatterTableBase_ForEachImpl_lambda_731d8674()
{
    EntryIterator iterator = Begin();
    Entry* end = End();
    for (; iterator.current != end; iterator.Advance())
    {
        Form* form = TESForm_GetFormByNumericID(iterator.current->formID);
        if (form && form->IsEligible())
            TESForm_SetInGameFormFlags(form, 2, true);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_731d8674

// @f4 0x1401b98e0
namespace ns_BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager {
class BGSObjectVisibilityManager
{
public:
    struct ObjectVisibilityData
    {
        NiPoint3 Min;
        NiPoint3 Max;
        ObjectVisibilityData& operator=(const ObjectVisibilityData& r) { Min.x = r.Min.x; Min.y = r.Min.y; Min.z = r.Min.z; Max.x = r.Max.x; Max.y = r.Max.y; Max.z = r.Max.z; return *this; }
    };
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef Key KeyType;
};

template <class Traits>
class BSTScatterTableKernel : Traits, BSTScatterTableDefaultHashPolicy<typename Traits::KeyType>
{
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;

public:
    template <class Value>
    bool GetAt(const Entry* apTable, unsigned int auiHashValue, const Key& aKey, Value& aValue) const;
};

typedef BGSObjectVisibilityManager::ObjectVisibilityData ObjectVisibilityData;
typedef BSTScatterTableEntry<unsigned int, ObjectVisibilityData, BSTScatterTableDefaultKVStorage> ObjectVisibilityEntry;
typedef BSTScatterTableTraits<unsigned int, ObjectVisibilityData, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<ObjectVisibilityEntry>, 8>
    ObjectVisibilityTableTraits;

// src: PC_PDB_2019 0x1401b98e0
template <>
template <>
bool BSTScatterTableKernel<ObjectVisibilityTableTraits>::GetAt<ObjectVisibilityData>(
    const ObjectVisibilityEntry* apTable, unsigned int auiHashValue, const unsigned int& aKey,
    ObjectVisibilityData& aValue) const
{
    const Entry* found = 0;
    if (apTable)
    {
        const Entry* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry && entry->pNext)
        {
            const Key key = aKey;
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != pTerminator);
        }
    }
    const bool ok = found != 0;
    if (ok)
        aValue = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager

// @f4 0x1401b9970
namespace ns_TESFile_GetChunkDataStructStream_BGSObjectVisibilityManager_ObjectVisibilityData {
namespace BGSObjectVisibilityManager {
struct ObjectVisibilityData {
    NiPoint3 Min;
    NiPoint3 Max;
};
}

class BSStreamer {
public:
    class ScrapAllocator {
    protected:
        void Allocate();
        void Free();

        char* pBuffer;
        uint32_t uiSize;
    };

    class ScrapStream : public ScrapAllocator {
    public:
        ScrapStream(uint32_t auiSize, const uint16_t& arVersion)
        {
            uiSize = auiSize;
            Allocate();
            pCurrent = pBuffer;
            usVersion = arVersion;
        }
        void Release() { Free(); }

        char* GetBuffer() const { return pBuffer; }
        uint32_t GetSize() const { return uiSize; }

        void Read(void* apDest, size_t auiBytes)
        {
            char* pDest = static_cast<char*>(apDest);
            for (size_t i = 0; i < auiBytes; ++i) {
                *pDest++ = *pCurrent++;
            }
        }

        char* pCurrent;
        uint16_t usVersion;
    };
};

inline BSStreamer::ScrapStream& operator>>(BSStreamer::ScrapStream& arStream, NiPoint3& arPoint)
{
    arStream.Read(&arPoint, sizeof(NiPoint3));
    return arStream;
}

struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t vcVersion;
};

class TESFile {
public:
    bool GetChunkData(void* apData, uint32_t auiSize);

    template <class T>
    bool GetChunkDataStructStream(T& aStruct);

    uint8_t kHeaderData[0x29c];
    FORM m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// src: PC_PDB_2019 0x1401b9970
template <>
bool TESFile::GetChunkDataStructStream<BGSObjectVisibilityManager::ObjectVisibilityData>(BGSObjectVisibilityManager::ObjectVisibilityData& aStruct)
{
    BSStreamer::ScrapStream buffer(m_actualChunkSize, m_currentform.formVersion);
    bool bResult = GetChunkData(buffer.GetBuffer(), buffer.GetSize());
    if (bResult) {
        buffer >> aStruct.Min >> aStruct.Max;
    }
    buffer.Release();
    return bResult;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_BGSObjectVisibilityManager_ObjectVisibilityData

// @f4 0x1401b9a20
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BGSObjectVisibilityManager {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_BGSObjectVisibilityManager(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 40) {
            void*& next = *reinterpret_cast<void**>(entry + 32);
            if (next) {
                destroy(entry, entry + 4);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSObjectVisibilityManager
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401b9ae0
namespace ns_BSTScatterTableBase_KillTable_BGSObjectVisibilityManager_2 {
struct OwnedObject;

struct HashEntry
{
    uint32_t key;
    uint32_t unk04;
    uint64_t unk08;
    uint8_t value[0x70];
    void* unk80;
    uint64_t unk88;
};

struct HashTable
{
    int unk00;
    uint32_t count;
    uint32_t limit;
    uint32_t unk0C;
    void* end;
    int unk18;
    HashEntry* buckets;
};

typedef void (*ReleaseEntryFn)(uint32_t* key, uint8_t* value);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t*, int*);
void MemoryManager_Deallocate(uint64_t*,void*,int);

void BSTScatterTableBase_KillTable_BGSObjectVisibilityManager_2(HashTable* table, ReleaseEntryFn release, bool freeBuckets)
{
    HashEntry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->unk80 != 0)
            {
                uint32_t key = entry->key;
                release(&key, entry->value);
                entry->unk80 = 0;
            }
            ++entry;
        }
        if (freeBuckets)
        {
            HashEntry* block = table->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (void*)((OwnedObject*)block), 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSObjectVisibilityManager_2

// @f4 0x1401b9ef0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSObjectVisibilityManager(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BGSObjectVisibilityManager(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager

// @f4 0x1401b9f80
namespace ns_BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager_2 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSObjectVisibilityManager_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BGSObjectVisibilityManager_2(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager_2

// @f4 0x1401ba6c0
namespace ns_BSTScatterTableBase_dtor_BGSObjectVisibilityManager {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_u_int_BGSObjectVisibilityManager_ObjectVisibilityData(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_BGSObjectVisibilityManager(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 32)) {
                BSTScatterTableKernel_NoOpFunctor_u_int_BGSObjectVisibilityManager_ObjectVisibilityData(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 32) = nullptr;
            }
            entries += 40;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSObjectVisibilityManager

// @f4 0x1401ba780
namespace ns_BSTScatterTableBase_dtor_BGSObjectVisibilityManager_2 {
extern "C" void BSTScatterTableKernel_NoOpFunctor_BGSObjectVisibilityManager(void* a, void* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Elem {
    uint32_t unk00;
    uint8_t unk04[0xc];
    uint8_t unk10[0x70];
    void* unk80;
};

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    Elem* unk20;
};

extern "C" void BSTScatterTableBase_dtor_BGSObjectVisibilityManager_2(Cls* self)
{
    Elem* elem = self->unk20;
    if (elem != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (elem->unk80 != nullptr) {
                    uint32_t v = elem->unk00;
                    uint32_t tmp = v;
                    BSTScatterTableKernel_NoOpFunctor_BGSObjectVisibilityManager(&tmp, elem->unk10);
                    elem->unk80 = nullptr;
                }
                elem = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(elem) + 0x90);
            } while (count != 0);
        }
        Elem* block = self->unk20;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->unk20 = nullptr;
        self->unk0c = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
    self->unk0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSObjectVisibilityManager_2

// @f4 0x1401ba8f0
namespace ns_BSTTuple_CombatMathUtilities_Box_float_operator_assign {
uint64_t BSTTuple_CombatMathUtilities_Box_float_operator_assign(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == arg1) {
        return arg1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    const float value4 = *reinterpret_cast<const float*>(arg2 + 0x1c);
    const float value5 = *reinterpret_cast<const float*>(arg2 + 0x18);
    const float value6 = *reinterpret_cast<const float*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value3;
    *reinterpret_cast<float*>(arg1 + 0x14) = value6;
    *reinterpret_cast<float*>(arg1 + 0x18) = value5;
    *reinterpret_cast<float*>(arg1 + 0x1c) = value4;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    const float value12 = *reinterpret_cast<const float*>(arg2 + 0x24);
    const float value13 = *reinterpret_cast<const float*>(arg2 + 0x28);
    const float value14 = *reinterpret_cast<const float*>(arg2 + 0x2c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value11;
    *reinterpret_cast<float*>(arg1 + 0x24) = value12;
    *reinterpret_cast<float*>(arg1 + 0x28) = value13;
    *reinterpret_cast<float*>(arg1 + 0x2c) = value14;
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    const float value20 = *reinterpret_cast<const float*>(arg2 + 0x34);
    const float value21 = *reinterpret_cast<const float*>(arg2 + 0x38);
    const float value22 = *reinterpret_cast<const float*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value19;
    *reinterpret_cast<float*>(arg1 + 0x34) = value20;
    *reinterpret_cast<float*>(arg1 + 0x38) = value21;
    *reinterpret_cast<float*>(arg1 + 0x3c) = value22;
    const uint32_t value27 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = value27;
    const uint32_t value29 = *reinterpret_cast<const uint32_t*>(arg2 + 0x44);
    *reinterpret_cast<uint32_t*>(arg1 + 0x44) = value29;
    const uint32_t value31 = *reinterpret_cast<const uint32_t*>(arg2 + 0x48);
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = value31;
    const uint32_t value33 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4c) = value33;
    const uint32_t value35 = *reinterpret_cast<const uint32_t*>(arg2 + 0x50);
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = value35;
    const uint32_t value37 = *reinterpret_cast<const uint32_t*>(arg2 + 0x54);
    *reinterpret_cast<uint32_t*>(arg1 + 0x54) = value37;
    const uint32_t value39 = *reinterpret_cast<const uint32_t*>(arg2 + 0x60);
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = value39;
    return arg1;
}
}   // namespace ns_BSTTuple_CombatMathUtilities_Box_float_operator_assign

// @f4 0x1401ba9a0
namespace ns_CombatMathUtilities_Box_operator_assign {
struct Object;
struct Entry;

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0xc];
    uint32_t unknown010;
    float unknown014;
    float unknown018;
    float unknown01c;
    uint32_t unknown020;
    float unknown024;
    float unknown028;
    float unknown02c;
    uint32_t unknown030;
    float unknown034;
    float unknown038;
    float unknown03c;
    uint32_t unknown040;
    uint32_t unknown044;
    uint32_t unknown048;
    uint32_t unknown04c;
    uint32_t unknown050;
    uint32_t unknown054;
};

struct Entry
{
    uint32_t unknown000;
    uint8_t unknown004[0xc];
    uint32_t unknown010;
    float unknown014;
    float unknown018;
    float unknown01c;
    uint32_t unknown020;
    float unknown024;
    float unknown028;
    float unknown02c;
    uint32_t unknown030;
    float unknown034;
    float unknown038;
    float unknown03c;
    uint32_t unknown040;
    uint32_t unknown044;
    uint32_t unknown048;
    uint32_t unknown04c;
    uint32_t unknown050;
    uint32_t unknown054;
};

Object* CombatMathUtilities_Box_operator_assign(Object* object, Entry* entry)
{
    float amount;
    float scale;
    float factor;

    object->unknown000 = entry->unknown000;
    amount = entry->unknown01c;
    scale = entry->unknown018;
    factor = entry->unknown014;
    object->unknown010 = entry->unknown010;
    object->unknown014 = factor;
    object->unknown018 = scale;
    object->unknown01c = amount;
    amount = entry->unknown024;
    scale = entry->unknown028;
    factor = entry->unknown02c;
    object->unknown020 = entry->unknown020;
    object->unknown024 = amount;
    object->unknown028 = scale;
    object->unknown02c = factor;
    amount = entry->unknown034;
    scale = entry->unknown038;
    factor = entry->unknown03c;
    object->unknown030 = entry->unknown030;
    object->unknown034 = amount;
    object->unknown038 = scale;
    object->unknown03c = factor;
    object->unknown040 = entry->unknown040;
    object->unknown044 = entry->unknown044;
    object->unknown048 = entry->unknown048;
    object->unknown04c = entry->unknown04c;
    object->unknown050 = entry->unknown050;
    object->unknown054 = entry->unknown054;
    return object;
}
}   // namespace ns_CombatMathUtilities_Box_operator_assign

// @f4 0x1401baa40
namespace ns_BSTScatterTableKernel_NoOpPreviousValueFunctor_operator_assign_BGSObjectVisibilityManager_ObjectVisibilityData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpPreviousValueFunctor_operator_assign_BGSObjectVisibilityManager_ObjectVisibilityData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpPreviousValueFunctor_operator_assign_BGSObjectVisibilityManager_ObjectVisibilityData

// @f4 0x1401baa50
namespace ns_BSTScatterTableKernel_NoOpPreviousValueFunctor_operator_assign_BSTTuple_CombatMathUtilities_Box_float {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpPreviousValueFunctor_operator_assign_BSTTuple_CombatMathUtilities_Box_float()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpPreviousValueFunctor_operator_assign_BSTTuple_CombatMathUtilities_Box_float

// @f4 0x1401baa60
namespace ns_BGSObjectVisibilityManager_ObjectVisibilityData_operator_assign {
struct DataBlock
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
};

extern "C" DataBlock* BGSObjectVisibilityManager_ObjectVisibilityData_operator_assign(DataBlock* dest, DataBlock* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;

    return dest;
}
}   // namespace ns_BGSObjectVisibilityManager_ObjectVisibilityData_operator_assign

// @f4 0x1401baa90
namespace ns_BSTScatterTableBase_ConstIterator_operator_ne_BGSObjectVisibilityManager {
class NiObject {
public:
    bool BSTScatterTableBase_ConstIterator_operator_ne_BGSObjectVisibilityManager(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTScatterTableBase_ConstIterator_operator_ne_BGSObjectVisibilityManager(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_operator_ne_BGSObjectVisibilityManager

// @f4 0x1401baaa0
namespace ns_BSTScatterTableBase_ConstIterator_operator_ne_BGSObjectVisibilityManager_2 {
class NiObject {
public:
    bool BSTScatterTableBase_ConstIterator_operator_ne_BGSObjectVisibilityManager_2(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTScatterTableBase_ConstIterator_operator_ne_BGSObjectVisibilityManager_2(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_operator_ne_BGSObjectVisibilityManager_2

// @f4 0x1401baab0
namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_BGSObjectVisibilityManager {
struct Entry {
    char payload[0x20];
    void* marker;
};

struct Iterator {
    Entry* current;
    Entry* end;
};

Iterator* BSTScatterTableBase_ConstIterator_operator_inc_BGSObjectVisibilityManager(Iterator* iterator)
{
    do {
        ++iterator->current;
    } while (iterator->current < iterator->end && !iterator->current->marker);
    return iterator;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_BGSObjectVisibilityManager

// @f4 0x1401baad0
namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_BGSObjectVisibilityManager_2 {
struct Element
{
    uint8_t unknown000[0x80];
    uint64_t unknown080;
    uint8_t unknown088[8];
};

struct Container
{
    Element* current;
    Element* end;
};

Container* BSTScatterTableBase_ConstIterator_operator_inc_BGSObjectVisibilityManager_2(Container* object)
{
    Element* end = object->end;
    do
    {
        object->current += 1;
    } while (object->current < end && object->current->unknown080 == 0);
    return object;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_BGSObjectVisibilityManager_2

// @f4 0x1401bab00
namespace ns_BSTScatterTableKernel_AlwaysMatchFunctor_operator_call_BGSObjectVisibilityManager {
// Always true (a trivial override).
bool BSTScatterTableKernel_AlwaysMatchFunctor_operator_call_BGSObjectVisibilityManager()
{
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchFunctor_operator_call_BGSObjectVisibilityManager

// @f4 0x1401bab10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSObjectVisibilityManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSObjectVisibilityManager(void** self, uint32_t flags) {
    self[4] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSObjectVisibilityManager

// @f4 0x1401bab60
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSObjectVisibilityManager_2 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x80];
    void* ptr80;
};

extern "C" Cls* BSTScatterTableEntry_scalar_deleting_dtor_BGSObjectVisibilityManager_2(Cls* self, uint32_t flags)
{
    self->ptr80 = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSObjectVisibilityManager_2

// @f4 0x1401babb0
namespace ns_BGSObjectVisibilityManager_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member28
{
	char data[0x30];
};

struct Member58
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
	Member58 k58;
};
extern void* BGSObjectVisibilityManager_vftable[];
void BGSObjectVisibilityManager_ClearData(Object* apThis);
void BSTScatterTableBase_dtor_BGSObjectVisibilityManager_2(void* apThis);
void BSTScatterTableBase_dtor_BGSObjectVisibilityManager(void* apThis);
void TESForm_dtor(Object* apThis);

Object* BGSObjectVisibilityManager_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = BGSObjectVisibilityManager_vftable;
	BGSObjectVisibilityManager_ClearData(apThis);
	BSTScatterTableBase_dtor_BGSObjectVisibilityManager_2(&apThis->k58);
	BSTScatterTableBase_dtor_BGSObjectVisibilityManager(&apThis->k28);
	TESForm_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BGSObjectVisibilityManager_scalar_deleting_dtor

// @f4 0x1401bac30
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSObjectVisibilityManager {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 40-byte element stride.
void* Allocate40ByteEntries(void*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<size_t>(count) * 40, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSObjectVisibilityManager

// @f4 0x1401bac80
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSObjectVisibilityManager_2 {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 144-byte element stride.
void* Allocate144ByteEntries(void*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<size_t>(count) * 144, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSObjectVisibilityManager_2

// @f4 0x1401bad90
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSObjectVisibilityManager {
void BSTScatterTableKernel_ConstructEntry_BGSObjectVisibilityManager(uint32_t *argument1,uint64_t argument2,uint32_t *argument3,uint32_t *argument4)

{

  if (argument1 != (uint32_t *)0x0) {

    *argument1 = *argument3;

    argument1[1] = *argument4;

    argument1[2] = argument4[1];

    argument1[3] = argument4[2];

    argument1[4] = argument4[3];

    argument1[5] = argument4[4];

    argument1[6] = argument4[5];

    *(uint64_t *)(argument1 + 8) = argument2;

  }

  return;

}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSObjectVisibilityManager

// @f4 0x1401badd0
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSObjectVisibilityManager_2 {
void BSTScatterTableKernel_ConstructEntry_BGSObjectVisibilityManager_2(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (arg1 == 0) {
        return;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value3;
    const __m128 value5 = _mm_load_ps(reinterpret_cast<const float*>(arg4 + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x20), value5);
    const __m128 value7 = _mm_load_ps(reinterpret_cast<const float*>(arg4 + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x30), value7);
    const __m128 value9 = _mm_load_ps(reinterpret_cast<const float*>(arg4 + 0x30));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x40), value9);
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg4 + 0x40);
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = arg2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = value11;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg4 + 0x44);
    *reinterpret_cast<uint32_t*>(arg1 + 0x54) = value14;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg4 + 0x48);
    *reinterpret_cast<uint32_t*>(arg1 + 0x58) = value16;
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arg4 + 0x4c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x5c) = value18;
    const uint32_t value20 = *reinterpret_cast<const uint32_t*>(arg4 + 0x50);
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = value20;
    const uint32_t value22 = *reinterpret_cast<const uint32_t*>(arg4 + 0x54);
    *reinterpret_cast<uint32_t*>(arg1 + 0x64) = value22;
    const uint32_t value24 = *reinterpret_cast<const uint32_t*>(arg4 + 0x60);
    *reinterpret_cast<uint32_t*>(arg1 + 0x70) = value24;
    return;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSObjectVisibilityManager_2

// @f4 0x1401bae40
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSObjectVisibilityManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSObjectVisibilityManager(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSObjectVisibilityManager

// @f4 0x1401bae80
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSObjectVisibilityManager_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSObjectVisibilityManager_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSObjectVisibilityManager_2

// @f4 0x1401baf40
namespace ns_BSTHashMapBase_GetAt_u_int_BGSObjectVisibilityManager_ObjectVisibilityData {
// BSTHashMapBase_GetAt_u_int_BGSObjectVisibilityManager_ObjectVisibilityData: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_GetAt_u_int_BGSObjectVisibilityManager_ObjectVisibilityData(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_GetAt_u_int_BGSObjectVisibilityManager_ObjectVisibilityData(const uint32_t& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTHashMapBase_GetAt_u_int_BGSObjectVisibilityManager_ObjectVisibilityData

// @f4 0x1401bafa0
namespace ns_BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager_2 {
// One entry of the bucket chain.  src: reasoned name
struct HashEntry {
    uint32_t key;       // +0
    char pad004[0x1c];
    HashEntry* next;    // +0x20
};

// Table that keeps the bucket chains.  src: reasoned name
struct HashTable {
    char pad000[4];
    uint32_t mask;      // +4
    char pad008[8];
    HashEntry* sentinel;    // +0x10
};

// Finds the entry with the given key, walking the bucket chain.  src: reasoned name
HashEntry* BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager_2(HashTable* self, char* buckets, uint32_t hash, uint32_t* key)
{
    HashEntry* result = 0;
    if (buckets) {
        uint32_t mask = self->mask - 1;
        HashEntry* entry = (HashEntry*)(buckets + (uint64_t)(mask & hash) * 0x28);
        if (entry && entry->next) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != self->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager_2

// @f4 0x1401bb000
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BGSObjectVisibilityManager_ObjectVisibilityData {
// BSTScatterTableBase_GetAtImpl_u_int_BGSObjectVisibilityManager_ObjectVisibilityData: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_u_int_BGSObjectVisibilityManager_ObjectVisibilityData(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_u_int_BGSObjectVisibilityManager_ObjectVisibilityData(const uint32_t& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BGSObjectVisibilityManager_ObjectVisibilityData

// @f4 0x1401bb050
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager

// @f4 0x1401bb0b0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager_2 {
// One hash-table slot.
struct Slot
{
    unsigned char pad80[0x80];
    void* field80;            // 0x80
    unsigned char pad88[8];   // 0x88
};

// The table state.
struct Self
{
    uint32_t field0;          // 0x00
    uint32_t mask;            // 0x04
    uint32_t count;           // 0x08
    uint32_t cursor;          // 0x0c
};

// Takes the next free slot from the table.
extern "C" void* BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager_2(Self* self, void* base)
{
    uint32_t count = self->count;
    void* result = 0;

    if (count != 0)
    {
        uint32_t limit = self->mask - 1;
        size_t cursor = self->cursor;
        do
        {
            uint32_t index = (uint32_t)((cursor - 1) & limit);
            cursor = index;
            self->cursor = (uint32_t)cursor;

            Slot* slot = (Slot*)((char*)base + (size_t)index * 0x90);
            if (slot->field80 == 0)
                result = slot;
        }
        while (result == 0);

        self->count = count - 1;
    }

    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager_2

// @f4 0x1401bb110
namespace ns_BSTScatterTableKernel_GetOccupied_BGSObjectVisibilityManager {
// BSTScatterTableKernel_GetOccupied_BGSObjectVisibilityManager: the first entry in [a_begin, a_end) whose pointer at +0x20 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    void*    value;  // 20
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BGSObjectVisibilityManager(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSObjectVisibilityManager

// @f4 0x1401bb130
namespace ns_BSTScatterTableKernel_GetOccupied_BGSObjectVisibilityManager_2 {
// BSTScatterTableKernel_GetOccupied_BGSObjectVisibilityManager_2: the first entry in [a_begin, a_end) whose pointer at +0x80 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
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
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    void*    value;  // 80
    uint64_t unk88;  // 88
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BGSObjectVisibilityManager_2(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSObjectVisibilityManager_2

// @f4 0x1401bb150
namespace ns_BSTScatterTableKernel_HashToEntry_BGSObjectVisibilityManager {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSObjectVisibilityManager(void* a1, uint64_t a2, uint32_t a3)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(a1) + 4);
    uint64_t masked = static_cast<uint64_t>(val - 1) & a3;
    uint64_t offset = masked + (masked * 4);
    return a2 + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSObjectVisibilityManager

// @f4 0x1401bb170
namespace ns_BSTScatterTableKernel_HashToEntry_BGSObjectVisibilityManager_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSObjectVisibilityManager_2(void* a1, uint64_t a2, uint32_t a3)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(a1) + 4);
    uint64_t masked = static_cast<uint64_t>(val - 1) & a3;
    uint64_t offset = masked + (masked * 4);
    return a2 + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSObjectVisibilityManager_2

// @f4 0x1401bb190
namespace ns_BSTScatterTableKernel_HashToEntry_BGSObjectVisibilityManager_3 {
// One 0x90-byte bucket.  src: reasoned name
struct Bucket {
    char unknown000[0x90];
};

// A hash table with its capacity at +0x04.  src: reasoned name
struct Table {
    uint32_t unknown000;
    uint32_t capacity;

    Bucket* BSTScatterTableKernel_HashToEntry_BGSObjectVisibilityManager_3(Bucket* buckets, uint32_t hash) const;
};

// The bucket a hash falls in.
Bucket* Table::BSTScatterTableKernel_HashToEntry_BGSObjectVisibilityManager_3(Bucket* buckets, uint32_t hash) const
{
    return &buckets[(capacity - 1) & hash];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSObjectVisibilityManager_3

// @f4 0x1401bb1b0
namespace ns_BSTScatterTableKernel_HashToIndex_BGSObjectVisibilityManager {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSObjectVisibilityManager(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BGSObjectVisibilityManager

// @f4 0x1401bb1c0
namespace ns_BSTScatterTableKernel_HashToIndex_BGSObjectVisibilityManager_2 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSObjectVisibilityManager_2(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BGSObjectVisibilityManager_2

// @f4 0x1401bb1d0
namespace ns_BSTScatterTableKernel_InitializeTable_BGSObjectVisibilityManager {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
};


void BSTScatterTableKernel_InitializeTable_BGSObjectVisibilityManager(Object* apArg1, Object2* apArg2)
{
    if (apArg2 != 0 && apArg1->m4 != 0)
    {
        int value = apArg1->m4;
        int cur = value;
        Object3* cur2 = (Object3*)&apArg2->m20;
        do
        {
            cur2->m0 = 0;
            cur = cur - 1;
            cur2 = (Object3*)((uint8_t*)cur2 + 0x28);
        } while ((cur) != 0);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BGSObjectVisibilityManager

// @f4 0x1401bb1f0
namespace ns_BSTScatterTableKernel_InitializeTable_BGSObjectVisibilityManager_2 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class TESObjectREFR;
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle;
template <class T, class Handle>
class BSPointerHandle;
namespace CombatMathUtilities {
class Box;
}
template <class A, class B>
struct BSTTuple;
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;
template <class Key>
struct BSTScatterTableDefaultHashPolicy;
template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
    uint8_t pad0[0x80];
    BSTScatterTableEntry* pNext;
    uint8_t pad88[0x8];
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::EntryType EntryType;
    void InitializeTable(EntryType* apTable);
    uint8_t pad0[0x4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;
typedef BSTTuple<CombatMathUtilities::Box, float> BoxTuple;
typedef BSTScatterTableTraits<RefrHandle, BoxTuple, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<RefrHandle>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<RefrHandle, BoxTuple, BSTScatterTableDefaultKVStorage> >, 8> RefrBoxTraits;

// src: PC_PDB_2019 0x1401bb1f0
template <>
void BSTScatterTableKernel<RefrBoxTraits>::InitializeTable(EntryType* apTable)
{
    if (apTable != 0 && uiSize != 0)
    {
        unsigned int count = uiSize;
        EntryType* entry = apTable;
        do
        {
            entry->pNext = 0;
            --count;
            ++entry;
        } while (count != 0);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BGSObjectVisibilityManager_2

// @f4 0x1401bb220
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BGSObjectVisibilityManager_ObjectVisibilityData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_BGSObjectVisibilityManager_ObjectVisibilityData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BGSObjectVisibilityManager_ObjectVisibilityData

// @f4 0x1401bb230
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSObjectVisibilityManager {
void BSTScatterTableKernel_NoOpFunctor_BGSObjectVisibilityManager()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSObjectVisibilityManager

// @f4 0x1401bb240
namespace ns_CombatMathUtilities_Box_QCenter {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* CombatMathUtilities_Box_QCenter(UnkObject* self) {
    return &self->unk40;
}
}   // namespace ns_CombatMathUtilities_Box_QCenter

// @f4 0x1401bb250
namespace ns_CombatMathUtilities_Shape_QID {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint16_t value;
};

// Reads the value through argument 1.
uint16_t CombatMathUtilities_Shape_QID(Owner* p) { return p->value; }
}   // namespace ns_CombatMathUtilities_Shape_QID

// @f4 0x1401bb260
namespace ns_HandleDetail_AsKeyStorage_QKey_BGSObjectVisibilityManager {
// src: REASONED copies one 32-bit value and returns the destination.
uint32_t* CopyDwordAndReturnDestination(const uint32_t* source, uint32_t* destination) {
    *destination = *source;
    return destination;
}
}   // namespace ns_HandleDetail_AsKeyStorage_QKey_BGSObjectVisibilityManager

// @f4 0x1401bb270
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSObjectVisibilityManager {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_BGSObjectVisibilityManager(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSObjectVisibilityManager

// @f4 0x1401bb280
namespace ns_BSTScatterTableEntry_QKey_BGSObjectVisibilityManager {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSObjectVisibilityManager(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_BGSObjectVisibilityManager

// @f4 0x1401bb290
namespace ns_BSTScatterTableEntry_QKey_BGSObjectVisibilityManager_2 {
// Copies a 32-bit value from src to dst and returns dst.
int* BSTScatterTableEntry_QKey_BGSObjectVisibilityManager_2(const int* src, int* dst)
{
    *dst = *src;
    return dst;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSObjectVisibilityManager_2

// @f4 0x1401bb2a0
namespace ns_CombatMathUtilities_GenericShape_QShape {
// Returns the object itself.
void* CombatMathUtilities_GenericShape_QShape(void* self) { return self; }
}   // namespace ns_CombatMathUtilities_GenericShape_QShape

// @f4 0x1401bb2b0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSObjectVisibilityManager {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_42[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSObjectVisibilityManager()
{
    return BSTScatterTableKernel_deadbeef_42;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSObjectVisibilityManager

// @f4 0x1401bb2c0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSObjectVisibilityManager_2 {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_43[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSObjectVisibilityManager_2()
{
    return BSTScatterTableKernel_deadbeef_43;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSObjectVisibilityManager_2

// @f4 0x1401bb2d0
namespace ns_HandleDetail_AsKeyStorage_QValue_BGSObjectVisibilityManager {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* HandleDetail_AsKeyStorage_QValue_BGSObjectVisibilityManager(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_HandleDetail_AsKeyStorage_QValue_BGSObjectVisibilityManager

// @f4 0x1401bb2e0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSObjectVisibilityManager {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSObjectVisibilityManager(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSObjectVisibilityManager

// @f4 0x1401bb2f0
namespace ns_BSTScatterTableEntry_QValue_BGSObjectVisibilityManager {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableEntry_QValue_BGSObjectVisibilityManager(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSObjectVisibilityManager

// @f4 0x1401bb300
namespace ns_BSTScatterTableEntry_QValue_BGSObjectVisibilityManager_2 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSTScatterTableEntry_QValue_BGSObjectVisibilityManager_2(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSObjectVisibilityManager_2

// @f4 0x1401bb310
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSObjectVisibilityManager {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_3(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_BGSObjectVisibilityManager(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 32> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_3(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSObjectVisibilityManager
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401bb420
namespace ns_BSTScatterTableBase_Rehash_BGSObjectVisibilityManager_2 {
struct MemoryManager;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct MemoryManager {
    static MemoryManager* GetSingleton();
};

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

MemoryManager* MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ScatterEntry {
    uint32_t key;
    uint8_t valueData[0x7C];
    ScatterEntry* next;
    uint64_t trailingData;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_4(BSTScatterTable* table,
                              ScatterEntry* entries,
                              uint32_t hash,
                              ScatterEntry* sourceEntry);

// BSTScatterTable<uint32_t, ...>::Grow  // src: reasoned
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    void BSTScatterTableBase_Rehash_BGSObjectVisibilityManager_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSObjectVisibilityManager_2() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(MemoryManager::GetSingleton(),
                      static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
                      0,
                      false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSObjectVisibilityManager_2

// @f4 0x1401bb540
namespace ns_BSTHashMapBase_Remove_BGSObjectVisibilityManager {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectVisibilityManager(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BGSObjectVisibilityManager(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectVisibilityManager(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSObjectVisibilityManager

// @f4 0x1401bb590
namespace ns_BSTScatterTableKernel_Remove_BGSObjectVisibilityManager {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectVisibilityManager(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSObjectVisibilityManager(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectVisibilityManager(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSObjectVisibilityManager

// @f4 0x1401bb5b0
namespace ns_BSTScatterTableBase_RemoveImpl_BGSObjectVisibilityManager {
// Turns the packed key into a 64-bit id, then reports it together with its entry slot in the owner's list.
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned long long* id, unsigned int raw, int mode);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectVisibilityManager(void* self, void* list, unsigned int id, const unsigned int* key, unsigned int* entry);

struct Owner {
    char unk00[0x20];
    void* list;                // 0x20

    void BSTScatterTableBase_RemoveImpl_BGSObjectVisibilityManager(const unsigned int* key);
};

void Owner::BSTScatterTableBase_RemoveImpl_BGSObjectVisibilityManager(const unsigned int* key)
{
    unsigned int entry;
    unsigned long long id;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&id, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectVisibilityManager(this, this->list, (unsigned int)id, key, &entry);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSObjectVisibilityManager

// @f4 0x1401bb6c0
namespace ns_BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_3 {
struct ScatterEntry {
    uint32_t key;
    uint8_t valueBytes[0x1c];
    ScatterEntry* next;
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const ScatterEntry* entry);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t hash, const ScatterEntry* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry* freeSlot = BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, bucket->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry), bucket, sizeof(ScatterEntry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_3

// @f4 0x1401bb810
namespace ns_BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_4 {
struct ScatterEntry {
    uint32_t key;
    uint8_t data[0x7c];
    ScatterEntry* next;
    uint64_t pad88;
};

extern "C" {
    ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager_2(void* table, ScatterEntry* entries);
    void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // Inserts a pre-built entry into the scatter table, resolving bucket collisions.
    // src: PC_PDB_2019 0x1401bb810
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterEntry& entry);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterEntry& entry) {
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(ScatterEntry), &entry, sizeof(ScatterEntry));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager_2(this, entries);
            uint32_t homeHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&homeHash, slot->key, 0);
            ScatterEntry* home = &entries[(capacity - 1) & homeHash];
            if (slot == home) {
                memcpy_s(spare, sizeof(ScatterEntry), &entry, sizeof(ScatterEntry));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                ScatterEntry* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                prev->next = spare;
                memcpy_s(slot, sizeof(ScatterEntry), &entry, sizeof(ScatterEntry));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_4

// @f4 0x1401bb9a0
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSObjectVisibilityManager_ObjectVisibilityData {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSObjectVisibilityManager(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_BGSObjectVisibilityManager_ObjectVisibilityData(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BGSObjectVisibilityManager(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSObjectVisibilityManager_ObjectVisibilityData

// @f4 0x1401bba30
namespace ns_BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager_3 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_2(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSObjectVisibilityManager_2(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager_3(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BGSObjectVisibilityManager_2(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager_3

// @f4 0x1429af440
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSObjectVisibilityManager {
extern unsigned char EmptyIdentifierSC_BGSObjectVisibilityManager[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSObjectVisibilityManager()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSObjectVisibilityManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSObjectVisibilityManager
