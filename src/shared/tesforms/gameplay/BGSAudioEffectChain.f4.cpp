// Functions of shared/tesforms/gameplay/BGSAudioEffectChain in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"

// @f4 0x1402c9b80
namespace ns_BGSAudioEffectChain_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSIAudioEffectParameters;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitializeData();
    virtual void ClearData();

    char formState[0x18];
};

class BSIAudioEffectChain
{
public:
    virtual ~BSIAudioEffectChain();
};

class BGSAudioEffectChain : public TESForm, public BSIAudioEffectChain
{
public:
    virtual ~BGSAudioEffectChain();
    virtual void ClearData();

    BSTArray<BSIAudioEffectParameters*> EffectA;
};

// src: PC_PDB_2019 0x1402c9b80
BGSAudioEffectChain::~BGSAudioEffectChain()
{
    ClearData();
}
}   // namespace ns_BGSAudioEffectChain_dtor

// @f4 0x1402c9d50
namespace ns_BGSAudioEffectChain_Load {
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
    CHUNK_KNAM = 0x4d414e4b,
    CHUNK_DNAM = 0x4d414e44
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

namespace BSStorageDefs {
class StreamBuffer;
}

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

// A stream of bytes.  src: PC_PDB_2019 BSStorage (layout)
class BSStorage : public BSIntrusiveRefCounted {
public:
    BSStorage() : upStreamBuffer(nullptr), UseStreamBuffer(false) {}
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;

    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

// A stream over a block of memory.  src: PC_PDB_2019 BSMemStorage (layout), f4decomp_symbols.json (destructor)
class BSMemStorage : public BSStorage {
public:
    BSMemStorage(uint64_t auiBufferSize) : uiBufferSize(auiBufferSize), uiCurrentPos(0), pBuffer(nullptr) {}
    virtual ~BSMemStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;

    uint64_t uiBufferSize;
    uint64_t uiCurrentPos;
    unsigned char* pBuffer;
};

// The scrap-heap policy of a BSMemStorageAllocated.  src: PC_PDB_2019 BSMemStorageScrapAllocator
class BSMemStorageScrapAllocator {
public:
    static void* Allocate(uint64_t auiSize) { return MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(auiSize, 8); }
    static void Deallocate(void* apMemory) { MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(apMemory); }
};

// A memory stream that owns its block.  src: PC_PDB_2019 BSMemStorageAllocated<BSMemStorageScrapAllocator>
template <class Allocator>
class BSMemStorageAllocated : public BSMemStorage {
public:
    BSMemStorageAllocated(uint64_t auiBufferSize) : BSMemStorage(auiBufferSize)
    {
        pBuffer = static_cast<unsigned char*>(Allocator::Allocate(auiBufferSize));
    }
    virtual ~BSMemStorageAllocated() { Allocator::Deallocate(pBuffer); }
};

// The parameters of one audio effect.  src: PC_PDB_2019 BSIAudioEffectParameters
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters();
    virtual uint32_t GetType() const;
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual bool Load(BSStorage& arStorage);
};

// Creates and destroys the audio effect parameters of one type.  src: PC_PDB_2019 IBSTCreator<BSIAudioEffectParameters>
class Unknown_Creator {
public:
    virtual void Unk000();
    virtual BSIAudioEffectParameters* CreateObject() const;
    virtual void DestroyObject(BSIAudioEffectParameters* apObject) const;
};

// src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// The creators of audio effect parameters by type.  src: PC_PDB_2019
// BSTFactoryManager<unsigned int,IBSTCreator<BSIAudioEffectParameters>,3,BSTSingletonImplicit> (Factories, a BSTStaticHashMap)
class Unknown_FactoryManager {
public:
    // One slot of the map: the type, its creator and the next slot of the chain.
    struct Entry {
        uint32_t key;
        const Unknown_Creator* value;
        Entry* next;
    };

    // A position in the map, or nowhere.
    struct Iterator {
        explicit Iterator(Entry* apEntry) : entry(apEntry) {}

        Entry* entry;
    };

    Entry* GetBucket(uint32_t auiHash) { return &entries[auiHash & (capacity - 1)]; }

    bool GetAt(const uint32_t& arKey, const Unknown_Creator*& arpValue)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        Entry* found = nullptr;
        if (entries) {
            Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            arpValue = it.entry->value;
        }
        return result;
    }

    void Create(const uint32_t& arKey, BSIAudioEffectParameters*& arpObject)
    {
        const Unknown_Creator* pCreator = nullptr;
        GetAt(arKey, pCreator);
        if (pCreator) {
            arpObject = pCreator->CreateObject();
        }
    }

    void* pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Entry* sentinel;
    Entry buffer[8];
    Entry* entries;
};

static_assert(sizeof(Unknown_FactoryManager) == 232, "BSTFactoryManager");

// BSTSingletonImplicit<BSTFactoryManager<...> >::QInstance.  src: f4decomp_symbols.json
Unknown_FactoryManager& BSTSingletonImplicit_QInstance_BGSAudioEffectChain();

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

