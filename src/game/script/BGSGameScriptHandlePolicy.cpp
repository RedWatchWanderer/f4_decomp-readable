// Functions of game/script/BGSGameScriptHandlePolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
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

// @f4 0x1412e1cc0
namespace ns_lambda_3917b636_operator_call_BGSGameScriptHandlePolicy {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_operator_call_BGSGameScriptHandlePolicy(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper((char*)BSTSingletonSDMBase_pinstanceS_4 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSGameScriptHandlePolicy

// @f4 0x1412e1d10
namespace ns_lambda_4b841932_operator_call_BGSGameScriptHandlePolicy {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_operator_call_BGSGameScriptHandlePolicy(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSGameScriptHandlePolicy

// @f4 0x1412e1d60
namespace ns_lambda_4d1c0899_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_4d1c0899_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_lambda_4d1c0899_operator_call

// @f4 0x1412e1d90
namespace ns_lambda_4d1c0899_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_4d1c0899_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_lambda_4d1c0899_helper_func_cdecl

// @f4 0x1412e1dc0
namespace ns_GameScript_HandlePolicy_HandleIsType {
class BGSBaseAlias;
class BGSRefAlias;
class BGSRefCollectionAlias;
extern BGSBaseAlias *GameScript_GetAlias(unsigned short, unsigned);
extern const BGSBaseAlias *BGSLocAlias_IsLocAlias_TESQuest(const BGSBaseAlias *);
extern BGSRefCollectionAlias *BGSRefCollectionAlias_IsRefCollectionAlias_BGSRefCollectionAlias(BGSBaseAlias *);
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
    locationRefType = 5,
    activator = 0x1b,
    talkingActivator = 0x1c,
    flora = 0x29,
    furniture = 0x2a,
    miscItem = 0x23,
    key = 0x2f,
    constructibleObject = 0x8f,
    soulGem = 0x36,
    staticObject = 0x24,
    movableStatic = 0x26,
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
    bool matches = false;
    if (auiHandle != EmptyHandle()) {
        if (auiType == ~0u) {
            matches = true;
        } else {
            unsigned short kind = static_cast<unsigned short>(auiHandle >> 48);
            if (kind == 0) {
                unsigned short aliasID = static_cast<unsigned short>(auiHandle >> 32);
                bool hasAlias = aliasID != 0xffff;
                if (auiType != baseAlias) {
                    if (auiType == refAlias || auiType == locationAlias || auiType == refCollectionAlias) {
                        if (hasAlias) {
                            BGSBaseAlias *alias = GameScript_GetAlias(aliasID, static_cast<unsigned>(auiHandle));
                            if (alias) {
                                if (auiType == locationAlias)
                                    matches = BGSLocAlias_IsLocAlias_TESQuest(alias) != 0;
                                else if (auiType == refCollectionAlias)
                                    matches = BGSRefCollectionAlias_IsRefCollectionAlias_BGSRefCollectionAlias(alias) != 0;
                                else if (auiType == refAlias)
                                    matches = BGSRefAlias_IsRefAlias(alias) != 0;
                            }
                        }
                    } else if (auiType != activeEffect && auiType != inputEnableLayer) {
                        if (auiType == 0) {
                            matches = !hasAlias;
                        } else if (!hasAlias) {
                            int form = TESForm_GetFormTypeByNumericID(static_cast<unsigned>(auiHandle));
                            matches = static_cast<unsigned>(form) == auiType;
                            if (!matches) {
                                switch (auiType) {
                                case keyword: matches = form == locationRefType; break;
                                case activator: matches = form == talkingActivator || form == flora || form == furniture; break;
                                case miscItem: matches = form == key || form == constructibleObject || form == soulGem; break;
                                case staticObject: matches = form == movableStatic; break;
                                case reference: matches = TESObjectREFR_IsReferenceFormType(form); break;
                                }
                            }
                        }
                    }
                } else {
                    matches = hasAlias;
                }
            } else if (kind == 1) {
                matches = auiType == 0 || auiType == reference;
            } else if (kind == 2) {
                matches = auiType == activeEffect;
            } else if (kind == 3) {
                matches = auiType == inputEnableLayer;
            }
        }
    }
    return matches;
}
}   // namespace ns_GameScript_HandlePolicy_HandleIsType

// @f4 0x1412e2030
namespace ns_GameScript_HandlePolicy_GetHandleType {
// src: PC_PDB_2019 0x1412e2030

enum ENUM_FORM_ID {};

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
    uint16_t f18;
    uint8_t formType; // +0x1a
};

class TESQuest : public TESForm {
public:
    BGSBaseAlias* GetAlias(unsigned int auiAliasID) const;
};

namespace GameScript {

class HandlePolicy {
public:
    virtual ~HandlePolicy();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual uint64_t EmptyHandle() const; // +0x30 (6)

    bool GetHandleType(uint64_t aHandle, uint32_t& arTypeOut) const;
};

// src: PC_PDB_2019 0x1412e2030
bool HandlePolicy::GetHandleType(uint64_t aHandle, uint32_t& arTypeOut) const
{
    bool bValid = (aHandle != EmptyHandle());
    if (bValid) {
        uint16_t usUpper = static_cast<uint16_t>(aHandle >> 48);
        if (usUpper == 0) {
            uint16_t usAlias = static_cast<uint16_t>(aHandle >> 32);
            uint32_t uiFormID = static_cast<uint32_t>(aHandle);
            if (usAlias != 0xffff) {
                TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
                if (pForm && pForm->formType == 0x50) {
                    BGSBaseAlias* pAlias = static_cast<TESQuest*>(pForm)->GetAlias(usAlias);
                    if (pAlias) {
                        if (BGSLocAlias_IsLocAlias_TESQuest(pAlias)) {
                            arTypeOut = 0xa2;
                        } else if (BGSRefCollectionAlias::IsRefCollectionAlias(pAlias)) {
                            arTypeOut = 0xa5;
                        } else if (BGSRefAlias::IsRefAlias(pAlias)) {
                            arTypeOut = 0xa1;
                        } else {
                            bValid = false;
                        }
                    } else {
                        bValid = false;
                    }
                } else {
                    bValid = false;
                }
            } else {
                ENUM_FORM_ID eFormType = TESForm::GetFormTypeByNumericID(uiFormID);
                arTypeOut = eFormType;
                bValid = (eFormType != 0);
            }
        } else if (usUpper == 1) {
            arTypeOut = 0x40;
        } else if (usUpper == 2) {
            arTypeOut = 0xa3;
        } else if (usUpper == 3) {
            arTypeOut = 0xa4;
        } else {
            bValid = false;
        }
    }
    return bValid;
}

} // namespace GameScript
}   // namespace ns_GameScript_HandlePolicy_GetHandleType

// @f4 0x1412e2150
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

// src: PC_PDB_2019 0x141b20ae0 (IsLayerInUse)
class BSInputEnableManager
{
public:
    bool IsLayerInUse(unsigned int auiLayerID);
};

extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_20;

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
    bool bLoaded = (auiHandle == EmptyHandle());
    if (!bLoaded)
    {
        unsigned short usType = static_cast<unsigned short>(auiHandle >> 48);
        if (usType == 0)
        {
            unsigned short usAliasID = static_cast<unsigned short>(auiHandle >> 32);
            unsigned int uiFormID = static_cast<unsigned int>(auiHandle);
            if (usAliasID == 0xFFFF)
            {
                TESForm* pForm = TESForm_GetFormByNumericID(uiFormID);
                bLoaded = pForm && !IsFormStillLoading(pForm);
            }
            else
            {
                TESForm* pForm = TESForm_GetFormByNumericID(uiFormID);
                BGSBaseAlias* pAlias = 0;
                if (pForm && pForm->cFormType == 0x50)
                {
                    pAlias = static_cast<TESQuest*>(pForm)->GetAlias(usAliasID);
                }
                bLoaded = pAlias && !IsFormStillLoading(pAlias->pOwningQuest);
            }
        }
        else if (usType == 1)
        {
            TESObjectREFR* pRefr = GetInventoryObjectRefr(
                static_cast<unsigned short>(auiHandle >> 32),
                static_cast<unsigned int>(auiHandle));
            bLoaded = pRefr && !IsFormStillLoading(pRefr);
        }
        else if (usType == 2)
        {
            TESForm* pForm = TESForm_GetFormByNumericID(static_cast<unsigned int>(auiHandle));
            bLoaded = pForm && !IsFormStillLoading(pForm);
        }
        else if (usType == 3)
        {
            bLoaded = BSTSingletonSDMBase_pinstanceS_20->IsLayerInUse(static_cast<unsigned int>(auiHandle));
        }
    }
    return bLoaded;
}
}   // namespace ns_GameScript_HandlePolicy_IsHandleLoaded

// @f4 0x1412e2240
namespace ns_GameScript_HandlePolicy_IsHandleObjectAvailable {
extern unsigned char BSTSingletonSDMBase_pinstanceS_20[];
__int64 TESForm_GetFormByNumericID(int);
__int64 TESQuest_GetAlias_u_int(__int64, int);
__int64 GameScript_GetInventoryObjectBase(__int64, __int64);
unsigned char BSInputEnableManager_IsLayerInUse(__int64, __int64);

unsigned char GameScript_HandlePolicy_IsHandleObjectAvailable(__int64 a0, __int64 a1)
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
    __int64 v1044;
    unsigned char v1054;
    __int64 v1061;
    unsigned char v1070;
    unsigned int v1071;
    __int64 v1076;
    unsigned char v1085;
    __int64 v1086;
    unsigned char v1087;
    unsigned char t20;
    v1003 = (__int64)((__int64)(a1));
    v1004 = (__int64)((unsigned __int64)(v1003) >> (unsigned char)48);
    if ((unsigned short)(v1004) == (unsigned short)0) {
        v1005 = (__int64)((__int64)(a1));
        v1006 = (unsigned int)((int)65535);
        v1007 = (__int64)((unsigned __int64)(v1005) >> (unsigned char)32);
        v1008 = (unsigned int)((unsigned int)(a1));
        if ((unsigned short)(v1007) != (unsigned short)(v1006)) {
            v1009 = (unsigned int)((unsigned int)0);
            v1014 = (__int64)TESForm_GetFormByNumericID((int)((int)(v1008)));
            if (v1014 != (__int64)0) {
                if ((unsigned char)*(unsigned char*)((char*)(v1014) + 26) == (unsigned char)80) {
                    v1023 = (unsigned int)((unsigned short)(v1007));
                    v1024 = (__int64)(v1014);
                    v1014 = (__int64)TESQuest_GetAlias_u_int((__int64)(v1024), (int)((int)(v1023)));
                    v1009 = (__int64)(v1014);
                }
            }
            v1039 = (unsigned char)(v1009 != (__int64)0);
            return (unsigned char)(v1039);
        }
        v1044 = (__int64)TESForm_GetFormByNumericID((int)((int)(v1008)));
        v1054 = (unsigned char)(v1044 != (__int64)0);
        return (unsigned char)(v1054);
    }
    if ((unsigned short)(v1004) == (unsigned short)1) {
        v1061 = (__int64)GameScript_GetInventoryObjectBase((__int64)((unsigned __int64)(a1) >> (unsigned char)32), (__int64)(a1));
        v1070 = (unsigned char)(v1061 != (__int64)0);
        return (unsigned char)(v1070);
    }
    if ((unsigned short)(v1004) == (unsigned short)2) {
        v1071 = (unsigned int)((unsigned int)(a1));
        v1076 = (__int64)TESForm_GetFormByNumericID((int)((int)(v1071)));
        v1085 = (unsigned char)(v1076 != (__int64)0);
        return (unsigned char)(v1085);
    }
    if ((unsigned short)(v1004) == (unsigned short)3) {
        v1086 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_20));
        t20 = (unsigned char)BSInputEnableManager_IsLayerInUse((__int64)(v1086), (__int64)((__int64)(a1)));
        return (unsigned char)(t20);
    }
    v1087 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1087);
}
}   // namespace ns_GameScript_HandlePolicy_IsHandleObjectAvailable

