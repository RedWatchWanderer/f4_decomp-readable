// Functions of game/ai/combat/CombatBehaviorAcquire in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include <new>
#include <float.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include "MemoryManager.h"
#include <type_traits>
#include "TESForm.h"
#include <windows.h>
#include <emmintrin.h>
#include <stddef.h>

// @f4 0x1410cc4e0
namespace ns_CombatBehaviorAcquire_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorAcquire_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_3917b636_operator_call

// @f4 0x1410cc530
namespace ns_CombatBehaviorAcquire_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorAcquire_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_4b841932_operator_call

// @f4 0x1410cc760
namespace ns_CombatAcquireObject_LoadGame {
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* stream, void* object);
void BGSObjectInstance_LoadGame_BSPointerHandle(void* list, void* stream, const uint32_t& count);
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* data, uint32_t size, uint32_t elementSize);

// src: reasoned
struct Record
{
    void CombatAcquireObject_LoadGame(void* stream);

    int32_t  count;      // 0x00
    uint32_t unk04;
    uint8_t  list[0x10]; // 0x08
    float    value;      // 0x18
    float    point[3];   // 0x1C
    float    unk28;      // 0x28
};

// Writes the record to the stream.
void Record::CombatAcquireObject_LoadGame(void* stream)
{
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(stream, this);
    BGSObjectInstance_LoadGame_BSPointerHandle(list, stream, count);
    BGSLoadGameBuffer_LoadDataEndian(stream, &value, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, point, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, &unk28, 4, 4);
}
}   // namespace ns_CombatAcquireObject_LoadGame

// @f4 0x1410ccae0
namespace ns_CombatBehaviorContextAcquireObject_Update {
extern "C" bool CombatBehaviorContextAcquireObject_CheckObject(void* self, void* other);
extern "C" void CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail(void* self);

extern "C" void CombatBehaviorContextAcquireObject_Update(void* self)
{
    if (CombatBehaviorContextAcquireObject_CheckObject(self, self)) {
        if (CombatBehaviorContextAcquireObject_CheckObject(self, reinterpret_cast<uint8_t*>(self) + 0x30)) {
            return;
        }
    }
    CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail(self);
}
}   // namespace ns_CombatBehaviorContextAcquireObject_Update

// @f4 0x1410ccff0
namespace ns_CombatBehaviorContextAcquireObject_SaveGame {
extern "C" void CombatStaticBlackboard_SaveGame_CombatBehaviorContextAcquireObject(void* self);
extern "C" void CombatAcquireObject_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* arg);

extern "C" void CombatBehaviorContextAcquireObject_SaveGame(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextAcquireObject(p);
    CombatAcquireObject_SaveGame(p, arg);
    CombatAcquireObject_SaveGame(p + 0x30, arg);
    void* v = *reinterpret_cast<void**>(p + 0x60);
    CombatObjectT_Save_CombatObject(arg, v);
}
}   // namespace ns_CombatBehaviorContextAcquireObject_SaveGame

// @f4 0x1410cd040
namespace ns_CombatBehaviorContextAcquireObject_LoadGame {
uint64_t CombatStaticBlackboard_LoadGame_CombatBehaviorContextAcquireObject();
uint64_t CombatAcquireObject_LoadGame(uint64_t, uint64_t);
uint64_t CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_58 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t CombatBehaviorContextAcquireObject_LoadGame(uint64_t arg1, uint64_t arg2)
{
    CombatStaticBlackboard_LoadGame_CombatBehaviorContextAcquireObject();
    CombatAcquireObject_LoadGame(arg1, arg2);
    CombatAcquireObject_LoadGame(arg1 + 0x30, arg2);
    const uint64_t callResult471 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(arg2);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    if (value521 == callResult471) {
        return callResult471;
    } else {
        if (!(callResult471 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult471)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x60) = callResult471;
        if (value521 == 0) {
            return callResult471;
        } else {
            const uint32_t atomicValue791 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value521)->value));
            if (atomicValue791 != 0) {
                return callResult471;
            } else {
                const uint64_t value851 = *reinterpret_cast<const uint64_t*>(value521);
                const uint64_t callResult881 = reinterpret_cast<DispatchInterface_58*>(value521)->Invoke();
                return callResult881;
            }
        }
    }
}
}   // namespace ns_CombatBehaviorContextAcquireObject_LoadGame

// @f4 0x1410cda70
namespace ns_CombatBehaviorFindObject_SaveGame {
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class CombatAcquireObject;
class CombatBehaviorFindObject;
class BGSSaveGameBuffer {
    friend class CombatBehaviorFindObject;
public:
    void SaveVariableSizedValue(unsigned int);
protected:
    void ExpandBuffer(unsigned int);
};
class CombatAcquireObject {
public:
    void SaveGame(BGSSaveGameBuffer *) const;
};
class CombatBehaviorFindObject {
public:
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
};

void CombatObjectT_Save_CombatObject(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x1410cda70
void CombatBehaviorFindObject::SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apSaveGameBuffer;
    float v1;
    uint32_t v2;
    uint8_t *this_00;
    uint64_t v3;
    int64_t v4;

    v4 = 0;
    if (self != (uint8_t *)0x0) {
        v2 = *(uint32_t *)(self + 0x10);
    }
    else {
        v2 = 0;
    }
    ((BGSSaveGameBuffer *)((uint8_t *)a1))->SaveVariableSizedValue(v2);
    if (v2 != 0) {
        v3 = (uint64_t)v2;
        do {
            this_00 = (uint8_t *)(*(int64_t *)self + v4);
            ((CombatAcquireObject *)(this_00))->SaveGame((BGSSaveGameBuffer *)((uint8_t *)a1));
            ((CombatAcquireObject *)(this_00 + 0x30))->SaveGame((BGSSaveGameBuffer *)((uint8_t *)a1));
            v1 = *(float *)(this_00 + 0x60);
            v2 = *(int *)(a1 + 0x14) + 4;
            if (v2 > *(uint32_t *)(a1 + 0x10)) {
                ((BGSSaveGameBuffer *)((uint8_t *)a1))->ExpandBuffer(v2);
            }
            v4 = v4 + 0x68;
            *(float *)((uint64_t)*(uint32_t *)(a1 + 0x14) + *(int64_t *)(a1 + 8)) = v1;
            *(uint32_t *)(a1 + 0x14) = v2;
            v3 = v3 - 1;
        } while (v3 != 0);
    }
    CombatObjectT_Save_CombatObject((uint8_t *)a1,*(uint8_t **)(self + 0x18));
    return;
}
}   // namespace ns_CombatBehaviorFindObject_SaveGame

// @f4 0x1410cdb40
namespace ns_CombatBehaviorFindObject_LoadGame {
struct Path{virtual void Delete(unsigned);virtual void Release();long refs;};Path* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(struct Buffer*);
struct Buffer{unsigned BGSLoadGameBuffer_LoadVariableSizedValue();void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(unsigned*);void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);};
struct Vec{float x,y,z;};struct Instance{void* base;void* extra;void BGSObjectInstance_LoadGame_BSPointerHandle(Buffer*,unsigned*);};
struct Item{unsigned handle,unk04;Instance instance;unsigned field18;Vec position;float radius;unsigned unk2c;};struct ObjectData{Item first,second;unsigned field60,field64;};
struct Array:BSTArrayHeapAllocator,BSTArrayBase{void BSTArray_SetSize_CombatBehaviorFindObject(unsigned);};struct Range{float min,max;void CombatRange_LoadGame(Buffer*);};
struct Object{Array entries;Path* path;void CombatBehaviorFindObject_LoadGame(Buffer*);};
// src: PC_PDB_2019 0x1410cdb40
void Object::CombatBehaviorFindObject_LoadGame(Buffer* buffer){unsigned count=buffer->BGSLoadGameBuffer_LoadVariableSizedValue();entries.BSTArray_SetSize_CombatBehaviorFindObject(count);if(count){size_t i=0;size_t remaining=count;do{ObjectData& data=((ObjectData*)entries.data)[i];buffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&data.first.handle);unsigned h=data.first.handle;data.first.instance.BGSObjectInstance_LoadGame_BSPointerHandle(buffer,&h);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.field18,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.position,12,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.radius,4,4);buffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&data.second.handle);unsigned h2=data.second.handle;data.second.instance.BGSObjectInstance_LoadGame_BSPointerHandle(buffer,&h2);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.field18,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.position,12,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.radius,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.field60,4,4);++i;}while(--remaining);}Path* loaded=CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(buffer);Path* old=path;if(old!=loaded){if(loaded)_InterlockedIncrement(&loaded->refs);path=loaded;if(old&&!_InterlockedDecrement(&old->refs))old->Release();}}
}   // namespace ns_CombatBehaviorFindObject_LoadGame

// @f4 0x1410cfd20
namespace ns_CombatBehaviorAcquireItem_SaveGame {
struct Object;

struct Member8_Object
{
	char data[0x30];
};

struct Member38_Object
{
	char data[0x8];
};

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
	Member38_Object k38;
	Member40_Object k40;
};

void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);
void CombatAcquireObject_SaveGame(void*, unsigned __int64);
void AITimer_SaveGame(void*, unsigned __int64);

void CombatBehaviorAcquireItem_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_Save_CombatObject(auiArg1, apThis->u0);
	CombatAcquireObject_SaveGame(&apThis->k8, auiArg1);
	AITimer_SaveGame(&apThis->k40, auiArg1);
	AITimer_SaveGame(&apThis->k38, auiArg1);
}
}   // namespace ns_CombatBehaviorAcquireItem_SaveGame

// @f4 0x1410cfd70
namespace ns_CombatBehaviorAcquireItem_LoadGame {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};
class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

class TESForm;
class TBO_InstanceData;

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
struct Unknown_RefHandle {
    uint32_t uiHandle;
};

// An object and its instance data.  src: PC_PDB_2019 BGSObjectInstance
struct BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

// The object an actor goes to pick up.  src: PC_PDB_2019 CombatAcquireObject
class CombatAcquireObject {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown_RefHandle hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

// A timer of the combat AI.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// The behavior context action base of an acquire behavior.  src: PC_PDB_2019 (CombatBehaviorContextAction<CombatBehaviorContextAcquireObject>)
class Unknown_ContextAction {
};

// A behavior that picks up an item.  src: PC_PDB_2019 CombatBehaviorAcquireItem
class CombatBehaviorAcquireItem : public Unknown_ContextAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    CombatAcquireObject Item;
    AITimer PickupTimer;
    AITimer WaitTimer;
};

// Reads the path, the item and both timers from a save game.  src: PC_PDB_2019 0x1410cfd70
void CombatBehaviorAcquireItem::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    Item.LoadGame(apLoadGameBuffer);
    WaitTimer.LoadGame(apLoadGameBuffer);
    PickupTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorAcquireItem_LoadGame

// @f4 0x1410d0650
namespace ns_CombatBehaviorAcquireFurniture_SaveGame {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Object k10;
};

void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);
void CombatAcquireObject_SaveGame(void*, unsigned __int64);

void CombatBehaviorAcquireFurniture_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_Save_CombatObject(auiArg1, apThis->u0);
	CombatAcquireObject_SaveGame(&apThis->k10, auiArg1);
}
}   // namespace ns_CombatBehaviorAcquireFurniture_SaveGame

// @f4 0x1410d0690
namespace ns_CombatBehaviorAcquireFurniture_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* a_source);
void CombatAcquireObject_LoadGame(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +0x10, both set from one source by CombatBehaviorAcquireFurniture_LoadGame.
struct PointerAndMember
{
	NiPointer<NiRefObject> m_pointer;  // 00
	void*                  m_unk08;    // 08
	Member08               m_member;   // 10

	void CombatBehaviorAcquireFurniture_LoadGame(void* a_source);
};

void PointerAndMember::CombatBehaviorAcquireFurniture_LoadGame(void* a_source)
{
	NiRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	CombatAcquireObject_LoadGame(&m_member, a_source);
}
}   // namespace ns_CombatBehaviorAcquireFurniture_LoadGame

// @f4 0x1410d0710
namespace ns_CombatBehaviorUseTurret_Update {
// src: reasoned names for the portions of the object layouts used here.
template <unsigned Size>
struct UnmappedRegion {
    UnmappedRegion<Size / 2> first;
    UnmappedRegion<Size - Size / 2> second;
};

template <>
struct UnmappedRegion<1> {
    unsigned char storage;
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

    NiPoint3 operator-(const NiPoint3& other) const {
        NiPoint3 result;
        result.z = z - other.z;
        result.y = y - other.y;
        result.x = x - other.x;
        return result;
    }

    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    float GetZAngleFromVector() const;
};

struct CombatHeadingDirection {
    NiPoint3 kDirection;
    float fUnused0c;
};

class Actor;

struct ActorVirtuals {
    UnmappedRegion<0x638> precedingVirtuals;
    float (*GetHeading)(Actor* actor);
    UnmappedRegion<0x188> interveningVirtuals;
    void (*ExitFurniture)(Actor* actor);
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class Actor {
public:
    ActorVirtuals* virtuals;
    UnmappedRegion<0x18> formData;
    BSHandleRefObject handleRef;
    UnmappedRegion<0xa0> referenceData;
    NiPoint3 position;

    float GetHeading() { return virtuals->GetHeading(this); }
    float GetHeadingAngleTo(const NiPoint3& target, CombatHeadingDirection& direction);
    void ExitFurniture() { virtuals->ExitFurniture(this); }
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}

    void Release() const {
        if (object) {
            object->handleRef.DecRefCount();
        }
    }

    T* get() const { return object; }

private:
    T* object;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}
    explicit BSUntypedPointerHandle(uint32_t handle) : value(handle) {}
    operator bool() const { return value != 0; }
    uint32_t NativeHandle() const { return value; }

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    explicit BSPointerHandle(uint32_t value) : Handle(value) {}
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;
extern const NiPoint3 NiPoint3_ZERO;
extern float AITimer_fTimer;
extern const float DEG_1_CombatBehaviorAcquire;
extern SettingT<GameSettingCollection> fCombatUseTurretTargetAngleThreshold;
extern SettingT<GameSettingCollection> fCombatUseTurretUpdateTime;

template <class T>
struct CombatHandlePtrProxy {
    T* actor;
    BSPointerHandle<T> handle;

    CombatHandlePtrProxy(T* actor, BSPointerHandle<T> handle)
        : actor(actor), handle((actor ? BSUntypedPointerHandle_21_5_hNull : handle).NativeHandle()) {}
};

template <class T>
class CombatHandlePtr {
public:
    T* Resolve(const CombatHandlePtrProxy<T>& reference) {
        T* selectedActor = reference.actor;
        if (reference.handle) {
            BSPointerHandleManagerInterface<T>::GetSmartPointer(reference.handle, resolvedActor);
            selectedActor = resolvedActor.get();
        }
        actor = selectedActor;
        return selectedActor;
    }

    T* getResolvedActor() const { return resolvedActor.get(); }

    NiPointer<T> resolvedActor;
    T* volatile actor;
};

class CombatState {
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& location) const;
};

class CombatInventory {
public:
    UnmappedRegion<0x98> inventoryData;
    uint32_t itemCount;
};

class CombatController {
public:
    UnmappedRegion<0x40> controllerData;
    CombatInventory* inventory;
    CombatState* state;
    UnmappedRegion<0x18> targetingData;
    BSPointerHandle<Actor> attackerHandle;
    UnmappedRegion<0x10c> behaviorData;
    Actor* attacker;

    CombatHandlePtrProxy<Actor> GetAttacker() const {
        return CombatHandlePtrProxy<Actor>(attacker, attackerHandle);
    }

};

class CombatBehaviorController {
public:
    UnmappedRegion<0x68> behaviorData;
    CombatController* combatController;
};

class CombatBehaviorThread {
public:
    UnmappedRegion<0x158> threadData;
    CombatBehaviorController* controller;

    CombatController* GetCombatController() const { return controller->combatController; }
    CombatState* GetCombatState() const { return GetCombatController()->state; }
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct ActionInput {
    struct Data {
        float value;

        explicit Data(float value) : value(value) {}
    };
};

class CombatAnimation {
public:
    enum ANIM {
        ANIM_EXIT_TURRET = 0x23
    };

    static bool Execute(Actor* actor, ANIM animation, ActionInput::Data data);
};

float GetAngleDelta(float angle, float heading);

inline float Actor::GetHeadingAngleTo(const NiPoint3& target, CombatHeadingDirection& direction) {
    direction.kDirection = target - position;
    return GetAngleDelta(direction.kDirection.GetZAngleFromVector(), GetHeading());
}

inline float AbsoluteAngle(float angle) {
    return angle < 0.0f ? -angle : angle;
}

class AITimer {
public:
    bool IsFinished() const { return AITimer_fTimer - startTime >= duration; }

    void Start(float interval) {
        startTime = AITimer_fTimer;
        duration = interval;
    }

private:
    float startTime;
    float duration;
};

class CombatBehaviorAction {};

class CombatBehaviorUseTurret : public CombatBehaviorAction {
public:
    void Update();

private:
    AITimer UpdateTimer;
};

// src: PC_PDB_2019 0x1410d0710
void CombatBehaviorUseTurret::Update() {
    if (!UpdateTimer.IsFinished()) {
        return;
    }

    const CombatHandlePtrProxy<Actor> attackerReference = CombatBehaviorController_pCurrentThread->GetCombatController()->GetAttacker();
    CombatHandlePtr<Actor> spattacker;
    Actor* attacker = spattacker.Resolve(attackerReference);
    Actor* ownedAttacker = spattacker.getResolvedActor();
    NiPoint3 targetLastSuspectedLocation = NiPoint3_ZERO;
    CombatHeadingDirection direction;

    if (!CombatBehaviorController_pCurrentThread->GetCombatState()->GetTargetLastSuspectedLocation(targetLastSuspectedLocation) ||
        AbsoluteAngle(attacker->GetHeadingAngleTo(targetLastSuspectedLocation, direction)) >
            fCombatUseTurretTargetAngleThreshold.uValue.f * DEG_1_CombatBehaviorAcquire ||
        CombatBehaviorController_pCurrentThread->GetCombatController()->inventory->itemCount > 0) {
        if (!CombatAnimation::Execute(attacker, CombatAnimation::ANIM_EXIT_TURRET, ActionInput::Data(0.0f))) {
            attacker->ExitFurniture();
        }
        CombatBehaviorController_pCurrentThread->Ascend();
    }

    UpdateTimer.Start(fCombatUseTurretUpdateTime.uValue.f);
    if (ownedAttacker) {
        ownedAttacker->handleRef.DecRefCount();
    }
}
}   // namespace ns_CombatBehaviorUseTurret_Update

// @f4 0x1410d0970
namespace ns_CombatAcquireSearchDebugData_ctor {
struct TESObjectREFR
{
    const NiPoint3& GetPosition() const
    {
        return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const uint8_t*>(this) + 0xD0);
    }
};

struct CombatTargetKey
{
    uint32_t unk00;
    uint32_t unk04;
};

extern long NiRefObject_ms_uiObjects;
extern NiPoint3 NiPoint3_ZERO;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual void* DeleteThis(uint32_t flags);

    long refCount;
};

class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() {}
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatObjectSaveLoadManager;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    CombatObjectT() {}
};

class CombatObject;

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    CombatObject() {}
};

struct SearchArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// src: RTTI
class CombatAcquireSearchDebugData : public CombatObject
{
public:
    CombatAcquireSearchDebugData(const TESObjectREFR* searcher, const TESObjectREFR* target, const CombatTargetKey& key);

    SearchArray searches;
    NiPoint3 searcherPosition;
    NiPoint3 targetPosition;
    CombatTargetKey targetKey;
};

CombatAcquireSearchDebugData::CombatAcquireSearchDebugData(const TESObjectREFR* searcher, const TESObjectREFR* target, const CombatTargetKey& key)
{
    searches.Construct();
    searcherPosition = searcher ? searcher->GetPosition() : NiPoint3_ZERO;
    targetPosition = target ? target->GetPosition() : NiPoint3_ZERO;
    targetKey = key;
}
}   // namespace ns_CombatAcquireSearchDebugData_ctor

// @f4 0x1410d0a40
namespace ns_CombatAcquireSearchDebugData_dtor {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* CombatAcquireSearchDebugData_vftable[];
void BSTArray_dtor_CombatAcquireSearchDebugData(void* apThis);
void CombatObjectBase_dtor(Object* apThis);

void CombatAcquireSearchDebugData_dtor(Object* apThis)
{
	apThis->pVtable = CombatAcquireSearchDebugData_vftable;
	BSTArray_dtor_CombatAcquireSearchDebugData(&apThis->k10);
	CombatObjectBase_dtor(apThis);
}
}   // namespace ns_CombatAcquireSearchDebugData_dtor

// @f4 0x1410d0a70
namespace ns_CombatAcquireSearchDebugData_SaveGame {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (CombatRange)
class CombatRange
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fMin;
    float fMax;
};

// src: PC_PDB_2019 (CombatAcquireObject)
class CombatAcquireObject
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x30];
};

// src: PC_PDB_2019 (CombatAcquireSearchDebugData)
class CombatAcquireSearchDebugData : public CombatObjectSaved
{
public:
    // src: PC_PDB_2019 (CombatAcquireSearchDebugData::ObjectData)
    struct ObjectData
    {
        enum RESULT
        {
        };

        CombatAcquireObject Object;         // 00 src: reasoned name
        CombatAcquireObject BestObject;     // 30 src: reasoned name
        float fScore;                       // 60 src: reasoned name
        RESULT eResult;                     // 64 src: reasoned name
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    BSTArray<ObjectData> ObjectDataArray;   // 10
    NiPoint3 AttackerLocation;              // 28
    NiPoint3 TargetLocation;                // 34
    CombatRange AcquireRange;               // 40
};

// src: PC_PDB_2019 0x1410d0a70
void CombatAcquireSearchDebugData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectSaved::SaveGame(apSaveGameBuffer);
    const BSTArray<ObjectData>* objects = &ObjectDataArray;
    const uint32_t count = objects ? ObjectDataArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i) {
        const ObjectData& data = (*objects)[i];
        data.Object.SaveGame(apSaveGameBuffer);
        data.BestObject.SaveGame(apSaveGameBuffer);
        apSaveGameBuffer->Write(data.fScore);
        apSaveGameBuffer->SaveDataEndian(&data.eResult, 4, 4, 0);
    }
    apSaveGameBuffer->Write(AttackerLocation);
    apSaveGameBuffer->Write(TargetLocation);
    AcquireRange.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatAcquireSearchDebugData_SaveGame

// @f4 0x1410d0c10
namespace ns_CombatAcquireSearchDebugData_LoadGame {
struct Buffer{unsigned BGSLoadGameBuffer_LoadVariableSizedValue();void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(unsigned*);void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);};
struct Vec{float x,y,z;};struct Instance{void* base;void* extra;void BGSObjectInstance_LoadGame_BSPointerHandle(Buffer*,unsigned*);};
struct Item{unsigned handle,unk04;Instance instance;unsigned field18;Vec position;float radius;unsigned unk2c;};struct ObjectData{Item first,second;unsigned field60,field64;};
struct Array:BSTArrayHeapAllocator,BSTArrayBase{void BSTArray_SetSize_CombatAcquireSearchDebugData(unsigned);};struct Range{float min,max;void CombatRange_LoadGame(Buffer*);};
struct Object{void* vtable;unsigned long long unk08;Array entries;Vec attacker,target;Range range;void CombatObjectT_LoadGame_CombatObject(Buffer*);void CombatAcquireSearchDebugData_LoadGame(Buffer*);};
// src: PC_PDB_2019 0x1410d0c10
void Object::CombatAcquireSearchDebugData_LoadGame(Buffer* buffer){CombatObjectT_LoadGame_CombatObject(buffer);unsigned count=buffer->BGSLoadGameBuffer_LoadVariableSizedValue();entries.BSTArray_SetSize_CombatAcquireSearchDebugData(count);if(count){size_t i=0;size_t remaining=count;do{ObjectData& data=((ObjectData*)entries.data)[i];buffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&data.first.handle);unsigned h=data.first.handle;data.first.instance.BGSObjectInstance_LoadGame_BSPointerHandle(buffer,&h);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.field18,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.position,12,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.radius,4,4);buffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&data.second.handle);h=data.second.handle;data.second.instance.BGSObjectInstance_LoadGame_BSPointerHandle(buffer,&h);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.field18,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.position,12,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.radius,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.field60,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.field64,4,4);++i;}while(--remaining);}buffer->BGSLoadGameBuffer_LoadDataEndian(&attacker,12,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&target,12,4);range.CombatRange_LoadGame(buffer);}
}   // namespace ns_CombatAcquireSearchDebugData_LoadGame

// @f4 0x1410d0dc0
namespace ns_CombatAcquireSearchDebugData_GetObjectType {
extern uint32_t CombatAcquireSearchDebugData_GetClassType_local_static_guard, CombatAcquireSearchDebugData_GetClassType_uiclassType;
extern const char str_CombatAcquireSearchDebugData[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatAcquireSearchDebugData; caches the registered type ID.
uint32_t CombatAcquireSearchDebugData_GetObjectType() {
    if (!(CombatAcquireSearchDebugData_GetClassType_local_static_guard & 1)) {
        CombatAcquireSearchDebugData_GetClassType_local_static_guard |= 1;
        return CombatAcquireSearchDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatAcquireSearchDebugData);
    }
    return CombatAcquireSearchDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatAcquireSearchDebugData_GetObjectType

// @f4 0x1410d0e40
namespace ns_CombatBehaviorAcquire_lambda_9b620738_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatBehaviorAcquire_lambda_9b620738_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_9b620738_operator_call

// @f4 0x1410d0eb0
namespace ns_CombatBehaviorAcquire_lambda_8e0b3fbf_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatBehaviorAcquire_lambda_8e0b3fbf_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_8e0b3fbf_operator_call

// @f4 0x1410d0f20
namespace ns_CombatBehaviorAcquire_lambda_a7480feb_operator_call {
struct Node {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn)(Node*, Node*);
extern PredFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int CombatBehaviorAcquire_lambda_a7480feb_operator_call(Node** a, Node* b) {
    if ((b->flags & 0x80) != 0) {
        Node* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_a7480feb_operator_call

// @f4 0x1410d0f90
namespace ns_CombatBehaviorAcquire_lambda_54e2f1ec_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatBehaviorAcquire_lambda_54e2f1ec_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_54e2f1ec_operator_call

// @f4 0x1410d0fc0
namespace ns_CombatBehaviorAcquire_lambda_0c94fe23_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* object);

// Releases the object held by the handle and reports success.
uint32_t CombatBehaviorAcquire_lambda_0c94fe23_operator_call(void** handle)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*handle);
    return 1;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_0c94fe23_operator_call

// @f4 0x1410d22b0
namespace ns_GetTurretWeapon {
extern "C" void BGSObjectInstance_ctor_TESForm(void* self, void* arg, uint32_t flags);

extern "C" void* GetTurretWeapon(void* self, void* obj)
{
    void* inner = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xE0);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(inner) + 0x180);
    if (target == nullptr || *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(target) + 0x1A) != 0x2B) {
        target = nullptr;
    }
    BGSObjectInstance_ctor_TESForm(self, target, 0);
    return self;
}
}   // namespace ns_GetTurretWeapon

