// Functions of game/interface/InventoryUserUIInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140aec980
namespace ns_InventoryUserUIInterfaceEntry_GetEquipState {
class HandleManager;
class TESForm;

// src: PC_PDB_2019 (EQUIP_TYPE)
// src: reasoned name (the enumerators: 0 is not equipped, 1 is equipped)
enum EQUIP_TYPE
{
    EQUIP_TYPE_NONE = 0,
    EQUIP_TYPE_EQUIPPED = 1
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();         // 00

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

class Actor;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: reasoned name (the reference as an actor, or null when it is no actor; 41 is the actor form type)
    Actor* AsActor();
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : 0;
}

// src: PC_PDB_2019 (TBO_InstanceData)
// src: reasoned name (a virtual destructor, the count at 08)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (owns the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount>)
// Drops its reference when it goes out of scope; the last reference deletes the object.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        // Q14: the pointer is read into a local once; testing and deleting through the member reads it again
        // after the count is dropped and is 10 bytes longer.
        T* pObj = pObject;
        if (pObj && _InterlockedDecrement(&pObj->m_uiRefCount) == 0)
            delete pObj;
    }

    T* pObject;                 // 00
};

// src: PC_PDB_2019 (BGSObjectInstance: the object, then a counted pointer to its instance data)
class BGSObjectInstance
{
public:
    // src: PC_PDB_2019 0x1402f7b50
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;                                   // 00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 08
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack)
    class Stack;

    // src: PC_PDB_2019 0x1401a7c70
    const Stack* GetStackAt(unsigned int auiIndex) const;
};

// src: PC_PDB_2019 (BGSInventoryInterface)
class BGSInventoryInterface
{
public:
    // src: PC_PDB_2019 (BGSInventoryInterface::EquippedItemData, 0x20 bytes)
    // src: reasoned name (the members after the instance: a count, the equipped slots and two flags)
    struct EquippedItemData
    {
        EquippedItemData() : Instance(0, 0), uiCount(0), uiSlots(0), bEquipLocked(false), bTempUnequipped(false) {}

        BGSObjectInstance Instance;     // 00
        uint32_t uiCount;               // 10
        uint32_t uiSlots;               // 14
        bool bEquipLocked;              // 18
        bool bTempUnequipped;           // 19
    };

    // src: PC_PDB_2019 0x1401a3650
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandleID) const;
    // src: PC_PDB_2019 0x1401a3b70
    void GetEquippedItemData(const unsigned int& arHandleID, unsigned int auiStackIndex,
        EquippedItemData& arData);
};

// src: PC_PDB_2019 (BGSInventoryInterface* BGSInventoryInterface::pinstanceS)
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_49;

// src: PC_PDB_2019 (PipboyInventoryUtils)
namespace PipboyInventoryUtils
{
    // src: PC_PDB_2019 0x140c0b4a0
    EQUIP_TYPE GetEquipState(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack);
}

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: the allocation size and the internal-buffer flag at 00,
// the external block or the internal elements at 08)
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    // src: reasoned name (the elements, inside the object or on the heap)
    const T* QBuffer() const
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return static_cast<const T*>(Buffer.pExternal);
    }

    uint32_t uiAllocSize : 31;              // 00
    uint32_t uiUsingInternalBuffer : 1;     // 00, bit 31
    union BufferUnion
    {
        void* pExternal;                    // 08
        T InternalA[N];                     // 08
    } Buffer;
};

// src: PC_PDB_2019 (BSTSmallArray<unsigned short,4>: the allocator at 00, the element count at 10)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase
{
public:
    // src: reasoned name (the element at an index)
    const T& operator[](uint32_t auiIndex) const { return this->QBuffer()[auiIndex]; }
};

// src: PC_PDB_2019 (InventoryInterface::Handle)
namespace InventoryInterface
{
    struct Handle
    {
        unsigned int id;        // 00
    };
}

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, 0x20 bytes)
class InventoryUserUIInterfaceEntry
{
public:
    EQUIP_TYPE GetEquipState(const BSPointerHandle<TESObjectREFR>& ahInventoryRef,
        bool aCheckTempUnequippedItems) const;

    InventoryInterface::Handle hInvHandle;              // 00
    BSTSmallArray<unsigned short, 4> usStackIndexA;     // 08
};

