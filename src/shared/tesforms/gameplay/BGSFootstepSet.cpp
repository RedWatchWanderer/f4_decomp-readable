// Functions of shared/tesforms/gameplay/BGSFootstepSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "TESForm.h"
#include <string.h>

// @f4 0x1404aa6d0
namespace ns_BGSFootstepSet_ctor {
uint64_t TESForm_ctor();
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);

extern unsigned char BGSFootstepSet_vftable[];

uint64_t BGSFootstepSet_ctor(uint64_t arg1)
{
    TESForm_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BGSFootstepSet_vftable);
    uint64_t loopValue1 = arg1 + 0x20;
    uint32_t loopValue2 = 4;
    do {
        BSTArrayHeapAllocator_ctor(loopValue1);
        BSTArrayBase_ctor(loopValue1 + 0x10);
        loopValue1 = (loopValue1 + 0x18);
        loopValue2 = (loopValue2 - 1);
    } while (static_cast<int32_t>(loopValue2) >= 0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x73;
    return arg1;
}
}   // namespace ns_BGSFootstepSet_ctor

// @f4 0x1404aa740
namespace ns_BGSFootstepSet_FindFootstep {
// addr: 0x1404aa740
// src: public symbol (BGSFootstepSet::FindFootstep)

struct BSFixedString_1404aa740 {
    const void* pData;

    bool operator==(const BSFixedString_1404aa740& rhs) const { return pData == rhs.pData; }
};

class BGSFootstep {
public:
    uint8_t base[0x20];
    BSFixedString_1404aa740 TagString;
    void* pImpactSet;
};

template <class T>
struct BSTArray_1404aa740 : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T* begin() const { return empty() ? nullptr : (T*)data; }
    T* end() const { return empty() ? nullptr : (T*)data + size; }
};

class BGSFootstepSet_1404aa740 {
public:
    virtual ~BGSFootstepSet_1404aa740();
    BGSFootstep* BGSFootstepSet_FindFootstep(uint32_t auiMode, const BSFixedString_1404aa740& arTag) const;

    uint8_t base[0x18];
    BSTArray_1404aa740<BGSFootstep*> EntriesA[5];
};

BGSFootstep* BGSFootstepSet_1404aa740::BGSFootstepSet_FindFootstep(uint32_t auiMode, const BSFixedString_1404aa740& arTag) const
{
    BGSFootstep* result = nullptr;
    if (auiMode < 5) {
        const BSTArray_1404aa740<BGSFootstep*>& entries = EntriesA[auiMode];
        for (BGSFootstep* const& footstep : entries) {
            if (footstep && footstep->TagString == arTag) {
                result = footstep;
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_BGSFootstepSet_FindFootstep

// @f4 0x1404aa7a0
namespace ns_BGSFootstepSet_InitializeData {
struct Object2_1404ab2f0;

extern const void* const BGSFootstepSet_vftable[];

struct Object;
void TESForm_ctor(void*);
void TESForm_dtor(void* object);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(Object2_1404ab2f0*);

struct Object2_1404aa7a0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t kind;
    Object2_1404aa7a0 arrays[5];
};

void BGSFootstepSet_InitializeData()
{
    Object object;
    TESForm_ctor((void*)&object);
    int count = 4;
    Object2_1404aa7a0* item = object.arrays;
    object.vtable = BGSFootstepSet_vftable;
    for (int i = count; i >= 0; --i)
    {
        BSTArrayHeapAllocator_ctor(&item->allocator);
        BSTArrayBase_ctor(&item->base);
        ++item;
    }
    object.kind = 0x73;
    Object2_1404aa7a0* tail = object.arrays + 5;
    for (int i = count; i >= 0; --i)
    {
        --tail;
        if (tail->allocator.data)
        {
            tail->allocator.Deallocate();
            tail->base.size = 0;
        }
        BSTArrayBase_dtor(&tail->base);
        BSTArrayHeapAllocator_dtor((Object2_1404ab2f0*)&tail->allocator);
    }
    TESForm_dtor(&object);
}
}   // namespace ns_BGSFootstepSet_InitializeData

// @f4 0x1404aad90
namespace ns_lambda_37a9c433_operator_call {
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char BGSFootstep_RTTI_Type_Descriptor[];
__int64 TESForm_GetFormByNumericID(int);
__int64 TESForm_GetFile(__int64, int);
void TESForm_AddCompileIndex(__int64, __int64);
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
__int64 RTDynamicCast(__int64, int, __int64, __int64, int);

int lambda_37a9c433_operator_call(__int64 a0, __int64 a1)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    int v_lh0;
    unsigned int v1006;
    __int64 v1011;
    __int64 v1020;
    __int64 v1021;
    unsigned int v1035;
    __int64 v1040;
    __int64 v1049;
    __int64 v1050;
    unsigned int v1051;
    __int64 v1052;

    __int64 v1066;
    __int64 v1067;
    __int64 v1068;
    unsigned int v1069;
    __int64 v1070;
    unsigned int v1071;
    unsigned int v1076;
    __int64 v1085;
    __int64 v1086;
    __int64 v1087;
    unsigned int v1088;
    __int64 t19;
    v1003 = (__int64)((__int64)(a0));
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1005 = (__int64)((__int64)(a1));
    v_lh0 = (int)((unsigned int)(a1));
    __int64 v1057;
    if ((unsigned int)(a1) != (unsigned int)0) {
        if (v1004 != (__int64)0) {
            v1006 = (unsigned int)((int)(-1));
            v1011 = (__int64)TESForm_GetFile((__int64)(v1004), (int)((int)(v1006)));
            v1020 = (__int64)((__int64)&v_lh0);
            v1021 = (__int64)(v1011);
            TESForm_AddCompileIndex((__int64)(v1020), (__int64)(v1021));
            v1035 = (unsigned int)(v_lh0);
            v1040 = (__int64)TESForm_GetFormByNumericID((int)((int)(v1035)));
            v1049 = (__int64)((__int64)BGSFootstep_RTTI_Type_Descriptor);
            v1050 = (__int64)((__int64)TESForm_RTTI_Type_Descriptor);
            v1051 = (unsigned int)((unsigned int)0);
            v1052 = (__int64)(v1040);
            v1057 = (__int64)RTDynamicCast((__int64)(v1052), (int)((int)(v1051)), (__int64)(v1050), (__int64)(v1049), (int)((int)0));
            v1005 = (__int64)(v1057);
            if (v1057 == (__int64)0) goto L1404aae49;
        }
    }
    v1066 = (__int64)(*(__int64*)((char*)(v1003)));
    v1067 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    v1068 = (__int64)((__int64)&lframe);
    v1069 = (unsigned int)(*(int*)((char*)(v1066) + 8));
    v1070 = (__int64)(v1066 + (__int64)16);
    v1071 = (unsigned int)((int)8);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1067);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1066);
    v1076 = (int)BSTArrayBase_AddUninitialized((__int64)(v1070), (__int64)(v1068), (int)((int)(v1069)), (int)((int)(v1071)));
    if (v1076 != (unsigned int)(-1)) {
        v1085 = (unsigned int)(v1076);
        v1086 = (__int64)(*(__int64*)((char*)(v1066)));
        t19 = (__int64)(v1085 << (int)3);
        v1087 = (__int64)(v1086 + t19);
        v1088 = (unsigned int)((int)1);
        if (v1087 == (__int64)0) {
          ;
      return (int)((int)(v1088));
        }
        *(__int64*)((char*)(v1087)) = (__int64)(v1005);
        return (int)((int)(v1088));
    }
    L1404aae49:;
    v1088 = (unsigned int)((int)1);
    ;
    return (int)((int)(v1088));
}
}   // namespace ns_lambda_37a9c433_operator_call

// @f4 0x1404aaee0
namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_ForEach_lambda_37a9c433 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFile;

// A game form.  src: PC_PDB_2019 TESForm
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& aFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t aFormID);
};

// A footstep form.  src: PC_PDB_2019 BGSFootstep
class BGSFootstep : public TESForm {
};

namespace BSContainer {
// What a ForEach callback asks for next.  src: PC_PDB_2019 BSContainer::ForEachResult
enum ForEachResult {
    kStop,
    kContinue
};
}

class Unknown_Array;

// The captures of the lambda: the array the resolved footsteps go to and the form whose file the ids come from.
struct Unknown_Lambda {
    Unknown_Array* pTarget;
    TESForm* pOwner;
};

