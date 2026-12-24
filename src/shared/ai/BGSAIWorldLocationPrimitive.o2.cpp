// Functions of shared/ai/BGSAIWorldLocationPrimitive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"

// @f4 0x140009230
namespace ns_BGSAIWorldLocationPrimitive_GetAsRef {
// BGSAIWorldLocationPrimitive_GetAsRef: returns the 32-bit handle at +0x08 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint32_t handle;  // 08

    Handle BGSAIWorldLocationPrimitive_GetAsRef();
};

Handle Object::BGSAIWorldLocationPrimitive_GetAsRef()
{
    return Handle(handle);
}
}   // namespace ns_BGSAIWorldLocationPrimitive_GetAsRef

// @f4 0x140009240
namespace ns_BGSAIWorldLocationPrimitive_GetPathingOrientAtEndTolerance {
extern float fDefaultAngleTolerance_uValue_str, DEG_TO_RAD_BGSAIWorldLocationPrimitive;

// Angle tolerance in radians, from a base value the base class stores in degrees.
float BGSAIWorldLocationPrimitive_GetPathingOrientAtEndTolerance()
{
    return (DEG_TO_RAD_BGSAIWorldLocationPrimitive * fDefaultAngleTolerance_uValue_str);
}
}   // namespace ns_BGSAIWorldLocationPrimitive_GetPathingOrientAtEndTolerance

// @f4 0x140009260
namespace ns_BGSAIWorldLocationPrimitive_GetWorldLocation {
extern float NiPoint3_INFINITY_POINT3;
extern float NiPoint3_INFINITY_POINT3_y;
extern float NiPoint3_INFINITY_POINT3_z;

struct Counter {
    virtual void Func0() throw();
    virtual void Func1() throw();
    long count;
};

struct Obj {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    Counter counter;
};

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Result {
    Vec3 v;
    uint8_t padc[0x4];
    void* q;
};

struct Ptr {
    Obj* ptr;
    Ptr(Obj* p) throw() : ptr(p) {}
    ~Ptr() throw() {
        if (ptr) {
            Counter* c = &ptr->counter;
            if ((_InterlockedDecrement(&c->count) & 0x3ff) == 0) {
                c->Func1();
            }
        }
    }
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* self, Obj** out) throw();
Result* TESObjectREFR_GetWorldLocation(Obj* obj, Result* tmp) throw();

class Target {
public:
    bool BGSAIWorldLocationPrimitive_GetWorldLocation(Result& out);
};

bool Target::BGSAIWorldLocationPrimitive_GetWorldLocation(Result& out)
{
    Obj* raw = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2((uint8_t*)this + 8, &raw);
    Ptr h(raw);
    Result tmp;
    Result tmp2;
    Result* src;
    if (h.ptr) {
        src = TESObjectREFR_GetWorldLocation(h.ptr, &tmp2);
    } else {
        tmp.v.x = NiPoint3_INFINITY_POINT3;
        tmp.v.y = NiPoint3_INFINITY_POINT3_y;
        tmp.v.z = NiPoint3_INFINITY_POINT3_z;
        tmp.q = nullptr;
        src = &tmp;
    }
    out.v = src->v;
    out.q = src->q;
    return h.ptr != nullptr;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_GetWorldLocation

// @f4 0x140009330
namespace ns_BGSAIWorldLocationPrimitive_IsValid {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    volatile uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t HandleIndex() const { return refCount >> 11; }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
    uint32_t Index() const { return value & ((1u << IndexBits) - 1); }
    bool SameAge(const BSUntypedPointerHandle& other) const
    {
        return ((value ^ other.value) & (((1u << AgeBits) - 1) << IndexBits)) == 0;
    }
};

typedef BSUntypedPointerHandle<21, 5> UntypedHandle;
template <class T, class Handle = UntypedHandle> class BSPointerHandle : public Handle {};

struct HandleEntry {
    enum { kInUse = 1u << 26 };
    UntypedHandle handle;
    BSHandleRefObject* object;
};

extern "C" HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool IsValid(const BSPointerHandle<T>& handle)
    {
        const uint32_t index = handle.Index();
        const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        bool valid = false;
        if ((entry.handle.value & HandleEntry::kInUse) && entry.handle.SameAge(handle))
            valid = entry.object->HandleIndex() == index;
        return valid;
    }
};

class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class NiPoint3;
class BGSWorldLocation;

// Interface prefix through IsValid. The unnamed accessors are identified by
// their implementations in the two reference-backed location classes.
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual bool IsRefInSameCellOrWorld(TESObjectREFR* ref) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR* ref) const;
    virtual bool IsRefAt(TESObjectREFR* ref) const;
    virtual float GetHeading() const;
    virtual const NiPoint3& GetPosition() const;
    virtual TESObjectCELL* GetCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual float GetRadius() const;
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual bool UsesMinimumRadius() const;
    virtual float GetAngleTolerance() const;
    virtual bool GetWorldLocation(BGSWorldLocation& location) const;
    virtual bool IsRadiusLocation() const;
    virtual BSPointerHandle<TESObjectREFR> GetRefHandle() const;
    virtual bool IsValid() const;
};

