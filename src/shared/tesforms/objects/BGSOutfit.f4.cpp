// Functions of shared/tesforms/objects/BGSOutfit in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1402f8410
namespace ns_BGSOutfit_dtor {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct StoredArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

class TESForm_dtor_
{
public:
    virtual ~TESForm_dtor_();

    char pad08[0x20 - 0x8];
};

// src: RTTI (vtable ??_7BGSOutfit@@6B@)
class BGSOutfit : public TESForm_dtor_
{
public:
    virtual ~BGSOutfit();

    StoredArray items;    // 0x20
};

BGSOutfit::~BGSOutfit()
{
    StoredArray* a = &items;
    {
        ScopedMemoryContext scope(0x62);
        if (a->allocator.data) {
            a->allocator.Deallocate();
            a->entries.size = 0;
        }
    }
}
}   // namespace ns_BGSOutfit_dtor

// @f4 0x1402f84c0
namespace ns_BGSOutfit_ClearData {
// The thread-local dword at TLS offset 0x9C0.  src: reasoned name
// (the slot ScopedThreadValue swaps; etMemContextS_2 is the .tls template slot)
extern "C" __declspec(thread) uint32_t etMemContextS_2;

// Saves the thread marker and replaces it for the object's lifetime.
// src: reasoned name (the engine's scoped thread value)
struct ScopedThreadValue {
    uint32_t saved;  // 0x00

    explicit ScopedThreadValue(uint32_t value)
    {
        uint32_t* address = &etMemContextS_2;
        saved = *address;
        *address = value;
    }

    ~ScopedThreadValue()
    {
        etMemContextS_2 = saved;
    }
};

// The pointer array the outfit keeps at +0x20.  src: reasoned name
struct Array {
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10
};

// The outfit whose array is released.  src: pack owner (BGSOutfit, vtable slot 8)
struct BGSOutfit {
    uint8_t pad000[0x20];  // 0x00
    Array array;           // 0x20
};

// Swaps the thread marker and releases the outfit's array block.
// src: reasoned name (BGSOutfit vtable slot 8)
void BGSOutfit_ClearData(BGSOutfit* self)
{
    ScopedThreadValue guard(0x62);

    Array* array = &self->array;
    if (array->alloc.data)
    {
        array->alloc.Deallocate();
        array->base.size = 0;
    }
}
}   // namespace ns_BGSOutfit_ClearData

// @f4 0x1402f8530
namespace ns_BGSOutfit_Load {
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS_2) { etMemContextS_2 = value; }
    ~Unknown_ContextScope() { etMemContextS_2 = saved; }

    uint32_t saved;
};

// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_OBND = 0x444e424f,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414d56,
    CHUNK_OBTE = 0x4554424f,
    CHUNK_OBTL = 0x544c424f,
    CHUNK_OBML = 0x4c4d424f,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4e525450,
    CHUNK_INAM = 0x4d414e49
};

// The plugin file being read.  src: f4decomp_symbols.json (TESFile), PC_PDB_2019 (m_actualChunkSize)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint32_t unk2b0;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// A thread's scrap heap.  src: f4decomp_symbols.json
class ScrapHeap {
public:
    void* Allocate(size_t auiSize, size_t auiAlignment);
    void Deallocate(void* apMemory);
};

// The engine's memory manager.  src: f4decomp_symbols.json
class MemoryManager {
public:
    // A scrap-heap block freed when it goes out of scope.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer)
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static MemoryManager& GetSingleton();
};

// The memory manager and its init state.  src: f4decomp_symbols.json
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BGSMod {
namespace Template {
// src: f4decomp_symbols.json (BGSMod::Template::Items::Load)
class Items {
public:
    void Load(TESFile* apFile);
};
}
}

// src: PC_PDB_2019 TESForm
class TESForm {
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
    virtual void Unk158(TESFile* apFile);
    virtual void Unk160();
    virtual void Unk168(TESFile* apFile);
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
    virtual void Unk1d8(const char* apEditorID);
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual BGSMod::Template::Items* Unk220();

    void LoadForm(TESFile* apFile);
    void SetInitialized(bool abInit);
    void LoadVMData(TESFile* apFile) const;
    void LoadSoundTagComponent(TESFile* apFile);

    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray<TESForm*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Reserve(uint32_t auiCount)
    {
        uint32_t newSize = size + auiCount;
        if (newSize > capacity) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = this;
            BSTArrayBase_SetAllocSize(this, functor, capacity, newSize, sizeof(TESForm*));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        }
    }
};

// An outfit: the list of items it puts on an actor.  src: PC_PDB_2019 BGSOutfit
class BGSOutfit : public TESForm {
public:
    bool Load(TESFile* apFile);

    Unknown_FormArray OutfitItemA;
};

