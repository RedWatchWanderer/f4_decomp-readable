// Functions of shared/animation/BGSRetargetOnDeleteExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1429a2290
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRetargetOnDeleteExtraData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRetargetOnDeleteExtraData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRetargetOnDeleteExtraData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRetargetOnDeleteExtraData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRetargetOnDeleteExtraData

// @f4 0x1429a22c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSRetargetOnDeleteExtraData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSRetargetOnDeleteExtraData();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSRetargetOnDeleteExtraData()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSRetargetOnDeleteExtraData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSRetargetOnDeleteExtraData

// @f4 0x1429a22d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSRetargetOnDeleteExtraData_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSRetargetOnDeleteExtraData_2();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSRetargetOnDeleteExtraData_2()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSRetargetOnDeleteExtraData_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSRetargetOnDeleteExtraData_2

// @f4 0x1429a22e0
namespace ns_init_BGSRetargetOnDeleteExtraData_RetargetExtraName {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BSFixedString_ctor_char(void* object, const char* name);
int atexit_atonexit(void* destructor);

extern unsigned char BGSRetargetOnDeleteExtraData_RetargetExtraName[];
extern unsigned char atexit_BGSRetargetOnDeleteExtraData_RetargetExtraName[];

void init_BGSRetargetOnDeleteExtraData_RetargetExtraName()
{
    BSFixedString_ctor_char(BGSRetargetOnDeleteExtraData_RetargetExtraName, "BGSRetargetOnDeleteExtra");
    atexit_atonexit(atexit_BGSRetargetOnDeleteExtraData_RetargetExtraName);
}
}   // namespace ns_init_BGSRetargetOnDeleteExtraData_RetargetExtraName

// @f4 0x1429a2310
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSRetargetOnDeleteExtraData {
extern unsigned char EmptyIdentifierSC_BGSRetargetOnDeleteExtraData[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSRetargetOnDeleteExtraData()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSRetargetOnDeleteExtraData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSRetargetOnDeleteExtraData

// @f4 0x142b52510
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRetargetOnDeleteExtraData {
// The destructor of a static array of handle entries, written out as the function the compiler generates,
// because the checker binds only placeholders: it releases the entries from the last to the first.


class BSHandleRefObject  // src: RTTI
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;  // low 10 bits: references; bit 10: a handle is active
};

class HandleEntry
{
public:
    ~HandleEntry()
    {
        BSHandleRefObject* released = object;
        if (released && (_InterlockedDecrement(&released->refCount) & 0x3FF) == 0)
            released->DeleteThis();
    }

    unsigned int bits;
    unsigned char unknown004[4];
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRetargetOnDeleteExtraData()
{
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries + 0x200000;
    for (int count = 0x1FFFFF; count >= 0; --count)
    {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRetargetOnDeleteExtraData

// @f4 0x142b52570
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSRetargetOnDeleteExtraData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSRetargetOnDeleteExtraData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSRetargetOnDeleteExtraData

// @f4 0x142b52580
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSRetargetOnDeleteExtraData_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSRetargetOnDeleteExtraData_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSRetargetOnDeleteExtraData_2

// @f4 0x142b52590
namespace ns_atexit_BGSRetargetOnDeleteExtraData_RetargetExtraName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSRetargetOnDeleteExtraData_RetargetExtraName;
void BSFixedString_dtor(void *object);

void atexit_BGSRetargetOnDeleteExtraData_RetargetExtraName() { BSFixedString_dtor(&BGSRetargetOnDeleteExtraData_RetargetExtraName); }
}   // namespace ns_atexit_BGSRetargetOnDeleteExtraData_RetargetExtraName
