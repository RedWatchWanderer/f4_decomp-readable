// Functions of shared/tesforms/gameplay/BGSCameraPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"

// @f4 0x14049f370
namespace ns_BGSCameraPath_dtor {
class BGSCameraPath;
class BGSCameraPathManager;
class NiFormArray;
class TESForm;
extern void BGSCameraPath_ClearData(BGSCameraPath *self);
extern unsigned int NiFormArray_GetIndexForForm(NiFormArray const *self, class TESForm * apForm);
extern void BGSCameraPath_RemoveChildAtIndex(BGSCameraPath *self, unsigned int aiIndex);
extern class NiFormArray * BGSCameraPathManager_GetRootPathArray(BGSCameraPathManager *self);
extern class TESForm * NiFormArray_GetFormAt(NiFormArray const *self, unsigned int aiIndex);
extern class TESForm * NiTLargeArray_TESForm_NiTMallocInterface_TESForm_RemoveAt(void *self, unsigned int uiIndex);
extern void NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(void *self);
class TESForm {
public:
    virtual ~TESForm();
    char formFields[24];
};
class NiFormArray {
public:
    virtual ~NiFormArray();
    char storage[12];
    unsigned size;
};
class TESCondition {
public:
    void* head;
    ~TESCondition();
};
class BGSCameraShot;
class TESDataHandler {
public:
    char formState[0x100d];
    bool isLoading;
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
extern BGSCameraPathManager* pCameraPathManager;
extern void BSSimpleList_BGSCameraShot_dtor(BSSimpleList<BGSCameraShot*>* self);
class BGSCameraPath : public TESForm {
public:
    virtual ~BGSCameraPath();
    TESCondition Conditions;
    BSSimpleList<BGSCameraShot*> ShotList;
    unsigned data;
    NiFormArray* pChildPaths;
    BGSCameraPath* pParentPath;
    BGSCameraPath* pPrevPath;
};

// src: PC_PDB_2019 0x14049f370
BGSCameraPath::~BGSCameraPath()
{
    BGSCameraPath_ClearData(this);
    if (!BSTSingletonSDMBase_pinstanceS_17->isLoading) {
        BGSCameraPath* parent = pParentPath;
        if (parent) {
            if (parent->pChildPaths)
                BGSCameraPath_RemoveChildAtIndex(parent, NiFormArray_GetIndexForForm(parent->pChildPaths, this));
        } else {
            NiFormArray* roots = BGSCameraPathManager_GetRootPathArray(pCameraPathManager);
            if (roots) {
                unsigned index = NiFormArray_GetIndexForForm(roots, this);
                if (index != unsigned(-1)) {
                    BGSCameraPath* next = static_cast<BGSCameraPath*>(NiFormArray_GetFormAt(roots, index + 1));
                    if (next)
                        next->pPrevPath = pPrevPath;
                    NiTLargeArray_TESForm_NiTMallocInterface_TESForm_RemoveAt(roots, index);
                    NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(roots);
                }
            }
        }
    }
    if (pChildPaths) {
        unsigned count = pChildPaths->size;
        if (count) {
            for (unsigned i = 0; i < count; ++i) {
                BGSCameraPath* child = pChildPaths ?
                    dynamic_cast<BGSCameraPath*>(NiFormArray_GetFormAt(pChildPaths, i)) : 0;
                if (child) {
                    child->pParentPath = 0;
                    delete child;
                }
            }
        }
        delete pChildPaths;
    }
    BSSimpleList_BGSCameraShot_dtor(&ShotList);
}
}   // namespace ns_BGSCameraPath_dtor

// @f4 0x14049fd10
namespace ns_BGSCameraPath_InitParents {
// src: PC_PDB_2019 0x14049fd10, FNV_DECOMP BGSCameraPath::InitParents (bgscamerapath.cpp:251)

class BGSCameraPath;
class BGSCameraShot;
class TESConditionItem;
class TESFile;
class TESObjectREFR;

template<class T0> class NiTMallocInterface {};

template<class T0, class T1> class NiTLargeArray {
public:
    virtual ~NiTLargeArray();
    T0* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template<class T0> class NiTLargePrimitiveArray : public NiTLargeArray<T0, NiTMallocInterface<T0> > {};

class NiFormArray : public NiTLargePrimitiveArray<TESForm*> {
public:
    unsigned int GetIndexForForm(TESForm* apForm) const;
    void InsertFormAt(unsigned int aiIndex, TESForm* apForm);
    TESForm* GetFormAt(unsigned int aiIndex) const;
};

template<class T0, class T1> class NiTArray {
public:
    virtual ~NiTArray();
    T0* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template<class T0> class NiTPrimitiveArray : public NiTArray<T0, NiTMallocInterface<T0> > {};

struct PATH_DATA {
    unsigned char cFlags;
};

class TESCondition {
public:
    TESConditionItem* pHead;
};

class BGSCameraPath : public TESForm {
public:
    virtual ~BGSCameraPath();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual void InitItemImpl();

    bool InitParents(bool abForcePrevOnNext);
    NiFormArray* CreateChildArray();
    void FixNextPaths(NiFormArray* apArray);

    TESCondition Conditions;
    BSSimpleList<BGSCameraShot*> ShotList;
    PATH_DATA data;
    NiFormArray* pChildPaths;
    BGSCameraPath* pParentPath;
    BGSCameraPath* pPrevPath;
};

class BGSCameraPathManager {
public:
    NiFormArray* GetRootPathArray();

    NiFormArray PathArray;
    NiTPrimitiveArray<BGSCameraPath*> LoadedPathArray;
    TESObjectREFR* pEvaluatingActionRef;
};

// src: PC_PDB_2019 0x14049fd10 (BGSCameraPathManager singleton pointer)
extern BGSCameraPathManager* pCameraPathManager;
// src: PC_PDB_2019 (TLS allocation tag)
extern __declspec(thread) int etMemContextS_2;

// src: PC_PDB_2019 0x140153690 TESForm::GetFile
TESFile* TESForm_GetFile(const TESForm* self, int aiIndex);
// src: PC_PDB_2019 0x1401549f0 TESForm::AddCompileIndex
void TESForm_AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
// src: PC_PDB_2019 0x140152c90 TESForm::GetFormByNumericID
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) {
        previous = etMemContextS_2;
        etMemContextS_2 = tag;
    }
    ~AllocationTagScope() { etMemContextS_2 = previous; }
};

bool BGSCameraPath::InitParents(bool abForcePrevOnNext)
{
    AllocationTagScope scope(7);
    bool bretval = true;
    unsigned int iindex = 0;

    BGSCameraPath* pparent = 0;
    unsigned int itempint = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pParentPath));
    if (itempint) {
        TESForm_AddCompileIndex(itempint, TESForm_GetFile(this, -1));
        pparent = dynamic_cast<BGSCameraPath*>(TESForm_GetFormByNumericID(itempint));
        if (!pparent) {
            char tempstring[512];
            GetFormDetailedString(tempstring, sizeof(tempstring));
            bretval = false;
        }
        pParentPath = pparent;
    }

    BGSCameraPath* pprev = 0;
    itempint = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pPrevPath));
    if (itempint) {
        TESForm_AddCompileIndex(itempint, TESForm_GetFile(this, -1));
        pprev = dynamic_cast<BGSCameraPath*>(TESForm_GetFormByNumericID(itempint));
        if (!pprev) {
            char tempstring[512];
            GetFormDetailedString(tempstring, sizeof(tempstring));
            bretval = false;
        }
        pPrevPath = pprev;
    }

    NiFormArray* parray;
    if (pparent)
        parray = pparent->CreateChildArray();
    else
        parray = pCameraPathManager->GetRootPathArray();

    if (parray) {
        if (pprev) {
            unsigned int iprevindex = parray->GetIndexForForm(pprev);
            if (iprevindex != 0xffffffff)
                ++iprevindex;
            iindex = iprevindex;
        }
        if (iindex == 0xffffffff || static_cast<bool>((iFormFlags >> 5) & 1))
            iindex = parray->m_uiSize + 1;
        parray->InsertFormAt(iindex, this);
        FixNextPaths(parray);
        if (abForcePrevOnNext) {
            BGSCameraPath* pnext = static_cast<BGSCameraPath*>(parray->GetFormAt(iindex + 1));
            if (pnext)
                pnext->pPrevPath = this;
        }
    } else {
        char tempstring[512];
        GetFormDetailedString(tempstring, sizeof(tempstring));
        bretval = false;
    }
    return bretval;
}
}   // namespace ns_BGSCameraPath_InitParents

