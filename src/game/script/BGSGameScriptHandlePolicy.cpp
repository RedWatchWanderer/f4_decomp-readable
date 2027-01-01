// Functions of game/script/BGSGameScriptHandlePolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <memory>
#include <stddef.h>
#include <atomic>
#include "BSTArray.h"
#include <new>
#include "BaseFormComponent.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/ContainerObject.h"
#include "shared/EntryManager.h"
#include "shared/FixedString.h"
#include "shared/HandleOwner.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/MapEntry.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ReadWriteLock.h"
#include "shared/RemovedEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/TableEntry.h"
#include "ENUM_FORM_ID.h"
#include "BSTArray_inst.h"
#include "shared/HashEntry.h"
#include "types/BSInputEnableManager.h"
#include "types/BSInputEnableLayer.h"
#include "types/ExtraDataList.h"
#include "types/TBO_InstanceData.h"
#include "enums/BSContainer.h"
#include "types/BSScript_IObjectHandlePolicy.h"
#include "types/GameScript_BaseHandleReaderWriter.h"
#include "types/GameScript_HandlePolicy.h"
#include "enums/BSStorageDefs.h"
#include "layout/BGSInventoryItem.h"
#include "layout/BGSInventoryItem_Stack.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSTSmartPointer_ExtraDataList.h"
#include "layout/BSTSmartPointer_Stack.h"
#include "layout/ContainerObject.h"

// @f4 0x1412e1cc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptHandlePolicy_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSGameScriptHandlePolicy_lambda_3917b636_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSGameScriptHandlePolicy_lambda_3917b636_operator_call

// @f4 0x1412e1d10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptHandlePolicy_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSGameScriptHandlePolicy_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSGameScriptHandlePolicy_lambda_4b841932_operator_call

// @f4 0x1412e1d60  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_BGSGameScriptHandlePolicy_lambda_4d1c0899_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSGameScriptHandlePolicy_lambda_4d1c0899_operator_call(void* self, BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptHandlePolicy_lambda_4d1c0899_operator_call

// @f4 0x1412e1d90  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_BGSGameScriptHandlePolicy_lambda_4d1c0899_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSGameScriptHandlePolicy_lambda_4d1c0899_helper_func_cdecl(BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptHandlePolicy_lambda_4d1c0899_helper_func_cdecl

// @f4 0x1412e1dc0  game/script/BGSGameScriptHandlePolicy.cpp:661
namespace ns_GameScript_HandlePolicy_HandleIsType {
class BGSBaseAlias;
class BGSRefAlias;
class BGSRefCollectionAlias;
extern BGSBaseAlias *GameScript_GetAlias(unsigned short, unsigned);
extern const BGSBaseAlias *BGSLocAlias_IsLocAlias_TESQuest(const BGSBaseAlias *);
extern BGSRefCollectionAlias *BGSRefCollectionAlias_IsRefCollectionAlias(BGSBaseAlias *);
extern BGSRefAlias *BGSRefAlias_IsRefAlias(BGSBaseAlias *);
extern int TESForm_GetFormTypeByNumericID(unsigned);
extern bool TESObjectREFR_IsReferenceFormType(int);

namespace GameScript {
class HandlePolicy {
public:
    virtual ~HandlePolicy();
    virtual bool HandleIsType(unsigned, unsigned __int64) const;
    virtual bool GetHandleType(unsigned __int64, unsigned &) const;
    virtual bool IsHandleLoaded(unsigned __int64) const;
    virtual bool IsHandleObjectAvailable(unsigned __int64) const;
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64) const;
    virtual unsigned __int64 EmptyHandle() const;
};
}

enum ScriptFormType {
    keyword = 4,
    activator = 0x1b,
    flora = 0x29,
    furniture = 0x2a,
    miscItem = 0x23,
    key = 0x2f,
    staticObject = 0x24,
    reference = 0x40,
    baseAlias = 0xa0,
    refAlias = 0xa1,
    locationAlias = 0xa2,
    refCollectionAlias = 0xa5,
    activeEffect = 0xa3,
    inputEnableLayer = 0xa4
};

// src: PC_PDB_2019 0x1412e1dc0
bool GameScript::HandlePolicy::HandleIsType(unsigned auiType, unsigned __int64 auiHandle) const
{
    bool bretVal = false;
    if (auiHandle != EmptyHandle()) {
        if (auiType == ~0u) {
            bretVal = true;
        } else {
            unsigned short kind = static_cast<unsigned short>(auiHandle >> 48);
            if (kind == 0) {
                unsigned short aliasID = static_cast<unsigned short>(auiHandle >> 32);
                bool bisAlias = aliasID != 0xffff;
                if (auiType != baseAlias) {
                    if (auiType == refAlias || auiType == locationAlias || auiType == refCollectionAlias) {
                        if (bisAlias) {
                            BGSBaseAlias *pbaseAlias = GameScript_GetAlias(aliasID, static_cast<unsigned>(auiHandle));
                            if (pbaseAlias) {
                                if (auiType == locationAlias)
                                    bretVal = BGSLocAlias_IsLocAlias_TESQuest(pbaseAlias) != 0;
                                else if (auiType == refCollectionAlias)
                                    bretVal = BGSRefCollectionAlias_IsRefCollectionAlias(pbaseAlias) != 0;
                                else if (auiType == refAlias)
                                    bretVal = BGSRefAlias_IsRefAlias(pbaseAlias) != 0;
                            }
                        }
                    } else if (auiType != activeEffect && auiType != inputEnableLayer) {
                        if (auiType == 0) {
                            bretVal = !bisAlias;
                        } else if (!bisAlias) {
                            int eformType = TESForm_GetFormTypeByNumericID(static_cast<unsigned>(auiHandle));
                            bretVal = static_cast<unsigned>(eformType) == auiType;
                            if (!bretVal) {
                                switch (auiType) {
                                case keyword: bretVal = eformType == LCRT_ID; break;
                                case activator: bretVal = eformType == TACT_ID || eformType == flora || eformType == furniture; break;
                                case miscItem: bretVal = eformType == key || eformType == COBJ_ID || eformType == SLGM_ID; break;
                                case staticObject: bretVal = eformType == MSTT_ID; break;
                                case reference: bretVal = TESObjectREFR_IsReferenceFormType(eformType); break;
                                }
                            }
                        }
                    }
                } else {
                    bretVal = bisAlias;
                }
            } else if (kind == 1) {
                bretVal = auiType == 0 || auiType == reference;
            } else if (kind == 2) {
                bretVal = auiType == activeEffect;
            } else if (kind == 3) {
                bretVal = auiType == inputEnableLayer;
            }
        }
    }
    return bretVal;
}
}   // namespace ns_GameScript_HandlePolicy_HandleIsType

// @f4 0x1412e2030  game/script/BGSGameScriptHandlePolicy.cpp:750
namespace ns_GameScript_HandlePolicy_GetHandleType {
// src: PC_PDB_2019 0x1412e2030


class BGSBaseAlias;

void* BGSLocAlias_IsLocAlias_TESQuest(BGSBaseAlias* apAlias);

class BGSRefCollectionAlias {
public:
    static BGSRefCollectionAlias* IsRefCollectionAlias(BGSBaseAlias* apAlias);
};

class BGSRefAlias {
public:
    static BGSRefAlias* IsRefAlias(BGSBaseAlias* apAlias);
};

class TESForm {
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    static ENUM_FORM_ID GetFormTypeByNumericID(unsigned int auiFormID);

    uint64_t f00[3];
    uint16_t sInGameFormFlags;
    uint8_t cFormType; // +0x1a
};

class TESQuest : public TESForm {
public:
    BGSBaseAlias* GetAlias(unsigned int auiAliasID) const;
};

namespace GameScript {

class HandlePolicy {
public:
    virtual ~HandlePolicy();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual uint64_t EmptyHandle() const; // +0x30 (6)

    bool GetHandleType(uint64_t aHandle, uint32_t& arTypeOut) const;
};

// src: PC_PDB_2019 0x1412e2030
bool HandlePolicy::GetHandleType(uint64_t auiHandle, uint32_t& aruiType) const
{
    bool bretVal = (auiHandle != EmptyHandle());
    if (bretVal) {
        uint16_t usUpper = static_cast<uint16_t>(auiHandle >> 48);
        if (usUpper == 0) {
            uint16_t usAlias = static_cast<uint16_t>(auiHandle >> 32);
            uint32_t uiFormID = static_cast<uint32_t>(auiHandle);
            if (usAlias != 0xffff) {
                TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
                if (pForm && pForm->cFormType == 0x50) {
                    BGSBaseAlias* pAlias = static_cast<TESQuest*>(pForm)->GetAlias(usAlias);
                    if (pAlias) {
                        if (BGSLocAlias_IsLocAlias_TESQuest(pAlias)) {
                            aruiType = 0xa2;
                        } else if (BGSRefCollectionAlias::IsRefCollectionAlias(pAlias)) {
                            aruiType = 0xa5;
                        } else if (BGSRefAlias::IsRefAlias(pAlias)) {
                            aruiType = 0xa1;
                        } else {
                            bretVal = false;
                        }
                    } else {
                        bretVal = false;
                    }
                } else {
                    bretVal = false;
                }
            } else {
                ENUM_FORM_ID eFormType = TESForm::GetFormTypeByNumericID(uiFormID);
                aruiType = eFormType;
                bretVal = (eFormType != 0);
            }
        } else if (usUpper == 1) {
            aruiType = 0x40;
        } else if (usUpper == 2) {
            aruiType = 0xa3;
        } else if (usUpper == 3) {
            aruiType = 0xa4;
        } else {
            bretVal = false;
        }
    }
    return bretVal;
}

} // namespace GameScript
}   // namespace ns_GameScript_HandlePolicy_GetHandleType

// @f4 0x1412e2150  game/script/BGSGameScriptHandlePolicy.cpp:798
namespace ns_GameScript_HandlePolicy_IsHandleLoaded {
// TESForm::GetFormByNumericID (not declared in TESForm.h)
TESForm* TESForm_GetFormByNumericID(unsigned int aiSearchID);

class BGSBaseAlias;

// src: PDB 1.10.155 (base, GetAlias)
class TESQuest : public TESForm
{
public:
    BGSBaseAlias* GetAlias(unsigned int aiAliasID) const;
};

// src: PDB 1.10.155 (vtable, AliasName at 0x08, pOwningQuest at 0x10)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    BSFixedString AliasName;  // 0x08
    TESQuest* pOwningQuest;   // 0x10
};


extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

namespace GameScript
{
    // src: PC_PDB_2019 0x1412e2150 (virtual slots 0..6)
    class HandlePolicy
    {
    public:
        virtual ~HandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const;
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& aruiType) const;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 aHandle) const;
        virtual unsigned __int64 EmptyHandle() const;
    };

    namespace
    {
        // src: PC_PDB_2019 0x1412e4cf0
        TESObjectREFR* GetInventoryObjectRefr(unsigned short ausInventoryID, unsigned int auiContainerID);

        // Q14: bool helper preserves the game's shr/test sequence on iFormFlags bit 21
        inline bool IsFormStillLoading(const TESForm* apForm)
        {
            return ((apForm->iFormFlags >> 21) & 1) != 0;
        }
    }
}

// src: PC_PDB_2019 0x1412e2150
bool GameScript::HandlePolicy::IsHandleLoaded(unsigned __int64 auiHandle) const
{
    bool bretVal = (auiHandle == EmptyHandle());
    if (!bretVal)
    {
        unsigned short usType = static_cast<unsigned short>(auiHandle >> 48);
        if (usType == 0)
        {
            unsigned short usAliasID = static_cast<unsigned short>(auiHandle >> 32);
            unsigned int uiFormID = static_cast<unsigned int>(auiHandle);
            if (usAliasID == 0xFFFF)
            {
                TESForm* pForm = TESForm_GetFormByNumericID(uiFormID);
                bretVal = pForm && !IsFormStillLoading(pForm);
            }
            else
            {
                TESForm* pForm = TESForm_GetFormByNumericID(uiFormID);
                BGSBaseAlias* pAlias = 0;
                if (pForm && pForm->cFormType == QUST_ID)
                {
                    pAlias = static_cast<TESQuest*>(pForm)->GetAlias(usAliasID);
                }
                bretVal = pAlias && !IsFormStillLoading(pAlias->pOwningQuest);
            }
        }
        else if (usType == 1)
        {
            TESObjectREFR* pRefr = GetInventoryObjectRefr(
                static_cast<unsigned short>(auiHandle >> 32),
                static_cast<unsigned int>(auiHandle));
            bretVal = pRefr && !IsFormStillLoading(pRefr);
        }
        else if (usType == 2)
        {
            TESForm* pForm = TESForm_GetFormByNumericID(static_cast<unsigned int>(auiHandle));
            bretVal = pForm && !IsFormStillLoading(pForm);
        }
        else if (usType == 3)
        {
            bretVal = BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->IsLayerInUse(static_cast<unsigned int>(auiHandle));
        }
    }
    return bretVal;
}
}   // namespace ns_GameScript_HandlePolicy_IsHandleLoaded

// @f4 0x1412e2240  game/script/BGSGameScriptHandlePolicy.cpp:842
namespace ns_GameScript_HandlePolicy_IsHandleObjectAvailable {
extern unsigned char BSTSingletonSDMBase_pinstanceS_BSInputEnableManager[];
__int64 TESForm_GetFormByNumericID(int);
__int64 TESQuest_GetAlias_uint(__int64, int);
__int64 GameScript_GetInventoryObjectBase(__int64, __int64);
unsigned char BSInputEnableManager_IsLayerInUse(__int64, __int64);

unsigned char GameScript_HandlePolicy_IsHandleObjectAvailable(__int64 self, unsigned __int64 auiHandle)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1014;
    unsigned int v1023;
    __int64 v1024;
    unsigned char v1039;
    __int64 formByNumericID;
    unsigned char v1054;
    __int64 inventoryObjectBase;
    unsigned char v1070;
    unsigned int v1071;
    __int64 formByNumericID2;
    unsigned char v1085;
    __int64 v1086;
    unsigned char v1087;
    unsigned char t20;
    v1003 = (__int64)((__int64)(auiHandle));
    v1004 = (__int64)((unsigned __int64)(v1003) >> (unsigned char)48);
    if ((unsigned short)(v1004) == (unsigned short)0) {
        v1005 = (__int64)((__int64)(auiHandle));
        v1006 = (unsigned int)((int)65535);
        v1007 = (__int64)((unsigned __int64)(v1005) >> (unsigned char)32);
        v1008 = (unsigned int)((unsigned int)(auiHandle));
        if ((unsigned short)(v1007) != (unsigned short)(v1006)) {
            v1009 = (unsigned int)((unsigned int)0);
            v1014 = (__int64)TESForm_GetFormByNumericID((int)((int)(v1008)));
            if (v1014 != (__int64)0) {
                if ((unsigned char)*(unsigned char*)((char*)(v1014) + 26) == (unsigned char)80) {
                    v1023 = (unsigned int)((unsigned short)(v1007));
                    v1024 = (__int64)(v1014);
                    v1014 = (__int64)TESQuest_GetAlias_uint((__int64)(v1024), (int)((int)(v1023)));
                    v1009 = (__int64)(v1014);
                }
            }
            v1039 = (unsigned char)(v1009 != (__int64)0);
            return (unsigned char)(v1039);
        }
        formByNumericID = (__int64)TESForm_GetFormByNumericID((int)((int)(v1008)));
        v1054 = (unsigned char)(formByNumericID != (__int64)0);
        return (unsigned char)(v1054);
    }
    if ((unsigned short)(v1004) == (unsigned short)1) {
        inventoryObjectBase = (__int64)GameScript_GetInventoryObjectBase((__int64)((unsigned __int64)(auiHandle) >> (unsigned char)32), (__int64)(auiHandle));
        v1070 = (unsigned char)(inventoryObjectBase != (__int64)0);
        return (unsigned char)(v1070);
    }
    if ((unsigned short)(v1004) == (unsigned short)2) {
        v1071 = (unsigned int)((unsigned int)(auiHandle));
        formByNumericID2 = (__int64)TESForm_GetFormByNumericID((int)((int)(v1071)));
        v1085 = (unsigned char)(formByNumericID2 != (__int64)0);
        return (unsigned char)(v1085);
    }
    if ((unsigned short)(v1004) == (unsigned short)3) {
        v1086 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BSInputEnableManager));
        t20 = (unsigned char)BSInputEnableManager_IsLayerInUse((__int64)(v1086), (__int64)((__int64)(auiHandle)));
        return (unsigned char)(t20);
    }
    v1087 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1087);
}
}   // namespace ns_GameScript_HandlePolicy_IsHandleObjectAvailable