// A BSTArray<BSIAudioEffectParameters*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_EffectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(BSIAudioEffectParameters* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSIAudioEffectParameters*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            BSIAudioEffectParameters** slot = static_cast<BSIAudioEffectParameters**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// The chain interface of an audio effect chain.  src: PC_PDB_2019 BSIAudioEffectChain
class BSIAudioEffectChain {
public:
    virtual ~BSIAudioEffectChain();
};

// A chain of audio effects.  src: PC_PDB_2019 BGSAudioEffectChain
class BGSAudioEffectChain : public TESForm, public BSIAudioEffectChain {
public:
    virtual bool Load(TESFile* apFile);

    Unknown_EffectArray EffectA;
};

// Reads the chain: the common form chunks, then per effect its type (KNAM) and its parameters (DNAM); effects whose
// parameters do not load are destroyed.  src: PC_PDB_2019 0x1402c9d50
bool BGSAudioEffectChain::Load(TESFile* apFile)
{
    uint32_t uitempInt = 0;
    BSIAudioEffectParameters* pCurrent = nullptr;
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
        case CHUNK_KNAM:
            uitempInt = 0;
            apFile->GetChunkData(&uitempInt, 4);
            pCurrent = nullptr;
            BSTSingletonImplicit_QInstance_BGSAudioEffectChain().Create(uitempInt, pCurrent);
            break;
        case CHUNK_DNAM:
            if (pCurrent) {
                uint32_t uiSize = apFile->m_actualChunkSize;
                BSMemStorageAllocated<BSMemStorageScrapAllocator> buf(uiSize);
                apFile->GetChunkData(buf.pBuffer, uiSize);
                if (pCurrent->Load(buf)) {
                    EffectA.Add(pCurrent);
                } else {
                    uint32_t type = pCurrent->GetType();
                    const Unknown_Creator* pCreator = nullptr;
                    BSTSingletonImplicit_QInstance_BGSAudioEffectChain().GetAt(type, pCreator);
                    if (pCreator) {
                        pCreator->DestroyObject(pCurrent);
                    }
                }
                pCurrent = nullptr;
            }
            break;
        }
        if (!apFile->NextChunk()) {
            break;
        }
    }
    return true;
}
}   // namespace ns_BGSAudioEffectChain_Load

// @f4 0x1402ca670
namespace ns_ConcreteObjectFormFactory_BGSAudioEffectChain_149_117_8_ctor {
// The constructor of ConcreteObjectFormFactory<BGSAudioEffectChain, 149, 117, 8>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 149 (0x95); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSAudioEffectChain;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402ca670 {
public:
    IFormFactory_1402ca670(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402ca670();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1402ca670* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402ca670 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402ca670(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSAudioEffectChain, 149, 117, 8>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSAudioEffectChain_149_117_8_ctor

// @f4 0x1402ca8e0
namespace ns_ConcreteObjectFormFactory_BGSAudioEffectChain_149_117_8_dtor {
// The destructor of ConcreteFormFactory<BGSAudioEffectChain, 149>: clears the factory slot of form type 149 (0x95), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSAudioEffectChain;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSAudioEffectChain_149_117_8_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSAudioEffectChain_149_117_8_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSAudioEffectChain, 149>::ConcreteObjectFormFactory_BGSAudioEffectChain_149_117_8_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSAudioEffectChain_149_117_8_dtor

// @f4 0x1402cad80
namespace ns_ConcreteFormFactory_BGSAudioEffectChain_149_Create {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void TESForm_ctor(TESForm*) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    void* SourceFiles;
    unsigned iFormFlags;
    unsigned iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void TESForm_InitializeData(TESForm*);
class BSIAudioEffectParameters;

template<class T, class Allocator> class BSTArray {
    Allocator allocator;
    BSTArrayBase arrayBase;
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }
};

class __declspec(novtable) BSIAudioEffectChain {
public:
    virtual ~BSIAudioEffectChain();
};
class BGSAudioEffectChain : public TESForm, public BSIAudioEffectChain {
    BSTArray<BSIAudioEffectParameters*, BSTArrayHeapAllocator> EffectA;
public:
    BGSAudioEffectChain() { cFormType = 149; TESForm_InitializeData(this); }
    virtual ~BGSAudioEffectChain();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<>
// src: PC_PDB_2019 0x1402cad80
TESForm* ConcreteFormFactory<BGSAudioEffectChain, 149>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BGSAudioEffectChain), 0, false);
    return new (storage) BGSAudioEffectChain;
}
}   // namespace ns_ConcreteFormFactory_BGSAudioEffectChain_149_Create

// @f4 0x142b62400
namespace ns_atexit_sAudioEffectChainFactory {
// Destroys the global ConcreteFormFactory<BGSAudioEffectChain, 149>: clears the factory slot of form type 149 (0x95), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSAudioEffectChain;  // src: RTTI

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

// The global factory for BGSAudioEffectChain (form type 149).
extern ConcreteFormFactory<BGSAudioEffectChain, 149> sAudioEffectChainFactory;

// Destroys the global factory at shutdown.
void atexit_sAudioEffectChainFactory()
{
    sAudioEffectChainFactory.ConcreteFormFactory<BGSAudioEffectChain, 149>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sAudioEffectChainFactory
