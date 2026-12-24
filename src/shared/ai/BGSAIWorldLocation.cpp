// Functions of shared/ai/BGSAIWorldLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x140001060
namespace ns_BGSAIWorldLocation_dtor {
// The class vftable: IAIWorldLocation's virtual table.
extern void* const IAIWorldLocation_vftable[];

struct IAIWorldLocation
{
    void* vfptr;
};

// Sets the object's vftable to the IAIWorldLocation one.
void BGSAIWorldLocation_dtor(IAIWorldLocation* self)
{
    self->vfptr = (void*)IAIWorldLocation_vftable;
}
}   // namespace ns_BGSAIWorldLocation_dtor

// @f4 0x140001080
namespace ns_BGSAIWorldLocation_RecycleChildren {
// BGSAIWorldLocation is a small interface wrapper; only the target member is needed here.
class BGSAIWorldLocation
{
public:
    virtual void RecycleChildren() const;
};

// src: PC_PDB_2019 0x140001080
void BGSAIWorldLocation::RecycleChildren() const
{
}
}   // namespace ns_BGSAIWorldLocation_RecycleChildren

// @f4 0x140001090
namespace ns_BGSAIWorldLocation_IsInSameSpaceAs {
class BGSAIWorldLocation;

// World reference reached through the location getters; only the flag bit at
// offset 0x40 is inspected by this comparison.
struct WorldRef
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t  flags40;
};

void* TESObjectREFR_GetWorldSpace(const BGSAIWorldLocation* location);

class BGSAIWorldLocation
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
    virtual WorldRef* GetWorldRef();
    virtual void* GetWorldArea();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    WorldRef* worldRefB8;

    bool IsInSameSpaceAs(BGSAIWorldLocation* other);
};

// src: RTTI, BGSAIWorldLocation virtual function slot 3 (comparison of two
// world locations through their world references).
bool BGSAIWorldLocation::IsInSameSpaceAs(BGSAIWorldLocation* other)
{
    WorldRef* mine = GetWorldRef();
    if (mine != nullptr && (mine->flags40 & 1) == 0)
        mine = nullptr;

    WorldRef* theirs = other->worldRefB8;
    if (theirs != nullptr && (theirs->flags40 & 1) == 0)
        theirs = nullptr;

    if (theirs != nullptr || mine != nullptr)
        return theirs == mine ? true : false;

    return TESObjectREFR_GetWorldSpace(other) == GetWorldArea() ? true : false;
}
}   // namespace ns_BGSAIWorldLocation_IsInSameSpaceAs

// @f4 0x140001110
namespace ns_BGSAIWorldLocation_IsSpherical {
// Returns a fixed byte-sized constant.
unsigned char BGSAIWorldLocation_IsSpherical() { return 1; }
}   // namespace ns_BGSAIWorldLocation_IsSpherical

// @f4 0x140001120
namespace ns_BGSAIWorldLocation_GetAsRef {
// The engine-wide value the accessor copies out.
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// Copies the current location id into the caller's slot and hands the slot back.  src: RTTI
// (class key, BGSAIWorldLocation virtual function slot 18)
uint32_t& BGSAIWorldLocation_GetAsRef(void* location, uint32_t& id)
{
    id = BSUntypedPointerHandle_21_5_hNull;
    return id;
}
}   // namespace ns_BGSAIWorldLocation_GetAsRef

// @f4 0x140001140
namespace ns_BGSAIWorldLocation_IsValid {
// Interface with two lookups that report whether the object found a location.
struct LocationProvider
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* GetOwner();   // +0x40
    virtual void* GetCell();    // +0x48
};

// True when either lookup finds a location.
bool BGSAIWorldLocation_IsValid(LocationProvider* self)
{
    if (self->GetCell() || self->GetOwner())
        return true;
    return false;
}
}   // namespace ns_BGSAIWorldLocation_IsValid

// @f4 0x140001180
namespace ns_BGSAIWorldLocation_GetOuterBoundRadius {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
};


void BGSAIWorldLocation_GetOuterBoundRadius(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s11();
    return;
}
}   // namespace ns_BGSAIWorldLocation_GetOuterBoundRadius

// @f4 0x140001190
namespace ns_BGSAIWorldLocation_IsAirborne {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool BGSAIWorldLocation_IsAirborne()
{
    return false;
}
}   // namespace ns_BGSAIWorldLocation_IsAirborne

// @f4 0x1400011a0
namespace ns_BGSAIWorldLocation_GetHeight {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
};


void BGSAIWorldLocation_GetHeight(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s11();
    return;
}
}   // namespace ns_BGSAIWorldLocation_GetHeight

// @f4 0x1400011b0
namespace ns_BGSAIWorldLocation_SaveLocation {
// src: PC_PDB_2019 0x1400011b0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here and
// SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other size to
// SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do (SaveData for
// bool 0x140006c00; SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (QString)
class BSFixedString
{
public:
    const char* QString() const;

private:
    void* pData;
};

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 22, QType and SaveGame in slots 23 and 24)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual const BSFixedString& QType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;
};

// src: PDB 1.10.155 (base, the static SaveLocation)
class BGSAIWorldLocation : public IAIWorldLocation
{
public:
    static void SaveLocation(const IAIWorldLocation* apLocation, BGSSaveFormBuffer* apSaveGameBuffer);
};

// Saves whether there is a location and, when there is, its type's name and then the location itself. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void BGSAIWorldLocation::SaveLocation(const IAIWorldLocation* apLocation, BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool bhasLocation = apLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, sizeof(bhasLocation), 0);
    if (bhasLocation)
    {
        apSaveGameBuffer->SaveString(apLocation->QType().QString(), 0);
        apLocation->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace ns_BGSAIWorldLocation_SaveLocation

// @f4 0x140001250
namespace ns_BGSAIWorldLocation_LoadLocation {
// BGSAIWorldLocation::LoadLocation: reads the saved location's factory name,
// creates the location through the IAIWorldLocation factory and lets it load itself.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }

    const char* data;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed);
}

// src: PC_PDB_2019 (BGSLoadGameBuffer, reduced)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiCount);
};

// BGSLoadGameBuffer::LoadString (src: PC_PDB_2019)
void BGSLoadGameBuffer_LoadStringA_BSFixedString(BGSLoadGameBuffer* apBuffer, BSFixedString& arString);

class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class BGSSaveFormBuffer;
class TESObjectREFR;
class TESWorldSpace;
class BGSWorldLocation;

// src: PC_PDB_2019 (IAIWorldLocation; slot names from the BGSAIWorldLocationRefRadius vtable)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();                                         // 00
    virtual IAIWorldLocation* Clone() const = 0;                         // 01
    virtual void RecycleChildren() const = 0;                            // 02
    virtual void Unk_03() = 0;                                           // 03
    virtual void Unk_04() = 0;                                           // 04
    virtual bool IsRefAt(TESObjectREFR* apRef) const = 0;                // 05
    virtual void Unk_06() = 0;                                           // 06
    virtual void Unk_07() = 0;                                           // 07
    virtual void Unk_08() = 0;                                           // 08
    virtual TESWorldSpace* GetWorldSpace() const = 0;                    // 09
    virtual float GetOuterBoundRadius() const = 0;                       // 0a
    virtual void Unk_0B() = 0;                                           // 0b
    virtual bool IsMobile() const = 0;                                   // 0c
    virtual bool GetPathingShouldOrientAtEnd() const = 0;                // 0d
    virtual void Unk_0E() = 0;                                           // 0e
    virtual void Unk_0F() = 0;                                           // 0f
    virtual bool GetWorldLocation(BGSWorldLocation& arLocation) const = 0;   // 10
    virtual void Unk_11() = 0;                                           // 11
    virtual void Unk_12() = 0;                                           // 12
    virtual bool IsValid() const = 0;                                    // 13
    virtual void Unk_14() = 0;                                           // 14
    virtual float GetHeight() const = 0;                                 // 15
    virtual void Unk_16();                                               // 16
    virtual void Unk_17() = 0;                                           // 17
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;    // 18
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) = 0;      // 19
};

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<BSFixedString, const IBSTCreator<T>*>)
template <class T>
struct CreatorMapEntry
{
    BSFixedString key;                  // 00
    const IBSTCreator<T>* value;        // 08
    CreatorMapEntry* next;              // 10
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<BSFixedString, const IBSTCreator<T>*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef CreatorMapEntry<IAIWorldLocation> Entry;

    Entry* Find(const Key& akKey) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)akKey.data, 0);
        if (!pEntries)
            return 0;
        Entry* pEntry = &pEntries[hash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->next)
            return 0;
        Entry* pResult = 0;
        do {
            if (pEntry->key == akKey) {
                pResult = pEntry;
                break;
            }
            pEntry = pEntry->next;
        } while (pEntry && pEntry != pSentinel);
        return pResult;
    }

    IAIWorldLocation* Create(const Key& akKey) const
    {
        IAIWorldLocation* pResult = 0;
        Entry* pEntry = Find(akKey);
        if (pEntry && pEntry->value)
            pResult = pEntry->value->Create();
        return pResult;
    }

    char pad00[0xc];                    // 00
    unsigned int uiCapacity;            // 0c
    char pad10[0x8];                    // 10
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 1a0
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> IAIWorldLocationFactory;

// src: PC_PDB_2019 (BGSAIWorldLocation)
class BGSAIWorldLocation
{
public:
    static IAIWorldLocation* LoadLocation(BGSLoadFormBuffer* apLoadGameBuffer) throw();
};