// @f4 0x1412e2310  game/script/BGSGameScriptHandlePolicy.cpp:868
namespace ns_GameScript_HandlePolicy_ShouldAttemptToCleanHandle {
// GameScript::HandlePolicy, virtual function slot 5.  src: RTTI (GameScript::HandlePolicy vftable)

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
bool TESDataHandler_IsFormIDCreated(void* a1, uint64_t a2);

struct GameScript {
    bool HandlePolicy(uint64_t a2);
};

bool GameScript::HandlePolicy(uint64_t aHandle) {
    uint16_t policy = static_cast<uint16_t>(aHandle >> 48);
    return policy == 1 || (policy == 0 && TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, aHandle));
}
}   // namespace ns_GameScript_HandlePolicy_ShouldAttemptToCleanHandle

// @f4 0x1412e2350  game/script/BGSGameScriptHandlePolicy.cpp:875
namespace ns_GameScript_HandlePolicy_EmptyHandle {
// Returns the constant.
uint64_t GameScript_HandlePolicy_EmptyHandle()
{
    return 0xffff00000000ULL;
}
}   // namespace ns_GameScript_HandlePolicy_EmptyHandle

// @f4 0x1412e2630  game/script/BGSGameScriptHandlePolicy.cpp:961
// src: PDB 1.10.155 (name); a short straight-line helper written out from its behaviour.
void GameScript_HandlePolicy_HasParent(char* self, void* ahChildHandle)
{
    reinterpret_cast<GameScript::HandlePolicy*>(self)->HandleIsType(0x40, reinterpret_cast<unsigned __int64>(ahChildHandle));
}

// @f4 0x1412e2730  game/script/BGSGameScriptHandlePolicy.cpp:1014
namespace ns_GameScript_HandlePolicy_GetHandleScriptsMovedFrom {
class HandlePolicy {
public:
    virtual void ReservedSlot0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual uint64_t EmptyHandle() = 0;
};
TESObjectREFR* GameScript_GetInventoryObjectRefr(uint64_t, uint32_t);

uint64_t GameScript_HandlePolicy_GetHandleScriptsMovedFrom(uint64_t self, uint64_t ahNewHandle)
{
    const uint64_t callResult1 = reinterpret_cast<HandlePolicy*>(self)->EmptyHandle();
    if (!(static_cast<uint32_t>((ahNewHandle >> 0x30)) != 1)) {
        TESObjectREFR* poriginalRef = GameScript_GetInventoryObjectRefr((ahNewHandle >> 0x20), static_cast<uint32_t>(ahNewHandle));
        if (!(poriginalRef == 0)) {
            const uint32_t value4 = poriginalRef->iFormID;
            return (static_cast<uint64_t>(value4) | 0xffff00000000ULL);
        }
        return callResult1;
    }
    return callResult1;
}
}   // namespace ns_GameScript_HandlePolicy_GetHandleScriptsMovedFrom

// @f4 0x1412e2e10  game/script/BGSGameScriptHandlePolicy.cpp:1132
namespace ns_GameScript_HandlePolicy_ReleaseHandle {
typedef unsigned __int64 Handle;
struct Overwrite {};
extern void BSSpinLock_Lock(BSSpinLock *, const char *);
extern void BSCRC32_GenerateCRC_uint64(unsigned *, Handle, unsigned);
extern __declspec(thread) unsigned etMemContextS;
template <class V> struct Record {
  Handle key;
  V value;
  Record *next;
};
template <class V> struct RegistryMap {
  typedef Record<V> Entry;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  unsigned hash(Handle key) const {
    unsigned code;
    BSCRC32_GenerateCRC_uint64(&code, key, 0);
    return code;
  }
  bool lookup(Handle key, V &value) const {
    unsigned code = hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (code & (capacity - 1));
      if (e && e->next)
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
typedef RegistryMap<unsigned> Counts;
typedef RegistryMap<bool> Flags;
extern bool BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy(Counts *, Counts::Entry *, unsigned, const Handle &,
                          const unsigned &, const Overwrite &);
extern bool BSTScatterTableKernel_SetAt_uint64_bool_NoOpPreviousValueFunctor(Flags *, Flags::Entry *, unsigned, const Handle &,
                          const bool &, const Overwrite &);
extern void BSTScatterTableBase_Rehash_uint64_uint(Counts *);
extern void BSTScatterTableBase_Rehash_uint64_bool(Flags *);
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() { etMemContextS = previous; }
};
struct ScopedLock {
  BSSpinLock *guard;
  explicit ScopedLock(BSSpinLock &l) : guard(&l) { BSSpinLock_Lock(guard, 0); }
  void release() {
    if (guard) {
      long n = guard->lockCount;
      long left = n - 1;
      if (!left) {
        guard->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long *)&guard->lockCount, left, n);
      } else
        _InterlockedDecrement((long *)&guard->lockCount);
    }
  }
};
template <class T> struct HandleMap {
  void *policy;
  T table;
};
namespace GameScript {
struct HandlePolicy {
  void *dispatch;
  BSSpinLock kPersistLock;
  HandleMap<Counts> kPersistRefCount;
  HandleMap<Flags> kQueuedPromotes;
  void ReleaseHandle(Handle key);
};
} // namespace GameScript
// src: RTTI and modding community, HandlePolicy virtual slot 14
void GameScript::HandlePolicy::ReleaseHandle(Handle auiHandle) {
  const Handle lookupKey = auiHandle;
  ScopedLock locker(this->kPersistLock);
  unsigned uirefCount;
  Counts &counts = kPersistRefCount.table;
  if (counts.lookup(lookupKey, uirefCount) && uirefCount) {
    MemoryContext context(18);
    if (uirefCount != 1 && uirefCount != ~0u) {
      --uirefCount;
      unsigned hash = counts.hash(lookupKey);
      Overwrite overwrite;
      while (
          !BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy(&counts, counts.entries, hash, auiHandle, uirefCount, overwrite))
        BSTScatterTableBase_Rehash_uint64_uint(&counts);
    } else {
      Flags &flags = kQueuedPromotes.table;
      bool marked;
      if (flags.lookup(lookupKey, marked) && marked) {
        unsigned code = flags.hash(lookupKey);
        if (flags.entries) {
          Flags::Entry *e = flags.entries + (code & (flags.capacity - 1));
          if (e->next) {
            Flags::Entry *previous = 0;
            do {
              if (e->key == lookupKey) {
                Flags::Entry *next = e->next;
                if (next == flags.sentinel) {
                  if (previous)
                    previous->next = flags.sentinel;
                  e->next = 0;
                } else {
                  e->next = 0;
                  memcpy_s(e, sizeof(*e), next, sizeof(*next));
                  next->next = 0;
                }
                ++flags.freeCount;

                break;
              }
              previous = e;
              e = e->next;
            } while (e != flags.sentinel);
          }
        }
      } else {
        bool value = false;
        unsigned hash = flags.hash(lookupKey);
        Overwrite overwrite;
        while (
            !BSTScatterTableKernel_SetAt_uint64_bool_NoOpPreviousValueFunctor(&flags, flags.entries, hash, auiHandle, value, overwrite))
          BSTScatterTableBase_Rehash_uint64_bool(&flags);
      }
      {
        unsigned code = counts.hash(lookupKey);
        if (counts.entries) {
          Counts::Entry *e = counts.entries + (code & (counts.capacity - 1));
          if (e->next) {
            Counts::Entry *previous = 0;
            do {
              if (e->key == lookupKey) {
                Counts::Entry *next = e->next;
                if (next == counts.sentinel) {
                  if (previous)
                    previous->next = counts.sentinel;
                  e->next = 0;
                } else {
                  e->next = 0;
                  memcpy_s(e, sizeof(*e), next, sizeof(*next));
                  next->next = 0;
                }
                ++counts.freeCount;

                break;
              }
              previous = e;
              e = e->next;
            } while (e != counts.sentinel);
          }
        }
      }
    }
    context.restore();
  }
  locker.release();
}
}   // namespace ns_GameScript_HandlePolicy_ReleaseHandle

// @f4 0x1412e31e0  game/script/BGSGameScriptHandlePolicy.cpp:1184
namespace ns_GameScript_HandlePolicy_ConvertHandleToString {
class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const char* apString) throw();
    const char* QString() const throw();
    uint32_t QLength() const throw();

    void* pData;
};

class TESForm {
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void V50(); virtual void V51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength();
    virtual const char* GetEditorName();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESQuest : public TESForm {
};

struct TopicParent : public TESForm {
    char unk20[0x20];
    TESQuest* pQuest;

    bool TestBoolFlag(uint32_t auiBit) const { return ((iFormFlags >> auiBit) & 1) != 0; }
    bool IsInitialized() const { return TestBoolFlag(3); }
    TESQuest* GetOwnerQuest() const { return pQuest; }
};
struct TopicInfo : public TESForm {
    TopicParent* pParent;
    TopicParent* GetParentTopic() const { return pParent; }
    TESQuest* GetQuest() const {
        TopicParent* pTopic = GetParentTopic();
        return (pTopic && pTopic->IsInitialized()) ? pTopic->GetOwnerQuest() : 0;
    }
};

struct Alias {
    void* pVtable;
    BSFixedString sName;
    TESForm* pQuest;
};


struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

template <class T, class R>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        T* pHeld = pPtr;
        if (pHeld && pHeld->DecRef() == 0) {
            MemoryManager::Instance().Deallocate(pHeld, false);
        }
    }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace GameScript {
class HandlePolicy;
}

class BSInputEnableManager {
public:
    bool GetLayer(uint32_t auiLayerID, BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arLayer) throw();

private:
    void GetLayerDebugName(uint32_t auiLayerID, BSFixedString& arName) const throw();

    friend class GameScript::HandlePolicy;
};

extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...) throw();


struct MemoryContextScope {
    uint32_t uiPrevious;

    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) {
        etMemContextS = auiContext;
    }
    ~MemoryContextScope() {
        etMemContextS = uiPrevious;
    }
};

template <uint32_t N>
inline void CopyName(char (&arDest)[N], const char* apSource) {
    strncpy_s(arDest, N, apSource, N - 1);
    arDest[N - 1] = 0;
}

namespace BSScript {
class IObjectHandlePolicy {
public:
    virtual void V00();
    virtual bool HandleIsType(uint32_t auiType, uint64_t auiHandle) const;
    virtual void GetHandleType(); virtual void IsHandleLoaded(); virtual void IsHandleObjectAvailable(); virtual void ShouldAttemptToCleanHandle();
    virtual uint64_t EmptyHandle() const;
    virtual void GetHandleForObject(); virtual void HasParent(); virtual void GetParentHandle(); virtual void GetHandleScriptsMovedFrom(); virtual void GetSaveRemappedHandle();
    virtual void* GetObjectForHandle(uint32_t auiType, uint64_t auiHandle) const;
    virtual void PersistHandle(); virtual void ReleaseHandle();
};
}

namespace GameScript {
class HandlePolicy : public BSScript::IObjectHandlePolicy {
public:
    virtual void ConvertHandleToString(uint64_t auiHandle, BSFixedString& arsString) const;
};
}

// src: PC_PDB_2019 0x1412e31e0
void GameScript::HandlePolicy::ConvertHandleToString(uint64_t auiHandle, BSFixedString& arsString) const {
    char sbuffer[0x104];
    TESForm* pQuest;
    if (auiHandle == EmptyHandle()) {
        strcpy_s(sbuffer, 0x104, "None");
    } else {
        char snameBuffer[0x50];
        uint16_t usType = (uint16_t)(auiHandle >> 48);
        if (usType == 0) {
            if (HandleIsType(0, auiHandle)) {
                TESForm* pform = (TESForm*)GetObjectForHandle(0, auiHandle);
                if (pform) {
                    if (pform->cFormType == 0x4f) {
                        pQuest = ((TopicInfo*)pform)->GetQuest();
                        if (pQuest) {
                            CopyName(snameBuffer, pQuest->GetEditorName());
                            FormatTextBuffer(sbuffer, 0x104, "topic info %08X on quest %s (%08X)", pform->iFormID, snameBuffer, pQuest->iFormID);
                        } else {
                            FormatTextBuffer(sbuffer, 0x104, "topic info %08X on <nullptr quest>", pform->iFormID);
                        }
                    } else {
                        CopyName(snameBuffer, pform->GetEditorName());
                        FormatTextBuffer(sbuffer, 0x104, "%s (%08X)", snameBuffer, pform->iFormID);
                    }
                    goto done;
                }
            } else if (HandleIsType(0xa0, auiHandle)) {
                Alias* pAlias = (Alias*)GetObjectForHandle(0xa0, auiHandle);
                if (pAlias) {
                    CopyName(snameBuffer, pAlias->sName.QString());
                    if (pAlias->pQuest) {
                        char squestNameBuffer[0x50];
                        CopyName(squestNameBuffer, pAlias->pQuest->GetEditorName());
                        FormatTextBuffer(sbuffer, 0x104, "alias %s on quest %s (%08X)", snameBuffer, squestNameBuffer, pAlias->pQuest->iFormID);
                    } else {
                        FormatTextBuffer(sbuffer, 0x104, "alias %s on <nullptr quest> (%08X)", snameBuffer, (uint32_t)auiHandle);
                    }
                    goto done;
                }
            }
            uint16_t usAlias = (uint16_t)(auiHandle >> 32);
            if (usAlias != 0xffff) {
                pQuest = TESForm::GetFormByNumericID((uint32_t)auiHandle);
                if (pQuest) {
                    const char* pName = pQuest->GetEditorName();
                    FormatTextBuffer(sbuffer, 0x104, "<nullptr alias> (%hu) on %squest %s (%08X)", usAlias, pQuest->cFormType == 0x50 ? "" : "NON-", pName, (uint32_t)auiHandle);
                } else {
                    FormatTextBuffer(sbuffer, 0x104, "<nullptr alias> (%hu) on <nullptr quest> (%08X)", usAlias, (uint32_t)auiHandle);
                }
            } else {
                FormatTextBuffer(sbuffer, 0x104, "<nullptr form> (%08X)", (uint32_t)auiHandle);
            }
        } else if (usType == 1) {
            uint16_t usItem = (uint16_t)(auiHandle >> 32);
            pQuest = TESForm::GetFormByNumericID((uint32_t)auiHandle);
            if (pQuest) {
                CopyName(snameBuffer, pQuest->GetEditorName());
                FormatTextBuffer(sbuffer, 0x104, "Item %hu in container %s (%08X)", usItem, snameBuffer, pQuest->iFormID);
            } else {
                FormatTextBuffer(sbuffer, 0x104, "Item %hu in <nullptr container> (%08X)", usItem, (uint32_t)auiHandle);
            }
        } else if (usType == 2) {
            uint16_t usEffect = (uint16_t)(auiHandle >> 32);
            pQuest = TESForm::GetFormByNumericID((uint32_t)auiHandle);
            if (pQuest) {
                CopyName(snameBuffer, pQuest->GetEditorName());
                FormatTextBuffer(sbuffer, 0x104, "Active effect %hu on %s (%08X)", usEffect, snameBuffer, pQuest->iFormID);
            } else {
                FormatTextBuffer(sbuffer, 0x104, "Active effect %hu on <nullptr actor> (%08X)", usEffect, (uint32_t)auiHandle);
            }
        } else if (usType == 3) {
            BSTSmartPointer<BSInputEnableLayer> penableLayer;
            if (BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->GetLayer((uint32_t)auiHandle, penableLayer) && penableLayer != 0) {
                BSFixedString sdebugName;
                BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->GetLayerDebugName(penableLayer->uiLayerID, sdebugName);
                if (sdebugName.QLength() == 0) {
                    FormatTextBuffer(sbuffer, 0x104, "Input enable layer <no name> (%08X)", (uint32_t)auiHandle);
                } else {
                    FormatTextBuffer(sbuffer, 0x104, "Input enable layer %s (%08X)", sdebugName.QString(), (uint32_t)auiHandle);
                }
            } else {
                FormatTextBuffer(sbuffer, 0x104, "Invalid input enable layer (%08X)", (uint32_t)auiHandle);
            }
        } else {
            FormatTextBuffer(sbuffer, 0x104, "Unknown handle (%016I64X)", auiHandle);
        }
    }
done:
    MemoryContextScope context(0x12);
    arsString = sbuffer;
}
}   // namespace ns_GameScript_HandlePolicy_ConvertHandleToString

// @f4 0x1412e3720  game/script/BGSGameScriptHandlePolicy.cpp:1324
extern "C" uint64_t GameScript_HandlePolicy_GetHandleForFormID(uint32_t auiFormID)
{
    uint64_t result = static_cast<uint64_t>(auiFormID);
    uint64_t mask = 0xffff00000000;

    return result | mask;
}

