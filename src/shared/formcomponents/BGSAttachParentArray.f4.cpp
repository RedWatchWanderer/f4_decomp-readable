// Functions of shared/formcomponents/BGSAttachParentArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdio.h>
#include <new>

// @f4 0x140046f80
namespace ns_BGSAttachParentArray_SetParentGroupNumber {
class BGSKeyword;
class BGSAttachParentArray {
public:
  void SetParentGroupNumber(BGSKeyword *, unsigned);
};
struct ParentGroup {
  BGSKeyword *parent;
  unsigned group;
  ParentGroup &operator=(const ParentGroup &rhs) {
    if (&rhs != this) {
      parent = rhs.parent;
      group = rhs.group;
    }
    return *this;
  }
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct Allocation : BSTArrayHeapAllocator {
  Allocation() { BSTArrayHeapAllocator_ctor(this); }
};
struct Count : BSTArrayBase {
  Count() { BSTArrayBase_ctor(this); }
};
struct ParentGroups : Allocation, Count {
  unsigned find(BGSKeyword *parent) const {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if (parent == static_cast<ParentGroup *>(data)[i].parent)
        index = i;
    return index;
  }
};
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);

struct Entry {
  const BGSAttachParentArray *key;
  ParentGroups *value;
  Entry *next;
};
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_SetAt_BGSAttachParentArray(void *, Entry *, unsigned,
                          const BGSAttachParentArray *const &,
                          ParentGroups *const &, void *);
extern void BSTScatterTableBase_Rehash_BGSAttachParentArray(void *);
extern unsigned BSTArray_Add_BGSAttachParentArray(ParentGroups *, BGSKeyword *, unsigned);
extern void BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSTArrayHeapAllocator_Remove(ParentGroups *, unsigned, unsigned);
extern void *BSTArray_scalar_deleting_dtor_BGSAttachParentArray(ParentGroups *, unsigned);
extern void BSTScatterTableKernel_NoOpFunctor_BGSAttachParentArray(const BGSAttachParentArray *const &,
                          ParentGroups *const &);
struct ParentTable {
  unsigned allocator, capacity;
  struct Availability {
    unsigned freeCount, freeIndex;
  } availability;
  Entry *sentinel;
  void *context;
  Entry *entries;
  static unsigned Hash(const BGSAttachParentArray *key) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  bool Get(const BGSAttachParentArray *key, ParentGroups *&value) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        while (e && e->key != key) {
          e = e->next;
          if (!e)
            break;
          if (e == sentinel) {
            e = 0;
            break;
          }
        }
        found = e;
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
  void resetFreeSlots() {
    availability.freeCount = 0;
    availability.freeIndex = 0;
  }
};
extern ParentTable AttachParentGroupArrayMap_at_8;
// src: PC_PDB_2019 0x140046f80
void BGSAttachParentArray::SetParentGroupNumber(BGSKeyword *apParent,
                                                unsigned auiGroupID) {
  if (!apParent)
    return;
  ParentTable &table = AttachParentGroupArrayMap_at_8;
  ParentGroups *pgroupA = 0;
  table.Get(this, pgroupA);
  if (auiGroupID) {
    if (!pgroupA) {
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
      void *mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ParentGroups), 0, false);
      pgroupA = mem ? new (mem) ParentGroups : 0;
      ParentGroups *value = pgroupA;
      const BGSAttachParentArray *key = this;
      unsigned crc;
      struct NoOpPreviousValueFunctor {
      } previous;
      BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, reinterpret_cast<size_t>(key), 0);
      unsigned hash = crc;
      while (!BSTScatterTableKernel_SetAt_BGSAttachParentArray(&table, table.entries, hash, key, value, &previous))
        BSTScatterTableBase_Rehash_BGSAttachParentArray(&table);
    }
    unsigned index = pgroupA->find(apParent);
    if (index != ~0u) {
      ParentGroup group = {apParent, auiGroupID};
      static_cast<ParentGroup *>(pgroupA->data)[index] = group;
    } else
      BSTArray_Add_BGSAttachParentArray(pgroupA, apParent, auiGroupID);
  } else if (pgroupA) {
    unsigned index = pgroupA->find(apParent);
    if (index == ~0u)
      return;
    BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSTArrayHeapAllocator_Remove(pgroupA, index, 1);
    if (!pgroupA->size) {
      unsigned hash = ParentTable::Hash(this);
      if (table.entries) {
        Entry *cursor = table.entries + (hash & (table.capacity - 1));
        if (cursor->next) {
          Entry *previous = 0;
          do {
            if (cursor->key == this) {
              Entry *next = cursor->next;
              if (next == table.sentinel) {
                if (previous)
                  previous->next = table.sentinel;
                cursor->next = 0;
              } else {
                cursor->next = 0;
                memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
                next->next = 0;
              }
              ++table.availability.freeCount;
              break;
            }
            previous = cursor;
            cursor = cursor->next;
          } while (cursor != table.sentinel);
        }
      }
      BSTArray_scalar_deleting_dtor_BGSAttachParentArray(pgroupA, 1);
      if (table.capacity == table.availability.freeCount) {
        if (table.entries) {
          Entry *e = table.entries;
          unsigned left = table.capacity;
          while (left--) {
            if (e->next) {
              BSTScatterTableKernel_NoOpFunctor_BGSAttachParentArray(e->key, e->value);
              e->next = 0;
            }
            ++e;
          }
          Entry *buffer = table.entries;
          if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer),
                          &MemoryManager_Instance_uiinitFence);
          MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
          table.entries = 0;
          table.capacity = 0;
        } else {
          table.capacity = 0;
        }
        table.resetFreeSlots();
      }
    }
  }
}
}   // namespace ns_BGSAttachParentArray_SetParentGroupNumber

// @f4 0x140047620
namespace ns_BGSAttachParentArray_Load_TESFile_TESForm {

// Reads a form's attach parent slots (APPR/PNAM) and their parent groups (GNAM/APGD) from a plugin record.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    // A temporary block from the scrap heap, freed when it goes out of scope.  src: PC_PDB_2019
    class AutoScrapBuffer {
    public:
        // src: PC_PDB_2019 0x141b0ecc0
        AutoScrapBuffer(size_t size, size_t alignment);
        // src: PC_PDB_2019 0x141b0ed40
        ~AutoScrapBuffer();

        void* GetPtr() const { return data; }

        void* data;
    };
};

// The record chunk types.  src: PC_PDB_2019 (CHUNK_ID; the enumerator names are reasoned)
enum CHUNK_ID {
    kAttachParentGroupChunk = 0x44475041,  // APGD
    kGroupChunk = 0x4D414E47,              // GNAM
    kParentChunk = 0x4D414E50,             // PNAM
    kAttachParentChunk = 0x52505041        // APPR
};

class TESForm;

// A plugin file being loaded.  src: PC_PDB_2019
class TESFile {
public:
    // src: PC_PDB_2019 0x1401316e0
    CHUNK_ID GetTESChunk();
    // src: PC_PDB_2019 0x1401317f0
    bool GetChunkData(void* buffer, uint32_t size);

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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint32_t actualChunkSize;
};

// The form types.  src: PC_PDB_2019 (ENUM_FORM_ID; the enumerator name is reasoned)
enum ENUM_FORM_ID {
    kKeywordForm = 4  // KYWD
};

// A form record.  src: PC_PDB_2019
class TESForm {
public:
    virtual ~TESForm();

    // src: PC_PDB_2019 0x140153690
    TESFile* GetFile(int index);
    // src: PC_PDB_2019 0x1401549f0
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    // src: PC_PDB_2019 0x140152c90
    static TESForm* GetFormByNumericID(uint32_t formID);

    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

// A keyword form.  src: PC_PDB_2019
class BGSKeyword : public TESForm {
};

// The base of all form components.  src: PC_PDB_2019
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// A list of keywords of one keyword type.  src: PC_PDB_2019
template <int KEYWORD_TYPE>
class BGSTypedKeywordValueArray {
public:
    // src: PC_PDB_2019 0x1400491d0 (for type 2)
    void LoadData(TESFile* file, TESForm* form);

