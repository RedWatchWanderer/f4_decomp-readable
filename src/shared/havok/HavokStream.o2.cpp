// Functions of shared/havok/HavokStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140633160
namespace ns_lambda_3763db3e_ctor_HavokStream {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_HavokStream(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_HavokStream

// @f4 0x140633180
namespace ns_lambda_3763db3e_operator_call_HavokStream {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_HavokStream(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_HavokStream(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_HavokStream

// @f4 0x1406331c0
namespace ns_lambda_3917b636_ctor_HavokStream {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor_HavokStream(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_3917b636_ctor_HavokStream

// @f4 0x1406331d0
namespace ns_lambda_3917b636_operator_call_HavokStream {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_HavokStream(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_HavokStream

// @f4 0x140633220
namespace ns_lambda_4b841932_operator_call_HavokStream {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_4b841932_operator_call_HavokStream(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_HavokStream

// @f4 0x1406333f0
namespace ns_HavokSystem_Kill {
// The global object.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_66;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct ObjectVtbl
{
    void (*m_pfn0)(void* aSelf, int aFlag);  // 0x00
};

// The object.  src: reasoned name
struct Object
{
    ObjectVtbl* m_pVtbl;  // 0x00
};

// Resets the input state.  src: reasoned name
extern "C" void AIProcess_ReleaseDefaultPoseBoundShape();

// Finalises the shutdown.  src: reasoned name
extern "C" void BSHavok_KillSDM();

// Releases the global object and finalises.
// src: reasoned name
void HavokSystem_Kill()
{
    Object* obj = (Object*)BSTSingletonSDMBase_pinstanceS_66;
    if (obj != NULL)
    {
        obj->m_pVtbl->m_pfn0(obj, 0);
        BSTSingletonSDMBase_pinstanceS_66 = NULL;
    }

    AIProcess_ReleaseDefaultPoseBoundShape();
    BSHavok_KillSDM();
}
}   // namespace ns_HavokSystem_Kill

// @f4 0x140633430
namespace ns_HavokSystem_SetupEventSinks {
// Does nothing (an empty override or callback).
void HavokSystem_SetupEventSinks()
{
}
}   // namespace ns_HavokSystem_SetupEventSinks

// @f4 0x140633440
namespace ns_HavokSystem_ApplyINISettings {
// Does nothing (an empty override or callback).
void HavokSystem_ApplyINISettings()
{
}
}   // namespace ns_HavokSystem_ApplyINISettings

// @f4 0x140633450
namespace ns_HavokSystem_ApplyEditorData {
class BGSCollisionLayer;

struct CollisionLayerArray
{
    BGSCollisionLayer** begin() { return uiSize ? ppData : 0; }
    BGSCollisionLayer** end() { return uiSize ? ppData + uiSize : 0; }

    BGSCollisionLayer** ppData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
};

class TESDataHandler
{
public:
    uint8_t pad00[0xd28];
    CollisionLayerArray CollisionLayerA;
};

class bhkCollisionFilter
{
public:
    uint8_t pad00[0x3a0];
    uint64_t ullTriggerMask;
    void* pSensorMask;
};

extern float fJumpMoveBase_uValue_str;
extern float fJumpMoveMult_uValue_str;
extern float fJumpFallVelocityMin_uValue_str;
extern float bhkCharacterController_fJumpMoveBase;
extern float bhkCharacterController_fJumpMoveMult;
extern float bhkCharacterController_fJumpFallVelocityMin;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_53;

struct ApplyEditorDataFunctor
{
    uint64_t ullTriggerMask;
    void* pSensorMask;
};

int HavokSystem_ApplyEditorDataFunctor_operator_call(ApplyEditorDataFunctor* apFunctor, BGSCollisionLayer* apLayer);

namespace HavokSystem
{
    // src: PC_PDB_2019 0x140633450
    void ApplyEditorData()
    {
        ApplyEditorDataFunctor func;
        func.ullTriggerMask = 0;
        func.pSensorMask = 0;

        bhkCharacterController_fJumpMoveBase = fJumpMoveBase_uValue_str;
        bhkCharacterController_fJumpMoveMult = fJumpMoveMult_uValue_str;
        bhkCharacterController_fJumpFallVelocityMin = fJumpFallVelocityMin_uValue_str;

        CollisionLayerArray& rLayers = BSTSingletonSDMBase_pinstanceS_17->CollisionLayerA;
        BGSCollisionLayer** pIter = 0;
        if (rLayers.uiSize != 0)
            pIter = rLayers.ppData;
        BGSCollisionLayer** pEnd = (rLayers.uiSize == 0) ? 0 : rLayers.ppData + rLayers.uiSize;
        if (pIter != pEnd)
        {
            do
            {
                if (*pIter && !HavokSystem_ApplyEditorDataFunctor_operator_call(&func, *pIter))
                    break;
                ++pIter;
            } while (pIter != pEnd);
            BSTSingletonSDMBase_pinstanceS_53->ullTriggerMask = func.ullTriggerMask;
            BSTSingletonSDMBase_pinstanceS_53->pSensorMask = func.pSensorMask;
        }
        else
        {
            BSTSingletonSDMBase_pinstanceS_53->ullTriggerMask = 0;
            BSTSingletonSDMBase_pinstanceS_53->pSensorMask = 0;
        }
    }
}
}   // namespace ns_HavokSystem_ApplyEditorData

// @f4 0x140633590
namespace ns_HavokSystem_HavokStackFunc {
uint64_t bhkMultithreadedSystem_QMaxNumHavokJobThreads(uint64_t);
uint64_t BSHavok_SetHavokStackSize(uint64_t, uint32_t, uint32_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_90;

void HavokSystem_HavokStackFunc(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_90;
    const uint64_t callResult1 = bhkMultithreadedSystem_QMaxNumHavokJobThreads(value1);
    if (!(arg2 >= static_cast<uint32_t>(callResult1))) {
        BSHavok_SetHavokStackSize(arg1, 0x32000, static_cast<uint32_t>(static_cast<uint64_t>(arg2) + 0x1));
        return;
    }
    return;
}
}   // namespace ns_HavokSystem_HavokStackFunc

// @f4 0x1406335e0
namespace ns_HavokStream_ConvertFileForTargetPlatform {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern void* BSStream_vftable;
extern int (*imp_strncpy_s)(char*, size_t, const char*, size_t);

struct RefObject
{
    virtual void unk00() = 0;
    virtual void Release() = 0;
    uint32_t refCount;
};

struct Stream
{
    void* vptr;
    uint32_t unk08;
    char name[64];
    uint8_t unk4c[0x40];
    char name2[64];
    uint8_t unkcc[0x294];
    RefObject** firstObject;
    uint8_t unk368[0x390];
    uint8_t* table;
    RefObject* root;
    uint8_t unk708[8];
};

void NiStream_ctor(Stream* stream);
bool BSStream_Load_char(Stream* stream, const char* path);
void NiStream_InsertObject(Stream* stream, RefObject* object);
int bhkStream_GetSaveTargetLayout();
void bhkStream_SetSaveTargetLayout(int layout);
bool BSStream_Save_char(Stream* stream, const char* path);
void BSTScatterTableBase_dtor_TESScriptFunctions_Console(void* table);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);
void NiStream_dtor(Stream* stream);
void BSTArrayHeapAllocator_dtor(void* memory);

static inline void DecRef(RefObject* object)
{
    long remaining = _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount));
    if (remaining == 0)
        object->Release();
}

bool HavokStream_ConvertFileForTargetPlatform(const char* source, const char* destination, int layout)
{
    Stream streamA;
    NiStream_ctor(&streamA);
    void* vtable = &BSStream_vftable;
    streamA.table = 0;
    streamA.root = 0;
    bool result = false;
    streamA.vptr = vtable;
    streamA.root = 0;

    if (destination != 0) {
        if (BSStream_Load_char(&streamA, source)) {
            RefObject* object = *streamA.firstObject;
            if (object != 0) {
                _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));

                Stream streamB;
                NiStream_ctor(&streamB);
                vtable = &BSStream_vftable;
                streamB.root = 0;
                streamB.table = 0;
                streamB.vptr = vtable;
                imp_strncpy_s(streamB.name, 64, streamA.name, 63);
                imp_strncpy_s(streamB.name2, 64, streamA.name2, 63);
                NiStream_InsertObject(&streamB, object);
                int previousLayout = bhkStream_GetSaveTargetLayout();
                bhkStream_SetSaveTargetLayout(layout);
                result = BSStream_Save_char(&streamB, destination);
                bhkStream_SetSaveTargetLayout(previousLayout);

                uint8_t* tableB = streamB.table;
                vtable = &BSStream_vftable;
                streamB.vptr = vtable;
                if (tableB != 0) {
                    BSTScatterTableBase_dtor_TESScriptFunctions_Console(tableB + 8);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, tableB, 0);
                }
                RefObject* rootB = streamB.root;
                streamB.table = 0;
                if (rootB != 0)
                    DecRef(rootB);
                NiStream_dtor(&streamB);

                DecRef(object);
            }
        }
    }

    uint8_t* tableA = streamA.table;
    RefObject* rootA = streamA.root;
    streamA.vptr = vtable;
    if (tableA != 0) {
        BSTScatterTableBase_dtor_TESScriptFunctions_Console(tableA + 8);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, tableA, 0);
    }
    rootA = streamA.root;
    streamA.table = 0;
    if (rootA != 0)
        DecRef(rootA);
    NiStream_dtor(&streamA);
    return result;
}
}   // namespace ns_HavokStream_ConvertFileForTargetPlatform

// @f4 0x140633860
namespace ns_HavokFileStreambufReader_dtor {
class DispatchInterface_2a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char HavokFileStreambufReader_vftable[];
extern unsigned char hkBaseObject_vftable[];

uint64_t HavokFileStreambufReader_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(HavokFileStreambufReader_vftable);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value2 == 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
        return reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    if (value3 == 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
        return reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
    }
    reinterpret_cast<DispatchInterface_2a*>(value2)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
    return reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
}
}   // namespace ns_HavokFileStreambufReader_dtor

// @f4 0x1406338b0
namespace ns_HavokFileStreambufReader_read {
class DispatchInterface_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, int64_t) = 0;
};

uint64_t HavokFileStreambufReader_read(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_13*>(value1)->Invoke(arg2, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))));
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace ns_HavokFileStreambufReader_read

// @f4 0x1406338e0
namespace ns_HavokFileStreambufReader_seek {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(int64_t index, int value);
};

struct ObjectHolder
{
    uint8_t unknown000[0x10];
    VirtualObject* object;
};

int* HavokFileStreambufReader_seek(ObjectHolder* holder, int* result, int index, int value)
{
    VirtualObject* object = holder->object;
    *result = 1;
    if (object != NULL)
    {
        object->unknown038(index, value);
        *result = 0;
    }
    return result;
}
}   // namespace ns_HavokFileStreambufReader_seek