// @f4 0x1412e3740  game/script/BGSGameScriptHandlePolicy.cpp:1333
namespace ns_GameScript_HandlePolicy_GetHandleForAliasID {
// Reasoned: packs a 16-bit high part and a 32-bit low part into a 64-bit key.
uint64_t GameScript_HandlePolicy_GetHandleForAliasID(uint16_t ausAliasID, uint32_t auiQuestID)
{
    return ((uint64_t)ausAliasID << 32) | auiQuestID;
}
}   // namespace ns_GameScript_HandlePolicy_GetHandleForAliasID

// @f4 0x1412e3760  game/script/BGSGameScriptHandlePolicy.cpp:1343
extern "C" uint64_t GameScript_HandlePolicy_GetHandleForInventoryID(uint16_t ausUniqueID, uint32_t auiContainerFormID)
{
    uint64_t low = static_cast<uint64_t>(auiContainerFormID);
    uint64_t uishiftedUniqueID = static_cast<uint64_t>(ausUniqueID) << 32;

    uint64_t combined = uishiftedUniqueID | low;
    uint64_t mask = 0x1000000000000ULL;

    return combined | mask;
}

// @f4 0x1412e3780  game/script/BGSGameScriptHandlePolicy.cpp:1354
namespace ns_GameScript_HandlePolicy_GetHandleForActiveEffectID {
extern "C" uint64_t GameScript_HandlePolicy_GetHandleForActiveEffectID(uint16_t ausEffectID, uint32_t auiTargetFormID)
{
    uint64_t low = static_cast<uint64_t>(auiTargetFormID);
    uint64_t uishiftedEffectID = static_cast<uint64_t>(ausEffectID) << 32;

    uint64_t combined = low | uishiftedEffectID;
    uint64_t mask = 0x2000000000000ULL;

    return combined | mask;
}
}   // namespace ns_GameScript_HandlePolicy_GetHandleForActiveEffectID

// @f4 0x1412e37a0  game/script/BGSGameScriptHandlePolicy.cpp:1364
namespace ns_GameScript_HandlePolicy_GetHandleForInputEnableLayerID {
extern "C" uint64_t GameScript_HandlePolicy_GetHandleForInputEnableLayerID(uint32_t auiLayerID)
{
    uint64_t result = static_cast<uint64_t>(auiLayerID);
    uint64_t mask = 0x3000000000000;

    return result | mask;
}
}   // namespace ns_GameScript_HandlePolicy_GetHandleForInputEnableLayerID

// @f4 0x1412e4290  game/script/BGSGameScriptHandlePolicy.cpp:1578
namespace ns_GameScript_HandlePolicy_GetSaveRemappedFormID {
namespace BSCRC32 {
// src: PC_PDB_2019 0x141b107a0
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed) throw();
}

// src: reasoned layout for the scatter table used by ChangedFormIDs
struct BSTDefaultScatterTable;

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    bool GetAt(const Key& key, Value& value) const {
        const Entry* entry = Find(key);
        if (!entry) {
            return false;
        }
        value = entry->value;
        return true;
    }

private:
    const Entry* Find(const Key& key) const {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        const Entry* entry = entries ? &entries[(capacity - 1) & hash] : 0;
        if (!entry || !entry->next) {
            return 0;
        }
        do {
            if (entry->key == key) {
                break;
            }
            entry = entry->next;
            if (!entry) {
                break;
            }
            if (entry == sentinel) {
                entry = 0;
                break;
            }
        } while (entry);
        return entry;
    }

    void* allocatorContext;
    unsigned int growthState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    const Entry* sentinel;
    void* allocationContext;
    Entry* entries;
};

namespace BSScript {
// src: PC_PDB_2019, base of GameScript::HandlePolicy
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
};
}

namespace GameScript {
// src: PC_PDB_2019 0x1412e4290
class HandlePolicy : public BSScript::IObjectHandlePolicy {
public:
    unsigned int GetSaveRemappedFormID(unsigned int aSavedFormID) const;

private:
    mutable BSSpinLock kPersistLock;
    BSTHashMap<unsigned __int64, unsigned int> kPersistRefCount;
    BSTHashMap<unsigned __int64, bool> kQueuedPromotes;
    mutable BSSpinLock RemapLock;
    BSTHashMap<unsigned int, unsigned int> ChangedFormIDs;
};

// src: PC_PDB_2019 0x1412e4290
unsigned int HandlePolicy::GetSaveRemappedFormID(unsigned int aSavedFormID) const {
    BSAutoLock<BSSpinLock> autoLock(RemapLock);
    ChangedFormIDs.GetAt(aSavedFormID, aSavedFormID);
    return aSavedFormID;
}
}
}   // namespace ns_GameScript_HandlePolicy_GetSaveRemappedFormID

// @f4 0x1412e4360  game/script/BGSGameScriptHandlePolicy.cpp:1587
namespace ns_GameScript_HandlePolicy_DropSaveLoadRemapData {
// GameScript_HandlePolicy_DropSaveLoadRemapData: clears a lock-guarded hash table while a per-thread allocator context is switched to 0x12.
// Layout read from the code: spin lock at +0x70, hash table of 16-byte entries from +0x84.

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();
void BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(void* key, void* value) throw();

// Per-thread memory context id, swapped for the duration of the clear.
extern __declspec(thread) uint32_t etMemContextS;

struct HashEntry {
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HandlePolicy {
    uint8_t pad00[0x70];
    BSSpinLock RemapLock;
    uint8_t pad78[0x0C];
    uint32_t ChangedFormIDs_uiSize;
    uint32_t ChangedFormIDs_uiFree;
    uint32_t ChangedFormIDs_uiLastFree;
    uint8_t pad90[0x10];
    HashEntry* ChangedFormIDs_pTable;

    void GameScript_HandlePolicy_DropSaveLoadRemapData();
};

struct MemoryContextScope {
    uint32_t saved;
    explicit MemoryContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~MemoryContextScope() { etMemContextS = saved; }
};

struct SpinLockGuard {
    BSSpinLock* lock;
    explicit SpinLockGuard(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~SpinLockGuard()
    {
        // the last holder clears the owner before dropping the count
        if (lock) {
            lock->Unlock();
        }
    }
};

void HandlePolicy::GameScript_HandlePolicy_DropSaveLoadRemapData()
{
    MemoryContextScope context(0x12);
    SpinLockGuard guard(&RemapLock);
    HashEntry* entry = ChangedFormIDs_pTable;
    if (entry) {
        for (uint32_t left = ChangedFormIDs_uiSize; left; ) {
            --left;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
    } else {
        ChangedFormIDs_uiSize = 0;
    }
    ChangedFormIDs_uiFree = ChangedFormIDs_uiSize;
    ChangedFormIDs_uiLastFree = ChangedFormIDs_uiSize;
}
}   // namespace ns_GameScript_HandlePolicy_DropSaveLoadRemapData

// @f4 0x1412e4490  game/script/BGSGameScriptHandlePolicy.cpp:1604
// Returns the fixed value 0x2; what the value means is not known yet.
int GameScript_BaseHandleReaderWriter_GetHandleVersion()
{
    return 0x2;
}

// @f4 0x1412e44a0  game/script/BGSGameScriptHandlePolicy.cpp:1613
struct WriteBuffer
{
    uint64_t Capacity;
    uint64_t Buffer;
    uint16_t* pHead;
};

struct RecordStream
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int Write(uint32_t size, uint16_t* data);

    uint64_t unk08_;
    WriteBuffer* upStreamBuffer;
    uint8_t UseStreamBuffer;
};

struct RecordHandler
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual bool WriteFormID(RecordStream* stream, uint32_t code);
};

int BSStorage_PrepareStreamBuffer(RecordStream* stream, int size);
int BSStorage_Write_unsigned_int(RecordStream* stream, uint32_t code);

static __forceinline bool writeWord(RecordStream* stream, uint16_t word)
{
    if (stream->UseStreamBuffer != 0 && stream->upStreamBuffer != 0)
    {
        if (BSStorage_PrepareStreamBuffer(stream, 2) != BSStorageDefs::NONE)
            return false;
        WriteBuffer* buffer = stream->upStreamBuffer;
        uint16_t value = word;
        *buffer->pHead = value;
        ++buffer->pHead;
        return true;
    }
    if (stream->Write(2, &word) != 0)
        return false;
    return true;
}

bool GameScript_BaseHandleReaderWriter_WriteHandle(RecordHandler* handler, RecordStream* arkStorage, uint64_t akObjHandle)
{
    uint16_t kind = (uint16_t)(akObjHandle >> 48);
    uint16_t sub = 0;
    uint32_t uiprimaryID = 0;
    bool bprimaryIDIsForm = true;

    if (kind == 0)
    {
        sub = (uint16_t)(akObjHandle >> 32);
        uiprimaryID = (uint32_t)akObjHandle;
    }
    else if (kind == 1)
    {
        sub = (uint16_t)(akObjHandle >> 32);
        uiprimaryID = (uint32_t)akObjHandle;
    }
    else if (kind == 2)
    {
        sub = (uint16_t)(akObjHandle >> 32);
        uiprimaryID = (uint32_t)akObjHandle;
    }
    else if (kind == 3)
    {
        bprimaryIDIsForm = false;
        uiprimaryID = (uint32_t)akObjHandle;
    }

    bool bretVal = writeWord(arkStorage, kind) && writeWord(arkStorage, sub);

    if (bprimaryIDIsForm)
    {
        if (bretVal && handler->WriteFormID(arkStorage, uiprimaryID))
            return true;
        return false;
    }
    if (bretVal && BSStorage_Write_unsigned_int(arkStorage, uiprimaryID) == BSStorageDefs::NONE)
        return true;
    return false;
}

// @f4 0x1412e4600  game/script/BGSGameScriptHandlePolicy.cpp:1654
namespace ns_GameScript_BaseHandleReaderWriter_ReadHandle {
struct BaseHandleReaderWriter {
    void* vtable;
    void* TheHandlePolicy;
};

extern "C" bool GameScript_BaseHandleReaderWriter_ReadHandle(BaseHandleReaderWriter* self, void* aStorage, void** arObjHandle)
{
    void* rcx = self->TheHandlePolicy;
    void* emptyHandle = reinterpret_cast<void*>(reinterpret_cast<BSScript::IObjectHandlePolicy*>(rcx)->EmptyHandle());
    void* saveHandle = emptyHandle;
    bool retVal = reinterpret_cast<GameScript::BaseHandleReaderWriter*>(self)->ReadHandleNoRemap(*reinterpret_cast<const BSStorage*>(aStorage), *reinterpret_cast<unsigned __int64*>(&saveHandle));
    void* rcx2 = self->TheHandlePolicy;
    void* rax = reinterpret_cast<void*>(reinterpret_cast<BSScript::IObjectHandlePolicy*>(rcx2)->GetSaveRemappedHandle(reinterpret_cast<unsigned __int64>(saveHandle)));
    *arObjHandle = rax;
    if (rax == emptyHandle) {
        *arObjHandle = saveHandle;
    }
    return retVal;
}
}   // namespace ns_GameScript_BaseHandleReaderWriter_ReadHandle

// @f4 0x1412e4690  game/script/BGSGameScriptHandlePolicy.cpp:1673
namespace ns_GameScript_BaseHandleReaderWriter_ReadHandleNoRemap {

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t aOffset, int aSeekMode) const;
    virtual int Read(uint64_t aNumBytes, void* apBytes) const;

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

template <class T>
inline bool ReadValue(const BSStorage& aStorage, T& arValue)
{
    __declspec(align(8)) T value;
    int iError = aStorage.Read(sizeof(T), &value);
    if (iError == 0)
        arValue = value;
    return iError == 0;
}

namespace BSScript {
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int aType, uint64_t aHandle) const;
    virtual bool GetHandleType(uint64_t aHandle, unsigned int& arType) const;
    virtual bool IsHandleLoaded(uint64_t aHandle) const;
    virtual bool IsHandleObjectAvailable(uint64_t aHandle) const;
    virtual bool ShouldAttemptToCleanHandle(uint64_t aHandle) const;
    virtual uint64_t EmptyHandle() const;
};

class IHandleReaderWriter {
public:
    virtual ~IHandleReaderWriter();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual bool ReadHandleNoRemap(const BSStorage& aStorage, uint64_t& arObjHandle) const = 0;
    virtual void unk28();
    virtual bool ReadFormID(const BSStorage& aStorage, uint32_t& arFormID) const = 0;
};
}

namespace GameScript {
class BaseHandleReaderWriter : public BSScript::IHandleReaderWriter {
public:
    virtual bool ReadHandleNoRemap(const BSStorage& aStorage, uint64_t& arObjHandle) const;

    const BSScript::IObjectHandlePolicy& TheHandlePolicy;
};
}

// src: PC_PDB_2019 0x1412e4690
bool GameScript::BaseHandleReaderWriter::ReadHandleNoRemap(const BSStorage& aStorage, uint64_t& arObjHandle) const
{
    uint16_t handleType = 0;
    uint16_t secondaryID = 0;
    uint32_t primaryID = 0;
    bool retVal = ReadValue(aStorage, handleType);
    const bool primaryIDIsForm = handleType != 3;
    retVal = retVal && ReadValue(aStorage, secondaryID);
    if (primaryIDIsForm)
        retVal = retVal && ReadFormID(aStorage, primaryID);
    else
        retVal = retVal && ReadValue(aStorage, primaryID);
    if (retVal) {
        if (handleType == 1)
            arObjHandle = primaryID | ((uint64_t)secondaryID << 32) | 0x1000000000000ULL;
        else if (handleType == 2)
            arObjHandle = primaryID | ((uint64_t)secondaryID << 32) | 0x2000000000000ULL;
        else if (handleType == 0)
            arObjHandle = primaryID | ((uint64_t)secondaryID << 32);
        else if (handleType == 3)
            arObjHandle = primaryID | 0x3000000000000ULL;
    } else {
        arObjHandle = TheHandlePolicy.EmptyHandle();
    }
    return retVal;
}
}   // namespace ns_GameScript_BaseHandleReaderWriter_ReadHandleNoRemap

// @f4 0x1412e4830  game/script/BGSGameScriptHandlePolicy.cpp:1724
namespace ns_GameScript_DataFileHandleReaderWriter_ctor {
extern char GameScript_DataFileHandleReaderWriter_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* GameScript_DataFileHandleReaderWriter_ctor(char* self, char* arDestFile, char* aHandlePolicy)
{
    *reinterpret_cast<char**>((self + 0x8)) = aHandlePolicy;
    *reinterpret_cast<char**>((self + 0x10)) = arDestFile;
    *reinterpret_cast<char**>(self) = GameScript_DataFileHandleReaderWriter_vftable;
    return self;
}
}   // namespace ns_GameScript_DataFileHandleReaderWriter_ctor

// @f4 0x1412e4850  game/script/BGSGameScriptHandlePolicy.cpp:1733
namespace ns_GameScript_DataFileHandleReaderWriter_WriteFormID {


namespace BSStorageDefs
{
    enum ErrorCode { kSuccess = 0 };
    enum SeekMode { kBegin, kCurrent, kEnd };

    class StreamBuffer
    {
    public:
        template <class T>
        void Write(const T& value)
        {
            memcpy(current, &value, sizeof(T));
            current += sizeof(T);
        }

    private:
        size_t capacity;
        MemoryManager::AutoScrapBuffer buffer;
        unsigned char* current;
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const = 0;
    virtual BSStorageDefs::ErrorCode Read(size_t size, unsigned char* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Write(T value)
    {
        BSStorageDefs::ErrorCode result;
        if (UseStreamBuffer && upStreamBuffer) {
            result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess)
                upStreamBuffer->Write(value);
        } else {
            result = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&value));
        }
        return result;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t size);
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSScript
{
    struct IObjectHandlePolicy;
    struct IHandleReaderWriter
    {
        virtual ~IHandleReaderWriter();
        virtual unsigned short GetSaveVersion() const = 0;
        virtual bool WriteHandle(BSStorage&, uint64_t) const = 0;
        virtual bool ReadHandle(const BSStorage&, uint64_t&) const = 0;
        virtual bool ReadHandleNoRemap(const BSStorage&, uint64_t&) const = 0;
    };
}

class TESFile;
namespace GameScript
{
    class BaseHandleReaderWriter : public BSScript::IHandleReaderWriter
    {
    protected:
        virtual bool WriteFormID(BSStorage&, unsigned int) const = 0;
        virtual bool ReadFormID(const BSStorage&, unsigned int&) const = 0;
        BSScript::IObjectHandlePolicy* handlePolicy;
    };

    class DataFileHandleReaderWriter : public BaseHandleReaderWriter
    {
    protected:
        virtual bool WriteFormID(BSStorage& storage, unsigned int formID) const;
        TESFile* file;
    };

    // src: PC_PDB_2019 0x1412e4850
    bool DataFileHandleReaderWriter::WriteFormID(BSStorage& arkStorage, unsigned int auiFormID) const
    {
        return arkStorage.Write(auiFormID) == ::BSStorageDefs::NONE;
    }
}
}   // namespace ns_GameScript_DataFileHandleReaderWriter_WriteFormID

// @f4 0x1412e48d0  game/script/BGSGameScriptHandlePolicy.cpp:1743
namespace ns_GameScript_DataFileHandleReaderWriter_ReadFormID {
// GameScript::DataFileHandleReaderWriter::ReadFormID  // src: PDB 1.10.155

struct TESFile;  // src: PDB 1.10.155

void TESForm_AddCompileIndex(unsigned int* auiID, TESFile* aFile);  // TESForm::AddCompileIndex  // src: PDB 1.10.155

namespace BSStorageDefs {
enum ErrorCode : int  // src: PDB 1.10.155
{
    NONE = 0,
    NOTSUPPORTED = 2,
};
}

struct BSStorage;  // src: PDB 1.10.155

struct BSStorageVtbl  // src: PDB 1.10.155
{
    void* reserved0[4];
    BSStorageDefs::ErrorCode (*Read)(BSStorage* aThis, unsigned __int64 aSize, unsigned __int8* aBuffer);
    void* reserved1[8];
};

struct BSStorage  // src: PDB 1.10.155
{
    BSStorageVtbl* vft;
};

namespace GameScript {
struct BaseHandleReaderWriter  // src: PDB 1.10.155
{
    void* vft;
    const void* TheHandlePolicy;
};

struct DataFileHandleReaderWriter : BaseHandleReaderWriter  // src: PDB 1.10.155
{
    TESFile* rkDestFile;

    bool ReadFormID(BSStorage* arkStorage, unsigned int* aruiFormID);
};
}  // namespace GameScript

bool GameScript::DataFileHandleReaderWriter::ReadFormID(BSStorage* arkStorage, unsigned int* aruiFormID)
{
    unsigned int formID;
    BSStorageDefs::ErrorCode status = arkStorage->vft->Read(arkStorage, 4, (unsigned __int8*)&formID);
    if (status == BSStorageDefs::NONE)
        *aruiFormID = formID;
    bool bretVal = (status == BSStorageDefs::NONE);
    if (bretVal)
        TESForm_AddCompileIndex(aruiFormID, rkDestFile);
    else
        *aruiFormID = 0;
    return bretVal;
}
}   // namespace ns_GameScript_DataFileHandleReaderWriter_ReadFormID

// @f4 0x1412e4950  game/script/BGSGameScriptHandlePolicy.cpp:1757
namespace ns_GameScript_SaveFileHandleReaderWriter_ctor {
struct SaveFileHandleReaderWriter {
    void* m_vt;
    void* TheHandlePolicy;
};

extern "C" char GameScript_SaveFileHandleReaderWriter_vftable;
SaveFileHandleReaderWriter* GameScript_SaveFileHandleReaderWriter_ctor(SaveFileHandleReaderWriter* self, void* aHandlePolicy) { self->TheHandlePolicy = aHandlePolicy; self->m_vt = &GameScript_SaveFileHandleReaderWriter_vftable; return self; }
}   // namespace ns_GameScript_SaveFileHandleReaderWriter_ctor

// @f4 0x1412e4970  game/script/BGSGameScriptHandlePolicy.cpp:1766
namespace ns_GameScript_SaveFileHandleReaderWriter_WriteFormID {
void GameScript_WriteFormIDToSave(void* handle, unsigned int value);

// Forwards the handle and value to the shared writer helper.
struct SaveFileHandleReaderWriter
{
    virtual void WriteFormID(void* handle, unsigned int value);
};

void SaveFileHandleReaderWriter::WriteFormID(void* arkStorage, unsigned int auiFormID)
{
    GameScript_WriteFormIDToSave(arkStorage, auiFormID);
}
}   // namespace ns_GameScript_SaveFileHandleReaderWriter_WriteFormID

// @f4 0x1412e4990  game/script/BGSGameScriptHandlePolicy.cpp:1775
namespace ns_GameScript_SaveFileHandleReaderWriter_ReadFormID {
void GameScript_ReadFormIDFromSaveNoRemap(void*, void*, void*);

void GameScript_SaveFileHandleReaderWriter_ReadFormID(void* apArg1, void* arkStorage, void* aruiFormID)
{
    GameScript_ReadFormIDFromSaveNoRemap(arkStorage, aruiFormID, aruiFormID);
}
}   // namespace ns_GameScript_SaveFileHandleReaderWriter_ReadFormID

// @f4 0x1412e49b0  game/script/BGSGameScriptHandlePolicy.cpp:88
namespace ns_GameScript_GetType {
// src: REASONED extracts the most significant 16 bits of a 64-bit value.
uint16_t ReadHighWordOfQword(uint64_t ahHandle) {
    return static_cast<uint16_t>(ahHandle >> 48);
}
}   // namespace ns_GameScript_GetType

// @f4 0x1412e49c0  game/script/BGSGameScriptHandlePolicy.cpp:97
// src: reasoned - checks whether the upper sixteen bits are zero.
bool HasZeroUpperWord(unsigned __int64 ahHandle)
{
    return static_cast<unsigned int>(ahHandle >> 48) == 0;
}

// @f4 0x1412e49d0  game/script/BGSGameScriptHandlePolicy.cpp:105
// A 64-bit value whose top 16 bits carry a kind tag: whether the tag is 1.
bool GameScript_HandleIsInventoryID(unsigned __int64 ahHandle)
{
	return (unsigned int)(ahHandle >> 48) == 1;
}

// @f4 0x1412e49f0  game/script/BGSGameScriptHandlePolicy.cpp:113
// A 64-bit value whose top 16 bits carry a kind tag: whether the tag is 2.
bool GameScript_HandleIsActiveEffectID(unsigned __int64 ahHandle)
{
	return (unsigned int)(ahHandle >> 48) == 2;
}

// @f4 0x1412e4a10  game/script/BGSGameScriptHandlePolicy.cpp:121
namespace ns_GameScript_HandleIsInputEnableLayerID {
// A 64-bit value whose top 16 bits carry a kind tag: whether the tag is 3.
bool GameScript_HandleIsInputEnableLayerID(unsigned __int64 ahHandle)
{
	return (unsigned int)(ahHandle >> 48) == 3;
}
}   // namespace ns_GameScript_HandleIsInputEnableLayerID

// @f4 0x1412e4a30  game/script/BGSGameScriptHandlePolicy.cpp:129
namespace ns_GameScript_GetAliasID {
// Reasoned: bits 32-47 of a 64-bit handle whose top 16 bits are clear, else 0xFFFF.
uint16_t GameScript_GetAliasID(uint64_t ahHandle)
{
    uint16_t result = 0xFFFF;
    if ((uint32_t)(ahHandle >> 48) == 0)
        result = (uint16_t)(ahHandle >> 32);
    return result;
}
}   // namespace ns_GameScript_GetAliasID

// @f4 0x1412e4a60  game/script/BGSGameScriptHandlePolicy.cpp:143
// Reasoned: the low 32 bits of a 64-bit handle when its top 16 bits are clear, else 0.
uint32_t GameScript_GetFormID(uint64_t ahHandle)
{
    return (uint32_t)(ahHandle >> 48) == 0 ? (uint32_t)ahHandle : 0;
}

// @f4 0x1412e4a80  game/script/BGSGameScriptHandlePolicy.cpp:154
namespace ns_GameScript_GetUniqueInventoryID {
// Reasoned: bits 32-47 of a 64-bit handle whose top 16 bits are 1, else 0.
uint16_t GameScript_GetUniqueInventoryID(uint64_t ahHandle)
{
    uint16_t result = 0;
    if ((uint32_t)(ahHandle >> 48) == 1)
        result = (uint16_t)(ahHandle >> 32);
    return result;
}
}   // namespace ns_GameScript_GetUniqueInventoryID

// @f4 0x1412e4aa0  game/script/BGSGameScriptHandlePolicy.cpp:168
// Reasoned: the low 32 bits of a 64-bit handle whose top 16 bits are 1, else 0.
uint32_t GameScript_GetContainerID(uint64_t ahHandle)
{
    return (uint32_t)(ahHandle >> 48) == 1 ? (uint32_t)ahHandle : 0;
}

// @f4 0x1412e4ac0  game/script/BGSGameScriptHandlePolicy.cpp:179
namespace ns_GameScript_GetActiveEffectID {
// Reasoned: bits 32-47 of a 64-bit handle whose top 16 bits are 2, else 0.
uint16_t GameScript_GetActiveEffectID(uint64_t ahHandle)
{
    uint16_t result = 0;
    if ((uint32_t)(ahHandle >> 48) == 2)
        result = (uint16_t)(ahHandle >> 32);
    return result;
}
}   // namespace ns_GameScript_GetActiveEffectID

// @f4 0x1412e4ae0  game/script/BGSGameScriptHandlePolicy.cpp:193
// Reasoned: the low 32 bits of a 64-bit handle whose top 16 bits are 2, else 0.
uint32_t GameScript_GetEffectTargetID(uint64_t ahHandle)
{
    return (uint32_t)(ahHandle >> 48) == 2 ? (uint32_t)ahHandle : 0;
}

// @f4 0x1412e4b00  game/script/BGSGameScriptHandlePolicy.cpp:204
namespace ns_GameScript_GetInputEnableLayerID {
uint32_t GameScript_GetInputEnableLayerID(uint64_t ahHandle)
{
    uint32_t tag = (uint32_t)(ahHandle >> 48);
    return tag == 3 ? (uint32_t)ahHandle : 0xFFFFFFFF;
}
}   // namespace ns_GameScript_GetInputEnableLayerID

// @f4 0x1412e4b20  game/script/BGSGameScriptHandlePolicy.cpp:216
namespace ns_GameScript_GetAlias {
struct Result0;

struct Result0
{
	char pad00[0x1a];
	unsigned char cFormType;
};

Result0* TESForm_GetFormByNumericID(unsigned int);
#ifdef __clang__
// HandleIsType consumes the complete alias pointer returned by TESQuest.
struct BGSBaseAlias;
BGSBaseAlias* TESQuest_GetAlias_uint(Result0*, unsigned int)
    __asm__("?TESQuest_GetAlias_uint@ns_GameScript_GetAlias@@YAIPEAUResult0@1@I@Z");
BGSBaseAlias* GameScript_GetAlias(unsigned short, unsigned int)
    __asm__("?GameScript_GetAlias@ns_GameScript_GetAlias@@YAIGI@Z");
BGSBaseAlias* GameScript_GetAlias(unsigned short ausAliasID, unsigned int auiFormID)
#else
unsigned int TESQuest_GetAlias_uint(Result0*, unsigned int);

unsigned int GameScript_GetAlias(unsigned short ausAliasID, unsigned int auiFormID)
#endif
{
	Result0* pform = TESForm_GetFormByNumericID((unsigned int)auiFormID);
	Result0* v0 = pform;
	if (v0)
	{
	if (v0->cFormType == 0x50)
	{
	if ((unsigned short)((unsigned short)ausAliasID) != 0xffff)
	{
	return TESQuest_GetAlias_uint(v0, (unsigned short)((unsigned short)ausAliasID));

	}
	}
	}
	return 0;
}
}   // namespace ns_GameScript_GetAlias

// @f4 0x1412e4b70  game/script/BGSGameScriptHandlePolicy.cpp:253
namespace ns_GameScript_FindBaseObjVisitor_operator_call_BGSInventoryItem {
// The object holding the two pointers.  src: reasoned name
struct Object {
    void* pFoundObj;   // +0x00
    void* pCurrentObj;   // +0x08
};

// The source argument whose first pointer is stored.  src: reasoned name
struct BGSInventoryItem {
    void* pObject;   // +0x00
};

extern "C" void BGSInventoryItem_ForEachExtraList_GameScript_FindBaseObjVisitor(BGSInventoryItem* arg, Object* self);

// Stores the argument's pointer and reports whether the object's own is clear.
// src: reasoned name
bool GameScript_FindBaseObjVisitor_operator_call_BGSInventoryItem(Object* self, BGSInventoryItem* arItem)
{
    self->pCurrentObj = arItem->pObject;
    BGSInventoryItem_ForEachExtraList_GameScript_FindBaseObjVisitor(arItem, self);
    return self->pFoundObj == NULL;
}
}   // namespace ns_GameScript_FindBaseObjVisitor_operator_call_BGSInventoryItem

// @f4 0x1412e4bb0  game/script/BGSGameScriptHandlePolicy.cpp:263
namespace ns_GameScript_FindBaseObjVisitor_operator_call_ExtraDataList {
extern "C" void ExtraDataList_GetUniqueID(void* self, uint16_t* out16, uint32_t* out32);

struct Cls {
    void* pFoundObj;
    void* pCurrentObj;
    uint16_t usTargetInventoryID;
    uint8_t unk12[6];
};

extern "C" uint32_t GameScript_FindBaseObjVisitor_operator_call_ExtraDataList(Cls* self, void* arExtra)
{
    uint16_t local30 = 0;
    uint32_t uicontainerID = 0;
    uint32_t edi = 0;
    ExtraDataList_GetUniqueID(arExtra, &local30, &uicontainerID);
    if (local30 == self->usTargetInventoryID) {
        self->pFoundObj = self->pCurrentObj;
    }
    uint8_t dil = (self->pFoundObj == nullptr) ? 1 : 0;
    return dil;
}
}   // namespace ns_GameScript_FindBaseObjVisitor_operator_call_ExtraDataList

// @f4 0x1412e4c10  game/script/BGSGameScriptHandlePolicy.cpp:279
namespace ns_GameScript_GetInventoryObjectBase {
struct ResultPair {
    void* pFoundObj;
    void* pCurrentObj;
    uint16_t usTargetInventoryID;
};

struct ResultArg {
    void* ritem;
    ResultPair* arFunctor;
};

void* TESForm_GetFormByNumericID(uint32_t formId);
void* TESObjectREFR_HasContainer(void* object);
void* BGSInventoryItem_GetScratchItem();
void BSTArray_ForEach_FindBaseObjVisitor(void* object, ResultPair* result);
void TESContainer_ForEachContainerObject_lambda_2cbcd039(void* object, ResultArg* arg);
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

void* GameScript_GetInventoryObjectBase(uint16_t ausInventoryID, uint32_t auiContainerID)
{
    void* ret = 0;
    void* pform = TESForm_GetFormByNumericID(auiContainerID);
    if (pform != 0) {
        TESObjectREFR* prefr = reinterpret_cast<TESObjectREFR*>(((TESForm *)pform)->IsReference());
        if (prefr != 0) {
            ResultPair kvisitor;
            kvisitor.pFoundObj = ret;
            kvisitor.pCurrentObj = ret;
            kvisitor.usTargetInventoryID = ausInventoryID;

            void* fieldF8 = prefr->pInventoryList;
            if (fieldF8 != 0) {
                BSSpinLock* lock = (BSSpinLock*)((char*)fieldF8 + 0x78);
                BSReadWriteLock_LockForRead(lock);
                BSTArray_ForEach_FindBaseObjVisitor((char*)fieldF8 + 0x58, &kvisitor);
                if (lock != 0) {
                    BSReadWriteLock_UnlockRead(lock);
                }
            } else {
                void* allocator = TESObjectREFR_HasContainer(prefr);
                if (allocator != 0) {
                    ResultArg arg;
                    arg.ritem = BGSInventoryItem_GetScratchItem();
                    arg.arFunctor = &kvisitor;
                    TESContainer_ForEachContainerObject_lambda_2cbcd039(allocator, &arg);
                }
            }

            ret = kvisitor.pFoundObj;
        }
    }

    return ret;
}
}   // namespace ns_GameScript_GetInventoryObjectBase

