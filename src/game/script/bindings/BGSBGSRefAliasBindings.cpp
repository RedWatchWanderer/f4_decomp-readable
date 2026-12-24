// Functions of game/script/bindings/BGSBGSRefAliasBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x1413b18d0
namespace ns_BGSBGSRefAliasBindings_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSBGSRefAliasBindings_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BGSBGSRefAliasBindings_lambda_3763db3e_ctor

// @f4 0x1413b18f0
namespace ns_BGSBGSRefAliasBindings_lambda_3763db3e_operator_call {
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool BGSBGSRefAliasBindings_lambda_3763db3e_operator_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace ns_BGSBGSRefAliasBindings_lambda_3763db3e_operator_call

// @f4 0x1413b1930
namespace ns_BGSBGSRefAliasBindings_lambda_c7d8e5cc_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSBGSRefAliasBindings_lambda_c7d8e5cc_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_BGSBGSRefAliasBindings_lambda_c7d8e5cc_operator_call

// @f4 0x1413b1960
namespace ns_BGSBGSRefAliasBindings_lambda_c7d8e5cc_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSBGSRefAliasBindings_lambda_c7d8e5cc_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_BGSBGSRefAliasBindings_lambda_c7d8e5cc_helper_func_cdecl

// @f4 0x1413b1990
namespace ns_GameScript_mem_ReferenceAlias_ApplyToRef {
// src: PC_PDB_2019 0x1413b1990 (declaration types; members are read and written at byte offsets)

extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern uint8_t str_Cannot_apply_alias_data_to_non_aliased_r[];
extern uint8_t str_Cannot_apply_alias_to_None_reference[];
uint64_t TESObjectREFR_GetHandle(uint64_t, uint8_t*);
void BGSRefAlias_ApplyToRef(uint8_t*, uint64_t, uint32_t);
void GameScript_LogAliasError(uint8_t*, uint8_t*, uint8_t*, uint32_t, int32_t);
void BSFixedString_ctor(uint8_t*);
void BSFixedString_dtor(uint8_t*);
void BSScript_ICachedErrorMessage_ctor(uint8_t*);
void BSScript_ICachedErrorMessage_dtor(uint8_t*);

void GameScript_mem_ReferenceAlias_ApplyToRef(uint64_t a0, uint32_t a1, uint8_t* a2, uint64_t a3)
{
    uint64_t l28[2];
    uint64_t l18[2];
    uint64_t h20[1];
    uint64_t r0;
    if ((a3 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(*(uint32_t*)(a2 + 0x1c) >> (uint8_t)0x16) & (uint8_t)0x1) != (uint8_t)0x0)) {
            r0 = TESObjectREFR_GetHandle(a3, ((uint8_t*)h20));
            BGSRefAlias_ApplyToRef(a2, r0, 0);
            return;
        } else {
            GameScript_LogAliasError(a2, str_Cannot_apply_alias_data_to_non_aliased_r, (uint8_t*)a0, a1, 2);
            return;
        }
    } else {
        BSScript_ICachedErrorMessage_ctor(((uint8_t*)l28));
        *(uint64_t*)((uint8_t*)l28) = (uint64_t)BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)str_Cannot_apply_alias_to_None_reference;
        BSFixedString_ctor(((uint8_t*)l18));
        ((void (*)(uint64_t, uint8_t*, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0) + 0x1e0))(a0, ((uint8_t*)l28), a1, 2);
        BSFixedString_dtor(((uint8_t*)l18));
        BSScript_ICachedErrorMessage_dtor(((uint8_t*)l28));
        return;
    }
}
}   // namespace ns_GameScript_mem_ReferenceAlias_ApplyToRef

// @f4 0x1413b1a80
namespace ns_GameScript_mem_ReferenceAlias_Clear {
namespace BSScript { class IVirtualMachine; }

namespace ErrorLogger { enum Severity : int { kError = 2 }; }

struct BGSRefAlias;

struct TESQuest {
    void ClearRefAlias(const BGSRefAlias* alias);
};

// Stand-in layout for the parts of BGSRefAlias this binding reads.
struct BGSRefAlias {
    char pad0[0x10];
    TESQuest* quest;      // +0x10
    char pad18[0x4];
    volatile unsigned int flags;   // +0x1c
};

extern const char str_Cannot_clear_a_non_optional_alias[];

void GameScript_LogAliasError(const BGSRefAlias* alias, const char* message,
                   BSScript::IVirtualMachine* vm, unsigned int stackID,
                   ErrorLogger::Severity severity);

void GameScript_mem_ReferenceAlias_Clear(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSRefAlias* apSelf)
{
    TESQuest* pQuest = apSelf->quest;
    if (!pQuest)
        return;

    unsigned int bits = apSelf->flags >> 1;
    if (bits & 1)
    {
        pQuest->ClearRefAlias(apSelf);
    }
    else
    {
        GameScript_LogAliasError(apSelf, str_Cannot_clear_a_non_optional_alias, apVM, auiStackID, ErrorLogger::kError);
    }
}
}   // namespace ns_GameScript_mem_ReferenceAlias_Clear

// @f4 0x1413b1ad0
namespace ns_GameScript_mem_ReferenceAlias_GetReference {
struct HandleRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;
};

struct Refr
{
    char pad00[0x20];
    HandleRefObject handleRefObject;
};

struct SmartPtr
{
    Refr* ptr;
};

struct Context
{
    char pad00[0x10];
    void* scene;
    uint32_t index;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& out);
const uint32_t* TESQuest_GetAliasedRef(void* scene, uint32_t* out, int32_t index) throw();

Refr* GameScript_mem_ReferenceAlias_GetReference(void* a, void* b, Context* context)
{
    Refr* result = 0;
    if (context->scene)
    {
        uint32_t tmp;
        SmartPtr sp;
        const uint32_t* handle = TESQuest_GetAliasedRef(context->scene, &tmp, context->index);
        sp.ptr = 0;
        ResolveHandle(handle, sp);
        Refr* refr = sp.ptr;
        if (refr)
        {
            HandleRefObject* o = &refr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
            result = refr;
        }
    }
    return result;
}
}   // namespace ns_GameScript_mem_ReferenceAlias_GetReference

// @f4 0x1413b1b60
namespace ns_GameScript_mem_ReferenceAlias_ForceRefTo {
uint64_t GameScript_LogAliasError(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t TESQuest_ForceRefIntoAlias(uint64_t, uint32_t, uint64_t);

extern unsigned char str_Cannot_force_the_alias_s_reference_to_a[];
extern unsigned char str_Cannot_force_into_an_alias_on_a_non_enab[];

uint64_t GameScript_mem_ReferenceAlias_ForceRefTo(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg4 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
        if (!(value1 == 0)) {
            const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0xf4);
            if (!((value2 & 1) == 0)) {
                const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg3 + 0x18);
                return TESQuest_ForceRefIntoAlias(value1, value3, arg4);
            }
            const uint64_t callResult1 = GameScript_LogAliasError(arg3, reinterpret_cast<uintptr_t>(str_Cannot_force_into_an_alias_on_a_non_enab), arg1, static_cast<uint32_t>(arg2), 2);
            return callResult1;
        }
        return arg3;
    }
    const uint64_t callResult1 = GameScript_LogAliasError(arg3, reinterpret_cast<uintptr_t>(str_Cannot_force_the_alias_s_reference_to_a), arg1, static_cast<uint32_t>(arg2), 2);
    return callResult1;
}
}   // namespace ns_GameScript_mem_ReferenceAlias_ForceRefTo

// @f4 0x1413b1d50
namespace ns_GameScript_BindBGSRefAliasTypeToScript {
// src: STRING "ReferenceAlias" (the script object type name it passes); reasoned name. It forwards the type id 0xA1 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSRefAliasTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0xA1, "ReferenceAlias");
}
}   // namespace ns_GameScript_BindBGSRefAliasTypeToScript

// @f4 0x1413b1d70
namespace ns_GameScript_BindBGSRefAliasToScript {
class BGSRefAlias;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch BSScript_NativeFunction0_BGSRefAlias_void_vftable;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunctionBase *, const char *, const char *,
                          bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
  void (*precedingMethods[27])();
  void (*bindNativeMethod)(PapyrusVM *, NativeFunctionBase *);
  void (*nextMethod)();
  void (*setCallableFromTasklets)(PapyrusVM *, const char *, const char *,
                                  bool);
};
struct PapyrusVM {
  const VMDispatch *methods;
};

struct ParameterType {
  union TypeData {
    uintptr_t value;
    unsigned rawType;
  } data;

  ParameterType &operator=(const ParameterType &other) {
    data = other.data;
    return *this;
  }
  ParameterType() {}
  ParameterType(unsigned type) {
    data.value = 0;
    data.rawType = type;
  }
};
struct NativeParameter {
  const char *name;
  ParameterType type;
};

struct ParameterList {
  NativeParameter *entries;
  unsigned short parameterCount;
  unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int etMemContextS;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, size_t, bool) throw();

class TESObjectREFR;
typedef void (*RefCommand)(PapyrusVM *, unsigned, BGSRefAlias *,
                           TESObjectREFR *);
typedef TESObjectREFR *(*GetRef)(PapyrusVM *, unsigned, BGSRefAlias *);
extern void GameScript_mem_ReferenceAlias_ApplyToRef(PapyrusVM *, unsigned, BGSRefAlias *, TESObjectREFR *);
extern void GameScript_mem_ReferenceAlias_ForceRefTo(PapyrusVM *, unsigned, BGSRefAlias *, TESObjectREFR *);
extern void GameScript_mem_ReferenceAlias_RemoveFromRef(PapyrusVM *, unsigned, BGSRefAlias *, TESObjectREFR *);
extern void GameScript_mem_ReferenceAlias_Clear(PapyrusVM *, unsigned, BGSRefAlias *);
extern TESObjectREFR *GameScript_mem_ReferenceAlias_GetReference(PapyrusVM *, unsigned, BGSRefAlias *);
extern NativeFunctionBase *BSScript_NativeFunction1_BGSRefAlias_void_TESObjectREFR_ctor(void *, const char *, const char *, RefCommand, PapyrusVM **) throw();
extern NativeFunctionBase *BSScript_NativeFunction0_BGSRefAlias_TESObjectREFR_ctor(void *, const char *, const char *, GetRef, PapyrusVM **) throw();

template <class T> struct ScriptType;
template <> struct ScriptType<void> {
  enum { id = 0 };
};

enum MemoryCategory { ScriptTypes = 18, NativeRegistration = 23 };

class MemoryContext {
  int previous;

public:
  MemoryContext(int category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};

struct NativeFunctionBase {
  const NativeDispatch *dispatch;
  unsigned references;
  const char *functionName;
  const char *objectName;
  const char *stateName;
  ParameterType result;
  ParameterList parameters;
  bool isStatic;
  unsigned char executionFlags[2];
  unsigned userFlags;
  const char *documentation;
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
  }
  static void operator delete(void *);
  NativeFunctionBase(const char *name, const char *object, bool isStatic,
                     unsigned arity) throw() {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, name, object, isStatic, arity);
  }
};
namespace BSScript {
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
  typedef Result (*Callback)(PapyrusVM *, unsigned, Base *);
  Callback callback;

public:
  NativeFunction0(const char *name, const char *object, Callback cb,
                  const NativeDispatch &table) throw()
      : NativeFunctionBase(name, object, false, 0) {
    dispatch = &table;
    callback = cb;
    MemoryContext context(ScriptTypes);
    result = ParameterType(ScriptType<Result>::id);
    context.restore();
  }
};
} // namespace BSScript