// src: PC_PDB_2019 0x140001250
IAIWorldLocation* BGSAIWorldLocation::LoadLocation(BGSLoadFormBuffer* apLoadGameBuffer) throw()
{
    IAIWorldLocation* pLocation = 0;
    bool bhasLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, 1, 1);
    if (bhasLocation) {
        BSFixedString string;
        BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, string);
        pLocation = BSTSingletonImplicit<IAIWorldLocationFactory>::QInstance().Create(string);
        pLocation->LoadGame(apLoadGameBuffer);
    }
    return pLocation;
}
}   // namespace ns_BGSAIWorldLocation_LoadLocation

// @f4 0x140001350
namespace ns_lambda_b3cfaebd_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_b3cfaebd_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_b3cfaebd_operator_call

// @f4 0x1400013d0
namespace ns_lambda_3d36114f_operator_call {
// Object whose first word keys the handle it owns.
struct HandleHolder
{
    uint32_t key;   // +0x00
};

// The global handle store; its entry table sits 0x200 bytes into the object.
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, void* entry, uint32_t key);

// Drops the handle the pointer to pointer holds, when it is set.
bool lambda_3d36114f_operator_call(HandleHolder* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation((char*)BSTSingletonSDMBase_pinstanceS_2 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_3d36114f_operator_call

// @f4 0x1400014a0
namespace ns_lambda_bf49f881_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bf49f881_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_bf49f881_operator_call

// @f4 0x1400014f0
namespace ns_lambda_bf49f881_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bf49f881_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_bf49f881_helper_func_cdecl

// @f4 0x140001570
namespace ns_lambda_04fd3e36_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_04fd3e36_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_04fd3e36_operator_call

// @f4 0x140001590
namespace ns_lambda_04fd3e36_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_04fd3e36_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_04fd3e36_helper_func_cdecl

// @f4 0x1400015e0
namespace ns_BSCRC32_CRC_BSFixedString_BSFixedString_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSFixedString_BSFixedString_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSFixedString_BSFixedString_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BSFixedString_BSFixedString_u_int

// @f4 0x140001600
namespace ns_BSCRC32_CRC_BSFixedString_BSFixedString_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_BSFixedString_BSFixedString_u_int_BSIntToType_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_BSFixedString_BSFixedString_u_int_BSIntToType_8

// @f4 0x140001620
namespace ns_BSTScatterTableKernel_GetAt_BGSAIWorldLocation {
struct HashEntry
{
    const void* key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* chainEnd;
};

bool BSTScatterTableKernel_GetAt_BGSAIWorldLocation(const HashTable* table, HashEntry* entries, uint32_t hash,
                   const void* const* key, void** value)
{
    HashEntry* match = 0;
    if (entries)
    {
        HashEntry* entry = entries + ((table->capacity - 1) & hash);
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }

    bool found = match != 0;
    if (found)
        *value = match->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSAIWorldLocation

// @f4 0x140001690
namespace ns_BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation {
struct TNode {
    void* reserved0;
    void* reserved8;
    TNode* left;
    TNode* right;
    void* reserved20;
    uintptr_t parent;
};

TNode* BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation(TNode* self) {
    TNode* result = nullptr;
    if (self) {
        TNode* node = self->right;
        if (node) {
            TNode* child = node->left;
            if (child) {
                for (;;) {
                    TNode* last = child;
                    child = child->left;
                    if (!child) {
                        return last;
                    }
                }
            }
            return node;
        }
        uintptr_t link = self->parent & ~(uintptr_t)1;
        if (link) {
            node = (TNode*)link;
            do {
                if (result) {
                    break;
                }
                if (node->left == self) {
                    result = node;
                } else {
                    self = node;
                    node = (TNode*)(node->parent & ~(uintptr_t)1);
                }
            } while (node);
        }
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation

// @f4 0x140001700
namespace ns_BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation_2 {
struct TNode {
    void* reserved0;
    void* reserved8;
    TNode* left;
    TNode* right;
    void* reserved20;
    uintptr_t parent;
};

TNode* BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation_2(TNode* self) {
    TNode* result = nullptr;
    if (self) {
        TNode* node = self->right;
        if (node) {
            TNode* child = node->left;
            if (child) {
                for (;;) {
                    TNode* last = child;
                    child = child->left;
                    if (!child) {
                        return last;
                    }
                }
            }
            return node;
        }
        uintptr_t link = self->parent & ~(uintptr_t)1;
        if (link) {
            node = (TNode*)link;
            do {
                if (result) {
                    break;
                }
                if (node->left == self) {
                    result = node;
                } else {
                    self = node;
                    node = (TNode*)(node->parent & ~(uintptr_t)1);
                }
            } while (node);
        }
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation_2

// @f4 0x140001770
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_IAIWorldLocation_bool {
extern "C" void BSFixedString_dtor(void* entry);

typedef void (*EntryCallback)(void* entry, void* value);

void BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_IAIWorldLocation_bool(void* self, EntryCallback callback, bool reset)
{
    uint8_t* object = static_cast<uint8_t*>(self);
    uint8_t*& storage = *reinterpret_cast<uint8_t**>(object + 0x198);
    uint32_t& count = *reinterpret_cast<uint32_t*>(object + 0x04);
    uint8_t* entry = storage;

    if (entry) {
        for (uint32_t remaining = count; remaining != 0;) {
            --remaining;
            uint64_t& occupied = *reinterpret_cast<uint64_t*>(entry + 0x10);
            if (occupied != 0) {
                callback(entry, entry + 0x08);
                occupied = 0;
                BSFixedString_dtor(entry);
            }
            entry += 0x18;
        }

        if (reset) {
            count = 0;
            storage = 0;
        }
    } else {
        count = 0;
    }

    const uint32_t remaining = count;
    *reinterpret_cast<uint32_t*>(object + 0x08) = remaining;
    *reinterpret_cast<uint32_t*>(object + 0x0c) = remaining;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_IAIWorldLocation_bool

// @f4 0x140001810
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_3(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_3(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation

// @f4 0x140001950
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation_2 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_4(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_2(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation_2(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_4(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_2(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation_2

// @f4 0x140001a90
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation_3 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_3(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation_3(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_3(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation_3

// @f4 0x140001bd0
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation_4 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_2(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_4(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation_4(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_2(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_4(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation_4

// @f4 0x140001d10
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BGSAIWorldLocation {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BGSAIWorldLocation(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BGSAIWorldLocation

// @f4 0x140001e60
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BGSAIWorldLocation_2 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BGSAIWorldLocation_2(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BGSAIWorldLocation_2

// @f4 0x140001fb0
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BGSAIWorldLocation_3 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BGSAIWorldLocation_3(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BGSAIWorldLocation_3

// @f4 0x140002100
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BGSAIWorldLocation_4 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BGSAIWorldLocation_4(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BGSAIWorldLocation_4

// @f4 0x140002250
namespace ns_BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation {
struct TreeNode
{
    uintptr_t key;
    uintptr_t value;
    TreeNode* left;
    TreeNode* right;
    uintptr_t subtreeData;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }

    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uintptr_t>(parent);
    }
};

struct Tree
{
    TreeNode* root;
};

void BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation(Tree* tree, TreeNode* pivot)
{
    TreeNode* replacement = pivot->right;
    TreeNode* parent = pivot->Parent();
    TreeNode* transferred = replacement->left;

    replacement->left = pivot;
    pivot->SetParent(replacement);
    pivot->right = transferred;
    if (transferred)
        transferred->SetParent(pivot);

    if (!parent)
        tree->root = replacement;
    else if (parent->left == pivot)
        parent->left = replacement;
    else
        parent->right = replacement;

    replacement->SetParent(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation

// @f4 0x1400022c0
namespace ns_BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_2 {
struct TaggedTreeNode {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode* left;
    TaggedTreeNode* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft(TaggedTreeNode*& root, TaggedTreeNode* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode* pivot = node->right;
    TaggedTreeNode* parent = reinterpret_cast<TaggedTreeNode*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_2

// @f4 0x140002330
namespace ns_BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_3 {
struct TreeNode {
    uint64_t unknown00[2];
    TreeNode* left;
    TreeNode* right;
    uint64_t unknown20;
    uintptr_t parentAndColor;
};

void RotateRight(TreeNode** root, TreeNode* node) // src: right rotation with a tagged parent pointer
{
    TreeNode* pivot = node->left;
    uintptr_t parent = node->parentAndColor;
    TreeNode* middle = pivot->right;

    pivot->right = node;
    node->parentAndColor &= 1;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    parent &= ~uintptr_t(1);
    node->left = middle;

    if (middle) {
        middle->parentAndColor &= 1;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        *root = pivot;
    } else {
        TreeNode* parentNode = reinterpret_cast<TreeNode*>(parent);
        if (parentNode->right == node) {
            parentNode->right = pivot;
        } else {
            parentNode->left = pivot;
        }
    }

    pivot->parentAndColor &= 1;
    pivot->parentAndColor |= parent;
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_3

// @f4 0x1400023a0
namespace ns_BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_4 {
struct TreeNode {
    uint64_t payload[2];
    TreeNode* left;
    TreeNode* right;
    uint64_t reserved;
    uintptr_t parentAndColor;
};

// src: supplied Fallout 4 1.10.163 executable disassembly
void BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_4(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    uintptr_t parentAndColor = node->parentAndColor;
    TreeNode* transferred = pivot->right;

    pivot->right = node;
    node->parentAndColor &= 1;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);

    uintptr_t parentBits = parentAndColor & ~uintptr_t(1);
    node->left = transferred;
    if (transferred) {
        transferred->parentAndColor &= 1;
        transferred->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    TreeNode* parent = reinterpret_cast<TreeNode*>(parentBits);
    if (!parent) {
        *root = pivot;
    } else if (parent->right == node) {
        parent->right = pivot;
    } else {
        parent->left = pivot;
    }

    pivot->parentAndColor &= 1;
    pivot->parentAndColor |= parentBits;
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BGSAIWorldLocation_4

// @f4 0x140002410
namespace ns_BGSSaveGameBuffer_SaveSimpleData_bool {
class ByteWriter
{
public:
    void BGSSaveGameBuffer_SaveSimpleData_bool(uint8_t value);

    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

void BGSSaveGameBuffer_ExpandBuffer(ByteWriter* writer, uint32_t newCapacity);

// Appends one byte, growing the buffer when it is full.
void ByteWriter::BGSSaveGameBuffer_SaveSimpleData_bool(uint8_t value)
{
    uint32_t newSize = size + 1;
    if (newSize > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, newSize);
    data[size] = value;
    size = newSize;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_bool

// @f4 0x140002900
namespace ns_BSAutoLock_BSNonReentrantSpinLock_BSAutoLockDefaultPolicy_ctor {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// src: supplied disassembly
long** AcquireSleepLock(long** guard, long* lock)
{
    unsigned int attempts = 0;
    *guard = lock;

    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        unsigned long delay;
        if (attempts < 10000) {
            ++attempts;
            delay = 0;
        } else {
            delay = 1;
        }
        Sleep(delay);
    }

    _mm_mfence();
    return guard;
}
}   // namespace ns_BSAutoLock_BSNonReentrantSpinLock_BSAutoLockDefaultPolicy_ctor

// @f4 0x140002b00
namespace ns_BShkbHkxDB_DBTraits_ArgsType_ctor_void {
// Slot filled from a shared text body.
struct TextSlotBody
{
    void* data;   // +0x00
};

// Object whose text slot sits at +0x08.
struct TextSlotOwner
{
    void*       unk00;   // +0x00
    TextSlotBody text;   // +0x08
};

void* BShkbHkxDBUtils_QhkxDBDataName();
void BSFixedString_ctor_BSFixedString(TextSlotBody* slot, void* source);

// Points the object's text slot at the shared body and hands the object back.
TextSlotOwner* BShkbHkxDB_DBTraits_ArgsType_ctor_void(TextSlotOwner* self)
{
    self->unk00 = 0;
    BSFixedString_ctor_BSFixedString(&self->text, BShkbHkxDBUtils_QhkxDBDataName());
    return self;
}
}   // namespace ns_BShkbHkxDB_DBTraits_ArgsType_ctor_void

// @f4 0x140002b50
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSAIWorldLocation {
// Shared string body: the constructor points this at the interned text.
struct InternedText
{
    void* data;   // +0x00
};

// Object whose name is the shared text at +0x18.
struct NamedTextOwner
{
    void*        unk00;   // +0x00
    void*        unk08;   // +0x08
    void*        unk10;   // +0x10
    InternedText name;    // +0x18
};

void BSFixedString_ctor_void(InternedText* text, const char* source);

// Names the object with the given text and hands it back.
NamedTextOwner* BSResource_EntryDBTraits_CArgs_ctor_BGSAIWorldLocation(NamedTextOwner* self, const char* name)
{
    BSFixedString_ctor_void(&self->name, name);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSAIWorldLocation

// @f4 0x140002b70
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSAIWorldLocation_2 {
extern "C" {
void* BShkbHkxDBUtils_QhkxDBDataName(void* self);
void BSFixedString_ctor_BSFixedString(void* member, void* value);
void BSFixedString_ctor_void(void* member);
}

void* FUN_Unknown(void* self)
{
    uint8_t* object = static_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(object) = 0;
    void* value = BShkbHkxDBUtils_QhkxDBDataName(self);
    BSFixedString_ctor_BSFixedString(object + 8, value);
    BSFixedString_ctor_void(object + 0x10);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSAIWorldLocation_2

// @f4 0x140002cb0
namespace ns_BSAutoLock_BSNonReentrantSpinLock_BSAutoLockDefaultPolicy_dtor {
struct ScopedFlag
{
    long* flag;
};

// Releases the held flag, if any: a full fence, then the flag is cleared atomically.
void BSAutoLock_BSNonReentrantSpinLock_BSAutoLockDefaultPolicy_dtor(ScopedFlag* scope)
{
    long* flag = scope->flag;
    if (flag)
    {
        _mm_mfence();
        _InterlockedExchange(flag, 0);
    }
}
}   // namespace ns_BSAutoLock_BSNonReentrantSpinLock_BSAutoLockDefaultPolicy_dtor

// @f4 0x140002cd0
namespace ns_BSAutoLockDefaultPolicy_BSNonReentrantSpinLock_dtor {
// Empty function. // src: reasoned name

void __stdcall NoOp()
{
}
}   // namespace ns_BSAutoLockDefaultPolicy_BSNonReentrantSpinLock_dtor

// @f4 0x140002ce0
namespace ns_BSTFactoryManager_dtor_BGSAIWorldLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_BGSAIWorldLocation(void*);

void BSTFactoryManager_dtor_BGSAIWorldLocation(Object* apArg1)
{
    BSTScatterTableBase_dtor_BGSAIWorldLocation(&apArg1->m8);
}
}   // namespace ns_BSTFactoryManager_dtor_BGSAIWorldLocation

// @f4 0x140002cf0
namespace ns_BSTHashMap_dtor_BGSAIWorldLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_BGSAIWorldLocation(void*);

void BSTHashMap_dtor_BGSAIWorldLocation(Object* apArg1)
{
    BSTScatterTableBase_dtor_BGSAIWorldLocation(&apArg1->m8);
}
}   // namespace ns_BSTHashMap_dtor_BGSAIWorldLocation

// @f4 0x140002d00
namespace ns_BSTHashMapBase_dtor_BGSAIWorldLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_BGSAIWorldLocation(void*);

void BSTHashMapBase_dtor_BGSAIWorldLocation(Object* apArg1)
{
    BSTScatterTableBase_dtor_BGSAIWorldLocation(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_dtor_BGSAIWorldLocation

// @f4 0x140002d10
namespace ns_BSTScatterTable_dtor_BGSAIWorldLocation {
extern "C" void BSTScatterTableBase_dtor_BGSAIWorldLocation();

// src: PC_PDB_2019 0x140002d10
void BSTScatterTable_dtor_BGSAIWorldLocation()
{
    BSTScatterTableBase_dtor_BGSAIWorldLocation();
}
}   // namespace ns_BSTScatterTable_dtor_BGSAIWorldLocation

// @f4 0x140002d20
namespace ns_BSTScatterTableBase_dtor_BGSAIWorldLocation {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_IAIWorldLocation(Entry* entry, uint64_t* out);

struct Map {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[49];
    Entry* items;

    void BSTScatterTableBase_dtor_BGSAIWorldLocation();
};

void Map::BSTScatterTableBase_dtor_BGSAIWorldLocation() {
    Entry* cur = items;
    if (cur != nullptr) {
        uint32_t n = count;
        if (n != 0) {
            do {
                --n;
                if (cur->ptr10 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_IAIWorldLocation(cur, &cur->unk08);
                    cur->ptr10 = nullptr;
                    cur->key.~BSFixedString();
                }
                ++cur;
            } while (n != 0);
        }
        count = 0;
        unk08 = 0;
        items = nullptr;
        unk0c = 0;
    } else {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSAIWorldLocation

// @f4 0x140002e10
namespace ns_BSTSmartPointer_dtor_BGSAIWorldLocation {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BSPrecomputedVisibility_CellVisibilityData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor_BGSAIWorldLocation(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSPrecomputedVisibility_CellVisibilityData_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_dtor_BGSAIWorldLocation

// @f4 0x140002ef0
namespace ns_BSResource_Entry_dtor_BGSAIWorldLocation {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Ref-counted block; its count word sits first and the rest is owned by the
// release helper of this unit.
struct RefCountedBlock;

// The count word itself.
struct RefCountRoot
{
    volatile long value;
};

// Object holding the block pointer at +0x20.
struct BlockHolder20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountedBlock* block20;
};

void BSPrecomputedVisibility_CellVisibilityData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);
void BSResource_EntryBase_dtor(void* object);

// Drops the held block, then runs the second half of the release.
void BSResource_Entry_dtor_BGSAIWorldLocation(BlockHolder20* holder)
{
    {
        RefCountedBlock* object = holder->block20;
        if (object != nullptr && _InterlockedDecrement(&((RefCountRoot*)object)->value) == 0)
        {
            BSPrecomputedVisibility_CellVisibilityData_dtor(object);

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
        }
    }

    void* object = holder;
    BSResource_EntryBase_dtor(object);
}
}   // namespace ns_BSResource_Entry_dtor_BGSAIWorldLocation

// @f4 0x140002f60
namespace ns_BSResource_RHandleType_dtor_BGSAIWorldLocation {
namespace BSStaticTriShapeDB {
    struct CpuBuffer;
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::Entry<BSStaticTriShapeDB::CpuBuffer*, BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs> CpuBufferEntry;

namespace BSResource {
    template <> class EntryDB<BSStaticTriShapeDB::DBTraits> {
    public:
        uint8_t unk000[0x240700];
        EntryQueue<CpuBufferEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_2;

// src: PC_PDB_2019 0x140002f60
template <>
BSResource::RHandleType<CpuBufferEntry, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::~RHandleType() {
    CpuBufferEntry* pEntry = this->pEntry;
    if (pEntry) {
        BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_2;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(pEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_BGSAIWorldLocation

// @f4 0x140002fc0
namespace ns_BSResource_RHandleType_dtor_BGSAIWorldLocation_2 {
// src: PC_PDB_2019 0x140002fc0

struct PendingQueue { uint8_t pad[0x18]; };
struct HandleEntry {
    uint8_t pad[0x22700];
    PendingQueue queues[0x20];
    volatile uint32_t counter;
};
extern HandleEntry* BSTSingletonSDMBase_pinstanceS;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
void BSResource_EntryQueue_Push_BGSAIWorldLocation_3(PendingQueue* queue, void* entry);
struct BlockLink { void* block; };

void BSResource_RHandleType_dtor_BGSAIWorldLocation(BlockLink* link) {
    void* block = link->block;
    if (!block) return;
    HandleEntry* base = BSTSingletonSDMBase_pinstanceS;
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(block)) {
        uint32_t idx = base->counter + 0x1f;
        idx &= 0x1f;
        BSResource_EntryQueue_Push_BGSAIWorldLocation_3(&base->queues[idx], block);
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_BGSAIWorldLocation_2

// @f4 0x140004050
namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force {
// Handle whose state lives in the top three bits of its word at +0x0c.
struct PendingHandleWord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t state0c;
};

// Result of the lookup: two pointers and a word.
struct LookupFound
{
    void*    pointer00;
    void*    pointer08;
    uint64_t unk10;
};

// Scoped text held while the handle is looked up.
struct LookupText
{
    void* data;
};

// Scratch space of one lookup: the found handle followed by its text.
struct LookupScratch
{
    LookupFound found;
    LookupText  text;
};

// Reference slot released by the shared release routine; it is declared and
// defined in this unit.
struct RefSlot;

typedef void RefReleaseFn(RefSlot* slot);
extern RefReleaseFn BSFixedString_dtor;

// Shape of the shared text constructor.
typedef void TextInitFn(LookupText* text, const char* source);
extern TextInitFn BSFixedString_ctor_void;

void* BSResource_Streamer_PopMatchingEntry_BGSAIWorldLocation(uint8_t* arena, PendingHandleWord* object, LookupFound* found);
void BSResource_EntryDBBase_LoadEntryFromQueue_BGSAIWorldLocation(uint8_t* arena, PendingHandleWord* object, LookupFound* found, bool flag);

// Moves the handle out of its pending state; non-zero when it ends up free.
uint32_t BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(uint8_t* arena, PendingHandleWord** slot)
{
    PendingHandleWord* object = *slot;
    uint32_t result = 0;

    uint32_t state = object->state0c & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        uint8_t* handleArena = arena + 0x100;

        LookupScratch scratch;
        BSFixedString_ctor_void((LookupText*)&scratch.text, (const char*)slot);

        if (BSResource_Streamer_PopMatchingEntry_BGSAIWorldLocation(handleArena + 0x100, object, &scratch.found) != nullptr)
            BSResource_EntryDBBase_LoadEntryFromQueue_BGSAIWorldLocation(handleArena, object, &scratch.found, false);

        BSFixedString_dtor((RefSlot*)&scratch.text);

        state = object->state0c & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000)
            result = 1;
    }

    return result;
}
}   // namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force

// @f4 0x1400040f0
namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_Force {
// Handle whose state lives in the top three bits of its word at +0x0c.
struct HandleStateWord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t state0c;
};

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* arena, HandleStateWord* object);

// Moves the handle out of its pending state; non-zero when it ends up free.
uint32_t BSResource_EntryDB_BShkbHkxDB_DBTraits_Force(uint8_t* arena, HandleStateWord** slot)
{
    HandleStateWord* object = *slot;
    uint32_t result = 0;

    uint32_t state = object->state0c & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(arena + 0x100, object);

        state = object->state0c & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000)
            result = 1;
    }

    return result;
}
}   // namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_Force

// @f4 0x1400041b0
namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation_2 {
extern "C" {
void* BShkbHkxDBUtils_QhkxDBDataName();
void BSFixedString_ctor_BSFixedString(uint64_t* state, void* context);
void BSFixedString_ctor_void(uint64_t* state);
void* BSResource_Streamer_PopMatchingEntry_BGSAIWorldLocation_2(void* table, const void* key, void** result);
void BSResource_EntryDBBase_LoadEntryFromQueue_BGSAIWorldLocation_2(void* self, const void* key, void** result, uint32_t flags);
void BSFixedString_dtor(uint64_t* state);
}

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* self, const void* key)
{
    struct {
        void* result;
        uint64_t contextState;
        uint64_t state;
    } locals;

    locals.result = 0;
    BSFixedString_ctor_BSFixedString(&locals.contextState, BShkbHkxDBUtils_QhkxDBDataName());
    BSFixedString_ctor_void(&locals.state);

    if (BSResource_Streamer_PopMatchingEntry_BGSAIWorldLocation_2(static_cast<uint8_t*>(self) + 0x100, key, &locals.result)) {
        BSResource_EntryDBBase_LoadEntryFromQueue_BGSAIWorldLocation_2(self, key, &locals.result, 0);
    }

    BSFixedString_dtor(&locals.state);
    BSFixedString_dtor(&locals.contextState);
}
}   // namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation_2

// @f4 0x140004270
namespace ns_BSTScatterTableKernel_GetAt_BGSAIWorldLocation_2 {
struct HashEntry {
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_0;
    uint32_t bucketCount;
    uint64_t field_8;
    HashEntry* end;
};

// Walks the bucket chain selected by the hash and returns the entry whose key matches.
HashEntry* BSTScatterTableKernel_GetAt_BGSAIWorldLocation_2(HashTable* table, HashEntry* buckets, uint32_t hash, uint64_t* key)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            HashEntry* node = entry;
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSAIWorldLocation_2

// @f4 0x1400042d0
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);

struct HashEntry140 {
    uint64_t key;
    uint64_t value;
    HashEntry140* next;
};

struct HashTable140 {
    uint32_t size;
    uint32_t capacity;
    uint64_t reserved;
    HashEntry140* sentinel;
    uint8_t storage[0x180];
    HashEntry140* buckets;
};

bool FUN_140(HashTable140* table, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry140* buckets = table->buckets;
    HashEntry140* match = 0;
    if (buckets) {
        HashEntry140* entry = buckets + ((table->capacity - 1) & hash);
        if (entry && entry->next) {
            const uint64_t searchKey = *key;
            do {
                if (entry->key == searchKey) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    const bool found = match != 0;
    if (found)
        *value = match->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation

// @f4 0x140004370
namespace ns_BSTFactoryManager_GetFactory_BGSAIWorldLocation {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x180];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& key)
{
    void* value = 0;
    Entry* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_BGSAIWorldLocation

// @f4 0x140004470
namespace ns_BSTScatterTableDefaultHashPolicy_BSFixedString_Hash_BGSAIWorldLocation {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_BSFixedString_Hash_BGSAIWorldLocation(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSFixedString_Hash_BGSAIWorldLocation

// @f4 0x1400044c0
namespace ns_BSTIntrusiveRBTree_Insert_BGSAIWorldLocation {
namespace BSStaticTriShapeDB { struct CpuBuffer; struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSStaticTriShapeDB::CpuBuffer*,
            BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >,
    16384> Traits;

extern "C" const Traits::StreamRequest BSResource_StreamerTraits_MaxKeyValue_4;

template <>
inline Traits::StreamRequestKey Traits::RBTNodeAccess::GetKey(const Traits::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_4);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1400044c0
template <>
void BSTIntrusiveRBTree<
    Traits::StreamRequest,
    Traits::StreamRequestKey,
    Traits::RBTNodeAccess>::Insert(
    Traits::StreamRequest*& arpTreeRoot,
    Traits::StreamRequest* apInsertNode,
    Traits::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits::StreamRequest* pparent;
    Traits::StreamRequest* pcurrent = arpTreeRoot;
    const Traits::StreamRequestKey& insertKey = Traits::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits::StreamRequestKey& curKey = Traits::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits::StreamRequest* cur = apInsertNode;
        Traits::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits::StreamRequest* grandParent = Traits::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_BGSAIWorldLocation

// @f4 0x1400046b0
namespace ns_BSTIntrusiveRBTree_Insert_BGSAIWorldLocation_2 {
class BSAnimationDBData;
namespace BShkbHkxDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSAnimationDBData*,
            BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BShkbHkxDB::DBTraits> >,
    1024> Traits;

extern "C" const Traits::StreamRequest BSResource_StreamerTraits_MaxKeyValue_3;

template <>
inline Traits::StreamRequestKey Traits::RBTNodeAccess::GetKey(const Traits::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_3);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1400046b0
template <>
void BSTIntrusiveRBTree<
    Traits::StreamRequest,
    Traits::StreamRequestKey,
    Traits::RBTNodeAccess>::Insert(
    Traits::StreamRequest*& arpTreeRoot,
    Traits::StreamRequest* apInsertNode,
    Traits::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits::StreamRequest* pparent;
    Traits::StreamRequest* pcurrent = arpTreeRoot;
    const Traits::StreamRequestKey& insertKey = Traits::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits::StreamRequestKey& curKey = Traits::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits::StreamRequest* cur = apInsertNode;
        Traits::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits::StreamRequest* grandParent = Traits::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_BGSAIWorldLocation_2

// @f4 0x1400048a0
namespace ns_MemoryManager_Instance {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);

// Hands out the allocator instance, taking its lock first unless it is already set up.
void* MemoryManager_Instance()
{
    void* allocator = &MemoryManager_Instance_cbuffer;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return allocator;
}
}   // namespace ns_MemoryManager_Instance

// @f4 0x140004c30
namespace ns_BSAutoLockDefaultPolicy_BSNonReentrantSpinLock_Lock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct ResourceLock {
    volatile long lockWord;

    void BSAutoLockDefaultPolicy_BSNonReentrantSpinLock_Lock();
};

void ResourceLock::BSAutoLockDefaultPolicy_BSNonReentrantSpinLock_Lock()
{
    uint32_t attempts = 0;
    while (_InterlockedCompareExchange(&lockWord, 1, 0) != 0) {
        unsigned long milliseconds;
        if (attempts < 10000) {
            ++attempts;
            milliseconds = 0;
        } else {
            milliseconds = 1;
        }
        Sleep(milliseconds);
    }
    _mm_mfence();
}
}   // namespace ns_BSAutoLockDefaultPolicy_BSNonReentrantSpinLock_Lock

// @f4 0x140004c90
namespace ns_BSNonReentrantSpinLock_Lock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Spins until the lock's owning-thread word is claimed, backing off through Sleep:
// yields while spinning, sleeps a millisecond once the spin budget is spent.
void BSNonReentrantSpinLock_Lock(BSSpinLock* lock)
{
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&lock->owningThread, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
}
}   // namespace ns_BSNonReentrantSpinLock_Lock

// @f4 0x140004d30
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSAIWorldLocation {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue {
    void* slots[32768];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop(RingQueue* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7fff);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7fff] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSAIWorldLocation

// @f4 0x140004df0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSAIWorldLocation_2 {
struct RingQueueCursor {
    __declspec(align(128)) volatile long sequence;
};

struct PointerRingQueue {
    static const uint32_t capacity = 2048;
    void* slots[capacity];
    RingQueueCursor readClaimed;
    RingQueueCursor readCompleted;
    RingQueueCursor writeCompleted;
};

// src: reasoned name from claiming a readable ring slot and advancing the completed reads.
void* PopPointerRingQueue(PointerRingQueue* queue)
{
    const uint32_t slotMask = PointerRingQueue::capacity - 1;
    long claimed = queue->readClaimed.sequence;
    while (claimed != queue->writeCompleted.sequence) {
        const long next = static_cast<long>(static_cast<uint32_t>(claimed) + 1);
        if (_InterlockedCompareExchange(&queue->readClaimed.sequence, next, claimed) == claimed) {
            const uint32_t index = static_cast<uint32_t>(claimed) & slotMask;
            void*& slot = queue->slots[index];
            void* item = slot;
            slot = nullptr;

            long completed = queue->readCompleted.sequence;
            while (!queue->slots[static_cast<uint32_t>(queue->readCompleted.sequence) & slotMask]) {
                if (queue->readCompleted.sequence == queue->readClaimed.sequence) {
                    break;
                }
                const long nextCompleted = static_cast<long>(static_cast<uint32_t>(completed) + 1);
                if (_InterlockedCompareExchange(&queue->readCompleted.sequence, nextCompleted, completed) != completed) {
                    break;
                }
                completed = queue->readCompleted.sequence;
            }
            return item;
        }
        claimed = queue->readClaimed.sequence;
    }

    return nullptr;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSAIWorldLocation_2

// @f4 0x140004eb0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_IAIWorldLocation {
// Empty function. // src: reasoned name

void __stdcall NoOp()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_IAIWorldLocation

// @f4 0x140004ec0
namespace ns_BSResource_Streamer_PopMatchingEntry_BGSAIWorldLocation {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// One entry of the store: a tree node whose slot points back into the store's
// bucket array, and whose next pointer links the release list.
struct StoreEntry
{
    uint8_t unk00[0x10]; // 00
    StoreEntry* unk10;   // 10
    StoreEntry* next;    // 18
    uint8_t unk20[0x10]; // 20
    void** slot;         // 30
    uint64_t key;        // 38
};

// The store: open-addressed buckets, the lock and the bookkeeping behind it.
struct Store
{
    uint8_t unk00000[0x240400]; // 000000
    BSSpinLock lock;            // 240400
    uint8_t unk240408[0x88];    // 240408
    StoreEntry* reserved;       // 240490
    StoreEntry* empty;          // 240498
    uint32_t liveCount;         // 2404A0
};

void BSResource_Streamer_ConsumeToSchedule_BGSAIWorldLocation(Store* store, StoreEntry** released);
StoreEntry* BSResource_Streamer_TableFind_BGSAIWorldLocation(Store* store, uint64_t handle);
uint64_t BSResource_Streamer_AcquireEntry_BGSAIWorldLocation(Store* store, StoreEntry* entry, void* out);
StoreEntry* BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation(StoreEntry* entry);
void BSTIntrusiveRBTree_Remove_BGSAIWorldLocation(StoreEntry* entry);
void BSResource_Streamer_ReleaseRequestList_BGSAIWorldLocation(Store* store, StoreEntry** released);

// Flushes the pending entries into the buckets, then retires the one entry that
// belongs to the given handle and hands it, with everything the flush could not
// place, to the release pass.
uint64_t BSResource_Streamer_PopMatchingEntry_BGSAIWorldLocation(Store* store, uint64_t handle, void* out)
{
    uint64_t key = 0;
    StoreEntry* released = 0;
    BSResource_Streamer_ConsumeToSchedule_BGSAIWorldLocation(store, &released);

    BSSpinLock* lock = &store->lock;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(reinterpret_cast<long*>(&lock->owningThread), 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    StoreEntry* entry = BSResource_Streamer_TableFind_BGSAIWorldLocation(store, handle);
    if (entry)
    {
        key = BSResource_Streamer_AcquireEntry_BGSAIWorldLocation(store, entry, out);
        if (entry == store->reserved)
            store->reserved = BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation(entry);
        BSTIntrusiveRBTree_Remove_BGSAIWorldLocation(entry);
        *entry->slot = (&store->empty)[0];
        StoreEntry* previous = released;
        entry->slot = 0;
        --store->liveCount;
        released = entry;
        entry->next = previous;
    }

    if (lock)
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&lock->owningThread), 0);
    }

    BSResource_Streamer_ReleaseRequestList_BGSAIWorldLocation(store, &released);
    return key;
}
}   // namespace ns_BSResource_Streamer_PopMatchingEntry_BGSAIWorldLocation

// @f4 0x140004fe0
namespace ns_BSResource_Streamer_PopMatchingEntry_BGSAIWorldLocation_2 {
// Sleep is the Win32 one, reached through the import table.
extern "C" __declspec(dllimport) void Sleep(unsigned long milliseconds);

// One entry of the pool's hash index.
struct PoolNode {
    char pad00[0x10];
    PoolNode* left;        // 0x10
    PoolNode* right;       // 0x18
    char pad20[0x10];
    PoolNode** bucket;     // 0x30
    uint64_t key;          // 0x38
};

// The 24-byte payload stored for each entry.
struct PoolValue {
    uint64_t words[3];
};

extern "C" void BSResource_Streamer_ConsumeToSchedule_BGSAIWorldLocation_2(void* owner, PoolNode** removed);
extern "C" PoolNode* BSResource_Streamer_TableFind_BGSAIWorldLocation_2(void* owner, uint64_t key);
extern "C" uint64_t BSResource_Streamer_AcquireEntry_BGSAIWorldLocation_2(void* owner, PoolNode* node, PoolValue* value);
extern "C" PoolNode* BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation_2(PoolNode* node);
extern "C" void BSTIntrusiveRBTree_Remove_BGSAIWorldLocation_2(PoolNode* node);
extern "C" void BSResource_Streamer_ReleaseRequestList_BGSAIWorldLocation_2(void* owner, PoolNode** removed);

// A fixed-size, keyed pool: a spin-locked open-addressed index over a pool of entries that are also threaded
// through an ordered tree.  src: reasoned name
class PoolMap {
public:
    uint64_t Remove(uint64_t key, PoolValue* value);

private:
    char pad00000[0x22400];
    BSSpinLock lock;       // 0x22400
    char pad22408[0x88];
    PoolNode* root;        // 0x22490
    PoolNode* sentinel;    // 0x22498
    uint32_t count;        // 0x224a0
};

uint64_t PoolMap::Remove(uint64_t key, PoolValue* value)
{
    uint64_t result = 0;
    PoolNode* removed = NULL;
    BSResource_Streamer_ConsumeToSchedule_BGSAIWorldLocation_2(this, &removed);

    BSSpinLock* lock = &this->lock;
    uint32_t spin = 0;
    if (_InterlockedCompareExchange((long*)&lock->owningThread, 1, 0) != 0) {
        do {
            if (spin < 10000) {
                ++spin;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } while (_InterlockedCompareExchange((long*)&lock->owningThread, 1, 0) != 0);
    }
    _mm_mfence();

    PoolNode* node = BSResource_Streamer_TableFind_BGSAIWorldLocation_2(this, key);
    if (node) {
        result = BSResource_Streamer_AcquireEntry_BGSAIWorldLocation_2(this, node, value);
        if (node == root)
            root = BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation_2(node);
        BSTIntrusiveRBTree_Remove_BGSAIWorldLocation_2(node);

        // The index leaves a tombstone behind, the entry goes back through the pending list.
        PoolNode*& tombstone = sentinel;
        *node->bucket = tombstone;
        PoolNode* old = removed;
        node->bucket = NULL;
        --count;
        removed = node;
        node->right = old;
    }

    // Release the guard; a null lock is a no-op.
    if (lock) {
        _mm_mfence();
        _InterlockedExchange((long*)&lock->owningThread, 0);
    }

    BSResource_Streamer_ReleaseRequestList_BGSAIWorldLocation_2(this, &removed);
    return result;
}
}   // namespace ns_BSResource_Streamer_PopMatchingEntry_BGSAIWorldLocation_2

// @f4 0x1400060a0
namespace ns_BSResource_Streamer_ReleaseRequest_BGSAIWorldLocation {
// addr: 0x1400060a0
// src: PC_PDB_2019 0x1400060a0
// src: public symbol name, PC_PDB_2019 0x1400060a0

// BSFixedString
struct BSFixedString_1400060a0
{
    const char* pData;

    ~BSFixedString_1400060a0() { BSFixedString_dtor(); }

    // release
    void BSFixedString_dtor() throw();
};

// BSResource::EntryBase
struct EntryBase_1400060a0;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase_1400060a0* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_1400060a0
{
    EntryBase_1400060a0* pHead;
    EntryBase_1400060a0* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_BGSAIWorldLocation(EntryBase_1400060a0* apEntry) throw();
};

// BSResource::EntryDB for static tri shape buffers
struct EntryDB_1400060a0
{
    uint8_t pad00000[0x240700];
    EntryQueue_1400060a0 queues[512];
    uint32_t uiQueueIndex;
};

extern EntryDB_1400060a0* BSTSingletonSDMBase_pinstanceS_2;

// BSResource::RHandleType
struct RHandle
{
    EntryBase_1400060a0* pEntry;

    RHandle(EntryBase_1400060a0* apEntry) : pEntry(apEntry) {}

    ~RHandle()
    {
        EntryBase_1400060a0* pOld = pEntry;
        if (pOld)
        {
            EntryDB_1400060a0* pDB = BSTSingletonSDMBase_pinstanceS_2;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 511;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
                ((EntryQueue_1400060a0*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_BGSAIWorldLocation(pOld);
            }
        }
    }
};

// BSResource::EntryDBTraits::CArgs
struct CArgs_1400060a0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint64_t uiFlags;
    BSFixedString_1400060a0 name;
};

// BSResource::StreamerTraits::StreamRequest
struct StreamRequest_1400060a0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint8_t pad10[0x28];
    EntryBase_1400060a0* pEntry;
};

// BSTLocklessQueue::PtrMultiProdCons
struct PtrMultiProdCons_1400060a0
{
    StreamRequest_1400060a0* cells[0x8000];
    uint8_t areas[0x200];

    // Add
    void BSTLocklessQueue_PtrMultiProdCons_Add_BGSAIWorldLocation(StreamRequest_1400060a0* apObject) throw();
};

// resource streamer with 16384 request slots
struct Streamer
{
    StreamRequest_1400060a0* pTable[0x8000];
    StreamRequest_1400060a0 objects[0x4000];
    PtrMultiProdCons_1400060a0 freeList;
    PtrMultiProdCons_1400060a0 queue;
    CArgs_1400060a0 cargs[0x4000];

    // ReleaseRequest
    void BSResource_Streamer_ReleaseRequest_BGSAIWorldLocation(StreamRequest_1400060a0* apReq);
};

void Streamer::BSResource_Streamer_ReleaseRequest_BGSAIWorldLocation(StreamRequest_1400060a0* apReq)
{
    RHandle kHandle(apReq->pEntry);
    apReq->pEntry = 0;

    cargs[static_cast<uint32_t>(apReq - objects)].~CArgs_1400060a0();

    queue.BSTLocklessQueue_PtrMultiProdCons_Add_BGSAIWorldLocation(apReq);
}
}   // namespace ns_BSResource_Streamer_ReleaseRequest_BGSAIWorldLocation

// @f4 0x1400064a0
namespace ns_BSTIntrusiveRBTree_Remove_BGSAIWorldLocation {
struct _1400064a0_Node;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation(_1400064a0_Node** root, _1400064a0_Node** fixNode, _1400064a0_Node** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation_3(_1400064a0_Node** root, _1400064a0_Node** fixNode, _1400064a0_Node** fixParent);

struct _1400064a0_Node {
    uint8_t pad_0[0x10];
    _1400064a0_Node* left;
    _1400064a0_Node* right;
    _1400064a0_Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode(_1400064a0_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _1400064a0_Node** rootPtr = z->root;
    _1400064a0_Node* leftNode = z->left;
    _1400064a0_Node* y = z;
    _1400064a0_Node* fixNode;
    _1400064a0_Node* fixParent;
    _1400064a0_Node* fn;
    _1400064a0_Node* fp;
    _1400064a0_Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (_1400064a0_Node*)(z->parentColor & ~(uintptr_t)1);
        fixParent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            fixParent = fp;
        } else {
            fp = (_1400064a0_Node*)(y->parentColor & ~(uintptr_t)1);
            fixParent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        _1400064a0_Node* zParent = (_1400064a0_Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation(rootPtr, &fixNode, &fixParent)
                : BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation_3(rootPtr, &fixNode, &fixParent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = fixParent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_BGSAIWorldLocation

// @f4 0x140006640
namespace ns_BSTIntrusiveRBTree_Remove_BGSAIWorldLocation_2 {
struct _140006640_Node;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation_2(_140006640_Node** root, _140006640_Node** fixNode, _140006640_Node** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation_4(_140006640_Node** root, _140006640_Node** fixNode, _140006640_Node** fixParent);

struct _140006640_Node {
    uint8_t pad_0[0x10];
    _140006640_Node* left;
    _140006640_Node* right;
    _140006640_Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode(_140006640_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _140006640_Node** rootPtr = z->root;
    _140006640_Node* leftNode = z->left;
    _140006640_Node* y = z;
    _140006640_Node* fixNode;
    _140006640_Node* fixParent;
    _140006640_Node* fn;
    _140006640_Node* fp;
    _140006640_Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (_140006640_Node*)(z->parentColor & ~(uintptr_t)1);
        fixParent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            fixParent = fp;
        } else {
            fp = (_140006640_Node*)(y->parentColor & ~(uintptr_t)1);
            fixParent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        _140006640_Node* zParent = (_140006640_Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation_2(rootPtr, &fixNode, &fixParent)
                : BSTIntrusiveRBTree_RebalanceAfterRemove_BGSAIWorldLocation_4(rootPtr, &fixNode, &fixParent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = fixParent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_BGSAIWorldLocation_2

// @f4 0x140006840
namespace ns_BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending(const Entry* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x18];
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_BGSAIWorldLocation(void* streamer, const BSResource::Entry* entry);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_BGSAIWorldLocation(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ScheduleRequest_BGSAIWorldLocation(void* streamer, BSResource::StreamRequest* req);
BSResource::StreamRequest* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next_BGSAIWorldLocation(void* queue);
void __fastcall BSResource_Streamer_TableInsert_BGSAIWorldLocation(void* streamer, BSResource::StreamRequest* req);
void __fastcall BSResource_Streamer_ReleaseRequestList_BGSAIWorldLocation(void* streamer, BSResource::StreamRequest*& deadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad0[0x140000];
    uint8_t kQueue[0x100400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pCurrent;

    void RescheduleEntry(Entry* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x140006840
void Streamer::RescheduleEntry(Entry* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest* pDeadHead = 0;
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_BGSAIWorldLocation(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation(pReq);
                }
                BSTIntrusiveRBTree_Remove_BGSAIWorldLocation(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                BSResource_Streamer_ScheduleRequest_BGSAIWorldLocation(this, pReq);
            }
        } else {
            for (StreamRequest* pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSAIWorldLocation(kQueue); pQReq != 0; pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSAIWorldLocation(kQueue)) {
                _mm_mfence();
                if (IsPending(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    BSResource_Streamer_ScheduleRequest_BGSAIWorldLocation(this, pQReq);
                    BSResource_Streamer_TableInsert_BGSAIWorldLocation(this, pQReq);
                    continue;
                }
                StreamRequest* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    BSResource_Streamer_ReleaseRequestList_BGSAIWorldLocation(this, pDeadHead);
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation

// @f4 0x140006a20
namespace ns_BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending(const Entry* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x18];
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_BGSAIWorldLocation_2(void* streamer, const BSResource::Entry* entry);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation_2(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_BGSAIWorldLocation_2(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ScheduleRequest_BGSAIWorldLocation_2(void* streamer, BSResource::StreamRequest* req);
BSResource::StreamRequest* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next_BGSAIWorldLocation_2(void* queue);
void __fastcall BSResource_Streamer_TableInsert_BGSAIWorldLocation_2(void* streamer, BSResource::StreamRequest* req);
void __fastcall BSResource_Streamer_ReleaseRequestList_BGSAIWorldLocation_2(void* streamer, BSResource::StreamRequest*& deadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad0[0x14000];
    uint8_t kQueue[0xe400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pCurrent;

    void RescheduleEntry(Entry* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x140006a20
void Streamer::RescheduleEntry(Entry* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest* pDeadHead = 0;
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_BGSAIWorldLocation_2(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation_2(pReq);
                }
                BSTIntrusiveRBTree_Remove_BGSAIWorldLocation_2(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                BSResource_Streamer_ScheduleRequest_BGSAIWorldLocation_2(this, pReq);
            }
        } else {
            for (StreamRequest* pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSAIWorldLocation_2(kQueue); pQReq != 0; pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSAIWorldLocation_2(kQueue)) {
                _mm_mfence();
                if (IsPending(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    BSResource_Streamer_ScheduleRequest_BGSAIWorldLocation_2(this, pQReq);
                    BSResource_Streamer_TableInsert_BGSAIWorldLocation_2(this, pQReq);
                    continue;
                }
                StreamRequest* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    BSResource_Streamer_ReleaseRequestList_BGSAIWorldLocation_2(this, pDeadHead);
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2

// @f4 0x140006c00
namespace ns_BGSSaveGameBuffer_SaveData_bool_u_int_u_int {
extern "C" {
void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t capacity);
void BGSSaveGameBuffer_SaveDataEndian(void* self, const uint8_t* source, uint32_t count,
                   uint32_t itemSize, uint32_t flags);
}

// src: Fallout 4 1.10.163 disassembly
void AppendBytes(void* self, const uint8_t* source, uint32_t count, uint32_t flags)
{
    if (count == 1) {
        uint8_t value = *source;
        uint8_t* object = static_cast<uint8_t*>(self);
        BSTArrayHeapAllocator* allocator =
            reinterpret_cast<BSTArrayHeapAllocator*>(object + 0x08);
        BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(object + 0x14);

        uint32_t newSize = array->size + 1;
        if (newSize > allocator->capacity)
            BGSSaveGameBuffer_ExpandBuffer(self, newSize);

        static_cast<uint8_t*>(allocator->data)[array->size] = value;
        array->size = newSize;
    } else {
        BGSSaveGameBuffer_SaveDataEndian(self, source, count, 1, flags);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_bool_u_int_u_int

// @f4 0x140006c70
namespace ns_BSResource_Streamer_ScheduleRequest_BGSAIWorldLocation {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_4;

// key wrapper built from a request pointer
struct StreamRequestKey
{
    StreamRequest* pReq;

    StreamRequestKey(StreamRequest* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert_BGSAIWorldLocation(StreamRequest*& aprRoot, StreamRequest* apNode, StreamRequest*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer
{
    uint8_t pad00000[0x240488];
    StreamRequest* pRoot;
    StreamRequest* pFirst;

    static const StreamRequestKey& GetKey(StreamRequest* apReq)
    {
        const StreamRequestKey& kKey = apReq ? StreamRequestKey(apReq) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_4);
        const StreamRequestKey* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest_BGSAIWorldLocation(StreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ScheduleRequest_BGSAIWorldLocation(StreamRequest* apReq)
{
    StreamRequest* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert_BGSAIWorldLocation(pRoot, apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_BGSAIWorldLocation

// @f4 0x140006d00
namespace ns_BSResource_Streamer_ScheduleRequest_BGSAIWorldLocation_2 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_3;

// key wrapper built from a request pointer
struct StreamRequestKey
{
    StreamRequest* pReq;

    StreamRequestKey(StreamRequest* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert_BGSAIWorldLocation_2(StreamRequest*& aprRoot, StreamRequest* apNode, StreamRequest*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer
{
    uint8_t pad00000[0x22488];
    StreamRequest* pRoot;
    StreamRequest* pFirst;

    static const StreamRequestKey& GetKey(StreamRequest* apReq)
    {
        const StreamRequestKey& kKey = apReq ? StreamRequestKey(apReq) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_3);
        const StreamRequestKey* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest_BGSAIWorldLocation_2(StreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ScheduleRequest_BGSAIWorldLocation_2(StreamRequest* apReq)
{
    StreamRequest* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert_BGSAIWorldLocation_2(pRoot, apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_BGSAIWorldLocation_2

// @f4 0x140006e70
namespace ns_IAIWorldLocation_SetRadius {
class IAIWorldLocation {
public:
    virtual void SetRadius();
};

void IAIWorldLocation::SetRadius()
{
}
}   // namespace ns_IAIWorldLocation_SetRadius

// @f4 0x140006e80
namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRed_BGSAIWorldLocation {
// Private stand-in (Q5 debt): qword flag word behind a 0x28-byte header.
struct Flagged28 {
    char pad0000[0x28];
    unsigned long long flags;    // 0x28
};

// Clears or sets the low flag bit depending on the requested state.
void BSResource_StreamerTraits_RBTNodeAccess_SetRed_BGSAIWorldLocation(Flagged28* self, bool on)
{
    if (on) {
        self->flags &= ~1ULL;
    } else {
        self->flags |= 1ULL;
    }
}
}   // namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRed_BGSAIWorldLocation

// @f4 0x140006e90
namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRed_BGSAIWorldLocation_2 {
struct FlagHolder
{
    char     pad[0x28];
    uint64_t flags;
};

void BSResource_StreamerTraits_RBTNodeAccess_SetRed_BGSAIWorldLocation_2(FlagHolder* self, bool set)
{
    if (set)
        self->flags &= ~uint64_t(1);
    else
        self->flags |= uint64_t(1);
}
}   // namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRed_BGSAIWorldLocation_2

// @f4 0x140006ea0
namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_BGSAIWorldLocation {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_BGSAIWorldLocation(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_BGSAIWorldLocation

// @f4 0x140006eb0
namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_BGSAIWorldLocation_2 {
struct REFR_Data_18
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    void *unk18;
};

// Stores the given pointer in the object's slot at offset 0x18.
void BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_BGSAIWorldLocation_2(REFR_Data_18 *pObject, void *pValue)
{
    pObject->unk18 = pValue;
}
}   // namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_BGSAIWorldLocation_2

// @f4 0x140006ec0
namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRootPtr_BGSAIWorldLocation {
struct REFR_Data_20
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    void *unk20;
};

// Stores the given pointer in the object's slot at offset 0x20.
void BSResource_StreamerTraits_RBTNodeAccess_SetRootPtr_BGSAIWorldLocation(REFR_Data_20 *pObject, void *pValue)
{
    pObject->unk20 = pValue;
}
}   // namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRootPtr_BGSAIWorldLocation

// @f4 0x140006ed0
namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRootPtr_BGSAIWorldLocation_2 {
struct REFR_Data_20B
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    void *unk20;
};

// Stores the given pointer in the object's slot at offset 0x20.
void BSResource_StreamerTraits_RBTNodeAccess_SetRootPtr_BGSAIWorldLocation_2(REFR_Data_20B *pObject, void *pValue)
{
    pObject->unk20 = pValue;
}
}   // namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRootPtr_BGSAIWorldLocation_2

// @f4 0x140006ee0
namespace ns_BSTIntrusiveRBTree_LeftRight_SetThisSide_BGSAIWorldLocation {
struct REFR_Data_10
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    void *unk10;
};

// Stores the given pointer in the object's slot at offset 0x10.
void BSTIntrusiveRBTree_LeftRight_SetThisSide_BGSAIWorldLocation(REFR_Data_10 *pObject, void *pValue)
{
    pObject->unk10 = pValue;
}
}   // namespace ns_BSTIntrusiveRBTree_LeftRight_SetThisSide_BGSAIWorldLocation

// @f4 0x140006ef0
namespace ns_BSTIntrusiveRBTree_LeftRight_SetThisSide_BGSAIWorldLocation_2 {
struct Object_Slot10
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    void *unk10;
};

// Stores the given pointer in the object's slot at offset 0x10.
void BSTIntrusiveRBTree_LeftRight_SetThisSide_BGSAIWorldLocation_2(Object_Slot10 *pObject, void *pValue)
{
    pObject->unk10 = pValue;
}
}   // namespace ns_BSTIntrusiveRBTree_LeftRight_SetThisSide_BGSAIWorldLocation_2

// @f4 0x140006f00
namespace ns_BSTIntrusiveRBTree_RightLeft_SetThisSide_BGSAIWorldLocation {
struct Object_Slot18
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    void *unk18;
};

// Stores the given pointer in the object's slot at offset 0x18.
void BSTIntrusiveRBTree_RightLeft_SetThisSide_BGSAIWorldLocation(Object_Slot18 *pObject, void *pValue)
{
    pObject->unk18 = pValue;
}
}   // namespace ns_BSTIntrusiveRBTree_RightLeft_SetThisSide_BGSAIWorldLocation

// @f4 0x140006f10
namespace ns_BSTIntrusiveRBTree_RightLeft_SetThisSide_BGSAIWorldLocation_2 {
struct Object_Slot18B
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    void *unk18;
};

// Stores the given pointer in the object's slot at offset 0x18.
void BSTIntrusiveRBTree_RightLeft_SetThisSide_BGSAIWorldLocation_2(Object_Slot18B *pObject, void *pValue)
{
    pObject->unk18 = pValue;
}
}   // namespace ns_BSTIntrusiveRBTree_RightLeft_SetThisSide_BGSAIWorldLocation_2

// @f4 0x140006f20
namespace ns_BSSafeSleep_Sleep {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Sleeps the current thread briefly for the first ten thousand yields and for a
// full millisecond after that.
void BSSafeSleep_Sleep(uint32_t* spinCount)
{
    if (*spinCount < 10000)
    {
        ++*spinCount;
        Sleep(0);
    }
    else
    {
        Sleep(1);
    }
}
}   // namespace ns_BSSafeSleep_Sleep

// @f4 0x140006f50
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Sync_BGSAIWorldLocation {
// Empty stub: returns immediately without touching any state.
void BSTLocklessQueue_PtrMultiProdCons_Sync_BGSAIWorldLocation() {
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Sync_BGSAIWorldLocation

// @f4 0x140006f60
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Sync_BGSAIWorldLocation_2 {
// Empty function: does nothing and returns.
void BSTLocklessQueue_PtrMultiProdCons_Sync_BGSAIWorldLocation_2()
{
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Sync_BGSAIWorldLocation_2

// @f4 0x140006f70
namespace ns_BSResource_Streamer_TableFind_BGSAIWorldLocation {
void* BSResource_Streamer_TableFind_BGSAIWorldLocation(const void* self, uintptr_t key)
{
    const uint8_t* const base = static_cast<const uint8_t*>(self);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(base + 0x2404a0);
    void* result = 0;
    uint32_t probes = 0x8000;
    uint32_t index = static_cast<uint32_t>(key >> 4) & 0x7fff;

    while (remaining != 0 && probes != 0) {
        void* entry = reinterpret_cast<void* const*>(base)[index];
        if (entry == 0) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<void* const*>(base + 0x240498)) {
            if (*reinterpret_cast<const uintptr_t*>(static_cast<const uint8_t*>(entry) + 0x38) == key) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }

        index = (index * 5 + 1) & 0x7fff;
        --probes;
    }

    return result;
}
}   // namespace ns_BSResource_Streamer_TableFind_BGSAIWorldLocation

// @f4 0x140006ff0
namespace ns_BSResource_Streamer_TableFind_BGSAIWorldLocation_2 {
void* BSResource_Streamer_TableFind_BGSAIWorldLocation_2(void* self, uintptr_t key)
{
    unsigned char* table = static_cast<unsigned char*>(self);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(table + 0x224a0);
    uint32_t index = static_cast<uint32_t>(key >> 4) & 0x7ff;
    void* result = 0;
    uint32_t probes = 0x800;

    while (remaining != 0) {
        if (probes == 0)
            break;

        void* entry = reinterpret_cast<void* const*>(table)[index];
        if (entry == 0) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<void* const*>(table + 0x22498)) {
            if (*reinterpret_cast<const uintptr_t*>(
                    static_cast<const unsigned char*>(entry) + 0x38) == key) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }

        index *= 5;
        --probes;
        ++index;
        index &= 0x7ff;
    }

    return result;
}
}   // namespace ns_BSResource_Streamer_TableFind_BGSAIWorldLocation_2

// @f4 0x140007070
namespace ns_BSResource_Streamer_TableInsert_BGSAIWorldLocation {
struct BigItem {
    char pad00[0x30];
    void* link;
    uint64_t key;
};

struct BigTable {
    void* slots[0x8000];
    char pad40000[0x200498];
    void* sentinel;
    int count;
};

void BSResource_Streamer_TableInsert_BGSAIWorldLocation(BigTable* table, BigItem* item)
{
    uint32_t index = (uint32_t)((item->key >> 4) & 0x7fff);
    uint32_t found = 0x8000;
    uint32_t tries = 0x8000;
    while (found == 0x8000 && tries) {
        void* entry = table->slots[index];
        if (!entry || entry == table->sentinel)
            found = index;
        index = (index * 5 + 1) & 0x7fff;
        --tries;
    }
    void** slot = &table->slots[found];
    item->link = slot;
    *slot = item;
    ++table->count;
}
}   // namespace ns_BSResource_Streamer_TableInsert_BGSAIWorldLocation

// @f4 0x1400070e0
namespace ns_BSResource_Streamer_TableInsert_BGSAIWorldLocation_2 {
struct SmallItem {
    char pad00[0x30];
    void* link;
    uint64_t key;
};

struct SmallTable {
    void* slots[0x800];
    char pad4000[0x1e498];
    void* sentinel;
    int count;
};

void BSResource_Streamer_TableInsert_BGSAIWorldLocation_2(SmallTable* table, SmallItem* item)
{
    uint32_t index = (uint32_t)((item->key >> 4) & 0x7ff);
    uint32_t found = 0x800;
    uint32_t tries = 0x800;
    while (found == 0x800 && tries) {
        void* entry = table->slots[index];
        if (!entry || entry == table->sentinel)
            found = index;
        index = (index * 5 + 1) & 0x7ff;
        --tries;
    }
    void** slot = &table->slots[found];
    item->link = slot;
    *slot = item;
    ++table->count;
}
}   // namespace ns_BSResource_Streamer_TableInsert_BGSAIWorldLocation_2

// @f4 0x140007150
namespace ns_BSResource_Streamer_TableRemove_BGSAIWorldLocation {
// The engine-wide store: the pending value and the number of queued entries.
struct PendingStore
{
    uint8_t unk0000[0x240498];
    void* pending;    // 240498
    uint32_t queued;  // 2404A0
};

// Queue entry whose slot at 0x30 receives the store's pending value.
struct QueueSlot
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void** slot;   // 30
};

// Hands the store's pending value to the entry's slot, clears the slot and drops
// the store's queued count.
void BSResource_Streamer_TableRemove_BGSAIWorldLocation(PendingStore* store, QueueSlot* entry)
{
    *entry->slot = store->pending;
    entry->slot = 0;
    --store->queued;
}
}   // namespace ns_BSResource_Streamer_TableRemove_BGSAIWorldLocation

// @f4 0x140007170
namespace ns_BSResource_Streamer_TableRemove_BGSAIWorldLocation_2 {
// The engine-wide store: the pending value and the number of queued entries.
struct PendingStoreSmall
{
    uint8_t unk0000[0x22498];
    void* pending;    // 22498
    uint32_t queued;  // 224A0
};

// Queue entry whose slot at 0x30 receives the store's pending value.
struct QueuedSlotEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void** slot;   // 30
};

// Hands the store's pending value to the entry's slot, clears the slot and drops
// the store's queued count.
void BSResource_Streamer_TableRemove_BGSAIWorldLocation_2(PendingStoreSmall* store, QueuedSlotEntry* entry)
{
    *entry->slot = store->pending;
    entry->slot = 0;
    --store->queued;
}
}   // namespace ns_BSResource_Streamer_TableRemove_BGSAIWorldLocation_2

// @f4 0x140007190
namespace ns_BSAutoLockDefaultPolicy_BSNonReentrantSpinLock_Unlock {
// Publishes the null replacement across all threads: fence first, then the
// atomic swap that hands back the previous value.
long BSAutoLockDefaultPolicy_BSNonReentrantSpinLock_Unlock(long* target)
{
    _mm_mfence();
    return _InterlockedExchange(target, 0);
}
}   // namespace ns_BSAutoLockDefaultPolicy_BSNonReentrantSpinLock_Unlock

// @f4 0x1400071a0
namespace ns_BSNonReentrantSpinLock_Unlock {
// Releases the lock: the fence publishes earlier writes, then the owner slot is cleared
// and the previous owner is handed back.
int BSNonReentrantSpinLock_Unlock(int *pOwner)
{
    _mm_mfence();
    return (int)_InterlockedExchange((long *)pOwner, 0);
}
}   // namespace ns_BSNonReentrantSpinLock_Unlock

// @f4 0x1400071b0
namespace ns_BSResource_Streamer_UnscheduleRequest_BGSAIWorldLocation {
extern "C" {
void* BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation(void* object);
void BSTIntrusiveRBTree_Remove_BGSAIWorldLocation(void* object);
}

void BSTIntrusiveRBTree_Remove_BGSAIWorldLocation_remove(void* self, void* object) // src: Fallout 4 1.10.163
{
    void*& current = *reinterpret_cast<void**>(
        static_cast<unsigned char*>(self) + 0x240490);
    if (object == current)
        current = BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation(object);

    BSTIntrusiveRBTree_Remove_BGSAIWorldLocation(object);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_BGSAIWorldLocation

// @f4 0x1400071f0
namespace ns_BSResource_Streamer_UnscheduleRequest_BGSAIWorldLocation_2 {
extern "C" {
void* BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation_2(void* item);
void BSTIntrusiveRBTree_Remove_BGSAIWorldLocation_2(void* item);
}

void BSResource_Streamer_UnscheduleRequest_BGSAIWorldLocation(void* self, void* item)
{
    void** current = reinterpret_cast<void**>(
        static_cast<unsigned char*>(self) + 0x22490);

    if (item == *current)
        *current = BSTIntrusiveRBTree_Iterate_BGSAIWorldLocation_2(item);

    BSTIntrusiveRBTree_Remove_BGSAIWorldLocation_2(item);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_BGSAIWorldLocation_2

// @f4 0x140007230
namespace ns_noop {
void noop()
{
}
}   // namespace ns_noop

// @f4 0x14299fda0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation

// @f4 0x14299fdb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_2();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_2()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_2

// @f4 0x14299fdc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_3();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_3()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_3

// @f4 0x14299fdd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_4();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_4()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_4

// @f4 0x14299fde0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocation {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char EmptyIdentifierSC_BGSAIWorldLocation[];

void SubgraphIdentifier_ctor_u_int64(unsigned char* data, int flags);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocation()
{
    SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSAIWorldLocation, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocation

// @f4 0x142b51590
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation

// @f4 0x142b515a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_2 {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_2

// @f4 0x142b515b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_3 {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_3

// @f4 0x142b515c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_4 {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocation_4

// @f4 0x142b515d0
namespace ns_atexit_BSTSingletonImplicit_instance_BGSAIWorldLocation {
extern unsigned char instance_at_8_BGSAIWorldLocation[];
void BSTScatterTableBase_dtor_BGSAIWorldLocation(void*);

void atexit_BSTSingletonImplicit_instance_BGSAIWorldLocation()
{
    BSTScatterTableBase_dtor_BGSAIWorldLocation(instance_at_8_BGSAIWorldLocation);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BGSAIWorldLocation