// @f4 0x14049ff20
namespace ns_BGSCameraPath_FixNextPaths {
class TESForm {
public:
    virtual ~TESForm();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void GetDebugName(char *text, unsigned size);
    char formState[0x18];
};
class NiFormArray {
public:
    virtual ~NiFormArray();
    TESForm **data;
    unsigned capacity, size, count;
    TESForm * GetAt(unsigned i) const { return data[i]; }
    void ClearAt(unsigned index) {
        if (index >= size)
            size = index + 1;
        else if (data[index])
            --count;
        data[index] = 0;
    }
};
class BGSCameraPath : public TESForm {
public:
    char pathState[0x20];
    NiFormArray *pChildPaths;
    BGSCameraPath *pParentPath;
    BGSCameraPath *pPrevPath;
    void FixNextPaths(NiFormArray *apArray);
};
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 7; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};
extern void NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(void *self);
extern void NiFormArray_InsertFormAt(NiFormArray *self, unsigned aiIndex, TESForm *apForm);

// src: PC_PDB_2019 0x14049ff20
void BGSCameraPath::FixNextPaths(NiFormArray *apArray) {
    MemoryContext context;
    if (!apArray)
        return;

    unsigned invalidCount = 0;
    unsigned currentIndex = ~0u;
    const unsigned size = apArray->size;
    unsigned nextIndex = ~0u;
    BGSCameraPath *nextPath = 0;
    for (unsigned i = 0; i < size; ++i) {
        BGSCameraPath *path = dynamic_cast<BGSCameraPath *>(apArray->GetAt(i));
        if (path) {
          if (path == this)
            currentIndex = i;
        else if (path->pPrevPath == this) {
            if (!nextPath) {
                nextPath = path;
                nextIndex = i;
            } else {
                char tempstring[512];
                GetDebugName(tempstring, sizeof(tempstring));
            }
        }
        } else {
            ++invalidCount;
        }
    }
    if (currentIndex != ~0u && nextIndex != ~0u && nextIndex != currentIndex + 1) {
        apArray->ClearAt(nextIndex);
        NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(apArray);
        if (nextIndex < currentIndex)
            ++invalidCount;
        currentIndex -= invalidCount;
        NiFormArray_InsertFormAt(apArray, currentIndex + 1, nextPath);
        NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(apArray);
        nextPath->FixNextPaths(apArray);
    }
}
}   // namespace ns_BGSCameraPath_FixNextPaths

// @f4 0x1404a0420
namespace ns_BGSCameraPath_GetCameraPathToPlay {
class BSScrapArrayAllocator {
public:
  void *scrapHeap;
  void *data;
  unsigned capacity;
};
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase*, void*, unsigned, unsigned, unsigned);
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
  BSTArrayBase elements;
  struct Functor {
    const void **vtable;
    BSScrapArrayAllocator *allocator;
  };

public:
  BSScrapArray() {
    scrapHeap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(&elements);
  }
  ~BSScrapArray() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      elements.size = 0;
    }
    BSTArrayBase_dtor(&elements);
  }
  unsigned size() const { return elements.size; }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  void reserve(unsigned count) {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_SetAllocSize(&elements, &f, capacity, count, sizeof(T));
  }
  void append(const T &value) {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    unsigned index = elements.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f), capacity,
        sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
};