// @f4 0x1412e4f40  game/script/BGSGameScriptHandlePolicy.cpp:481
namespace ns_GameScript_FindInputLayerByID {
struct TargetStruct
{
    uint32_t unk00;
};

extern "C" bool GameScript_FindInputLayerByID(TargetStruct* apCurLayer, uint32_t auiLayerID)
{
    TargetStruct* target = *(TargetStruct**)apCurLayer;
    if (target != nullptr)
    {
        if (target->unk00 == auiLayerID)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_GameScript_FindInputLayerByID

// @f4 0x1412e52f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptHandlePolicy_lambda_335b3efe_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptHandlePolicy_lambda_335b3efe_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptHandlePolicy_lambda_335b3efe_operator_call

// @f4 0x1412e5370  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptHandlePolicy_lambda_6c02b690_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptHandlePolicy_lambda_6c02b690_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptHandlePolicy_lambda_6c02b690_operator_call

// @f4 0x1412e53f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptHandlePolicy_lambda_aa27b36b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptHandlePolicy_lambda_aa27b36b_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptHandlePolicy_lambda_aa27b36b_operator_call

// @f4 0x1412e5480  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptHandlePolicy_lambda_e292e621_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptHandlePolicy_lambda_e292e621_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptHandlePolicy_lambda_e292e621_operator_call

// @f4 0x1412e54a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptHandlePolicy_lambda_e292e621_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSGameScriptHandlePolicy_lambda_e292e621_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptHandlePolicy_lambda_e292e621_helper_func_cdecl

// @f4 0x1412e54f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptHandlePolicy_lambda_f509fee2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptHandlePolicy_lambda_f509fee2_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptHandlePolicy_lambda_f509fee2_operator_call

// @f4 0x1412e5540  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptHandlePolicy_lambda_f509fee2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptHandlePolicy_lambda_f509fee2_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptHandlePolicy_lambda_f509fee2_helper_func_cdecl

// @f4 0x1412e55a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptHandlePolicy_lambda_8622111f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptHandlePolicy_lambda_8622111f_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptHandlePolicy_lambda_8622111f_operator_call

// @f4 0x1412e55f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptHandlePolicy_lambda_8622111f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptHandlePolicy_lambda_8622111f_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptHandlePolicy_lambda_8622111f_helper_func_cdecl

// @f4 0x1412e5670  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_BGSGameScriptHandlePolicy_lambda_2cbcd039_operator_call {
struct FindBaseObjVisitor { TESForm* pFoundObj; TESForm* pCurrentObj; };   // the members used here
struct lambda_2cbcd039 { layout::BGSInventoryItem* ritem; FindBaseObjVisitor* arFunctor; };   // the members used here

typedef uint64_t code_t(...);

uint8_t BGSInventoryItem_ForEachExtraList_GameScript_FindBaseObjVisitor(int64_t, FindBaseObjVisitor* a2);

unsigned int BGSGameScriptHandlePolicy_lambda_2cbcd039_operator_call(lambda_2cbcd039* self, layout::ContainerObject* apContObj)
{
    unsigned int minValue = 1;
    layout::BGSInventoryItem* destPtr;
    unsigned int handleValue;
    layout::BGSInventoryItem_Stack* targetObject;
    layout::BGSInventoryItem* sourcePtr;
    FindBaseObjVisitor* targetPtr;

    if (apContObj != 0) {
        destPtr = self->ritem;
        handleValue = (unsigned int)apContObj->i_count;
        destPtr->pObject = apContObj->pObj;
        targetObject = destPtr->spStackData.pPtr;
        if (targetObject != 0) {
            if (handleValue < minValue) {
                handleValue = minValue;
            }
            targetObject->uiCount = handleValue;
        }
        sourcePtr = self->ritem;
        targetPtr = self->arFunctor;
        targetPtr->pCurrentObj = reinterpret_cast<TESForm*>(sourcePtr->pObject);
        BGSInventoryItem_ForEachExtraList_GameScript_FindBaseObjVisitor((int64_t)sourcePtr, targetPtr);
        minValue = (targetPtr->pFoundObj == 0);
    }
    return minValue;
}
}   // namespace ns_BGSGameScriptHandlePolicy_lambda_2cbcd039_operator_call

// @f4 0x1412e5700  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_BGSGameScriptHandlePolicy_lambda_3c69f32d_operator_call {
struct BGSInventoryItem_Stack {
    uint8_t header[0x20];
    uint32_t uiCount;
};

struct BGSInventoryItem {
    void* pObject;
    BGSInventoryItem_Stack* spStackData;

    void Set(void* newNode, uint32_t count) {
        pObject = newNode;
        if (spStackData)
            spStackData->uiCount = count < 1 ? 1 : count;
    }
};

struct VisitState {
    void* pFoundRef;
    int eResult;
};

struct ContainerObject {
    uint32_t i_count;
    void* pObj;
};

void BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor(BGSInventoryItem* cursor, VisitState* state);

// Visits one entry: points the cursor at it and runs the visitor.
struct VisitEntryClosure {
    BGSInventoryItem* ritem;
    VisitState* arFunctor;

    int BGSGameScriptHandlePolicy_lambda_3c69f32d_operator_call(ContainerObject* entry) const;
};

int VisitEntryClosure::BGSGameScriptHandlePolicy_lambda_3c69f32d_operator_call(ContainerObject* apContObj) const {
    int eresult = 1;
    if (apContObj) {
        ritem->Set(apContObj->pObj, apContObj->i_count);
        VisitState* visit = arFunctor;
        BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor(ritem, visit);
        eresult = visit->eResult;
    }
    return eresult;
}
}   // namespace ns_BGSGameScriptHandlePolicy_lambda_3c69f32d_operator_call

// @f4 0x1412e57a0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_uint64_AlwaysMatchFunctor {
// Bucket of a scatter table keyed by an 8-byte value.
struct BSTScatterTableEntry_unsigned___int64_unsigned_int {
    uint64_t Key;
    uint64_t value;
    BSTScatterTableEntry_unsigned___int64_unsigned_int* pNext;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    BSTScatterTableEntry_unsigned___int64_unsigned_int* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, BSTScatterTableEntry_unsigned___int64_unsigned_int* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry_unsigned___int64_unsigned_int* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry_unsigned___int64_unsigned_int* pprev = 0;
            do {
                if (pentry->Key == *arKey) {
                    BSTScatterTableEntry_unsigned___int64_unsigned_int* pfree = pentry->pNext;
                    removed = true;
                    if (pfree == table->sentinel) {
                        if (pprev) {
                            pprev->pNext = table->sentinel;
                        }
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry_unsigned___int64_unsigned_int), pfree, sizeof(BSTScatterTableEntry_unsigned___int64_unsigned_int));
                        pfree->pNext = 0;
                    }
                    ++table->freeCount;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_uint64_AlwaysMatchFunctor

// @f4 0x1412e5870  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_uint64_bool {
// Bucket of a scatter table keyed by an 8-byte value.
struct BSTScatterTableEntry_unsigned___int64_bool {
    uint64_t Key;
    uint64_t value;
    BSTScatterTableEntry_unsigned___int64_bool* pNext;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    BSTScatterTableEntry_unsigned___int64_bool* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, BSTScatterTableEntry_unsigned___int64_bool* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry_unsigned___int64_bool* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry_unsigned___int64_bool* pprev = 0;
            do {
                if (pentry->Key == *arKey) {
                    BSTScatterTableEntry_unsigned___int64_bool* pfree = pentry->pNext;
                    removed = true;
                    if (pfree == table->sentinel) {
                        if (pprev) {
                            pprev->pNext = table->sentinel;
                        }
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry_unsigned___int64_bool), pfree, sizeof(BSTScatterTableEntry_unsigned___int64_bool));
                        pfree->pNext = 0;
                    }
                    ++table->freeCount;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_uint64_bool

// @f4 0x1412e5940  bscore/BSTScatterTable.h:1200
extern "C" {
void __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
bool __fastcall GameScript_PersistObject(uint64_t key);
bool __fastcall GameScript_ReleaseObject(uint64_t key);
}

struct IterEntry {
    uint64_t key;
    uint8_t flag;
    uint8_t pad09[7];
    IterEntry* next;
};

struct IterScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;