// src: PC_PDB_2019 0x140aec980
// Tells whether the item of this entry is equipped by the reference whose inventory is shown. Only actors equip
// items; with aCheckTempUnequippedItems an item that is unequipped for the moment counts as equipped.
EQUIP_TYPE InventoryUserUIInterfaceEntry::GetEquipState(const BSPointerHandle<TESObjectREFR>& ahInventoryRef,
    bool aCheckTempUnequippedItems) const
{
    EQUIP_TYPE eState = EQUIP_TYPE_NONE;
    // Look the inventory owner up; the reference is dropped on the way out.
    // Q14: the lookup goes through an inline helper into a second holder; one owning holder handed straight to
    // the lookup is re-read from the stack at the end and keeps one saved register less (333 bytes).
    BSScopedHandleRef<TESObjectREFR> spInventoryRef(LookupRefByHandle(ahInventoryRef));
    // The item of the entry and its first stack.
    const BGSInventoryItem* pItem = BSTSingletonSDMBase_pinstanceS_49->RequestInventoryItem(hInvHandle.id);
    if (pItem) {
        const BGSInventoryItem::Stack* pStack = pItem->GetStackAt(usStackIndexA[0]);
        if (pStack && spInventoryRef) {
            Actor* pActor = spInventoryRef->AsActor();
            if (pActor) {
                if (aCheckTempUnequippedItems) {
                    // An item taken off for the moment still counts as equipped.
                    BGSInventoryInterface::EquippedItemData equippedItemData;
                    BSTSingletonSDMBase_pinstanceS_49->GetEquippedItemData(hInvHandle.id, usStackIndexA[0], equippedItemData);
                    if (equippedItemData.bTempUnequipped)
                        eState = EQUIP_TYPE_EQUIPPED;
                }
                // Otherwise the stack itself tells.
                if (eState == EQUIP_TYPE_NONE)
                    eState = PipboyInventoryUtils::GetEquipState(pItem, pStack);
            }
        }
    }
    return eState;
}
}   // namespace ns_InventoryUserUIInterfaceEntry_GetEquipState

// @f4 0x140aecc40
namespace ns_InventoryUserUIInterfaceEntry_DropItem {
class Unknown_Key {
public:
    void InventoryUserUIInterfaceEntry_DropItem(int32_t value);
};

// The entry found for a key; its first field is handed on.
struct Unknown_Entry {
    uint64_t unk00;
};

class Unknown1458d4980;
extern Unknown1458d4980* BSTSingletonSDMBase_pinstanceS_49;
Unknown_Entry* BGSInventoryInterface_RequestInventoryItem(Unknown1458d4980* table, Unknown_Key* key);

// A reference-counted object whose count sits at 0x08.
class Unknown_Object {
public:
    virtual void DeleteThis(uint32_t flags);

    int32_t refCount;
};

// A value built from an entry; holds a reference at 0x08.
struct Unknown1402f7b50 {
    ~Unknown1402f7b50()
    {
        Unknown_Object* held = unk08;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount))) {
            held->DeleteThis(1);
        }
    }

    uint64_t unk00;
    Unknown_Object* unk08;
};

void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(Unknown1402f7b50* value, uint64_t source, int32_t flags);

// The heap block of a small array: kept inline while the local bit is set.
struct Unknown_Allocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    void* data;
    uint64_t unk10;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Unknown_Allocator* allocator);

// A small array kept on the stack.
struct Unknown_Array {
    Unknown_Array()
    {
        allocator.capacity = 0;
        allocator.local = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_Array()
    {
        if (allocator.local || allocator.data) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Points at the array being collected into.
struct Unknown_Collector {
    Unknown_Array* array;
};

// The arguments of the visit at 0x140af6c80.
struct Unknown_Visit {
    Unknown_Key* key;
    int32_t* unk08;
    int32_t* unk10;
    Unknown_Collector* collector;
};

void BGSInventoryItem_ForEachStack_lambda_fcae2324(Unknown_Entry* entry, Unknown_Visit* visit);

// The object at pPlayer_2; the class is not identified yet.
class Unknown145aa4388 {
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
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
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
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4a0();
    virtual void Unk4a8();
    virtual void Unk4b0();
    virtual void Unk4b8();
    virtual void Unk4c0();
    virtual void Unk4c8();
    virtual void Unk4d0();
    virtual void Unk4d8();
    virtual void Unk4e0();
    virtual void Unk4e8();
    virtual void Unk4f0();
    virtual void Unk4f8();
    virtual void Unk500();
    virtual void Unk508();
    virtual void Unk510();
    virtual void Unk518();
    virtual void Unk520();
    virtual void Unk528();
    virtual void Unk530();
    virtual void Unk538();
    virtual void Unk540();
    virtual void Unk548();
    virtual void Unk550();
    virtual void Unk558();
    virtual void Unk560();
    virtual void Unk568();
    virtual void Unk570();
    virtual void Unk578();
    virtual void Unk580();
    virtual void Unk588();
    virtual void Unk590();
    virtual void Unk598();
    virtual void Unk5a0();
    virtual void Unk5a8();
    virtual void Unk5b0();
    virtual void Unk5b8();
    virtual void Unk5c0();
    virtual void Unk5c8();
    virtual void Unk5d0();
    virtual void Unk5d8();
    virtual void Unk5e0();
    virtual void Unk5e8();
    virtual void Unk5f0();
    virtual void Unk5f8();
    virtual void Unk600();
    virtual void Unk608();
    virtual void Unk610();
    virtual void Unk618();
    virtual void Unk620();
    virtual void Unk628();
    virtual void Unk630();
    virtual void Unk638();
    virtual void Unk640();
    virtual void Unk648();
    virtual void Unk650();
    virtual void Unk658();
    virtual void Unk660();
    virtual void Unk668();
    virtual void Unk670();
    virtual void Unk678();
    virtual void Unk680();
    virtual void Unk688();
    virtual void Unk690();
    virtual void Unk698();
    virtual void Unk6a0();
    virtual void Unk6a8();
    virtual void Unk6b0();
    virtual void Unk6b8();
    virtual void Unk6c0();
    virtual void Unk6c8();
    virtual void Unk6d0();
    virtual void Unk6d8();
    virtual void Unk6e0();
    virtual void Unk6e8();
    virtual void Unk6f0();
    virtual void Unk6f8();
    virtual void Unk700();
    virtual void Unk708();
    virtual void Unk710();
    virtual void Unk718();
    virtual void Unk720();
    virtual void Unk728();
    virtual void Unk730();
    virtual void Unk738();
    virtual void Unk740();
    virtual void Unk748();
    virtual void Unk750();
    virtual void Unk758(uint32_t* result, Unknown1402f7b50* value, Unknown_Array* array, int32_t unk20, void* unk28, void* unk30);
};

extern Unknown145aa4388* pPlayer_2;

// Collects what the key's entry holds into a small array and hands it to the object at pPlayer_2.
void Unknown_Key::InventoryUserUIInterfaceEntry_DropItem(int32_t value)
{
    Unknown_Key* key = this;
    int32_t first;
    int32_t second;
    Unknown_Entry* entry = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_49, key);
    if (entry) {
        Unknown_Array array;
        Unknown_Collector collector;
        collector.array = &array;
        Unknown_Entry* found = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_49, key);
        if (found) {
            first = 0;
            second = 0;
            Unknown_Visit visit;
            visit.key = key;
            visit.unk08 = &first;
            visit.unk10 = &second;
            visit.collector = &collector;
            BGSInventoryItem_ForEachStack_lambda_fcae2324(found, &visit);
        }
        Unknown1402f7b50 built;
        BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&built, entry->unk00, 0);
        uint32_t result;
        pPlayer_2->Unk758(&result, &built, &array, value, nullptr, nullptr);
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_DropItem

// @f4 0x140aed6d0
namespace ns_InventoryUserUIUtils_PopulateMenuObj {
class TESObjectREFR;
class BGSInventoryItem;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}
    uint32_t iHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace Scaleform { namespace GFx { class Value; } }

class InventoryUserUIInterfaceEntry {
public:
    uint32_t hInvHandle;
    uint32_t pad04;
    char usStackIndexA[0x18];
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_49;

class BSFixedStringCS {
public:
    ~BSFixedStringCS();
    void* data;
};

class InventoryItemDisplayData {
public:
    InventoryItemDisplayData(ObjectRefHandle ahInventoryRef, const InventoryUserUIInterfaceEntry& arEntry);
    void PopulateFlashObject(Scaleform::GFx::Value& arMenuObj) const;

    BSFixedStringCS sName;
    char pad[0x18];
};

namespace InventoryUserUIUtils {
    void PopulateMenuObj(ObjectRefHandle ahInventoryRef, const InventoryUserUIInterfaceEntry& arEntry, Scaleform::GFx::Value& arMenuObj);
}

// src: PC_PDB_2019 0x140aed6d0
void InventoryUserUIUtils::PopulateMenuObj(ObjectRefHandle ahInventoryRef, const InventoryUserUIInterfaceEntry& arEntry, Scaleform::GFx::Value& arMenuObj)
{
    if (BSTSingletonSDMBase_pinstanceS_49->RequestInventoryItem(arEntry.hInvHandle)) {
        InventoryItemDisplayData displayData(ahInventoryRef, arEntry);
        displayData.PopulateFlashObject(arMenuObj);
    }
}
}   // namespace ns_InventoryUserUIUtils_PopulateMenuObj

// @f4 0x140af2dd0
namespace ns_nsInventoryUserUIInterface_GetInventoryDisplayDamageHelper {
class TESForm {
public:
  char formHeader[0x1a];
  unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESAmmo;

struct RefCounted {
  virtual ~RefCounted() throw();
  mutable long refs;
};
class TBO_InstanceData : public RefCounted {};

class TESObjectWEAP : public TESBoundObject {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char weapData[0x68 - 0x10];
    TESAmmo *pAmmo;
  };
  char weapPad[0x198 - 0x1b];
  InstanceData weaponData; // +0x198: the base form's own instance data
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  BGSObjectInstance(const BGSObjectInstance &arOther) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = pInstanceData;
    if (data && !_InterlockedDecrement(&data->refs))
      delete data;
  }
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &arOther) throw() : BGSObjectInstance(arOther) {}
  BGSObjectInstanceT(TESForm *apObject, TBO_InstanceData *apInstanceData) throw() : BGSObjectInstance(apObject, apInstanceData) {}
};

class ExtraDataList {
public:
  float GetHealthPerc() const throw();
};

class BGSInventoryItem {
public:
  class Stack : public RefCounted {
  public:
    Stack *pNextStack;
    ExtraDataList *pExtra;
  };
  TESBoundObject *pObject;
  Stack *pStackData;
  TBO_InstanceData *GetInstanceData(unsigned int auiStackID) const throw();
  const Stack *GetStackAt(unsigned int auiIndex) const throw();
};

class CombatFormulas {
public:
  static float GetWeaponDisplayDamage(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, const TESAmmo *apAmmo,
                                      float aCondition) throw();
};

namespace nsInventoryUserUIInterface {
float GetInventoryDisplayDamageHelper(const BGSInventoryItem &arItem, unsigned int aStackID);
}

// src: PC_PDB_2019 0x140af2dd0
float nsInventoryUserUIInterface::GetInventoryDisplayDamageHelper(const BGSInventoryItem &arItem, unsigned int aStackID) {
  TESBoundObject *pObject = arItem.pObject;
  BGSObjectInstance objInst(pObject, arItem.GetInstanceData(aStackID));
  BGSObjectInstanceT<TESObjectWEAP> weapInst(arItem.pObject->formType == 0x2b ? BGSObjectInstanceT<TESObjectWEAP>(objInst) : BGSObjectInstanceT<TESObjectWEAP>(0, 0));
  const TESAmmo *pAmmo = arItem.pObject->formType == 0x2c ? reinterpret_cast<TESAmmo *>(objInst.pObject) : 0;
  float fCondition = arItem.GetStackAt(aStackID) ? arItem.GetStackAt(aStackID)->pExtra->GetHealthPerc() : 1.0f;
  if (weapInst.pObject && !pAmmo) {
    if (weapInst.pInstanceData)
      pAmmo = static_cast<TESObjectWEAP::InstanceData *>(weapInst.pInstanceData)->pAmmo;
    else
      pAmmo = static_cast<TESObjectWEAP *>(weapInst.pObject)->weaponData.pAmmo;
  }
  return CombatFormulas::GetWeaponDisplayDamage(weapInst, pAmmo, fCondition);
}
}   // namespace ns_nsInventoryUserUIInterface_GetInventoryDisplayDamageHelper

