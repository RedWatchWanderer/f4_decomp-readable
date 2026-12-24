// Functions of game/magic/MagicLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142a96ce0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicLight {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicLight();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicLight() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicLight);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicLight

// @f4 0x142a96d10
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MagicLight {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MagicLight()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MagicLight

// @f4 0x142a96d20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MagicLight {
void atexit_BSResource_StreamerTraits_MaxKeyValue_MagicLight();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_MagicLight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_MagicLight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MagicLight

// @f4 0x142a96d30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MagicLight_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_MagicLight_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_MagicLight_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_MagicLight_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MagicLight_2

// @f4 0x142a96d40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MagicLight_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_MagicLight_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_MagicLight_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_MagicLight_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MagicLight_3

// @f4 0x142a96d50
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MagicLight {
extern unsigned char EmptyIdentifierSC_MagicLight[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MagicLight()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_MagicLight, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MagicLight

// @f4 0x142bd55f0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicLight {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicLight()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicLight

// @f4 0x142bd5650
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MagicLight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_MagicLight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MagicLight

// @f4 0x142bd5660
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MagicLight_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_MagicLight_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MagicLight_2

// @f4 0x142bd5670
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MagicLight_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_MagicLight_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MagicLight_3