    // Iterates scatter-table entries and removes entries whose predicate returns true.
    // src: PC_PDB_2019 0x1412e5940
    void PurgeMatchingEntries();
};

void IterScatterTable::PurgeMatchingEntries() {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        bool bshouldDelete = cur->flag ? GameScript_PersistObject(cur->key) : GameScript_ReleaseObject(cur->key);
        if (bshouldDelete) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC_uint64(&h, cur->key, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->flag = next->flag;
                    cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}

// @f4 0x1412e5ad0  bscore/bstarrayalg.h:197
namespace ns_Find_BSInputEnableLayer {
struct BSTArray {
    void* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk0c;
    uint32_t iSize;
};

extern "C" uint32_t Find_BSInputEnableLayer(BSTArray* arArray, uint32_t* arValue, uint32_t aiStartIndex, bool (*arFunctor)(void*, uint32_t))
{
    uint32_t isize = arArray->iSize;
    uint32_t iretIndex = 0xFFFFFFFF;
    uint32_t i = aiStartIndex;
    if (i < isize) {
        do {
            if (iretIndex != 0xFFFFFFFF) {
                break;
            }
            void* base = arArray->pBuffer;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            uint32_t off = i;
            void* elem = static_cast<uint8_t*>(base) + static_cast<uint64_t>(off) * 8;
            if (arFunctor(elem, *arValue)) {
                iretIndex = i;
            }
            ++i;
        } while (i < isize);
    }
    return iretIndex;
}
}   // namespace ns_Find_BSInputEnableLayer

// @f4 0x1412e5bf0  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_GameScript_FindActiveEffectFunctor {
class TESObjectREFR;

void BSTArray_ForEach_FindActiveEffectFunctor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_GameScript_FindActiveEffectFunctor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_GameScript_FindActiveEffectFunctor()
{
    unk18++;
    BSTArray_ForEach_FindActiveEffectFunctor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_GameScript_FindActiveEffectFunctor

// @f4 0x1412e5c10  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_FindBaseObjVisitor {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;


enum EXTRA_DATA_TYPE
{
    EXTRA_DATA_TYPE_ALIAS_INSTANCE_ARRAY = 0x88,
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int uiRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
        unsigned int iCount;
    };


    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// The visitor of BGSGameScriptHandlePolicy.cpp that finds the base object whose stack has a unique id.
// src: PC_PDB_2019 (GameScript::FindBaseObjVisitor, anonymous namespace; layout from its use)
struct FindBaseObjVisitor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        pCurrentObject = arItem.pObject;
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const BGSInventoryItem::Stack* pStack = arItem.pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = (*this)(*pStack->spExtra);
        return pFoundObject ? BSContainer::Stop : BSContainer::Continue;
    }

    BSContainer::ForEachResult operator()(const ExtraDataList& arExtra)
    {
        unsigned short usID = 0;
        unsigned int uiFormID = 0;
        arExtra.GetUniqueID(usID, uiFormID);
        if (usID == usUniqueID)
            pFoundObject = pCurrentObject;
        return pFoundObject ? BSContainer::Stop : BSContainer::Continue;
    }

    TESBoundObject* pFoundObject;
    TESBoundObject* pCurrentObject;
    unsigned short usUniqueID;
};

// BSTArray<BGSInventoryItem>::ForEach<FindBaseObjVisitor>: visits the items until the visitor stops.
// src: PC_PDB_2019 0x1412e5c10
BSContainer::ForEachResult BSTArray_ForEach_FindBaseObjVisitor(const BSTArray<BGSInventoryItem>& arItems, FindBaseObjVisitor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BSTArray<BGSInventoryItem>::const_iterator it = arItems.begin(), itEnd = arItems.end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_FindBaseObjVisitor

// @f4 0x1412e5cf0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_GameScript_FindBaseObjVisitor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock RWLock;  // 78

    void BGSInventoryList_ForEach_GameScript_FindBaseObjVisitor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_FindBaseObjVisitor(void* items, void* argument) throw();

// Run BSTArray_ForEach_FindBaseObjVisitor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_GameScript_FindBaseObjVisitor(void* arFunctor)
{
    ReadLockGuard guard(&RWLock);
    BSTArray_ForEach_FindBaseObjVisitor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_GameScript_FindBaseObjVisitor

// @f4 0x1412e5d40  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_FindRefrObjVisitor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace GameScript {
namespace {
struct FindRefrObjVisitor;
}
}

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<GameScript::`anonymous namespace'::FindRefrObjVisitor>  // src: modding
    // community (Buffout 4 PDB)
    void BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor(GameScript::FindRefrObjVisitor& functor);

    TESBoundObject* pObject;
    void* spStackData;
};

namespace GameScript {
namespace {
// Finds a reference's object in the extra data of the items.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned
struct FindRefrObjVisitor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        item.BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor(*this);
        return eResult;
    }

    uint8_t pad00[0x8];
    BSContainer::ForEachResult eResult;  // src: reasoned (+0x8)
};
}
}

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GameScript::FindRefrObjVisitor>(GameScript::FindRefrObjVisitor& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_FindRefrObjVisitor

// @f4 0x1412e5dc0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_GameScript_FindRefrObjVisitor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock RWLock;  // 78

    void BGSInventoryList_ForEach_GameScript_FindRefrObjVisitor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_FindRefrObjVisitor(void* items, void* argument) throw();

// Run BSTArray_ForEach_FindRefrObjVisitor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_GameScript_FindRefrObjVisitor(void* arFunctor)
{
    ReadLockGuard guard(&RWLock);
    BSTArray_ForEach_FindRefrObjVisitor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_GameScript_FindRefrObjVisitor

// @f4 0x1412e5e10  game/magic/MagicTarget.h:258
// MagicTarget_ForEachActiveEffect_GameScript_FindActiveEffectFunctor: forwards to the object's handler (slot 7), marking the handler busy (nesting
// counter at +0x18) for the duration of the call.

struct NestedHandler
{
    void BSTArray_ForEach_FindActiveEffectFunctor(void* a_argument);

    unsigned char pad00[0x18];
    unsigned char ucIterating;
};

class HandlerOwner
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual NestedHandler* GetHandler();

    void MagicTarget_ForEachActiveEffect_GameScript_FindActiveEffectFunctor(void* arFunc);
};

void HandlerOwner::MagicTarget_ForEachActiveEffect_GameScript_FindActiveEffectFunctor(void* arFunc)
{
    NestedHandler* plist = GetHandler();
    if (plist) {
        ++plist->ucIterating;
        plist->BSTArray_ForEach_FindActiveEffectFunctor(arFunc);
        --plist->ucIterating;
    }
}

// @f4 0x1412e5e50  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_2cbcd039 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}


enum EXTRA_DATA_TYPE
{
    EXTRA_DATA_TYPE_ALIAS_INSTANCE_ARRAY = 0x88,
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int uiRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
        unsigned int iCount;
    };

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// The visitor of BGSGameScriptHandlePolicy.cpp that finds the object whose stack has a unique id.
// src: PC_PDB_2019 (GameScript::FindUniqueIDVisitor; layout from its use)
struct FindUniqueIDVisitor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        pCurrentObject = arItem.pObject;
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const BGSInventoryItem::Stack* pStack = arItem.pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = (*this)(*pStack->spExtra);
        return pFoundObject ? BSContainer::Stop : BSContainer::Continue;
    }

    BSContainer::ForEachResult operator()(const ExtraDataList& arExtra)
    {
        unsigned short usID = 0;
        unsigned int uiFormID = 0;
        arExtra.GetUniqueID(usID, uiFormID);
        if (usID == usUniqueID)
            pFoundObject = pCurrentObject;
        return pFoundObject ? BSContainer::Stop : BSContainer::Continue;
    }

    TESBoundObject* pFoundObject;
    TESBoundObject* pCurrentObject;
    unsigned short usUniqueID;
};

// The container lambda: loads a base container entry into the scratch item and hands it to the visitor.
class lambda_2cbcd0390020ab116c186f63a1e7efa2
{
public:
    BSContainer::ForEachResult operator()(const ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apObject)
        {
            BGSInventoryItem& rItem = rScratchItem;
            const unsigned int uiCount = apObject->uiCount;
            rItem.pObject = apObject->pObject;
            if (rItem.pStackData)
                rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
            eResult = rVisitor(rScratchItem);
        }
        return eResult;
    }

    BGSInventoryItem& rScratchItem;
    FindUniqueIDVisitor& rVisitor;
};

// Hands every object of the container to the functor until it stops.
// src: PC_PDB_2019 0x1412e5e50
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        eResult = arFunc(pContainerObjectsA[i]);
        if (eResult != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda_2cbcd0390020ab116c186f63a1e7efa2>(const lambda_2cbcd0390020ab116c186f63a1e7efa2& arFunc);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_2cbcd039

// @f4 0x1412e5f60  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_3c69f32d {
struct Stack {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spNextStack;
    uint64_t spExtra;
    uint32_t uiCount;
};

class TESBoundObject;
struct BGSInventoryItem {
    void* pObject;
    Stack* spStackData;
};

struct FindRefrObjVisitor {
    uint64_t pFoundRef;
    int32_t eResult;
};

struct ContainerObject {
    uint32_t i_count;
    TESBoundObject* pObj;
};

struct Context {
    BGSInventoryItem* ritem;
    FindRefrObjVisitor* arFunctor;
};

struct TESContainer {
    uint64_t unk00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    int TESContainer_ForEachContainerObject_lambda_3c69f32d(Context* ctx);
};

void BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor(BGSInventoryItem* sink, FindRefrObjVisitor* status);

static int ApplyItem(Context* ctx, ContainerObject* item)
{
    int result = 1;
    if (item) {
        BGSInventoryItem* sink = ctx->ritem;
        void* payload = item->pObj;
        uint32_t count = item->i_count;
        sink->pObject = payload;
        if (sink->spStackData) {
            if (count < 1)
                count = 1;
            sink->spStackData->uiCount = count;
        }
        FindRefrObjVisitor* status = ctx->arFunctor;
        BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor(ctx->ritem, status);
        result = status->eResult;
    }
    return result;
}

int TESContainer::TESContainer_ForEachContainerObject_lambda_3c69f32d(Context* arFunc)
{
    int eresult = 1;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        eresult = ApplyItem(arFunc, pContainerObjectsA[i]);
        if (eresult != 1)
            i = uiNumContainerObjects;
    }
    return eresult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_3c69f32d

// @f4 0x1412e6000  shared/misc/BGSInventoryItem.h:274
namespace ns_BGSInventoryItem_ForEachExtraList_GameScript_FindBaseObjVisitor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
    }
};
}


// A form.  src: RTTI

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI


namespace GameScript {
namespace {
struct FindBaseObjVisitor;
}
}

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack {
        uint8_t pad00[0x10];
        Stack* spNextStack;      // src: reasoned (+0x10)
        ExtraDataList* spExtra;  // src: reasoned (+0x18)
        int32_t uiCount;         // src: reasoned (+0x20)
        uint16_t usFlags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* pObject;
    Stack* spStackData;
};

namespace GameScript {
namespace {
// Finds the base object of the stack with one unique id.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct FindBaseObjVisitor {
    BSContainer::ForEachResult operator()(ExtraDataList* extra)
    {
        uint16_t id = 0;
        uint32_t baseID = 0;
        extra->GetUniqueID(id, baseID);
        if (id == uniqueID) {
            found = candidate;
        }
        return found == 0 ? BSContainer::Continue : BSContainer::Stop;
    }

    TESForm* found;
    TESForm* candidate;  // src: reasoned (+0x8)
    uint16_t uniqueID;   // src: reasoned (+0x10)
};
}
}

// Calls the functor on the extra data of each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<GameScript::FindBaseObjVisitor>(GameScript::FindBaseObjVisitor& functor)
{
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    Stack* pstack = spStackData;
    while (eresult == BSContainer::Continue && pstack) {
        eresult = functor(pstack->spExtra);
        pstack = pstack->spNextStack;
    }
    return eresult;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_GameScript_FindBaseObjVisitor

// @f4 0x1412e6080  shared/misc/BGSInventoryItem.h:274
namespace ns_BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor {
// src: PC_PDB_2019 0x1412e6080
// BGSInventoryItem::ForEachExtraList<GameScript::`anonymous namespace'::FindRefrObjVisitor>

namespace BSContainer { enum ForEachResult { Continue = 1, Stop = 0 }; }

template <unsigned B, unsigned S> class BSUntypedPointerHandle { public: unsigned int bits; };
template <class T, class H = BSUntypedPointerHandle<21,5> > class BSPointerHandle { public: H h; };

class ExtraDataList {
public:
    void GetUniqueID(unsigned short& aId, unsigned int& aUniqueId) const;
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle(void) const;
};

struct NiPointer_TESObjectREFR { void* m_pObject; };
bool ResolveHandle(unsigned int const* aHandle, NiPointer_TESObjectREFR& aOut);

class BSHandleRefObject { public: void** m_vtable; volatile long m_uiRefCount; };
class TESObjectREFR_impl { public: char m_pad[0x20]; BSHandleRefObject m_refCounted; };

class Stack {
public:
    char m_pad0[0x10];
    Stack* spNextStack;
    ExtraDataList* spExtra;
};
class TESBoundObject;
class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    Stack* spStackData;
};

class FindRefrObjVisitor {
public:
    void* pFoundRef;
    int eResult;
    unsigned short usTargetInventoryID;
};

// src: PC_PDB_2019 0x1412e6080
BSContainer::ForEachResult BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor(BGSInventoryItem const* this_, FindRefrObjVisitor& arFunctor)
{
    Stack* pstack = this_->spStackData;
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    int zero = 0;

    while (pstack)
    {
        ExtraDataList* extra = pstack->spExtra;
        unsigned short id = (unsigned short)zero;
        unsigned int unique = (unsigned int)zero;
        extra->GetUniqueID(id, unique);
        if (id == arFunctor.usTargetInventoryID)
        {
            NiPointer_TESObjectREFR sp;
            unsigned int const* ph = (unsigned int const*)&extra->GetOriginalReferenceHandle();
            sp.m_pObject = 0;
            ResolveHandle(ph, sp);
            void* found = sp.m_pObject;
            arFunctor.eResult = zero;
            arFunctor.pFoundRef = found;
            if (found)
            {
                BSHandleRefObject* rc = &((TESObjectREFR_impl*)found)->m_refCounted;
                long prev = _InterlockedExchangeAdd(&rc->m_uiRefCount, -1);
                if (((prev - 1) & 0x3ff) == 0)
                    ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
            }
        }
        eresult = (BSContainer::ForEachResult)arFunctor.eResult;
        pstack = pstack->spNextStack;
        if (eresult == BSContainer::Continue)
            continue;
        break;
    }
    return eresult;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor

// @f4 0x1412e6320  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy {
struct BSTScatterTableEntry_unsigned___int64_unsigned_int {
    uint64_t Key;
    uint32_t Value;
    uint32_t pad;
    BSTScatterTableEntry_unsigned___int64_unsigned_int* pNext;
};
struct BSTScatterTableKernel {
    uint32_t pad0;
    uint32_t uiSize;
    void* pad8;
    BSTScatterTableEntry_unsigned___int64_unsigned_int* pTerminator;
};
bool BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy(BSTScatterTableKernel* t, BSTScatterTableEntry_unsigned___int64_unsigned_int* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
    BSTScatterTableEntry_unsigned___int64_unsigned_int* found = 0;
    if (apTable) {
        BSTScatterTableEntry_unsigned___int64_unsigned_int* e = &apTable[auiHashValue & (t->uiSize - 1)];
        if (e && e->pNext) {
            uint64_t k = *aKey;
            do {
                if (e->Key == k) {
                    found = e;
                    break;
                }
                e = e->pNext;
            } while (e && e != t->pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy

// @f4 0x1412e6390  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_bool_BGSGameScriptHandlePolicy {

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    HashEntry* entries;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint64_t& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_bool_BGSGameScriptHandlePolicy(HashEntry* buckets, uint32_t hash, const uint64_t& key, uint8_t& value) const;
};

bool HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_bool_BGSGameScriptHandlePolicy(HashEntry* apTable, uint32_t auiHashValue, const uint64_t& aKey, uint8_t& aValue) const
{
    HashEntry* entry;
    Find(entry, apTable, auiHashValue, aKey);
    bool found = entry != 0;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_bool_BGSGameScriptHandlePolicy

// @f4 0x1412e6400  bscore/BSTScatterTable.h:962
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_uint64_uint(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                release(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}

// @f4 0x1412e64c0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSGameScriptHandlePolicy {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Hash map header (BSTHashMap layout).
struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint32_t freeCount;   // 0x08
    uint32_t good;        // 0x0c
    MapEntry* sentinel;   // 0x10
    uint64_t allocator;   // 0x18
    MapEntry* entries;    // 0x20
};

// Destroys one entry's key and value.
typedef void (*EntryDestructor)(MapEntry* entry, uint64_t* value);

// Clears the map: destroys every used bucket, optionally frees the bucket block, and resets the counts.
void BSTScatterTableBase_KillTable_BGSGameScriptHandlePolicy(HashMap* map, EntryDestructor aFunctor, bool abFreeMemory)
{
    MapEntry* pentry = map->entries;
    if (pentry)
    {
        uint32_t uisize = map->capacity;
        while (uisize--)
        {
            if (pentry->next)
            {
                aFunctor(pentry, &pentry->value);
                pentry->next = 0;
            }
            ++pentry;
        }
        if (abFreeMemory)
        {
            GameHeapFree(map->entries);
            map->capacity = 0;
            map->entries = 0;
        }
    }
    else
    {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->good = map->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSGameScriptHandlePolicy

// @f4 0x1412e6580  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_MergeHandlePromoteFunctor {
struct EntryOwner;
struct EntryKey;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void GameScript_MergeHandlePromoteFunctor_operator_call(EntryOwner* owner, EntryKey* key, uint8_t value);

struct BSTScatterTableEntry_unsigned___int64_bool
{
    EntryKey* Key;
    uint8_t Value;
    BSTScatterTableEntry_unsigned___int64_bool* pNext;
};

struct EntryTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    BSTScatterTableEntry_unsigned___int64_bool* chainEnd;
    void* allocator;
    BSTScatterTableEntry_unsigned___int64_bool* entries;
};

inline void FreeEntries(BSTScatterTableEntry_unsigned___int64_bool* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void BSTScatterTableBase_KillTable_MergeHandlePromoteFunctor(EntryTable* table, EntryOwner* aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry_unsigned___int64_bool* pentry = table->entries;
    if (pentry)
    {
        uint32_t uisize = table->capacity;
        while (uisize)
        {
            --uisize;
            if (pentry->pNext)
            {
                GameScript_MergeHandlePromoteFunctor_operator_call(aFunctor, pentry->Key, pentry->Value);
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory)
        {
            FreeEntries(table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    table->freeCount = table->capacity;
    table->freeHint = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_MergeHandlePromoteFunctor

// @f4 0x1412e6640  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy {
struct BSTScatterTableEntry_unsigned___int64_unsigned_int
{
    uint64_t Key;
    uint32_t Value;
    BSTScatterTableEntry_unsigned___int64_unsigned_int* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned___int64_unsigned_int* pTerminator;
};

extern BSTScatterTableEntry_unsigned___int64_unsigned_int* BSTScatterTableKernel_GetNewEntry_uint64_uint(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned___int64_unsigned_int* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(BSTScatterTableEntry_unsigned___int64_unsigned_int* entry, const uint64_t* key, const uint32_t* value, BSTScatterTableEntry_unsigned___int64_unsigned_int* next)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_unsigned___int64_unsigned_int* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned___int64_unsigned_int* start, const uint64_t* key)
{
    BSTScatterTableEntry_unsigned___int64_unsigned_int* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned___int64_unsigned_int* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned___int64_unsigned_int* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Construct(phead, aKey, aValue, table->pTerminator);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned___int64_unsigned_int* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned___int64_unsigned_int* pentry = BSTScatterTableKernel_GetNewEntry_uint64_uint(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned___int64_unsigned_int* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Construct(pentry, aKey, aValue, phead->pNext);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Construct(phead, aKey, aValue, table->pTerminator);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy

// @f4 0x1412e67b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_uint64_bool_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_unsigned___int64_bool
{
    uint64_t Key;
    uint8_t Value;
    BSTScatterTableEntry_unsigned___int64_bool* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned___int64_bool* pTerminator;
};

extern BSTScatterTableEntry_unsigned___int64_bool* BSTScatterTableKernel_GetNewEntry_uint64_bool(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned___int64_bool* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_unsigned___int64_bool* entry, BSTScatterTableEntry_unsigned___int64_bool* next, const uint64_t* key, const uint8_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_unsigned___int64_bool* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned___int64_bool* start, const uint64_t* key)
{
    BSTScatterTableEntry_unsigned___int64_bool* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_uint64_bool_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned___int64_bool* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint8_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned___int64_bool* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned___int64_bool* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned___int64_bool* pentry = BSTScatterTableKernel_GetNewEntry_uint64_bool(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned___int64_bool* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_bool_NoOpPreviousValueFunctor

// @f4 0x1412e6920  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_uint_BSTScatterTableKernel {
bool BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy(void* table, void* pTable, unsigned int hash, void* aKey, void* aValue, void* previousValue); // src: PDB 1.10.155 (SetAt)
void BSTScatterTableBase_Rehash_uint64_uint(void* table); // src: PDB 1.10.155 (Rehash)
void BSCRC32_GenerateCRC_uint64(unsigned int* crc, unsigned __int64 key, int seed); // src: PDB 1.10.155 (BSCRC32::GenerateCRC)

struct BSTScatterTableBase
{
    char reserved[0x20];
    void* pTable;

    // BSTScatterTableBase::SetAtImpl  // src: PDB 1.10.155
    bool BSTScatterTableBase_SetAtImpl_uint64_uint_BSTScatterTableKernel(unsigned __int64* aKey, unsigned int* aValue, void* previousValue);
};

bool BSTScatterTableBase::BSTScatterTableBase_SetAtImpl_uint64_uint_BSTScatterTableKernel(unsigned __int64* aKey, unsigned int* aValue, void* arPreviousValue)
{
    unsigned int crc;
    BSCRC32_GenerateCRC_uint64(&crc, *aKey, 0);
    unsigned int hash = crc;
    bool bresult = BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy(this, pTable, hash, aKey, aValue, arPreviousValue);
    while (!bresult)
    {
        BSTScatterTableBase_Rehash_uint64_uint(this);
        bresult = BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy(this, pTable, hash, aKey, aValue, arPreviousValue);
    }
    return bresult;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_uint_BSTScatterTableKernel

// @f4 0x1412e69b0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_bool_BSTScatterTableKernel {
// Scatter table base: the table pointer lives at offset 0x20. // src: PDB 1.10.155
struct BSTScatterTableBase {
    char reserved[0x20];
    void* pTable; // src: PDB 1.10.155
    bool SetAtImpl(unsigned __int64* aKey, bool* aValue, void* arPreviousValue);
};

extern "C" {
void BSCRC32_GenerateCRC_uint64(unsigned int* out, unsigned __int64 key, int seed);
bool BSTScatterTableKernel_SetAt_uint64_bool_NoOpPreviousValueFunctor(void* table, void* pTable, unsigned int crc, void* key, bool* value, void* previousValue);
void BSTScatterTableBase_Rehash_uint64_bool(void* table);
}

// BSTScatterTableBase::SetAtImpl // src: PDB 1.10.155
bool BSTScatterTableBase::SetAtImpl(unsigned __int64* aKey, bool* aValue, void* arPreviousValue)
{
    unsigned int crc;
    BSCRC32_GenerateCRC_uint64(&crc, *aKey, 0);
    unsigned int hash = crc;

    bool bresult = BSTScatterTableKernel_SetAt_uint64_bool_NoOpPreviousValueFunctor(this, pTable, hash, aKey, aValue, arPreviousValue);
    while (!bresult) {
        BSTScatterTableBase_Rehash_uint64_bool(this);
        bresult = BSTScatterTableKernel_SetAt_uint64_bool_NoOpPreviousValueFunctor(this, pTable, hash, aKey, aValue, arPreviousValue);
    }
    return bresult;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_bool_BSTScatterTableKernel

// @f4 0x1412e6a50  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTSmartPointer_BSInputEnableLayer {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_BSTSmartPointer_BSInputEnableLayer(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTSmartPointer_BSInputEnableLayer

// @f4 0x1412e6d20  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint64_bool {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_uint64_bool(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint64_bool(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_uint64_bool(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint64_bool

// @f4 0x1412e6f30  game/script/BGSGameScriptHandlePolicy.cpp:641
namespace ns_GameScript_FindActiveEffectFunctor_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_FindActiveEffectFunctor_operator_call(char* arg0, char* arspEffect)
{
    char* value1 = *reinterpret_cast<char**>(arspEffect);
    if (value1 != 0) {
        uint16_t value2 = *reinterpret_cast<uint16_t*>(arg0);
        uint16_t value3 = *reinterpret_cast<uint16_t*>((value1 + 0x8C));
        if (value3 == value2) {
            char* value4 = *reinterpret_cast<char**>((arg0 + 0x8));
            if (value1 != value4) {
                long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value1 + 0x8)));
                *reinterpret_cast<char**>((arg0 + 0x8)) = value1;
                if (value4 != 0) {
                    long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value4 + 0x8)));
                    if (interlockedDecrement == 0) {
                        char* value7 = *reinterpret_cast<char**>(value4);
                        (*reinterpret_cast<void (***)(char*, uint32_t, char*)>(value4))[0](value4, 1, value1);
                    }
                }
            }
        }
    }
    char* value13 = *reinterpret_cast<char**>((arg0 + 0x8));
    bool value14 = value13 == 0;
    return value14;
}
}   // namespace ns_GameScript_FindActiveEffectFunctor_operator_call

// @f4 0x1412e6f90  game/script/BGSGameScriptHandlePolicy.cpp:306
namespace ns_GameScript_FindRefrObjVisitor_operator_call_BGSInventoryItem {
struct FindRefrObjVisitor { char pad00[0x8]; int eResult; };   // the members used here

void BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor(void*, FindRefrObjVisitor*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_FindRefrObjVisitor_operator_call(FindRefrObjVisitor* p0, void* arItem)
{
    BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor(arItem, p0);
    uint32_t v2 = p0->eResult;
    return v2;
}
}   // namespace ns_GameScript_FindRefrObjVisitor_operator_call_BGSInventoryItem

// @f4 0x1412e7050  game/script/BGSGameScriptHandlePolicy.cpp:371
namespace ns_GameScript_FindUniqueIDVisitor_operator_call {
struct Object;
struct Object3;
struct Object4;
struct NiRefObject;

struct Object
{
    TESObjectREFR* pRefr; // +0x0
    int eResult; // +0x8
    uint16_t usUniqueID; // +0xc
};

struct Object3
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
void* ExtraDataList_GetOriginalReferenceHandle(void*, void*);
void* ExtraDataList_GetUniqueID(void*, void*, void*);

int GameScript_FindUniqueIDVisitor_operator_call(Object* apArg1, void* arExtra)
{
    int tmp;
    Object3* poriginalRef;
    int tmp3;
    void* result = ExtraDataList_GetOriginalReferenceHandle(arExtra, &tmp);
    poriginalRef = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(result, &poriginalRef);
    Object4* value6 = (Object4*)poriginalRef;
    if (poriginalRef != 0 && poriginalRef->m14 == apArg1->pRefr->iFormID)
    {
        tmp3 = 0;
        void* value4 = poriginalRef;
        ExtraDataList_GetUniqueID(arExtra, &apArg1->usUniqueID, &tmp3);
        apArg1->eResult = 0;
        value6 = (Object4*)value4;
    }
    int value11 = apArg1->eResult;
    if (value6 != 0)
    {
        NiRefObject* sub = (NiRefObject*)&value6->m20;
        int value8 = apArg1->eResult;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value11 = value8;
    }
    return value11;
}
}   // namespace ns_GameScript_FindUniqueIDVisitor_operator_call

// @f4 0x1412e70f0  game/script/BGSGameScriptHandlePolicy.cpp:577
namespace ns_GameScript_HandlePromoteFunctor_operator_call {
uint8_t GameScript_ReleaseObject(char*);
uint8_t GameScript_PersistObject(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_HandlePromoteFunctor_operator_call(char* arg0, char* akHandle, uint8_t abWantPersist, char* arbShouldDelete)
{
    if (abWantPersist != 0) {
        uint8_t result2 = GameScript_PersistObject(akHandle);
        *arbShouldDelete = result2;
        return BSContainer::Continue;
    }
    uint8_t result1 = GameScript_ReleaseObject(akHandle);
    *arbShouldDelete = result1;
    return BSContainer::Continue;
}
}   // namespace ns_GameScript_HandlePromoteFunctor_operator_call

// @f4 0x1412e7130  game/script/BGSGameScriptHandlePolicy.cpp:599
namespace ns_GameScript_MergeHandlePromoteFunctor_operator_call {
// GameScript::(anonymous namespace)::MergeHandlePromoteFunctor::operator() (0x1412e7130): merges one handle's
// persistence wish into the promoted-handle map. A handle already there with a different wish is dropped; a new
// handle is added with its wish.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    // Copies the key's value out; false if the key is not there.
    template <class V>
    __forceinline bool GetValue(const key_type& kKey, V& rValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        entry_type* pEntry = FindImpl(pEntries, uiHash, kKey);
        bool bFound = pEntry != 0;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    // Removes the key if it is there.
    __forceinline bool Remove(const key_type& kKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        if (!pEntries)
            return false;
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry->pNext)
            return false;
        entry_type* pPrev = 0;
        do
        {
            if (pEntry->kKey == kKey)
            {
                entry_type* pNext = pEntry->pNext;
                if (pNext == pSentinel)
                {
                    if (pPrev)
                        pPrev->pNext = pSentinel;
                    pEntry->pNext = 0;
                }
                else
                {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return true;
            }
            pPrev = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
        return false;
    }

protected:
    entry_type* FindImpl(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

private:
    void Rehash();

    friend class BSTScatterTableKernel<Traits>;

public:
    unsigned int uiPad00;
    unsigned int uiCapacity;    // 04
    unsigned int uiFree;        // 08
    unsigned int uiGood;        // 0c
    entry_type* pSentinel;      // 10
    unsigned __int64 uiAllocatorPad;    // 18
    entry_type* pEntries;       // 20
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const value_type&) const {}
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    // Stores the value under the key; false when the table must grow first.
    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const value_type& arValue, F& arFunctor);

    // Stores the value under the key, growing the table until it fits.
    __forceinline void Insert(const key_type& arKey, const value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, arKey, arValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const value_type& arValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = arKey;
        pBucket->kValue = arValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == arKey)
        {
            pEntry->kValue = arValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = arKey;
        pFree->kValue = arValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = arKey;
        pBucket->kValue = arValue;
    }
    return true;
}

struct BSTDefaultScatterTable;

template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

namespace GameScript
{
    namespace
    {
        // Merges each handle's persistence wish into the promoted-handle map.
        struct MergeHandlePromoteFunctor
        {
            BSContainer::ForEachResult operator()(unsigned __int64 akHandle, bool abOldWantedPersist);

            BSTHashMap<unsigned __int64, bool, BSTDefaultScatterTable>* pPromotedHandles;
        };
    }
}

// src: PC_PDB_2019 0x1412e7130
BSContainer::ForEachResult GameScript::MergeHandlePromoteFunctor::operator()(unsigned __int64 akHandle, bool abOldWantedPersist)
{
    bool bWantedPersist;
    if (pPromotedHandles->GetValue(akHandle, bWantedPersist))
    {
        if (bWantedPersist != abOldWantedPersist)
            pPromotedHandles->Remove(akHandle);
    }
    else
    {
        pPromotedHandles->Insert(akHandle, abOldWantedPersist);
    }
    return BSContainer::Continue;
}
}   // namespace ns_GameScript_MergeHandlePromoteFunctor_operator_call

// @f4 0x1412e7320
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptHandlePolicy {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptHandlePolicy(OwnedObject* object, uint32_t flags)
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptHandlePolicy

// @f4 0x1412e7370
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_uint64_bool {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_uint64_bool(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_uint64_bool

// @f4 0x1412e73c0
namespace ns_GameScript_BaseHandleReaderWriter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_IHandleReaderWriter_dtor(void*, int);

void* GameScript_BaseHandleReaderWriter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_IHandleReaderWriter_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_GameScript_BaseHandleReaderWriter_scalar_deleting_dtor

// @f4 0x1412e7420
namespace ns_GameScript_DataFileHandleReaderWriter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_IHandleReaderWriter_dtor(void*, int);

void* GameScript_DataFileHandleReaderWriter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_IHandleReaderWriter_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_GameScript_DataFileHandleReaderWriter_scalar_deleting_dtor

// @f4 0x1412e7480
namespace ns_BSScript_IHandleReaderWriter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_IHandleReaderWriter_dtor(void*, int);

void* BSScript_IHandleReaderWriter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_IHandleReaderWriter_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_IHandleReaderWriter_scalar_deleting_dtor

// @f4 0x1412e74e0
namespace ns_GameScript_SaveFileHandleReaderWriter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_IHandleReaderWriter_dtor(void*, int);

void* GameScript_SaveFileHandleReaderWriter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_IHandleReaderWriter_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_GameScript_SaveFileHandleReaderWriter_scalar_deleting_dtor

// @f4 0x1412e7540  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSInputEnableLayer {
// An object with an intrusive reference count at +4.
struct BSInputEnableLayer {
    uint32_t uiLayerID;
    volatile long uiRefCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct BSTSmartPointer_BSInputEnableLayer {
    BSInputEnableLayer* pPtr;

    BSTSmartPointer_BSInputEnableLayer(const BSTSmartPointer_BSInputEnableLayer& a_rhs) :
        pPtr(a_rhs.pPtr)
    {
        if (a_rhs.pPtr)
            _InterlockedIncrement(&a_rhs.pPtr->uiRefCount);
    }
};

// A BSTArray of such smart pointers on the heap allocator.
struct CountedPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    uint32_t BSTArray_Add_BSInputEnableLayer(const BSTSmartPointer_BSInputEnableLayer& a_item);
};

// Appends a copy of a_item (taking a reference); returns its index, or -1 when the array could not grow.
uint32_t CountedPointerArray::BSTArray_Add_BSInputEnableLayer(const BSTSmartPointer_BSInputEnableLayer& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t iindex = base.AddUninitialized(functor, allocator.capacity, sizeof(BSTSmartPointer_BSInputEnableLayer));
    if (iindex != 0xFFFFFFFF)
        new (static_cast<BSTSmartPointer_BSInputEnableLayer*>(allocator.data) + iindex) BSTSmartPointer_BSInputEnableLayer(aValue);
    return iindex;
}
}   // namespace ns_BSTArray_Add_BSInputEnableLayer

// @f4 0x1412e75b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSInputEnableLayer {
struct BSTSmartPointerBSInputEnableLayerBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSInputEnableLayerBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSInputEnableLayerBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSInputEnableLayer

// @f4 0x1412e75f0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptHandlePolicy {
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSGameScriptHandlePolicy(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptHandlePolicy

// @f4 0x1412e7640  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_uint64_bool {
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_uint64_bool(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_uint64_bool

// @f4 0x1412e7810  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint64_uint {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint64_uint(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint64_uint

// @f4 0x1412e7850  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint64_bool {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint64_bool(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint64_bool

// @f4 0x1412e7900  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy_2

// @f4 0x1412e7960  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_bool_BGSGameScriptHandlePolicy_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_bool_BGSGameScriptHandlePolicy_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_bool_BGSGameScriptHandlePolicy_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_bool_BGSGameScriptHandlePolicy_2

// @f4 0x1412e79c0  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_uint64_uint(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}

// @f4 0x1412e7a60  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint64_bool {
struct BSTScatterTableEntry_unsigned___int64_bool {
    uint64_t Key;
    uint8_t Value;
    BSTScatterTableEntry_unsigned___int64_bool* pNext;
};

struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    BSTScatterTableEntry_unsigned___int64_bool* pTerminator;
    uint64_t unk18;
    BSTScatterTableEntry_unsigned___int64_bool* pTable;

    bool BSTScatterTableBase_GetAtImpl_uint64_bool(const uint64_t* key, uint8_t* outVal);
};

extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase::BSTScatterTableBase_GetAtImpl_uint64_bool(const uint64_t* aKey, uint8_t* aValue) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableEntry_unsigned___int64_bool* found = 0;
    if (pTable) {
        BSTScatterTableEntry_unsigned___int64_bool* nd = &pTable[(uiSize - 1) & hash];
        if (nd && nd->pNext) {
            do {
                if (nd->Key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->pNext;
            } while (nd && nd != pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint64_bool

// @f4 0x1412e7b20  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint64_uint {
// BSTScatterTableEntry<unsigned___int64, uint>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned___int64_unsigned_int {
    uint64_t Key;
    uint32_t Value;
    BSTScatterTableEntry_unsigned___int64_unsigned_int* pNext;
};

// BSTScatterTableKernel for keys unsigned___int64 and values uint: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned___int64_unsigned_int* GetNewEntry(BSTScatterTableEntry_unsigned___int64_unsigned_int* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned___int64_unsigned_int* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_unsigned___int64_unsigned_int* apTable)
{
    BSTScatterTableEntry_unsigned___int64_unsigned_int* presult = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint64_uint

// @f4 0x1412e7b80  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint64_bool {
// BSTScatterTableEntry<unsigned___int64, bool>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned___int64_bool {
    uint64_t Key;
    bool Value;
    BSTScatterTableEntry_unsigned___int64_bool* pNext;
};

// BSTScatterTableKernel for keys unsigned___int64 and values bool: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned___int64_bool* GetNewEntry(BSTScatterTableEntry_unsigned___int64_bool* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned___int64_bool* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_unsigned___int64_bool* apTable)
{
    BSTScatterTableEntry_unsigned___int64_bool* presult = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint64_bool

// @f4 0x1412e7cf0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSInputEnableLayer {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems_BSInputEnableLayer(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_MoveItems_BSInputEnableLayer

// @f4 0x1412e7d20  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint64_uint()
{
}

// @f4 0x1412e7d30  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint64_bool {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint64_bool()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint64_bool

// @f4 0x1412e7d40  game/script/BGSGameScriptHandlePolicy.cpp:635
namespace ns_GameScript_FindActiveEffectFunctor_QEffect {
class ActiveEffect;
struct FindActiveEffectFunctor {
    uint64_t unk00;
    void* spEffect;
    void* QEffect();
};

void* FindActiveEffectFunctor::QEffect() {
    return spEffect;
}
}   // namespace ns_GameScript_FindActiveEffectFunctor_QEffect

// @f4 0x1412e7d50  game/script/BGSGameScriptHandlePolicy.cpp:384
namespace ns_GameScript_FindUniqueIDVisitor_QFoundID {
struct FindUniqueIDVisitor {
    uint64_t pRefr;
    uint32_t eResult;
    uint16_t usUniqueID;
    unsigned int QFoundID();
};

unsigned int FindUniqueIDVisitor::QFoundID() {
    return usUniqueID;
}
}   // namespace ns_GameScript_FindUniqueIDVisitor_QFoundID

// @f4 0x1412e7d60  game/script/BGSGameScriptHandlePolicy.cpp:240
namespace ns_GameScript_FindBaseObjVisitor_QFoundObj {
struct FindBaseObjVisitor { TESForm* pFoundObj; };   // the members used here

TESForm* GameScript_FindBaseObjVisitor_QFoundObj(const FindBaseObjVisitor* value)
{
    return value->pFoundObj;
}
}   // namespace ns_GameScript_FindBaseObjVisitor_QFoundObj

// @f4 0x1412e7d70  game/script/BGSGameScriptHandlePolicy.cpp:331
__int64 GameScript_FindRefrObjVisitor_QFoundObj(const __int64* value)
{
    return *value;
}

// @f4 0x1412e7d80  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_unsigned_int64_unsigned_int_QKey(void* value)
{
    return value;
}

// @f4 0x1412e7d90  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_bool_QKey {
void* BSTScatterTableDefaultKVStorage_unsigned_int64_bool_QKey(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_bool_QKey

// @f4 0x1412e7da0  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_uint64_uint(void* value)
{
    return value;
}

// @f4 0x1412e7db0  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_uint64_bool {
void* BSTScatterTableEntry_QKey_uint64_bool(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_uint64_bool

// @f4 0x1412e7dc0  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_uint64_bool {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_uint64_bool(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_uint64_bool

// @f4 0x1412e7dd0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_uint64_bool {
struct BSTScatterTableBase
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_uint64_bool(const BSTScatterTableBase* record)
{
    return record->uiSize - record->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_uint64_bool

// @f4 0x1412e7de0  game/script/BGSGameScriptHandlePolicy.cpp:431
namespace ns_GameScript_AddUniqueIDVisitor_QSuccess {
struct AddUniqueIDVisitor {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pRefr;
    uint32_t uiNewBaseID;
    uint16_t usNewUniqueID;
    uint8_t bSuccess;
    unsigned int QSuccess();
};

unsigned int AddUniqueIDVisitor::QSuccess() {
    return bSuccess;
}
}   // namespace ns_GameScript_AddUniqueIDVisitor_QSuccess

// @f4 0x1412e7df0  bscore/BSTScatterTable.h:163
extern char BSTScatterTableKernel_deadbeef_uint64_bool;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_uint64_bool() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_uint64_bool() const
{
    return &BSTScatterTableKernel_deadbeef_uint64_bool;
}

// @f4 0x1412e7e00  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_unsigned_int_QValue {
struct UnkObject {
    uint64_t Key;
    uint32_t Value;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int64_unsigned_int_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_unsigned_int_QValue

// @f4 0x1412e7e10  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_bool_QValue {
struct BSTScatterTableDefaultKVStorage_unsigned___int64_bool {
    uint64_t Key;
    uint8_t Value;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int64_bool_QValue(BSTScatterTableDefaultKVStorage_unsigned___int64_bool* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_bool_QValue

// @f4 0x1412e7e20  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_uint64_uint {
struct UnkObject {
    uint64_t Key;
    uint32_t Value;
};

void* BSTScatterTableEntry_QValue_uint64_uint(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_uint64_uint

// @f4 0x1412e7e30  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_uint64_bool {
struct BSTScatterTableEntry_unsigned___int64_bool {
    uint64_t Key;
    uint8_t Value;
};

void* BSTScatterTableEntry_QValue_uint64_bool(BSTScatterTableEntry_unsigned___int64_bool* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_uint64_bool

// @f4 0x1412e7e40  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint64_uint {
struct BSTScatterTableEntry_unsigned___int64_unsigned_int
{
	void* Key;
	void* value;
	BSTScatterTableEntry_unsigned___int64_unsigned_int* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry_unsigned___int64_unsigned_int* pTerminator;
	void* unk18;
	BSTScatterTableEntry_unsigned___int64_unsigned_int* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_2(BSTScatterTableBase* table, BSTScatterTableEntry_unsigned___int64_unsigned_int* entries, uint32_t hash, BSTScatterTableEntry_unsigned___int64_unsigned_int* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_uint64_uint(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry_unsigned___int64_unsigned_int* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry_unsigned___int64_unsigned_int* entries = static_cast<BSTScatterTableEntry_unsigned___int64_unsigned_int*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry_unsigned___int64_unsigned_int), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry_unsigned___int64_unsigned_int* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry_unsigned___int64_unsigned_int* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_2(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint64_uint

// @f4 0x1412e7f50  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint64_bool {
struct BSTScatterTableEntry_unsigned___int64_bool
{
	void* Key;
	void* value;
	BSTScatterTableEntry_unsigned___int64_bool* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry_unsigned___int64_bool* pTerminator;
	void* unk18;
	BSTScatterTableEntry_unsigned___int64_bool* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_uint64_bool_BSTScatterTableHeapAllocator(BSTScatterTableBase* table, BSTScatterTableEntry_unsigned___int64_bool* entries, uint32_t hash, BSTScatterTableEntry_unsigned___int64_bool* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_uint64_bool(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry_unsigned___int64_bool* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry_unsigned___int64_bool* entries = static_cast<BSTScatterTableEntry_unsigned___int64_bool*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry_unsigned___int64_bool), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry_unsigned___int64_bool* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry_unsigned___int64_bool* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_uint64_bool_BSTScatterTableHeapAllocator(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint64_bool

// @f4 0x1412e8060  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_BSInputEnableLayer {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);

class BSInputEnableLayer;
extern unsigned int BSInputEnableLayer_DecRef(BSInputEnableLayer *self);

class BSInputEnableLayer {
public:
    static void operator delete(void* storage) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* entry = pPtr;
        if (entry && BSInputEnableLayer_DecRef(entry) == 0)
            delete entry;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

typedef BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> LayerPtr;

extern void BSTArray_DestructItems_BSInputEnableLayer(void* self, unsigned int aiStartIndex, unsigned int aiCount);

template<>
// src: PC_PDB_2019 0x1412e8060
void BSTArray<LayerPtr, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        LayerPtr* next = static_cast<LayerPtr*>(data);
        if (next) {
            for (unsigned i = 0, count = size; i < count; ++i, ++next)
                next->~LayerPtr();
            size = 0;
        }
    } else {
        BSTArray_DestructItems_BSInputEnableLayer(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(LayerPtr));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_BSInputEnableLayer

// @f4 0x1412e8140  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_uint64_uint {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_uint64_AlwaysMatchFunctor(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_uint64_uint(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_uint64_AlwaysMatchFunctor(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_uint64_uint

// @f4 0x1412e8190  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_uint64_bool {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_uint64_bool(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_uint64_bool(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_uint64_bool(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_uint64_bool

// @f4 0x1412e81e0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_uint64_BSTScatterTableDefaultKVStorage {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_uint64_AlwaysMatchFunctor(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_uint64_BSTScatterTableDefaultKVStorage(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_uint64_AlwaysMatchFunctor(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_uint64_BSTScatterTableDefaultKVStorage

// @f4 0x1412e8200  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_uint64_bool {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_uint64_bool(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_uint64_bool(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_uint64_bool(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_uint64_bool

// @f4 0x1412e8220  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_bool {
// Real name (PC PDB 2019): BSTScatterTableBase<...>::RemoveAtImpl  // src: PC_PDB_2019 0x1412e8220

struct BSTScatterTableEntry_unsigned___int64_bool
{
    unsigned __int64 Key;
    bool Value;
    BSTScatterTableEntry_unsigned___int64_bool* pNext;
};

struct BSTScatterTableBase_Iterator
{
    BSTScatterTableEntry_unsigned___int64_bool* pCurr;
    const BSTScatterTableEntry_unsigned___int64_bool* pEnd;
};

struct BSTScatterTableBase
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry_unsigned___int64_bool* pTerminator;
    char gap18[8];
    BSTScatterTableEntry_unsigned___int64_bool* pTable;
};

extern "C" void BSCRC32_GenerateCRC_uint64(unsigned int* crc, unsigned __int64 key, unsigned int len);

static bool IsEmpty(const BSTScatterTableEntry_unsigned___int64_bool* cur, const BSTScatterTableEntry_unsigned___int64_bool* end)
{
    return cur < end && cur->pNext == nullptr;
}

BSTScatterTableBase_Iterator* BSTScatterTableBase_RemoveAtImpl_bool(BSTScatterTableBase* table, BSTScatterTableBase_Iterator* result, const BSTScatterTableBase_Iterator* aWhere)
{
    BSTScatterTableEntry_unsigned___int64_bool* pCurr = aWhere->pCurr;
    if (pCurr == nullptr)
        goto label15;

    BSTScatterTableEntry_unsigned___int64_bool* pfree = pCurr->pNext;
    if (pfree != nullptr)
    {
        if (pfree == table->pTerminator)
        {
            unsigned int aiCRC;
            BSCRC32_GenerateCRC_uint64(&aiCRC, pCurr->Key, 0);
            BSTScatterTableEntry_unsigned___int64_bool* pprev = &table->pTable[aiCRC & (unsigned __int64)(table->uiSize - 1)];
            if (pprev != pCurr)
            {
                BSTScatterTableEntry_unsigned___int64_bool** link = &pprev->pNext;
                if (pprev->pNext != pCurr)
                {
                    bool found;
                    do
                    {
                        pprev = *link;
                        found = pprev->pNext == pCurr;
                        link = &pprev->pNext;
                    } while (!found);
                }
                pprev->pNext = table->pTerminator;
            }
            pfree = pCurr;
        }
        else
        {
            pCurr->Key = pfree->Key;
            pCurr->Value = pfree->Value;
            pCurr->pNext = pfree->pNext;
            if (pfree >= pCurr)
                goto label11;
        }
        ++pCurr;
    label11:
        pfree->pNext = nullptr;
        ++table->uiFree;
    }
    while (IsEmpty(pCurr, aWhere->pEnd))
        ++pCurr;
label15:
    const BSTScatterTableEntry_unsigned___int64_bool* pEnd = aWhere->pEnd;
    result->pCurr = pCurr;
    result->pEnd = pEnd;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_bool

// @f4 0x1412e8320  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_uint64_uint {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_uint64_AlwaysMatchFunctor(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_uint64_uint(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_uint64_AlwaysMatchFunctor(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_uint64_uint

// @f4 0x1412e8370  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_uint64_bool {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_uint64_bool(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_uint64_bool(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_uint64_bool(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_uint64_bool

// @f4 0x1412e8400  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_2 {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint64_uint(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_2(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_uint64_uint(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_2

// @f4 0x1412e8550  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_uint64_bool_BSTScatterTableHeapAllocator {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint64_bool(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_uint64_bool_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_uint64_bool(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_bool_BSTScatterTableHeapAllocator

// @f4 0x1412e86a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_uint_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_uint64_uint(HashMap* map);

void BSTScatterTableBase_SetAtImpl_uint64_uint_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_uint64_uint(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_uint_BSTScatterTableHeapAllocator

// @f4 0x1412e8730  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_bool_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_uint64_bool_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_uint64_bool(HashMap* map);

void BSTScatterTableBase_SetAtImpl_uint64_bool_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_bool_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_uint64_bool(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_bool_BSTScatterTableHeapAllocator

// @f4 0x1412e8910  game/script/BGSGameScriptHandlePolicy.cpp:424
void ExtraDataList_SetUniqueID(ExtraDataList*, uint16_t, uint32_t);

// src: PDB 1.10.155 (name); a short straight-line helper written out from its behaviour.
void GameScript_AddUniqueIDVisitor_WriteDataImpl(char* self, void* p1, layout::BGSInventoryItem_Stack* arStack)
{
    uint16_t v1 = *reinterpret_cast<uint16_t*>((self + 0x1C));
    uint32_t v2 = *reinterpret_cast<uint32_t*>((self + 0x18));
    ExtraDataList* v3 = arStack->spExtra.pPtr;
    ExtraDataList_SetUniqueID(v3, v1, v2);
    *((self + 0x1E)) = 0x1;
}

// @f4 0x142ad2730  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSGameScriptHandlePolicy {
extern float DEG_1_BGSGameScriptHandlePolicy;
extern float DEG_15_BGSGameScriptHandlePolicy;

// Derives one global setting from another at startup.
void init_DEG_15_BGSGameScriptHandlePolicy()
{
    DEG_15_BGSGameScriptHandlePolicy = DEG_1_BGSGameScriptHandlePolicy * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSGameScriptHandlePolicy

// @f4 0x142ad2750  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSGameScriptHandlePolicy {
extern float DEG_TO_RAD_BGSGameScriptHandlePolicy;
extern float DEG_1_BGSGameScriptHandlePolicy;

void init_DEG_1_BGSGameScriptHandlePolicy()
{
    DEG_1_BGSGameScriptHandlePolicy = DEG_TO_RAD_BGSGameScriptHandlePolicy;
}
}   // namespace ns_init_DEG_1_BGSGameScriptHandlePolicy

// @f4 0x142ad2770  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptHandlePolicy {
extern unsigned char EmptyIdentifierSC_BGSGameScriptHandlePolicy[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptHandlePolicy()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptHandlePolicy, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptHandlePolicy

// @f4 0x142ad2780  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptHandlePolicy {
extern float fHk2BSScaleSC_BGSGameScriptHandlePolicy;
extern float fBS2HkScaleSC_BGSGameScriptHandlePolicy;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptHandlePolicy()
{
    fBS2HkScaleSC_BGSGameScriptHandlePolicy = 1.0f / fHk2BSScaleSC_BGSGameScriptHandlePolicy;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptHandlePolicy

// @f4 0x142ad27a0  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSGameScriptHandlePolicy;
extern float fMaxAngleToConsiderForwardC_BGSGameScriptHandlePolicy;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptHandlePolicy()
{
    fMaxAngleToConsiderForwardC_BGSGameScriptHandlePolicy = DEG_15_BGSGameScriptHandlePolicy;
}

// @f4 0x142ad27c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptHandlePolicy {
extern float DEG_1_BGSGameScriptHandlePolicy;
extern float fSmallAngleS_BGSGameScriptHandlePolicy;

void init_Movement_Constants_fSmallAngleS_BGSGameScriptHandlePolicy()
{
    fSmallAngleS_BGSGameScriptHandlePolicy = DEG_1_BGSGameScriptHandlePolicy;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptHandlePolicy

// @f4 0x142ad27e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptHandlePolicy {
extern float DEG_1_BGSGameScriptHandlePolicy;
extern float fSmallAngleSpeedS_BGSGameScriptHandlePolicy;

void init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptHandlePolicy()
{
    fSmallAngleSpeedS_BGSGameScriptHandlePolicy = DEG_1_BGSGameScriptHandlePolicy;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptHandlePolicy

// @f4 0x142ad2800  game/script/BGSGameScriptHandlePolicy.cpp:474
namespace ns_init_GameScript_kPersistedInputLayers {
extern unsigned char GameScript_kPersistedInputLayers[];
extern unsigned char GameScript_PersistObject_data[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_kPersistedInputLayers();

void init_GameScript_kPersistedInputLayers()
{
    BSTArrayHeapAllocator_ctor(GameScript_kPersistedInputLayers);
    BSTArrayBase_ctor(GameScript_PersistObject_data);
    atexit_atonexit(atexit_GameScript_kPersistedInputLayers);
}
}   // namespace ns_init_GameScript_kPersistedInputLayers

// @f4 0x142ad2830  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptHandlePolicy {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptHandlePolicy;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptHandlePolicy();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptHandlePolicy()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptHandlePolicy, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptHandlePolicy);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptHandlePolicy

// @f4 0x142ad2860  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptHandlePolicy {
extern unsigned char sEmptyStateNameC_BGSGameScriptHandlePolicy[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptHandlePolicy();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptHandlePolicy()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptHandlePolicy, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptHandlePolicy);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptHandlePolicy

// @f4 0x142ad2890  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptHandlePolicy {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptHandlePolicy;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptHandlePolicy();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptHandlePolicy()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptHandlePolicy, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptHandlePolicy);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptHandlePolicy

// @f4 0x142ad28c0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptHandlePolicy {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptHandlePolicy;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptHandlePolicy();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptHandlePolicy()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptHandlePolicy, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptHandlePolicy);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptHandlePolicy

// @f4 0x142ad28f0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptHandlePolicy {
extern FixedString sUngroupedPropertyGroupNameC_BGSGameScriptHandlePolicy;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptHandlePolicy();

// Dynamic initializer: sets the global string to empty and registers its release at exit.
void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptHandlePolicy()
{
    BSFixedString_ctor_char(&sUngroupedPropertyGroupNameC_BGSGameScriptHandlePolicy, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptHandlePolicy);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptHandlePolicy

// @f4 0x142ad2920  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptHandlePolicy {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSGameScriptHandlePolicy;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptHandlePolicy();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameScriptHandlePolicy()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptHandlePolicy, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptHandlePolicy);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptHandlePolicy

// @f4 0x142ad2950  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptHandlePolicy {
extern float fBS2HkScaleSC_BGSGameScriptHandlePolicy;
extern float vBS2HkScaleSC_BGSGameScriptHandlePolicy;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptHandlePolicy;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptHandlePolicy;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptHandlePolicy()
{
	vBS2HkScaleSC_BGSGameScriptHandlePolicy = fBS2HkScaleSC_BGSGameScriptHandlePolicy;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptHandlePolicy = fBS2HkScaleSC_BGSGameScriptHandlePolicy;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptHandlePolicy = fBS2HkScaleSC_BGSGameScriptHandlePolicy;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptHandlePolicy

// @f4 0x142ad2980  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptHandlePolicy {
extern float fHk2BSScaleSC_BGSGameScriptHandlePolicy;
extern float vHk2BSScaleSC_BGSGameScriptHandlePolicy;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptHandlePolicy;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptHandlePolicy;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptHandlePolicy()
{
	vHk2BSScaleSC_BGSGameScriptHandlePolicy = fHk2BSScaleSC_BGSGameScriptHandlePolicy;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptHandlePolicy = fHk2BSScaleSC_BGSGameScriptHandlePolicy;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptHandlePolicy = fHk2BSScaleSC_BGSGameScriptHandlePolicy;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptHandlePolicy

// @f4 0x142bf6f30
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptHandlePolicy {
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptHandlePolicy

// @f4 0x142bf6fc0
namespace ns_atexit_GameScript_kPersistedInputLayers {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern int GameScript_PersistObject_data;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* GameScript_kPersistedInputLayers;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
int BSInputEnableLayer_DecRef(void*);

void atexit_GameScript_kPersistedInputLayers()
{
    Object* value7 = (Object*)GameScript_kPersistedInputLayers;
    if (GameScript_kPersistedInputLayers != 0)
    {
        Object* value6 = (Object*)GameScript_kPersistedInputLayers;
        if (GameScript_PersistObject_data != 0)
        {
            void* value = GameScript_kPersistedInputLayers;
            int value2 = GameScript_PersistObject_data;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value5;
            do
            {
                value5 = cur->m0;
                if (cur->m0 != 0 && BSInputEnableLayer_DecRef(cur->m0) == 0)
                {
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&GameScript_kPersistedInputLayers);
        GameScript_PersistObject_data = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&GameScript_PersistObject_data);
    BSTArrayHeapAllocator_dtor(&GameScript_kPersistedInputLayers);
}
}   // namespace ns_atexit_GameScript_kPersistedInputLayers

// @f4 0x142bf7080
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptHandlePolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptHandlePolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptHandlePolicy() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptHandlePolicy); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptHandlePolicy

// @f4 0x142bf7090
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptHandlePolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptHandlePolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptHandlePolicy() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptHandlePolicy); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptHandlePolicy

// @f4 0x142bf70a0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptHandlePolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptHandlePolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptHandlePolicy() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptHandlePolicy); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptHandlePolicy

// @f4 0x142bf70b0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptHandlePolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptHandlePolicy() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptHandlePolicy); }

// @f4 0x142bf70c0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptHandlePolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptHandlePolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptHandlePolicy() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptHandlePolicy); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptHandlePolicy

// @f4 0x142bf70d0
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptHandlePolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSGameScriptHandlePolicy;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptHandlePolicy() { BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptHandlePolicy); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptHandlePolicy
