// Functions of shared/tesforms/gameplay/BGSListForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <string.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x1404b0270
namespace ns_BGSListForm_dtor {
// src: PC_PDB_2019 0x1404b0270
// BGSListForm::~BGSListForm() (Shared/TESForms/Gameplay/BGSListForm.cpp): clears the list data, frees the form array,
// then the TESForm part.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (TESForm, reduced; its destructor is out of line)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void ClearData();

    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BGSListForm)
class BGSListForm : public TESForm
{
public:
    virtual ~BGSListForm();
    virtual void ClearData();

    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;                 // 20
    BSTArray<unsigned int, BSTArrayHeapAllocator>* pScriptAddedTempFormA;    // 38
    unsigned int iScriptAddedFormCount;                                      // 40
};

BGSListForm::~BGSListForm()
{
    ClearData();
}
}   // namespace ns_BGSListForm_dtor

// @f4 0x1404b03b0
namespace ns_BGSListForm_Load {
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS_2) { etMemContextS_2 = value; }
    ~Unknown_ContextScope() { etMemContextS_2 = saved; }

    uint32_t saved;
};

// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_FULL = 0x4c4c5546,
    CHUNK_OBND = 0x444e424f,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414d56,
    CHUNK_OBTE = 0x4554424f,
    CHUNK_OBTL = 0x544c424f,
    CHUNK_OBML = 0x4c4d424f,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4e525450,
    CHUNK_LNAM = 0x4d414e4c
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

// A scrap-heap block freed when it goes out of scope.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer)
class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };
};

// src: f4decomp_symbols.json (BSFixedStringCS destructor)
class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    const char* pString;
};

// src: f4decomp_symbols.json (BGSLocalizedString members)
class BGSLocalizedString : public BSFixedStringCS {
public:
    BGSLocalizedString();
    void LoadChunk(TESFile& arFile);
};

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
    uint64_t unk18;
};

// src: f4decomp_symbols.json (TESFullName::SetSparseFullName)
class TESFullName {
public:
    static void SetSparseFullName(TESForm* apForm, const BGSLocalizedString& arName);
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<TESForm*>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown_Array {
    void Add(TESForm* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(TESForm*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        TESForm** slot = static_cast<TESForm**>(allocator.data) + index;
        if (slot) {
            *slot = item;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSTArrayUInt;

// src: PC_PDB_2019 BGSListForm
class BGSListForm : public TESForm {
public:
    bool Load(TESFile* apFile);

    Unknown_Array ArrayOfForms;
    BSTArrayUInt* pScriptAddedTempFormA;
    uint32_t iScriptAddedFormCount;
};

// Reads the list: the common form chunks and the form id of each entry (resolved later).
// src: PC_PDB_2019 0x1404b03b0
bool BGSListForm::Load(TESFile* apFile)
{
    Unknown_ContextScope scope(0x62);
    LoadForm(apFile);
    SetInitialized(false);
    for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
        switch (eChunk) {
        case CHUNK_FULL: {
            BGSLocalizedString name;
            name.LoadChunk(*apFile);
            TESFullName::SetSparseFullName(this, name);
            break;
        }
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
        case CHUNK_LNAM: {
            uint32_t uiFormID = 0;
            apFile->GetChunkData(&uiFormID, 4);
            ArrayOfForms.Add(reinterpret_cast<TESForm*>(static_cast<uintptr_t>(uiFormID)));
            break;
        }
        }
        if (!apFile->NextChunk()) {
            break;
        }
    }
    return true;
}
}   // namespace ns_BGSListForm_Load

// @f4 0x1404b0ac0
namespace ns_BGSListForm_AddScriptAddedForm {
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
class TESForm;
extern bool TESForm_IsCreated(TESForm const *self);
extern unsigned BSTArray_TESForm_BSTArrayHeapAllocator_Add_ExtraDataList(void *self, TESForm *const &aValue);
class TESForm {
public:
  struct Dispatch {
    void *beforeMark[13];
    void (*MarkAsModified)(TESForm *, unsigned);
    void *beforeReference[37];
    class TESObjectREFR *(*AsReference)(TESForm *);
  };
  Dispatch *vtable;
  void *SourceFiles;
  unsigned iFormFlags, iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
};

template <class T> class BSTArray {
public:
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;

  BSTArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
  }
  unsigned Find(const T &value) const {
    unsigned found = ~0u;
    for (unsigned i = 0; i < base.size && found == ~0u; ++i) {
      if (static_cast<T *>(allocator.data)[i] == value)
        found = i;
    }
    return found;
  }
  void Add(T value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    unsigned index =
        base.AddUninitialized(functor, allocator.capacity, sizeof(T));
    new (static_cast<T *>(allocator.data) + index) T(value);
  }
  static void *operator new(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size,
                         0, false);
  }
};
class BGSListForm : public TESForm {
  BSTArray<TESForm *> ArrayOfForms;
  BSTArray<unsigned> *pScriptAddedTempFormA;
  unsigned iScriptAddedFormCount;

public:
  void AddScriptAddedForm(TESForm *apAddedForm);
};

// src: PC_PDB_2019 0x1404b0ac0
void BGSListForm::AddScriptAddedForm(TESForm *apAddedForm) {
  TESForm *form = apAddedForm;
  if (!form)
    return;
  if (!form->vtable->AsReference(form) && !TESForm_IsCreated(form)) {
    if (ArrayOfForms.Find(form) != ~0u)
      return;
    BSTArray_TESForm_BSTArrayHeapAllocator_Add_ExtraDataList(&ArrayOfForms, apAddedForm);
    ++iScriptAddedFormCount;
    vtable->MarkAsModified(this, 0x80000000);
    return;
  } else {
    if (pScriptAddedTempFormA) {
      const unsigned id = form->iFormID;
      if (pScriptAddedTempFormA->Find(id) != ~0u)
        return;
    }
    if (!pScriptAddedTempFormA)
      pScriptAddedTempFormA = new BSTArray<unsigned>;
    pScriptAddedTempFormA->Add(form->iFormID);
  }
  ++iScriptAddedFormCount;
  vtable->MarkAsModified(this, 0x80000000);
}
}   // namespace ns_BGSListForm_AddScriptAddedForm

// @f4 0x1404b1370
namespace ns_ConcreteObjectFormFactory_BGSListForm_94_38_4_dtor {
// The destructor of ConcreteFormFactory<BGSListForm, 94>: clears the factory slot of form type 94 (0x5e), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSListForm;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSListForm_94_38_4_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSListForm_94_38_4_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSListForm, 94>::ConcreteObjectFormFactory_BGSListForm_94_38_4_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSListForm_94_38_4_dtor

// @f4 0x1404b15a0
namespace ns_ConcreteFormFactory_BGSListForm_94_Create {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void TESForm_ctor(TESForm*);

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


template<class T, class Allocator> class BSTArray {
    Allocator allocator;
    BSTArrayBase arrayBase;
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }
};

class BGSListForm : public TESForm {
    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;
    BSTArray<unsigned, BSTArrayHeapAllocator>* pScriptAddedTempFormA;
    unsigned iScriptAddedFormCount;
public:
    BGSListForm() {
        TESForm_InitializeData(this);
        cFormType = 94;
        iScriptAddedFormCount = 0;
        pScriptAddedTempFormA = nullptr;
    }
    virtual ~BGSListForm();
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
// src: PC_PDB_2019 0x1404b15a0
TESForm* ConcreteFormFactory<BGSListForm, 94>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BGSListForm), 0, false);
    return new (storage) BGSListForm;
}
}   // namespace ns_ConcreteFormFactory_BGSListForm_94_Create

// @f4 0x142b6bb00
namespace ns_atexit_sFormListFactory {
// Destroys the global ConcreteFormFactory<BGSListForm, 94>: clears the factory slot of form type 94 (0x5e), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSListForm;  // src: RTTI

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

// The global factory for BGSListForm (form type 94).
extern ConcreteFormFactory<BGSListForm, 94> sFormListFactory;

// Destroys the global factory at shutdown.
void atexit_sFormListFactory()
{
    sFormListFactory.ConcreteFormFactory<BGSListForm, 94>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sFormListFactory
