// Functions of shared/tesforms/objects/BGSOutfit in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "shared/IFormFactory.h"

// @f4 0x1402f83c0  shared/tesforms/objects/BGSOutfit.cpp:30
namespace ns_BGSOutfit_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

class TESForm_ctor_
{
public:
    TESForm_ctor_() throw();
    virtual ~TESForm_ctor_();

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

void TESForm_InitializeData(void* form) throw();

class BGSOutfit : public TESForm_ctor_
{
public:
    BGSOutfit();
    virtual ~BGSOutfit();

    LocalBSTArray<void*> OutfitItemA;    // 0x20
};

BGSOutfit::BGSOutfit()
{
    TESForm_InitializeData(this);
    formType = 0x80;
}
}   // namespace ns_BGSOutfit_ctor

// @f4 0x1402f89c0  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_TESForm_BSTArrayHeapAllocator {
struct EightByteArrayStorage {
    uint64_t* data;
    uint32_t capacity;
};
struct BSTArray_TESForm_ptr : EightByteArrayStorage {
    uint32_t iSize;
};
struct HeapAllocatorView {
    const void* dispatch;
    BSTArray_TESForm_ptr* array;
};
extern "C" const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" bool BSTArrayBase_SetAllocSize(uint32_t* size, HeapAllocatorView* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t elementSize);

extern "C" void AllocateSufficient_TESForm_BSTArrayHeapAllocator(BSTArray_TESForm_ptr* arArray, uint32_t auiNumToAdd)
{
    const uint32_t requested = arArray->iSize + auiNumToAdd;
    if (requested > arArray->capacity) {
        HeapAllocatorView allocator = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, arArray };
        BSTArrayBase_SetAllocSize(&arArray->iSize, &allocator, arArray->capacity, requested, sizeof(uint64_t));
    }
}
}   // namespace ns_AllocateSufficient_TESForm_BSTArrayHeapAllocator

// @f4 0x1402f8a10  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSOutfit_128_ctor {
class BGSOutfit;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSOutfit, 128>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(128, this);
}
}   // namespace ns_ConcreteFormFactory_BGSOutfit_128_ctor

// @f4 0x1402f8a80  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSOutfit_128_dtor {
class BGSOutfit;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSOutfit, 128>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(128);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSOutfit_128_dtor

// @f4 0x1402f8ae0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSOutfit_128_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSOutfit;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSOutfit, 128>* ConcreteFormFactory_BGSOutfit_128_scalar_deleting_dtor(ConcreteFormFactory<BGSOutfit, 128>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSOutfit, 128>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSOutfit_128_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402f8b50
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSOutfit_128_83_1_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSOutfit;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSOutfit, 128>* ConcreteObjectFormFactory_BGSOutfit_128_83_1_scalar_deleting_dtor(ConcreteFormFactory<BGSOutfit, 128>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSOutfit, 128>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSOutfit_128_83_1_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402f8bc0
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSOutfit_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSOutfit_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSOutfit_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1402f8c20  bscore/BSTArray.inl:602
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_TESForm_BSTArrayHeapAllocator_Add_BGSOutfit(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t iindex = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + iindex) Keyword*(keyword);
    return iindex;
}

// @f4 0x1402f8c80  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSOutfit_128_Create {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

class TESForm_ctor_
{
public:
    TESForm_ctor_() throw();
    virtual ~TESForm_ctor_();

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

void TESForm_InitializeData(void* form) throw();

class BGSOutfit : public TESForm_ctor_
{
public:
    BGSOutfit() throw()
    {
        TESForm_InitializeData(this);
        formType = 0x80;
    }
    virtual ~BGSOutfit();

    LocalBSTArray<void*> items;    // 0x20
};

BGSOutfit* ConcreteFormFactory_BGSOutfit_128_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x38, 0, false);
    return memory ? new (memory) BGSOutfit() : 0;
}
}   // namespace ns_ConcreteFormFactory_BGSOutfit_128_Create

// @f4 0x1402f8d10  shared/formcomponents/TESForm.h:219
// src: PDB 1.10.155 name ConcreteFormFactory::GetFormID.
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSOutfit factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID ConcreteFormFactory_BGSOutfit_GetFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x80);
}

// @f4 0x1402f8d20  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSOutfit_128_GetFormName {
struct ConcreteFormFactory_BGSOutfit_128 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteFormFactory_BGSOutfit_128_GetFormName(ConcreteFormFactory_BGSOutfit_128* self) {
    return self->pName;
}
}   // namespace ns_ConcreteFormFactory_BGSOutfit_128_GetFormName

// @f4 0x1402f8d30  shared/formcomponents/TESForm.h:235
// src: PDB 1.10.155 name ConcreteObjectFormFactory::GetObjectCategory.
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSOutfit factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory_BGSOutfit_GetObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}

// @f4 0x1402f8d40  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSOutfit_128_83_1_GetObjectName {
struct ConcreteObjectFormFactory_BGSOutfit_128_83_1 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteObjectFormFactory_BGSOutfit_128_83_1_GetObjectName(ConcreteObjectFormFactory_BGSOutfit_128_83_1* self) {
    return self->pName;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSOutfit_128_83_1_GetObjectName

// @f4 0x1402f8d50  shared/formcomponents/TESForm.h:234
// src: PDB 1.10.155 name ConcreteObjectFormFactory::GetObjectType.
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSOutfit factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE ConcreteObjectFormFactory_BGSOutfit_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x53);
}

// @f4 0x1402f8d60  bscore/BSTArray.inl:367
struct UnknownRecord
{
    __int64 pBuffer;
    int iAllocSize;
};
int BSTArray_TESForm_BSTArrayHeapAllocator_QAllocSize(const UnknownRecord* record)
{
    return record->iAllocSize;
}

// @f4 0x1402f8d70  bscore/BSTArray.inl:451
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_SetAllocSize {
struct TESForm;  // TESForm
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void TESFormPtrArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, sizeof(TESForm*));
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1429c2170  shared/tesforms/objects/BGSOutfit.cpp:24
extern void* sOutfitFactory;
extern void* ConcreteObjectFormFactory_BGSOutfit_128_83_1_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sOutfitFactory();
int atexit_atonexit(void (*apFunc)());

void init_sOutfitFactory()
{
	IFormFactory_RegisterFormFactory(0x80, &sOutfitFactory);
	sOutfitFactory = ConcreteObjectFormFactory_BGSOutfit_128_83_1_vftable;
	atexit_atonexit(atexit_sOutfitFactory);
}