// @f4 0x140633920
namespace ns_HavokFileStreambufReader_tell {
struct BSFileStream {
    char pad00[0x60];
    int bufferedPos;
    char pad64[0x11C];
    int filePos;
};

struct HavokFileStreambufReader {
    char pad00[0x10];
    BSFileStream* stream;
};

int HavokFileStreambufReader_tell(HavokFileStreambufReader* self) {
    BSFileStream* stream = self->stream;
    if (stream) {
        int pos = stream->bufferedPos;
        return pos == -1 ? stream->filePos : pos;
    }
    return 0;
}
}   // namespace ns_HavokFileStreambufReader_tell

// @f4 0x140633950
namespace ns_HavokFileStreambufReader_isOk {
struct ObjectState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t state;
};

uint8_t* HavokFileStreambufReader_isOk(const ObjectState* object, uint8_t* output)
{
    if (object->state != 0) {
        *output = (uint8_t)((const uint8_t*)object->state)[0x4c];
    } else {
        *output = 0;
    }
    return output;
}
}   // namespace ns_HavokFileStreambufReader_isOk

// @f4 0x140633970
namespace ns_HavokFileStreambufReader_sysGetFileSize {
struct VirtualInterface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual int unknown058();
};

struct Object
{
    uint8_t unknown000[0x10];
    VirtualInterface* object;
};