void GameScript_BindBGSRefAliasToScript(PapyrusVM **machine) {
  using namespace BSScript;
  const char *object = "ReferenceAlias";
  MemoryContext registration(NativeRegistration);
  {
    void *memory = NativeFunctionBase::operator new(sizeof(NativeFunction0<BGSRefAlias, void>));
    NativeFunctionBase *function = memory
        ? BSScript_NativeFunction1_BGSRefAlias_void_TESObjectREFR_ctor(memory, "ApplyToRef", object, GameScript_mem_ReferenceAlias_ApplyToRef, machine)
        : 0;
    (*machine)->methods->bindNativeMethod(*machine, function);
  }
  (*machine)->methods->bindNativeMethod(*machine,
      new NativeFunction0<BGSRefAlias, void>("Clear", object, GameScript_mem_ReferenceAlias_Clear, BSScript_NativeFunction0_BGSRefAlias_void_vftable));
  (*machine)->methods->setCallableFromTasklets(*machine, object, "Clear", true);
  {
    void *memory = NativeFunctionBase::operator new(sizeof(NativeFunction0<BGSRefAlias, void>));
    NativeFunctionBase *function = memory
        ? BSScript_NativeFunction0_BGSRefAlias_TESObjectREFR_ctor(memory, "GetReference", object, GameScript_mem_ReferenceAlias_GetReference, machine)
        : 0;
    (*machine)->methods->bindNativeMethod(*machine, function);
  }
  (*machine)->methods->setCallableFromTasklets(*machine, object, "GetReference", true);
  {
    void *memory = NativeFunctionBase::operator new(sizeof(NativeFunction0<BGSRefAlias, void>));
    NativeFunctionBase *function = memory
        ? BSScript_NativeFunction1_BGSRefAlias_void_TESObjectREFR_ctor(memory, "ForceRefTo", object, GameScript_mem_ReferenceAlias_ForceRefTo, machine)
        : 0;
    (*machine)->methods->bindNativeMethod(*machine, function);
  }
  (*machine)->methods->setCallableFromTasklets(*machine, object, "ForceRefTo", true);
  {
    void *memory = NativeFunctionBase::operator new(sizeof(NativeFunction0<BGSRefAlias, void>));
    NativeFunctionBase *function = memory
        ? BSScript_NativeFunction1_BGSRefAlias_void_TESObjectREFR_ctor(memory, "RemoveFromRef", object, GameScript_mem_ReferenceAlias_RemoveFromRef, machine)
        : 0;
    (*machine)->methods->bindNativeMethod(*machine, function);
  }
  registration.restore();
}
}   // namespace ns_GameScript_BindBGSRefAliasToScript

// @f4 0x1413b2080
namespace ns_BGSBGSRefAliasBindings_lambda_9278c370_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSRefAliasBindings_lambda_9278c370_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSBGSRefAliasBindings_lambda_9278c370_operator_call

// @f4 0x1413b2100
namespace ns_BGSBGSRefAliasBindings_lambda_3c4e3d61_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSRefAliasBindings_lambda_3c4e3d61_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSBGSRefAliasBindings_lambda_3c4e3d61_operator_call

// @f4 0x1413b2190
namespace ns_BGSBGSRefAliasBindings_lambda_2a51b73b_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSRefAliasBindings_lambda_2a51b73b_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSBGSRefAliasBindings_lambda_2a51b73b_operator_call

// @f4 0x1413b21e0
namespace ns_BGSBGSRefAliasBindings_lambda_2a51b73b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSRefAliasBindings_lambda_2a51b73b_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSBGSRefAliasBindings_lambda_2a51b73b_helper_func_cdecl

// @f4 0x1413b2260
namespace ns_BGSBGSRefAliasBindings_lambda_233f3182_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSBGSRefAliasBindings_lambda_233f3182_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSBGSRefAliasBindings_lambda_233f3182_operator_call

// @f4 0x1413b2280
namespace ns_BGSBGSRefAliasBindings_lambda_233f3182_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSBGSRefAliasBindings_lambda_233f3182_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_BGSBGSRefAliasBindings_lambda_233f3182_helper_func_cdecl

