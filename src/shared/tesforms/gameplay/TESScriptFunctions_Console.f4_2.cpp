// Functions of shared/tesforms/gameplay/TESScriptFunctions_Console in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"

// @f4 0x140528520
namespace ns_Script_CallPapyrusFunction {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);

    const char* pData;
};

// A BSScrapArray<BSFixedString>.  src: PC_PDB_2019 BSScrapArray
class Unknown_StringArray {
public:
    explicit Unknown_StringArray(uint32_t auiCount)
    {
        BSTArrayBase_ctor(&base);
        base.size = 0;
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        bool reserved = BSTArrayBase_InitialReserve(&base, functor, auiCount, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (reserved) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            for (uint32_t i = 0; i < auiCount; ++i) {
                if (item) {
                    new (item) BSFixedString();
                }
                ++item;
            }
            base.size = auiCount;
        }
    }
    ~Unknown_StringArray()
    {
        if (allocator.pBuffer) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString& operator[](uint32_t auiIndex) { return static_cast<BSFixedString*>(allocator.pBuffer)[auiIndex]; }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool CallGlobalPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
    static bool CallPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// The handle policy of the script virtual machine.  src: PC_PDB_2019 BSScript::IObjectHandlePolicy
class Unknown_HandlePolicy {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t auiType, const void* apObject);
};

// The script virtual machine, an intrusively ref-counted object.  src: PC_PDB_2019 BSScript::IVirtualMachine
class Unknown_VirtualMachine {
public:
    virtual ~Unknown_VirtualMachine();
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
    virtual Unknown_HandlePolicy& GetObjectHandlePolicy();

    uint32_t uiRefCount;
};

// BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>.
class Unknown_VMPtr {
public:
    Unknown_VMPtr(Unknown_VirtualMachine* apObject) : pObject(nullptr)
    {
        if (apObject) {
            pObject = apObject;
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
        }
    }
    ~Unknown_VMPtr()
    {
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0) {
            delete pObject;
        }
    }

    Unknown_VirtualMachine* operator->() const { return pObject; }

    Unknown_VirtualMachine* pObject;
};

// The game's script machine holder; its virtual machine at 0xb0.  src: PC_PDB_2019 GameVM
struct Unknown_GameVM {
    uint64_t unk00;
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
    uint64_t unka0;
    uint64_t unka8;
    Unknown_VirtualMachine* spVirtualMachine;
};

extern Unknown_GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

// Calls a global papyrus function by its "script.function" name.  src: PC_PDB_2019 0x140533d20
// (`anonymous namespace'::DispatchPapyrusFunction)
bool DispatchPapyrusFunction(uint64_t aHandle, const char* const apCurParamString, const Unknown_StringArray& arParams, const Script* const apScript, const ScriptLocals* const apScriptLocals);

// src: PC_PDB_2019 0x140528520
bool Script::CallPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char papyrusFunctionAndScriptName[512] = "";
    char papyrusArgs[10][512] = { "", "", "", "", "", "", "", "", "", "" };
    bool result = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, papyrusFunctionAndScriptName,
            papyrusArgs[0], papyrusArgs[1], papyrusArgs[2], papyrusArgs[3], papyrusArgs[4], papyrusArgs[5], papyrusArgs[6], papyrusArgs[7], papyrusArgs[8], papyrusArgs[9])) {
        if (apRefObject && papyrusFunctionAndScriptName[0] != '\0') {
            Unknown_StringArray kparams(10);
            for (uint32_t i = 0; i < 10; ++i) {
                kparams[i] = papyrusArgs[i];
            }
            Unknown_VMPtr spvm(BSTSingletonSDMBase_pinstanceS_GameVM->spVirtualMachine);
            result = DispatchPapyrusFunction(spvm->GetObjectHandlePolicy().GetHandleForObject(apRefObject->cFormType, apRefObject), papyrusFunctionAndScriptName, kparams, apScript, apScriptLocals);
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("No reference selected or no function given");
        }
    }
    return result;
}
}   // namespace ns_Script_CallPapyrusFunction

// @f4 0x1405288f0
namespace ns_Script_CallQuestPapyrusFunction {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);

    const char* pData;
};