int HavokFileStreambufReader_sysGetFileSize(Object* outer)
{
    VirtualInterface* object = outer->object;
    if (object != nullptr)
        return object->unknown058();
    return -1;
}
}   // namespace ns_HavokFileStreambufReader_sysGetFileSize

// @f4 0x140633990
namespace ns_HavokFileStreambufWriter_ctor {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned char u18;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* HavokFileStreambufWriter_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BSFile_ctor_char_NiFile_OpenMode_u_int64_bool(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned char);

Object* HavokFileStreambufWriter_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = 0xffff0001;
	apThis->u18 = 1;
	apThis->pVtable = HavokFileStreambufWriter_vftable;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x1b0, 0, false);
	if (r1)
	{
	unsigned __int64 r2 = BSFile_ctor_char_NiFile_OpenMode_u_int64_bool(r1, auiArg1, 1, 0x2800, 0);
	apThis->u10 = r2;
	return apThis;
	}
	apThis->u10 = 0;
	return apThis;
}
}   // namespace ns_HavokFileStreambufWriter_ctor

// @f4 0x140633a40
namespace ns_HavokFileStreambufWriter_dtor {
class DispatchInterface_2a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char HavokFileStreambufWriter_vftable[];
extern unsigned char hkBaseObject_vftable[];

uint64_t HavokFileStreambufWriter_dtor(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(HavokFileStreambufWriter_vftable);
    if (!(value1 == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value3 == 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            reinterpret_cast<DispatchInterface_2a*>(value3)->Invoke(1);
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
            return reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
        }
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
        return reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
    return reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
}
}   // namespace ns_HavokFileStreambufWriter_dtor

// @f4 0x140633aa0
namespace ns_HavokFileStreambufWriter_write {
class DispatchInterface_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, int64_t) = 0;
};