class BGSAIWorldLocation : public IAIWorldLocation {};
template <class T, class Base> class BGSTypedItem : public Base {};

class BGSPrimitive;

class BGSAIWorldLocationPrimitive : public BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation> {
public:
    virtual bool IsValid() const;
private:
    BSPointerHandle<TESObjectREFR> refHandle;
    BGSPrimitive* primitive;
};

// src: PC_PDB_2019 0x140009330
bool BGSAIWorldLocationPrimitive::IsValid() const
{
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(refHandle) &&
        (GetWorldSpace() || GetCell()) && primitive;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_IsValid

// @f4 0x1400093c0
namespace ns_BGSAIWorldLocationPrimitive_IsSpherical {
// Always false (a trivial override).
bool BGSAIWorldLocationPrimitive_IsSpherical()
{
    return false;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_IsSpherical

// @f4 0x1400093d0
namespace ns_BGSAIWorldLocationPrimitive_GetPreferSoftPathing {
// Always reports true; BGSAIWorldLocationPrimitive virtual slot 14.
bool BGSAIWorldLocationPrimitive_GetPreferSoftPathing()
{
	return true;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_GetPreferSoftPathing

// @f4 0x140009510
namespace ns_BGSAIWorldLocationPrimitive_LoadGame {
extern "C" {
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* context, void* member);
void BGSLoadGameBuffer_LoadDataEndian(void* context, void* member, uint32_t first, uint32_t second);
}

void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5_wrapper(uint8_t* self, void* context)
{
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(context, self + 0x08);
    BGSLoadGameBuffer_LoadDataEndian(context, self + 0x70, 1, 1);
}
}   // namespace ns_BGSAIWorldLocationPrimitive_LoadGame

// @f4 0x140009560
namespace ns_BGSAIWorldLocationPrimitive_InitLoadGame {
extern "C" void BGSAIWorldLocationPrimitive_Setup(void* self);

// src: PC_PDB_2019 0x140009560
void BGSAIWorldLocationPrimitive_InitLoadGame(void* self, void* aBuffer)
{
    BGSAIWorldLocationPrimitive_Setup(self);
}
}   // namespace ns_BGSAIWorldLocationPrimitive_InitLoadGame

// @f4 0x140009570
namespace ns_BGSAIWorldLocationPrimitive_Allocate {
struct ObjectRefHandle
{
	uint32_t handle;  // 00
};

class TESObjectREFR
{
public:
	ObjectRefHandle* GetHandle(ObjectRefHandle* a_out) throw();  // the reference's handle
};

struct HandleTask
{
	void BGSAIWorldLocationPrimitive_Setup() throw();  // queue

	uint64_t        unk00;   // 00
	ObjectRefHandle target;  // 08
};

class ITaskFactory
{
public:
	virtual void Unk00();
	virtual HandleTask* Create();  // 08
};

extern ITaskFactory* BGSAIWorldLocationPrimitive_LocFactory;

// src: reasoned - creates a task aimed at the reference and queues it.
struct TaskRequest
{
	HandleTask* BGSAIWorldLocationPrimitive_Allocate();

	TESObjectREFR* ref;  // 00
};

HandleTask* TaskRequest::BGSAIWorldLocationPrimitive_Allocate()
{
	HandleTask* task = BGSAIWorldLocationPrimitive_LocFactory->Create();
	ObjectRefHandle handle;
	task->target = *ref->GetHandle(&handle);
	task->BGSAIWorldLocationPrimitive_Setup();
	return task;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_Allocate

// @f4 0x140009c40
namespace ns_lambda_d221eec0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d221eec0_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_d221eec0_operator_call

// @f4 0x140009cc0
namespace ns_lambda_79b9f86e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_79b9f86e_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_79b9f86e_operator_call

// @f4 0x140009d90
namespace ns_lambda_903e78be_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_903e78be_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_903e78be_operator_call

// @f4 0x140009de0
namespace ns_lambda_903e78be_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_903e78be_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_903e78be_helper_func_cdecl

// @f4 0x140009e60
namespace ns_lambda_4634837b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_4634837b_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_4634837b_operator_call

// @f4 0x140009e80
namespace ns_lambda_4634837b_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_4634837b_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_4634837b_helper_func_cdecl

// @f4 0x140009eb0
namespace ns_BGSLoadGameBuffer_LoadFormID_TESObjectREFR {
// RTTI type descriptors present in the executable; stand-in class shapes only
// need to be polymorphic for the dynamic_cast.  src: RTTI (type descriptors)
class TESForm {
public:
    virtual void v00();
};

// Stand-in owner of BGSLoadGameBuffer_LoadFormID_TESObjectREFR.  src: reasoned (staging file, no RTTI for it yet)
class ResolveHelper {
public:
    bool BGSLoadGameBuffer_LoadFormID_TESObjectREFR(TESObjectREFR** out);
};

// Placeholder callees (Q9 debt): bound by address, signatures inferred from this call site.
extern bool     BGSLoadGameBuffer_LoadFormID(ResolveHelper* helper, uint32_t* outHandle);
extern TESForm* TESForm_GetFormByNumericID(uint32_t handle);

bool ResolveHelper::BGSLoadGameBuffer_LoadFormID_TESObjectREFR(TESObjectREFR** out)
{
    uint32_t handle = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(this, &handle);
    TESForm* form = TESForm_GetFormByNumericID(handle);
    *out = dynamic_cast<TESObjectREFR*>(form);
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESObjectREFR

// @f4 0x140009f10
namespace ns_BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5 {
struct TESForm;

// The reference the cast produces; only the flag word at +0x28 is looked at.
struct TESObjectREFR_140009f10
{
    char unk00[0x28];
    unsigned int flags28;
};

// The game's own type descriptors: TESForm (the source type) and the target type.
extern "C" const unsigned char TESForm_RTTI_Type_Descriptor[];
extern "C" const unsigned char TESObjectREFR_RTTI_Type_Descriptor[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
// Value written when the object carries none of the flags below.
extern "C" int BSUntypedPointerHandle_21_5_hNull;
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* a_object, int* a_id);
extern "C" TESForm* TESForm_GetFormByNumericID(int a_id);
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(int* a_out, void* a_ref);

// Writes the value that goes with this object into a_out; a_id comes back from the object.
bool BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* a_object, int* a_out)
{
    int* dst = a_out;
    int id = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(a_object, &id);
    TESObjectREFR_140009f10* ref = (TESObjectREFR_140009f10*)RTDynamicCast(
        TESForm_GetFormByNumericID(id), 0, (const void*)TESForm_RTTI_Type_Descriptor, (const void*)TESObjectREFR_RTTI_Type_Descriptor, 0);
    if (ref && (ref->flags28 & 0x3ff) == 0) {
        *dst = BSUntypedPointerHandle_21_5_hNull;
        return ok;
    }
    int value;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&value, ref);
    *dst = value;
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5

// @f4 0x140009fb0
namespace ns_BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5 {
class HandleManager;

class TESForm {
public:
	virtual ~TESForm();
};

// Intrusive handle-ref base at +0x20 in TESObjectREFR.  src: PC_PDB_2019 0x140009fb0
class BSHandleRefObject {
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();

	uint32_t m_uiRefCount;
};

class TESObjectREFR : public TESForm {
public:
	char _pad[0x18];
	BSHandleRefObject handleRef;
};

template <class T>
class NiPointer {
public:
	T* m_pObject;
};

template <uint32_t FREE, uint32_t AGE>
class BSUntypedPointerHandle {
public:
	// Non-trivial copy forces MSVC x64 to pass this UDT by invisible reference.
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_bits(other.m_bits) {}

	uint32_t m_bits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
	// noalias: Library L0335 — game treats the out-pointer as not escaping.
	__declspec(noalias) static bool GetSmartPointer(
		BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
		NiPointer<T>& aspPointer);
};

// src: PC_PDB_2019 0x140009fb0
class BGSSaveGameBuffer {
public:
	virtual ~BGSSaveGameBuffer();

	void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

	template <class T, class Handle>
	void SaveFormID(BSPointerHandle<T, Handle> ahHandle, unsigned int aiUnusuedMetaDataArg);

	char Buffer[8];
	unsigned int iBufferSize;
	unsigned int iBufferPosition;
};

// Resolves the handle to a smart pointer, writes its form id, then releases.
// src: PC_PDB_2019 0x140009fb0
template <>
void BGSSaveGameBuffer::SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahHandle,
	unsigned int aiUnusuedMetaDataArg)
{
	NiPointer<TESObjectREFR> spForm;
	spForm.m_pObject = 0;
	BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spForm);
	TESObjectREFR* pObject = spForm.m_pObject;
	SaveFormID(pObject, aiUnusuedMetaDataArg);
	if (pObject) {
		BSHandleRefObject* pRef = &pObject->handleRef;
		uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pRef->m_uiRefCount));
		if ((uiNewRefCount & 0x3FF) == 0) {
			pRef->DeleteThis();
		}
	}
}
}   // namespace ns_BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5

// @f4 0x14299fed0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationPrimitive {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationPrimitive();
void atexit_atonexit(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationPrimitive()
{
    int count = 0x1fffff;
    Entry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationPrimitive);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationPrimitive

// @f4 0x14299ff00
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAIWorldLocationPrimitive {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void BSReadWriteLock_ctor(void* object);

// Forwards the address of a global object to BSReadWriteLock_ctor in tail position.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAIWorldLocationPrimitive() {
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAIWorldLocationPrimitive

// @f4 0x14299ff10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive

// @f4 0x14299ff20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_2();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_2()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_2

// @f4 0x14299ff30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_3();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_3()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_3

// @f4 0x14299ff40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_4();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_4()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_4

// @f4 0x14299ff50
namespace ns_init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSAIWorldLocationPrimitive {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSAIWorldLocationPrimitive();
extern uint64_t BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSAIWorldLocationPrimitive() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSAIWorldLocationPrimitive);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSAIWorldLocationPrimitive

// @f4 0x14299ff70
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationPrimitive {
extern unsigned char EmptyIdentifierSC_BGSAIWorldLocationPrimitive[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationPrimitive()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSAIWorldLocationPrimitive, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationPrimitive

// @f4 0x142b51680
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationPrimitive {
// Reference-counted object: virtual slots, then a 32-bit count.
struct CountedObject {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    long refCount;
};

// One table entry: an object pointer and an unused 64-bit field.
struct CountedEntry {
    CountedObject* object;
    uint64_t field_8;
};

extern CountedEntry BSTSingletonSDMBase_pinstanceS_3;

// Walks the table backwards from its end, releasing each object reference.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationPrimitive() {
    int index = 0x1fffff;
    CountedEntry* cursor = &BSTSingletonSDMBase_pinstanceS_3;
    for (; index >= 0; --index) {
        --cursor;
        CountedObject* object = cursor->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0) {
                object->VirtualSlot1();
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationPrimitive

// @f4 0x142b516e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive

// @f4 0x142b516f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_2

// @f4 0x142b51700
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_3

// @f4 0x142b51710
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationPrimitive_4

// @f4 0x142b51720
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSAIWorldLocationPrimitive {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSAIWorldLocationPrimitive() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSAIWorldLocationPrimitive
