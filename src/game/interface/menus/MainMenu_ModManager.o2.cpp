// Functions of game/interface/menus/MainMenu_ModManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <functional>
#include <windows.h>
#include <stdint.h>

// @f4 0x140b74050
namespace ns_ModManager_FixModDependencies {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString destructor)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

const char* BSFixedString_QString(const BSFixedString* string);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

static const uint32_t kUnknown_NameReserve = 32;

template <class T>
inline void Unknown_Destroy(T* items, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i) {
        items[i].~T();
    }
}

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray<BSFixedString>.
struct Unknown_Names {
    Unknown_Names()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSFixedString* Data() const { return static_cast<BSFixedString*>(allocator.data); }

    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }

    Unknown_Iterator<BSFixedString> begin() const
    {
        BSFixedString* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return Unknown_Iterator<BSFixedString>(first);
    }

    Unknown_Iterator<BSFixedString> end() const
    {
        BSFixedString* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<BSFixedString>(last);
    }

    void Release()
    {
        BSFixedString* items = Data();
        if (items) {
            Unknown_Destroy(items, base.size);
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class Unknown_Form;

// A BSTArray of forms.
struct Unknown_Forms {
    Unknown_Forms()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    Unknown_Form** Data() const { return static_cast<Unknown_Form**>(allocator.data); }

    void Push(Unknown_Form* form)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Form*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown_Form*(form);
        }
    }

    void Release()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A form found by name.
class Unknown_Form {
public:
    bool TESFile_CheckMastersPresent();
    bool TESFile_GetChecked();
    void TESFile_SetChecked(bool value);
};

// The table that finds forms by editor name.
class Unknown_Table {
public:
    Unknown_Form* TESDataHandler_GetListFile(const char* name);
};

extern Unknown_Table* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void PluginsFile_CollectFiles(Unknown_Names* names, uint32_t flags);
void PluginsFile_WriteOut(Unknown_Forms* forms);
bool PluginsFile_SupportsBackup();
void PluginsFile_Backup(uint32_t value);

namespace ModManager {

// Looks up the forms named in the list and hands them on.  src: PC_PDB_2019 0x140b74050
void FixModDependencies()
{
    Unknown_Names names;
    names.Reserve(kUnknown_NameReserve);
    Unknown_Forms forms;
    PluginsFile_CollectFiles(&names, 0);
    for (auto& name : names) {
        Unknown_Table* table = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        Unknown_Form* form = table->TESDataHandler_GetListFile(BSFixedString_QString(&name));
        if (form) {
            if (!form->TESFile_CheckMastersPresent() && form->TESFile_GetChecked()) {
                form->TESFile_SetChecked(false);
            }
            forms.Push(form);
        }
    }
    PluginsFile_WriteOut(&forms);
    if (PluginsFile_SupportsBackup()) {
        PluginsFile_Backup(0);
    }
    forms.Release();
    names.Release();
}

} // namespace ModManager
}   // namespace ns_ModManager_FixModDependencies

// @f4 0x140b74250
namespace ns_MainMenu_ModManager_lambda_62b8d407_operator_call {
// src: PC_PDB_2019 0x140b74250 (declaration types; members are read and written at byte offsets)

extern uint64_t BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
bool TESFile_CheckMastersPresent(uint8_t*);
bool TESFile_GetChecked(uint8_t*);
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);
uint8_t* TESDataHandler_GetListFile(uint8_t*, uint8_t*);
uint8_t* BSFixedString_QString(uint8_t*);
void TESFile_SetChecked(uint8_t*, bool);

uint32_t MainMenu_ModManager_lambda_62b8d407_operator_call(uint64_t a0, uint64_t a1)
{
    uint64_t l18[2];
    uint64_t t0;
    uint8_t* r1;
    uint8_t* r2;
    bool r3;
    bool r4;
    uint64_t t5;
    uint32_t t6;
    uint32_t r7;
    t0 = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    r1 = BSFixedString_QString((uint8_t*)a1);
    r2 = TESDataHandler_GetListFile((uint8_t*)t0, r1);
    if (((uint64_t)r2 != (uint64_t)0)) {
        r3 = TESFile_CheckMastersPresent(r2);
        if (((uint8_t)r3 == (uint8_t)0x0)) {
            r4 = TESFile_GetChecked(r2);
            if (((uint8_t)r4 != (uint8_t)0x0)) {
                TESFile_SetChecked(r2, false);
            }
        }
        t5 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
        t6 = *(uint32_t*)((uint8_t*)(uint8_t*)t5 + 0x8);
        *(uint64_t*)((uint8_t*)l18) = (uint64_t)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        *(uint64_t*)((uint8_t*)l18 + 0x8) = t5;
        r7 = BSTArrayBase_AddUninitialized((uint8_t*)(t5 + (uint64_t)0x10), ((uint8_t*)l18), t6, 8);
        if ((r7 != 0xffffffffu)) {
            if (((*(uint64_t*)((uint8_t*)(uint8_t*)t5) + ((uint64_t)r7 * (uint64_t)8)) != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t5) + ((uint64_t)r7 * (uint64_t)8))) = (uint64_t)r2;
                return 1;
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace ns_MainMenu_ModManager_lambda_62b8d407_operator_call

// @f4 0x140b74890
namespace ns_ModManager_VirtualKeyboardDone {
extern unsigned int ModManager_QueuedActions;
extern char ModManager_strEnteredText[];
unsigned __int64 BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, unsigned __int64, unsigned int);

void ModManager_VirtualKeyboardDone(void*, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = BSStringT_char_1_DynamicMemoryManagementPol_Set(ModManager_strEnteredText, auiArg1, 0);
	unsigned __int64 v0 = r0;
	ModManager_QueuedActions = ModManager_QueuedActions | 8;
}
}   // namespace ns_ModManager_VirtualKeyboardDone

// @f4 0x140b748c0
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_ConfirmCloseManager {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// A receiver of a message box's answer.  src: PC_PDB_2019 (class name)
class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
};

// How a message box warns.  src: PC_PDB_2019 (enum name)
enum WARNING_TYPES {
    kWarning_ModManager = 0x14,
};

// Shows the game's message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateYesNoMessage(const char* title, const char* body, IMessageBoxCallback* callback, WARNING_TYPES type,
                            bool flag1, bool flag2);
};

// The message box singleton.  src: reasoned
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kInstallMod = 0xb,
    };

    // Closes the menu when the user answers yes.  src: PC_PDB_2019 (class name); layout src: reasoned (0x10 bytes)
    class CloseModManager_ConfirmCallback : public IMessageBoxCallback {
    public:
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        CloseModManager_ConfirmCallback() : answer(0) {}
        int answer;
    };

    // The menu's movie root.  src: reasoned
    extern Scaleform::GFx::Value ModManager_ManagerObj;

    // src: PC_PDB_2019 (bound names)
    bool WaitingOnAsyncTask(ASYNC_REQUEST_TYPE type);
    void ConfirmCloseManager();
}

// Asks the user to confirm closing the menu while an install is still running; otherwise closes it.
// src: PC_PDB_2019 0x140b748c0
void ModManager::ConfirmCloseManager()
{
    if (WaitingOnAsyncTask(kInstallMod)) {
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager->CreateYesNoMessage("", "$CloseModManager_Confirm", new CloseModManager_ConfirmCallback(),
                                          kWarning_ModManager, true, false);
    } else {
        ModManager_ManagerObj.Invoke("onConfirmCloseManager", 0, 0, 0);
    }
}
}   // namespace ns_ModManager_ConfirmCloseManager
#pragma pop_macro("SF_INLINE")