// Reads the outfit: the common form chunks and the form IDs of its items, resolved later.  src: PC_PDB_2019 0x1402f8530
bool BGSOutfit::Load(TESFile* apFile)
{
    Unknown_ContextScope contextScope(0x62);
    LoadForm(apFile);
    SetInitialized(false);
    for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
        switch (eChunk) {
        case CHUNK_OBND:
            Unk158(apFile);
            break;
        case CHUNK_EDID: {
            Unknown_ContextScope editorScope(0x62);
            MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
            char* pEditorID = static_cast<char*>(buffer.pPtr);
            apFile->GetChunkData(pEditorID, apFile->m_actualChunkSize);
            Unk1d8(pEditorID);
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBTL:
        case CHUNK_OBML: {
            BGSMod::Template::Items* pItems = Unk220();
            if (pItems) {
                pItems->Load(apFile);
            }
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            Unk168(apFile);
            break;
        case CHUNK_INAM: {
            uint32_t uiChunkSize = apFile->m_actualChunkSize;
            uint32_t uiCount = uiChunkSize >> 2;
            uint32_t* pFormIDs = static_cast<uint32_t*>(MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(uiChunkSize, 8));
            apFile->GetChunkData(pFormIDs, uiCount * 4);
            Unknown_FormArray& items = OutfitItemA;
            items.Reserve(uiCount);
            for (uint32_t i = 0; i < uiCount; ++i) {
                TESForm* pItem = reinterpret_cast<TESForm*>(static_cast<uintptr_t>(pFormIDs[i]));
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &items;
                uint32_t index = items.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), items.capacity, sizeof(TESForm*));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                TESForm** pSlot = static_cast<TESForm**>(items.data) + index;
                if (pSlot) {
                    *pSlot = pItem;
                }
            }
            MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(pFormIDs);
            break;
        }
        }
        if (!apFile->NextChunk()) {
            break;
        }
    }
    return true;
}
}   // namespace ns_BGSOutfit_Load

// @f4 0x1402f8880
namespace ns_BGSOutfit_InitItemImpl {
class TESFile;

enum FormType {
    kFormTypeArmor = 0x1D,
    kFormTypeLeveledItem = 0x38,
};

class TESForm {
public:
    virtual void InitItemImpl();
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    static TESForm* GetFormByNumericID(uint32_t formID);

protected:
    bool IsInitialized() const { return (formFlags >> 3) & 1; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

public:
    FormType GetFormType() const { return static_cast<FormType>(formType); }
};

void SetDwordBitAt10Mask8(uint32_t* form, bool initialized);

enum MEM_CONTEXT { kFormMemoryContext = 0x62 };
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

private:
    MEM_CONTEXT previous;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    void Remove(uint32_t index) {
        if (this->size == 1) {
            if (this->data)
                this->size = 0;
        } else {
            void* items = this->data;
            this->MoveItems(items, index, index + 1, this->size - index - 1, sizeof(T));
            --this->size;
        }
    }
};

class BGSOutfit : public TESForm {
public:
    virtual void InitItemImpl();

private:
    BSTArray<TESForm*> OutfitItemA;
};

// src: PC_PDB_2019 0x1402f8880
void BGSOutfit::InitItemImpl() {
    AutoMemContext memoryContext(kFormMemoryContext);
    if (!IsInitialized()) {
        for (uint32_t index = 0; index < OutfitItemA.size; ++index) {
            uint32_t uitempint = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(OutfitItemA[index]));
            TESFile* file = GetFile(-1);
            AddCompileIndex(uitempint, file);
            TESForm* item = GetFormByNumericID(uitempint);
            if (item) {
                switch (item->GetFormType()) {
                case kFormTypeArmor:
                case kFormTypeLeveledItem:
                    OutfitItemA[index] = item;
                    continue;
                default:
                    break;
                }
            }
            OutfitItemA.Remove(index);
            --index;
        }
        SetDwordBitAt10Mask8(reinterpret_cast<uint32_t*>(static_cast<TESForm*>(this)), true);
    }
}
}   // namespace ns_BGSOutfit_InitItemImpl

// @f4 0x1402f8a40
namespace ns_ConcreteObjectFormFactory_BGSOutfit_128_83_1_ctor {
// The constructor of ConcreteObjectFormFactory<BGSOutfit, 128, 83, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 128 (0x80); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSOutfit;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402f8a40 {
public:
    IFormFactory_1402f8a40(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402f8a40();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1402f8a40* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402f8a40 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402f8a40(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSOutfit, 128, 83, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSOutfit_128_83_1_ctor

// @f4 0x1402f8ab0
namespace ns_ConcreteObjectFormFactory_BGSOutfit_128_83_1_dtor {
// The destructor of ConcreteFormFactory<BGSOutfit, 128>: clears the factory slot of form type 128 (0x80), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSOutfit;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSOutfit_128_83_1_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSOutfit_128_83_1_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSOutfit, 128>::ConcreteObjectFormFactory_BGSOutfit_128_83_1_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSOutfit_128_83_1_dtor

// @f4 0x142b63360
namespace ns_atexit_sOutfitFactory {
// Destroys the global ConcreteFormFactory<BGSOutfit, 128>: clears the factory slot of form type 128 (0x80), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSOutfit;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSOutfit (form type 128).
extern ConcreteFormFactory<BGSOutfit, 128> sOutfitFactory;

// Destroys the global factory at shutdown.
void atexit_sOutfitFactory()
{
    sOutfitFactory.ConcreteFormFactory<BGSOutfit, 128>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sOutfitFactory