// @f4 0x140af4380
namespace ns_lambda_35531029_operator_call {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The extra data of an inventory stack.  src: f4decomp_symbols.json (ExtraDataList::CompareListForUI)
class ExtraDataList {
public:
    bool CompareListForUI(const ExtraDataList& other) const;
};

// A BSTSmartPointer<ExtraDataList>.
class Unknown_ExtraPtr {
public:
    ExtraDataList& operator*() const { return *pObject; }
    ExtraDataList* operator->() const { return pObject; }

    ExtraDataList* pObject;
};

class TESBoundObject;

// An inventory item: the form and its stacks.  src: PC_PDB_2019 BGSInventoryItem
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 BGSInventoryItem::Stack
    class Stack {
    public:
        virtual ~Stack();

        uint32_t refCount;
        Stack* spNextStack;
        Unknown_ExtraPtr spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    const Stack* GetStackAt(uint32_t auiIndex) const;

    TESBoundObject* pObject;
    Stack* spStackData;
};

// src: f4decomp_symbols.json (InventoryUserUIUtils::IsValidItem)
namespace InventoryUserUIUtils {
bool IsValidItem(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack);
}
// The block of a BSTSmallArrayHeapAllocator<8>: kept in place while the local bit is set.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
struct Unknown_SmallAllocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        uint16_t* heap;
        uint8_t localData[8];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_SmallFunctor {
    const void* const* vtable;
    Unknown_SmallAllocator* allocator;
};

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

class Unknown_Indices;

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase,
// BSTSmallArrayHeapAllocatorCore::Deallocate, BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> > copy constructor)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTSmallArrayHeapAllocatorCore_Deallocate(Unknown_SmallAllocator* allocator) throw();
void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_BSTArray_u_short_BSTSmallArrayHeapAllocator_8(Unknown_Indices* array, const Unknown_Indices* other) throw();

// A BSTSmallArray<unsigned short,4>: the indices of the stacks that share one entry.
// src: PC_PDB_2019 BSTSmallArray<unsigned short,4>
class Unknown_Indices {
public:
    Unknown_Indices()
    {
        allocator.capacity = 0;
        allocator.local = 1;
        BSTArrayBase_ctor(&base);
    }
    Unknown_Indices(const Unknown_Indices& other) { BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_BSTArray_u_short_BSTSmallArrayHeapAllocator_8(this, &other); }
    ~Unknown_Indices()
    {
        if (allocator.local || allocator.heap) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    uint16_t* GetData()
    {
        uint16_t* pData;
        if (allocator.local) {
            pData = reinterpret_cast<uint16_t*>(allocator.localData);
        } else {
            pData = allocator.heap;
        }
        return pData;
    }

    void Add(const uint16_t& value)
    {
        Unknown_SmallFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        uint32_t at = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint16_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (at != 0xffffffff) {
            new (GetData() + at) uint16_t(value);
        }
    }

    Unknown_SmallAllocator allocator;
    BSTArrayBase base;
};

// A stack and the indices of the stacks that show as one entry.
// src: PC_PDB_2019 BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >
struct Unknown_Entry {
    Unknown_Entry() {}
    Unknown_Entry(const Unknown_Entry& other) : first(other.first), second(other.second) {}