// @f4 0x140b749c0
namespace ns_MainMenu_ModManager_lambda_e7ce949c_operator_call {
// src: PC_PDB_2019 0x140b749c0

struct FileEntry {
    const char* name;
    uint64_t unk08;
};

struct FileList {
    FileEntry* entries;
    uint64_t unk08;
    uint32_t count;
    bool empty() const { return count == 0; }
    FileEntry* begin() const { return empty() ? 0 : entries; }
    FileEntry* end() const { return empty() ? 0 : entries + count; }
};

struct LoadContext {
    char* nameBuffer;
    FileList* files;
    void* extra;
};

struct Parser {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};


void BSSystemFileStorage_ctor(Parser* parser, const char* path, uint32_t first, uint32_t second);
bool BSSystemFileStorage_IsGood(Parser* parser);
void BSSystemFileStorage_dtor(Parser* parser);
void ModManagerPluginUtility_GetPluginFilesFromManifest(Parser* parser, void* extra);

uint32_t MainMenu_ModManager_lambda_e7ce949c_operator_call(LoadContext* context, const char* path)
{
    const char* baseName = strrchr(path, '/') + 1;
    const char* dash = strchr(path, '-');
    const char* dot = strrchr(path, '.');

    memset(context->nameBuffer, 0, 0x104);

    if (dash != 0 && dot != 0 && _stricmp(dot, ".manifest") == 0) {
        size_t length = (size_t)(dash - baseName);
        strncpy_s(context->nameBuffer, length + 1, baseName, length);

        FileList* files = context->files;
        FileEntry* entry = files->begin();
        FileEntry* end = files->end();
        for (; entry != end; ++entry) {
            const char* name = entry->name;
            if (_stricmp(name != 0 ? name : "", context->nameBuffer) == 0) {
                Parser parser;
                BSSystemFileStorage_ctor(&parser, path, 0, 0);
                if (BSSystemFileStorage_IsGood(&parser)) {
                    ModManagerPluginUtility_GetPluginFilesFromManifest(&parser, context->extra);
                    BSSystemFileStorage_dtor(&parser);
                    break;
                }
                BSSystemFileStorage_dtor(&parser);
            }
        }
    }
    return 1;
}
}   // namespace ns_MainMenu_ModManager_lambda_e7ce949c_operator_call

// @f4 0x140b74b30
namespace ns_MainMenu_ModManager_lambda_feb02213_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool MainMenu_ModManager_lambda_feb02213_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_MainMenu_ModManager_lambda_feb02213_operator_call

// @f4 0x140b74bb0
namespace ns_MainMenu_ModManager_lambda_e6275988_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MainMenu_ModManager_lambda_e6275988_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_MainMenu_ModManager_lambda_e6275988_operator_call

// @f4 0x140b74c40
namespace ns_MainMenu_ModManager_lambda_264e59af_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MainMenu_ModManager_lambda_264e59af_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_MainMenu_ModManager_lambda_264e59af_operator_call

// @f4 0x140b74c60
namespace ns_MainMenu_ModManager_lambda_264e59af_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool MainMenu_ModManager_lambda_264e59af_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_MainMenu_ModManager_lambda_264e59af_helper_func_cdecl

// @f4 0x140b74cb0
namespace ns_MainMenu_ModManager_lambda_f5fed94e_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MainMenu_ModManager_lambda_f5fed94e_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MainMenu_ModManager_lambda_f5fed94e_operator_call

// @f4 0x140b74d00
namespace ns_MainMenu_ModManager_lambda_f5fed94e_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MainMenu_ModManager_lambda_f5fed94e_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MainMenu_ModManager_lambda_f5fed94e_helper_func_cdecl

// @f4 0x140b74ec0
namespace ns_BSTArray_Add_MainMenu_ModManager {
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
extern void BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, void*, uint32_t);

struct Functor {
    void* vftable;
    void* allocator;
};

struct Elem {
    uint64_t m_o0;
    uint32_t m_o8;
    uint32_t m_oc;
};

struct Obj {
    uint64_t m_o0;
    Elem* m_o8;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[1];
};

uint32_t BSTArray_Add_MainMenu_ModManager(Obj* self, void* src) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(self->m_o18, &functor, self->m_o10, 0x10);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        Elem* elem = self->m_o8 + idx;
        if (elem) {
            elem->m_o0 = 0;
            elem->m_o8 = 0;
            BSStringT_char_1_DynamicMemoryManagementPol_Set(elem, src, 0);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_MainMenu_ModManager

// @f4 0x140b74f50
namespace ns_AddUnique_BSStringT {
void BSTArray_Add_CreationClubMenu(void*, void*);
uint32_t Find_BSStringT();

void AddUnique_BSStringT(void* object, void* object2)
{
    if (Find_BSStringT() == -1) {
        BSTArray_Add_CreationClubMenu(object, object2);
    }
}
}   // namespace ns_AddUnique_BSStringT