uint64_t HavokFileStreambufWriter_write(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_13*>(value1)->Invoke(arg2, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))));
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace ns_HavokFileStreambufWriter_write

// @f4 0x140633ad0
namespace ns_HavokFileStreambufWriter_flush {
// src: RTTI .?AVHavokFileStreambufWriter@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokFileStreambufWriter {
public:
    virtual void flush();  // vtable slot 6
};

// Does nothing in this class.
void HavokFileStreambufWriter::flush()
{
}
}   // namespace ns_HavokFileStreambufWriter_flush

// @f4 0x140633ae0
namespace ns_HavokFileStreambufWriter_seek {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(int64_t index, int value);
};

struct ObjectHolder
{
    uint8_t unknown000[0x10];
    VirtualObject* object;
};

int* HavokFileStreambufWriter_seek(ObjectHolder* holder, int* result, int index, int value)
{
    VirtualObject* object = holder->object;
    *result = 1;
    if (object != NULL)
    {
        object->unknown038(index, value);
        *result = 0;
    }
    return result;
}
}   // namespace ns_HavokFileStreambufWriter_seek

// @f4 0x140633b20
namespace ns_HavokFileStreambufWriter_tell {
// The stream state reached through the writer's +0x10 slot.  src: reasoned name
struct Inner
{
    uint8_t pad000[0x60];
    int32_t field60;    // +0x60
    uint8_t pad064[0x11c];
    int32_t field180;   // +0x180
};

// The writer holding the stream state.  src: reasoned name
struct Writer
{
    uint8_t pad000[0x10];
    Inner*  field10;    // +0x10
};

// Returns the stream's current position, or its stored position when unset.
// src: reasoned name
int32_t HavokFileStreambufWriter_tell(Writer* self)
{
    Inner* p = self->field10;
    if (p != NULL)
    {
        int32_t v = p->field60;
        if (v == -1)
            v = p->field180;
        return v;
    }
    return 0;
}
}   // namespace ns_HavokFileStreambufWriter_tell

// @f4 0x140633b50
namespace ns_HavokFileStreambufWriter_isOk {
struct ObjectState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t state;
};

uint8_t* HavokFileStreambufWriter_isOk(const ObjectState* object, uint8_t* output)
{
    if (object->state != 0) {
        *output = (uint8_t)((const uint8_t*)object->state)[0x4c];
    } else {
        *output = 0;
    }
    return output;
}
}   // namespace ns_HavokFileStreambufWriter_isOk

// @f4 0x140633b70
namespace ns_lambda_ddc36cac_ctor {
void* lambda_ddc36cac_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_lambda_ddc36cac_ctor

// @f4 0x140633b80
namespace ns_lambda_ddc36cac_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t lambda_ddc36cac_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_lambda_ddc36cac_operator_call

// @f4 0x140633bb0
namespace ns_lambda_07f928c4_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t lambda_07f928c4_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_lambda_07f928c4_operator_call

// @f4 0x140633f00
namespace ns_lambda_f5dbc928_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f5dbc928_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_f5dbc928_operator_call

// @f4 0x140633f80
namespace ns_lambda_197e5960_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_197e5960_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_197e5960_operator_call

// @f4 0x142b70250
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HavokStream {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HavokStream

// @f4 0x142b702b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream

// @f4 0x142b702c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_2

// @f4 0x142b702d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_3

// @f4 0x142b702e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_4

// @f4 0x142b702f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_5

// @f4 0x142b70300
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_6