// @f4 0x1410d2480
namespace ns_CombatBehaviorAcquire_lambda_8f0b60fd_operator_call {
extern "C" bool PowerArmor_IsPowerArmorBattery(void* self);

extern "C" uint32_t CombatBehaviorAcquire_lambda_8f0b60fd_operator_call(void** self, void** keyPtr)
{
    void* key = *keyPtr;
    bool found = PowerArmor_IsPowerArmorBattery(key);
    void* value = found ? *keyPtr : nullptr;
    void** slot = static_cast<void**>(*self);
    *slot = value;
    return *static_cast<void**>(*self) == nullptr ? 1U : 0U;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_8f0b60fd_operator_call

// @f4 0x1410d24e0
namespace ns_CombatBehaviorAcquire_lambda_bfa4880d_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatBehaviorAcquire_lambda_bfa4880d_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_bfa4880d_operator_call

// @f4 0x1410d2560
namespace ns_CombatBehaviorAcquire_lambda_b374c293_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorAcquire_lambda_b374c293_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_b374c293_operator_call

// @f4 0x1410d25e0
namespace ns_CombatBehaviorAcquire_lambda_42959f1a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorAcquire_lambda_42959f1a_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_42959f1a_operator_call

// @f4 0x1410d2670
namespace ns_CombatBehaviorAcquire_lambda_4e82dc08_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorAcquire_lambda_4e82dc08_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_4e82dc08_operator_call

// @f4 0x1410d2690
namespace ns_CombatBehaviorAcquire_lambda_4e82dc08_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorAcquire_lambda_4e82dc08_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_4e82dc08_helper_func_cdecl

// @f4 0x1410d26e0
namespace ns_CombatBehaviorAcquire_lambda_b1b0eda0_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorAcquire_lambda_b1b0eda0_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CombatBehaviorAcquire_lambda_b1b0eda0_operator_call

// @f4 0x1410d2730
namespace ns_CombatBehaviorAcquire_lambda_b1b0eda0_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorAcquire_lambda_b1b0eda0_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CombatBehaviorAcquire_lambda_b1b0eda0_helper_func_cdecl

// @f4 0x1410d27b0
namespace ns_CombatBehaviorAcquire_lambda_bb0e0f4f_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorAcquire_lambda_bb0e0f4f_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_bb0e0f4f_operator_call

// @f4 0x1410d2800
namespace ns_CombatBehaviorAcquire_lambda_bb0e0f4f_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorAcquire_lambda_bb0e0f4f_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_bb0e0f4f_helper_func_cdecl

// @f4 0x1410d2880
namespace ns_CombatBehaviorAcquire_lambda_1a534f6c_operator_call {
struct EntryFilter { const uint8_t* acceptedType; void** receiver; };
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int CombatBehaviorAcquire_lambda_1a534f6c_operator_call(const EntryFilter* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_1a534f6c_operator_call

// @f4 0x1410d28c0
namespace ns_CombatBehaviorAcquire_lambda_b26707be_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatBehaviorAcquire_lambda_b26707be_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_b26707be_operator_call

// @f4 0x1410d2a00
namespace ns_CombatBehaviorAcquire_lambda_3305ca87_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object3* m0;
    Object5* m8;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct Object3
{
    void* m0;
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x20];
    uint32_t m20;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    void* m0;
};

unsigned char PowerArmor_IsPowerArmorBattery(__int64);

int CombatBehaviorAcquire_lambda_3305ca87_operator_call(Object* apArg1, Object2* apArg2)
{
    uint32_t result = 1;
    if (apArg2 != 0)
    {
        Object3* slot = apArg1->m0;
        void* form = apArg2->m8;
        uint32_t count = (uint32_t)apArg2->m0;
        slot->m0 = form;
        Object4* node = slot->m8;
        if (node != 0)
        {
            if (count < result)
                count = result;
            node->m20 = count;
        }
        Object3* value = apArg1->m0;
        Object5* value4 = apArg1->m8;
        void* chosen;
        if (PowerArmor_IsPowerArmorBattery((__int64)value->m0) != 0)
        {
            chosen = value->m0;
        }
        else
        {
            chosen = 0;
        }
        value4->m0->m0 = chosen;
        result = (value4->m0->m0 == 0);
    }
    return result;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_3305ca87_operator_call

// @f4 0x1410d2ab0
namespace ns_CombatBehaviorAcquire_lambda_ee113a09_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t CombatBehaviorAcquire_lambda_ee113a09_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_CombatBehaviorAcquire_lambda_ee113a09_operator_call

// @f4 0x1410d2b20
namespace ns_CombatBehaviorExpression_operator_eq_CombatBehaviorContextAcquireObject {
// src: PC_PDB_2019 0x1410d2b20 (Game/AI/Combat/CombatBehaviorAcquire.cpp)

class __single_inheritance CombatBehaviorContextAcquireObject;

struct OpEquals;

// An expression that calls a member function of the context.
template <class Context, class Func>
class CombatBehaviorMemberFunc {
public:
    Func m_func;
};

// lhs <Op> value, with the value kept in its own 8-byte slot.
template <class Lhs, class Value, class Op>
class CombatBehaviorBinaryExpression {
public:
    struct Operand {
        union {
            Value value;
            uint64_t storage;
        };

        Operand(const Value& v) { value = v; }
    };

    CombatBehaviorBinaryExpression(Lhs lhs, const Value& value) : m_lhs(lhs), m_value(value) {}

    Lhs m_lhs;
    Operand m_value;
};

template <class T>
class CombatBehaviorExpression {
public:
    CombatBehaviorExpression(const T& expr) : m_expr(expr) {}

    template <class Value>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, Value, OpEquals> > operator==(const Value& arValue1);

    T m_expr;
};

template <class T>
template <class Value>
CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, Value, OpEquals> > CombatBehaviorExpression<T>::operator==(const Value& arValue1)
{
    return CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, Value, OpEquals> >(
        CombatBehaviorBinaryExpression<T, Value, OpEquals>(m_expr, arValue1));
}

typedef CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()> AcquireObjectFunc;

template CombatBehaviorExpression<CombatBehaviorBinaryExpression<AcquireObjectFunc, bool, OpEquals> >
CombatBehaviorExpression<AcquireObjectFunc>::operator==<bool>(const bool& arValue1);
}   // namespace ns_CombatBehaviorExpression_operator_eq_CombatBehaviorContextAcquireObject

// @f4 0x1410d2b50
namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAcquireObject {
// addr: 0x1410d2b50
// src: reasoned from PC_PDB_2019 0x1410d2b50 (CombatBehaviorBinaryExpression operator unsigned int)

struct Entry {
    void* pData;
    unsigned int uiOffset;
    unsigned int pad0C;
};

struct Stack {
    char* pBase;
    void* pad08;
    unsigned int uiFlags;
    unsigned int pad14;
    union {
        Entry* pEntries;
        Entry kEntries[1];
    };
    Entry* GetEntries() { return (uiFlags & 0x80000000) ? kEntries : pEntries; }
};

struct StackRef {
    Stack* pStack;
    unsigned int uiIndex;
};

struct Thread {
    char pad000[0x128];
    StackRef kCurrent;
};

extern __declspec(thread) Thread* CombatBehaviorController_pCurrentThread;

struct ContextObj {
    bool Get();
};

struct Expr {
    bool (ContextObj::*fn)();
    bool value;
    unsigned int CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAcquireObject() const;
};

unsigned int Expr::CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAcquireObject() const
{
    Thread* pThread = CombatBehaviorController_pCurrentThread;
    StackRef kRef = pThread->kCurrent;
    ContextObj* pObj = (ContextObj*)(kRef.pStack->pBase + kRef.pStack->GetEntries()[kRef.uiIndex].uiOffset);
    return (pObj->*fn)() == value;
}
}   // namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAcquireObject

// @f4 0x1410d2bb0
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAcquireObject {
// addr: 0x1410d2b50
// src: reasoned from PC_PDB_2019 0x1410d2b50 (CombatBehaviorBinaryExpression operator unsigned int)

struct Entry {
    void* pData;
    unsigned int uiOffset;
    unsigned int pad0C;
};

struct Stack {
    char* pBase;
    void* pad08;
    unsigned int uiFlags;
    unsigned int pad14;
    union {
        Entry* pEntries;
        Entry kEntries[1];
    };
    Entry* GetEntries() { return (uiFlags & 0x80000000) ? kEntries : pEntries; }
};

struct StackRef {
    Stack* pStack;
    unsigned int uiIndex;
};

struct Thread {
    char pad000[0x128];
    StackRef kCurrent;
};

extern __declspec(thread) Thread* CombatBehaviorController_pCurrentThread;

struct ContextObj {
    bool Get();
};

struct Expr {
    bool (ContextObj::*fn)();
    bool value;
    unsigned int CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAcquireObject() const;
};

unsigned int Expr::CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAcquireObject() const
{
    Thread* pThread = CombatBehaviorController_pCurrentThread;
    StackRef kRef = pThread->kCurrent;
    ContextObj* pObj = (ContextObj*)(kRef.pStack->pBase + kRef.pStack->GetEntries()[kRef.uiIndex].uiOffset);
    return (pObj->*fn)() == value;
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAcquireObject

// @f4 0x1410d2e80
namespace ns_CombatBehaviorMemberFunc_operator_cast_CombatAcquireObject_CombatAcquireObject {
struct CombatBehaviorStackFrame
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStackObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class TESForm;
class TBO_InstanceData;

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& aRhs);

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class CombatAcquireObject
{
public:
    uint32_t eType;
    BGSObjectInstance kObject;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
};

class CombatBehaviorContextAcquireObject
{
public:
    const CombatAcquireObject& GetAcquireObject() const;
};

template <class T, class F>
class CombatBehaviorMemberFunc
{
public:
    template <class R> operator R() const
    {
        return (CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<T>()->*pFunc)();
    }

    F pFunc;
};

// src: PC_PDB_2019 0x1410d2e80
template CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>::operator CombatAcquireObject() const;
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_CombatAcquireObject_CombatAcquireObject

// @f4 0x1410d2f20
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_AIProcess {
extern "C" {
    void* CombatBehaviorController_GetCurrentAttackerProcess();
}

void CombatBehaviorExpression_operator_cast_bool_bool_AIProcess(void* self) {
    void* target_func = CombatBehaviorController_GetCurrentAttackerProcess();
    void* vtable_entry = *(void**)self;

    typedef void (*FuncType)(void*);
    FuncType func = (FuncType)(*(void**)self);
    func(target_func);
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_AIProcess

// @f4 0x1410d2f90
namespace ns_CombatBehaviorMemberFunc_operator_cast_bool_bool_AIProcess {
extern "C" {
    void* CombatBehaviorController_GetCurrentAttackerProcess();
}

void CombatBehaviorMemberFunc_operator_cast_bool_bool_AIProcess(void* self) {
    void* target_func = CombatBehaviorController_GetCurrentAttackerProcess();
    void* vtable_entry = *(void**)self;

    typedef void (*FuncType)(void*);
    FuncType func = (FuncType)(*(void**)self);
    func(target_func);
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_bool_bool_AIProcess

// @f4 0x1410d3050
namespace ns_BSTArray_Add_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator {
// src: PC_PDB_2019 0x1410d3050

class TESObjectREFR;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (BSPointerHandle<T, Handle> : Handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

// A plain pair.  src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1);
        }
    }
};

// Appends a pair built in place from aP0, aP1; returns its index, or -1.  src: PC_PDB_2019 0x1410d3050
template <>
template <>
unsigned int BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR>, float>, BSScrapArrayAllocator>::Add<BSPointerHandle<TESObjectREFR>, float>(BSPointerHandle<TESObjectREFR> aP0, float aP1)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSTTuple<BSPointerHandle<TESObjectREFR>, float>));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<BSPointerHandle<TESObjectREFR>, float>(uiIndex, 1, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_Add_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator

// @f4 0x1410d30d0
namespace ns_BSTArray_Add_CombatBehaviorFindObject {
struct RefCounted {
    virtual void unk00(uint32_t flags) = 0;
    uint32_t refCount;
};

struct CopyPart {
    uint64_t unk00;
    RefCounted* owner;
};

struct Element {
    uint32_t unk00;
    CopyPart part;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
};

struct Owner {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BGSObjectInstance_ctor(CopyPart* destination, const CopyPart* source);

void BSTArray_ConstructItems_CombatBehaviorFindObject(Owner* owner, uint32_t index, uint32_t flag,
                   const Element& first, const Element& second,
                   float factor);

static inline void ReleaseOwner(RefCounted* owner)
{
    if (owner && _InterlockedDecrement(reinterpret_cast<long*>(&owner->refCount)) == 0)
        owner->unk00(1);
}

uint32_t BSTArray_Add_CombatBehaviorFindObject(Owner* array, Element* firstElement,
                       Element* secondElement, float factor)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 0x68);

    if (index != -1)
    {
        Element secondCopy;
        secondCopy.unk00 = secondElement->unk00;
        BGSObjectInstance_ctor(&secondCopy.part, &secondElement->part);
        secondCopy.unk18 = secondElement->unk18;
        secondCopy.unk1c = secondElement->unk1c;
        secondCopy.unk20 = secondElement->unk20;
        secondCopy.unk24 = secondElement->unk24;
        secondCopy.unk28 = secondElement->unk28;

        Element firstCopy;
        firstCopy.unk00 = firstElement->unk00;
        BGSObjectInstance_ctor(&firstCopy.part, &firstElement->part);
        firstCopy.unk18 = firstElement->unk18;
        firstCopy.unk1c = firstElement->unk1c;
        firstCopy.unk20 = firstElement->unk20;
        firstCopy.unk24 = firstElement->unk24;
        firstCopy.unk28 = firstElement->unk28;

        BSTArray_ConstructItems_CombatBehaviorFindObject(array, index, 1, firstCopy, secondCopy, factor);
    }

    ReleaseOwner(firstElement->part.owner);
    ReleaseOwner(secondElement->part.owner);
    return index;
}
}   // namespace ns_BSTArray_Add_CombatBehaviorFindObject

// @f4 0x1410d3300
namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorContextAcquireObject {
// Fixed-size interned string used by the engine.  src: RTTI (??0BSFixedString@@QEAA@PEBD@Z)
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
};

// Conditional node produced by CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextAcquireObject; the debug name is stored at offset 8.
// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode...)
struct CombatBehaviorTreeConditionalNode {
    void* vtable;
    BSFixedString name;
};

// Engine helper that formats a buffer with a printf-style format string.  src: symbol ?FormatTextBuffer@@YAHPEAD_KPEBDZZ
int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);

void* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextAcquireObject(void* object, bool flag);
void BSFixedString_operator_assign_2(BSFixedString* destination, const BSFixedString& source);
void BSFixedString_dtor(BSFixedString* str);
void CombatBehaviorTreeNode_AddChild(void* node, void* argument);
void CombatBehaviorTree_AddNode(void* owner, const char* text, void* argument);

// CombatBehaviorTreeConditionalNode::Describe - builds the debug label for a conditional
// node and stores it on the node.  src: conditional-node RTTI and the "ConditionalNode - %s"
// string literal in the executable.
void* CombatBehaviorTreeConditionalNode__Describe(void* owner, const char* text, void* conditional, void* argument)
{
    void* node = CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextAcquireObject(conditional, false);

    char label[260];
    FormatTextBuffer(label, sizeof(label), "ConditionalNode - %s", text);

    auto* typedNode = reinterpret_cast<CombatBehaviorTreeConditionalNode*>(node);
    BSFixedString_operator_assign_2(&typedNode->name, BSFixedString(label));

    // The temporary string built above is released; it occupies the slot just past the label.
    BSFixedString_dtor(reinterpret_cast<BSFixedString*>(label + 0x120));

    CombatBehaviorTreeNode_AddChild(node, argument);
    CombatBehaviorTree_AddNode(owner, text, argument);
    return owner;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorContextAcquireObject

// @f4 0x1410d33b0
namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorContextAcquireObject {
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextAcquireObject(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorContextAcquireObject(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextAcquireObject(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorContextAcquireObject

// @f4 0x1410d34d0
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireFurniture {
// class key unknown (no RTTI)
class CombatBehaviorAcquireFurniture {
public:
    // CombatBehaviorAcquireFurniture::CombatBehaviorAcquireFurniture  // src: modding community (Buffout 4 PDB)
    CombatBehaviorAcquireFurniture* CombatBehaviorAcquireFurniture_ctor();

    uint8_t data[0x40];  // src: reasoned (the size the code reserves)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object sits on the stack.  src: reasoned
    struct Handle {
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    template <class T>
    Handle Allocate();

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Pushes a new T (its size rounded up to 4 bytes) and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::Handle CombatBehaviorStack::Allocate<CombatBehaviorAcquireFurniture>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorAcquireFurniture) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    Handle handle;
    handle.stack = this;
    handle.offset = size;
    size = newSize;
    CombatBehaviorAcquireFurniture* object = reinterpret_cast<CombatBehaviorAcquireFurniture*>(buffer + handle.offset);
    if (object) {
        object->CombatBehaviorAcquireFurniture_ctor();
    }
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireFurniture

// @f4 0x1410d3610
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireItem {
// class key unknown (no RTTI)
class CombatBehaviorAcquireItem {
public:
    // CombatBehaviorAcquireItem::CombatBehaviorAcquireItem  // src: modding community (Buffout 4 PDB)
    CombatBehaviorAcquireItem* CombatBehaviorAcquireItem_ctor();

    uint8_t data[0x48];  // src: reasoned (the size the code reserves)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object sits on the stack.  src: reasoned
    struct Handle {
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    template <class T>
    Handle Allocate();

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Pushes a new T (its size rounded up to 4 bytes) and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::Handle CombatBehaviorStack::Allocate<CombatBehaviorAcquireItem>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorAcquireItem) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    Handle handle;
    handle.stack = this;
    handle.offset = size;
    size = newSize;
    CombatBehaviorAcquireItem* object = reinterpret_cast<CombatBehaviorAcquireItem*>(buffer + handle.offset);
    if (object) {
        object->CombatBehaviorAcquireItem_ctor();
    }
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireItem

// @f4 0x1410d3760
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireResource_BSFixedString_CombatBehaviorResource_PRIORITY_FLAGS {
struct Object;
struct Arg1;
struct Arg3;
struct Blob3;
struct Arg4;

struct Arg1;

struct Object
{
	Arg1 CombatBehaviorStack_Allocate_CombatBehaviorAcquireResource(unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4);
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
};

struct Arg1
{
	Arg1(Object* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	Object* p0;
	unsigned int u8;
};

struct Arg3
{
	unsigned int u0;
};

struct Arg4
{
	unsigned int u0;
};

void CombatBehaviorStack_CheckBuffer(Object*, unsigned int);
void CombatBehaviorAcquireResource_ctor_BSFixedString(Blob3*, unsigned __int64, unsigned int, unsigned int);

Arg1 Object::CombatBehaviorStack_Allocate_CombatBehaviorAcquireResource(unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4)
{
	unsigned int v0 = this->uc + 0x18;
	CombatBehaviorStack_CheckBuffer(this, v0);
	unsigned int v1 = this->uc;
	Arg1 kResult(this, v1);
	this->uc = (unsigned int)v0;
	Blob3* v2 = (Blob3*)((char*)this->u0 + (unsigned __int64)v1);
	if (v2)
	{
	CombatBehaviorAcquireResource_ctor_BSFixedString(v2, auiArg2, apArg3->u0, apArg4->u0);
	}
	return kResult;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireResource_BSFixedString_CombatBehaviorResource_PRIORITY_FLAGS

// @f4 0x1410d3850
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFindObject {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorFindObject(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 0x20));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    BSTArrayHeapAllocator_ctor((static_cast<uint64_t>(value3) + value7));
    BSTArrayBase_ctor((static_cast<uint64_t>(value3) + value7) + 0x10);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x18) = 0;
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFindObject

// @f4 0x1410d38c0
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFollowPath {
// class key unknown (no RTTI)
class CombatBehaviorFollowPath {
public:
    // CombatBehaviorFollowPath::CombatBehaviorFollowPath  // src: modding community (Buffout 4 PDB)
    CombatBehaviorFollowPath* CombatBehaviorFollowPath_ctor_CombatBehaviorMisc();

    uint8_t data[0x8];  // src: reasoned (the size the code reserves)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object sits on the stack.  src: reasoned
    struct Handle {
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    template <class T>
    Handle Allocate();

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Pushes a new T (its size rounded up to 4 bytes) and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::Handle CombatBehaviorStack::Allocate<CombatBehaviorFollowPath>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorFollowPath) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    Handle handle;
    handle.stack = this;
    handle.offset = size;
    size = newSize;
    CombatBehaviorFollowPath* object = reinterpret_cast<CombatBehaviorFollowPath*>(buffer + handle.offset);
    if (object) {
        object->CombatBehaviorFollowPath_ctor_CombatBehaviorMisc();
    }
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFollowPath

// @f4 0x1410d39b0
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorRepeat_float {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T, class A1>
    ObjectPtr Allocate(A1& a1);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A behavior that repeats its child.  src: RTTI (name); layout src: reasoned
class CombatBehaviorRepeat {
public:
    CombatBehaviorRepeat(float delay) : flags(3), delay(delay) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    uint32_t flags;
    float delay;
    CombatTime startTime;
    CombatTime endTime;
};

// Makes room for a CombatBehaviorRepeat on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorRepeat, float>(float& a1)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorRepeat) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorRepeat(a1);
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorRepeat_float

// @f4 0x1410d3a30
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorUseTurret {
struct ByteBuffer;
struct FloatPairHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    char* bytes;
    uint32_t capacity;
    uint32_t size;

    FloatPairHandle CombatBehaviorStack_Allocate_CombatBehaviorUseTurret();
};

struct FloatPair
{
    float first;
    float second;

    FloatPair(float firstValue, float secondValue)
        : first(firstValue), second(secondValue) {}
};

void CombatBehaviorStack_CheckBuffer(ByteBuffer* buffer, uint32_t requiredCapacity);

FloatPairHandle ByteBuffer::CombatBehaviorStack_Allocate_CombatBehaviorUseTurret()
{
    const uint32_t newSize = size + sizeof(FloatPair);
    CombatBehaviorStack_CheckBuffer(this, newSize);
    const uint32_t offset = size;
    FloatPairHandle handle = { this, offset };
    size = newSize;
    new (bytes + offset) FloatPair(-FLT_MAX, -FLT_MAX);
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorUseTurret

// @f4 0x1410d3a90
namespace ns_OpEquals_Apply_CombatBehaviorContextAcquireObject {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextAcquireObject {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct OpEquals {
    template<class T, class E, class V> static bool Apply(const E& arValue1, const V& arValue2);
};
// src: PC_PDB_2019 0x1410d3a90
template<>
bool OpEquals::Apply<unsigned int, CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool >(const CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>& arValue1, const bool& arValue2) {
    return (CurrentBehaviorContext<CombatBehaviorContextAcquireObject>()->*arValue1.Function)() == arValue2;
}
}   // namespace ns_OpEquals_Apply_CombatBehaviorContextAcquireObject

// @f4 0x1410d3af0
namespace ns_ArrayPartitionRecursive_CombatBehaviorFindObject {
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};
class CombatAcquireObject {
    unsigned hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

class CombatBehaviorFindObject {
public:
    class ObjectData {
        CombatAcquireObject Object, SecondaryObject;
        float fScore;
    public:
        bool operator<(const ObjectData& other) const { return fScore < other.fScore; }
    };
};

template<class T> struct ArrayQuickSortFunctor {
    bool operator()(const T& value, const T& pivot) const { return value < pivot; }
};
template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef CombatBehaviorFindObject::ObjectData ObjectData;
typedef ArrayQuickSortFunctor<ObjectData> ObjectOrder;

template <>
// src: PC_PDB_2019 0x1410d3af0
unsigned ArrayPartitionRecursive(BSTArray<ObjectData, BSTArrayHeapAllocator>& arArray,
                                 const ObjectOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ObjectData& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(ObjectData)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_CombatBehaviorFindObject

// @f4 0x1410d3c50
namespace ns_ArrayQuickSortRecursive_CombatBehaviorFindObject {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_CombatBehaviorFindObject(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_CombatBehaviorFindObject(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_CombatBehaviorFindObject(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_CombatBehaviorFindObject(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_CombatBehaviorFindObject

// @f4 0x1410d3d70
namespace ns_CombatUtilities_CheckDistance_CombatHandlePtr_BSPointerHandleSmartPointer {
// src: reasoned layout from this function: the returned value (a float and a cleared dword)
struct FloatResult {
    float value;      // 00
    uint32_t extra;   // 04

    FloatResult(float v) throw() : value(v), extra(0) {}
};

// src: reasoned layout from this function: the second argument (the queried object at +8)
struct FloatResultSubject {
    uint8_t unk00[8];
    void* object;   // 08
};

float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(void* object, void* key);   // the value

// src: the function's name is not known. Returns CombatUtilities_CalculateDistanceSquared_TESObjectREFR(the subject's +8 object, *key) with a cleared second dword.
FloatResult CombatUtilities_CheckDistance_CombatBehaviorAcquire(FloatResultSubject* subject, void* const* key)
{
    return FloatResult(CombatUtilities_CalculateDistanceSquared_TESObjectREFR(subject->object, *key));
}
}   // namespace ns_CombatUtilities_CheckDistance_CombatHandlePtr_BSPointerHandleSmartPointer

// @f4 0x1410d3da0
namespace ns_CombatUtilities_CheckDistance_BGSWorldLocation_BGSWorldLocation {
extern "C" {
    float CombatUtilities_CalculateDistanceSquared_BGSWorldLocation(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_1;
};

TargetObject* CombatUtilities_CheckDistance_BGSWorldLocation_BGSWorldLocation(TargetObject* self, void* param_rdx, void* param_r8) {
    float result_xmm0 = CombatUtilities_CalculateDistanceSquared_BGSWorldLocation(param_rdx, param_r8);
    self->unk_field_1 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace ns_CombatUtilities_CheckDistance_BGSWorldLocation_BGSWorldLocation

// @f4 0x1410d3dd0
namespace ns_BSTArray_ConstructItems_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator {
class TESObjectREFR;
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle>
class BSPointerHandle {
public:
    Handle handle;
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
};
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    BSTTuple(const T& a, const U& b) : first(a), second(b) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSTTuple<RefHandle, float> Entry;

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* data;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned, unsigned, P0, P1);
};

template<> template<>
// src: PC_PDB_2019 0x1410d3dd0
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<RefHandle, float>(
    unsigned aiStartIndex, unsigned aiCount, RefHandle aP0, float aP1)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator

// @f4 0x1410d3f50
namespace ns_CombatBehaviorTree_CreateConditionalNode_AIProcess {
class AIProcess {};
struct MemoryManager;
struct StringEntry;
struct BehaviorNode;

typedef bool (AIProcess::*ProcessPredicate)() const;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const CombatBehaviorTreeConditionalNode_vftable_AIProcess[];
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ConditionalNode
{
    const void* dispatch;
    StringEntry* name;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    ProcessPredicate predicate;
    bool invert;
};

void CombatBehaviorTreeNode_ctor(ConditionalNode* node);

ConditionalNode* CombatBehaviorTree_CreateConditionalNode_AIProcess(const ProcessPredicate& predicate, bool invert)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ConditionalNode* node = static_cast<ConditionalNode*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ConditionalNode), 0, false));
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->dispatch = CombatBehaviorTreeConditionalNode_vftable_AIProcess;
        const ProcessPredicate test = predicate;
        node->invert = invert;
        node->predicate = test;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_AIProcess

// @f4 0x1410d3fe0
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextAcquireObject {
// Heap that node allocations come from, and its initialisation flag.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextAcquireObject;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextAcquireObject(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextAcquireObject;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextAcquireObject

// @f4 0x1410d4070
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextAcquireObject {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI

// src: RTTI
class CombatBehaviorContextAcquireObject;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::Create();
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextAcquireObject

// @f4 0x1410d4130
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAcquireFurniture {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorAcquireFurniture;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateObject_CombatBehaviorAcquireFurniture(uint64_t* source)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorAcquireFurniture;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAcquireFurniture

// @f4 0x1410d41b0
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAcquireItem {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorAcquireItem;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateObject_CombatBehaviorAcquireItem(uint64_t* source)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorAcquireItem;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAcquireItem

// @f4 0x1410d4230
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAcquireResource_CombatBehaviorResource_FLAGS {
struct MemoryManager;
struct BSFixedString;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern const void* CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorAcquireResource; // virtual function table of the acquire-resource tree node

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void* BSFixedString_ctor_2(void* destination, const BSFixedString* source);

// Tree node that acquires a combat resource: a name, a priority and flags.
struct AcquireResourceNode
{
    const void* vtable;
    uint8_t base[0x20];
    uint8_t name[8];
    int32_t priority;
    int32_t flags;
};

void CombatBehaviorTreeNode_ctor(AcquireResourceNode* node);

AcquireResourceNode* CombatBehaviorTree_CreateObject_CombatBehaviorAcquireResource_BSFixedString_CombatBehaviorResource_PRIORITY_FLAGS(const BSFixedString* name, const int32_t* priority, const int32_t* flags)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    AcquireResourceNode* node = (AcquireResourceNode*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(AcquireResourceNode), 0, false);
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorAcquireResource;
        BSFixedString_ctor_2(node->name, name);
        node->priority = *priority;
        node->flags = *flags;
    }
    return node;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAcquireResource_CombatBehaviorResource_FLAGS

// @f4 0x1410d42d0
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFindObject {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFindObject;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFindObject

// @f4 0x1410d4340
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFollowPath {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFollowPath;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateObject_CombatBehaviorFollowPath(uint64_t* source)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFollowPath;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFollowPath

// @f4 0x1410d43c0
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorRepeat_float {
// CombatBehaviorTree_CreateObject_CombatBehaviorRepeat_float: creates a CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float> from the
// small-block pool holding the given float argument.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void* MemoryManager_Allocate(InstancePool* a_pool, unsigned long long a_size, unsigned int a_alignment, bool a_aligned);

class CombatBehaviorRepeat;

template <class Behavior, class Arg>
class CombatBehaviorTreeNodeObject1
{
public:
    virtual ~CombatBehaviorTreeNodeObject1() {}

    void CombatBehaviorTreeNode_ctor();

    unsigned char pad08[0x20];
    Arg argument;
};

typedef CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float> BehaviorNode;

struct BehaviorNodeArgs
{
    BehaviorNode* CombatBehaviorTree_CreateObject_CombatBehaviorRepeat_float();

    float argument;
};

BehaviorNode* BehaviorNodeArgs::CombatBehaviorTree_CreateObject_CombatBehaviorRepeat_float()
{
    if (MemoryManager_Instance_uiinitFence.state != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    BehaviorNode* node = static_cast<BehaviorNode*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node) {
        node->CombatBehaviorTreeNode_ctor();
        node->BehaviorNode::~CombatBehaviorTreeNodeObject1();
        node->argument = argument;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorRepeat_float

// @f4 0x1410d4440
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorUseTurret {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorUseTurret;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorUseTurret

// @f4 0x1410d44b0
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAcquireFurniture {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object5* m0; // +0x0
    Object4* m8; // +0x8
    uint8_t pad10[0x10];
    Object3* m20; // +0x20
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

void CombatBehaviorStack_Deallocate_CombatBehaviorAcquireFurniture(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x40)));
    if (sub->m20 != 0)
    {
        Object3* value2 = sub->m20;
        long count0 = _InterlockedDecrement((long*)&sub->m20->m8);
        if (count0 == 0)
        {
            value2->vf0(1);
        }
    }
    if (sub->m8 != 0)
    {
        Object4* value3 = sub->m8;
        if (_InterlockedDecrement((long*)&sub->m8->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (sub->m0 != 0)
    {
        Object5* value4 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value4->vf1();
        }
    }
    apArg1->mc += -0x40;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAcquireFurniture

// @f4 0x1410d4530
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAcquireItem {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object4* m0; // +0x0
    uint8_t pad8[0x10];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

void CombatBehaviorStack_Deallocate_CombatBehaviorAcquireItem(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x48)));
    if (sub->m18 != 0)
    {
        Object3* value2 = sub->m18;
        long count0 = _InterlockedDecrement((long*)&sub->m18->m8);
        if (count0 == 0)
        {
            value2->vf0(1);
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg1->mc += -0x48;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAcquireItem

// @f4 0x1410d4590
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextAcquireObject {
struct AllocHeader
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t alignedSize;
};

struct AllocRegion
{
    uint8_t* base;
    uint32_t unk08;
    uint32_t size;
};

AllocHeader* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();
void CombatBehaviorContextAcquireObject_dtor(uint8_t* address);

void CombatBehaviorStack_Deallocate_CombatBehaviorContextAcquireObject(AllocRegion* region)
{
    AllocHeader* header = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();
    uint32_t blockSize = (header->alignedSize + 3) & 0xfffffffc;
    blockSize += 0x68;
    uint32_t offset = region->size - blockSize;
    CombatBehaviorContextAcquireObject_dtor(region->base + offset);
    uint32_t aligned = (blockSize + 3) & 0xfffffffc;
    region->size -= aligned;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextAcquireObject

// @f4 0x1410d45d0
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFindObject {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct Shared
{
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;         // 0x08
};

class EntryArray
{
public:
    void Clear() throw();

    char pad00[0x18];
    Shared* shared;       // 0x18
};

struct Stack
{
    char* data;                     // 0x00
    char pad08[4];
    uint32_t used;                  // 0x0c

    void CombatBehaviorStack_Deallocate_CombatBehaviorFindObject();
};

void Stack::CombatBehaviorStack_Deallocate_CombatBehaviorFindObject()
{
    EntryArray* entry = (EntryArray*)(data + (used - 0x20));
    Shared* s = entry->shared;
    if (s)
    {
        if (AtomicDecrement(&s->refCount) == 0)
            s->Destroy();
    }
    entry->Clear();
    used -= 0x20;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFindObject

// @f4 0x1410d4620
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFollowPath {
extern "C" {
    void CombatBehaviorFollowPath_dtor(void* param);
}

void CombatBehaviorStack_Deallocate_CombatBehaviorFollowPath(void* self) {
    uint32_t* field_ptr = (uint32_t*)((uint8_t*)self + 0xC);
    uint32_t val = *field_ptr;
    void* base_ptr = *(void**)self;
    void* target_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)(val - 8));
    CombatBehaviorFollowPath_dtor(target_ptr);
    *field_ptr -= 8;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFollowPath

// @f4 0x1410d4660
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8f0b60fd {
bool PowerArmor_IsPowerArmorBattery(void* object);

struct Entry
{
    void* object;       // 0x00
    void* extra;        // 0x08
};

struct Result
{
    void* value;
};

struct EntryList
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

// Finds the first entry whose object passes the check; returns 1 when none matched.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8f0b60fd(EntryList* list, Result** out)
{
    Entry* it = list->begin();
    Entry* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        void* found = PowerArmor_IsPowerArmorBattery(it->object) ? it->object : 0;
        (*out)->value = found;
        result = (*out)->value == 0;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8f0b60fd

// @f4 0x1410d46f0
namespace ns_BGSInventoryList_ForEach_lambda_8f0b60fd {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_8f0b60fd(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8f0b60fd(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8f0b60fd on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_8f0b60fd(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8f0b60fd(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_8f0b60fd

// @f4 0x1410d4750
namespace ns_BSTArray_ForEach_ActorUtils {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    uint8_t storage[0x10];
};

namespace ActorUtils {
// Adds up the armor rating of inventory items.  src: modding community (Buffout 4 PDB)
class ArmorRatingVisitorBase {
public:
    // ActorUtils::ArmorRatingVisitorBase::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult ActorUtils_ArmorRatingVisitorBase_operator_call(BGSInventoryItem& item, uint32_t stackIndex);
};

// The visitor for every stack of an item.  src: modding community (Buffout 4 PDB)
class ArmorRatingVisitor : public ArmorRatingVisitorBase {
public:
    BSContainer::ForEachResult operator()(BGSInventoryItem& item) { return ActorUtils_ArmorRatingVisitorBase_operator_call(item, 0xffffffff); }
};
}

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<ActorUtils::ArmorRatingVisitor>(ActorUtils::ArmorRatingVisitor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_ActorUtils

// @f4 0x1410d47d0
namespace ns_BGSInventoryList_ForEach_ActorUtils_ArmorRatingVisitor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_ActorUtils_ArmorRatingVisitor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_ActorUtils(void* items, void* argument) throw();

// Run BSTArray_ForEach_ActorUtils on the items under the read lock.
void Collection::BGSInventoryList_ForEach_ActorUtils_ArmorRatingVisitor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_ActorUtils(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_ActorUtils_ArmorRatingVisitor

// @f4 0x1410d4820
namespace ns_TESContainer_ForEachContainerObject_lambda_0fdc3fe5 {
namespace BSContainer { enum ForEachResult {kStop,kContinue}; }
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESBoundObject;
class ExtraDataList;
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
template<class T>class BSTSmartPointer {public:T* pPtr;T* operator->()const{return pPtr;}};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 };
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
namespace ActorUtils { class ArmorRatingVisitorBase {public:BSContainer::ForEachResult operator()(const BGSInventoryItem&,unsigned int);}; }
struct ContainerArmorVisitor {
 BGSInventoryItem& item;ActorUtils::ArmorRatingVisitorBase& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item,~0u);
  }
  return result;
 }
};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};
// src: PC_PDB_2019 0x1410d4820
// src: reasoned name for the container armor visitor and its captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerArmorVisitor>(const ContainerArmorVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_0fdc3fe5

// @f4 0x1410d48c0
namespace ns_TESContainer_ForEachContainerObject_lambda_3305ca87 {
// src: PC_PDB_2019 0x1410d48c0

class TESBoundObject;

namespace BSContainer
{
	enum ForEachResult
	{
		kBreak    = 0,
		kContinue = 1
	};
}

namespace PowerArmor
{
	bool IsPowerArmorBattery(TESBoundObject const* apObject);
}

// One entry of a container: how many of it the container holds and the form itself.
class ContainerObject
{
public:
	uint32_t        level;      // 0x00
	uint32_t        unk04;      // 0x04
	TESBoundObject* object;     // 0x08
};

// The part of the owning item that keeps the stack count used by the search.
class ObjectLimit
{
public:
	uint64_t unk00;             // 0x00
	uint64_t unk08;             // 0x08
	uint64_t unk10;             // 0x10
	uint64_t unk18;             // 0x18
	uint32_t level;             // 0x20
};

// The match found so far and the item that owns it.
class FoundObjectSlot
{
public:
	TESBoundObject* object;     // 0x00
	ObjectLimit*    limit;      // 0x08
};

// What the search remembers between container entries.
struct AcquireFunctor
{
	FoundObjectSlot* pSlot;         // 0x00
	TESBoundObject*** ppFound;      // 0x08

	int operator()(ContainerObject* pObject) const
	{
		FoundObjectSlot* pSlot = this->pSlot;
		uint32_t level = pObject->level;

		pSlot->object = pObject->object;
		if (pSlot->limit)
			pSlot->limit->level = level < 1 ? 1 : level;

		FoundObjectSlot* pCallSlot = this->pSlot;
		TESBoundObject*** ppFound = this->ppFound;
		**ppFound = PowerArmor::IsPowerArmorBattery(pCallSlot->object) ? pCallSlot->object : nullptr;
		return **ppFound == nullptr;
	}
};

class TESContainer
{
public:
	uint64_t          unk00;                  // 0x00 (BaseFormComponent)
	ContainerObject** pContainerObjectsA;     // 0x08
	uint32_t          uiNumContainerObjects;  // 0x10
	uint32_t          unk14;                  // 0x14

	BSContainer::ForEachResult ForEachContainerObject(AcquireFunctor const& arFunc);
};

BSContainer::ForEachResult TESContainer::ForEachContainerObject(AcquireFunctor const& arFunc)
{
	BSContainer::ForEachResult eResult = BSContainer::ForEachResult::kContinue;

	for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
	{
		ContainerObject* pObject = pContainerObjectsA[i];
		BSContainer::ForEachResult eIterResult = BSContainer::ForEachResult::kContinue;

		if (pObject)
			eIterResult = static_cast<BSContainer::ForEachResult>(arFunc(pObject));

		eResult = eIterResult;

		if (eIterResult != BSContainer::ForEachResult::kContinue)
			i = uiNumContainerObjects;
	}

	return eResult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_3305ca87

// @f4 0x1410d4b90
namespace ns_LoadedReferenceMap_ForEachRef_lambda_0a74d5cb {
class LockedKeyCollection;
class KeyTable;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl_lambda_e7075648(KeyTable* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = key;
    KeyTable* table = reinterpret_cast<KeyTable*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl_lambda_e7075648(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEachRef_lambda_0a74d5cb

// @f4 0x1410d4d20
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextAcquireObject {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextAcquireObject()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x68;
    return val;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextAcquireObject

// @f4 0x1410d4d40
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextAcquireObject {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextAcquireObject()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x68;
    return val;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextAcquireObject

// @f4 0x1410d4dc0
namespace ns_QuickSort_CombatBehaviorFindObject {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_CombatBehaviorFindObject(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_CombatBehaviorFindObject(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_CombatBehaviorFindObject(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_CombatBehaviorFindObject(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_CombatBehaviorFindObject(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_CombatBehaviorFindObject(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_CombatBehaviorFindObject

// @f4 0x1410d4e40
namespace ns_QuickSort_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x10.  src: reasoned name
struct SortedArray {
    char unknown000[0x10];
    uint32_t size;

    void QuickSort_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator();
};

uint32_t ArrayPartitionRecursive_CombatBehaviorFindObject(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_CombatBehaviorFindObject(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = ArrayPartitionRecursive_CombatBehaviorFindObject(array, compare, 0, high);
            if (0 < pivot)
                ArrayQuickSortRecursive_CombatBehaviorFindObject(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_CombatBehaviorFindObject(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::QuickSort_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator()
{
    SortAll(this, &Less());
}
}   // namespace ns_QuickSort_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator

// @f4 0x1410d4ec0
namespace ns_AutoRegisterCombatObject_CombatAcquireSearchDebugData_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_CombatAcquireSearchDebugData;
extern char AutoRegisterCombatObject_CombatAcquireSearchDebugData_vftable;
extern unsigned int CombatAcquireSearchDebugData_GetClassType_uiclassType;
extern unsigned int CombatAcquireSearchDebugData_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatAcquireSearchDebugData_ctor(Registrant* object)
{
    if ((CombatAcquireSearchDebugData_GetClassType_local_static_guard & 1) == 0) {
        CombatAcquireSearchDebugData_GetClassType_local_static_guard |= 1;
        CombatAcquireSearchDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatAcquireSearchDebugData");
    }
    unsigned int handle;
    unsigned int id = CombatAcquireSearchDebugData_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatAcquireSearchDebugData;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatAcquireSearchDebugData_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatAcquireSearchDebugData_ctor

// @f4 0x1410d4fb0
namespace ns_AutoRegisterCreator_ctor_CombatAcquireSearchDebugData {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAcquireSearchDebugData;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatAcquireSearchDebugData

// @f4 0x1410d5000
namespace ns_AutoRegisterFactory_ctor_CombatAcquireSearchDebugData {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAcquireSearchDebugData;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatAcquireSearchDebugData

// @f4 0x1410d5050
namespace ns_BSScrapArray_ctor_BSPointerHandle_float {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>>: a BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSScrapArrayAllocator>.
class BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapArray* BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>) */);
    return this;
}
}   // namespace ns_BSScrapArray_ctor_BSPointerHandle_float

// @f4 0x1410d50c0
namespace ns_BSTArray_ctor_CombatBehaviorAcquire {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSScrapArrayAllocator>
class BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapBSTArray* BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>) */);
    return this;
}
}   // namespace ns_BSTArray_ctor_CombatBehaviorAcquire

// @f4 0x1410d5130
namespace ns_BSTArray_ctor_CombatAcquireSearchDebugData {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_CombatAcquireSearchDebugData(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_CombatAcquireSearchDebugData

// @f4 0x1410d5150
namespace ns_BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_ctor

// @f4 0x1410d51b0
namespace ns_CombatBehaviorContext_CombatBehaviorContextAcquireObject_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorContextAcquireObject(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextAcquireObject_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextAcquireObject(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextAcquireObject_ctor

// @f4 0x1410d5290
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextAcquireObject {
void CombatStaticBlackboard_ctor_CombatBehaviorContextAcquireObject(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextAcquireObject(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextAcquireObject(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextAcquireObject

// @f4 0x1410d52b0
namespace ns_CombatBehaviorTreeConditionalNode_ctor_AIProcess {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* CombatBehaviorTreeConditionalNode_vftable_AIProcess;

struct CombatBehaviorTreeConditionalNode_ctor_AIProcess_Struct {
    void* vtable;
    uint64_t unk08[4];
    uint64_t unk28;
    uint8_t unk30;
};

extern "C" CombatBehaviorTreeConditionalNode_ctor_AIProcess_Struct* CombatBehaviorTreeConditionalNode_ctor_AIProcess(CombatBehaviorTreeConditionalNode_ctor_AIProcess_Struct* self, uint64_t* src, uint8_t flag)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &CombatBehaviorTreeConditionalNode_vftable_AIProcess;
    self->unk28 = *src;
    self->unk30 = flag;
    return self;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_AIProcess

// @f4 0x1410d5300
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextAcquireObject {
// `vftable` of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> > >  // src: PDB 1.10.155
extern const unsigned char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextAcquireObject[];

struct CombatBehaviorTreeNode;

// CombatBehaviorTreeNode  // src: PDB 1.10.155
struct CombatBehaviorTreeNode
{
    const unsigned char* __vftable;        // 0x00
    BSFixedString Name;                    // 0x08
    CombatBehaviorTreeNode* pParent;       // 0x10
    CombatBehaviorTreeNode** pChildArray;  // 0x18
    uint32_t uiChildCount;                 // 0x20
};

// CombatBehaviorTreeNode::CombatBehaviorTreeNode  // src: PDB 1.10.155
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* pThis);

class CombatBehaviorContextAcquireObject;

// CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const>  // src: PDB 1.10.155
struct CombatBehaviorMemberFunc
{
    bool (*Function)(CombatBehaviorContextAcquireObject* pThis);
};

// CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> >  // src: PDB 1.10.155
struct CombatBehaviorExpression
{
    CombatBehaviorMemberFunc Value;
};

// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> > >  // src: PDB 1.10.155
struct CombatBehaviorTreeConditionalNode : CombatBehaviorTreeNode
{
    CombatBehaviorExpression Condition;  // 0x28
    bool bFail;                          // 0x30
};

// CombatBehaviorTreeConditionalNode<...>::CombatBehaviorTreeConditionalNode<...>  // src: PDB 1.10.155
CombatBehaviorTreeConditionalNode* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextAcquireObject(CombatBehaviorTreeConditionalNode* pThis, const CombatBehaviorExpression* arCondition, bool abFail)
{
    CombatBehaviorTreeNode_ctor(pThis);
    pThis->__vftable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextAcquireObject;
    pThis->Condition.Value = arCondition->Value;
    pThis->bFail = abFail;
    return pThis;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextAcquireObject

// @f4 0x1410d5350
namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextAcquireObject {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void CombatBehaviorTreeNode_ctor(ConstructedObject* object);

extern const char CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextAcquireObject;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextAcquireObject(ConstructedObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextAcquireObject;
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextAcquireObject

// @f4 0x1410d5380
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorAcquireFurniture {
extern void* CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorAcquireFurniture[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorAcquireFurniture(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorAcquireFurniture;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorAcquireFurniture

// @f4 0x1410d53c0
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorAcquireItem {
extern void* CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorAcquireItem[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorAcquireItem(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorAcquireItem;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorAcquireItem

// @f4 0x1410d5400
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorFollowPath {
extern void* CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFollowPath[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorFollowPath(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFollowPath;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorFollowPath

// @f4 0x1410d5440
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float_ctor {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float_vftable[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float(CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float* object, const float& arg1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float_vftable;
    object->arg1 = arg1;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float_ctor

// @f4 0x1410d5480
namespace ns_CombatBehaviorTreeNodeObject3_ctor_CombatBehaviorAcquireResource {
struct StringEntry;
struct BehaviorNode;

struct FixedString
{
    StringEntry* entry;
};

struct AcquireResourceNode
{
    const void* dispatch;
    FixedString nodeName;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    FixedString resourceName;
    uint32_t priority;
    uint32_t flags;
};

extern const char CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorAcquireResource;

void CombatBehaviorTreeNode_ctor(AcquireResourceNode* node);
void BSFixedString_ctor_2(FixedString* destination, const FixedString* source);

AcquireResourceNode* CombatBehaviorTreeNodeObject3_ctor_CombatBehaviorAcquireResource(AcquireResourceNode* node, const FixedString* resourceName,
                                   const uint32_t* priority, const uint32_t* flags)
{
    CombatBehaviorTreeNode_ctor(node);
    node->dispatch = &CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorAcquireResource;
    BSFixedString_ctor_2(&node->resourceName, resourceName);
    node->priority = *priority;
    node->flags = *flags;
    return node;
}
}   // namespace ns_CombatBehaviorTreeNodeObject3_ctor_CombatBehaviorAcquireResource

// @f4 0x1410d54e0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_ctor

// @f4 0x1410d5510
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorUseTurret_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorUseTurret_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorUseTurret_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorUseTurret_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorUseTurret_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorUseTurret_ctor

// @f4 0x1410d5540
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_ctor {
struct DispatchObject { const void* dispatch; };
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_ctor

// @f4 0x1410d5570
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_ctor

// @f4 0x1410d55a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_ctor

// @f4 0x1410d55d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_ctor {
struct DispatchObject { const void* dispatch; };
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_ctor

// @f4 0x1410d5600
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_ctor

// @f4 0x1410d5630
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorContextAcquireObject {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextAcquireObject[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EAA_NXZ@@_NUOpEquals@@@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextAcquireObject;
    object->expression = expression;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorContextAcquireObject

// @f4 0x1410d5680
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextAcquireObject {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x68 is described by a layout.
struct LayoutData40 {
    char unk00[0x68];
    char block[1];  // 68
};

DataLayout* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData40* CombatStaticBlackboard_ctor_CombatBehaviorContextAcquireObject(LayoutData40* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextAcquireObject

// @f4 0x1410d5700
namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextAcquireObject {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextAcquireObject: construct the array allocator and base, then return it.
void* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextAcquireObject(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextAcquireObject

// @f4 0x1410d5740
namespace ns_CombatAcquireObject_ctor_CombatBehaviorAcquire {
struct Member_BGSObjectInstance_ctor
{
    void BGSObjectInstance_ctor(const Member_BGSObjectInstance_ctor* other) throw();
    char pad[0x10];
};

struct Item
{
    uint32_t v00;
    uint32_t pad04;
    Member_BGSObjectInstance_ctor member;    // 0x08
    uint32_t v18;
    uint32_t v1c;
    uint32_t v20;
    uint32_t v24;
    uint32_t v28;
};

Item* CombatAcquireObject_ctor_CombatBehaviorAcquire(Item* self, const Item* other)
{
    self->v00 = other->v00;
    self->member.BGSObjectInstance_ctor(&other->member);
    self->v18 = other->v18;
    self->v1c = other->v1c;
    self->v20 = other->v20;
    self->v24 = other->v24;
    self->v28 = other->v28;
    return self;
}
}   // namespace ns_CombatAcquireObject_ctor_CombatBehaviorAcquire

// @f4 0x1410d5790
namespace ns_CombatAcquireObject_ctor_BSPointerHandle {
uint64_t BGSObjectInstance_ctor(uint64_t, uint64_t);

uint64_t CombatAcquireObject_ctor_BSPointerHandle(uint64_t arg1, uint64_t arg2, uint64_t arg3, float arg4, uint64_t arg5, float arg6)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>((arg1 + 8) - 0x8) = value1;
    BGSObjectInstance_ctor((arg1 + 8), arg3);
    *reinterpret_cast<float*>(arg1 + 0x18) = arg4;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg5);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg5 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg5 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value9;
    *reinterpret_cast<float*>(arg1 + 0x28) = arg6;
    return arg1;
}
}   // namespace ns_CombatAcquireObject_ctor_BSPointerHandle

// @f4 0x1410d57f0
namespace ns_CombatAcquireObject_ctor_CombatBehaviorAcquire_2 {
// src: PC_PDB_2019 0x1410d57f0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class TBO_InstanceData;
class TESForm;

struct BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_606f
{
    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_606f() : unk00(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance();

    uint8_t data[0x10];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

extern NiPoint3 NiPoint3_ZERO;

class CombatAcquireObject
{
public:
    CombatAcquireObject();

    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_606f hRef;   // 00 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
    BGSObjectInstance Object;   // 08
    float fRadius;   // 18
    NiPoint3 Location;   // 1C NiPoint3
    float fAngle;   // 28
};

CombatAcquireObject::CombatAcquireObject()
    : hRef(), Object(0, 0), fRadius(-1.0f), Location(NiPoint3_ZERO), fAngle(-340282346638528859811704183484516925440.0f)
{
}
}   // namespace ns_CombatAcquireObject_ctor_CombatBehaviorAcquire_2

// @f4 0x1410d5850
namespace ns_CombatBehaviorAcquireFurniture_ctor_CombatAcquireObject {
struct Object;
struct Arg1;

struct Member18_Object
{
	char data[0x10];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	Member18_Object k18;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
};

struct Member8_Arg1
{
	char data[0x10];
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Arg1 k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

void BGSObjectInstance_ctor(void*, void*);

Object* CombatBehaviorAcquireFurniture_ctor_CombatAcquireObject(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = apArg1->u0;
	BGSObjectInstance_ctor(&apThis->k18, &apArg1->k8);
	apThis->u28 = apArg1->u18;
	apThis->u2c = apArg1->u1c;
	apThis->u30 = apArg1->u20;
	apThis->u34 = apArg1->u24;
	apThis->u38 = apArg1->u28;
	return apThis;
}
}   // namespace ns_CombatBehaviorAcquireFurniture_ctor_CombatAcquireObject

// @f4 0x1410d58b0
namespace ns_CombatBehaviorAcquireFurniture_ctor {
struct TESForm;  // src: PDB 1.10.155

// src: PDB 1.10.155 - NiPoint3
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }
};

// src: PDB 1.10.155 - NiPointer<T>
template <typename T>
struct NiPointer
{
    T* m_pObject;

    NiPointer() : m_pObject(nullptr) {}
};

struct CombatPath;
struct CombatAimController;

// src: PDB 1.10.155 - BGSObjectInstance
struct BGSObjectInstance
{
    TESForm* pObject;
    void* spInstanceData;
};

// src: PDB 1.10.155 - BGSObjectInstance::BGSObjectInstance
extern "C" void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* apThis, void* apObject, void* apInstanceData);

extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO  // src: PDB 1.10.155

// src: PDB 1.10.155 - BSUntypedPointerHandle<21,5>
struct BSUntypedPointerHandle
{
    unsigned int iBits;
};

// src: PDB 1.10.155 - BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
struct BSPointerHandle : BSUntypedPointerHandle
{
};

// src: PDB 1.10.155 - CombatAcquireObject
struct CombatAcquireObject
{
    BSPointerHandle hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

// src: PDB 1.10.155 - CombatBehaviorAccessors
struct CombatBehaviorAccessors
{
};

// src: PDB 1.10.155 - CombatBehavior
struct CombatBehavior : CombatBehaviorAccessors
{
};

// src: PDB 1.10.155 - CombatBehaviorAction
struct CombatBehaviorAction : CombatBehavior
{
};

// src: PDB 1.10.155 - CombatBehaviorAcquireFurniture
struct CombatBehaviorAcquireFurniture : CombatBehaviorAction
{
    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    CombatAcquireObject Furniture;

    CombatBehaviorAcquireFurniture();
};

// CombatBehaviorAcquireFurniture::CombatBehaviorAcquireFurniture  // src: PDB 1.10.155
CombatBehaviorAcquireFurniture::CombatBehaviorAcquireFurniture()
{
    Furniture.hRef.iBits = 0;
    BGSObjectInstance_ctor_TESForm(&Furniture.Object, nullptr, nullptr);
    Furniture.fRadius = -1.0f;
    Furniture.Location = NiPoint3_ZERO;
    Furniture.fAngle = -FLT_MAX;
}
}   // namespace ns_CombatBehaviorAcquireFurniture_ctor

// @f4 0x1410d5920
namespace ns_CombatBehaviorAcquireItem_ctor_CombatAcquireObject {
class CombatPath;

template <class T>
class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    T* m_pObject;
};

class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    uint32_t uiHandle;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& aRhs);
    void* pObject;
    void* spInstanceData;
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
    float x, y, z;
};

class CombatAcquireObject
{
public:
    BSPointerHandle hRef;     // 0x00
    BGSObjectInstance Object;           // 0x08
    float fRadius;                      // 0x18
    NiPoint3 Location;                  // 0x1c
    float fAngle;                       // 0x28
};

class AITimer
{
public:
    AITimer() : fTimer(-FLT_MAX), fTargetTime(-FLT_MAX) {}
    float fTimer;
    float fTargetTime;
};

class CombatBehaviorContextAcquireObject;

template <class T>
class CombatBehaviorContextAction {};

class CombatBehaviorAcquireItem : public CombatBehaviorContextAction<CombatBehaviorContextAcquireObject>
{
public:
    CombatBehaviorAcquireItem(const CombatAcquireObject& arItem);

    NiPointer<CombatPath> spPath;   // 0x00
    CombatAcquireObject Item;       // 0x08
    AITimer PickupTimer;            // 0x38
    AITimer WaitTimer;              // 0x40
};

// src: PC_PDB_2019 0x1410d5920
CombatBehaviorAcquireItem::CombatBehaviorAcquireItem(const CombatAcquireObject& arItem)
    : Item(arItem)
{
}
}   // namespace ns_CombatBehaviorAcquireItem_ctor_CombatAcquireObject

// @f4 0x1410d59a0
namespace ns_CombatBehaviorAcquireItem_ctor {
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
};

struct Bounds {
    void* head;
    uint32_t count;
    Sub sub;
    float scale;
    float origin[3];
    float limit0;
    uint32_t unk34;
    float limit1;
    float limit2;
    float limit3;
    float limit4;
};

extern float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
void BGSObjectInstance_ctor_TESForm(Sub* sub, uint32_t a, uint32_t b);

Bounds* CombatBehaviorAcquireItem_ctor(Bounds* self)
{
    self->head = 0;
    self->count = 0;
    BGSObjectInstance_ctor_TESForm(&self->sub, 0, 0);
    self->scale = -1.0f;
    self->origin[0] = NiPoint3_ZERO;
    self->origin[1] = NiPoint3_ZERO_y;
    self->origin[2] = NiPoint3_ZERO_z;
    self->limit0 = -3.402823466e+38f;
    self->limit1 = -3.402823466e+38f;
    self->limit2 = -3.402823466e+38f;
    self->limit3 = -3.402823466e+38f;
    self->limit4 = -3.402823466e+38f;
    return self;
}
}   // namespace ns_CombatBehaviorAcquireItem_ctor

// @f4 0x1410d5a20
namespace ns_CombatBehaviorContextAcquireObject_ctor {
// src: PC_PDB_2019 0x1410d5a20
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
};
extern const NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

class TESForm;
class TBO_InstanceData;

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class CombatBehaviorContextBase {};
template <class T, class B> class CombatBehaviorStaticBlackboardBase {};
template <class B> class CombatStaticBlackboard
{
public:
    CombatStaticBlackboard();
};
template <class T> class CombatBehaviorContext : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> >
{
};

class CombatBehaviorContextAcquireObject : public CombatBehaviorContext<CombatBehaviorContextAcquireObject>
{
public:
    CombatBehaviorContextAcquireObject();
    unsigned int uiState;              // +0x00
    BGSObjectInstance kCurrentObject;  // +0x08
    float fCurrentDistance;            // +0x18
    NiPoint3 kCurrentLocation;         // +0x1c
    float fCurrentScore;               // +0x28
    unsigned int pad2c;
    unsigned int uiCount;              // +0x30
    BGSObjectInstance kBestObject;     // +0x38
    float fBestDistance;               // +0x48
    NiPoint3 kBestLocation;            // +0x4c
    float fBestScore;                  // +0x58
    unsigned int pad5c;
    void* pTimer;                      // +0x60
};

CombatBehaviorContextAcquireObject::CombatBehaviorContextAcquireObject()
    : uiState(0), kCurrentObject(0, 0), fCurrentDistance(-1.0f), kCurrentLocation(NiPoint3_ZERO), fCurrentScore(-3.402823466e+38f),
      uiCount(0), kBestObject(0, 0), fBestDistance(-1.0f), kBestLocation(NiPoint3_ZERO), fBestScore(-3.402823466e+38f), pTimer(0)
{
}
}   // namespace ns_CombatBehaviorContextAcquireObject_ctor

// @f4 0x1410d5ae0
namespace ns_CombatBehaviorFindObject_ctor {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned __int64 u18;
};
void BSTArrayHeapAllocator_ctor(Object* apThis);
void BSTArrayBase_ctor(void* apThis);

Object* CombatBehaviorFindObject_ctor(Object* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_CombatBehaviorFindObject_ctor

// @f4 0x1410d5b30
namespace ns_CombatBehaviorTreeAcquireObject_ctor {
class CombatBehaviorTree;
void CombatBehaviorTree_ctor(CombatBehaviorTree* tree, const char* name);

// The base of the combat behavior trees.  src: RTTI (base class of the tree built here; name reasoned)
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) CombatBehaviorTree {
public:
    CombatBehaviorTree(const char* name) { CombatBehaviorTree_ctor(this, name); }

    virtual void Unknown0();
};

// The behavior tree for acquiring an object.  src: RTTI
class CombatBehaviorTreeAcquireObject : public CombatBehaviorTree {
public:
    CombatBehaviorTreeAcquireObject();

    virtual void Unknown0();
};

// src: RTTI (the vtable this constructor installs), STRING "AcquireObject"
CombatBehaviorTreeAcquireObject::CombatBehaviorTreeAcquireObject() : CombatBehaviorTree("AcquireObject")
{
}
}   // namespace ns_CombatBehaviorTreeAcquireObject_ctor

// @f4 0x1410d5b80
namespace ns_CombatAcquireSearchDebugData_ObjectData_ctor {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
void BGSObjectInstance_ctor_TESForm(void*, int, int);

struct Data {
    int field0;
    uint8_t pad4[0x14];
    float field18;
    float field1c;
    float field20;
    float field24;
    uint32_t field28;
    uint8_t pad2c[0x4];
    uint32_t field30;
    uint8_t pad34[0x4];
    float field38;
    uint8_t pad3c[0xc];
    float field48;
    float field4c;
    float field50;
    float field54;
    uint32_t field58;
};

Data* CombatAcquireSearchDebugData_ObjectData_ctor(Data* data)
{
    data->field0 = 0;
    BGSObjectInstance_ctor_TESForm((void*)((uint8_t*)data + 8), 0, 0);
    data->field18 = -1.0f;
    data->field1c = NiPoint3_ZERO;
    data->field20 = NiPoint3_ZERO_y;
    (&data->field24)[0] = NiPoint3_ZERO_z;
    data->field28 = 0xff7fffffu;
    data->field30 = 0;
    BGSObjectInstance_ctor_TESForm((void*)((uint8_t*)data + 0x38), 0, 0);
    data->field48 = -1.0f;
    data->field4c = NiPoint3_ZERO;
    data->field50 = NiPoint3_ZERO_y;
    (&data->field54)[0] = NiPoint3_ZERO_z;
    data->field58 = 0xff7fffffu;
    return data;
}
}   // namespace ns_CombatAcquireSearchDebugData_ObjectData_ctor

// @f4 0x1410d5c30
namespace ns_CombatBehaviorFindObject_ObjectData_ctor_CombatAcquireObject {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    uint8_t pad2c[0x4];
    int m30; // +0x30
    uint8_t pad34[0x4];
    unsigned char m38; // +0x38
    uint8_t pad39[0xf];
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    uint8_t pad5c[0x4];
    float m60; // +0x60
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
};

void BGSObjectInstance_ctor(void*, void*);

void* CombatBehaviorFindObject_ObjectData_ctor(Object2* apArg1, Object* apArg2, Object3* apArg3, float apArg4)
{
    apArg1->m0 = apArg2->m0;
    BGSObjectInstance_ctor(&apArg1->m8, &apArg2->m8);
    apArg1->m18 = apArg2->m18;
    apArg1->m1c = apArg2->m1c;
    apArg1->m20 = apArg2->m20;
    apArg1->m24 = apArg2->m24;
    apArg1->m28 = apArg2->m28;
    apArg1->m30 = apArg3->m0;
    BGSObjectInstance_ctor(&apArg1->m38, &apArg3->m8);
    apArg1->m48 = apArg3->m18;
    apArg1->m4c = apArg3->m1c;
    apArg1->m50 = apArg3->m20;
    apArg1->m54 = apArg3->m24;
    apArg1->m58 = apArg3->m28;
    (&apArg1->m60)[0] = apArg4;
    return apArg1;
}
}   // namespace ns_CombatBehaviorFindObject_ObjectData_ctor_CombatAcquireObject

// @f4 0x1410d5cd0
namespace ns_CombatBehaviorFindObject_ObjectData_ctor_CombatBehaviorAcquire {
class TESForm;
class TBO_InstanceData;

class NiPoint3
{
public:
	NiPoint3() {}
	NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
	NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

	float x;
	float y;
	float z;
};

// A shared NiPoint3 constant (no symbol yet).
extern const NiPoint3 NiPoint3_ZERO_global;

class BGSObjectInstance
{
public:
	BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

	TESForm* pObject;
	TBO_InstanceData* pInstanceData;
};

class CombatAcquireObject
{
public:
	CombatAcquireObject() :
		iType(0),
		ObjectInstance(0, 0),
		fRadius(-1.0f),
		Location(NiPoint3_ZERO_global),
		fPriority(-FLT_MAX)
	{
	}

	unsigned int iType;
	BGSObjectInstance ObjectInstance;
	float fRadius;
	NiPoint3 Location;
	float fPriority;
};

class CombatBehaviorFindObject
{
public:
	class ObjectData
	{
	public:
		ObjectData();

		CombatAcquireObject Object;
		CombatAcquireObject SecondaryObject;
		float fScore;
	};
};

// src: PC_PDB_2019 0x1410d5cd0
CombatBehaviorFindObject::ObjectData::ObjectData()
{
}
}   // namespace ns_CombatBehaviorFindObject_ObjectData_ctor_CombatBehaviorAcquire

// @f4 0x1410d5db0
namespace ns_BSScrapArray_dtor_BSTTuple {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_BSTTuple();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_BSTTuple()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_dtor_BSTTuple

// @f4 0x1410d5de0
namespace ns_BSTArray_dtor_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator

// @f4 0x1410d5e10
namespace ns_BSTArray_dtor_CombatAcquireSearchDebugData {
struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Entry {
    RefCounted* first;
    uint8_t body[0x28];
    RefCounted* second;
    uint8_t tail[0x30];
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);

static inline void Release(RefCounted* obj)
{
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*DtorFn)(RefCounted*, int);
            ((DtorFn)obj->vtable[0])(obj, 1);
        }
    }
}

void BSTArray_dtor_CombatAcquireSearchDebugData(EntryArray* arr)
{
    if (arr->data) {
        if (arr->size) {
            Entry* e = (Entry*)((uint8_t*)arr->data + 0x10);
            uint64_t count = arr->size;
            do {
                Release(e->second);
                Release(e->first);
                e = (Entry*)((uint8_t*)e + 0x68);
                --count;
            } while (count != 0);
        }
        arr->Deallocate();
        arr->size = 0;
    }
    BSTArrayBase_dtor((uint8_t*)arr + 0x10);
    BSTArrayHeapAllocator_dtor(arr);
}
}   // namespace ns_BSTArray_dtor_CombatAcquireSearchDebugData

// @f4 0x1410d5ea0
namespace ns_BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_dtor {
struct RefCounted {
    void** vtable;
    long refCount;
};

struct Entry {
    RefCounted* a;
    uint8_t pad8[0x28];
    RefCounted* b;
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear();
};

void BSTArrayBase_dtor(void* obj);
void BSTArrayHeapAllocator_dtor(void* obj);

static inline void Release(RefCounted* p)
{
    if (p) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            ((void (*)(RefCounted*, int))p->vtable[0])(p, 1);
        }
    }
}

void EntryArray::Clear()
{
    if (data) {
        if (size) {
            Entry* e = (Entry*)((uint8_t*)data + 0x10);
            uint64_t n = size;
            do {
                Release(e->b);
                Release(e->a);
                e = (Entry*)((uint8_t*)e + 0x68);
                --n;
            } while (n);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor((uint8_t*)this + 0x10);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_dtor

// @f4 0x1410d5f50
namespace ns_CombatBehaviorContext_CombatBehaviorContextAcquireObject_dtor {
// Describes one member of an object: handler with the member's offset at 0x10.
class MemberHandler
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Apply(void* member);  // slot 4

    void* unk08;
    uint32_t offset;  // 0x10
};

// BSTArray<MemberHandler*, BSTArrayHeapAllocator>.
struct MemberHandlerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    MemberHandler** items() const { return static_cast<MemberHandler**>(data); }
};

MemberHandlerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(char* object);

// Runs every member handler of the object's type on its member.
void CombatBehaviorContext_CombatBehaviorContextAcquireObject_dtor(char* object)
{
    MemberHandlerArray* handlers = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(object);
    if (handlers->size) {
        for (uint32_t i = 0; i < handlers->size; ++i) {
            MemberHandler* handler = handlers->items()[i];
            handler->Apply(object + handler->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextAcquireObject_dtor

// @f4 0x1410d5fb0
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextAcquireObject {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextAcquireObject(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextAcquireObject

// @f4 0x1410d6080
namespace ns_CombatBehaviorTreeNodeObject3_dtor {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);
void CombatBehaviorTreeNode_dtor(Object* obj);

void CombatBehaviorTreeNodeObject3_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    CombatBehaviorTreeNode_dtor(obj);
}
}   // namespace ns_CombatBehaviorTreeNodeObject3_dtor

// @f4 0x1410d6120
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextAcquireObject {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(void* object);

void CombatStaticBlackboard_dtor_CombatBehaviorContextAcquireObject(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextAcquireObject

// @f4 0x1410d6180
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextAcquireObject {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextAcquireObject(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextAcquireObject

// @f4 0x1410d61e0
namespace ns_CombatBehaviorAcquireFurniture_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_24 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
    uint8_t unknown10[16];
    uint64_t field20;
};

void CombatBehaviorAcquireFurniture_dtor(const ObservedLayout1* typed1)
{
    const uint64_t value131 = typed1->field20;
    if (!(value131 == 0)) {
        const uint32_t atomicValue221 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue221 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface_24*>(value131)->Invoke(1);
        }
    }
    const uint64_t value381 = typed1->field8;
    if (!(value381 == 0)) {
        const uint32_t atomicValue471 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value381)->value));
        if (!(atomicValue471 != 0)) {
            const uint64_t value531 = *reinterpret_cast<const uint64_t*>(value381);
            reinterpret_cast<DispatchInterface_38*>(value381)->Invoke();
        }
    }
    const uint64_t value591 = typed1->field0;
    if (!(value591 == 0)) {
        const uint32_t atomicValue671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value591)->value));
        if (!(atomicValue671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value591);
            reinterpret_cast<DispatchInterface_4c*>(value591)->Invoke();
        }
    }
}
}   // namespace ns_CombatBehaviorAcquireFurniture_dtor

// @f4 0x1410d6240
namespace ns_CombatBehaviorAcquireItem_dtor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The part of an object that this teardown touches: a reference-counted pointer at +0 (deleted through its
// second virtual) and one at +0x18 (deleted through its first virtual, the deleting destructor).
struct RefPointerPaird6240
{
	NiPointer<NiRefObject>      m_first;   // 0
	uint64_t unk8;  // 8
	uint64_t unk10;  // 10
	NiPointer<DeletedRefObject> m_second;  // 18

	void CombatBehaviorAcquireItem_dtor();
};

// The teardown written out: the pointers are released last to first (members in reverse order).
void RefPointerPaird6240::CombatBehaviorAcquireItem_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatBehaviorAcquireItem_dtor

// @f4 0x1410d6290
namespace ns_CombatBehaviorContextAcquireObject_dtor {
class CombatBlackboardEntry {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Destroy(void* context);

    uint64_t unk08;
    uint32_t contextOffset;
};

struct CombatBlackboardEntryArray {
    CombatBlackboardEntry** items;
    uint64_t unk08;
    uint32_t count;
};

CombatBlackboardEntryArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();

class CombatRefObject {
public:
    virtual void DestroyThis(int flags);
    virtual void DeleteThis();

    long refCount;
};

struct CombatAcquireObject {
    uint64_t unk00;
    uint64_t unk08;
    CombatRefObject* ref;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct CombatBehaviorContextAcquireObject {
    CombatAcquireObject object;
    CombatAcquireObject secondaryObject;
    CombatRefObject* path;
};

void CombatBehaviorContextAcquireObject_dtor(uint8_t* self)
{
    CombatBehaviorContextAcquireObject* context = (CombatBehaviorContextAcquireObject*)self;

    CombatRefObject* path = context->path;
    if (path != 0) {
        long remaining = _InterlockedDecrement(&path->refCount);
        if (remaining == 0)
            path->DeleteThis();
    }

    CombatRefObject* second = context->secondaryObject.ref;
    if (second != 0) {
        long remaining = _InterlockedDecrement(&second->refCount);
        if (remaining == 0)
            second->DestroyThis(1);
    }

    CombatRefObject* first = context->object.ref;
    if (first != 0) {
        long remaining = _InterlockedDecrement(&first->refCount);
        if (remaining == 0)
            first->DestroyThis(1);
    }

    CombatBlackboardEntryArray* entries = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();
    uint32_t count = entries->count;
    if (count != 0) {
        for (uint32_t i = 0; i < entries->count; ++i) {
            CombatBlackboardEntry* entry = entries->items[i];
            entry->Destroy(self + entry->contextOffset);
        }
    }
}
}   // namespace ns_CombatBehaviorContextAcquireObject_dtor

// @f4 0x1410d6330
namespace ns_CombatBehaviorFindObject_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x18];
	NiRefObject* p18;
};
void BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_dtor(Object* apThis);

void CombatBehaviorFindObject_dtor(Object* apThis)
{
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_dtor(apThis);
}
}   // namespace ns_CombatBehaviorFindObject_dtor

// @f4 0x1410d6380
namespace ns_CombatAcquireSearchDebugData_ObjectData_dtor {
typedef void (*FUN_VTABLE_DTOR)(void*, int);

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    RefCounted* ptr10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RefCounted* ptr40;
};

extern "C" void CombatAcquireSearchDebugData_ObjectData_dtor(Object* self)
{
    RefCounted* p40 = self->ptr40;
    if (p40 != nullptr) {
        if (_InterlockedDecrement(&p40->refCount) == 0) {
            FUN_VTABLE_DTOR dtor = reinterpret_cast<FUN_VTABLE_DTOR>(p40->vtable[0]);
            dtor(p40, 1);
        }
    }
    RefCounted* p10 = self->ptr10;
    if (p10 != nullptr) {
        if (_InterlockedDecrement(&p10->refCount) == 0) {
            FUN_VTABLE_DTOR dtor = reinterpret_cast<FUN_VTABLE_DTOR>(p10->vtable[0]);
            dtor(p10, 1);
        }
    }
}
}   // namespace ns_CombatAcquireSearchDebugData_ObjectData_dtor

// @f4 0x1410d63d0
namespace ns_CombatBehaviorFindObject_ObjectData_dtor {
class RefCounted
{
public:
    virtual void* Destroy(uint32_t flags);
    uint32_t refCount;              // 0x08
};

struct Holder
{
    void CombatBehaviorFindObject_ObjectData_dtor();

    char pad00[0x10];
    RefCounted* first;    // 0x10
    char pad18[0x28];
    RefCounted* second;   // 0x40
};

void Holder::CombatBehaviorFindObject_ObjectData_dtor()
{
    RefCounted* a = second;
    if (a && _InterlockedDecrement((long*)&a->refCount) == 0)
        a->Destroy(1);
    RefCounted* b = first;
    if (b && _InterlockedDecrement((long*)&b->refCount) == 0)
        b->Destroy(1);
}
}   // namespace ns_CombatBehaviorFindObject_ObjectData_dtor

// @f4 0x1410d6420
namespace ns_CombatAcquireObject_operator_assign {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x10];
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Arg1 k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

struct Member8_Object
{
	char data[0x10];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

void BGSObjectInstance_operator_assign(void*, void*);

Object* CombatAcquireObject_operator_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	BGSObjectInstance_operator_assign(&apThis->k8, &apArg1->k8);
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	apThis->u28 = apArg1->u28;
	return apThis;
}
}   // namespace ns_CombatAcquireObject_operator_assign

// @f4 0x1410d64f0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatAcquireSearchDebugData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAcquireSearchDebugData;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAcquireSearchDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatAcquireSearchDebugData@@@@)
template <>
class AutoRegisterCombatObject<CombatAcquireSearchDebugData> : public AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatAcquireSearchDebugData>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatAcquireSearchDebugData>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatAcquireSearchDebugData>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatAcquireSearchDebugData

// @f4 0x1410d6540
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatAcquireSearchDebugData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAcquireSearchDebugData;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAcquireSearchDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatAcquireSearchDebugData

// @f4 0x1410d6590
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatAcquireSearchDebugData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAcquireSearchDebugData;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatAcquireSearchDebugData

// @f4 0x1410d65e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatAcquireSearchDebugData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAcquireSearchDebugData;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatAcquireSearchDebugData

// @f4 0x1410d6630
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_AIProcess {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class AIProcess;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VAIProcess@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_AIProcess

// @f4 0x1410d6690
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextAcquireObject {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextAcquireObject;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextAcquireObject

// @f4 0x1410d66f0
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextAcquireObject {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextAcquireObject;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextAcquireObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextAcquireObject

// @f4 0x1410d6750
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorAcquireFurniture {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAcquireObject;

class CombatBehaviorAcquireFurniture;

class CombatBehaviorContextAcquireObject;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorAcquireFurniture@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EBAAEBVCombatAcquireObject@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorAcquireFurniture

// @f4 0x1410d67b0
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorAcquireItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAcquireObject;

class CombatBehaviorAcquireItem;

class CombatBehaviorContextAcquireObject;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorAcquireItem@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EBAAEBVCombatAcquireObject@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorAcquireItem

// @f4 0x1410d6810
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorFollowPath {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextAcquireObject;

class CombatBehaviorFollowPath;

class CombatPath;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

template <class T> class NiPointer;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorFollowPath@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EAA?AV?$NiPointer@VCombatPath@@@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorFollowPath

// @f4 0x1410d6870
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorRepeat_float {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorRepeat;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorRepeat@@M@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorRepeat_float

// @f4 0x1410d68d0
namespace ns_CombatBehaviorTreeNodeObject3_scalar_deleting_dtor_CombatBehaviorAcquireResource {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void CombatBehaviorTreeNode_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CombatBehaviorTreeNodeObject3_scalar_deleting_dtor_CombatBehaviorAcquireResource(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 40);
    CombatBehaviorTreeNode_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject3_scalar_deleting_dtor_CombatBehaviorAcquireResource

// @f4 0x1410d6940
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFindObject {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindObject;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFindObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFindObject

// @f4 0x1410d69a0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorUseTurret {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorUseTurret;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorUseTurret@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorUseTurret

// @f4 0x1410d6a00
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAcquireFurniture {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAcquireFurniture;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAcquireFurniture@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAcquireFurniture

// @f4 0x1410d6a60
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAcquireItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAcquireItem;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAcquireItem@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAcquireItem

// @f4 0x1410d6ac0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFindObject {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFindObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFindObject

// @f4 0x1410d6b20
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFollowPath {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFollowPath;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFollowPath@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFollowPath

// @f4 0x1410d6b80
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorUseTurret {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorUseTurret;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorUseTurret@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorUseTurret

// @f4 0x1410d6be0
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextAcquireObject {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextAcquireObject;

struct OpEquals;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EAA_NXZ@@_NUOpEquals@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextAcquireObject

// @f4 0x1410d6c40
namespace ns_CombatAcquireSearchDebugData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// vtable of CombatAcquireSearchDebugData
extern const void* const CombatAcquireSearchDebugData_vftable;

struct CombatAcquireSearchDebugData {
    const void* vtable;
    void* unk08;
    uint8_t searchData[1];
};

void BSTArray_dtor_CombatAcquireSearchDebugData(void* searchData);
void CombatObjectBase_dtor(CombatAcquireSearchDebugData* debugData);

// src: RTTI (CombatAcquireSearchDebugData vtable slot 0, the scalar deleting destructor)
CombatAcquireSearchDebugData* CombatAcquireSearchDebugData_ScalarDeletingDestructor(CombatAcquireSearchDebugData* debugData,
                                                                                    uint32_t flags)
{
    debugData->vtable = &CombatAcquireSearchDebugData_vftable;
    BSTArray_dtor_CombatAcquireSearchDebugData(debugData->searchData);
    CombatObjectBase_dtor(debugData);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, debugData, 0);
    }
    return debugData;
}
}   // namespace ns_CombatAcquireSearchDebugData_scalar_deleting_dtor

// @f4 0x1410d6cb0
namespace ns_CombatBehaviorAcquireFurniture_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
    uint8_t pad10[0x10];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorAcquireFurniture_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m8);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m0 != 0)
    {
        Object4* value3 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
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
}   // namespace ns_CombatBehaviorAcquireFurniture_scalar_deleting_dtor

// @f4 0x1410d6d50
namespace ns_CombatBehaviorAcquireItem_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorAcquireItem_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        Object2* value = apArg1->m18;
        long count0 = _InterlockedDecrement((long*)&apArg1->m18->m8);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace ns_CombatBehaviorAcquireItem_scalar_deleting_dtor

// @f4 0x1410d6de0
namespace ns_CombatBehaviorContextAcquireObject_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextAcquireObject_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextAcquireObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextAcquireObject_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorContextAcquireObject_scalar_deleting_dtor

// @f4 0x1410d6e40
namespace ns_CombatBehaviorFindObject_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CombatBehaviorFindObject_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[3]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_CombatBehaviorFindObject_scalar_deleting_dtor

// @f4 0x1410d6eb0
namespace ns_CombatBehaviorFollowPath_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorFollowPath_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorFollowPath_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorFollowPath_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorFollowPath_scalar_deleting_dtor

// @f4 0x1410d6f10
namespace ns_CombatAcquireSearchDebugData_ObjectData_scalar_deleting_dtor {
// src: PDB 1.10.155
struct TBO_InstanceData
{
	virtual ~TBO_InstanceData();       // vtable slot 0: scalar deleting destructor
	volatile long refCount;            // 0x08
};

// src: PDB 1.10.155
struct CombatAcquireSearchDebugData_ObjectData
{
	unsigned char pad00[0x10];             // 0x00
	TBO_InstanceData* pObjectData;         // 0x10 instance data of the primary object
	unsigned char pad18[0x28];             // 0x18
	TBO_InstanceData* pSecondaryData;      // 0x40 instance data of the secondary object
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* pBuffer, unsigned* puiInitFence);
extern void MemoryManager_Deallocate(void* pBuffer, void* pMemory, bool bAligned);

// CombatAcquireSearchDebugData::ObjectData::`scalar deleting destructor'  // src: PDB 1.10.155
CombatAcquireSearchDebugData_ObjectData* CombatAcquireSearchDebugData_ObjectData_scalar_deleting_dtor(CombatAcquireSearchDebugData_ObjectData* pObjectData, int uiFlags)
{
	TBO_InstanceData* pInstanceData = pObjectData->pSecondaryData;
	if (pInstanceData != nullptr && _InterlockedDecrement(&pInstanceData->refCount) == 0)
		delete pInstanceData;

	pInstanceData = pObjectData->pObjectData;
	if (pInstanceData != nullptr && _InterlockedDecrement(&pInstanceData->refCount) == 0)
		delete pInstanceData;

	if ((uiFlags & 1) != 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pObjectData, false);
	}
	return pObjectData;
}
}   // namespace ns_CombatAcquireSearchDebugData_ObjectData_scalar_deleting_dtor

// @f4 0x1410d6fa0
namespace ns_CombatBehaviorFindObject_ObjectData_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct CombatAcquireSearchDebugData_ObjectData_scalar_deleting_dtor_Struct {
    uint64_t unk00;
    uint64_t unk08;
    RefCounted* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RefCounted* unk40;
};

extern "C" CombatAcquireSearchDebugData_ObjectData_scalar_deleting_dtor_Struct* CombatBehaviorFindObject_ObjectData_scalar_deleting_dtor(CombatAcquireSearchDebugData_ObjectData_scalar_deleting_dtor_Struct* self, uint32_t flags)
{
    RefCounted* p40 = self->unk40;
    if (p40 != nullptr) {
        if (_InterlockedDecrement(&p40->refCount) == 0) {
            reinterpret_cast<void(*)(RefCounted*, int)>(p40->vtable[0])(p40, 1);
        }
    }
    RefCounted* p10 = self->unk10;
    if (p10 != nullptr) {
        if (_InterlockedDecrement(&p10->refCount) == 0) {
            reinterpret_cast<void(*)(RefCounted*, int)>(p10->vtable[0])(p10, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CombatBehaviorFindObject_ObjectData_scalar_deleting_dtor

// @f4 0x1410d7030
namespace ns_CombatBehaviorContext_CombatBehaviorContextAcquireObject_Abort {
class CombatBehaviorContextAcquireObject;
template <class T> class CombatBehaviorContext {
public:
    void Abort();
    void Fail();
};

// Partial layout: only the three fields needed by Abort are known here.
class CombatBehaviorThread {
public:
    enum State { Normal = 0, Failed = 1, Aborted = 2 };
    struct Flags {
        uint32_t bits;
        bool abortDuringUpdate() const { return (bits >> 3) & 1; }
        void clearAbort() { bits &= ~(1u << 3); }
    };
    State& state() { return *reinterpret_cast<State*>(reinterpret_cast<char*>(this) + 0x148); }
    Flags& flags() { return *reinterpret_cast<Flags*>(reinterpret_cast<char*>(this) + 0x150); }
    CombatBehaviorThread* parent() {
        return *reinterpret_cast<CombatBehaviorThread**>(reinterpret_cast<char*>(this) + 0x160);
    }
};

// Current behavior thread; no published name for this TLS variable.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 0x1410d7030
template <> void CombatBehaviorContext<CombatBehaviorContextAcquireObject>::Abort() {
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    if (thread->state() == CombatBehaviorThread::Aborted && thread->flags().abortDuringUpdate() && (!thread->parent() || thread->parent()->state() != CombatBehaviorThread::Aborted)) {
            thread->state() = CombatBehaviorThread::Normal;
            thread->flags().clearAbort();
        }
    Fail();
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextAcquireObject_Abort

// @f4 0x1410d70a0
namespace ns_CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextAcquireObject {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410d70a0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextAcquireObject_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410d70a0 {
    void CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextAcquireObject(BehaviorThread1410d70a0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410d70a0::CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextAcquireObject(BehaviorThread1410d70a0* thread)
{
    CombatBehaviorContext_CombatBehaviorContextAcquireObject_Abort(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextAcquireObject

// @f4 0x1410d70b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAcquireFurniture;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Abort

// @f4 0x1410d70e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAcquireItem;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Abort

// @f4 0x1410d7110
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Abort

// @f4 0x1410d7140
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFollowPath;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Abort

// @f4 0x1410d7170
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorUseTurret;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Abort

// @f4 0x1410d71a0
namespace ns_BSTArray_float_BSScrapArrayAllocator_Add_CombatBehaviorAcquire {
// The same machine code as BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,BSScrapArrayAllocator>::Add(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>&) (0x14023eec0); the declarations below are named after that copy's types.

// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215 {
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_float_BSScrapArrayAllocator_Add_CombatBehaviorAcquire(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::BSTArray_float_BSScrapArrayAllocator_Add_CombatBehaviorAcquire(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPointerHandleTESObjectREFRBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(item);
    }
    return index;
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_Add_CombatBehaviorAcquire

// @f4 0x1410d7200
namespace ns_BSTArray_AddUninitialized_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Float;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>
class ScrapHeap;

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSScrapArrayAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator

// @f4 0x1410d7240
namespace ns_BSTArray_AddUninitialized_CombatBehaviorFindObject {
struct CombatBehaviorFindObject_ObjectData;  // CombatBehaviorFindObject::ObjectData

// BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>
struct CombatBehaviorFindObject_ObjectDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatBehaviorFindObject_ObjectDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 104  /* sizeof(CombatBehaviorFindObject::ObjectData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CombatBehaviorFindObject

// @f4 0x1410d7290
namespace ns_BSTArray_Clear_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BSTTuple_BSPointerHandle_TESObjectREFR(bool enable);
};

void NiCamera::BSTArray_Clear_BSTTuple_BSPointerHandle_TESObjectREFR(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator

// @f4 0x1410d72c0
namespace ns_BSTArray_Clear_CombatAcquireSearchDebugData {
struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Entry {
    RefCounted* first;
    uint8_t body[0x28];
    RefCounted* second;
    uint8_t tail[0x30];
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

static inline void Release(RefCounted* obj)
{
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*DtorFn)(RefCounted*, int);
            ((DtorFn)obj->vtable[0])(obj, 1);
        }
    }
}

void BSTArray_Clear_CombatAcquireSearchDebugData(EntryArray* arr, uint8_t flag)
{
    if (arr->data) {
        if (arr->size) {
            Entry* e = (Entry*)((uint8_t*)arr->data + 0x10);
            uint64_t count = arr->size;
            do {
                Release(e->second);
                Release(e->first);
                e = (Entry*)((uint8_t*)e + 0x68);
                --count;
            } while (count != 0);
        }
        if (flag) {
            arr->Deallocate();
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_CombatAcquireSearchDebugData

// @f4 0x1410d7360
namespace ns_BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_Clear {
inline long AtomicDecrement(volatile long* v) { return _InterlockedDecrement(v); }

class NiRefObject
{
public:
    virtual void DeleteThis(uint32_t flags);
    volatile long m_uiRefCount;
};

namespace CombatBehaviorFindObject
{
    struct ObjectData
    {
        char pad00[0x10];
        NiRefObject* first;       // 0x10
        char pad18[0x28];
        NiRefObject* second;      // 0x40
        char pad48[0x20];
    };
}

template <class T, class A> class BSTArray;

template <>
class BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x1410d7360
void BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
    CombatBehaviorFindObject::ObjectData* items = (CombatBehaviorFindObject::ObjectData*)data;
    if (items)
    {
        uint32_t n = size;
        if (n)
        {
            uint64_t remaining = n;
            CombatBehaviorFindObject::ObjectData* it = items;
            do
            {
                NiRefObject* b = it->second;
                if (b && AtomicDecrement(&b->m_uiRefCount) == 0)
                    b->DeleteThis(1);
                NiRefObject* a = it->first;
                if (a && AtomicDecrement(&a->m_uiRefCount) == 0)
                    a->DeleteThis(1);
                ++it;
            } while (--remaining != 0);
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_Clear

// @f4 0x1410d7400
namespace ns_CombatAcquireObject_Clear {
// src: PC_PDB_2019 0x1410d7400 (declaration types; members are read and written at byte offsets)

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
uint8_t* BGSObjectInstance_operator_assign(uint8_t*, uint8_t*);
void BGSObjectInstance_ctor_TESForm(uint8_t*, uint8_t*, uint8_t*);

void CombatAcquireObject_Clear(uint8_t* self)
{
    uint64_t l18[2];
    uint64_t t0;
    int32_t r1;
    *(uint32_t*)(self) = BSUntypedPointerHandle_21_5_hNull;
    BGSObjectInstance_ctor_TESForm(((uint8_t*)l18), 0, 0);
    BGSObjectInstance_operator_assign((self + 0x8), ((uint8_t*)l18));
    t0 = *(uint64_t*)((uint8_t*)l18 + 0x8);
    if ((t0 != (uint64_t)0)) {
        r1 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        if ((r1 == 0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0)))(t0, 1);
        }
    }
    *(uint32_t*)(self + 0x18) = 0xbf800000u;
    *(float*)(self + 0x1c) = NiPoint3_ZERO;
    *(float*)(self + 0x20) = NiPoint3_ZERO_y;
    *(float*)(self + 0x24) = NiPoint3_ZERO_z;
    ((uint32_t*)(self + 0x28))[0] = 0xff7fffffu;
}
}   // namespace ns_CombatAcquireObject_Clear

// @f4 0x1410d77a0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatAcquireSearchDebugData_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatAcquireSearchDebugData_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatAcquireSearchDebugData_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410d77c0
namespace ns_BSTArray_DestructItems_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator()
{
}
}   // namespace ns_BSTArray_DestructItems_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator

// @f4 0x1410d77d0
namespace ns_BSTArray_DestructItems_CombatAcquireSearchDebugData {
class Object_1410d77d0
{
public:
    virtual void* Delete(uint32_t flags);
    long refCount;      // 0x08
};

struct Ref_1410d77d0
{
    Object_1410d77d0* p;
    ~Ref_1410d77d0() throw()
    {
        Object_1410d77d0* o = p;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->Delete(1);
    }
};

struct Elem_1410d77d0
{
    char pad0[0x10];
    Ref_1410d77d0 a;        // 0x10
    char pad18[0x28];
    Ref_1410d77d0 b;        // 0x40
    char pad48[0x20];
};

struct Array_1410d77d0
{
    Elem_1410d77d0* data;

    void BSTArray_DestructItems_CombatAcquireSearchDebugData(uint32_t first, uint32_t count);
};

void Array_1410d77d0::BSTArray_DestructItems_CombatAcquireSearchDebugData(uint32_t first, uint32_t count)
{
    Elem_1410d77d0* e = data + first;
    for (uint32_t i = 0; i < count; ++i)
        e[i].~Elem_1410d77d0();
}
}   // namespace ns_BSTArray_DestructItems_CombatAcquireSearchDebugData

// @f4 0x1410d7840
namespace ns_BSTArray_DestructItems_CombatBehaviorFindObject {
struct RefObject_1410d7840
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

struct Ptr_1410d7840
{
    RefObject_1410d7840* object;
    ~Ptr_1410d7840() throw()
    {
        RefObject_1410d7840* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }
};

struct Element_1410d7840
{
    char pad00[0x10];
    Ptr_1410d7840 first;        // 0x10
    char pad18[0x40 - 0x18];
    Ptr_1410d7840 second;       // 0x40
    char pad48[0x68 - 0x48];
};

struct Array_1410d7840
{
    Element_1410d7840* data;    // 0x00
};

void BSTArray_DestructItems_CombatBehaviorFindObject(Array_1410d7840* array, uint32_t first, uint32_t count)
{
    Element_1410d7840* element = &array->data[first];
    for (uint32_t i = 0; i < count; ++i)
        element[i].~Element_1410d7840();
}
}   // namespace ns_BSTArray_DestructItems_CombatBehaviorFindObject

// @f4 0x1410d78b0
namespace ns_CombatBehaviorTreeConditionalNode_Enter_AIProcess {
extern "C" void* CombatBehaviorController_GetCurrentAttackerProcess(void* self);
extern "C" void CombatBehaviorThread_Descend_uint(void* self, int value);
extern "C" void CombatBehaviorThread_Ascend(void* self);

struct Cls_1410d78b0 {
    uint8_t unk00[0x28];
    bool (__fastcall* fn28)(void*);
    uint8_t unk30;
};

extern "C" void CombatBehaviorTreeConditionalNode_Enter_AIProcess(Cls_1410d78b0* self, void* arg)
{
    void* r = CombatBehaviorController_GetCurrentAttackerProcess(self);
    if (self->fn28(r)) {
        CombatBehaviorThread_Descend_uint(arg, 0);
        return;
    }
    if (self->unk30 != 0) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg) + 0x148) = 1;
    }
    CombatBehaviorThread_Ascend(arg);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_AIProcess

// @f4 0x1410d7910
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextAcquireObject {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(int64_t a1);
void CombatBehaviorThread_Descend_uint(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextAcquireObject(int64_t a1,int64_t a2)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;

  l1 = *(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(a1 + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    CombatBehaviorThread_Descend_uint(a2,0);
    return;
  }
  if (*(char *)(a1 + 0x30) != '\0') {
    *(uint32_t *)(a2 + 0x148) = 1;
  }
  CombatBehaviorThread_Ascend(a2);
  return;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextAcquireObject

// @f4 0x1410d7a30
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorAcquireFurniture {
// src: reasoned layout from this function: the behavior stack (byte data first; the frame offset at +0x120)
struct ScratchFrameStack {
    uint8_t* data;        // 00
    uint8_t unk08[0x118];
    uint32_t frame;       // 120
};

// src: reasoned layout from this function: the owner (the part read at +0x28)
struct ScratchFrameOwner {
    uint8_t unk00[0x28];
    uint8_t part[8];   // 28
};

// src: reasoned layout from this function: the 16-byte scratch value CombatBehaviorStack_Allocate_CombatBehaviorAcquireFurniture fills
struct ScratchValue16 {
    uint64_t first;    // 00
    uint64_t second;   // 08
};

void CombatBehaviorStack_Allocate_CombatBehaviorAcquireFurniture(ScratchFrameStack* stack, ScratchValue16* scratch, void* part);   // reads the part into the scratch value
void CombatBehaviorAcquireFurniture_Enter(void* frame);                                                     // works on the current frame

// src: the function's name is not known. Reads the owner's +0x28 part through the stack into a scratch value, then runs
// CombatBehaviorAcquireFurniture_Enter on the current frame.
void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorAcquireFurniture(ScratchFrameOwner* owner, ScratchFrameStack* stack)
{
    {
        ScratchValue16 scratch;
        CombatBehaviorStack_Allocate_CombatBehaviorAcquireFurniture(stack, &scratch, owner->part);
    }
    CombatBehaviorAcquireFurniture_Enter(stack->data + stack->frame);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorAcquireFurniture

// @f4 0x1410d7a60
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorAcquireItem {
// src: reasoned layout from this function: the behavior stack (byte data first; the frame offset at +0x120)
struct ScratchFrameStack {
    uint8_t* data;        // 00
    uint8_t unk08[0x118];
    uint32_t frame;       // 120
};

// src: reasoned layout from this function: the owner (the part read at +0x28)
struct ScratchFrameOwner {
    uint8_t unk00[0x28];
    uint8_t part[8];   // 28
};

// src: reasoned layout from this function: the 16-byte scratch value CombatBehaviorStack_Allocate_CombatBehaviorAcquireItem fills
struct ScratchValue16 {
    uint64_t first;    // 00
    uint64_t second;   // 08
};

void CombatBehaviorStack_Allocate_CombatBehaviorAcquireItem(ScratchFrameStack* stack, ScratchValue16* scratch, void* part);   // reads the part into the scratch value
void CombatBehaviorAcquireItem_Enter(void* frame);                                                     // works on the current frame

// src: the function's name is not known. Reads the owner's +0x28 part through the stack into a scratch value, then runs
// CombatBehaviorAcquireItem_Enter on the current frame.
void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorAcquireItem(ScratchFrameOwner* owner, ScratchFrameStack* stack)
{
    {
        ScratchValue16 scratch;
        CombatBehaviorStack_Allocate_CombatBehaviorAcquireItem(stack, &scratch, owner->part);
    }
    CombatBehaviorAcquireItem_Enter(stack->data + stack->frame);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorAcquireItem

// @f4 0x1410d7b20
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float_Enter {
struct Range_1410d7b20
{
    Range_1410d7b20() throw() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {}
    float lo, hi;
};

struct CombatBehaviorRepeat
{
    CombatBehaviorRepeat(float limit) throw() : state(3), limit(limit) {}
    uint32_t state; float limit; Range_1410d7b20 range;
};

struct BehaviorStack_1410d7b20
{
    char* data;                 // 0x000
    uint32_t pad08;
    uint32_t top;               // 0x00C
};

struct RepeatNode_1410d7b20
{
    void* vtable;               // 0x00
    char pad08[0x28 - 0x8];
    float limit;                // 0x28
};

struct CombatThreadData_1410d7b20
{
    char pad000[0x8f0];
    void* current;              // 0x8f0
};

extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;

void CombatBehaviorStack_CheckBuffer(BehaviorStack_1410d7b20* stack, uint32_t size);
void CombatBehaviorThread_Descend_uint(void* context, void* arg);

void CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float_Enter(RepeatNode_1410d7b20* node, BehaviorStack_1410d7b20* stack)
{
    uint32_t top = stack->top + sizeof(CombatBehaviorRepeat);
    CombatBehaviorStack_CheckBuffer(stack, top);
    uint32_t offset = stack->top;
    stack->top = top;
    new (stack->data + offset) CombatBehaviorRepeat(node->limit);
    CombatBehaviorThread_Descend_uint(CombatBehaviorController_pCurrentThread, 0);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float_Enter

// @f4 0x1410d7bb0
namespace ns_CombatBehaviorTreeNodeObject3_Enter_CombatBehaviorAcquireResource {
struct FixedString
{
    const void* entry;
};

struct ResourceAcquisition
{
    void* resource;
    uint32_t priority;
    uint32_t flags;
    void* reservation;
};

struct BehaviorBuffer;
void CombatBehaviorStack_CheckBuffer(BehaviorBuffer* buffer, uint32_t requiredSize);
ResourceAcquisition* CombatBehaviorAcquireResource_ctor_BSFixedString(ResourceAcquisition* record, const FixedString& resourceName,
                                   uint32_t priority, uint32_t flags);
void CombatBehaviorAcquireResource_Enter(ResourceAcquisition* record);

struct BehaviorBuffer
{
    unsigned char* data;
    uint32_t capacity;
    uint32_t size;
    std::aligned_storage<0x108, 8>::type writerState;
    uint32_t recordCount;
    uint32_t recordOffset;
    uint32_t activeResourceOffset;

    ResourceAcquisition* AppendResource()
    {
        const uint32_t newSize = size + sizeof(ResourceAcquisition);
        CombatBehaviorStack_CheckBuffer(this, newSize);
        const uint32_t offset = size;
        size = newSize;
        return reinterpret_cast<ResourceAcquisition*>(data + offset);
    }
};

struct AcquireResourceNode
{
    std::aligned_storage<0x28, 8>::type nodeState;
    FixedString resourceName;
    uint32_t priority;
    uint32_t flags;
};

void CombatBehaviorTreeNodeObject3_Enter_CombatBehaviorAcquireResource(const AcquireResourceNode* node, BehaviorBuffer* buffer)
{
    ResourceAcquisition* record = buffer->AppendResource();
    if (record)
        CombatBehaviorAcquireResource_ctor_BSFixedString(record, node->resourceName, node->priority, node->flags);

    CombatBehaviorAcquireResource_Enter(reinterpret_cast<ResourceAcquisition*>(buffer->data + buffer->activeResourceOffset));
}
}   // namespace ns_CombatBehaviorTreeNodeObject3_Enter_CombatBehaviorAcquireResource

// @f4 0x1410d7c10
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void CombatBehaviorFindObject_Enter(void* self);

struct Cls_1410d7c10 {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_Enter(void* self, Cls_1410d7c10* obj)
{
    uint32_t old = obj->offset0c;
    uint32_t newOffset = old + 0x20;
    CombatBehaviorStack_CheckBuffer(obj, newOffset);
    uint32_t prev = obj->offset0c;
    obj->offset0c = newOffset;
    uint8_t* p = obj->data + prev;
    if (p != nullptr) {
        BSTArrayHeapAllocator_ctor(p);
        BSTArrayBase_ctor(p + 0x10);
        *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    }
    void* target = obj->data + obj->offset120;
    CombatBehaviorFindObject_Enter(target);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_Enter

// @f4 0x1410d7c70
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorUseTurret_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The game time.  src: reasoned (a .data float read as "now" by several behaviors)
extern float AITimer_fTimer;
// The value of a game setting.  src: reasoned (.data, a setting's value at +8)
extern float fCombatUseTurretInitialUpdateTime_uValue_str;

// A timer in the combat code: when it started and how long it runs.  src: reasoned
struct CombatTimer {
    CombatTimer() : startTime(-FLT_MAX), duration(-FLT_MAX) {}

    // Starts the timer now.  src: reasoned
    void Start(float length)
    {
        startTime = AITimer_fTimer;
        duration = length;
    }

    float startTime;
    float duration;
};

// A behavior that uses a turret.  src: RTTI (name); layout src: reasoned (one timer)
class CombatBehaviorUseTurret {
public:
    // Starts the turret timer.  src: reasoned
    void Enter() { timer.Start(fCombatUseTurretInitialUpdateTime_uValue_str); }

    CombatTimer timer;
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorUseTurret))) CombatBehaviorUseTurret;
    thread->GetObject<CombatBehaviorUseTurret>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorUseTurret_Enter

// @f4 0x1410d7ce0
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextAcquireObject {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// src: RTTI (class key)
class Actor;

// The combat state of an actor.  src: RTTI
class CombatState {
public:
    // CombatState::GetUnreachableTargetDistance(Actor*)  // src: modding community (Buffout 4 PDB)
    float CombatState_GetUnreachableTargetDistance(Actor* target);

    uint8_t pad000[0x6D];
    bool fleeing;  // src: reasoned (set when a flee context starts)
};

// The items an actor uses in combat.  src: RTTI
class CombatInventory {
public:
    // CombatInventory::ForceEquipmentUpdate(void)  // src: modding community (Buffout 4 PDB)
    void CombatInventory_ForceEquipmentUpdate();
};

// Runs an actor's combat.  src: RTTI
class CombatController {
public:
    // CombatController::ForceUpdateCombatArea(void)  // src: modding community (Buffout 4 PDB)
    void CombatController_ForceUpdateCombatArea();

    uint8_t pad000[0x48];
    CombatState* state;
    CombatInventory* inventory;
};

// What a behavior thread belongs to.  src: reasoned (the combat controller at +0x68)
struct CombatBehaviorOwner {
    uint8_t pad000[0x68];
    CombatController* controller;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
    uint8_t pad14c[0xC];
    CombatBehaviorOwner* owner;  // src: reasoned (leads to the combat controller)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// An object a combat actor tries to pick up.  src: RTTI (name); layout src: reasoned (0x30 bytes)
struct CombatAcquireObject {
    uint8_t pad000[0x30];
};

// The context CombatBehaviorContextAcquireObject behaviors run in.  src: RTTI
class CombatBehaviorContextAcquireObject {
public:
    // CombatBehaviorContextAcquireObject::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextAcquireObject_Enter();
    void Enter() { CombatBehaviorContextAcquireObject_Enter(); }

    // CombatBehaviorContextAcquireObject::CheckObject(CombatAcquireObject&)  // src: modding community (Buffout 4 PDB)
    bool CombatBehaviorContextAcquireObject_CheckObject(CombatAcquireObject& object);
    // CombatBehaviorContext<CombatBehaviorContextAcquireObject>::Fail(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail();

    // Fails when either object can no longer be acquired.  src: reasoned
    void Update()
    {
        if (!CombatBehaviorContextAcquireObject_CheckObject(first) || !CombatBehaviorContextAcquireObject_CheckObject(second)) {
            CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail();
        }
    }

    CombatAcquireObject first;
    CombatAcquireObject second;
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextAcquireObject* context = object.Get<CombatBehaviorContextAcquireObject>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextAcquireObject

// @f4 0x1410d7dc0
namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextAcquireObject {
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::Exit
// Pops the caller's saved thread context off the behaviour thread's stack, exits the
// acquire context and releases the context frame it occupied.  // src: PDB 1.10.155

struct CombatBehaviorThread;

struct CombatBehaviorStack                     // src: PDB 1.10.155
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

struct CombatBehaviorObjectPtr                 // src: PDB 1.10.155
{
    CombatBehaviorThread* pThread;   // 0x00
    union
    {
        uint32_t uiStackIndex;           // 0x08
        uint64_t uiStackIndexAndPad;     // 0x08: popped and restored with its padding as one value
    };
};

struct BSTSmallArrayHeapAllocatorCore          // src: PDB 1.10.155
{
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union BSTSmallArrayBuffer
    {
        uint8_t InternalA[8];
        void* pExternal;
    } Buffer;
};

struct CombatBehaviorStackFrame                // BSTTuple<CombatBehaviorTreeNode const *, unsigned int>  src: PDB 1.10.155
{
    const void* pNode;
    uint32_t uiOffset;
    uint32_t uiPad;
};

// BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>  src: PDB 1.10.155
struct CombatBehaviorStackFrameArray
{
    BSTSmallArrayHeapAllocatorCore Allocator;                  // 0x000
    uint8_t InternalStorage[0x108 - sizeof(BSTSmallArrayHeapAllocatorCore)];
    uint32_t uiSize;                                           // 0x108
};

struct CombatBehaviorThread                    // src: PDB 1.10.155
{
    CombatBehaviorStack Stack;                     // 0x000
    CombatBehaviorStackFrameArray StackFrameArray; // 0x010
    uint32_t uiStackPosition;                      // 0x120
    uint32_t uiReserved;                           // 0x124
    CombatBehaviorObjectPtr ContextPtr;            // 0x128
};

// CombatStaticBlackboardMemberArray<...>  src: PDB 1.10.155
struct CombatStaticBlackboardMemberArray
{
    BSTArrayHeapAllocator MemberArray;   // 0x00
    BSTArrayBase MemberArrayBase;        // 0x10
    uint32_t uiPad;                      // 0x14
    uint32_t uiMemberSize;               // 0x18
};

void CombatBehaviorContextAcquireObject_Exit(void* pContext);                  // CombatBehaviorContextAcquireObject::Exit
void CombatBehaviorContextAcquireObject_dtor(void* pContext);                  // CombatBehaviorContextAcquireObject::~CombatBehaviorContextAcquireObject
CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();  // CombatStaticBlackboardMemberArray<...>::QInstance

void CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextAcquireObject(void* pNode, CombatBehaviorThread* apThread)
{
    uint8_t* pFrame = apThread->Stack.pBuffer + (apThread->Stack.uiSize - 16);
    CombatBehaviorThread* pSavedThread = *reinterpret_cast<CombatBehaviorThread**>(pFrame);
    uint64_t uiSavedStackIndex = *reinterpret_cast<uint64_t*>(pFrame + 8);
    apThread->Stack.uiSize -= 16;

    CombatBehaviorThread* pContextThread = apThread->ContextPtr.pThread;
    CombatBehaviorStackFrame* pFrames =
        pContextThread->StackFrameArray.Allocator.uiUsingInternalBuffer
            ? reinterpret_cast<CombatBehaviorStackFrame*>(&pContextThread->StackFrameArray.Allocator.Buffer)
            : reinterpret_cast<CombatBehaviorStackFrame*>(
                pContextThread->StackFrameArray.Allocator.Buffer.pExternal);

    CombatBehaviorContextAcquireObject_Exit(pContextThread->Stack.pBuffer + pFrames[apThread->ContextPtr.uiStackIndex].uiOffset);

    uint32_t uiMemberSize = (BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject()->uiMemberSize + 3) & 0xFFFFFFFC;
    uint32_t uiFrameSize = uiMemberSize + 104;

    CombatBehaviorContextAcquireObject_dtor(apThread->Stack.pBuffer + (apThread->Stack.uiSize - uiFrameSize));

    uint32_t uiPaddedFrameSize = (uiFrameSize + 3) & 0xFFFFFFFC;
    uint32_t* pStackSize = &apThread->Stack.uiSize;

    *pStackSize -= uiPaddedFrameSize;
    apThread->ContextPtr.pThread = pSavedThread;
    apThread->ContextPtr.uiStackIndexAndPad = uiSavedStackIndex;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextAcquireObject

// @f4 0x1410d7e70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Exit {
extern void CombatBehaviorStack_Deallocate_CombatBehaviorAcquireFurniture(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Exit(void*, void* value)
{
    CombatBehaviorStack_Deallocate_CombatBehaviorAcquireFurniture(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Exit

// @f4 0x1410d7e80
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Exit {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object4* m0; // +0x0
    uint8_t pad8[0x10];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Exit(void* apArg1, Object* apArg2)
{
    Object2* sub = (Object2*)((uint8_t*)apArg2->m0 + ((unsigned __int64)(unsigned int)(apArg2->mc - 0x48)));
    if (sub->m18 != 0)
    {
        Object3* value2 = sub->m18;
        long count0 = _InterlockedDecrement((long*)&sub->m18->m8);
        if (count0 == 0)
        {
            value2->vf0(1);
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg2->mc += -0x48;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Exit

// @f4 0x1410d7ee0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Exit {
extern "C" void BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_dtor(void* self);

struct Cls_1410d7ee0 {
    uint8_t unk00[0x18];
    void* ptr18;
};

struct RefObj_1410d7ee0 {
    void** vtable;
    volatile long refCount;
};

struct Buf_1410d7ee0 {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Exit(void* self, Buf_1410d7ee0* buf)
{
    Cls_1410d7ee0* obj = reinterpret_cast<Cls_1410d7ee0*>(buf->data + (buf->offset - 0x20));
    RefObj_1410d7ee0* p = static_cast<RefObj_1410d7ee0*>(obj->ptr18);
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            reinterpret_cast<void(*)(void*)>(p->vtable[1])(p);
        }
    }
    BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_dtor(obj);
    buf->offset -= 0x20;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Exit

// @f4 0x1410d7f30
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Exit {
extern "C" {
    void CombatBehaviorFollowPath_dtor(void* param1);
}

struct TargetObject {
    void* unk_field_0;
    uint32_t unk_field_1;
    uint32_t unk_field_2;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Exit(TargetObject* self, TargetObject* unk_arg1) {
    uint32_t size = unk_arg1->unk_field_2;
    void* base = unk_arg1->unk_field_0;

    size -= 8;
    void* target_ptr = (uint8_t*)base + size;

    CombatBehaviorFollowPath_dtor(target_ptr);

    unk_arg1->unk_field_2 -= 8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Exit

// @f4 0x1410d7f60
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Exit {
// src: RTTI
class CombatBehaviorUseTurret;

template<typename T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void ShrinkChildCount(void* node);
};

// Virtual slot 3: decrements the signed child counter at +0x0C of the given
// node by 8. Named after the identical twin bound at 0x14086fe70.
// src: reasoned name
template<typename T>
void CombatBehaviorTreeNodeObjectBase<T>::ShrinkChildCount(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -8;
}

template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::ShrinkChildCount(void* node);
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Exit

// @f4 0x1410d7f70
namespace ns_CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail {
struct ScrapStackEntry_1410d7f70
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_1410d7f70
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_1410d7f70* heap;
        ScrapStackEntry_1410d7f70 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_1410d7f70* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_1410d7f70& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_1410d7f70
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_1410d7f70 entries; // 010
};

__declspec(thread) extern ScrapStack_1410d7f70* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack_1410d7f70* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack_1410d7f70* stack);
void CombatBehaviorThread_Abort(ScrapStack_1410d7f70* stack);

void CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail(void* address)
{
    ScrapStack_1410d7f70* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail

// @f4 0x1410d7fe0
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextAcquireObject {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextAcquireObject(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextAcquireObject

// @f4 0x1410d80c0
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_AIProcess {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_AIProcess;
extern unsigned char CombatBehaviorTreeConditionalNode_type_AIProcess[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_AIProcess();

void* CombatBehaviorTreeConditionalNode_GetClassType_AIProcess()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_AIProcess & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_AIProcess = CombatBehaviorTreeConditionalNode_local_static_guard_AIProcess | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_AIProcess, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_AIProcess);
    }
    return CombatBehaviorTreeConditionalNode_type_AIProcess;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_AIProcess

// @f4 0x1410d8120
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextAcquireObject {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAcquireObject;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextAcquireObject()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAcquireObject & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAcquireObject = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAcquireObject | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextAcquireObject

// @f4 0x1410d8180
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAcquireFurniture {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireFurniture;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAcquireFurniture()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireFurniture & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireFurniture = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireFurniture | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAcquireFurniture

// @f4 0x1410d81e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireItem;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireItem & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireItem = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireItem | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetClassType

// @f4 0x1410d8240
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindObject;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindObject & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindObject = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindObject | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetClassType

// @f4 0x1410d82a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFollowPath;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFollowPath & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFollowPath = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFollowPath | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetClassType

// @f4 0x1410d8300
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUseTurret;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUseTurret & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUseTurret = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUseTurret | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetClassType

// @f4 0x1410d8360
namespace ns_CombatAcquireSearchDebugData_GetClassType {
extern uint32_t CombatAcquireSearchDebugData_GetClassType_local_static_guard, CombatAcquireSearchDebugData_GetClassType_uiclassType;
extern const char str_CombatAcquireSearchDebugData[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatAcquireSearchDebugData; caches the registered type ID.
uint32_t CombatAcquireSearchDebugData_GetClassType() {
    if (!(CombatAcquireSearchDebugData_GetClassType_local_static_guard & 1)) {
        CombatAcquireSearchDebugData_GetClassType_local_static_guard |= 1;
        return CombatAcquireSearchDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatAcquireSearchDebugData);
    }
    return CombatAcquireSearchDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatAcquireSearchDebugData_GetClassType

// @f4 0x1410d83f0
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextAcquireObject {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* CombatBehaviorController_pCurrentThread;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress()
{
    ScopedOffsetContext* context = CombatBehaviorController_pCurrentThread;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextAcquireObject

// @f4 0x1410d8440
namespace ns_BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_GetFirst {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_GetFirst(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_GetFirst

// @f4 0x1410d8450
namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_GetFirst {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_GetFirst(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_GetFirst

// @f4 0x1410d8460
namespace ns_BSTArray_GetFirst_CombatBehaviorFindObject {
__int64 BSTArray_GetFirst_CombatBehaviorFindObject(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTArray_GetFirst_CombatBehaviorFindObject

// @f4 0x1410d8470
namespace ns_BGSLoadedReferenceCollection_GetFurnitureMap {
// BGSLoadedReferenceCollection_GetFurnitureMap: returns address 0x188 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* BGSLoadedReferenceCollection_GetFurnitureMap(void* self) { return (char*)self + 0x188; }
}   // namespace ns_BGSLoadedReferenceCollection_GetFurnitureMap

// @f4 0x1410d8480
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextAcquireObject {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextAcquireObject()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextAcquireObject

// @f4 0x1410d84a0
namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextAcquireObject {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();

extern "C" uint32_t CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextAcquireObject()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextAcquireObject

// @f4 0x1410d84d0
namespace ns_CombatBehaviorTreeConditionalNode_GetType_AIProcess {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_AIProcess;
extern unsigned char CombatBehaviorTreeConditionalNode_type_AIProcess[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_AIProcess();

void* CombatBehaviorTreeConditionalNode_GetType_AIProcess()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_AIProcess & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_AIProcess = CombatBehaviorTreeConditionalNode_local_static_guard_AIProcess | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_AIProcess, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_AIProcess);
    }
    return CombatBehaviorTreeConditionalNode_type_AIProcess;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_AIProcess

// @f4 0x1410d8530
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextAcquireObject {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAcquireObject;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextAcquireObject()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAcquireObject & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAcquireObject = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAcquireObject | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextAcquireObject

// @f4 0x1410d8590
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireFurniture;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireFurniture & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireFurniture = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireFurniture | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_GetType

// @f4 0x1410d85f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireItem;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireItem & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireItem = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireItem | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetType

// @f4 0x1410d8650
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindObject;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindObject & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindObject = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindObject | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetType

// @f4 0x1410d86b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFollowPath;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFollowPath & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFollowPath = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFollowPath | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetType

// @f4 0x1410d8710
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUseTurret;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUseTurret & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUseTurret = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUseTurret | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetType

// @f4 0x1410d8770
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorContextAcquireObject {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextAcquireObject {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
};
struct OpEquals {};
template<class E, class V, class Op> class CombatBehaviorBinaryExpression {
public:
    E Operand1;
    V Operand2;
    template<class U> operator U() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct CombatBehaviorTreeNode {
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class R, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual R GetValue() const;
};
// src: PC_PDB_2019 0x1410d8770
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals > > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextAcquireObject>()->*Value.Expression.Operand1.Function)() == Value.Expression.Operand2;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorContextAcquireObject

// @f4 0x1410d87e0
namespace ns_BSTArray_InitialReserve_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator

// @f4 0x1410d8820
namespace ns_CombatBehaviorContextAcquireObject_IsFurniture {
class CombatBehaviorContextAcquireObject
{
public:
    bool IsFurniture() const;

    uint64_t unk00;
    TESForm* object;        // 0x08
};

// Condition of the combat behavior tree: the object to acquire has the form type 0x2a or 0x37.
bool CombatBehaviorContextAcquireObject::IsFurniture() const
{
    if (object)
    {
        const int formType = object->cFormType;
        if (formType == 0x2a || formType == 0x37)
            return true;
    }
    return false;
}
}   // namespace ns_CombatBehaviorContextAcquireObject_IsFurniture

// @f4 0x1410d8a90
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_LoadGame {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Member10_Blob1
{
	char data[0x8];
};

struct Blob1
{
	char pad00[0x10];
	Member10_Blob1 k10;
	unsigned __int64 u18;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void BSTArrayHeapAllocator_ctor(Blob1*);
void BSTArrayBase_ctor(void*);
void CombatBehaviorFindObject_LoadGame(Blob2*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_LoadGame(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x20;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	Blob1* v2 = (Blob1*)((char*)apArg1->u0 + (unsigned __int64)v1);
	if (v2)
	{
	BSTArrayHeapAllocator_ctor(v2);
	BSTArrayBase_ctor(&v2->k10);
	v2->u18 = 0;
	}
	CombatBehaviorFindObject_LoadGame((Blob2*)((char*)apArg1->u0 + (unsigned __int64)apArg1->u120), auiArg2);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_LoadGame

// @f4 0x1410d8b00
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFollowPath_ctor_CombatBehaviorMisc(void* ptr);
extern "C" void CombatBehaviorFollowPath_LoadGame(void* ptr, void* src);

struct Cls {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_LoadGame(Cls* self, Cls* other, void* src)
{
    uint32_t newOffset = other->offset0c + 8;
    CombatBehaviorStack_CheckBuffer(other, newOffset);
    uint32_t oldOffset = other->offset0c;
    other->offset0c = newOffset;
    void* dst = other->data + oldOffset;
    if (dst != nullptr) {
        CombatBehaviorFollowPath_ctor_CombatBehaviorMisc(dst);
    }
    void* dst2 = other->data + other->offset120;
    CombatBehaviorFollowPath_LoadGame(dst2, src);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_LoadGame

// @f4 0x1410d8b60
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_LoadGame {
// The byte buffer grown by this node's slot-7 handler: a data pointer, a
// capacity and a byte count, plus an offset used by the child update.
struct TurretNodeBuffer {
    char* data;
    uint32_t capacity;
    uint32_t size;
    char reserved[0x110];
    uint32_t childOffset;
};

void CombatBehaviorStack_CheckBuffer(TurretNodeBuffer* buffer, uint32_t count);
void AITimer_LoadGame(void* target, void* source);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_LoadGame(void* /*self*/, TurretNodeBuffer* buffer, void* source)
{
    uint32_t oldSize = buffer->size;
    uint32_t newSize = oldSize + 8;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);

    uint32_t prevSize = buffer->size;
    buffer->size = newSize;

    int* entry = reinterpret_cast<int*>(buffer->data + prevSize);
    if (entry) {
        entry[0] = static_cast<int>(0xff7fffff);
        entry[1] = static_cast<int>(0xff7fffff);
    }

    void* child = buffer->data + buffer->childOffset;
    AITimer_LoadGame(child, source);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_LoadGame

// @f4 0x1410d8bc0
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextAcquireObject {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorContextAcquireObject(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorContextAcquireObject(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor(&local);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)arg2)->value < total)
            ((ShapeOwner*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextAcquireObject

// @f4 0x1410d8d00
namespace ns_CombatBehaviorContextAcquireObject_QHasSecondaryObject {
struct Record { unsigned char unknown[0x48]; float value; };

bool CombatBehaviorContextAcquireObject_QHasSecondaryObject(const Record* self)
{
    return !(self->value < 0.0f);
}
}   // namespace ns_CombatBehaviorContextAcquireObject_QHasSecondaryObject

// @f4 0x1410d8d10
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_CombatBehaviorContextAcquireObject;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorContextAcquireObject;
extern SingletonArray BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextAcquireObject;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_CombatBehaviorContextAcquireObject, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextAcquireObject;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_CombatBehaviorContextAcquireObject & 1)) {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorContextAcquireObject |= 1;
        BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorContextAcquireObject = 2;
    }
    return &BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject

// @f4 0x1410d8e10
namespace ns_CombatBehaviorContextAcquireObject_QObject {
// Same code as 0x1400d9fc0 (matched). Original name unknown.
void* CombatBehaviorContextAcquireObject_QObject(void* value)
{
    return value;
}
}   // namespace ns_CombatBehaviorContextAcquireObject_QObject

// @f4 0x1410d8e60
namespace ns_CombatBehaviorContextAcquireObject_QSecondaryObject {
// Same code as 0x1425d6290 (matched). Original name unknown.

void* CombatBehaviorContextAcquireObject_QSecondaryObject(void* object)
{
    return static_cast<uint8_t*>(object) + 0x30;
}
}   // namespace ns_CombatBehaviorContextAcquireObject_QSecondaryObject

// @f4 0x1410d8e70
namespace ns_CombatBehaviorContextAcquireObject_RetrievePath {
struct RefCounted {
    void* vtable;
    long refCount;
};

struct Holder {
    uint64_t unk00[12];
    RefCounted* ptr;
};

extern "C" RefCounted** CombatBehaviorContextAcquireObject_RetrievePath(Holder* self, RefCounted** out)
{
    RefCounted* p = self->ptr;
    *out = p;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    RefCounted* old = self->ptr;
    *out = p;
    if (old != nullptr) {
        self->ptr = nullptr;
        if (_InterlockedDecrement(&old->refCount) == 0) {
            void** vtbl = reinterpret_cast<void**>(old->vtable);
            reinterpret_cast<void(*)(RefCounted*)>(vtbl[1])(old);
        }
    }
    return out;
}
}   // namespace ns_CombatBehaviorContextAcquireObject_RetrievePath

// @f4 0x1410d8ed0
namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextAcquireObject {
extern "C" void CombatStaticBlackboard_SaveGame_CombatBehaviorContextAcquireObject(void* self, void* arg);
extern "C" void CombatAcquireObject_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* arg);

struct Cls {
    uint8_t* ptr00;
    uint8_t unk08[0x118];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextAcquireObject(void* self, Cls* arg2, void* arg3)
{
    uint8_t* base = arg2->ptr00 + arg2->offset120;
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextAcquireObject(base, arg3);
    CombatAcquireObject_SaveGame(base, arg3);
    CombatAcquireObject_SaveGame(base + 0x30, arg3);
    void* v = *reinterpret_cast<void**>(base + 0x60);
    CombatObjectT_Save_CombatObject(arg3, v);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextAcquireObject

// @f4 0x1410d8f20
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_SaveGame {
uint64_t CombatObjectT_Save_CombatObject(uint64_t, uint64_t);
uint64_t CombatAcquireObject_SaveGame(uint64_t, uint64_t);

uint64_t CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_SaveGame(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>((static_cast<uint64_t>(value1) + value2));
    CombatObjectT_Save_CombatObject(arg3, value3);
    return CombatAcquireObject_SaveGame((static_cast<uint64_t>(value1) + value2) + 0x10, arg3);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_SaveGame

// @f4 0x1410d8f60
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_SaveGame {
// Combat object save: writes the packed object state into a save buffer.
extern "C" void CombatObjectT_Save_CombatObject(void* apSaveBuffer, unsigned __int64 aObject);
// CombatAcquireObject::SaveGame  // src: PDB 1.10.155
extern "C" void CombatAcquireObject_SaveGame(void* apObject, void* apSaveBuffer);
// AITimer::SaveGame  // src: PDB 1.10.155
extern "C" void AITimer_SaveGame(void* apTimer, void* apSaveBuffer);

// Combat behavior thread: script stack used by the behavior tree nodes.
struct CombatBehaviorThread
{
    unsigned char* pBuffer;         // 0x00
    char pad[0x120 - sizeof(void*)];
    unsigned int uiStackPosition;   // 0x120
};

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::SaveGame  // src: PDB 1.10.155
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_SaveGame(void*, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    unsigned char* pNodeData = &apThread->pBuffer[apThread->uiStackPosition];

    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *(unsigned __int64*)pNodeData);
    CombatAcquireObject_SaveGame(pNodeData + 8, apSaveGameBuffer);
    AITimer_SaveGame(pNodeData + 0x40, apSaveGameBuffer);
    AITimer_SaveGame(pNodeData + 0x38, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_SaveGame

// @f4 0x1410d8fb0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_SaveGame {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorFindObject_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorFindObject_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_SaveGame

// @f4 0x1410d8fd0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_SaveGame {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorFollowPath_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorFollowPath_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_SaveGame

// @f4 0x1410d8ff0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_SaveGame {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void AITimer_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    AITimer_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_SaveGame

// @f4 0x1410d9010
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextAcquireObject {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextAcquireObject(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(stream, stream->position - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextAcquireObject

// @f4 0x1410d90d0
namespace ns_CombatBehaviorContextAcquireObject_SetObject {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x10];
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Arg1 k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

struct Member8_Object
{
	char data[0x10];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

void BGSObjectInstance_operator_assign(void*, void*);

void CombatBehaviorContextAcquireObject_SetObject(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	BGSObjectInstance_operator_assign(&apThis->k8, &apArg1->k8);
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	unsigned int v0 = apArg1->u28;
	apThis->u28 = v0;
}
}   // namespace ns_CombatBehaviorContextAcquireObject_SetObject

// @f4 0x1410d9130
namespace ns_CombatBehaviorContextAcquireObject_SetSecondaryObject {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x10];
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Arg1 k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

struct Member38_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
};

void BGSObjectInstance_operator_assign(void*, void*);

void CombatBehaviorContextAcquireObject_SetSecondaryObject(Object* apThis, Arg1* apArg1)
{
	apThis->u30 = apArg1->u0;
	BGSObjectInstance_operator_assign(&apThis->k38, &apArg1->k8);
	apThis->u48 = apArg1->u18;
	apThis->u4c = apArg1->u1c;
	apThis->u50 = apArg1->u20;
	apThis->u54 = apArg1->u24;
	unsigned int v0 = apArg1->u28;
	apThis->u58 = v0;
}
}   // namespace ns_CombatBehaviorContextAcquireObject_SetSecondaryObject

// @f4 0x1410d93f0
namespace ns_BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_Swap {
struct Entry {
    uint8_t unk00[0x68];
};

struct EntryArray {
    Entry* data;
};

void BSTArrayInternal_SwapElements(void* dest, void* src, void* temp, uint32_t itemSize);

void BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_Swap(EntryArray* array, uint32_t index, uint32_t otherIndex)
{
    Entry temp;
    Entry* data = array->data;
    BSTArrayInternal_SwapElements(&data[index], &data[otherIndex], &temp, sizeof(Entry));
}
}   // namespace ns_BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_Swap

// @f4 0x1410d9430
namespace ns_BSTArrayInternal_SwapItems_CombatBehaviorFindObject_ObjectData_104_Swap {
void BSTArrayInternal_SwapElements(void* a, void* b, void* buffer, uint32_t size);

void BSTArrayInternal_SwapItems_CombatBehaviorFindObject_ObjectData_104_Swap(void* a, void* b)
{
    uint8_t buffer[0x68];
    BSTArrayInternal_SwapElements(a, b, buffer, sizeof(buffer));
}
}   // namespace ns_BSTArrayInternal_SwapItems_CombatBehaviorFindObject_ObjectData_104_Swap

// @f4 0x1410d9450
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAcquireFurniture_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Update(BehaviorThread* thread)
{
    CombatBehaviorAcquireFurniture_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Update

// @f4 0x1410d9460
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAcquireItem_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Update(BehaviorThread* thread)
{
    CombatBehaviorAcquireItem_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Update

// @f4 0x1410d9470
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindObject_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Update(BehaviorThread* thread)
{
    CombatBehaviorFindObject_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Update

// @f4 0x1410d9480
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFollowPath_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Update(BehaviorThread* thread)
{
    CombatBehaviorFollowPath_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Update

// @f4 0x1410d9490
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorUseTurret_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Update(BehaviorThread* thread)
{
    CombatBehaviorUseTurret_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Update

// @f4 0x1410d94a0
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextAcquireObject {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;
unsigned char CombatBehaviorContextAcquireObject_CheckObject(void*, void*);
void CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail(void*);

void CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextAcquireObject(void* apArg1, void* apArg2, Object* apArg3)
{
    void* value = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = apArg2;
    if ((CombatBehaviorContextAcquireObject_CheckObject(apArg3, apArg3)) == 0 || (CombatBehaviorContextAcquireObject_CheckObject(apArg3, &apArg3->m30)) == 0)
    {
        CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail(apArg3);
    }
    CombatBehaviorController_pCurrentThread = value;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextAcquireObject

// @f4 0x1410d9510
namespace ns_CombatBehaviorTreeConditionalNode_Validate_AIProcess {
// CombatBehaviorTreeConditionalNode_Validate_AIProcess: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeConditionalNode_Validate_AIProcess(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_AIProcess

// @f4 0x1410d9520
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextAcquireObject {
// CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextAcquireObject: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextAcquireObject(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextAcquireObject

// @f4 0x1410d9530
namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextAcquireObject {
// CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextAcquireObject: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextAcquireObject(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextAcquireObject

// @f4 0x1410d9540
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Validate {
class CombatBehaviorAcquireFurniture;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Validate

// @f4 0x1410d9550
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Validate {
class CombatBehaviorAcquireItem;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Validate

// @f4 0x1410d9560
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Validate {
class CombatBehaviorFindObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Validate

// @f4 0x1410d9570
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Validate {
class CombatBehaviorFollowPath;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Validate

// @f4 0x1410d9580
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Validate {
class CombatBehaviorUseTurret;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Validate

// @f4 0x142abc550
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAcquire {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAcquire();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAcquire() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAcquire);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAcquire

// @f4 0x142abc580
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorAcquire {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorAcquire()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorAcquire

// @f4 0x142abc590
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAcquire {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAcquire();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAcquire()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAcquire);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAcquire

// @f4 0x142abc5a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAcquire {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAcquire();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAcquire()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAcquire);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAcquire

// @f4 0x142abc5b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorAcquire {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorAcquire();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorAcquire()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorAcquire);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorAcquire

// @f4 0x142abc5c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAcquire {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAcquire();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAcquire()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAcquire);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAcquire

// @f4 0x142abc5d0
namespace ns_init_AcquireObjectTimerKey {
extern char str_AcquireObjectTimer;

struct KeyObject {
    void* vtable;
};

extern KeyObject AcquireObjectTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_AcquireObjectTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_AcquireObjectTimerKey() {
    CombatBlackboardMemberBase_ctor(&AcquireObjectTimerKey, &str_AcquireObjectTimer);
    AcquireObjectTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &AcquireObjectTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_AcquireObjectTimerKey);
}
}   // namespace ns_init_AcquireObjectTimerKey

// @f4 0x142abc650
namespace ns_init_AcquireObjectTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeAcquireObject {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeAcquireObject AcquireObjectTree;
// vtable of CombatBehaviorTreeAcquireObject (src: RTTI)
extern const void* const CombatBehaviorTreeAcquireObject_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_AcquireObjectTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "AcquireObject": dynamic initializer of the global CombatBehaviorTreeAcquireObject
void InitCombatBehaviorTreeAcquireObject()
{
    CombatBehaviorTree_ctor(&AcquireObjectTree, "AcquireObject");
    AcquireObjectTree.vtable = CombatBehaviorTreeAcquireObject_vftable;
    atexit_atonexit(atexit_AcquireObjectTree);
}
}   // namespace ns_init_AcquireObjectTree

// @f4 0x142abc690
namespace ns_init_DEG_15_CombatBehaviorAcquire {
extern float DEG_1_CombatBehaviorAcquire;
extern float DEG_15_CombatBehaviorAcquire;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorAcquire()
{
    DEG_15_CombatBehaviorAcquire = DEG_1_CombatBehaviorAcquire * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorAcquire

// @f4 0x142abc6b0
namespace ns_init_DEG_1_CombatBehaviorAcquire {
extern float DEG_TO_RAD_CombatBehaviorAcquire;
extern float DEG_1_CombatBehaviorAcquire;

void init_DEG_1_CombatBehaviorAcquire()
{
    DEG_1_CombatBehaviorAcquire = DEG_TO_RAD_CombatBehaviorAcquire;
}
}   // namespace ns_init_DEG_1_CombatBehaviorAcquire

// @f4 0x142abc6d0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorAcquire {
extern unsigned char EmptyIdentifierSC_CombatBehaviorAcquire[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorAcquire()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorAcquire, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorAcquire

// @f4 0x142abc6e0
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorAcquire {
extern float fHk2BSScaleSC_CombatBehaviorAcquire;
extern float fBS2HkScaleSC_CombatBehaviorAcquire;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorAcquire()
{
    fBS2HkScaleSC_CombatBehaviorAcquire = 1.0f / fHk2BSScaleSC_CombatBehaviorAcquire;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorAcquire

// @f4 0x142abc700
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorAcquire {
extern float DEG_15_CombatBehaviorAcquire;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorAcquire;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorAcquire()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorAcquire = DEG_15_CombatBehaviorAcquire;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorAcquire

// @f4 0x142abc720
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorAcquire {
extern float DEG_15_CombatBehaviorAcquire;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorAcquire;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorAcquire()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorAcquire = DEG_15_CombatBehaviorAcquire;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorAcquire

// @f4 0x142abc740
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorAcquire {
extern float DEG_1_CombatBehaviorAcquire;
extern float fSmallAngleS_CombatBehaviorAcquire;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorAcquire()
{
    fSmallAngleS_CombatBehaviorAcquire = DEG_1_CombatBehaviorAcquire;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorAcquire

// @f4 0x142abc760
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorAcquire {
extern float DEG_1_CombatBehaviorAcquire;
extern float fSmallAngleSpeedS_CombatBehaviorAcquire;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorAcquire()
{
    fSmallAngleSpeedS_CombatBehaviorAcquire = DEG_1_CombatBehaviorAcquire;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorAcquire

// @f4 0x142abc780
namespace ns_init_registerCombatAcquireSearchDebugData {
struct GlobalObject;
extern GlobalObject registerCombatAcquireSearchDebugData;
void AutoRegisterCombatObject_CombatAcquireSearchDebugData_ctor(GlobalObject* object);
void atexit_registerCombatAcquireSearchDebugData();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatAcquireSearchDebugData()
{
    AutoRegisterCombatObject_CombatAcquireSearchDebugData_ctor(&registerCombatAcquireSearchDebugData);
    return atexit_atonexit(atexit_registerCombatAcquireSearchDebugData);
}
}   // namespace ns_init_registerCombatAcquireSearchDebugData

// @f4 0x142abc7a0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorAcquire {
extern float fBS2HkScaleSC_CombatBehaviorAcquire;
extern float vBS2HkScaleSC_CombatBehaviorAcquire;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorAcquire;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorAcquire;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorAcquire()
{
	vBS2HkScaleSC_CombatBehaviorAcquire = fBS2HkScaleSC_CombatBehaviorAcquire;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorAcquire = fBS2HkScaleSC_CombatBehaviorAcquire;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorAcquire = fBS2HkScaleSC_CombatBehaviorAcquire;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorAcquire

// @f4 0x142abc7d0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorAcquire {
extern float fHk2BSScaleSC_CombatBehaviorAcquire;
extern float vHk2BSScaleSC_CombatBehaviorAcquire;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorAcquire;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorAcquire;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorAcquire()
{
	vHk2BSScaleSC_CombatBehaviorAcquire = fHk2BSScaleSC_CombatBehaviorAcquire;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorAcquire = fHk2BSScaleSC_CombatBehaviorAcquire;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorAcquire = fHk2BSScaleSC_CombatBehaviorAcquire;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorAcquire

// @f4 0x142beb790
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAcquire {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAcquire

// @f4 0x142beb7f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAcquire {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAcquire()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAcquire

// @f4 0x142beb800
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAcquire {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAcquire()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAcquire

// @f4 0x142beb810
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorAcquire {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorAcquire()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorAcquire

// @f4 0x142beb820
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAcquire {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAcquire()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAcquire

// @f4 0x142beb830
namespace ns_atexit_AcquireObjectTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AcquireObjectTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_AcquireObjectTimerKey() { CombatBlackboardMemberBase_dtor(&AcquireObjectTimerKey); }
}   // namespace ns_atexit_AcquireObjectTimerKey

// @f4 0x142beb840
namespace ns_atexit_AcquireObjectTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AcquireObjectTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_AcquireObjectTree() { CombatBehaviorTree_dtor(&AcquireObjectTree); }
}   // namespace ns_atexit_AcquireObjectTree

// @f4 0x142beb850
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject, 0, BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject

// @f4 0x142beb8b0
namespace ns_atexit_registerCombatAcquireSearchDebugData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatAcquireSearchDebugData;

void atexit_registerCombatAcquireSearchDebugData()
{
    registerCombatAcquireSearchDebugData = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatAcquireSearchDebugData

// @f4 0x142beb8c0
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_AIProcess {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_AIProcess;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_AIProcess() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_AIProcess); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_AIProcess

// @f4 0x142beb8d0
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject

// @f4 0x142beb8e0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture

// @f4 0x142beb8f0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem

// @f4 0x142beb900
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject

// @f4 0x142beb910
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath

// @f4 0x142beb920
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret
