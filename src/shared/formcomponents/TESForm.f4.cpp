// Functions of shared/formcomponents/TESForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "MemoryManager.h"
#include <cstring>
#include "BSTArray.h"

// @f4 0x140151e30
namespace ns_TESForm_ctor {
// A lock that many readers or one writer can hold.  src: PC_PDB_2019 (class name); layout src: reasoned
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForWrite();
    void UnlockWrite();
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// The engine's CRC-32.  src: PC_PDB_2019 (namespace name)
namespace BSCRC32 {
    // src: PC_PDB_2019 (bound name); parameter names src: reasoned
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed);
}

// The parts of a scatter table's type.  src: PC_PDB_2019 (class names)
struct BSTScatterTableDefaultKVStorage {
};
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    // src: reasoned
    static unsigned int GetHash(const Key& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        return uiCRC;
    }
};
template <class Entry>
struct BSTScatterTableHeapAllocator {
};
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MaxProbe>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel;
// The storage of a scatter table: one block of entries with chains through it.  src: PC_PDB_2019 (class name);
// layout src: modding community (CommonLibF4)
template <class Traits>
class BSTScatterTableBase {
    friend class BSTScatterTableKernel<Traits>;
public:
    typedef typename Traits::EntryType EntryType;
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    void* pAllocator;
    EntryType* pEntries;
private:
    // src: PC_PDB_2019 (bound name)
    void Rehash();
};
// The insertion and lookup code of a scatter table.  src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits> {
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;
    // Keeps nothing of a replaced value.  src: PC_PDB_2019 (struct name)
    struct NoOpPreviousValueFunctor {
    };
    // src: PC_PDB_2019 (bound name); parameter names src: reasoned
    template <class Functor>
    bool SetAt(EntryType* apEntries, unsigned int auiHash, const KeyType& arKey, const ValueType& arValue,
               Functor& arFunctor);
    // Adds or replaces a key, growing the table until it fits.  src: reasoned
    void Insert(const KeyType& arKey, const ValueType& arValue)
    {
        unsigned int uiHash = Traits::HashPolicyType::GetHash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, arKey, arValue, kFunctor))
            this->Rehash();
    }
};

class TESForm;
class TESFile;
// The table of all forms by ID.  src: reasoned
struct AllFormsMap {
    void* pUnk00;
    BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm*, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<unsigned int>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm*, BSTScatterTableDefaultKVStorage> >,
        8> > kTable;
};
// The table of all forms and its lock.  src: reasoned
extern AllFormsMap* TESForm_pAllForms;
extern BSReadWriteLock TESForm_AllFormsMapLock;

// The data files and everything loaded from them.  src: PC_PDB_2019 (class name); layout src: reasoned
class TESDataHandler {
public:
    // src: PC_PDB_2019 (bound name)
    unsigned int GetNextID();
    uint8_t pad0000[0xfa8];
    TESFile* pActiveFile;          // +FA8
    uint8_t padFB0[0x60];
    bool bClearingData;            // +1010
};
// The data handler (TESDataHandler::pinstanceS).  src: PC_PDB_2019 (data name)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
// Set on a thread that builds forms that do not get IDs.  src: reasoned
extern __declspec(thread) bool TESDataHandler_bConstructingObject;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// One form type's name and record signature.  src: reasoned
struct FORM_ENUM_STRING {
    const char* pFormString;
    unsigned int uiFormCode;
    const char* pDescription;
};
extern FORM_ENUM_STRING formEnumString_0_pFormString[];
// bEnumStringsChecked: set once the signatures are filled in.  src: PC_PDB_2019 (data name)
extern bool bEnumStringsChecked_TESForm;
// The count of forms built.  src: reasoned
extern int TESForm_iTotalFormCount;

// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4); field names src: PC_PDB_2019
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    virtual void SetFormID(unsigned int auiID, bool abUpdateFile);
    // src: PC_PDB_2019 (bound name)
    void SetFile(TESFile* apFile);
private:
    // src: PC_PDB_2019 (bound name)
    static void InitializeFormDataStructures();
public:
    void* SourceFiles;             // +08  TESFileContainer: the files that define the form
    unsigned int iFormFlags;      // +10
    unsigned int iFormID;         // +14
    uint16_t sInGameFormFlags;    // +18
    uint8_t cFormType;            // +1A
};

// Builds an empty form, fills in the form signatures the first time, and gives the form the next ID of the active
// file and adds it to the table of all forms.
// src: PC_PDB_2019 0x140151e30
TESForm::TESForm() : SourceFiles(0)
{
    MemoryContextScope context(0x62);
    if (!TESForm_iTotalFormCount)
        InitializeFormDataStructures();
    ++TESForm_iTotalFormCount;
    if (!bEnumStringsChecked_TESForm) {
        for (unsigned int i = 0; i < 0x9f; ++i) {
            const char* pName = formEnumString_0_pFormString[i].pFormString;
            formEnumString_0_pFormString[i].uiFormCode = (((((pName[3] << 8) | pName[2]) << 8) | pName[1]) << 8) | pName[0];
        }
        bEnumStringsChecked_TESForm = true;
    }
    cFormType = 0;
    iFormFlags = 8;
    iFormID = 0;
    sInGameFormFlags = 0;
    if (BSTSingletonSDMBase_pinstanceS_17 && !BSTSingletonSDMBase_pinstanceS_17->bClearingData && !TESDataHandler_bConstructingObject) {
        iFormID = BSTSingletonSDMBase_pinstanceS_17->GetNextID();
        if (BSTSingletonSDMBase_pinstanceS_17->pActiveFile)
            SetFile(BSTSingletonSDMBase_pinstanceS_17->pActiveFile);
        if (iFormID <= 0x7ff)
            SetFormID(0x800, true);
    }
    if (iFormID) {
        TESForm_AllFormsMapLock.LockForWrite();
        TESForm_pAllForms->kTable.Insert(iFormID, this);
        TESForm_AllFormsMapLock.UnlockWrite();
    }
}
}   // namespace ns_TESForm_ctor

// @f4 0x140152150
namespace ns_TESForm_InitializeDataAllComponents {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class BaseFormComponent
{
public:
    virtual void unknown000();
    virtual unsigned int unknown008() const;
};

class TESForm : public BaseFormComponent
{
public:
    void InitializeDataAllComponents(void);
    uint8_t unknown008[0x12];
    uint8_t cFormType;
    uint8_t unknown01b[5];
};

class TESFullName
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void InitializeDataComponent();
};

class FullNameForm : public TESForm
{
public:
    TESFullName fullName;
};

class FormComponentCollection
{
public:
    FormComponentCollection();
    ~FormComponentCollection();
    void InitFormComponentArray(TESForm* form);
    BaseFormComponent* pFCArray[46];
};

void FormComponentCollection_InitializeDataAllComponents(FormComponentCollection* components);

void TESForm::InitializeDataAllComponents(void)
{
    switch (cFormType)
    {
    case 0x16:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4b:
    case 0x4c:
    case 0x52:
        break;
    case 0x3f:
        static_cast<FullNameForm*>(this)->fullName.TESFullName::InitializeDataComponent();
        break;
    default:
        {
            FormComponentCollection components;
            components.InitFormComponentArray(this);
            FormComponentCollection_InitializeDataAllComponents(&components);
        }
        break;
    }
}
}   // namespace ns_TESForm_InitializeDataAllComponents

// @f4 0x1401523a0
namespace ns_TESForm_LoadData {
class TESFile
{
public:
    bool GetChunkData(void* apData, unsigned int auiMaxSize);
    uint8_t aPrefix[0x2b8];
    unsigned int m_actualChunkSize;
};

class TESValueForm : public BaseFormComponent
{
public:
    void SetFormValue(int aiValue);
    int iValue;
};

class TESHealthForm : public BaseFormComponent
{
public:
    unsigned int iHealth;
};

class TESWeightForm : public BaseFormComponent
{
public:
    float fWeight;
};

class TESAttackDamageForm : public BaseFormComponent
{
public:
    unsigned short sAttackDamage;
};

class TESForm : public BaseFormComponent
{
public:
    void LoadData(TESFile* apFile, void* apData, unsigned short asSize);
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char aPad[5];
};

// src: PC_PDB_2019 0x1401523a0
void TESForm::LoadData(TESFile* apFile, void* apData, unsigned short asSize)
{
    unsigned short sChunkSize = static_cast<unsigned short>(apFile->m_actualChunkSize);
    unsigned int uiOffset = asSize;
    MemoryManager::AutoScrapBuffer buff(sChunkSize, 8);
    char* pTemp = static_cast<char*>(buff.pPtr);
    unsigned int uiChunkLen = sChunkSize;
    apFile->GetChunkData(pTemp, sChunkSize);

    if (apData) {
        if (sChunkSize < asSize)
            asSize = sChunkSize;
        memcpy(apData, pTemp, asSize);
    }

    TESValueForm* pVal = dynamic_cast<TESValueForm*>(this);
    TESHealthForm* pHealth = dynamic_cast<TESHealthForm*>(this);
    TESWeightForm* pWeight = dynamic_cast<TESWeightForm*>(this);
    TESAttackDamageForm* pDamage = dynamic_cast<TESAttackDamageForm*>(this);

    if (pVal && uiOffset < uiChunkLen) {
        int iVal;
        memcpy(&iVal, pTemp + uiOffset, sizeof(int));
        uiOffset += sizeof(int);
        pVal->SetFormValue(iVal);
    }
    if (uiOffset < uiChunkLen && pHealth) {
        unsigned int uiHealth;
        memcpy(&uiHealth, pTemp + uiOffset, sizeof(unsigned int));
        uiOffset += sizeof(unsigned int);
        pHealth->iHealth = uiHealth;
    }
    if (pWeight && uiOffset < uiChunkLen) {
        float fWeight;
        // Q14: the size goes through a variable; with a literal size the four bytes travel through another register
        unsigned int uiSize = sizeof(float);
        memcpy(&fWeight, pTemp + uiOffset, uiSize);
        uiOffset += uiSize;
        pWeight->fWeight = fWeight;
    }
    if (pDamage && uiOffset < uiChunkLen) {
        unsigned short sDmg;
        memcpy(&sDmg, pTemp + uiOffset, sizeof(unsigned short));
        pDamage->sAttackDamage = sDmg;
    }
}
}   // namespace ns_TESForm_LoadData

// @f4 0x140153090
namespace ns_TESForm_IsUnloadedFormID {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct HashEntry
{
    uint32_t key;                     // 0x00
    char pad04[4];
    HashEntry* next;        // 0x08: null when the slot is empty
};

extern BSReadWriteLock ReservedUnloadedFormSetLock_2;
extern HashEntry* ReservedUnloadedFormSet_pTable;   // entries
extern uint32_t ReservedUnloadedFormSet_uiSize;               // capacity
extern HashEntry* ReservedUnloadedFormSet_pTerminator;   // sentinel

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry* Find(HashEntry* entries, uint32_t hash, uint32_t key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (ReservedUnloadedFormSet_uiSize - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != ReservedUnloadedFormSet_pTerminator);
        }
    }
    return result;
}

bool TESForm_IsUnloadedFormID(uint32_t id)
{
    BSAutoWriteLock guard(&ReservedUnloadedFormSetLock_2);
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    HashEntry* entry = Find(ReservedUnloadedFormSet_pTable, hash, id);
    return entry != 0;
}
}   // namespace ns_TESForm_IsUnloadedFormID

// @f4 0x140154550
namespace ns_TESForm_CopyComponent {
// src: PC_PDB_2019 0x140154550
// Shared/FormComponents/TESForm.cpp

// The memory context a form copy runs in, and the form flag bit that belongs to
// the destination form and is therefore not copied from the source form.
const uint32_t kContextFormCopy = 0x62;
const unsigned int kFormFlagDestination = 0x4000;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void Init();
    virtual void Release();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual bool CompareComponent(BaseFormComponent* apCompare);
};

class TESForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void SetAltered(bool abAltered);

    uint64_t SourceFiles;            // 0x08
    unsigned int iFormFlags;         // 0x10
    unsigned int iFormID;            // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;         // 0x1A
};

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS_2)
    {
        etMemContextS_2 = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS_2 = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

void TESForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    BSMemoryContext context(kContextFormCopy);

    TESForm* pForm = dynamic_cast<TESForm*>(apCopyFC);
    if (pForm)
    {
        bool bSrcAltered = (pForm->iFormFlags >> 1) & 1;
        bool bDstAltered = (iFormFlags >> 1) & 1;
        if (bDstAltered != bSrcAltered)
            SetAltered(bSrcAltered);

        cFormType = pForm->cFormType;
        iFormFlags = (pForm->iFormFlags & ~kFormFlagDestination) | (iFormFlags & kFormFlagDestination);
    }
}
}   // namespace ns_TESForm_CopyComponent

// @f4 0x140154800
namespace ns_TESForm_SetFormID {
class BSReadWriteLock {
public:
  unsigned writerThread;
  unsigned lockCount;
};
class TESDataHandler;
class TESForm;

extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *self);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *self);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern void TESDataHandler_RemoveIDFromDataHandler(TESDataHandler *self, unsigned int aiID);

extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContextScope {
  unsigned prev;
  explicit MemoryContextScope(unsigned n) : prev(etMemContextS_2) { etMemContextS_2 = n; }
  ~MemoryContextScope() { etMemContextS_2 = prev; }
};

struct BSAutoWriteLock {
  BSReadWriteLock *lock;
  explicit BSAutoWriteLock(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForWrite(lock); }
  ~BSAutoWriteLock() { BSReadWriteLock_UnlockWrite(lock); }
};

struct FormMapEntry {
  unsigned key;
  TESForm *value;
  FormMapEntry *next;
};

struct FormMapKernel;
struct AlwaysMatchExtractValueFunctor {
  TESForm **value;
};
struct NoOpPreviousValueFunctor {};
extern bool BSTScatterTableKernel_ConditionalRemoveAt_TESForm(FormMapKernel *self, FormMapEntry *apTable, unsigned int auiHashValue, unsigned int const &arKey,
                          AlwaysMatchExtractValueFunctor &arFunctor);
extern bool BSTScatterTableKernel_SetAt_TESForm(FormMapKernel *self, FormMapEntry *apTable, unsigned int auiHashValue, unsigned int const &aKey,
                          TESForm *const &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_TESForm(FormMapKernel *self);

struct FormMapKernel {
  unsigned pad0;
  unsigned capacity;
  unsigned free;
  unsigned good;
  const void *sentinel;
  void *allocator;
  FormMapEntry *entries;

  static unsigned Hash(unsigned key) {
    unsigned crc;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, key, 0);
    return crc;
  }
  __forceinline bool RemoveAt(const unsigned &key, TESForm *&value) {
    unsigned hash = Hash(key);
    AlwaysMatchExtractValueFunctor functor = {&value};
    return BSTScatterTableKernel_ConditionalRemoveAt_TESForm(this, entries, hash, key, functor);
  }
  __forceinline void SetAt(const unsigned &key, TESForm *const &value) {
    unsigned hash = Hash(key);
    NoOpPreviousValueFunctor previous;
    while (!BSTScatterTableKernel_SetAt_TESForm(this, entries, hash, key, value, previous))
      BSTScatterTableBase_Rehash_TESForm(this);
  }
};

struct FormMap {
  void *hashPolicy;
  FormMapKernel kernel;
};

extern FormMap *TESForm_pAllForms;
extern BSReadWriteLock TESForm_AllFormsMapLock;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_17;

class TESForm {
public:
  virtual ~TESForm();
  void *SourceFiles;
  unsigned iFormFlags;
  unsigned iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
  virtual void SetFormID(unsigned aiID, bool abUpdateFile);
  bool GetFormFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};

// src: PC_PDB_2019 0x140154800
void TESForm::SetFormID(unsigned aiID, bool abUpdateFile) {
  MemoryContextScope context(98);
  if (aiID != iFormID) {
    if (!GetFormFlag(14)) {
      TESForm *apOldForm = 0;
      if (iFormID) {
        BSAutoWriteLock lock(TESForm_AllFormsMapLock);
        TESForm_pAllForms->kernel.RemoveAt(iFormID, apOldForm);
      }
      apOldForm = 0;
      if (abUpdateFile && iFormID)
        TESDataHandler_RemoveIDFromDataHandler(BSTSingletonSDMBase_pinstanceS_17, iFormID);
      iFormID = aiID;
      if (aiID) {
        BSAutoWriteLock lock(TESForm_AllFormsMapLock);
        TESForm_pAllForms->kernel.SetAt(iFormID, this);
      }
    } else {
      iFormID = aiID;
    }
  }
}
}   // namespace ns_TESForm_SetFormID

// @f4 0x1401556a0
namespace ns_BGSTypedFormValuePair_Load {
// MemoryManager::GetSingleton's storage and its initialization fence.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned);

    // A scratch block that lives as long as the object.
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(uint64_t auiSize, uint64_t auiAlignment);
        ~AutoScrapBuffer();

        void* GetPtr() const { return pData; }

        void* pData;
    };

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(uint32_t* apSize);
bool BSTArrayBase_SetAllocSize(uint32_t* apSize, const BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiCapacity, uint32_t auiNewSize, uint32_t auiItemSize);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&size);
    }

    bool SetAllocSize(uint32_t auiNewSize) { return BSTArrayBase_SetAllocSize(&size, BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiNewSize, sizeof(T)); }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class TESForm;

// A form record header.
struct FORM
{
    uint32_t form;            // 00
    uint32_t length;          // 04
    uint32_t flags;           // 08
    uint32_t formID;          // 0C
    uint32_t versionControl;  // 10
    uint16_t formVersion;     // 14
    uint16_t vcVersion;       // 16
};

class TESFile
{
public:
    bool GetChunkData(void* apData, uint32_t auiMaxSize);

    char pad000[0x29C];
    FORM m_currentform;          // 29C
    uint32_t m_currentchunkID;   // 2B4
    uint32_t m_actualChunkSize;  // 2B8
};

namespace BGSTypedFormValuePair
{
union SharedVal
{
    uint32_t i;
    float f;
};

typedef BSTArray<BSTTuple<TESForm*, SharedVal> > ValueArray;

void Clear(ValueArray*& arpArray);
void SetFormValue(ValueArray*& arpArray, const TESForm* apForm, uint32_t auiValue);
void Load(ValueArray*& arpArray, TESFile* apFile);

// One pair as the file stores it.
struct FileData
{
    uint32_t formID;
    uint32_t value;
};

// One pair as files before form version 94 stored it.
struct OldFileData
{
    uint32_t formID;
    uint16_t value;
    uint16_t pad06;
};
}

// src: PC_PDB_2019 0x1401556a0
void BGSTypedFormValuePair::Load(ValueArray*& arpArray, TESFile* apFile)
{
    Clear(arpArray);
    uint32_t count = apFile->m_actualChunkSize / sizeof(FileData);
    if (apFile->m_currentform.formVersion >= 0x5E)
    {
        if (count)
        {
            if (!arpArray)
            {
                arpArray = new ValueArray;
            }
            arpArray->SetAllocSize(count);
            MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
            FileData* data = static_cast<FileData*>(buffer.GetPtr());
            apFile->GetChunkData(data, count * sizeof(FileData));
            for (uint32_t i = 0; i < count; ++i)
            {
                const TESForm* form = reinterpret_cast<const TESForm*>(static_cast<uintptr_t>(data[i].formID));
                if (form)
                {
                    SetFormValue(arpArray, form, data[i].value);
                }
            }
        }
    }
    else
    {
        if (count)
        {
            if (!arpArray)
            {
                arpArray = new ValueArray;
            }
            arpArray->SetAllocSize(count);
            MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
            OldFileData* data = static_cast<OldFileData*>(buffer.GetPtr());
            apFile->GetChunkData(data, count * sizeof(OldFileData));
            for (uint32_t i = 0; i < count; ++i)
            {
                const TESForm* form = reinterpret_cast<const TESForm*>(static_cast<uintptr_t>(data[i].formID));
                if (form)
                {
                    SetFormValue(arpArray, form, data[i].value);
                }
            }
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_Load

// @f4 0x1401558d0
namespace ns_BGSTypedFormValuePair_InitItem {
struct TESFile;
class TESForm {
public:
  void *methods;
  struct Files {
    TESFile **data;
    int count;
  } *sourceFiles;
};
extern TESFile *TESFile_GetIndexFile(TESFile *, unsigned);
extern void TESFile_AdjustFormIDFileIndex(const TESFile *, unsigned &);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
namespace BGSTypedFormValuePair {
union SharedVal {
  float value;
  TESForm *form;
};
} // namespace BGSTypedFormValuePair
template <class K, class V> struct BSTTuple {
  K first;
  V second;
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *entries() const { return static_cast<T *>(data); }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct iterator : IteratorBase {
    T *value;
    iterator(T *p) : value(p) {}
    T &operator*() const { return *value; }
    bool operator!=(const iterator &other) const {
      return value != other.value;
    }
    T *operator->() const { return value; }
    iterator &operator++() {
      ++value;
      return *this;
    }
  };
  iterator begin() const { return empty() ? 0 : entries(); }
  iterator end() const { return empty() ? 0 : entries() + size; }
  T *erase(T *it) {
    unsigned index = static_cast<unsigned>(it - entries());
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
      --size;
    }
    if (!size)
      return 0;
    return entries() + index;
  }
  ~BSTArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  static void operator delete(void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
  }
};
namespace BGSTypedFormValuePair {
typedef BSTTuple<TESForm *, SharedVal> Pair;
typedef BSTArray<Pair, BSTArrayHeapAllocator> Pairs;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 0x62; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
static inline TESForm *resolve(unsigned &uitempint, TESForm *apOwner) {
  TESFile *file = apOwner->sourceFiles && apOwner->sourceFiles->count > 0
                      ? apOwner->sourceFiles
                            ->data[unsigned(apOwner->sourceFiles->count) - 1]
                      : 0;
  if (uitempint > 0x7ff && file) {
    TESFile *indexed = TESFile_GetIndexFile(file, (uitempint >> 24) + 1);
    if (!indexed)
      indexed = file;
    TESFile_AdjustFormIDFileIndex(indexed, uitempint);
  }
  return TESForm_GetFormByNumericID(uitempint);
}
// src: PC_PDB_2019 0x1401558d0
void InitItem(Pairs *&arpPairs, TESForm *apOwner) {
  MemoryContext context;
  if (arpPairs) {
    bool missing = false;
    for (Pair &pair : *arpPairs) {
      Pair *p = &pair;
      unsigned uitempint = unsigned(reinterpret_cast<size_t>(p->first));
      if ((uitempint && apOwner && !(p->first = resolve(uitempint, apOwner))) ||
          !p->first)
        missing = true;
    }
    if (missing) {
      Pairs *a = arpPairs;
      for (auto p = a->begin(); (a && p != a->end());) {
        if (!p->first)
          p = a->erase(p.value);
        else
          ++p;
      }
      if (!arpPairs->size) {
        delete arpPairs;
        arpPairs = 0;
      }
    }
  }
}
} // namespace BGSTypedFormValuePair
}   // namespace ns_BGSTypedFormValuePair_InitItem

// @f4 0x1401560c0
namespace ns_BSTArray_ConditionalRemove_lambda_1f34fa84_bool {
struct Elem { void* ptr; uint64_t pad; };
struct Ctx {
    int operator()(const Elem& e, bool& remove) const {
        remove = (e.ptr == 0); return 1;
    }
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    struct Iter {
        Elem* ptr;
        Iter(Elem* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates array entries and removes null pointer elements.
// src: PC_PDB_2019 0x1401560c0
void Array::ForEachRemovable(Ctx& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_1f34fa84_bool

// @f4 0x1429abf20
namespace ns_init_bBackgroundLoadVMData {
// src: PC_PDB_2019 0x1429abf20: bBackgroundLoadVMData. One definition, two functions: its dynamic initializer 0x1429abf20 and its atexit
// destructor 0x142b57cd0.
SettingT<INISettingCollection> bBackgroundLoadVMData("bBackgroundLoadVMData:General", true);
}   // namespace ns_init_bBackgroundLoadVMData

// @f4 0x142b57cd0
namespace ns_atexit_bBackgroundLoadVMData {
// src: PC_PDB_2019 0x1429abf20: bBackgroundLoadVMData. One definition, two functions: its dynamic initializer 0x1429abf20 and its atexit
// destructor 0x142b57cd0.
SettingT<INISettingCollection> bBackgroundLoadVMData("bBackgroundLoadVMData:General", true);
}   // namespace ns_atexit_bBackgroundLoadVMData