// @f4 0x1413b22b0
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSBGSRefAliasBindings {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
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
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSBGSRefAliasBindings(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSBGSRefAliasBindings(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x40, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject_TESObjectREFR_BGSBGSRefAliasBindings(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSBGSRefAliasBindings

// @f4 0x1413b24e0
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSBGSRefAliasBindings {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSBGSRefAliasBindings(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSBGSRefAliasBindings

// @f4 0x1413b2690
namespace ns_BSScript_NativeFunction0_BGSRefAlias_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_BGSRefAlias_void_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_BGSRefAlias_void_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction0_BGSRefAlias_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_BGSRefAlias_void_ctor

// @f4 0x1413b2840
namespace ns_BSScript_NativeFunction0_BGSRefAlias_TESObjectREFR_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSRefAlias_TESObjectREFR_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_BGSRefAlias_TESObjectREFR_scalar_deleting_dtor

// @f4 0x1413b28a0
namespace ns_BSScript_NativeFunction0_BGSRefAlias_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSRefAlias_void_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_BGSRefAlias_void_scalar_deleting_dtor

// @f4 0x1413b2900
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSRefAlias {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSRefAlias(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSRefAlias

// @f4 0x1413b2a00
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSRefAlias_0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_BGSRefAlias_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_BGSRefAlias_ExtractFromVariable(stack, vm);
    if (argument)
        function(vm, stackID, argument);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSRefAlias_0

// @f4 0x1413b2ae0
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSRefAlias {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_BGSRefAlias_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, void* object, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_BGSRefAlias_ExtractFromVariable(stack, vm);
    if (argument)
        function(vm, stackID, argument, object);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSRefAlias

// @f4 0x1413b2bc0
namespace ns_BSScript_TypeTraits_BGSRefAlias_ExtractFromVariable {
struct ScriptObjectRef {
    void* obj;
};

struct HandlePolicy {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* BSScript_TypeTraits_BGSRefAlias_ExtractFromVariable(const void* var) {
    void* result = 0;
    bool valid = IsObjectType(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0xa1u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0xa1u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSRefAlias_ExtractFromVariable

// @f4 0x1413b2c80
namespace ns_BSScript_NativeFunction0_BGSRefAlias_TESObjectREFR_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSRefAlias_TESObjectREFR_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSRefAlias_TESObjectREFR_HasStub

// @f4 0x1413b2c90
namespace ns_BSScript_NativeFunction0_BGSRefAlias_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSRefAlias_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSRefAlias_void_HasStub

// @f4 0x1413b2ca0
namespace ns_BSScript_NativeFunction1_BGSRefAlias_void_TESObjectREFR_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSRefAlias_void_TESObjectREFR_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSRefAlias_void_TESObjectREFR_HasStub

// @f4 0x1413b2cb0
namespace ns_BSScript_SelfTraits_BGSRefAlias_IsValid {
class NiObject {
public:
    bool BSScript_SelfTraits_BGSRefAlias_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSRefAlias_IsValid()
{
    return vtable != 0;
}
}   // namespace ns_BSScript_SelfTraits_BGSRefAlias_IsValid

// @f4 0x1413b2cc0
namespace ns_BSScript_NativeFunction0_BGSRefAlias_TESObjectREFR_MarshallAndDispatch {
struct BlockPool;
struct Result;

struct PoolRef
{
    BlockPool* pool;
};

typedef void* (*CreateCallback)(void* source, uint32_t kind, void* data);

bool BSScript_Stack_GetPageForFrame(BlockPool* pool, const void* address);
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSRefAlias_TESObjectREFR(void* context, CreateCallback create, void* source, uint32_t kind, Result* result);

struct Factory
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    CreateCallback create;

    bool BSScript_NativeFunction0_BGSRefAlias_TESObjectREFR_MarshallAndDispatch(void* context, void* source, uint32_t kind, Result* result, PoolRef* ref);
};

// Checks the reference against its pool, then builds the result through this object's create callback.
bool Factory::BSScript_NativeFunction0_BGSRefAlias_TESObjectREFR_MarshallAndDispatch(void* context, void* source, uint32_t kind, Result* result, PoolRef* ref)
{
    BSScript_Stack_GetPageForFrame(ref->pool, ref);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSRefAlias_TESObjectREFR(context, create, source, kind, result);
}
}   // namespace ns_BSScript_NativeFunction0_BGSRefAlias_TESObjectREFR_MarshallAndDispatch

// @f4 0x1413b2d20
namespace ns_BSScript_NativeFunction0_BGSRefAlias_void_MarshallAndDispatch {
class BGSRefAlias;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSRefAlias_0(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSRefAlias, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSRefAlias_0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BGSRefAlias, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSRefAlias_void_MarshallAndDispatch

// @f4 0x1413b2d80
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSRefAlias {
class BGSRefAlias;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSRefAlias(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSRefAlias, void, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSRefAlias(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BGSRefAlias, void, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSRefAlias

// @f4 0x1413b2e20
namespace ns_BSScript_TypeTraits_BGSRefAlias_TypeMatches {
extern "C" int BSScript_TypeInfo_GetRawType(void* aSelf);
extern "C" void** BSScript_Variable_AsObjectReference(void* aSelf);
extern "C" void* BSScript_Object_GetHandle(void* aTarget);
extern "C" void* BSScript_Object_pHandlePolicy;

bool BSScript_TypeTraits_BGSRefAlias_TypeMatches(void* self)
{
    bool ready = BSScript_TypeInfo_GetRawType(self) == 1;
    void* target = ready ? *BSScript_Variable_AsObjectReference(self) : NULL;
    if (ready && target)
    {
        void** vtable = *(void***)BSScript_Object_pHandlePolicy;
        void* argument = BSScript_Object_GetHandle(target);
        if (((bool (*)(void*, int, void*))vtable[1])(BSScript_Object_pHandlePolicy, 0xA1, argument))
            return true;
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSRefAlias_TypeMatches

// @f4 0x142ad7a10
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSBGSRefAliasBindings {
extern unsigned char EmptyIdentifierSC_BGSBGSRefAliasBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSBGSRefAliasBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSBGSRefAliasBindings, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSBGSRefAliasBindings

// @f4 0x142ad7a20
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSRefAliasBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSRefAliasBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSRefAliasBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSRefAliasBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSRefAliasBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSRefAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSRefAliasBindings

// @f4 0x142ad7a50
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSRefAliasBindings {
// Dynamic initializer: builds a global fixed string from "" and schedules its release at exit.
// src: reasoned name unknown; kept as the placeholder.

extern uint8_t sEmptyStateNameC_BGSBGSRefAliasBindings[];

void BSFixedString_ctor_char(void* string, const char* text);   // fixed-string constructor
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSRefAliasBindings();                                 // its exit-time destructor
int atexit_atonexit(void (*function)());                // atexit

int init_BSScript_Constants_sEmptyStateNameC_BGSBGSRefAliasBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSRefAliasBindings, "");
    return atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSRefAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSRefAliasBindings

// @f4 0x142ad7a80
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSRefAliasBindings {
struct FixedString {
    const char* text;
};

extern FixedString sSelfVarNameC_BGSBGSRefAliasBindings;
extern void BSFixedString_ctor_char(FixedString* destination, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSRefAliasBindings();
extern void atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSRefAliasBindings() {
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSRefAliasBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSRefAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSRefAliasBindings

// @f4 0x142ad7ab0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSRefAliasBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSRefAliasBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSRefAliasBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSRefAliasBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSRefAliasBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSRefAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSRefAliasBindings

// @f4 0x142ad7ae0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSRefAliasBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSRefAliasBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSRefAliasBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSRefAliasBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSRefAliasBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSRefAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSRefAliasBindings

// @f4 0x142ad7b10
namespace ns_init_ScriptShared_sUserFlagConditional_BGSBGSRefAliasBindings {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSBGSRefAliasBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSBGSRefAliasBindings();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSBGSRefAliasBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSBGSRefAliasBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSBGSRefAliasBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSBGSRefAliasBindings

// @f4 0x142bf8dc0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSBGSRefAliasBindings {
struct HandleRecord {
    virtual void onUnused() = 0;
    virtual void onBatchBoundary() = 0;
    volatile long useCount;
};

struct RecordSlot {
    HandleRecord* record;
    uint64_t reserved;
};

// src: global handle table at 0x1438cd038 (2^21 slots of 16 bytes).
extern "C" RecordSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];

// src: reasoned name - sweeps the global handle table, dropping one use per live record and notifying on 1024-use boundaries.
void ReleaseAllHandleRecords()
{
    int i = 0x1fffff;
    RecordSlot* slot = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[i + 1];
    for (; i >= 0; --i) {
        --slot;
        HandleRecord* record = slot->record;
        if (record) {
            long remaining = _InterlockedDecrement(&record->useCount);
            if ((remaining & 0x3ff) == 0)
                record->onBatchBoundary();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSBGSRefAliasBindings

// @f4 0x142bf8e40
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSRefAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSRefAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSRefAliasBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSRefAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSRefAliasBindings

// @f4 0x142bf8e50
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSRefAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSRefAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSRefAliasBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSRefAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSRefAliasBindings

// @f4 0x142bf8e60
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSRefAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSRefAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSRefAliasBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSRefAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSRefAliasBindings

// @f4 0x142bf8e70
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSRefAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSRefAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSRefAliasBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSRefAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSRefAliasBindings

// @f4 0x142bf8e80
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSRefAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSRefAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSRefAliasBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSRefAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSRefAliasBindings

// @f4 0x142bf8e90
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSBGSRefAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSBGSRefAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSBGSRefAliasBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSBGSRefAliasBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSBGSRefAliasBindings
