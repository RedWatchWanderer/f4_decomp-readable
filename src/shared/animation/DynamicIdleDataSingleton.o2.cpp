// Functions of shared/animation/DynamicIdleDataSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1400376e0
namespace ns_lambda_3763db3e_ctor_DynamicIdleDataSingleton {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_DynamicIdleDataSingleton(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_DynamicIdleDataSingleton

// @f4 0x140037700
namespace ns_lambda_3763db3e_operator_call_DynamicIdleDataSingleton {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_DynamicIdleDataSingleton(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_DynamicIdleDataSingleton(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_DynamicIdleDataSingleton

// @f4 0x140037740
namespace ns_IForEachDynamicIdleInDir_ctor {
struct Obj {
    void* m_value;
};

extern "C" char IForEachDynamicIdleInDir_vftable;
Obj* IForEachDynamicIdleInDir_ctor(Obj* self) { self->m_value = &IForEachDynamicIdleInDir_vftable; return self; }
}   // namespace ns_IForEachDynamicIdleInDir_ctor

// @f4 0x140037760
namespace ns_DynamicIdleDataSingleton_InitSDM {
extern void* BSTSingletonSDMBase_pinstanceS_13;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_4;
extern void* DynamicIdleDataSingletonHelper_ctor(void*);

void DynamicIdleDataSingleton_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_13)
        BSTSingletonSDMBase_pinstanceS_13 = DynamicIdleDataSingletonHelper_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_4);
}
}   // namespace ns_DynamicIdleDataSingleton_InitSDM

// @f4 0x140037790
namespace ns_DynamicIdleDataSingleton_KillSDM {
struct I {
    virtual void vf0(uint32_t);
};
extern I* BSTSingletonSDMBase_pinstanceS_13;

void DynamicIdleDataSingleton_KillSDM()
{
    I* p = BSTSingletonSDMBase_pinstanceS_13;
    if (p) {
        p->vf0(0);
        BSTSingletonSDMBase_pinstanceS_13 = nullptr;
    }
}
}   // namespace ns_DynamicIdleDataSingleton_KillSDM

// @f4 0x1400377f0
namespace ns_DynamicIdleDataSingleton_GetFilePath {
extern void* BSTSingletonSDMBase_pinstanceS_13;

void DynamicIdleDataSingletonHelper_GetFilePath(void*, void*, void*, void*);

void DynamicIdleDataSingleton_GetFilePath(void* object, void* object2, void* object3)
{
    DynamicIdleDataSingletonHelper_GetFilePath(BSTSingletonSDMBase_pinstanceS_13, object, object2, object3);
}
}   // namespace ns_DynamicIdleDataSingleton_GetFilePath

// @f4 0x140037810
namespace ns_DynamicIdleDataSingleton_GetWildcardFilePath {
extern void* BSTSingletonSDMBase_pinstanceS_13;
extern void DynamicIdleDataSingletonHelper_GetWildcardFilePath(void*, void*, void*, void*, void*);

void DynamicIdleDataSingleton_GetWildcardFilePath(void* a, void* b, void* c, void* d)
{
    DynamicIdleDataSingletonHelper_GetWildcardFilePath(BSTSingletonSDMBase_pinstanceS_13, a, b, c, d);
}
}   // namespace ns_DynamicIdleDataSingleton_GetWildcardFilePath

// @f4 0x140037840
namespace ns_DynamicIdleDataSingleton_GetRandomFileName {

// The TESObjectREFR slots past the TESForm ones, in table order.
// src: PDB 1.10.155, reasoned as a view type
class TESObjectREFRDynamicIdleView : public TESObjectREFR
{
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void GetEditorLocation();
    virtual void GetEditorLocationByPoints();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* auiCRCs, unsigned int auiCount);
};

extern const char string_2[];
class FixedLengthMemoryManagementPol
{
public:
    char pMemberString[260];
};

template <class CharType, int N, class Pol>
class BSStringT : public Pol
{
public:
    bool Set(const CharType* apString, unsigned long long auiLength);
    operator const char*() const { return pString ? pString : string_2; }
    BSStringT& operator=(const CharType* path) {
        Set(path, 0);
        return *this;
    }
    CharType* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol>
{
public:
    using BSStringT<char, N, FixedLengthMemoryManagementPol>::operator=;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
};

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);
}

namespace BSResource
{
    // src: PDB 1.10.155
    class FileID
    {
    public:
        FileID(const char* apPath);
        unsigned int uiFile;
        unsigned int uiExt;
    };
}

void BSTArray_ConditionalRemove_lambda_28326011_bool(BSScrapArray<BSFixedString>* apArray, void* apFunctor, bool abRemove);


namespace DynamicIdleDataSingleton
{
    bool GetRandomFileName(TESObjectREFR& arActor, BSScrapArray<BSFixedString>& arRandomFilenameA, BSStaticStringT<260>& arOutPath);
}

// Holds the state shared with the removal predicate.  // src: reasoned
struct RemoveUsedFileFunctor
{
    BSScrapArray<BSFixedString>* arRandomFilenameA;
    const unsigned int* initialSize;
    unsigned int* uicrcA;
    unsigned int* ui;
};

// Picks a random idle file that the actor has not used recently.
// src: PC_PDB_2019 0x140037840
bool DynamicIdleDataSingleton::GetRandomFileName(TESObjectREFR& arActor, BSScrapArray<BSFixedString>& arRandomFilenameA, BSStaticStringT<260>& arOutPath)
{
    bool found = true; // Q14: use one result, clearing it only for an empty array.
    if (arRandomFilenameA.size > 0)
    {
        unsigned int uicrcA[3] = { 0 };
        static_cast<TESObjectREFRDynamicIdleView&>(arActor).GetPreviousDynamicIdleCRCS(uicrcA, 3);

        const unsigned int initialSize = arRandomFilenameA.size;

        for (unsigned int ui = 0; ui < 3; ++ui)
        {
            RemoveUsedFileFunctor aFunctor = { &arRandomFilenameA, &initialSize, uicrcA, &ui };
            BSTArray_ConditionalRemove_lambda_28326011_bool(&arRandomFilenameA, &aFunctor, false);
        }

        const BSFixedString& selectedName = arRandomFilenameA[BSRandom::UnsignedInt(arRandomFilenameA.size)];
        arOutPath = selectedName.QString();

        BSResource::FileID selectedFileCRC(arOutPath);
        static_cast<TESObjectREFRDynamicIdleView&>(arActor).AddDynamicIdleCRC(selectedFileCRC.uiFile);
    }
    else
    {
        found = false;
    }
    return found;
}
}   // namespace ns_DynamicIdleDataSingleton_GetRandomFileName

// @f4 0x140037970
namespace ns_DynamicIdleDataSingleton_QReplaceSymbol {
// Returns the character code 0x24 ('$').
char DynamicIdleDataSingleton_QReplaceSymbol()
{
    return 0x24;
}
}   // namespace ns_DynamicIdleDataSingleton_QReplaceSymbol

// @f4 0x140037980
namespace ns_DynamicIdleDataSingleton_QWildcardSymbol {
// Returns the character code 0x2a ('*').
char DynamicIdleDataSingleton_QWildcardSymbol()
{
    return 0x2a;
}
}   // namespace ns_DynamicIdleDataSingleton_QWildcardSymbol

// @f4 0x140037990
namespace ns_DynamicIdleDataSingleton_QVersionString {
// Global object at 0x1458cedd8.
extern uint8_t VersionStringSC[];

// Returns the address of that global object.
void* DynamicIdleDataSingleton_QVersionString()
{
    return VersionStringSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QVersionString

// @f4 0x1400379a0
namespace ns_DynamicIdleDataSingleton_QArchetypeString {
extern void* ArchetypeSymbolSC;

// Returns the address of the global slot ArchetypeSymbolSC.
void** DynamicIdleDataSingleton_QArchetypeString()
{
    return &ArchetypeSymbolSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QArchetypeString

// @f4 0x1400379b0
namespace ns_DynamicIdleDataSingleton_QSubgraphString {
extern void* SubgraphSymbolSC;

// Returns the address of the global slot SubgraphSymbolSC.
void** DynamicIdleDataSingleton_QSubgraphString()
{
    return &SubgraphSymbolSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QSubgraphString

// @f4 0x1400379c0
namespace ns_DynamicIdleDataSingleton_QFlavorString {
extern void* FlavorArchetypeSymbolSC;

// Returns the address of the global slot FlavorArchetypeSymbolSC.
void** DynamicIdleDataSingleton_QFlavorString()
{
    return &FlavorArchetypeSymbolSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QFlavorString

// @f4 0x1400379d0
namespace ns_DynamicIdleDataSingleton_QDefaultArchetype {
extern void* DefaultArchetypeNameSC;

// Returns the address of the global slot DefaultArchetypeNameSC.
void** DynamicIdleDataSingleton_QDefaultArchetype()
{
    return &DefaultArchetypeNameSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QDefaultArchetype

// @f4 0x1400379e0
namespace ns_DynamicIdleDataSingleton_QArchetypePrefix {
extern unsigned char DefaultArchetypePrefixSC[];

unsigned char* DynamicIdleDataSingleton_QArchetypePrefix()
{
    return DefaultArchetypePrefixSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QArchetypePrefix

// @f4 0x1400379f0
namespace ns_DynamicIdleDataSingleton_QFaceArchetypePrefix {
extern void* DefaultArchetypeFacePrefixSC;

// Returns the address of the global slot DefaultArchetypeFacePrefixSC.
void** DynamicIdleDataSingleton_QFaceArchetypePrefix()
{
    return &DefaultArchetypeFacePrefixSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QFaceArchetypePrefix

// @f4 0x140037a00
namespace ns_DynamicIdleDataSingleton_QFlavorPrefix {
extern void* DefaultArchetypeFlavorPrefixSC;

// Returns the address of the global slot DefaultArchetypeFlavorPrefixSC.
void** DynamicIdleDataSingleton_QFlavorPrefix()
{
    return &DefaultArchetypeFlavorPrefixSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QFlavorPrefix

// @f4 0x140037a10
namespace ns_DynamicIdleDataSingleton_QDefaultFlavorArchetypeName {
extern unsigned char DefaultFlavorArchetypeNameSC[];

void* DynamicIdleDataSingleton_QDefaultFlavorArchetypeName()
{
    return DefaultFlavorArchetypeNameSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QDefaultFlavorArchetypeName

// @f4 0x140037a20
namespace ns_DynamicIdleDataSingleton_GetDefaultFlavor {
extern char FlavorArchetypeSymbolSC;
extern char DefaultArchetypePathDefaultSC;
extern char DefaultFlavorArchetypeNameSC;
extern uint32_t BSFixedString_QLength(void*);

char* DynamicIdleDataSingleton_GetDefaultFlavor(char* str)
{
    size_t len = strlen(str);
    uint32_t idx = BSFixedString_QLength(&FlavorArchetypeSymbolSC);
    if (idx < len) {
        size_t pos = BSFixedString_QLength(&FlavorArchetypeSymbolSC);
        if (str[pos] == '\\')
            return &DefaultArchetypePathDefaultSC;
        return &DefaultFlavorArchetypeNameSC;
    }
    return &DefaultArchetypePathDefaultSC;
}
}   // namespace ns_DynamicIdleDataSingleton_GetDefaultFlavor

// @f4 0x140037a80
namespace ns_LoadDataFromFile {
extern "C" int (__cdecl *imp_atoi)(const char*);

extern unsigned char VersionStringSC[];

void BSResourceNiBinaryStream_ctor_BSResourceNiBinaryStream(void*, void*, uint8_t, uint8_t);
int BSResourceNiBinaryStream_GetLine(void*, char*, unsigned int, int);
char* BSStringUtilities_Rstrip(char*);
unsigned int BSFixedString_QLength(void*);
void BSFixedString_ctor_char(void*, const char*);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);
void BSFixedString_ctor_BSFixedString(void*, void*);
void BSFixedString_dtor(void*);
void BSResourceNiBinaryStream_dtor(void*);

struct Arena
{
    uint64_t field0;
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

void LoadDataFromFile_DynamicIdleDataSingleton(const void* aspDynamicIdleDataStream, Arena& arFileA)
{
    struct { __int64 q[40]; } lframe;
    char* streamObj = (char*)&lframe;
    char* readData = (char*)&lframe + 0x30;
    bool flag = true;
    BSResourceNiBinaryStream_ctor_BSResourceNiBinaryStream(streamObj, (void*)aspDynamicIdleDataStream, flag, flag);
    BSResourceNiBinaryStream_GetLine(streamObj, readData, 260, 10);
    BSStringUtilities_Rstrip(readData);
    imp_atoi(readData + BSFixedString_QLength(VersionStringSC));
    while (BSResourceNiBinaryStream_GetLine(streamObj, readData, 260, 10) != 0)
    {
        char temp[8];
        BSFixedString_ctor_char(temp, BSStringUtilities_Rstrip(readData));
        void* newPage;
        if (arFileA.pCurr == nullptr || arFileA.pCurrAddPos == (char*)arFileA.pCurr + 0x100)
        {
            if (arFileA.pAvail != nullptr)
            {
                newPage = arFileA.pAvail;
                arFileA.pAvail = *(void**)((char*)arFileA.pAvail + 0x100);
            }
            else
            {
                newPage = BSTObjectArenaScrapAlloc_Allocate(&arFileA, 0x108);
            }
            if (newPage != nullptr)
            {
                *(void**)((char*)newPage + 0x100) = nullptr;
                *(void**)arFileA.ppTail = newPage;
                arFileA.ppTail = (char*)newPage + 0x100;
            }
            else
            {
                newPage = nullptr;
            }
            arFileA.pCurr = newPage;
            arFileA.pCurrAddPos = (char*)newPage;
            if (arFileA.pCurrHeadPos == nullptr)
                arFileA.pCurrHeadPos = (char*)newPage;
        }
        char* slot = arFileA.pCurrAddPos;
        arFileA.Size++;
        arFileA.pCurrAddPos = slot + 8;
        if (slot != nullptr)
            BSFixedString_ctor_BSFixedString(slot, temp);
        BSFixedString_dtor(temp);
    }
    BSResourceNiBinaryStream_dtor(streamObj);
}
}   // namespace ns_LoadDataFromFile

// @f4 0x140037c30
namespace ns_lambda_b2734f83_operator_call {
struct DynamicIdleFileID { uint32_t low; uint32_t high; };

struct BSTObjectArenaScrapAllocBase { uint64_t data[1]; };
struct BSFixedString140037c30 { uint64_t data[2]; };

struct BSTObjectArena {
    BSTObjectArenaScrapAllocBase allocator;
    BSFixedString140037c30* begin;
    BSFixedString140037c30* end;
    BSFixedString140037c30* capacity;
    __m128i pad38;
    uint64_t f50;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAllocBase* allocator);
extern "C" void LoadDataFromFile_DynamicIdleDataSingleton(void* stream, BSTObjectArena* fileA);
extern "C" void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(BSTObjectArena* arena);
extern "C" void DynamicIdleDataSingletonHelper_AddFilesToLookup(void* lookup, const BSTObjectArena* fileA);

struct DynamicIdleDataSingletonLambda_b2734f835c468cebb533b29b4437f3ef {
    const DynamicIdleFileID* currentFileID;
    void* lookup;

    // src: PC_PDB_2019 0x140037c30
    int operator()(const DynamicIdleFileID& arFileID, void* arspStream);
};

// src: PC_PDB_2019 0x140037c30
int DynamicIdleDataSingletonLambda_b2734f835c468cebb533b29b4437f3ef::operator()(const DynamicIdleFileID& arFileID, void* arspStream)
{
    uint64_t requestedID = static_cast<uint64_t>(arFileID.high) << 32 | arFileID.low;
    const DynamicIdleFileID* current = currentFileID;
    uint64_t currentID = static_cast<uint64_t>(current->high) << 32 | current->low;
    if (requestedID != currentID) {
        BSTObjectArena fileA;
        BSTObjectArenaScrapAllocBase_ctor(&fileA.allocator);
        fileA.begin = nullptr;
        fileA.end = reinterpret_cast<BSFixedString140037c30*>(&fileA.begin);
        fileA.capacity = nullptr;
        fileA.pad38 = _mm_castps_si128(_mm_setzero_ps());
        fileA.f50 = 0;
        fileA.count = 0;
        LoadDataFromFile_DynamicIdleDataSingleton(arspStream, &fileA);
        DynamicIdleDataSingletonHelper_AddFilesToLookup(lookup, &fileA);
        BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(&fileA);
    }
    return 1;
}
}   // namespace ns_lambda_b2734f83_operator_call

// @f4 0x140037ce0
namespace ns_lambda_d19a0fdd_operator_call {
void BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(void* apObject);

int lambda_d19a0fdd_operator_call(void** appObject)
{
	BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(*appObject);
	return 1;
}
}   // namespace ns_lambda_d19a0fdd_operator_call

// @f4 0x140037d30
namespace ns_lambda_28326011_operator_call {
struct IndexedValueSource {
    uint8_t reserved[0x18];
    uint32_t count;
};

struct IndexedValueComparison {
    const IndexedValueSource* source;
    const uint32_t* inputCount;
    const uint32_t* values;
    const uint32_t* index;
};

extern "C" {
void* BSFixedString_QString(void* input);
void BSResource_FileID_ctor_char(uint32_t* value, void* input);
}

// src: indexed value comparison in the supplied disassembly
int CompareIndexedValue(const IndexedValueComparison* self, void* input, bool* equal)
{
    const uint32_t minimum = static_cast<uint32_t>(*self->inputCount > 2u) + 1u;
    if (self->source->count <= minimum)
        return 0;

    uint32_t value;
    BSResource_FileID_ctor_char(&value, BSFixedString_QString(input));
    *equal = value == self->values[*self->index];
    return 1;
}
}   // namespace ns_lambda_28326011_operator_call

// @f4 0x140037dc0
namespace ns_lambda_658c3d81_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_658c3d81_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_658c3d81_operator_call

// @f4 0x140037e40
namespace ns_lambda_66f6e440_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_66f6e440_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_66f6e440_operator_call

// @f4 0x140037ed0
namespace ns_lambda_a9638997_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a9638997_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_a9638997_operator_call

// @f4 0x140037f20
namespace ns_lambda_a9638997_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a9638997_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_a9638997_helper_func_cdecl

// @f4 0x140037fa0
namespace ns_lambda_1ce9707e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_1ce9707e_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_1ce9707e_operator_call

// @f4 0x140037fc0
namespace ns_lambda_1ce9707e_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_1ce9707e_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_1ce9707e_helper_func_cdecl

// @f4 0x140037ff0
namespace ns_AddUnique_DynamicIdleDataSingletonHelper_FileInfo_BSTArrayHeapAllocator {
// Keyed slot: the key and its value.
struct KeyedSlot
{
    void* key;
    void* value;  // 0x08
};

// Array of keyed slots.
struct KeyedSlotArray
{
    KeyedSlot* data;
    uint64_t capacity;  // 0x08
    uint32_t size;      // 0x10

    int Find(void* const& key) const
    {
        int index = -1;
        for (uint32_t i = 0; i < size && index == -1; ++i)
        {
            if (data[i].key == key)
                index = i;
        }
        return index;
    }

    int AddUnique_DynamicIdleDataSingletonHelper_FileInfo_BSTArrayHeapAllocator(void* const& key);
};

int BSTArray_Add_DynamicIdleDataSingletonHelper_FileInfo(KeyedSlotArray* slots, void* const& key);

// Index of the slot with the key, adding one when there is none.
int KeyedSlotArray::AddUnique_DynamicIdleDataSingletonHelper_FileInfo_BSTArrayHeapAllocator(void* const& key)
{
    int index = Find(key);
    if (index == -1)
        index = BSTArray_Add_DynamicIdleDataSingletonHelper_FileInfo(this, key);
    return index;
}
}   // namespace ns_AddUnique_DynamicIdleDataSingletonHelper_FileInfo_BSTArrayHeapAllocator