    void* array;
    uint32_t size;
};

// The attach parent slots of a form.  src: PC_PDB_2019
class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2> {
public:
    // src: PC_PDB_2019 0x140046f80
    void SetParentGroupNumber(BGSKeyword* keyword, uint32_t group);

    void Load(TESFile* file, TESForm* form);
};

// src: PC_PDB_2019 0x140047620
void BGSAttachParentArray::Load(TESFile* file, TESForm* form)
{
    switch (file->GetTESChunk()) {
    case kAttachParentChunk:
    case kParentChunk:
        LoadData(file, form);
        break;
    case kGroupChunk:
    case kAttachParentGroupChunk: {
        uint32_t size = file->actualChunkSize;
        MemoryManager::AutoScrapBuffer buffer(size, 8);
        uint32_t* data = static_cast<uint32_t*>(buffer.GetPtr());
        uint32_t count = size / 4;
        file->GetChunkData(data, count * 4);
        for (uint32_t i = 0; i < count;) {
            uint32_t keywordID = data[i++];
            uint32_t group = data[i++];
            if (group) {
                TESForm::AddCompileIndex(keywordID, form->GetFile(-1));
                TESForm* keyword = TESForm::GetFormByNumericID(keywordID);
                if (keyword && keyword->formType == kKeywordForm) {
                    SetParentGroupNumber(static_cast<BGSKeyword*>(keyword), group);
                }
            }
        }
        break;
    }
    }
}
}   // namespace ns_BGSAttachParentArray_Load_TESFile_TESForm

// @f4 0x1400491d0
namespace ns_BGSTypedKeywordValueArray_2_LoadData_TESFile_TESForm {
class TESFile {
public:
    uint8_t unk00[0x2b8];
    uint32_t uiChunkSize;
    bool GetChunkData(void* apBuffer, uint32_t auiMaxSize);
};

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class BGSKeyword : public TESForm {
public:
    enum KeywordType { kType0 = 0, kTypeN = 2 };
    static uint16_t GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

class MemoryManager {
public:
    struct AutoScrapBuffer {
        void* pBuffer;
        AutoScrapBuffer(size_t auiSize, size_t auiAlign);
        ~AutoScrapBuffer();
    };
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
    friend struct TypedKeywordValue;
public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAlign);
};

extern "C" char MemoryManager_Instance_cbuffer[1];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

struct TypedKeywordValue {
    uint16_t usKeywordIndex;
    __forceinline TypedKeywordValue() : usKeywordIndex(0xFFFF) {}
    void* operator new[](size_t auiSize) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0, false);
    }
};

static __forceinline BGSKeyword* ResolveKeyword(uint32_t auiFormID, TESForm* apForm) {
    if (auiFormID && apForm) {
        TESForm::AddCompileIndex(auiFormID, apForm->GetFile(-1));
        return dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(auiFormID));
    }
    return reinterpret_cast<BGSKeyword*>(static_cast<uintptr_t>(auiFormID));
}

template <int N>
class BGSTypedKeywordValueArray {
public:
    TypedKeywordValue* pArray;
    uint32_t uiSize;

    void LoadData(TESFile* apFile, TESForm* apForm);
};

// src: PC_PDB_2019 0x1400491d0
template <>
void BGSTypedKeywordValueArray<2>::LoadData(TESFile* apFile, TESForm* apForm) {
    uiSize = apFile->uiChunkSize >> 2;
    if (uiSize) {
        pArray = new TypedKeywordValue[uiSize];
        MemoryManager::AutoScrapBuffer kBuf(static_cast<size_t>(uiSize) * 4, 8);
        uint32_t* pIDs = static_cast<uint32_t*>(kBuf.pBuffer);
        apFile->GetChunkData(pIDs, uiSize * 4);
        for (uint32_t i = 0; i < uiSize; ++i) {
            TypedKeywordValue* pDst = &pArray[i];
            BGSKeyword* pKw = ResolveKeyword(pIDs[i], apForm);
            if (pKw) {
                pDst->usKeywordIndex = BGSKeyword::GetIndexForTypedKeyword(pKw, static_cast<BGSKeyword::KeywordType>(2));
            }
        }
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_2_LoadData_TESFile_TESForm