    const BGSInventoryItem::Stack* first;
    Unknown_Indices second;
};

// A position in the entry array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Entry* item) : item(item) {}
    Unknown_Entry& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Entry* item;
};

// A BSScrapArray of entries.
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown_Entry* begin()
    {
        Unknown_Entry* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown_Entry*>(pBuffer);
        }
        return first;
    }
    Unknown_Entry* end()
    {
        Unknown_Entry* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Entry*>(pBuffer) + size;
        }
        return last;
    }

    void Add(const Unknown_Entry& item)
    {
        Unknown_ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t at = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), uiBufferSize, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (at != 0xffffffff) {
            new (static_cast<Unknown_Entry*>(pBuffer) + at) Unknown_Entry(item);
        }
    }
};

enum ForEachResult {
    FOR_EACH_STOP,
    FOR_EACH_CONTINUE
};

// Whether the item has a form and the stack at auiIndex is one the menu shows.
inline bool IsValidStack(const BGSInventoryItem& arItem, uint32_t auiIndex)
{
    return arItem.pObject && arItem.spStackData && InventoryUserUIUtils::IsValidItem(arItem, arItem.GetStackAt(auiIndex));
}

// The lambda: adds the stack's index to every entry that shows the same, or gives a valid stack an entry of its own.
struct Unknown {
    // src: PC_PDB_2019 0x140af4380 (a lambda's operator())
    ForEachResult lambda_35531029_operator_call(const BGSInventoryItem::Stack& arStack) const;

    Unknown_Array& entries;
    uint16_t& index;
    void* unk10;
    const BGSInventoryItem& item;
};

ForEachResult Unknown::lambda_35531029_operator_call(const BGSInventoryItem::Stack& arStack) const
{
    bool found = false;
    for (auto& entry : entries) {        if (!arStack.spExtra->CompareListForUI(*entry.first->spExtra)) {
            entry.second.Add(index);
            found = true;
        }
    }
    if (!found) {
        const BGSInventoryItem& rItem = item;
        if (IsValidStack(rItem, index)) {
            Unknown_Entry newEntry;
            newEntry.first = &arStack;
            newEntry.second.Add(index);
            entries.Add(newEntry);
        }
    }    ++index;
    return FOR_EACH_CONTINUE;
}
}   // namespace ns_lambda_35531029_operator_call

// @f4 0x140af49d0
namespace ns_InventoryUserUIInterface_AddEntries_lambda_670a1832_InventoryUserUIUtils_ItemSorter {
class TESBoundObject;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (current != last) {
            result = visit(*current);
            if (result != BSContainer::kContinue)
                break;
            ++current;
        }
        return result;
    }
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BGSInventoryItem
{
public:
    class Stack;
    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    BSTArray<BGSInventoryItem> Items;  // name is a guess
    float fCachedWeight;               // name is a guess
    BSPointerHandle<TESObjectREFR> hOwner;  // name is a guess
    BSReadWriteLock Lock;              // name is a guess
};