class TESObjectREFR;
class TESCondition { void* head; };
extern bool TESCondition_IsTrue_TESObjectREFR_TESObjectREFR(TESCondition const*, TESObjectREFR*, TESObjectREFR*);
extern unsigned BSRandom_UnsignedInt_u_int(unsigned);
class TESForm {
public:
    virtual ~TESForm();
    char header[8];
    unsigned formFlags;
    char rest[12];
    bool IsDeleted() const { return static_cast<unsigned char>(formFlags >> 5) & 1; }
};
class NiFormArray {
public:
    char header[0x14];
    unsigned count;
};
extern TESForm* NiFormArray_GetFormAt(NiFormArray const*, unsigned);
class BGSCameraShot {
public:
    char form[0xa0];
    TESCondition Conditions;
};
typedef BSSimpleList<BGSCameraShot*> ShotNode;
inline bool IsEmpty(const ShotNode& node) { return !node.m_pkNext && !node.m_item; }
class BGSCameraPath : public TESForm {
public:
    TESCondition Conditions;
    ShotNode ShotList;
    unsigned char data;
    NiFormArray* pChildPaths;
    BGSCameraPath *pParentPath, *pPrevPath;
    BGSCameraPath* GetCameraPathToPlay(TESObjectREFR*, TESObjectREFR*);
};
// src: PC_PDB_2019 0x1404a0420
BGSCameraPath* BGSCameraPath::GetCameraPathToPlay(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef) {
    BGSCameraPath* result = 0;
    if (!IsDeleted() && TESCondition_IsTrue_TESObjectREFR_TESObjectREFR(&Conditions, apActionRef, apTargetRef)) {
        if ((data & 0x80) || !IsEmpty(ShotList))
            result = this;
        unsigned count = pChildPaths ? pChildPaths->count : 0;
        if (count) {
            BGSCameraPath* descendant = 0;
            BSScrapArray<unsigned> CameraPathsA;
            CameraPathsA.reserve(count);
            for (unsigned i = 0; i < count; ++i)
                CameraPathsA.append(i);
            if ((data & 0x40) && CameraPathsA.size() > 1) {
                for (unsigned i = CameraPathsA.size() - 1; i > 0; --i) {
                    unsigned j = BSRandom_UnsignedInt_u_int(i + 1);
                    unsigned& a = CameraPathsA[i];
                    unsigned& b = CameraPathsA[j];
                    unsigned tmp = a;
                    a = b;
                    b = tmp;
                }
            }
            for (unsigned i = 0; i < CameraPathsA.size(); ++i) {
                unsigned index = CameraPathsA[i];
                BGSCameraPath* child = pChildPaths ? dynamic_cast<BGSCameraPath*>(NiFormArray_GetFormAt(pChildPaths, index)) : 0;
                if (child)
                    descendant = child->GetCameraPathToPlay(apActionRef, apTargetRef);
                if (descendant) {
                    ShotNode* node = &descendant->ShotList;
                    while (node && !IsEmpty(*node)) {
                        BGSCameraShot* shot = node->m_item;
                        if (shot && TESCondition_IsTrue_TESObjectREFR_TESObjectREFR(&shot->Conditions, apActionRef, apTargetRef))
                            break;
                        node = node->m_pkNext;
                    }
                    if (node && !IsEmpty(*node))
                        break;
                    descendant = 0;
                }
            }
            if (descendant)
                result = descendant;
        }
    }
    return result;
}
}   // namespace ns_BGSCameraPath_GetCameraPathToPlay

// @f4 0x1429cf5e0
namespace ns_init_bDebugCameraPathSelection {
// src: PC_PDB_2019 0x1429cf5e0: bDebugCameraPathSelection. One definition, two functions: its dynamic initializer 0x1429cf5e0 and its atexit
// destructor 0x142b6b4f0.
SettingT<INISettingCollection> bDebugCameraPathSelection("bDebugCameraPathSelection:Camera", false);
}   // namespace ns_init_bDebugCameraPathSelection

// @f4 0x142b6b4f0
namespace ns_atexit_bDebugCameraPathSelection {
// src: PC_PDB_2019 0x1429cf5e0: bDebugCameraPathSelection. One definition, two functions: its dynamic initializer 0x1429cf5e0 and its atexit
// destructor 0x142b6b4f0.
SettingT<INISettingCollection> bDebugCameraPathSelection("bDebugCameraPathSelection:Camera", false);
}   // namespace ns_atexit_bDebugCameraPathSelection

// @f4 0x142b6b530
namespace ns_atexit_sCameraPathFactory {
// Destroys the global ConcreteFormFactory<BGSCameraPath, 100>: clears the factory slot of form type 100 (0x64), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSCameraPath;  // src: RTTI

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

// The global factory for BGSCameraPath (form type 100).
extern ConcreteFormFactory<BGSCameraPath, 100> sCameraPathFactory;

// Destroys the global factory at shutdown.
void atexit_sCameraPathFactory()
{
    sCameraPathFactory.ConcreteFormFactory<BGSCameraPath, 100>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sCameraPathFactory