// @f4 0x1412e2310
namespace ns_GameScript_HandlePolicy_ShouldAttemptToCleanHandle {
// GameScript::HandlePolicy, virtual function slot 5.  src: RTTI (GameScript::HandlePolicy vftable)

extern void* BSTSingletonSDMBase_pinstanceS_17;
bool TESDataHandler_IsFormIDCreated(void* a1, uint64_t a2);

struct GameScript {
    bool HandlePolicy(uint64_t a2);
};

bool GameScript::HandlePolicy(uint64_t a2) {
    uint16_t policy = static_cast<uint16_t>(a2 >> 48);
    return policy == 1 || (policy == 0 && TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_17, a2));
}
}   // namespace ns_GameScript_HandlePolicy_ShouldAttemptToCleanHandle

// @f4 0x1412e2350
namespace ns_GameScript_HandlePolicy_EmptyHandle {
// Returns the constant.
uint64_t GameScript_HandlePolicy_EmptyHandle()
{
    return 0xffff00000000ULL;
}
}   // namespace ns_GameScript_HandlePolicy_EmptyHandle

// @f4 0x1412e2630
namespace ns_GameScript_HandlePolicy_HasParent {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_HandlePolicy_HasParent(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    (*reinterpret_cast<void (***)(char*, uint32_t, void*)>(p0))[1](p0, 0x40, p1);
}
}   // namespace ns_GameScript_HandlePolicy_HasParent

// @f4 0x1412e2730
namespace ns_GameScript_HandlePolicy_GetHandleScriptsMovedFrom {
class DispatchInterface_10 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t GameScript_GetInventoryObjectRefr(uint64_t, uint32_t);

uint64_t GameScript_HandlePolicy_GetHandleScriptsMovedFrom(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_10*>(arg1)->Invoke();
    if (!(static_cast<uint32_t>((arg2 >> 0x30)) != 1)) {
        const uint64_t callResult2 = GameScript_GetInventoryObjectRefr((arg2 >> 0x20), static_cast<uint32_t>(arg2));
        if (!(callResult2 == 0)) {
            const uint32_t value4 = *reinterpret_cast<const uint32_t*>(callResult2 + 0x14);
            return (static_cast<uint64_t>(value4) | 0xffff00000000ULL);
        }
        return callResult1;
    }
    return callResult1;
}
}   // namespace ns_GameScript_HandlePolicy_GetHandleScriptsMovedFrom

// @f4 0x1412e2e10
namespace ns_GameScript_HandlePolicy_ReleaseHandle {
typedef unsigned __int64 Handle;
struct Overwrite {};
extern void BSSpinLock_Lock(BSSpinLock *, const char *);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned *, Handle, unsigned);
extern __declspec(thread) unsigned etMemContextS_2;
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
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&code, key, 0);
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
extern bool BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_2(Flags *, Flags::Entry *, unsigned, const Handle &,
                          const bool &, const Overwrite &);
extern void BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy(Counts *);
extern void BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy_2(Flags *);
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS_2) {
    etMemContextS_2 = category;
  }
  void restore() { etMemContextS_2 = previous; }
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
  BSSpinLock lock;
  HandleMap<Counts> persistRefCount;
  HandleMap<Flags> queuedPromotes;
  void ReleaseHandle(Handle key);
};
} // namespace GameScript
// src: RTTI and modding community, HandlePolicy virtual slot 14
void GameScript::HandlePolicy::ReleaseHandle(Handle key) {
  const Handle lookupKey = key;
  ScopedLock locker(this->lock);
  unsigned count;
  Counts &counts = persistRefCount.table;
  if (counts.lookup(lookupKey, count) && count) {
    MemoryContext context(18);
    if (count != 1 && count != ~0u) {
      --count;
      unsigned hash = counts.hash(lookupKey);
      Overwrite overwrite;
      while (
          !BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy(&counts, counts.entries, hash, key, count, overwrite))
        BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy(&counts);
    } else {
      Flags &flags = queuedPromotes.table;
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
            !BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_2(&flags, flags.entries, hash, key, value, overwrite))
          BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy_2(&flags);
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

// @f4 0x1412e31e0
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
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57();
    virtual const char* GetEditorName();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint64_t unk08;
    uint32_t uiFlags;
    uint32_t uiFormID;
    uint16_t unk18;
    uint8_t ucFormType;
};

class TESQuest : public TESForm {
};

struct TopicParent : public TESForm {
    char unk20[0x20];
    TESQuest* pQuest;

    bool TestBoolFlag(uint32_t auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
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

class BSInputEnableLayer {
public:
    uint32_t DecRef() throw();

    uint32_t uiLayerID;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

template <class T, class R>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* pHeld = pObject;
        if (pHeld && pHeld->DecRef() == 0) {
            MemoryManager::Instance().Deallocate(pHeld, false);
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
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

extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_20;

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...) throw();


struct MemoryContextScope {
    uint32_t uiPrevious;

    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) {
        etMemContextS_2 = auiContext;
    }
    ~MemoryContextScope() {
        etMemContextS_2 = uiPrevious;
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
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual uint64_t EmptyHandle() const;
    virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void* GetObjectForHandle(uint32_t auiType, uint64_t auiHandle) const;
    virtual void V13(); virtual void V14();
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
                TESForm* pForm = (TESForm*)GetObjectForHandle(0, auiHandle);
                if (pForm) {
                    if (pForm->ucFormType == 0x4f) {
                        pQuest = ((TopicInfo*)pForm)->GetQuest();
                        if (pQuest) {
                            CopyName(snameBuffer, pQuest->GetEditorName());
                            FormatTextBuffer(sbuffer, 0x104, "topic info %08X on quest %s (%08X)", pForm->uiFormID, snameBuffer, pQuest->uiFormID);
                        } else {
                            FormatTextBuffer(sbuffer, 0x104, "topic info %08X on <nullptr quest>", pForm->uiFormID);
                        }
                    } else {
                        CopyName(snameBuffer, pForm->GetEditorName());
                        FormatTextBuffer(sbuffer, 0x104, "%s (%08X)", snameBuffer, pForm->uiFormID);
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
                        FormatTextBuffer(sbuffer, 0x104, "alias %s on quest %s (%08X)", snameBuffer, squestNameBuffer, pAlias->pQuest->uiFormID);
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
                    FormatTextBuffer(sbuffer, 0x104, "<nullptr alias> (%hu) on %squest %s (%08X)", usAlias, pQuest->ucFormType == 0x50 ? "" : "NON-", pName, (uint32_t)auiHandle);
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
                FormatTextBuffer(sbuffer, 0x104, "Item %hu in container %s (%08X)", usItem, snameBuffer, pQuest->uiFormID);
            } else {
                FormatTextBuffer(sbuffer, 0x104, "Item %hu in <nullptr container> (%08X)", usItem, (uint32_t)auiHandle);
            }
        } else if (usType == 2) {
            uint16_t usEffect = (uint16_t)(auiHandle >> 32);
            pQuest = TESForm::GetFormByNumericID((uint32_t)auiHandle);
            if (pQuest) {
                CopyName(snameBuffer, pQuest->GetEditorName());
                FormatTextBuffer(sbuffer, 0x104, "Active effect %hu on %s (%08X)", usEffect, snameBuffer, pQuest->uiFormID);
            } else {
                FormatTextBuffer(sbuffer, 0x104, "Active effect %hu on <nullptr actor> (%08X)", usEffect, (uint32_t)auiHandle);
            }
        } else if (usType == 3) {
            BSTSmartPointer<BSInputEnableLayer> penableLayer;
            if (BSTSingletonSDMBase_pinstanceS_20->GetLayer((uint32_t)auiHandle, penableLayer) && penableLayer != 0) {
                BSFixedString sdebugName;
                BSTSingletonSDMBase_pinstanceS_20->GetLayerDebugName(penableLayer->uiLayerID, sdebugName);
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

// @f4 0x1412e3720
namespace ns_GameScript_HandlePolicy_GetHandleForFormID {
extern "C" uint64_t GameScript_HandlePolicy_GetHandleForFormID(uint32_t ecx)
{
    uint64_t result = static_cast<uint64_t>(ecx);
    uint64_t mask = 0xffff00000000;

    return result | mask;
}
}   // namespace ns_GameScript_HandlePolicy_GetHandleForFormID

// @f4 0x1412e3740
namespace ns_GameScript_HandlePolicy_GetHandleForAliasID {
// Reasoned: packs a 16-bit high part and a 32-bit low part into a 64-bit key.
uint64_t GameScript_HandlePolicy_GetHandleForAliasID(uint16_t high, uint32_t low)
{
    return ((uint64_t)high << 32) | low;
}
}   // namespace ns_GameScript_HandlePolicy_GetHandleForAliasID

// @f4 0x1412e3760
namespace ns_GameScript_HandlePolicy_GetHandleForInventoryID {
extern "C" uint64_t GameScript_HandlePolicy_GetHandleForInventoryID(uint16_t cx, uint32_t edx)
{
    uint64_t low = static_cast<uint64_t>(edx);
    uint64_t high = static_cast<uint64_t>(cx) << 32;

    uint64_t combined = high | low;
    uint64_t mask = 0x1000000000000ULL;

    return combined | mask;
}
}   // namespace ns_GameScript_HandlePolicy_GetHandleForInventoryID

// @f4 0x1412e3780
namespace ns_GameScript_HandlePolicy_GetHandleForActiveEffectID {
extern "C" uint64_t GameScript_HandlePolicy_GetHandleForActiveEffectID(uint16_t cx, uint32_t edx)
{
    uint64_t low = static_cast<uint64_t>(edx);
    uint64_t high = static_cast<uint64_t>(cx) << 32;

    uint64_t combined = low | high;
    uint64_t mask = 0x2000000000000ULL;

    return combined | mask;
}
}   // namespace ns_GameScript_HandlePolicy_GetHandleForActiveEffectID

// @f4 0x1412e37a0
namespace ns_GameScript_HandlePolicy_GetHandleForInputEnableLayerID {
extern "C" uint64_t GameScript_HandlePolicy_GetHandleForInputEnableLayerID(uint32_t ecx)
{
    uint64_t result = static_cast<uint64_t>(ecx);
    uint64_t mask = 0x3000000000000;

    return result | mask;
}
}   // namespace ns_GameScript_HandlePolicy_GetHandleForInputEnableLayerID

// @f4 0x1412e4290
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
    BSAutoLock<BSSpinLock> lock(RemapLock);
    ChangedFormIDs.GetAt(aSavedFormID, aSavedFormID);
    return aSavedFormID;
}
}
}   // namespace ns_GameScript_HandlePolicy_GetSaveRemappedFormID

// @f4 0x1412e4360
namespace ns_GameScript_HandlePolicy_DropSaveLoadRemapData {
// GameScript_HandlePolicy_DropSaveLoadRemapData: clears a lock-guarded hash table while a per-thread allocator context is switched to 0x12.
// Layout read from the code: spin lock at +0x70, hash table of 16-byte entries from +0x84.

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();
void BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(void* key, void* value) throw();

// Per-thread memory context id, swapped for the duration of the clear.
extern __declspec(thread) uint32_t etMemContextS_2;

struct HashEntry {
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct TableOwner {
    uint8_t pad00[0x70];
    BSSpinLock lock;
    uint8_t pad78[0x0C];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint8_t pad90[0x10];
    HashEntry* entries;

    void GameScript_HandlePolicy_DropSaveLoadRemapData();
};

struct MemoryContextScope {
    uint32_t saved;
    explicit MemoryContextScope(uint32_t id) : saved(etMemContextS_2) { etMemContextS_2 = id; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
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

void TableOwner::GameScript_HandlePolicy_DropSaveLoadRemapData()
{
    MemoryContextScope context(0x12);
    SpinLockGuard guard(&lock);
    HashEntry* entry = entries;
    if (entry) {
        for (uint32_t left = capacity; left; ) {
            --left;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    freeOffset = capacity;
}
}   // namespace ns_GameScript_HandlePolicy_DropSaveLoadRemapData

// @f4 0x1412e4490
namespace ns_GameScript_BaseHandleReaderWriter_GetHandleVersion {
// Returns the fixed value 0x2; what the value means is not known yet.
int GameScript_BaseHandleReaderWriter_GetHandleVersion()
{
    return 0x2;
}
}   // namespace ns_GameScript_BaseHandleReaderWriter_GetHandleVersion

// @f4 0x1412e44a0
namespace ns_GameScript_BaseHandleReaderWriter_WriteHandle {
struct WriteBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t* current;
};

struct RecordStream
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int unk28(uint32_t size, uint16_t* data);

    uint64_t unk08_;
    WriteBuffer* buffer;
    uint8_t direct;
};

struct RecordHandler
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual bool unk28(RecordStream* stream, uint32_t code);
};

int BSStorage_PrepareStreamBuffer(RecordStream* stream, int size);
int BSStorage_Write_unsigned_int(RecordStream* stream, uint32_t code);

static __forceinline bool writeWord(RecordStream* stream, uint16_t word)
{
    if (stream->direct != 0 && stream->buffer != 0)
    {
        if (BSStorage_PrepareStreamBuffer(stream, 2) != 0)
            return false;
        WriteBuffer* buffer = stream->buffer;
        uint16_t value = word;
        *buffer->current = value;
        ++buffer->current;
        return true;
    }
    if (stream->unk28(2, &word) != 0)
        return false;
    return true;
}

bool GameScript_BaseHandleReaderWriter_WriteHandle(RecordHandler* handler, RecordStream* stream, uint64_t packed)
{
    uint16_t kind = (uint16_t)(packed >> 48);
    uint16_t sub = 0;
    uint32_t code = 0;
    bool flag = true;

    if (kind == 0)
    {
        sub = (uint16_t)(packed >> 32);
        code = (uint32_t)packed;
    }
    else if (kind == 1)
    {
        sub = (uint16_t)(packed >> 32);
        code = (uint32_t)packed;
    }
    else if (kind == 2)
    {
        sub = (uint16_t)(packed >> 32);
        code = (uint32_t)packed;
    }
    else if (kind == 3)
    {
        flag = false;
        code = (uint32_t)packed;
    }

    bool ok = writeWord(stream, kind) && writeWord(stream, sub);

    if (flag)
    {
        if (ok && handler->unk28(stream, code))
            return true;
        return false;
    }
    if (ok && BSStorage_Write_unsigned_int(stream, code) == 0)
        return true;
    return false;
}
}   // namespace ns_GameScript_BaseHandleReaderWriter_WriteHandle

// @f4 0x1412e4600
namespace ns_GameScript_BaseHandleReaderWriter_ReadHandle {
struct Cls {
    void* vtable;
    void* unk08;
};

extern "C" bool GameScript_BaseHandleReaderWriter_ReadHandle(Cls* self, void* arg2, void** out)
{
    void* rcx = self->unk08;
    void** vtbl = *reinterpret_cast<void***>(rcx);
    void* rsi = reinterpret_cast<void*(*)(void*)>(vtbl[6])(rcx);
    void** selfVtbl = *reinterpret_cast<void***>(self);
    void* local = rsi;
    bool bl = reinterpret_cast<bool(*)(void*, void*, void**)>(selfVtbl[4])(self, arg2, &local);
    void* rcx2 = self->unk08;
    void** vtbl2 = *reinterpret_cast<void***>(rcx2);
    void* rax = reinterpret_cast<void*(*)(void*, void*)>(vtbl2[11])(rcx2, local);
    *out = rax;
    if (rax == rsi) {
        *out = local;
    }
    return bl;
}
}   // namespace ns_GameScript_BaseHandleReaderWriter_ReadHandle

// @f4 0x1412e4690
namespace ns_GameScript_BaseHandleReaderWriter_ReadHandleNoRemap {
class BSIntrusiveRefCounted {
public:
    volatile uint32_t uiRefCount;
};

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
    uint16_t usType = 0;
    uint16_t usSecondaryID = 0;
    uint32_t primaryID = 0;
    bool bResult = ReadValue(aStorage, usType);
    const bool bIsHandle = usType != 3;
    bResult = bResult && ReadValue(aStorage, usSecondaryID);
    if (bIsHandle)
        bResult = bResult && ReadFormID(aStorage, primaryID);
    else
        bResult = bResult && ReadValue(aStorage, primaryID);
    if (bResult) {
        if (usType == 1)
            arObjHandle = primaryID | ((uint64_t)usSecondaryID << 32) | 0x1000000000000ULL;
        else if (usType == 2)
            arObjHandle = primaryID | ((uint64_t)usSecondaryID << 32) | 0x2000000000000ULL;
        else if (usType == 0)
            arObjHandle = primaryID | ((uint64_t)usSecondaryID << 32);
        else if (usType == 3)
            arObjHandle = primaryID | 0x3000000000000ULL;
    } else {
        arObjHandle = TheHandlePolicy.EmptyHandle();
    }
    return bResult;
}
}   // namespace ns_GameScript_BaseHandleReaderWriter_ReadHandleNoRemap

// @f4 0x1412e4830
namespace ns_GameScript_DataFileHandleReaderWriter_ctor {
extern char GameScript_DataFileHandleReaderWriter_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* GameScript_DataFileHandleReaderWriter_ctor(char* p0, char* p1, char* p2)
{
    *reinterpret_cast<char**>((p0 + 0x8)) = p2;
    *reinterpret_cast<char**>((p0 + 0x10)) = p1;
    *reinterpret_cast<char**>(p0) = GameScript_DataFileHandleReaderWriter_vftable;
    return p0;
}
}   // namespace ns_GameScript_DataFileHandleReaderWriter_ctor

// @f4 0x1412e4850
namespace ns_GameScript_DataFileHandleReaderWriter_WriteFormID {
struct BSIntrusiveRefCounted
{
    mutable unsigned int refCount;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
        void* data;
    };
};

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
        if (useStreamBuffer && streamBuffer) {
            result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess)
                streamBuffer->Write(value);
        } else {
            result = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&value));
        }
        return result;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t size);
    std::unique_ptr<BSStorageDefs::StreamBuffer> streamBuffer;
    bool useStreamBuffer;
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
    bool DataFileHandleReaderWriter::WriteFormID(BSStorage& storage, unsigned int formID) const
    {
        return storage.Write(formID) == BSStorageDefs::kSuccess;
    }
}
}   // namespace ns_GameScript_DataFileHandleReaderWriter_WriteFormID

// @f4 0x1412e48d0
namespace ns_GameScript_DataFileHandleReaderWriter_ReadFormID {
// GameScript::DataFileHandleReaderWriter::ReadFormID  // src: PDB 1.10.155

struct TESFile;  // src: PDB 1.10.155

void TESForm_AddCompileIndex(unsigned int* auiID, TESFile* aFile);  // TESForm::AddCompileIndex  // src: PDB 1.10.155

namespace BSStorageDefs {
enum ErrorCode : int  // src: PDB 1.10.155
{
    ERROR_NONE = 0,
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
    if (status == BSStorageDefs::ERROR_NONE)
        *aruiFormID = formID;
    bool success = (status == BSStorageDefs::ERROR_NONE);
    if (success)
        TESForm_AddCompileIndex(aruiFormID, rkDestFile);
    else
        *aruiFormID = 0;
    return success;
}
}   // namespace ns_GameScript_DataFileHandleReaderWriter_ReadFormID

// @f4 0x1412e4950
namespace ns_GameScript_SaveFileHandleReaderWriter_ctor {
struct Obj {
    void* m_vt;
    void* m_arg;
};

extern "C" char GameScript_SaveFileHandleReaderWriter_vftable;
Obj* GameScript_SaveFileHandleReaderWriter_ctor(Obj* self, void* v) { self->m_arg = v; self->m_vt = &GameScript_SaveFileHandleReaderWriter_vftable; return self; }
}   // namespace ns_GameScript_SaveFileHandleReaderWriter_ctor

// @f4 0x1412e4970
namespace ns_GameScript_SaveFileHandleReaderWriter_WriteFormID {
void GameScript_WriteFormIDToSave(void* handle, unsigned int value);

// Forwards the handle and value to the shared writer helper.
struct SaveFileHandleReaderWriter
{
    virtual void WriteFormID(void* handle, unsigned int value);
};

void SaveFileHandleReaderWriter::WriteFormID(void* handle, unsigned int value)
{
    GameScript_WriteFormIDToSave(handle, value);
}
}   // namespace ns_GameScript_SaveFileHandleReaderWriter_WriteFormID

// @f4 0x1412e4990
namespace ns_GameScript_SaveFileHandleReaderWriter_ReadFormID {
void GameScript_ReadFormIDFromSaveNoRemap(void*, void*, void*);

void GameScript_SaveFileHandleReaderWriter_ReadFormID(void* apArg1, void* apArg2, void* apArg3)
{
    GameScript_ReadFormIDFromSaveNoRemap(apArg2, apArg3, apArg3);
}
}   // namespace ns_GameScript_SaveFileHandleReaderWriter_ReadFormID

// @f4 0x1412e49b0
namespace ns_GameScript_GetType {
// src: REASONED extracts the most significant 16 bits of a 64-bit value.
uint16_t ReadHighWordOfQword(uint64_t value) {
    return static_cast<uint16_t>(value >> 48);
}
}   // namespace ns_GameScript_GetType

// @f4 0x1412e49c0
namespace ns_GameScript_HandleIsAliasOrForm {
// src: reasoned - checks whether the upper sixteen bits are zero.
bool HasZeroUpperWord(unsigned __int64 value)
{
    return static_cast<unsigned int>(value >> 48) == 0;
}
}   // namespace ns_GameScript_HandleIsAliasOrForm

// @f4 0x1412e49d0
namespace ns_GameScript_HandleIsInventoryID {
// A 64-bit value whose top 16 bits carry a kind tag: whether the tag is 1.
bool GameScript_HandleIsInventoryID(unsigned __int64 a_value)
{
	return (unsigned int)(a_value >> 48) == 1;
}
}   // namespace ns_GameScript_HandleIsInventoryID

// @f4 0x1412e49f0
namespace ns_GameScript_HandleIsActiveEffectID {
// A 64-bit value whose top 16 bits carry a kind tag: whether the tag is 2.
bool GameScript_HandleIsActiveEffectID(unsigned __int64 a_value)
{
	return (unsigned int)(a_value >> 48) == 2;
}
}   // namespace ns_GameScript_HandleIsActiveEffectID

// @f4 0x1412e4a10
namespace ns_GameScript_HandleIsInputEnableLayerID {
// A 64-bit value whose top 16 bits carry a kind tag: whether the tag is 3.
bool GameScript_HandleIsInputEnableLayerID(unsigned __int64 a_value)
{
	return (unsigned int)(a_value >> 48) == 3;
}
}   // namespace ns_GameScript_HandleIsInputEnableLayerID

// @f4 0x1412e4a30
namespace ns_GameScript_GetAliasID {
// Reasoned: bits 32-47 of a 64-bit handle whose top 16 bits are clear, else 0xFFFF.
uint16_t GameScript_GetAliasID(uint64_t handle)
{
    uint16_t result = 0xFFFF;
    if ((uint32_t)(handle >> 48) == 0)
        result = (uint16_t)(handle >> 32);
    return result;
}
}   // namespace ns_GameScript_GetAliasID

// @f4 0x1412e4a60
namespace ns_GameScript_GetFormID {
// Reasoned: the low 32 bits of a 64-bit handle when its top 16 bits are clear, else 0.
uint32_t GameScript_GetFormID(uint64_t handle)
{
    return (uint32_t)(handle >> 48) == 0 ? (uint32_t)handle : 0;
}
}   // namespace ns_GameScript_GetFormID

// @f4 0x1412e4a80
namespace ns_GameScript_GetUniqueInventoryID {
// Reasoned: bits 32-47 of a 64-bit handle whose top 16 bits are 1, else 0.
uint16_t GameScript_GetUniqueInventoryID(uint64_t handle)
{
    uint16_t result = 0;
    if ((uint32_t)(handle >> 48) == 1)
        result = (uint16_t)(handle >> 32);
    return result;
}
}   // namespace ns_GameScript_GetUniqueInventoryID

// @f4 0x1412e4aa0
namespace ns_GameScript_GetContainerID {
// Reasoned: the low 32 bits of a 64-bit handle whose top 16 bits are 1, else 0.
uint32_t GameScript_GetContainerID(uint64_t handle)
{
    return (uint32_t)(handle >> 48) == 1 ? (uint32_t)handle : 0;
}
}   // namespace ns_GameScript_GetContainerID

// @f4 0x1412e4ac0
namespace ns_GameScript_GetActiveEffectID {
// Reasoned: bits 32-47 of a 64-bit handle whose top 16 bits are 2, else 0.
uint16_t GameScript_GetActiveEffectID(uint64_t handle)
{
    uint16_t result = 0;
    if ((uint32_t)(handle >> 48) == 2)
        result = (uint16_t)(handle >> 32);
    return result;
}
}   // namespace ns_GameScript_GetActiveEffectID

// @f4 0x1412e4ae0
namespace ns_GameScript_GetEffectTargetID {
// Reasoned: the low 32 bits of a 64-bit handle whose top 16 bits are 2, else 0.
uint32_t GameScript_GetEffectTargetID(uint64_t handle)
{
    return (uint32_t)(handle >> 48) == 2 ? (uint32_t)handle : 0;
}
}   // namespace ns_GameScript_GetEffectTargetID

// @f4 0x1412e4b00
namespace ns_GameScript_GetInputEnableLayerID {
uint32_t GameScript_GetInputEnableLayerID(uint64_t value)
{
    uint32_t tag = (uint32_t)(value >> 48);
    return tag == 3 ? (uint32_t)value : 0xFFFFFFFF;
}
}   // namespace ns_GameScript_GetInputEnableLayerID

// @f4 0x1412e4b20
namespace ns_GameScript_GetAlias {
struct Result0;

struct Result0
{
	char pad00[0x1a];
	unsigned char u1a;
};

Result0* TESForm_GetFormByNumericID(unsigned int);
unsigned int TESQuest_GetAlias_u_int(Result0*, unsigned int);

unsigned int GameScript_GetAlias(unsigned short auiArg0, unsigned int auiArg1)
{
	Result0* r0 = TESForm_GetFormByNumericID((unsigned int)auiArg1);
	Result0* v0 = r0;
	if (v0)
	{
	if (v0->u1a == 0x50)
	{
	if ((unsigned short)((unsigned short)auiArg0) != 0xffff)
	{
	return TESQuest_GetAlias_u_int(v0, (unsigned short)((unsigned short)auiArg0));

	}
	}
	}
	return 0;
}
}   // namespace ns_GameScript_GetAlias

// @f4 0x1412e4b70
namespace ns_GameScript_FindBaseObjVisitor_operator_call_BGSInventoryItem {
// The object holding the two pointers.  src: reasoned name
struct Object {
    void* field0;   // +0x00
    void* field8;   // +0x08
};

// The source argument whose first pointer is stored.  src: reasoned name
struct Arg {
    void* field0;   // +0x00
};

extern "C" void BGSInventoryItem_ForEachExtraList_GameScript_FindBaseObjVisitor(Arg* arg, Object* self);

// Stores the argument's pointer and reports whether the object's own is clear.
// src: reasoned name
bool GameScript_FindBaseObjVisitor_operator_call_BGSInventoryItem(Object* self, Arg* arg)
{
    self->field8 = arg->field0;
    BGSInventoryItem_ForEachExtraList_GameScript_FindBaseObjVisitor(arg, self);
    return self->field0 == NULL;
}
}   // namespace ns_GameScript_FindBaseObjVisitor_operator_call_BGSInventoryItem

// @f4 0x1412e4bb0
namespace ns_GameScript_FindBaseObjVisitor_operator_call_ExtraDataList {
extern "C" void ExtraDataList_GetUniqueID(void* self, uint16_t* out16, uint32_t* out32);

struct Cls {
    void* ptr00;
    void* ptr08;
    uint16_t u16_10;
    uint8_t unk12[6];
};

extern "C" uint32_t GameScript_FindBaseObjVisitor_operator_call_ExtraDataList(Cls* self, void* arg)
{
    uint16_t local30 = 0;
    uint32_t local40 = 0;
    uint32_t edi = 0;
    ExtraDataList_GetUniqueID(arg, &local30, &local40);
    if (local30 == self->u16_10) {
        self->ptr00 = self->ptr08;
    }
    uint8_t dil = (self->ptr00 == nullptr) ? 1 : 0;
    return dil;
}
}   // namespace ns_GameScript_FindBaseObjVisitor_operator_call_ExtraDataList

// @f4 0x1412e4c10
namespace ns_GameScript_GetInventoryObjectBase {
struct ResultPair {
    void* object;
    void* field8;
    uint16_t field10;
};

struct ResultArg {
    void* value;
    ResultPair* result;
};

void* TESForm_GetFormByNumericID(uint32_t formId);
void* TESObjectREFR_HasContainer(void* object);
void* BGSInventoryItem_GetScratchItem();
void BSTArray_ForEach_GameScript_FindBaseObjVisitor(void* object, ResultPair* result);
void TESContainer_ForEachContainerObject_lambda_2cbcd039(void* object, ResultArg* arg);
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

void* GameScript_GetInventoryObjectBase(uint16_t arg0, uint32_t arg1)
{
    void* ret = 0;
    void* object = TESForm_GetFormByNumericID(arg1);
    if (object != 0) {
        void* vresult = (*(void* (**)(void*))((char*)*(void**)object + 0x198))(object);
        if (vresult != 0) {
            ResultPair result;
            result.object = ret;
            result.field8 = ret;
            result.field10 = arg0;

            void* fieldF8 = *(void**)((char*)vresult + 0xf8);
            if (fieldF8 != 0) {
                BSSpinLock* lock = (BSSpinLock*)((char*)fieldF8 + 0x78);
                BSReadWriteLock_LockForRead(lock);
                BSTArray_ForEach_GameScript_FindBaseObjVisitor((char*)fieldF8 + 0x58, &result);
                if (lock != 0) {
                    BSReadWriteLock_UnlockRead(lock);
                }
            } else {
                void* allocator = TESObjectREFR_HasContainer(vresult);
                if (allocator != 0) {
                    ResultArg arg;
                    arg.value = BGSInventoryItem_GetScratchItem();
                    arg.result = &result;
                    TESContainer_ForEachContainerObject_lambda_2cbcd039(allocator, &arg);
                }
            }

            ret = result.object;
        }
    }

    return ret;
}
}   // namespace ns_GameScript_GetInventoryObjectBase

// @f4 0x1412e4f40
namespace ns_GameScript_FindInputLayerByID {
struct TargetStruct
{
    uint32_t unk00;
};

extern "C" bool GameScript_FindInputLayerByID(TargetStruct* self, uint32_t val)
{
    TargetStruct* target = *(TargetStruct**)self;
    if (target != nullptr)
    {
        if (target->unk00 == val)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_GameScript_FindInputLayerByID

// @f4 0x1412e52f0
namespace ns_lambda_335b3efe_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_335b3efe_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_335b3efe_operator_call

// @f4 0x1412e5370
namespace ns_lambda_6c02b690_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6c02b690_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_6c02b690_operator_call

// @f4 0x1412e53f0
namespace ns_lambda_aa27b36b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_aa27b36b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_aa27b36b_operator_call

// @f4 0x1412e5480
namespace ns_lambda_e292e621_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_e292e621_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_e292e621_operator_call

// @f4 0x1412e54a0
namespace ns_lambda_e292e621_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_e292e621_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_e292e621_helper_func_cdecl

// @f4 0x1412e54f0
namespace ns_lambda_f509fee2_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f509fee2_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_f509fee2_operator_call

// @f4 0x1412e5540
namespace ns_lambda_f509fee2_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f509fee2_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_f509fee2_helper_func_cdecl

// @f4 0x1412e55a0
namespace ns_lambda_8622111f_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8622111f_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_8622111f_operator_call

// @f4 0x1412e55f0
namespace ns_lambda_8622111f_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8622111f_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_8622111f_helper_func_cdecl

// @f4 0x1412e5670
namespace ns_lambda_2cbcd039_operator_call {
typedef uint64_t code_t(...);

uint8_t BGSInventoryItem_ForEachExtraList_GameScript_FindBaseObjVisitor(int64_t, int64_t *a2);

unsigned int lambda_2cbcd039_operator_call(int64_t *a1, int *a2)
{
    unsigned int minValue = 1;
    uint64_t *destPtr;
    unsigned int handleValue;
    int64_t targetObject;
    int64_t *sourcePtr;
    int64_t *targetPtr;

    if (a2 != (int *)0x0) {
        destPtr = (uint64_t *)*a1;
        handleValue = (unsigned int)*a2;
        *destPtr = *(uint64_t *)(a2 + 2);
        targetObject = destPtr[1];
        if (targetObject != 0) {
            if (handleValue < minValue) {
                handleValue = minValue;
            }
            *(unsigned int *)(targetObject + 0x20) = handleValue;
        }
        sourcePtr = (int64_t *)*a1;
        targetPtr = (int64_t *)a1[1];
        targetPtr[1] = *sourcePtr;
        BGSInventoryItem_ForEachExtraList_GameScript_FindBaseObjVisitor((int64_t)sourcePtr, targetPtr);
        minValue = (*targetPtr == 0);
    }
    return minValue;
}
}   // namespace ns_lambda_2cbcd039_operator_call

// @f4 0x1412e5700
namespace ns_lambda_3c69f32d_operator_call {
struct CursorTarget {
    uint8_t header[0x20];
    uint32_t count;
};

struct VisitCursor {
    void* node;
    CursorTarget* target;

    void Set(void* newNode, uint32_t count) {
        node = newNode;
        if (target)
            target->count = count < 1 ? 1 : count;
    }
};

struct VisitState {
    void* visitor;
    int result;
};

struct VisitEntry {
    uint32_t count;
    void* node;
};

void BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor(VisitCursor* cursor, VisitState* state);

// Visits one entry: points the cursor at it and runs the visitor.
struct VisitEntryClosure {
    VisitCursor* cursor;
    VisitState* state;

    int lambda_3c69f32d_operator_call(VisitEntry* entry) const;
};

int VisitEntryClosure::lambda_3c69f32d_operator_call(VisitEntry* entry) const {
    int result = 1;
    if (entry) {
        cursor->Set(entry->node, entry->count);
        VisitState* visit = state;
        BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor(cursor, visit);
        result = visit->result;
    }
    return result;
}
}   // namespace ns_lambda_3c69f32d_operator_call

// @f4 0x1412e57a0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptHandlePolicy {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptHandlePolicy

// @f4 0x1412e5870
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptHandlePolicy_2 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptHandlePolicy_2

// @f4 0x1412e5940
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_GameScript_HandlePromoteFunctor {
extern "C" {
void __fastcall BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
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
        bool remove = cur->flag ? GameScript_PersistObject(cur->key) : GameScript_ReleaseObject(cur->key);
        if (remove) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, cur->key, 0);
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
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_GameScript_HandlePromoteFunctor

// @f4 0x1412e5ad0
namespace ns_Find_BGSGameScriptHandlePolicy {
struct Cls {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

extern "C" uint32_t Find_BGSGameScriptHandlePolicy(Cls* self, uint32_t* key, uint32_t start, bool (*pred)(void*, uint32_t))
{
    uint32_t count = self->size;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = start;
    if (i < count) {
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            void* base = self->data;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            uint32_t off = i;
            void* elem = static_cast<uint8_t*>(base) + static_cast<uint64_t>(off) * 8;
            if (pred(elem, *key)) {
                idx = i;
            }
            ++i;
        } while (i < count);
    }
    return idx;
}
}   // namespace ns_Find_BGSGameScriptHandlePolicy

// @f4 0x1412e5bf0
namespace ns_ActiveEffectList_ForEach_GameScript_FindActiveEffectFunctor {
class TESObjectREFR;

void BSTArray_ForEach_GameScript_FindActiveEffectFunctor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_GameScript_FindActiveEffectFunctor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_GameScript_FindActiveEffectFunctor()
{
    unk18++;
    BSTArray_ForEach_GameScript_FindActiveEffectFunctor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_GameScript_FindActiveEffectFunctor

// @f4 0x1412e5c10
namespace ns_BSTArray_ForEach_GameScript_FindBaseObjVisitor {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusID, unsigned int& aruiFormID) const;
};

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
BSContainer::ForEachResult BSTArray_ForEach_GameScript_FindBaseObjVisitor(const BSTArray<BGSInventoryItem>& arItems, FindBaseObjVisitor& functor)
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
}   // namespace ns_BSTArray_ForEach_GameScript_FindBaseObjVisitor

// @f4 0x1412e5cf0
namespace ns_BGSInventoryList_ForEach_GameScript_FindBaseObjVisitor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_GameScript_FindBaseObjVisitor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GameScript_FindBaseObjVisitor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GameScript_FindBaseObjVisitor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_GameScript_FindBaseObjVisitor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GameScript_FindBaseObjVisitor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_GameScript_FindBaseObjVisitor

// @f4 0x1412e5d40
namespace ns_BSTArray_ForEach_GameScript_FindRefrObjVisitor {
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
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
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

    TESBoundObject* object;
    void* stacks;
};

namespace GameScript {
namespace {
// Finds a reference's object in the extra data of the items.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned
struct FindRefrObjVisitor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        item.BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor(*this);
        return result;
    }

    uint8_t pad00[0x8];
    BSContainer::ForEachResult result;  // src: reasoned (+0x8)
};
}
}

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GameScript::FindRefrObjVisitor>(GameScript::FindRefrObjVisitor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GameScript_FindRefrObjVisitor

// @f4 0x1412e5dc0
namespace ns_BGSInventoryList_ForEach_GameScript_FindRefrObjVisitor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_GameScript_FindRefrObjVisitor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GameScript_FindRefrObjVisitor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GameScript_FindRefrObjVisitor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_GameScript_FindRefrObjVisitor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GameScript_FindRefrObjVisitor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_GameScript_FindRefrObjVisitor

// @f4 0x1412e5e10
namespace ns_MagicTarget_ForEachActiveEffect_GameScript_FindActiveEffectFunctor {
// MagicTarget_ForEachActiveEffect_GameScript_FindActiveEffectFunctor: forwards to the object's handler (slot 7), marking the handler busy (nesting
// counter at +0x18) for the duration of the call.

struct NestedHandler
{
    void BSTArray_ForEach_GameScript_FindActiveEffectFunctor(void* a_argument);

    unsigned char pad00[0x18];
    unsigned char depth;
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

    void MagicTarget_ForEachActiveEffect_GameScript_FindActiveEffectFunctor(void* a_argument);
};

void HandlerOwner::MagicTarget_ForEachActiveEffect_GameScript_FindActiveEffectFunctor(void* a_argument)
{
    NestedHandler* handler = GetHandler();
    if (handler) {
        ++handler->depth;
        handler->BSTArray_ForEach_GameScript_FindActiveEffectFunctor(a_argument);
        --handler->depth;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_GameScript_FindActiveEffectFunctor

// @f4 0x1412e5e50
namespace ns_TESContainer_ForEachContainerObject_lambda_2cbcd039 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusID, unsigned int& aruiFormID) const;
};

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

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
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

// @f4 0x1412e5f60
namespace ns_TESContainer_ForEachContainerObject_lambda_3c69f32d {
struct Limits {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t minimum;
};

struct Sink {
    void* value;
    Limits* limits;
};

struct Status {
    uint64_t unk00;
    int32_t state;
};

struct Item {
    uint32_t count;
    void* payload;
};

struct Context {
    Sink* sink;
    Status* status;
};

struct ItemList {
    uint64_t unk00;
    Item** items;
    uint32_t size;

    int TESContainer_ForEachContainerObject_lambda_3c69f32d(Context* ctx);
};

void BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor(Sink* sink, Status* status);

static int ApplyItem(Context* ctx, Item* item)
{
    int result = 1;
    if (item) {
        Sink* sink = ctx->sink;
        void* payload = item->payload;
        uint32_t count = item->count;
        sink->value = payload;
        if (sink->limits) {
            if (count < 1)
                count = 1;
            sink->limits->minimum = count;
        }
        Status* status = ctx->status;
        BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor(ctx->sink, status);
        result = status->state;
    }
    return result;
}

int ItemList::TESContainer_ForEachContainerObject_lambda_3c69f32d(Context* ctx)
{
    int result = 1;
    for (uint32_t i = 0; i < size; ++i) {
        result = ApplyItem(ctx, items[i]);
        if (result != 1)
            i = size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_3c69f32d

// @f4 0x1412e6000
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
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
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

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetUniqueID  // src: modding community (Buffout 4 PDB)
    void GetUniqueID(uint16_t& uniqueID, uint32_t& baseID);
};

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
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        int32_t count;         // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* object;
    Stack* stacks;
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
        return found == 0 ? BSContainer::kContinue : BSContainer::kStop;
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
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(stack->extra);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_GameScript_FindBaseObjVisitor

// @f4 0x1412e6080
namespace ns_BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor {
// src: PC_PDB_2019 0x1412e6080
// BGSInventoryItem::ForEachExtraList<GameScript::`anonymous namespace'::FindRefrObjVisitor>

namespace BSContainer { enum ForEachResult { kContinue = 1, kBreak = 0 }; }

class TESObjectREFR;
template <unsigned B, unsigned S> class BSUntypedPointerHandle { public: unsigned int bits; };
template <class T, class H = BSUntypedPointerHandle<21,5> > class BSPointerHandle { public: H h; };

class ExtraDataList {
public:
    void GetUniqueID(unsigned short& aId, unsigned int& aUniqueId) const;
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle(void) const;
};

struct SmartPtr { void* m_p; };
bool ResolveHandle(unsigned int const* aHandle, SmartPtr& aOut);

class RefCounted { public: void** m_vtable; volatile long m_refCount; };
class TESObjectREFR_impl { public: char m_pad[0x20]; RefCounted m_refCounted; };

class BGSInventoryItemStack {
public:
    char m_pad0[0x10];
    BGSInventoryItemStack* m_next;
    ExtraDataList* m_extra;
};
class BGSInventoryItem {
public:
    void* pObject;
    BGSInventoryItemStack* spStackData;
};

class FindRefrObjVisitor {
public:
    void* m_refr;
    int m_count;
    unsigned short m_key;
};

// src: PC_PDB_2019 0x1412e6080
BSContainer::ForEachResult BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor(BGSInventoryItem const* this_, FindRefrObjVisitor& arFunctor)
{
    BGSInventoryItemStack* stack = this_->spStackData;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    int zero = 0;

    while (stack)
    {
        ExtraDataList* extra = stack->m_extra;
        unsigned short id = (unsigned short)zero;
        unsigned int unique = (unsigned int)zero;
        extra->GetUniqueID(id, unique);
        if (id == arFunctor.m_key)
        {
            SmartPtr sp;
            unsigned int const* ph = (unsigned int const*)&extra->GetOriginalReferenceHandle();
            sp.m_p = 0;
            ResolveHandle(ph, sp);
            void* found = sp.m_p;
            arFunctor.m_count = zero;
            arFunctor.m_refr = found;
            if (found)
            {
                RefCounted* rc = &((TESObjectREFR_impl*)found)->m_refCounted;
                long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
                if (((prev - 1) & 0x3ff) == 0)
                    ((void (*)(RefCounted*))rc->m_vtable[1])(rc);
            }
        }
        result = (BSContainer::ForEachResult)arFunctor.m_count;
        stack = stack->m_next;
        if (result == BSContainer::kContinue)
            continue;
        break;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor

// @f4 0x1412e6320
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy

// @f4 0x1412e6390
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy_2 {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
    HashEntry* next;
};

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

    bool BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy_2(HashEntry* buckets, uint32_t hash, const uint64_t& key, uint8_t& value) const;
};

bool HashTable::BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy_2(HashEntry* buckets, uint32_t hash, const uint64_t& key, uint8_t& value) const
{
    HashEntry* entry;
    Find(entry, buckets, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy_2

// @f4 0x1412e6400
namespace ns_BSTScatterTableBase_KillTable_void_u_int64_u_int_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_u_int64_u_int_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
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
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int64_u_int_bool

// @f4 0x1412e64c0
namespace ns_BSTScatterTableBase_KillTable_void_u_int64_bool_bool {
struct MemoryManager;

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

// Hash map bucket: key, value, then the chain link (null when the bucket is unused).
struct MapEntry
{
    uint64_t key;
    uint64_t value;   // 0x08
    MapEntry* next;   // 0x10
};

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
void BSTScatterTableBase_KillTable_void_u_int64_bool_bool(HashMap* map, EntryDestructor destroy, bool freeEntries)
{
    MapEntry* entry = map->entries;
    if (entry)
    {
        uint32_t remaining = map->capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                destroy(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeEntries)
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
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int64_bool_bool

// @f4 0x1412e6580
namespace ns_BSTScatterTableBase_KillTable_GameScript_MergeHandlePromoteFunctor_bool {
struct MemoryManager;
struct EntryOwner;
struct EntryKey;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void GameScript_MergeHandlePromoteFunctor_operator_call(EntryOwner* owner, EntryKey* key, uint8_t value);

struct TableEntry
{
    EntryKey* key;
    uint8_t value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* chainEnd;
    void* allocator;
    TableEntry* entries;
};

inline void FreeEntries(TableEntry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void BSTScatterTableBase_KillTable_GameScript_MergeHandlePromoteFunctor_bool(EntryTable* table, EntryOwner* owner, bool releaseStorage)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                GameScript_MergeHandlePromoteFunctor_operator_call(owner, entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (releaseStorage)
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
}   // namespace ns_BSTScatterTableBase_KillTable_GameScript_MergeHandlePromoteFunctor_bool

// @f4 0x1412e6640
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptHandlePolicy(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptHandlePolicy(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy

// @f4 0x1412e67b0
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_2 {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptHandlePolicy_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uint8_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint8_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptHandlePolicy_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_2

// @f4 0x1412e6920
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptHandlePolicy {
bool BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy(void* table, void* pTable, unsigned int hash, void* aKey, void* aValue, void* previousValue); // src: PDB 1.10.155 (SetAt)
void BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy(void* table); // src: PDB 1.10.155 (Rehash)
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* crc, unsigned __int64 key, int seed); // src: PDB 1.10.155 (BSCRC32::GenerateCRC)

struct ScatterTable
{
    char reserved[0x20];
    void* pTable;

    // BSTScatterTableBase::SetAtImpl  // src: PDB 1.10.155
    bool BSTScatterTableBase_SetAtImpl_BGSGameScriptHandlePolicy(unsigned __int64* aKey, unsigned int* aValue, void* previousValue);
};

bool ScatterTable::BSTScatterTableBase_SetAtImpl_BGSGameScriptHandlePolicy(unsigned __int64* aKey, unsigned int* aValue, void* previousValue)
{
    unsigned int crc;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&crc, *aKey, 0);
    unsigned int hash = crc;
    bool inserted = BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy(this, pTable, hash, aKey, aValue, previousValue);
    while (!inserted)
    {
        BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy(this);
        inserted = BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy(this, pTable, hash, aKey, aValue, previousValue);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptHandlePolicy

// @f4 0x1412e69b0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptHandlePolicy_2 {
// Scatter table base: the table pointer lives at offset 0x20. // src: PDB 1.10.155
struct BSTScatterTableBase {
    char reserved[0x20];
    void* pTable; // src: PDB 1.10.155
};

extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* out, unsigned __int64 key, int seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_2(void* table, void* pTable, unsigned int crc, void* key, bool* value, void* previousValue);
void BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy_2(void* table);
}

// BSTScatterTableBase::SetAtImpl // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtImpl_BGSGameScriptHandlePolicy_2(BSTScatterTableBase* table, unsigned __int64* aKey, bool* aValue, void* arPreviousValue)
{
    unsigned int crc;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&crc, *aKey, 0);
    unsigned int hash = crc;

    bool result = BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_2(table, table->pTable, hash, aKey, aValue, arPreviousValue);
    while (!result) {
        BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy_2(table);
        result = BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_2(table, table->pTable, hash, aKey, aValue, arPreviousValue);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptHandlePolicy_2

// @f4 0x1412e6a50
namespace ns_BSTArray_ctor_BGSGameScriptHandlePolicy {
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
RecordArray* BSTArray_ctor_BGSGameScriptHandlePolicy(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSGameScriptHandlePolicy

// @f4 0x1412e6d20
namespace ns_BSTScatterTableBase_dtor_BGSGameScriptHandlePolicy {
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

void BSTScatterTableKernel_NoOpFunctor_u_int64_bool(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSGameScriptHandlePolicy(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int64_bool(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSGameScriptHandlePolicy

// @f4 0x1412e6f30
namespace ns_GameScript_FindActiveEffectFunctor_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_FindActiveEffectFunctor_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint16_t value2 = *reinterpret_cast<uint16_t*>(arg0);
        uint16_t value3 = *reinterpret_cast<uint16_t*>((value1 + 0x8C));
        if (value3 == value2) {
            char* value4 = *reinterpret_cast<char**>((arg0 + 0x8));
            if (value1 != value4) {
                long value5 = _InterlockedIncrement(reinterpret_cast<long*>((value1 + 0x8)));
                *reinterpret_cast<char**>((arg0 + 0x8)) = value1;
                if (value4 != 0) {
                    long value6 = _InterlockedDecrement(reinterpret_cast<long*>((value4 + 0x8)));
                    if (value6 == 0) {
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

// @f4 0x1412e6f90
namespace ns_GameScript_FindRefrObjVisitor_operator_call_BGSInventoryItem {
void BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor(void*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_FindRefrObjVisitor_operator_call(char* p0, void* p1)
{
    BGSInventoryItem_ForEachExtraList_GameScript_FindRefrObjVisitor(p1, p0);
    uint32_t v2 = *reinterpret_cast<uint32_t*>((p0 + 0x8));
    return v2;
}
}   // namespace ns_GameScript_FindRefrObjVisitor_operator_call_BGSInventoryItem

// @f4 0x1412e7050
namespace ns_GameScript_FindUniqueIDVisitor_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    int m8; // +0x8
    unsigned char mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x14];
    int m14; // +0x14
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

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
void* ExtraDataList_GetOriginalReferenceHandle(void*, void*);
void* ExtraDataList_GetUniqueID(void*, void*, void*);

int GameScript_FindUniqueIDVisitor_operator_call(Object* apArg1, void* apArg2)
{
    int tmp;
    Object3* tmp2;
    int tmp3;
    void* result = ExtraDataList_GetOriginalReferenceHandle(apArg2, &tmp);
    tmp2 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(result, &tmp2);
    Object4* value6 = (Object4*)tmp2;
    if (tmp2 != 0 && tmp2->m14 == apArg1->m0->m14)
    {
        tmp3 = 0;
        void* value4 = tmp2;
        ExtraDataList_GetUniqueID(apArg2, &apArg1->mc, &tmp3);
        apArg1->m8 = 0;
        value6 = (Object4*)value4;
    }
    int value11 = apArg1->m8;
    if (value6 != 0)
    {
        Object5* sub = (Object5*)&value6->m20;
        int value8 = apArg1->m8;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value11 = value8;
    }
    return value11;
}
}   // namespace ns_GameScript_FindUniqueIDVisitor_operator_call

// @f4 0x1412e70f0
namespace ns_GameScript_HandlePromoteFunctor_operator_call {
uint8_t GameScript_ReleaseObject(char*);
uint8_t GameScript_PersistObject(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_HandlePromoteFunctor_operator_call(char* arg0, char* arg1, uint8_t arg2, char* arg3)
{
    if (arg2 != 0) {
        uint8_t result2 = GameScript_PersistObject(arg1);
        *reinterpret_cast<uint8_t*>(arg3) = result2;
        return 1;
    }
    uint8_t result1 = GameScript_ReleaseObject(arg1);
    *reinterpret_cast<uint8_t*>(arg3) = result1;
    return 1;
}
}   // namespace ns_GameScript_HandlePromoteFunctor_operator_call

// @f4 0x1412e7130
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

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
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
                goto found;
            pPrev = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
        return false;
    found:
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
        kStop = 0,
        kContinue = 1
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
    return BSContainer::kContinue;
}
}   // namespace ns_GameScript_MergeHandlePromoteFunctor_operator_call

// @f4 0x1412e7320
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptHandlePolicy {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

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
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptHandlePolicy_2 {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptHandlePolicy_2(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptHandlePolicy_2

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

// @f4 0x1412e7540
namespace ns_BSTArray_Add_BGSGameScriptHandlePolicy {
// An object with an intrusive reference count at +4.
struct CountedObject {
    uint32_t m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct CountedPointer {
    CountedObject* m_object;

    CountedPointer(const CountedPointer& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A BSTArray of such smart pointers on the heap allocator.
struct CountedPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    uint32_t BSTArray_Add_BGSGameScriptHandlePolicy(const CountedPointer& a_item);
};

// Appends a copy of a_item (taking a reference); returns its index, or -1 when the array could not grow.
uint32_t CountedPointerArray::BSTArray_Add_BGSGameScriptHandlePolicy(const CountedPointer& a_item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(CountedPointer));
    if (index != 0xFFFFFFFF)
        new (static_cast<CountedPointer*>(allocator.data) + index) CountedPointer(a_item);
    return index;
}
}   // namespace ns_BSTArray_Add_BGSGameScriptHandlePolicy

// @f4 0x1412e75b0
namespace ns_BSTArray_AddUninitialized_BGSGameScriptHandlePolicy {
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
}   // namespace ns_BSTArray_AddUninitialized_BGSGameScriptHandlePolicy

// @f4 0x1412e75f0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptHandlePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSGameScriptHandlePolicy(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptHandlePolicy

// @f4 0x1412e7640
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptHandlePolicy_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSGameScriptHandlePolicy_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptHandlePolicy_2

// @f4 0x1412e7810
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptHandlePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptHandlePolicy(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptHandlePolicy

// @f4 0x1412e7850
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptHandlePolicy_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptHandlePolicy_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptHandlePolicy_2

// @f4 0x1412e7900
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy_3 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy_3(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy_3(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy_3

// @f4 0x1412e7960
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy_4 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptHandlePolicy_4

// @f4 0x1412e79c0
namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_u_int64_u_int(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *keyPtr, 0);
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_u_int

// @f4 0x1412e7a60
namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_bool {
struct Node {
    uint64_t key;
    uint8_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;
    uint64_t unk18;
    Node* buckets;

    bool BSTScatterTableBase_GetAtImpl_u_int64_bool(const uint64_t* key, uint8_t* outVal);
};

extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool Map::BSTScatterTableBase_GetAtImpl_u_int64_bool(const uint64_t* key, uint8_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_bool

// @f4 0x1412e7b20
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptHandlePolicy {
// BSTScatterTableEntry<unsigned___int64, uint>: one slot of the hash table.
struct UInt64UintEntry {
    uint64_t key;
    uint32_t value;
    UInt64UintEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values uint: the counts of a hash table.
struct UInt64UintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64UintEntry* GetNewEntry(UInt64UintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64UintEntry* UInt64UintEntryKernel::GetNewEntry(UInt64UintEntry* entries)
{
    UInt64UintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptHandlePolicy

// @f4 0x1412e7b80
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptHandlePolicy_2 {
// BSTScatterTableEntry<unsigned___int64, bool>: one slot of the hash table.
struct UInt64BoolEntry {
    uint64_t key;
    bool value;
    UInt64BoolEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values bool: the counts of a hash table.
struct UInt64BoolEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BoolEntry* GetNewEntry(UInt64BoolEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BoolEntry* UInt64BoolEntryKernel::GetNewEntry(UInt64BoolEntry* entries)
{
    UInt64BoolEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptHandlePolicy_2

// @f4 0x1412e7cf0
namespace ns_BSTArray_MoveItems_BGSGameScriptHandlePolicy {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems_BGSGameScriptHandlePolicy(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace ns_BSTArray_MoveItems_BGSGameScriptHandlePolicy

// @f4 0x1412e7d20
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int64_u_int {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int64_u_int()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int64_u_int

// @f4 0x1412e7d30
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int64_bool {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int64_bool()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int64_bool

// @f4 0x1412e7d40
namespace ns_GameScript_FindActiveEffectFunctor_QEffect {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* GameScript_FindActiveEffectFunctor_QEffect(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_GameScript_FindActiveEffectFunctor_QEffect

// @f4 0x1412e7d50
namespace ns_GameScript_FindUniqueIDVisitor_QFoundID {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
};

unsigned int GameScript_FindUniqueIDVisitor_QFoundID(UnkObject* self) {
    return self->unk0C;
}
}   // namespace ns_GameScript_FindUniqueIDVisitor_QFoundID

// @f4 0x1412e7d60
namespace ns_GameScript_FindBaseObjVisitor_QFoundObj {
__int64 GameScript_FindBaseObjVisitor_QFoundObj(const __int64* value)
{
    return *value;
}
}   // namespace ns_GameScript_FindBaseObjVisitor_QFoundObj

// @f4 0x1412e7d70
namespace ns_GameScript_FindRefrObjVisitor_QFoundObj {
__int64 GameScript_FindRefrObjVisitor_QFoundObj(const __int64* value)
{
    return *value;
}
}   // namespace ns_GameScript_FindRefrObjVisitor_QFoundObj

// @f4 0x1412e7d80
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_unsigned_int_QKey {
void* BSTScatterTableDefaultKVStorage_unsigned_int64_unsigned_int_QKey(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_unsigned_int_QKey

// @f4 0x1412e7d90
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_bool_QKey {
void* BSTScatterTableDefaultKVStorage_unsigned_int64_bool_QKey(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_bool_QKey

// @f4 0x1412e7da0
namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptHandlePolicy {
void* BSTScatterTableEntry_QKey_BGSGameScriptHandlePolicy(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptHandlePolicy

// @f4 0x1412e7db0
namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptHandlePolicy_2 {
void* BSTScatterTableEntry_QKey_BGSGameScriptHandlePolicy_2(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptHandlePolicy_2

// @f4 0x1412e7dc0
namespace ns_BSTHashMapBase_QSize_BGSGameScriptHandlePolicy {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BGSGameScriptHandlePolicy(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_BGSGameScriptHandlePolicy

// @f4 0x1412e7dd0
namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptHandlePolicy {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSGameScriptHandlePolicy(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptHandlePolicy

// @f4 0x1412e7de0
namespace ns_GameScript_AddUniqueIDVisitor_QSuccess {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint16_t unk24;
    uint8_t unk26;
};

unsigned int GameScript_AddUniqueIDVisitor_QSuccess(UnkObject* self) {
    return self->unk26;
}
}   // namespace ns_GameScript_AddUniqueIDVisitor_QSuccess

// @f4 0x1412e7df0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptHandlePolicy {
extern char BSTScatterTableKernel_deadbeef_278;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptHandlePolicy() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptHandlePolicy() const
{
    return &BSTScatterTableKernel_deadbeef_278;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptHandlePolicy

// @f4 0x1412e7e00
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_unsigned_int_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int64_unsigned_int_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_unsigned_int_QValue

// @f4 0x1412e7e10
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_bool_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int64_bool_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_bool_QValue

// @f4 0x1412e7e20
namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptHandlePolicy {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSGameScriptHandlePolicy(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptHandlePolicy

// @f4 0x1412e7e30
namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptHandlePolicy_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSGameScriptHandlePolicy_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptHandlePolicy_2

// @f4 0x1412e7e40
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_3(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy

// @f4 0x1412e7f50
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy_2 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy_2(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_4(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy_2

// @f4 0x1412e8060
namespace ns_BSTArray_Remove_BGSGameScriptHandlePolicy {
class MemoryManager;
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

extern void BSTArray_DestructItems_Main(void* self, unsigned int aiStartIndex, unsigned int aiCount);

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
        BSTArray_DestructItems_Main(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(LayerPtr));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_BGSGameScriptHandlePolicy

// @f4 0x1412e8140
namespace ns_BSTHashMapBase_Remove_BGSGameScriptHandlePolicy {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptHandlePolicy(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSGameScriptHandlePolicy(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptHandlePolicy(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSGameScriptHandlePolicy

// @f4 0x1412e8190
namespace ns_BSTHashMapBase_Remove_BGSGameScriptHandlePolicy_2 {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptHandlePolicy_2(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSGameScriptHandlePolicy_2(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptHandlePolicy_2(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSGameScriptHandlePolicy_2

// @f4 0x1412e81e0
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptHandlePolicy {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptHandlePolicy(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_BGSGameScriptHandlePolicy(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptHandlePolicy(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptHandlePolicy

// @f4 0x1412e8200
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptHandlePolicy_2 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptHandlePolicy_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_BGSGameScriptHandlePolicy_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptHandlePolicy_2(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptHandlePolicy_2

// @f4 0x1412e8220
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptHandlePolicy {
// Real name (PC PDB 2019): BSTScatterTableBase<...>::RemoveAtImpl  // src: PC_PDB_2019 0x1412e8220

struct ScatterEntry
{
    unsigned __int64 Key;
    bool Value;
    ScatterEntry* pNext;
};

struct ScatterIterator
{
    ScatterEntry* pCurr;
    const ScatterEntry* pEnd;
};

struct ScatterTable
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;
    char gap18[8];
    ScatterEntry* pTable;
};

extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* crc, unsigned __int64 key, unsigned int len);

static bool IsEmpty(const ScatterEntry* cur, const ScatterEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

ScatterIterator* BSTScatterTableBase_RemoveAtImpl_BGSGameScriptHandlePolicy(ScatterTable* table, ScatterIterator* result, const ScatterIterator* where)
{
    ScatterEntry* pCurr = where->pCurr;
    if (pCurr == nullptr)
        goto label15;

    ScatterEntry* pNext = pCurr->pNext;
    if (pNext != nullptr)
    {
        if (pNext == table->pTerminator)
        {
            unsigned int aiCRC;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&aiCRC, pCurr->Key, 0);
            ScatterEntry* bucket = &table->pTable[aiCRC & (unsigned __int64)(table->uiSize - 1)];
            if (bucket != pCurr)
            {
                ScatterEntry** link = &bucket->pNext;
                if (bucket->pNext != pCurr)
                {
                    bool found;
                    do
                    {
                        bucket = *link;
                        found = bucket->pNext == pCurr;
                        link = &bucket->pNext;
                    } while (!found);
                }
                bucket->pNext = table->pTerminator;
            }
            pNext = pCurr;
            goto advance;
        }
        else
        {
            pCurr->Key = pNext->Key;
            pCurr->Value = pNext->Value;
            pCurr->pNext = pNext->pNext;
            if (pNext >= pCurr)
                goto label11;
        }
    advance:
        ++pCurr;
    label11:
        pNext->pNext = nullptr;
        ++table->uiFree;
    }
    while (IsEmpty(pCurr, where->pEnd))
        ++pCurr;
label15:
    const ScatterEntry* pEnd = where->pEnd;
    result->pCurr = pCurr;
    result->pEnd = pEnd;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptHandlePolicy

// @f4 0x1412e8320
namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptHandlePolicy {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptHandlePolicy(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSGameScriptHandlePolicy(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptHandlePolicy(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptHandlePolicy

// @f4 0x1412e8370
namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptHandlePolicy_2 {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptHandlePolicy_2(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSGameScriptHandlePolicy_2(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptHandlePolicy_2(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptHandlePolicy_2

// @f4 0x1412e8400
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_3 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptHandlePolicy(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptHandlePolicy(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_3

// @f4 0x1412e8550
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_4 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptHandlePolicy_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptHandlePolicy_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_4

// @f4 0x1412e86a0
namespace ns_BSTScatterTableBase_SetAtImpl_u_int64_u_int {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy(HashMap* map);

void BSTScatterTableBase_SetAtImpl_u_int64_u_int(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int64_u_int

// @f4 0x1412e8730
namespace ns_BSTScatterTableBase_SetAtImpl_u_int64_bool {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy_2(HashMap* map);

void BSTScatterTableBase_SetAtImpl_u_int64_bool(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSGameScriptHandlePolicy_2(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int64_bool

// @f4 0x1412e8910
namespace ns_GameScript_AddUniqueIDVisitor_WriteDataImpl {
void ExtraDataList_SetUniqueID(char*, uint16_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_AddUniqueIDVisitor_WriteDataImpl(char* p0, void* p1, char* p2)
{
    uint16_t v1 = *reinterpret_cast<uint16_t*>((p0 + 0x1C));
    uint32_t v2 = *reinterpret_cast<uint32_t*>((p0 + 0x18));
    char* v3 = *reinterpret_cast<char**>((p2 + 0x18));
    ExtraDataList_SetUniqueID(v3, v1, v2);
    *reinterpret_cast<uint8_t*>((p0 + 0x1E)) = 0x1;
}
}   // namespace ns_GameScript_AddUniqueIDVisitor_WriteDataImpl

// @f4 0x142ad2730
namespace ns_init_DEG_15_BGSGameScriptHandlePolicy {
extern float DEG_1_BGSGameScriptHandlePolicy;
extern float DEG_15_BGSGameScriptHandlePolicy;

// Derives one global setting from another at startup.
void init_DEG_15_BGSGameScriptHandlePolicy()
{
    DEG_15_BGSGameScriptHandlePolicy = DEG_1_BGSGameScriptHandlePolicy * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSGameScriptHandlePolicy

// @f4 0x142ad2750
namespace ns_init_DEG_1_BGSGameScriptHandlePolicy {
extern float DEG_TO_RAD_BGSGameScriptHandlePolicy;
extern float DEG_1_BGSGameScriptHandlePolicy;

void init_DEG_1_BGSGameScriptHandlePolicy()
{
    DEG_1_BGSGameScriptHandlePolicy = DEG_TO_RAD_BGSGameScriptHandlePolicy;
}
}   // namespace ns_init_DEG_1_BGSGameScriptHandlePolicy

// @f4 0x142ad2770
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptHandlePolicy {
extern unsigned char EmptyIdentifierSC_BGSGameScriptHandlePolicy[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptHandlePolicy()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSGameScriptHandlePolicy, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptHandlePolicy

// @f4 0x142ad2780
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptHandlePolicy {
extern float fHk2BSScaleSC_BGSGameScriptHandlePolicy;
extern float fBS2HkScaleSC_BGSGameScriptHandlePolicy;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptHandlePolicy()
{
    fBS2HkScaleSC_BGSGameScriptHandlePolicy = 1.0f / fHk2BSScaleSC_BGSGameScriptHandlePolicy;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptHandlePolicy

// @f4 0x142ad27a0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptHandlePolicy {
extern float DEG_15_BGSGameScriptHandlePolicy;
extern float fMaxAngleToConsiderForwardC_BGSGameScriptHandlePolicy;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptHandlePolicy()
{
    fMaxAngleToConsiderForwardC_BGSGameScriptHandlePolicy = DEG_15_BGSGameScriptHandlePolicy;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptHandlePolicy

// @f4 0x142ad27c0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptHandlePolicy {
extern float DEG_1_BGSGameScriptHandlePolicy;
extern float fSmallAngleS_BGSGameScriptHandlePolicy;

void init_Movement_Constants_fSmallAngleS_BGSGameScriptHandlePolicy()
{
    fSmallAngleS_BGSGameScriptHandlePolicy = DEG_1_BGSGameScriptHandlePolicy;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptHandlePolicy

// @f4 0x142ad27e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptHandlePolicy {
extern float DEG_1_BGSGameScriptHandlePolicy;
extern float fSmallAngleSpeedS_BGSGameScriptHandlePolicy;

void init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptHandlePolicy()
{
    fSmallAngleSpeedS_BGSGameScriptHandlePolicy = DEG_1_BGSGameScriptHandlePolicy;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptHandlePolicy

// @f4 0x142ad2800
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

// @f4 0x142ad2830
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

// @f4 0x142ad2860
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptHandlePolicy {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSGameScriptHandlePolicy[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptHandlePolicy();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptHandlePolicy()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptHandlePolicy, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptHandlePolicy);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptHandlePolicy

// @f4 0x142ad2890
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

// @f4 0x142ad28c0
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

// @f4 0x142ad28f0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptHandlePolicy {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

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

// @f4 0x142ad2920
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

// @f4 0x142ad2950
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

// @f4 0x142ad2980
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
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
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
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptHandlePolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptHandlePolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptHandlePolicy() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptHandlePolicy); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptHandlePolicy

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