namespace InventoryUserUIUtils { class ItemSorter; }
class InvInterfaceStateChangeEvent;
// Stands for the anonymous <lambda_670a1832acc6ac568eab64bde5e07ede> validation lambda.
class lambda_670a1832acc6ac568eab64bde5e07ede;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class Validator, class Sorter>
    void AddEntries(const Validator& arValidationFunc, const Sorter& arSortingFunc);

    BSPointerHandle<TESObjectREFR> hInventoryRef;
};

// Name is ours: the original is the anonymous <lambda_aca54ab589a798452c1dc4fdbea8c1f1>;
// lambda_aca54ab5_operator_call is its operator().
struct EntryVisitor;
BSContainer::ForEachResult lambda_aca54ab5_operator_call(const EntryVisitor&, BGSInventoryItem&);

struct EntryVisitor
{
    const lambda_670a1832acc6ac568eab64bde5e07ede& validation;
    InventoryUserUIInterface* owner;
    const InventoryUserUIUtils::ItemSorter& sorting;

    BSContainer::ForEachResult operator()(BGSInventoryItem& item) const
    {
        return lambda_aca54ab5_operator_call(*this, item);
    }
};

// src: PC_PDB_2019 0x140af49d0
template <>
void InventoryUserUIInterface::AddEntries(
    const lambda_670a1832acc6ac568eab64bde5e07ede& arValidationFunc,
    const InventoryUserUIUtils::ItemSorter& arSortingFunc)
{
    NiPointer<TESObjectREFR> spcontainerRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hInventoryRef, spcontainerRef);
    if (spcontainerRef) {
        BGSInventoryList* list = spcontainerRef->pInventoryList;
        if (list) {
            EntryVisitor visitor = { arValidationFunc, this, arSortingFunc };
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(list->Lock);
            list->Items.ForEach(visitor);
        }
    }
}
}   // namespace ns_InventoryUserUIInterface_AddEntries_lambda_670a1832_InventoryUserUIUtils_ItemSorter

// @f4 0x140af4ac0
namespace ns_InventoryUserUIInterface_AddEntries_lambda_e104b686_InventoryUserUIUtils_ItemSorter {
class TESBoundObject;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (current != last) {
            result = visit(*current);
            if (result != BSContainer::kContinue)
                break;
            ++current;
        }
        return result;
    }
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BGSInventoryItem
{
public:
    class Stack;
    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    BSTArray<BGSInventoryItem> Items;  // name is a guess
    float fCachedWeight;               // name is a guess
    BSPointerHandle<TESObjectREFR> hOwner;  // name is a guess
    BSReadWriteLock Lock;              // name is a guess
};

class InventoryUserUIUtils
{
public:
    class ItemSorter;
};
class InvInterfaceStateChangeEvent;
// Stands for the anonymous <lambda_e104b686c95ec0310a24d1706b4a9499> validation lambda.
class lambda_e104b686c95ec0310a24d1706b4a9499;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class Validator, class Sorter>
    void AddEntries(const Validator& arValidationFunc, const Sorter& arSortingFunc);

    BSPointerHandle<TESObjectREFR> hInventoryRef;
};

// Name is ours: the original is the anonymous <lambda_446b67ed2d85c90a522e68b9d09ebc57>;
// lambda_446b67ed_operator_call is its operator().
struct EntryVisitor;
BSContainer::ForEachResult lambda_446b67ed_operator_call(const EntryVisitor&, BGSInventoryItem&);

struct EntryVisitor
{
    const lambda_e104b686c95ec0310a24d1706b4a9499& validation;
    InventoryUserUIInterface* owner;
    const InventoryUserUIUtils::ItemSorter& sorting;

    BSContainer::ForEachResult operator()(BGSInventoryItem& item) const
    {
        return lambda_446b67ed_operator_call(*this, item);
    }
};

// src: PC_PDB_2019 0x140af4ac0
template <>
void InventoryUserUIInterface::AddEntries(
    const lambda_e104b686c95ec0310a24d1706b4a9499& arValidationFunc,
    const InventoryUserUIUtils::ItemSorter& arSortingFunc)
{
    NiPointer<TESObjectREFR> spcontainerRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hInventoryRef, spcontainerRef);
    if (spcontainerRef) {
        BGSInventoryList* list = spcontainerRef->pInventoryList;
        if (list) {
            EntryVisitor visitor = { arValidationFunc, this, arSortingFunc };
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(list->Lock);
            list->Items.ForEach(visitor);
        }
    }
}
}   // namespace ns_InventoryUserUIInterface_AddEntries_lambda_e104b686_InventoryUserUIUtils_ItemSorter

// @f4 0x140af4d80
namespace ns_BSTArray_ConditionalRemove_lambda_af13aa08_bool {
class TESBoundObject {
public:
  char formHeader[0x1a];
  unsigned char formType;
};
class BGSInventoryInterface;
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_49;
extern TESBoundObject *BGSInventoryInterface_GetObjectA(const BGSInventoryInterface *,
                                     const unsigned &);
struct InvInterfaceStateChangeEvent {
  unsigned change, index;
};
extern void BSTEventSource_InvInterfaceStateChangeEvent_Notify(void *, const InvInterfaceStateChangeEvent &);
extern void BSTArrayBase_dtor(BSTArrayBase *);

template <class T, unsigned N> class BSTSmallArrayHeapAllocator {
protected:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    T stack[N];
    T *heap;
  };
  T *GetBuffer() { return local ? stack : heap; }
  void BSTSmallArrayHeapAllocatorCore_Deallocate();
};

template <class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>,
                      public BSTArrayBase {
public:
  ~BSTSmallArray() {
    if (this->GetBuffer()) {
      this->BSTSmallArrayHeapAllocatorCore_Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

class InventoryInterface {
public:
  class Handle {
  public:
    unsigned uiID;
    void InventoryInterface_Handle_dtor();
    ~Handle() { InventoryInterface_Handle_dtor(); }
  };
};

class InventoryUserUIInterfaceEntry {
public:
  InventoryInterface::Handle hInvHandle;
  BSTSmallArray<unsigned short, 4> usStackIndexA;
};

struct ObjectList : BSTArrayHeapAllocator, BSTArrayBase {
  bool contains(const TESBoundObject *object) const {
    unsigned index = -1;
    unsigned count = size;
    for (unsigned i = 0; i < count && index == -1; ++i)
      if (static_cast<TESBoundObject **>(data)[i] == object)
        index = i;
    return index != -1;
  }
};
struct InventoryFilter {
  ObjectList *objects;
  bool *excludeWeapons;
  bool *excludeArmor;
};
enum VisitAction { Stop, Continue };
struct RemoveInventoryEntries {
  InventoryFilter *filter;
  unsigned *index;
  void *eventSource;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
  T *values() const { return static_cast<T *>(data); }
  struct Iterator {
    T *entry;
    Iterator(BSTArray &array, unsigned index) {
      entry = !array.size ? 0 : array.values() + index;
    }
    Iterator(const Iterator &other) : entry(other.entry) {}
    ~Iterator() {}
    Iterator &operator=(const Iterator &rhs) {
      if (this != &rhs)
        entry = rhs.entry;
      return *this;
    }
    bool operator!=(const Iterator &rhs) const { return entry != rhs.entry; }
  };

public:
  template <class F>
  void ConditionalRemove(const F &aFunctor, bool abRemoveFast);
  void Remove(unsigned index, unsigned count);
};

typedef BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>
    InventoryArray;
// src: PC_PDB_2019 0x140af4d80
template <>
template <>
void InventoryArray::ConditionalRemove<RemoveInventoryEntries>(
    const RemoveInventoryEntries &aFunctor, bool abRemoveFast) {
  Iterator it(*this, 0);
  VisitAction action = Continue;
  while (action == Continue && it != Iterator(*this, size)) {
    bool remove;
    {
      const InventoryUserUIInterfaceEntry &entry = *it.entry;
      InventoryFilter &filter = *aFunctor.filter;
      ObjectList &list = *filter.objects;
      bool skipArmor = *filter.excludeArmor,
           skipWeapons = *filter.excludeWeapons;
      TESBoundObject *object =
          BGSInventoryInterface_GetObjectA(BSTSingletonSDMBase_pinstanceS_49, entry.hInvHandle.uiID);
      bool valid = object && (!skipWeapons || object->formType != 0x2B) &&
                   (!skipArmor || object->formType != 0x1D) &&
                   list.contains(object);
      (void)valid;
      remove = list.contains(object);
      if (remove) {
        unsigned index = *aFunctor.index;
        InvInterfaceStateChangeEvent event = {1, index};
        BSTEventSource_InvInterfaceStateChangeEvent_Notify(aFunctor.eventSource, event);
      } else
        ++*aFunctor.index;
    }
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(it.entry - values());
        unsigned remaining = size - index - 1, moved = 1;
        if (remaining < moved)
          moved = remaining;
        values()[index].~InventoryUserUIInterfaceEntry();
        MoveItems(values(), index, size - moved, moved,
                  sizeof(InventoryUserUIInterfaceEntry));
        --size;
        it = Iterator(*this, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - values());
        Remove(index, 1);
        it = Iterator(*this, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_af13aa08_bool

// @f4 0x140af6110
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_232f0e82 {
struct BSReadWriteLock
{
    void LockForRead();
    void UnlockRead();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLockValue;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const_iterator(const T* apCur) : pCur(apCur) {}
        const_iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const const_iterator& arRHS) const { return pCur != arRHS.pCur; }
        const T& operator*() const { return *pCur; }
        const T* operator->() const { return pCur; }
        const T* pCur;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

template <class T>
class BSScrapArray;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct TESForm
{
    void* pVtable;
    uint64_t uiFlagsAndID;
    uint64_t pFileAndSource;
    uint16_t usUnk18;
    uint8_t cFormType;
};

class BGSInventoryItem
{
public:
    class Stack;

    uint32_t GetEquippedStackID() const;
    const Stack* GetStackAt(uint32_t auiStackID) const;

    TESForm* pObject;
    Stack* pStackData;
};

bool BGSInventoryItem_IsEquipped_u_int(const BGSInventoryItem* apItem, uint32_t auiIndex);

namespace PipboyInventoryUtils
{
    void FillDamageTypeInfo(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack,
                            BSScrapArray<BSTTuple<uint32_t, float> >& arDamageTypes);
}

struct BGSInventoryList
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    BSTArray<BGSInventoryItem> aData;
    uint64_t unk70;
    BSReadWriteLock kLock;
};

struct FillEquippedDamageTypesFunctor
{
    void operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.pObject->cFormType == 0x2b)
        {
            const BGSInventoryItem::Stack* pStack = arItem.GetStackAt(arItem.GetEquippedStackID());
            PipboyInventoryUtils::FillDamageTypeInfo(arItem, pStack, *pDamageTypes);
        }
    }

    BSScrapArray<BSTTuple<uint32_t, float> >* pDamageTypes;
};

class TESObjectREFR
{
public:
    void ForEachEquippedItem(const FillEquippedDamageTypesFunctor& arFunctor) const;

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0;
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 0x140af6110
void TESObjectREFR::ForEachEquippedItem(const FillEquippedDamageTypesFunctor& arFunctor) const
{
    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kReadLock(pList->kLock);
        BSTArray<BGSInventoryItem>::const_iterator it = pList->aData.begin();
        BSTArray<BGSInventoryItem>::const_iterator itEnd = pList->aData.end();
        for (; it != itEnd; ++it)
        {
            if (BGSInventoryItem_IsEquipped_u_int(&(*it), 0))
            {
                arFunctor(*it);
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_232f0e82

// @f4 0x140af61d0
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_446b67ed {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_446b67ed(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_7438e4e3(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_446b67ed(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_446b67ed(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_7438e4e3(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_446b67ed

// @f4 0x140af6260
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_0c8daead {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0c8daead(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_5ea149dd(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_0c8daead(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0c8daead(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_5ea149dd(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_0c8daead

// @f4 0x140af62f0
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_aca54ab5 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aca54ab5(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_8a561355(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_aca54ab5(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aca54ab5(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_8a561355(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_aca54ab5

// @f4 0x140af80e0
namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Remove {
extern void BSTArrayBase_dtor(BSTArrayBase*);

template<class T, unsigned N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        T stack[N];
        T* heap;
    };
    T* GetBuffer() { return local ? stack : heap; }
    void BSTSmallArrayHeapAllocatorCore_Deallocate();
};

template<class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase {
public:
    ~BSTSmallArray()
    {
        if (this->GetBuffer()) {
            this->BSTSmallArrayHeapAllocatorCore_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class InventoryInterface {
public:
    class Handle {
        unsigned uiID;
        void InventoryInterface_Handle_dtor();
    public:
        ~Handle() { InventoryInterface_Handle_dtor(); }
    };
};

class InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

extern void BSTArray_DestructItems_HUDQuickContainerDataModel_13(void *self, unsigned int aiStartIndex, unsigned int aiCount);

template <>
// src: PC_PDB_2019 0x140af80e0
void BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        InventoryUserUIInterfaceEntry* item = static_cast<InventoryUserUIInterfaceEntry*>(data);
        if (item) {
            unsigned count = size;
            for (unsigned i = 0; i < count; ++i, ++item)
                item->~InventoryUserUIInterfaceEntry();
            size = 0;
        }
    } else {
        BSTArray_DestructItems_HUDQuickContainerDataModel_13(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(InventoryUserUIInterfaceEntry));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Remove
