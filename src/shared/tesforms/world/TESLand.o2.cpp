// Functions of shared/tesforms/world/TESLand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"

// @f4 0x1403a9110
namespace ns_TESObjectLAND_RemoveTextureFromArrays {
class NiNode;
class BSTriShape;
class TESLandTexture;
class TESObjectCELL;

struct CHAR_NORM
{
	int8_t x;
	int8_t y;
	int8_t z;
};

struct NiPoint2
{
	float x;
	float y;
};

struct LandShapeArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;
};

class TESObjectLAND
{
public:
	struct LoadedLandData
	{
		NiNode* ppMesh[4];
		float pfHeights[4][289];
		unsigned char pPercentArrays[4][289][12];
		unsigned char pColors[4][289][3];
		CHAR_NORM pNormals[4][289];
		LandShapeArray SaveLoadHfDataA;
		BSTriShape* spGeom[4];
		BSTriShape* spBorder;
		NiPoint2 HeightExtents;
		TESLandTexture* pDefQuadTexture[4];
		TESLandTexture* pQuadTextureArray[4][12];
		int iCellX;
		int iCellY;
		float fBaseHeight;
		LoadedLandData* pNext;
	};

	static void RemoveTextureFromArrays(unsigned char acBlock, unsigned short asRemoveIndex, LoadedLandData* apLoadedData, bool abUpdatePercents);
};

// src: PC_PDB_2019 0x1403a9110
void TESObjectLAND::RemoveTextureFromArrays(unsigned char acBlock, unsigned short asRemoveIndex, LoadedLandData* apLoadedData, bool abUpdatePercents)
{
	if (acBlock < 4 && asRemoveIndex < 12 && apLoadedData)
	{
		for (int i = asRemoveIndex; i < 11; ++i)
			apLoadedData->pQuadTextureArray[acBlock][i] = apLoadedData->pQuadTextureArray[acBlock][i + 1];
		apLoadedData->pQuadTextureArray[acBlock][11] = 0;
		if (abUpdatePercents)
		{
			for (int v = 0; v < 289; ++v)
			{
				for (unsigned int j = asRemoveIndex; j < 11; ++j)
					apLoadedData->pPercentArrays[acBlock][v][j] = apLoadedData->pPercentArrays[acBlock][v][j + 1];
				apLoadedData->pPercentArrays[acBlock][v][11] = 0;
			}
		}
	}
}
}   // namespace ns_TESObjectLAND_RemoveTextureFromArrays

// @f4 0x1403a9200
namespace ns_UpdateGrassVisibility {
// Same code as 0x1414d8440 (matched). Original name unknown.

void TESObjectCELL_ShowGrass(void* apThis);

void UpdateGrassVisibility(void* apThis)
{
	if (apThis)
		TESObjectCELL_ShowGrass(apThis);
}
}   // namespace ns_UpdateGrassVisibility

// @f4 0x1403a93a0
namespace ns_lambda_b263f41a_operator_call {
// src: reasoned name for the four color channels selected for each line
struct LineColor
{
    float red;
    float green;
    float blue;
    float alpha;
};

// src: PC_PDB_2019 0x1403a93a0
struct lambda_b263f41a68e6cbde357721d9bf9f9d52
{
    // src: reasoned names from the captured line geometry and colors
    NiPoint3*& linePositions;
    const __m128& position;
    const __m128& origin;
    const unsigned int& raisedLineStart;
    const bool& alternateColors;
    const float& alternateHeight;
    const float& defaultHeight;
    LineColor*& lineColors;
    const LineColor& oddColor;
    const LineColor& evenColor;
    const LineColor& defaultColor;

    void operator()(unsigned int auiLineIdx) const;
};

void lambda_b263f41a68e6cbde357721d9bf9f9d52::operator()(unsigned int auiLineIdx) const
{
    const __m128 point = _mm_load_ps(position.m128_f32);
    const __m128 basePoint = _mm_load_ps(origin.m128_f32);
    const __m128 relativePosition = _mm_sub_ps(point, basePoint);
    NiPoint3& linePosition = linePositions[auiLineIdx];
    const float y = _mm_cvtss_f32(_mm_shuffle_ps(relativePosition, relativePosition, _MM_SHUFFLE(1, 1, 1, 1)));
    linePosition.x = _mm_cvtss_f32(relativePosition);
    const float z = _mm_cvtss_f32(_mm_shuffle_ps(relativePosition, relativePosition, _MM_SHUFFLE(2, 2, 2, 2)));
    linePosition.y = y;
    linePosition.z = z;
    if (auiLineIdx >= raisedLineStart) {
        linePosition.z = (alternateColors ? alternateHeight : defaultHeight) + z;
    }

    if (alternateColors) {
        if (auiLineIdx & 1) {
            lineColors[auiLineIdx] = oddColor;
        } else {
            lineColors[auiLineIdx] = evenColor;
        }
    } else {
        lineColors[auiLineIdx] = defaultColor;
    }
}
}   // namespace ns_lambda_b263f41a_operator_call

// @f4 0x1403a9460
namespace ns_lambda_a0a545db_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_a0a545db_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_a0a545db_ctor

// @f4 0x1403a9470
namespace ns_lambda_a0a545db_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a0a545db_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_a0a545db_operator_call

// @f4 0x1403a94f0
namespace ns_lambda_11ed22cd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_11ed22cd_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_11ed22cd_operator_call

// @f4 0x1403a9580
namespace ns_lambda_baca713c_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_baca713c_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_baca713c_operator_call

// @f4 0x1403a95d0
namespace ns_lambda_baca713c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_baca713c_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_baca713c_helper_func_cdecl

// @f4 0x1403a9650
namespace ns_lambda_9c53c1ee_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_9c53c1ee_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_9c53c1ee_operator_call

// @f4 0x1403a9670
namespace ns_lambda_9c53c1ee_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_9c53c1ee_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_9c53c1ee_helper_func_cdecl

// @f4 0x1403a9740
namespace ns_AddUnique_BGSTextureSet_BSScrapArrayAllocator {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_BGSTextureSet_BSScrapArrayAllocator(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace ns_AddUnique_BGSTextureSet_BSScrapArrayAllocator

// @f4 0x1403a97f0
namespace ns_AddUnique_TESGrass_BSScrapArrayAllocator {
class ScrapHeap;

struct BSScrapArrayOfPointers {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace ns_AddUnique_TESGrass_BSScrapArrayAllocator

// @f4 0x1403a9900
namespace ns_Find_TESLand {
int32_t Find_TESLand(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace ns_Find_TESLand

// @f4 0x1403a9950
namespace ns_Find_BGSTextureSet_BSScrapArrayAllocator_BGSTextureSet {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_BGSTextureSet_BSScrapArrayAllocator_BGSTextureSet(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BGSTextureSet_BSScrapArrayAllocator_BGSTextureSet

// @f4 0x1403a99a0
namespace ns_Find_TESLand_2 {
int32_t Find_TESLand_2(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace ns_Find_TESLand_2

// @f4 0x1403a99f0
namespace ns_Find_TESGrass_BSScrapArrayAllocator_TESGrass {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_TESGrass_BSScrapArrayAllocator_TESGrass(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_TESGrass_BSScrapArrayAllocator_TESGrass

// @f4 0x1403a9a40
namespace ns_hkArrayUtil_destruct_hknpBSMaterial {
// The element's virtual table; slot 0 clears it.  src: reasoned name
struct VTable {
    void (*m_pMethod0)(void* self, int a2);   // +0x00
};

// A 0x18-byte element.  src: reasoned name
struct Element {
    VTable* m_pVTable;   // +0x00
    uint8_t m_pad008[0x10];
};

// Clears the elements from the last down to the first.  src: reasoned name
void hkArrayUtil_destruct_hknpBSMaterial(Element* self, int count)
{
    for (int i = count - 1; i >= 0; i--)
        self[i].m_pVTable->m_pMethod0(&self[i], 0);
}
}   // namespace ns_hkArrayUtil_destruct_hknpBSMaterial

// @f4 0x1403a9aa0
namespace ns_BSScrapArray_BGSTextureSet_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BGSTextureSet_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BGSTextureSet_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BGSTextureSet_ctor

// @f4 0x1403a9ad0
namespace ns_BSScrapArray_TESGrass_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_TESGrass_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_TESGrass_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_TESGrass_ctor

// @f4 0x1403a9b00
namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BGSTextureSet_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BGSTextureSet_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_ctor

// @f4 0x1403a9b30
namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_TESGrass_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_TESGrass_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_ctor

// @f4 0x1403a9b60
namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_ctor

// @f4 0x1403a9ba0
namespace ns_ConcreteFormFactory_TESObjectLAND_75_ctor {
class TESForm;
class TESObjectLAND;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectLAND, 75>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(75, this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectLAND_75_ctor

// @f4 0x1403a9cc0
namespace ns_BSScrapArray_BGSTextureSet_dtor {
struct BGSTextureSet;  // BGSTextureSet
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSTextureSet*, BSScrapArrayAllocator>
struct BGSTextureSetPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BGSTextureSet_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSTextureSetPtrArrayScrap::BSScrapArray_BGSTextureSet_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BGSTextureSet_dtor

// @f4 0x1403a9cf0
namespace ns_BSScrapArray_TESGrass_dtor {
struct TESGrass;  // TESGrass
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESGrass*, BSScrapArrayAllocator>
struct TESGrassPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESGrass_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESGrassPtrArrayScrap::BSScrapArray_TESGrass_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESGrass_dtor

// @f4 0x1403a9d20
namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BGSTextureSet_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BGSTextureSet_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_dtor

// @f4 0x1403a9d50
namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESGrass_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESGrass_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_dtor

// @f4 0x1403a9d80
namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_dtor {
void BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_dtor(void* apArg1)
{
    BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_dtor

// @f4 0x1403a9db0
namespace ns_ConcreteFormFactory_TESObjectLAND_75_dtor {
class TESForm;
class TESObjectLAND;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectLAND, 75>::~ConcreteFormFactory()
{
    UnregisterFormFactory(75);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectLAND_75_dtor

// @f4 0x1403a9e20
namespace ns_hkArray_hknpBSMaterial_hkContainerHeapAllocator_dtor {
// A 24-byte polymorphic array element. Only the virtual destructor participates here: it is
// invoked without deleting (flags 0), so the array clears elements before the block is freed.
// The two pointer members are the element's own payload; the clear loop never touches them.
struct Element {
    virtual ~Element();
    void* owner;   // +0x08
    void* next;    // +0x10
};

// A dynamic array of Element: block pointer at +0x0, element count at +0x8, and a capacity
// word at +0xC whose two high bits are flags (0x80000000 marks the array as holding no block).
struct Container {
    Element* elements; // +0x00
    int size;          // +0x08
    int capacity;      // +0x0C
};

// The global memory manager, laid out as the game stores it until the shared headers define
// its class: the first field points to the dispatch table, whose fifth entry releases a block.
struct MemManager;
struct MemManagerVtbl {
    void (*slot0)(MemManager*);
    void (*slot1)(MemManager*);
    void (*slot2)(MemManager*);
    void (*slot3)(MemManager*);
    void (*Free)(MemManager* self, void* block, unsigned int byteSize); // vtable +0x20
};
struct MemManager {
    MemManagerVtbl* vfptr;
};
extern MemManager hkContainerHeapAllocator_s_alloc;

// Runs each element's destructor from the last one down to the first, releases the element
// block when the capacity word says one was allocated, and resets the array to empty.
void hkArray_hknpBSMaterial_hkContainerHeapAllocator_dtor(Container* a1) {
    Element* elements = a1->elements;
    for (int i = a1->size - 1; i >= 0; i--) {
        elements[i].~Element();
    }
    int capacity = a1->capacity;
    a1->size = 0;
    if (capacity >= 0) {
        hkContainerHeapAllocator_s_alloc.vfptr->Free(&hkContainerHeapAllocator_s_alloc, a1->elements, (capacity & 0x3FFFFFFF) * 24);
    }
    a1->elements = 0;
    a1->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hknpBSMaterial_hkContainerHeapAllocator_dtor

// @f4 0x1403a9fa0
namespace ns_hknpBSMaterialProperties_operator_new_u_int64 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpBSMaterialProperties_operator_new_u_int64(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpBSMaterialProperties_operator_new_u_int64

// @f4 0x1403a9fe0
namespace ns_hknpBSMaterialProperties_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpBSMaterialProperties_operator_delete(uint64_t a2);
};

void Cls::hknpBSMaterialProperties_operator_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget* tgt = *(DispatchTarget**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace ns_hknpBSMaterialProperties_operator_delete

// @f4 0x1403aa0d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESObjectLAND_75_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectLAND;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectLAND, 75>* ConcreteFormFactory_TESObjectLAND_75_scalar_deleting_dtor(ConcreteFormFactory<TESObjectLAND, 75>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectLAND, 75>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESObjectLAND_75_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403aa140
namespace ns_hkRefPtr_hknpShape_scalar_deleting_dtor {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1403aa140 {
    hkRefPtr_1403aa140& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_1403aa140& hkRefPtr_1403aa140::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace ns_hkRefPtr_hknpShape_scalar_deleting_dtor

// @f4 0x1403aa1b0
namespace ns_TESObjectLAND_LoadedLandData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESObjectLAND_LoadedLandData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectLAND_LoadedLandData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESObjectLAND_LoadedLandData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESObjectLAND_LoadedLandData_scalar_deleting_dtor

// @f4 0x1403aa210
namespace ns_TESChildCell_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESChildCell_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESChildCell_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESChildCell_vftable;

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
}   // namespace ns_TESChildCell_scalar_deleting_dtor

// @f4 0x1403aa260
namespace ns_TESObjectLAND_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESObjectLAND_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectLAND_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESObjectLAND_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESObjectLAND_scalar_deleting_dtor

// @f4 0x1403aa2c0
namespace ns_hknpBSMaterialProperties_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hknpBSMaterialProperties_dtor(hkReferencedObject* self);

void* hknpBSMaterialProperties_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hknpBSMaterialProperties_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hknpBSMaterialProperties_scalar_deleting_dtor

// @f4 0x1403aa340
namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_Add_TESLand {
class BSScrapArrayAllocator {
public:
    void* unk0;
    uint64_t* data;
    uint32_t capacity;
};
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {
};
static inline uint32_t doAdd(ScrapArray* self, uint32_t cap, uint32_t itemSize) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    return self->AddUninitialized(functor, cap, itemSize);
}
uint32_t ScrapArrayPushBack(ScrapArray* self, uint64_t* value) {
    uint32_t index = doAdd(self, self->capacity, 8);
    uint64_t* dest = self->data + index;
    if (dest) *dest = *value;
    return index;
}
}   // namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_Add_TESLand

// @f4 0x1403aa3a0
namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_Add_TESLand_2 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_BGSTextureSet_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_Add_TESLand_2

// @f4 0x1403aa400
namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_TESGrass_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_Add

// @f4 0x1403aa460
namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_AddUninitialized {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_BGSTextureSet_BSScrapArrayAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BGSTextureSet_BSScrapArrayAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1403aa4a0
namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_AddUninitialized {
struct TESGrass;  // TESGrass
class ScrapHeap;

// BSTArray<TESGrass*, BSScrapArrayAllocator>
struct TESGrassPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESGrassPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESGrass*));
}
}   // namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1403aa4e0
namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BGSTextureSet_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BGSTextureSet_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_Clear

// @f4 0x1403aa510
namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESGrass_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESGrass_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_Clear

// @f4 0x1403aa540
namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Clear {
// Base of Havok's reference-counted objects: the low half of the counter word is the reference count, the high half
// the memory size, and objects whose size is zero are not counted.  src: Havok SDK naming
class hkReferencedObject {
public:
    virtual ~hkReferencedObject() throw();
    virtual void unknown1() throw();
    virtual void unknown2() throw();
    virtual void deleteThisReferencedObject() throw();

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void addReference() throw()
    {
        if (getMemorySizeAndFlags() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                                        newValue, oldValue)) != oldValue);
        }
    }

    void removeReference() throw()
    {
        if (getMemorySizeAndFlags() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                                        newValue, oldValue)) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// Counted pointer to a Havok object.  src: Havok SDK naming
template <class T>
class hkRefPtr {
public:
    hkRefPtr() throw() : m_pntr(0) {}

    __forceinline hkRefPtr& operator=(const hkRefPtr& other)
    {
        T* pntr = other.m_pntr;
        if (pntr) {
            pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = pntr;
        return *this;
    }

    T* m_pntr;
};

// An array of counted Havok pointers.
struct HavokPointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Clear(bool deallocate) throw();
};

// Lets go of every object in the array and empties it, giving the memory back when asked to.
void HavokPointerArray::BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Clear(bool deallocate) throw()
{
    if (data) {
        hkRefPtr<hkReferencedObject>* items = static_cast<hkRefPtr<hkReferencedObject>*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i] = hkRefPtr<hkReferencedObject>();
        }
        if (deallocate) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Clear

// @f4 0x1403aa5f0
namespace ns_ConcreteFormFactory_TESObjectLAND_75_Create {
struct TESObjectLAND;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
TESObjectLAND* TESObjectLAND_ctor(void* storage);

struct LandFormFactory
{
    TESObjectLAND* ConcreteFormFactory_TESObjectLAND_75_Create();
};

TESObjectLAND* LandFormFactory::ConcreteFormFactory_TESObjectLAND_75_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x48, 0, false);
    return storage ? TESObjectLAND_ctor(storage) : 0;
}
}   // namespace ns_ConcreteFormFactory_TESObjectLAND_75_Create

// @f4 0x1403aa660
namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_DestructItems {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences(hkRefPtrArray* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_DestructItems

// @f4 0x1403aa760
namespace ns_ConcreteFormFactory_TESObjectLAND_75_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectLAND factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectLANDFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x4b);
}
}   // namespace ns_ConcreteFormFactory_TESObjectLAND_75_GetFormID

// @f4 0x1403aa770
namespace ns_ConcreteFormFactory_TESObjectLAND_75_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESObjectLAND_75_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESObjectLAND_75_GetFormName

// @f4 0x1403aa780
namespace ns_BSSimpleList_TESGrass_GetItem {
// Returns the object itself.
void* BSSimpleList_TESGrass_GetItem(void* self) { return self; }
}   // namespace ns_BSSimpleList_TESGrass_GetItem

// @f4 0x1403aa790
namespace ns_TESObjectCELL_GetLandNode {
extern "C" void* TESObjectCELL_Get3D(void* self);

struct Mid {
    uint8_t unk00[0x10];
    void* unk10;
};

struct Top {
    uint8_t unk00[0x128];
    void* unk128;
    uint8_t unk130[2];
    uint16_t unk132;
};

extern "C" void* TESObjectCELL_GetLandNode(void* self, uint32_t index)
{
    Top* p = static_cast<Top*>(TESObjectCELL_Get3D(self));
    if (p != nullptr && static_cast<uint16_t>(2) < p->unk132) {
        Mid* m = static_cast<Mid*>(p->unk128);
        void* q = m->unk10;
        if (q != nullptr) {
            void** table = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(q) + 0x128);
            return table[index];
        }
    }
    return nullptr;
}
}   // namespace ns_TESObjectCELL_GetLandNode

// @f4 0x1403aa810
namespace ns_TESObjectLAND_GetSaveParentCell {
class TESObjectCELL;

// The child-cell interface is a secondary base of the land record.

class LandChildCell
{
public:
    TESObjectCELL* TESObjectLAND_GetSaveParentCell() const;

private:
    const void* childCellVtable;
    uint32_t landFlags;
    TESObjectCELL* parentCell;
};

TESObjectCELL* LandChildCell::TESObjectLAND_GetSaveParentCell() const
{
    return parentCell;
}
}   // namespace ns_TESObjectLAND_GetSaveParentCell

// @f4 0x1403aa820
namespace ns_TESLandTexture_GetTextureSet {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* TESLandTexture_GetTextureSet(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_TESLandTexture_GetTextureSet

// @f4 0x1403aa830
namespace ns_TESGrass_GetWaveOffsetRange {
extern float TESGrass_fWaveOffsetRange_uValue_str;

float TESGrass_GetWaveOffsetRange()
{
    return TESGrass_fWaveOffsetRange_uValue_str;
}
}   // namespace ns_TESGrass_GetWaveOffsetRange

// @f4 0x1403aa840
namespace ns_BGSTerrainNode_GetX {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint16_t unk48;
};

unsigned int BGSTerrainNode_GetX(UnkObject* self) {
    return self->unk48;
}
}   // namespace ns_BGSTerrainNode_GetX

// @f4 0x1403aa850
namespace ns_BGSTerrainNode_GetY {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint16_t unk48;
    uint16_t unk4A;
};

unsigned int BGSTerrainNode_GetY(UnkObject* self) {
    return self->unk4A;
}
}   // namespace ns_BGSTerrainNode_GetY

// @f4 0x1403aa860
namespace ns_TESObjectCELL_HasReferences {
// TESObjectCELL_HasReferences: whether the 32-bit value at +0x80 is not zero.
// src: reasoned (name unknown)
struct Object {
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
    uint32_t value;  // 80

    bool TESObjectCELL_HasReferences();
};

bool Object::TESObjectCELL_HasReferences()
{
    return value != 0;
}
}   // namespace ns_TESObjectCELL_HasReferences

// @f4 0x1403aa870
namespace ns_BSSimpleList_TESGrass_IsEmpty {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" bool BSSimpleList_TESGrass_IsEmpty(TargetStruct* self)
{
    if (self->unk08 != 0 || self->unk00 != 0)
    {
        return false;
    }
    return true;
}
}   // namespace ns_BSSimpleList_TESGrass_IsEmpty

// @f4 0x1403aa890
namespace ns_TESObjectCELL_IsNodeCulled {
extern uint32_t TESObjectCELL_iNodeCullFlags; // a global flag word

// Reasoned: tests one bit of the global flag word.
bool TESObjectCELL_IsNodeCulled(uint32_t bit)
{
    return ((TESObjectCELL_iNodeCullFlags & (1 << bit)) != 0) ? true : false;
}
}   // namespace ns_TESObjectCELL_IsNodeCulled

// @f4 0x1403aa8a0
namespace ns_BSMultiBoundAABB_QCenter {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BSMultiBoundAABB_QCenter(UnkObject* self) {
    return &self->unk20;
}
}   // namespace ns_BSMultiBoundAABB_QCenter

// @f4 0x1403aa8b0
namespace ns_BSMultiBoundAABB_QHalfExtents {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* BSMultiBoundAABB_QHalfExtents(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_BSMultiBoundAABB_QHalfExtents

// @f4 0x1403aa8c0
namespace ns_NiPointer_BGSQueuedGrassModelHandles_Release {
class SharedReferencedObject {
public:
  virtual ~SharedReferencedObject();
};
// src: reasoned — releases an intrusive reference and deletes the last owner.
void ReleaseSharedObjectReference(void *context,
                                  SharedReferencedObject *object) {
  (void)context;
  if (object && _InterlockedDecrement(reinterpret_cast<long *>(
                    reinterpret_cast<uint8_t *>(object) + 0x30)) == 0) {
    delete object;
  }
}
}   // namespace ns_NiPointer_BGSQueuedGrassModelHandles_Release

// @f4 0x1403aa8e0
namespace ns_NiPointer_NiAlphaProperty_Release {
// NiPointer_NiAlphaProperty_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiAlphaProperty_Release(Inner* a_object);
};

void Object::NiPointer_NiAlphaProperty_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_NiAlphaProperty_Release

// @f4 0x1403aa900
namespace ns_NiBound_SetCenterAndRadius {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	float fc;
};

void NiBound_SetCenterAndRadius(Object* apThis, Arg1* apArg1, float afArg2)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	unsigned int v0 = apArg1->u8;
	apThis->u8 = v0;
	apThis->fc = afArg2;
}
}   // namespace ns_NiBound_SetCenterAndRadius

// @f4 0x1403aa920
namespace ns_BSGeometry_SetProperty {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x138.  src: reasoned name
struct Holder {
    char unknown000[0x138];
    RefObject* object;

    void BSGeometry_SetProperty(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::BSGeometry_SetProperty(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_BSGeometry_SetProperty

// @f4 0x1403aa960
namespace ns_TESLandTexture_SetTextureSet {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void TESLandTexture_SetTextureSet(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace ns_TESLandTexture_SetTextureSet

// @f4 0x1403aa970
namespace ns_NiPoint2_SqrLength {
struct Vector2
{
    float x;
    float y;
};

float NiPoint2_SqrLength(const Vector2* vector)
{
    return vector->x * vector->x + vector->y * vector->y;
}
}   // namespace ns_NiPoint2_SqrLength

// @f4 0x1403aa990
namespace ns_DirectX_PackedVector_XMConvertFloatToHalf {
// Converts a 32-bit float to a 16-bit half-precision value.
uint16_t DirectX_PackedVector_XMConvertFloatToHalf(float Value)
{
    union {
        float f;
        uint32_t i;
    } u;
    u.f = Value;
    uint32_t IValue = u.i;

    uint32_t Sign = (IValue & 0x80000000U) >> 16U;
    IValue &= 0x7FFFFFFFU;

    uint32_t Result;
    if (IValue > 0x47FFEFFFU) {
        Result = 0x7FFFU;
    } else {
        if (IValue < 0x38800000U) {
            uint32_t Shift = 113U - (IValue >> 23U);
            IValue = (0x800000U | (IValue & 0x7FFFFFU)) >> Shift;
        } else {
            IValue += 0xC8000000U;
        }
        Result = ((IValue + 0x0FFFU + ((IValue >> 13U) & 1U)) >> 13U) & 0x7FFFU;
    }
    return (uint16_t)(Result | Sign);
}
}   // namespace ns_DirectX_PackedVector_XMConvertFloatToHalf

// @f4 0x1403aaa10
namespace ns_hkArrayBase_hknpBSMaterial_clearAndDeallocate {
class hkMemoryAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void bufFree(void* p, int numBytes);     // 0x20
};

class Element
{
public:
    virtual ~Element();
    char pad08[0x10];
};

struct Array
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayBase_hknpBSMaterial_clearAndDeallocate(Array* self, hkMemoryAllocator* alloc)
{
    Element* base = self->m_data;
    for (int i = self->m_size - 1; i >= 0; --i)
        base[i].~Element();
    self->m_size = 0;
    if ((self->m_capacityAndFlags & Array::DONT_DEALLOCATE_FLAG) == 0)
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & Array::CAPACITY_MASK) * sizeof(Element));
    self->m_data = 0;
    self->m_capacityAndFlags = Array::DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hknpBSMaterial_clearAndDeallocate

// @f4 0x1403aaac0
namespace ns_hkArrayBase_hknpBSMaterial_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x1403aaac0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1403aaac0
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hknpBSMaterial
{
public:
    virtual ~hknpBSMaterial();

    uint64_t unk08;
    uint64_t unk10;
};

template void hkArrayBase<hknpBSMaterial>::clear();
}   // namespace ns_hkArrayBase_hknpBSMaterial_clear

// @f4 0x1403aab30
namespace ns_hkArray_hknpBSMaterial_hkContainerHeapAllocator_clearAndDeallocate {
// clearAndDeallocate: empties a Havok array of 24-byte objects with a virtual destructor and frees its buffer (the SDK's
// hkArray::clearAndDeallocate): each element is destroyed from the last to the first, the size becomes 0, the buffer
// goes back to the container heap allocator (hkContainerHeapAllocator_s_alloc) unless the array does not own it, and the array is left
// without storage. Written after the Havok 2014.1.0 SDK headers (hkArray.h/.inl, hkArrayUtil.h/.inl,
// hkMemoryAllocator.h, hkContainerAllocators.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private
// stand-ins of those classes until include/ has them. The element type is a private stand-in.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the container heap allocator (hkContainerHeapAllocator::s_alloc)

// src: Havok 2014.1.0 SDK, Common/Base/Container/hkContainerAllocators.h
struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    __forceinline void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            int numBytes = getCapacity() * sizeof(T);
            alloc.bufFree(m_data, numBytes);
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    // The SDK's clearAndDeallocate.
    void clearAndDeallocate() { hkArrayBase<T>::_clearAndDeallocate(AllocatorType().get(this)); }
};

class Element
{
public:
    virtual ~Element();

    uint8_t unknown008[0x10];
};

template void hkArray<Element>::clearAndDeallocate();
}   // namespace ns_hkArray_hknpBSMaterial_hkContainerHeapAllocator_clearAndDeallocate
