// Functions of shared/tesforms/character/BGSRelationship in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140588910
namespace ns_BGSRelationship_SetRelationshipLevel_TESNPC_TESNPC_BGSRelationship_RELATIONSHIP_LEVEL {
class TESFile;
class TESNPC;
class TESDataHandler {
public:
  void ReleaseForm(class TESForm *);
  bool AddFormToDataHandler(class TESForm *);
};

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}

class TESForm {
public:
  virtual ~TESForm();
  virtual void vf01();
  virtual void vf02();
  virtual void vf03();
  virtual void vf04();
  virtual void vf05();
  virtual void vf06();
  virtual void vf07();
  virtual void vf08();
  virtual void vf09();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void MarkChanged(unsigned);
  TESFile *GetFile(int) const;
  char pad08[0x08];
  unsigned flags;
  unsigned formID;
  char pad18[0x08];
};

extern void *operator_new(unsigned __int64);

class BGSRelationship : public TESForm {
public:
  enum RELATIONSHIP_LEVEL { RL_NONE = 0 };
  BGSRelationship();
  static void *operator new(size_t size) { return operator_new(size); }
  static BGSRelationship *SetRelationshipLevel(TESNPC *apNPC1, TESNPC *apNPC2,
                                               RELATIONSHIP_LEVEL aeLevel);
  TESNPC *pNPC1;
  TESNPC *pNPC2;
  void *pAssocType;
  unsigned uiPackedData;
};

struct RelationMap {
  struct Entry {
    unsigned __int64 key;
    BGSRelationship *value;
    Entry *next;
  };
  struct NoOp {};
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(unsigned __int64 key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
  __forceinline Entry *Find(unsigned __int64 key) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return found;
  }
  __forceinline void Erase(unsigned __int64 key) {
    unsigned hash = Hash(key);
    if (entries) {
      Entry *cursor = entries + (hash & (capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == key) {
            Entry *next = cursor->next;
            if (next == sentinel) {
              if (previous)
                previous->next = sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }
            ++freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != sentinel);
      }
    }
  }
};

extern RelationMap BGSRelationship_RelationshipMap_at_8;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_17;
extern __declspec(thread) unsigned etMemContextS_2;
extern bool BSTScatterTableKernel_SetAt_BGSRelationship(RelationMap *, RelationMap::Entry *, unsigned,
                          const unsigned __int64 &, BGSRelationship *const &,
                          RelationMap::NoOp &);
extern void BSTScatterTableBase_Rehash_BGSRelationship(RelationMap *);

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS_2) {
    etMemContextS_2 = category;
  }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

static __forceinline void SetLevel(BGSRelationship *p, unsigned level) {
  p->uiPackedData &= 0x80000000;
  p->uiPackedData |= level;
  p->MarkChanged(2);
}

// src: PC_PDB_2019 0x140588910
BGSRelationship *
BGSRelationship::SetRelationshipLevel(TESNPC *apNPC1, TESNPC *apNPC2,
                                      RELATIONSHIP_LEVEL aeLevel) {
  MemoryContext context(0x62);
  BGSRelationship *result = 0;
  if (apNPC1 && apNPC2) {
    unsigned id2 = reinterpret_cast<TESForm *>(apNPC2)->formID;
    unsigned id1 = reinterpret_cast<TESForm *>(apNPC1)->formID;
    if (id1 < id2) {
      unsigned t = id2;
      id2 = id1;
      id1 = t;
    }
    unsigned __int64 key = (unsigned __int64(id1) << 32) | id2;
    unsigned __int64 uikey = key;
    RelationMap::Entry *entry = BGSRelationship_RelationshipMap_at_8.Find(key);
    if (entry)
      result = entry->value;
    if (!result) {
      if (aeLevel != 4) {
        BGSRelationship *prelation = new BGSRelationship();
        result = prelation;
        prelation->pNPC1 = apNPC1;
        result->pNPC2 = apNPC2;
        unsigned hash = RelationMap::Hash(key);
        RelationMap::NoOp noop;
        while (!BSTScatterTableKernel_SetAt_BGSRelationship(&BGSRelationship_RelationshipMap_at_8, BGSRelationship_RelationshipMap_at_8.entries, hash,
                              uikey, prelation, noop))
          BSTScatterTableBase_Rehash_BGSRelationship(&BGSRelationship_RelationshipMap_at_8);
        BSTSingletonSDMBase_pinstanceS_17->AddFormToDataHandler(result);
      }
    } else if (aeLevel == 4) {
      if (!result->GetFile(-1)) {
        BSTSingletonSDMBase_pinstanceS_17->ReleaseForm(result);
        BGSRelationship_RelationshipMap_at_8.Erase(key);
        delete result;
        result = 0;
      } else {
        result->uiPackedData &= 0x80000004;
        result->uiPackedData |= 4;
        result->MarkChanged(2);
        result->uiPackedData &= 0x7fffffff;
        result->MarkChanged(2);
        result = 0;
      }
    }
    if (result)
      SetLevel(result, aeLevel);
  }
  return result;
}
}   // namespace ns_BGSRelationship_SetRelationshipLevel_TESNPC_TESNPC_BGSRelationship_RELATIONSHIP_LEVEL

// @f4 0x1405899c0
namespace ns_ConcreteObjectFormFactory_BGSRelationship_125_80_5_ctor {
// The constructor of ConcreteObjectFormFactory<BGSRelationship, 125, 80, 5>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 125 (0x7d); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSRelationship;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1405899c0 {
public:
    IFormFactory_1405899c0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1405899c0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1405899c0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1405899c0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1405899c0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSRelationship, 125, 80, 5>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSRelationship_125_80_5_ctor

// @f4 0x140589b50
namespace ns_ConcreteObjectFormFactory_BGSRelationship_125_80_5_dtor {
// The destructor of ConcreteFormFactory<BGSRelationship, 125>: clears the factory slot of form type 125 (0x7d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSRelationship;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSRelationship_125_80_5_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSRelationship_125_80_5_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSRelationship, 125>::ConcreteObjectFormFactory_BGSRelationship_125_80_5_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSRelationship_125_80_5_dtor

// @f4 0x142b6dc90
namespace ns_atexit_sRelationshipFactory {
// Destroys the global ConcreteFormFactory<BGSRelationship, 125>: clears the factory slot of form type 125 (0x7d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSRelationship;  // src: RTTI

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

// The global factory for BGSRelationship (form type 125).
extern ConcreteFormFactory<BGSRelationship, 125> sRelationshipFactory;

// Destroys the global factory at shutdown.
void atexit_sRelationshipFactory()
{
    sRelationshipFactory.ConcreteFormFactory<BGSRelationship, 125>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sRelationshipFactory