// A BSTArray of footsteps on the heap allocator.  src: PC_PDB_2019 BSTArray<BGSFootstep*,BSTArrayHeapAllocator>
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSFootstep** begin()
    {
        BGSFootstep** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<BGSFootstep**>(data);
        }
        return first;
    }
    BGSFootstep** end()
    {
        BGSFootstep** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSFootstep**>(data) + size;
        }
        return last;
    }

    void Add(BGSFootstep* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSFootstep*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            BGSFootstep** slot = static_cast<BGSFootstep**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    // ForEach with the loader's lambda: turns each stored form id into its footstep and adds it to the target.
    BSContainer::ForEachResult BSTArray_BGSFootstep_BSTArrayHeapAllocator_ForEach_lambda_37a9c433(const Unknown_Lambda& functor);
};

// src: PC_PDB_2019 0x1404aaee0
BSContainer::ForEachResult Unknown_Array::BSTArray_BGSFootstep_BSTArrayHeapAllocator_ForEach_lambda_37a9c433(const Unknown_Lambda& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSFootstep** it = begin(), **last = end(); it != last && result == BSContainer::kContinue; ++it) {
        BGSFootstep* pFootstep = *it;
        TESForm* pOwner = functor.pOwner;
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pFootstep));
        if (formID && pOwner) {
            TESForm::AddCompileIndex(formID, pOwner->GetFile(-1));
            pFootstep = dynamic_cast<BGSFootstep*>(TESForm::GetFormByNumericID(formID));
            if (!pFootstep) {
                continue;
            }
        }
        functor.pTarget->Add(pFootstep);
        result = BSContainer::kContinue;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_ForEach_lambda_37a9c433

// @f4 0x1404ab0a0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSFootstep_DEFINED")
namespace ns_TESForm_InitItemTT_BGSFootstep_TESForm_DefaultFormIDResolver_BGSFootstep {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSFootstep_DEFINED
#define F4_FORM_REFERENCE_BGSFootstep_DEFINED
class BGSFootstep : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSFootstep_TESForm_DefaultFormIDResolver_BGSFootstep(FormReference<BGSFootstep>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSFootstep*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSFootstep_TESForm_DefaultFormIDResolver_BGSFootstep
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSFootstep_DEFINED")

// @f4 0x1404ab120
namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_ctor_u_int {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_BGSFootstep_BSTArrayHeapAllocator_ctor_u_int(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_ctor_u_int

// @f4 0x1404ab180
namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_ctor_void {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSFootstep_BSTArrayHeapAllocator_ctor_void(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_ctor_void

// @f4 0x1404ab1c0
namespace ns_ConcreteFormFactory_BGSFootstepSet_115_ctor {
class TESForm;
class BGSFootstepSet;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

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
ConcreteFormFactory<BGSFootstepSet, 115>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(115, this);
}
}   // namespace ns_ConcreteFormFactory_BGSFootstepSet_115_ctor

// @f4 0x1404ab230
namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_dtor {
struct BGSFootstep;  // BGSFootstep
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSFootstep*, BSTArrayHeapAllocator>
struct BGSFootstepPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSFootstep_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSFootstepPtrArray::BSTArray_BGSFootstep_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_dtor

// @f4 0x1404ab290
namespace ns_ConcreteFormFactory_BGSFootstepSet_115_dtor {
class TESForm;
class BGSFootstepSet;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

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
ConcreteFormFactory<BGSFootstepSet, 115>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(115);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSFootstepSet_115_dtor

// @f4 0x1404ab2f0
namespace ns_BGSFootstepSet_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98;
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
};

void TESForm_dtor(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object2*);
void BSTArrayHeapAllocator_dtor(Object2*);

void BGSFootstepSet_dtor(Object* apArg1)
{
    uint8_t* cur = (uint8_t*)&apArg1->m98;
    int cur2 = 4;
    do
    {
        cur -= 0x18;
        Object2* sub = (Object2*)cur;
        if (sub->m0 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(sub);
            sub->m10 = 0;
        }
        BSTArrayBase_dtor(&sub->m10);
        BSTArrayHeapAllocator_dtor(sub);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    TESForm_dtor(apArg1);
}
}   // namespace ns_BGSFootstepSet_dtor

// @f4 0x1404ab3b0
namespace ns_TESForm_DefaultFormIDResolver_BGSFootstep_operator_call {
// src: RTTI
class BGSFootstep : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSFootstep.
BGSFootstep* TESForm_DefaultFormIDResolver_BGSFootstep_operator_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSFootstep*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSFootstep_operator_call

// @f4 0x1404ab3e0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSFootstepSet_115_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSFootstepSet;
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

ConcreteFormFactory<BGSFootstepSet, 115>* ConcreteFormFactory_BGSFootstepSet_115_scalar_deleting_dtor(ConcreteFormFactory<BGSFootstepSet, 115>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSFootstepSet, 115>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSFootstepSet_115_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404ab450
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSFootstepSet;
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

ConcreteFormFactory<BGSFootstepSet, 115>* ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_scalar_deleting_dtor(ConcreteFormFactory<BGSFootstepSet, 115>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSFootstepSet, 115>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404ab4c0
namespace ns_BGSFootstepSet_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSFootstepSet_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSFootstepSet_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSFootstepSet_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSFootstepSet_scalar_deleting_dtor

// @f4 0x1404ab520
namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_Add {
struct BGSFootstep;  // BGSFootstep

// BSTArray<BGSFootstep*, BSTArrayHeapAllocator>
struct BGSFootstepPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BGSFootstep_BSTArrayHeapAllocator_Add(BGSFootstep* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSFootstepPtrArray::BSTArray_BGSFootstep_BSTArrayHeapAllocator_Add(BGSFootstep* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSFootstep*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSFootstep**>(data)[index]) BGSFootstep*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_Add

// @f4 0x1404ab580
namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_AddUninitialized {
struct BGSFootstep;  // BGSFootstep

// BSTArray<BGSFootstep*, BSTArrayHeapAllocator>
struct BGSFootstepPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSFootstepPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSFootstep*));
}
}   // namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1404ab5c0
namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_Clear {
struct BGSFootstep;  // BGSFootstep

// BSTArray<BGSFootstep*, BSTArrayHeapAllocator>
struct BGSFootstepPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSFootstepPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_Clear

// @f4 0x1404ab5f0
namespace ns_ConcreteFormFactory_BGSFootstepSet_115_Create {
class MemoryManager;
class BGSFootstepSet;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSFootstepSet* BGSFootstepSet_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSFootstepSet, static_cast<ENUM_FORM_ID>(115)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSFootstepSet* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSFootstepSet* ConcreteFormFactory<BGSFootstepSet, static_cast<ENUM_FORM_ID>(115)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x98;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return BGSFootstepSet_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSFootstepSet_115_Create

// @f4 0x1404ab650
namespace ns_ConcreteFormFactory_BGSFootstepSet_115_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSFootstepSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSFootstepSetFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x73);
}
}   // namespace ns_ConcreteFormFactory_BGSFootstepSet_115_GetFormID

// @f4 0x1404ab660
namespace ns_ConcreteFormFactory_BGSFootstepSet_115_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSFootstepSet_115_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSFootstepSet_115_GetFormName

// @f4 0x1404ab670
namespace ns_ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSFootstepSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSFootstepSetFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_GetObjectCategory

// @f4 0x1404ab680
namespace ns_ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_GetObjectName

// @f4 0x1404ab690
namespace ns_ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSFootstepSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSFootstepSetFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x4a);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_GetObjectType

// @f4 0x1404ab6a0
namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_InitialReserve {
struct DispatchView { const void* dispatch; void* receiver; };
extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_BGSFootstep_BSTArrayHeapAllocator_InitialReserve(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1404ab6f0
namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BGSFootstep_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BGSFootstep_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_BGSFootstep_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1429cfcd0
namespace ns_init_sFootstepSetFactory {
extern void* sFootstepSetFactory;
extern void* ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sFootstepSetFactory();
int atexit_atonexit(void (*apFunc)());

void init_sFootstepSetFactory()
{
	IFormFactory_RegisterFormFactory(0x73, &sFootstepSetFactory);
	sFootstepSetFactory = ConcreteObjectFormFactory_BGSFootstepSet_115_74_6_vftable;
	atexit_atonexit(atexit_sFootstepSetFactory);
}
}   // namespace ns_init_sFootstepSetFactory