// A BSScrapArray<BSFixedString>.  src: PC_PDB_2019 BSScrapArray
class Unknown_StringArray {
public:
    explicit Unknown_StringArray(uint32_t auiCount)
    {
        BSTArrayBase_ctor(&base);
        base.size = 0;
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        bool reserved = BSTArrayBase_InitialReserve(&base, functor, auiCount, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (reserved) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            for (uint32_t i = 0; i < auiCount; ++i) {
                if (item) {
                    new (item) BSFixedString();
                }
                ++item;
            }
            base.size = auiCount;
        }
    }
    ~Unknown_StringArray()
    {
        if (allocator.pBuffer) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString& operator[](uint32_t auiIndex) { return static_cast<BSFixedString*>(allocator.pBuffer)[auiIndex]; }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool CallQuestPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// The handle policy of the script virtual machine.  src: PC_PDB_2019 BSScript::IObjectHandlePolicy
class Unknown_HandlePolicy {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t auiType, const void* apObject);
};

// The script virtual machine, an intrusively ref-counted object.  src: PC_PDB_2019 BSScript::IVirtualMachine
class Unknown_VirtualMachine {
public:
    virtual ~Unknown_VirtualMachine();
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
    virtual Unknown_HandlePolicy& GetObjectHandlePolicy();

    uint32_t uiRefCount;
};

// BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>.
class Unknown_VMPtr {
public:
    Unknown_VMPtr(Unknown_VirtualMachine* apObject) : pObject(nullptr)
    {
        if (apObject) {
            pObject = apObject;
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
        }
    }
    ~Unknown_VMPtr()
    {
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0) {
            delete pObject;
        }
    }

    Unknown_VirtualMachine* operator->() const { return pObject; }

    Unknown_VirtualMachine* pObject;
};

// The game's script machine holder; its virtual machine at 0xb0.  src: PC_PDB_2019 GameVM
struct Unknown_GameVM {
    uint64_t unk00;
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
    uint64_t unka0;
    uint64_t unka8;
    Unknown_VirtualMachine* spVirtualMachine;
};

extern Unknown_GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

// Calls a global papyrus function by its "script.function" name.  src: PC_PDB_2019 0x140533d20
// (`anonymous namespace'::DispatchPapyrusFunction)
bool DispatchPapyrusFunction(uint64_t aHandle, const char* const apCurParamString, const Unknown_StringArray& arParams, const Script* const apScript, const ScriptLocals* const apScriptLocals);

// A quest form; its form type byte at 0x1a.  src: PC_PDB_2019 TESForm
class Unknown_Quest {
public:
    virtual ~Unknown_Quest();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: PC_PDB_2019 0x1405288f0
bool Script::CallQuestPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    Unknown_Quest* pquest = nullptr;
    char papyrusFunctionAndScriptName[512] = "";
    char papyrusArgs[10][512] = { "", "", "", "", "", "", "", "", "", "" };
    bool result = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest, papyrusFunctionAndScriptName,
            papyrusArgs[0], papyrusArgs[1], papyrusArgs[2], papyrusArgs[3], papyrusArgs[4], papyrusArgs[5], papyrusArgs[6], papyrusArgs[7], papyrusArgs[8], papyrusArgs[9])) {
        if (pquest && papyrusFunctionAndScriptName[0] != '\0') {
            Unknown_StringArray kparams(10);
            for (uint32_t i = 0; i < 10; ++i) {
                kparams[i] = papyrusArgs[i];
            }
            Unknown_VMPtr spvm(BSTSingletonSDMBase_pinstanceS_GameVM->spVirtualMachine);
            result = DispatchPapyrusFunction(spvm->GetObjectHandlePolicy().GetHandleForObject(pquest->formType, pquest), papyrusFunctionAndScriptName, kparams, apScript, apScriptLocals);
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("No quest or function given");
        }
    }
    return result;
}
}   // namespace ns_Script_CallQuestPapyrusFunction

// @f4 0x140528cd0
namespace ns_Script_CallGlobalPapyrusFunction {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);

    const char* pData;
};

// A BSScrapArray<BSFixedString>.  src: PC_PDB_2019 BSScrapArray
class Unknown_StringArray {
public:
    explicit Unknown_StringArray(uint32_t auiCount)
    {
        BSTArrayBase_ctor(&base);
        base.size = 0;
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        bool reserved = BSTArrayBase_InitialReserve(&base, functor, auiCount, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (reserved) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            for (uint32_t i = 0; i < auiCount; ++i) {
                if (item) {
                    new (item) BSFixedString();
                }
                ++item;
            }
            base.size = auiCount;
        }
    }
    ~Unknown_StringArray()
    {
        if (allocator.pBuffer) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString& operator[](uint32_t auiIndex) { return static_cast<BSFixedString*>(allocator.pBuffer)[auiIndex]; }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool CallGlobalPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// The handle policy of the script virtual machine.  src: PC_PDB_2019 BSScript::IObjectHandlePolicy
class Unknown_HandlePolicy {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint64_t EmptyHandle();
};

// The script virtual machine, an intrusively ref-counted object.  src: PC_PDB_2019 BSScript::IVirtualMachine
class Unknown_VirtualMachine {
public:
    virtual ~Unknown_VirtualMachine();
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
    virtual Unknown_HandlePolicy& GetObjectHandlePolicy();

    uint32_t uiRefCount;
};

// BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>.
class Unknown_VMPtr {
public:
    Unknown_VMPtr(Unknown_VirtualMachine* apObject) : pObject(nullptr)
    {
        if (apObject) {
            pObject = apObject;
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
        }
    }
    ~Unknown_VMPtr()
    {
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0) {
            delete pObject;
        }
    }

    Unknown_VirtualMachine* operator->() const { return pObject; }

    Unknown_VirtualMachine* pObject;
};

// The game's script machine holder; its virtual machine at 0xb0.  src: PC_PDB_2019 GameVM
struct Unknown_GameVM {
    uint64_t unk00[22];
    Unknown_VirtualMachine* spVirtualMachine;
};

extern Unknown_GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

// Calls a global papyrus function by its "script.function" name.  src: PC_PDB_2019 0x140533d20
// (`anonymous namespace'::DispatchPapyrusFunction)
bool DispatchPapyrusFunction(uint64_t aHandle, const char* const apCurParamString, const Unknown_StringArray& arParams, const Script* const apScript, const ScriptLocals* const apScriptLocals);

// src: PC_PDB_2019 0x140528cd0
bool Script::CallGlobalPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char papyrusFunctionAndScriptName[512] = "";
    char papyrusArgs[10][512] = { "", "", "", "", "", "", "", "", "", "" };
    bool result = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, papyrusFunctionAndScriptName,
            papyrusArgs[0], papyrusArgs[1], papyrusArgs[2], papyrusArgs[3], papyrusArgs[4], papyrusArgs[5], papyrusArgs[6], papyrusArgs[7], papyrusArgs[8], papyrusArgs[9])) {
        if (papyrusFunctionAndScriptName[0] != '\0') {
            Unknown_StringArray kparams(10);
            for (uint32_t i = 0; i < 10; ++i) {
                kparams[i] = papyrusArgs[i];
            }
            Unknown_VMPtr spvm(BSTSingletonSDMBase_pinstanceS_GameVM->spVirtualMachine);
            result = DispatchPapyrusFunction(spvm->GetObjectHandlePolicy().EmptyHandle(), papyrusFunctionAndScriptName, kparams, apScript, apScriptLocals);
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("No function given");
        }
    }
    return result;
}
}   // namespace ns_Script_CallGlobalPapyrusFunction

// @f4 0x14053c6c0
namespace ns_UIMessageQueue_AddMessage_ConsoleData {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};

struct Object {
    virtual ~Object();
};

struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct Container {
    char field_000[8];
    SmallArray array;
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, int spin);
void UIMessage_SetMenuAndType(Object* object, void* source, int count);

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Hands an object to a helper, then appends it to the container's array under the lock.
void UIMessageQueue_AddMessage_ConsoleData(Container* self, void* source, int count, Object** objectSlot)
{
    SpinLockGuard guard(&self->lock);
    UIMessage_SetMenuAndType(*objectSlot, source, count);
    Object* object = *objectSlot;
    *objectSlot = 0;
    SmallArray* array = &self->array;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    Object** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<Object**>(&array->allocator.localData) : static_cast<Object**>(array->allocator.heapData);
    Object** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace ns_UIMessageQueue_AddMessage_ConsoleData
