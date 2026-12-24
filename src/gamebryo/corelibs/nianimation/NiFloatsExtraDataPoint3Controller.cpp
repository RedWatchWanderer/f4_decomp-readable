// Functions of gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <xmmintrin.h>
#include <type_traits>
#include <stdint.h>

// @f4 0x141c3aac0
namespace ns_NiFloatsExtraDataPoint3Controller_CopyMembers {
extern "C" {
    void NiExtraDataController_CopyMembers(void* param_rcx, void* param_rdx);
}

struct UnkObject {
    uint8_t unk00[0x60];
    uint32_t unk60;
};

void NiFloatsExtraDataPoint3Controller_CopyMembers(UnkObject* self, UnkObject* target) {
    NiExtraDataController_CopyMembers(self, target);
    uint32_t val = self->unk60;
    target->unk60 = val;
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_CopyMembers

// @f4 0x141c3aaf0
namespace ns_NiFloatsExtraDataPoint3Controller_LoadBinary {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 4-byte field at +0x60.  src: reasoned name
struct Record {
    char unknown000[0x60];
    uint32_t value;

    void NiFloatsExtraDataPoint3Controller_LoadBinary(File* file);
};

void NiExtraDataController_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiFloatsExtraDataPoint3Controller_LoadBinary(File* file)
{
    NiExtraDataController_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_LoadBinary

// @f4 0x141c3ab40
namespace ns_NiFloatsExtraDataPoint3Controller_LinkObject {
void NiExtraDataController_LinkObject();

void NiFloatsExtraDataPoint3Controller_LinkObject(void)
{
    NiExtraDataController_LinkObject();
    return;
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_LinkObject

// @f4 0x141c3ab50
namespace ns_NiFloatsExtraDataPoint3Controller_RegisterStreamables {
void NiExtraDataController_RegisterStreamables();

void NiFloatsExtraDataPoint3Controller_RegisterStreamables(void)
{
    NiExtraDataController_RegisterStreamables();
    return;
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_RegisterStreamables

// @f4 0x141c3ab60
namespace ns_NiFloatsExtraDataPoint3Controller_SaveBinary {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x60.  src: reasoned name
struct Record {
    char unknown000[0x60];
    uint32_t value;

    void NiFloatsExtraDataPoint3Controller_SaveBinary(File* file);
};

void NiExtraDataController_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiFloatsExtraDataPoint3Controller_SaveBinary(File* file)
{
    NiExtraDataController_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_SaveBinary

// @f4 0x141c3abb0
namespace ns_NiFloatsExtraDataPoint3Controller_IsEqual {
struct ComparedRecord;
bool NiExtraDataController_IsEqual(const ComparedRecord* a_left, const ComparedRecord* a_right);

// A record compared field by field: the base comparison, then the value at +0x60.
struct ComparedRecord
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_unk48;
	void* m_unk50;
	void* m_unk58;
	int m_unk60;

	unsigned char NiFloatsExtraDataPoint3Controller_IsEqual(const ComparedRecord* a_other) const;
};

// Equal when the base comparison holds and the values at +0x60 are the same.
unsigned char ComparedRecord::NiFloatsExtraDataPoint3Controller_IsEqual(const ComparedRecord* a_other) const
{
	if (!NiExtraDataController_IsEqual(this, a_other))
		return false;
	return m_unk60 == a_other->m_unk60;
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_IsEqual

// @f4 0x141c3abf0
namespace ns_NiFloatsExtraDataPoint3Controller_CreateObject {
struct MemoryManager;
struct FixedString
{
    const char* text;
};

struct FloatsExtraDataController
{
    const void* dispatch;
    std::aligned_storage<0x58, 8>::type controllerState;
    int32_t extraDataIndex;
    FixedString extraDataName;
};

extern const void* const NiFloatsExtraDataPoint3Controller_vftable[];
extern __declspec(thread) int32_t etMemContextS_2;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void NiExtraDataController_ctor_void(FloatsExtraDataController* controller);
void BSFixedString_ctor_void(FixedString* name);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t value)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = value;
    }

    void Leave()
    {
        etMemContextS_2 = previous;
    }
};

FloatsExtraDataController* NiFloatsExtraDataPoint3Controller_CreateObject()
{
    AllocationContext context;
    context.Enter(0x74);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    FloatsExtraDataController* controller = static_cast<FloatsExtraDataController*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(FloatsExtraDataController), 0, false));

    if (controller)
    {
        NiExtraDataController_ctor_void(controller);
        controller->dispatch = NiFloatsExtraDataPoint3Controller_vftable;
        controller->extraDataIndex = -1;
        BSFixedString_ctor_void(&controller->extraDataName);
        context.Leave();
        return controller;
    }
    context.Leave();
    return 0;
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_CreateObject

// @f4 0x141c3acb0
namespace ns_NiFloatsExtraDataPoint3Controller_ctor_BSFixedString_int {
struct Object;

struct Member68_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x58];
	unsigned int u60;
	char pad64[0x4];
	Member68_Object k68;
};

extern void* NiFloatsExtraDataPoint3Controller_vftable[];
void NiExtraDataController_ctor_BSFixedString();
void BSFixedString_ctor_void(void*);

Object* NiFloatsExtraDataPoint3Controller_ctor_BSFixedString_int(Object* apThis, void*, unsigned int auiArg2)
{
	NiExtraDataController_ctor_BSFixedString();
	apThis->u60 = (unsigned int)auiArg2;
	apThis->pVtable = NiFloatsExtraDataPoint3Controller_vftable;
	BSFixedString_ctor_void(&apThis->k68);
	return apThis;
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_ctor_BSFixedString_int

// @f4 0x141c3acf0
namespace ns_NiFloatsExtraDataPoint3Controller_dtor {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t NiExtraDataController_dtor(uint64_t);

extern unsigned char NiFloatsExtraDataPoint3Controller_vftable[];

uint64_t NiFloatsExtraDataPoint3Controller_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x68) - 0x68) = reinterpret_cast<uintptr_t>(NiFloatsExtraDataPoint3Controller_vftable);
    BSFixedString_dtor((arg1 + 0x68));
    return NiExtraDataController_dtor(arg1);
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_dtor

// @f4 0x141c3ad20
namespace ns_NiFloatsExtraDataPoint3Controller_Update {
// Slot 42 of the NiFloatsExtraDataPoint3Controller vtable (src: RTTI). The controller
// refreshes the float value it drives and writes the resulting point into a point array.

extern float NiInterpController_INVALID_TIME;

struct TargetObject {
    void** vtable;
};

struct Point3 {
    float x;
    float y;
    float z;
};

struct PointArray {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t count;
    uint32_t unk1c;
    float* data;
};

struct Controller {
    void* vtable;
    void* unk08;
    uint16_t flags;
    uint16_t unk12;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    float unk28;
    uint32_t unk2c;
    float value;
    uint32_t unk34;
    void* unk38;
    uint32_t unk40;
    uint32_t unk44;
    TargetObject* target;
    uint32_t unk50;
    uint32_t unk54;
    PointArray* points;
    uint32_t index;
};

bool NiTimeController_DontDoUpdate(Controller* self, float value);
bool NiFloatsExtraData_SetValue(PointArray* points, uint32_t index, float value);

typedef bool (*IsReadyFn)(TargetObject*);
typedef bool (*GetPointFn)(TargetObject*, float, void*, Point3*);

void NiFloatsExtraDataPoint3Controller_Update(Controller* self, float* newValue)
{
    bool valueSet = (self->flags >> 5) & 1;

    if (valueSet) {
        self->value = NiInterpController_INVALID_TIME;
    } else if (NiTimeController_DontDoUpdate(self, *newValue)) {
        if (!self->target)
            return;
        if (!((IsReadyFn)self->target->vtable[0x1c8 / 8])(self->target))
            return;
    }

    if (!self->target)
        return;

    Point3 point;
    if (!((GetPointFn)self->target->vtable[0x150 / 8])(self->target, self->value, self->unk38, &point))
        return;

    PointArray* points = self->points;
    if (points) {
        NiFloatsExtraData_SetValue(points, self->index, point.x);
        NiFloatsExtraData_SetValue(points, self->index + 1, point.y);
        NiFloatsExtraData_SetValue(points, self->index + 2, point.z);
    }
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_Update

// @f4 0x141c3adf0
namespace ns_NiFloatsExtraDataPoint3Controller_CreatePoseInterpolator {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiPoint3Interpolator;
class NiFloatsExtraData;
float NiFloatsExtraData_GetValue(NiFloatsExtraData* data, uint32_t index);   // the float at that index

// src: Gamebryo (NiPoint3)
struct NiPoint3Value {
    float x;
    float y;
    float z;

    NiPoint3Value(float px, float py, float pz) throw() : x(px), y(py), z(pz) {}
};

NiPoint3Interpolator* NiPoint3Interpolator_ctor_NiPoint3(void* memory, const NiPoint3Value& value);   // NiPoint3Interpolator's constructor; returns it

// src: RTTI (.?AVNiFloatsExtraDataPoint3Controller@@); the fields this function reads
struct NiFloatsExtraDataPoint3ControllerView {
    uint8_t unk00[0x58];
    NiFloatsExtraData* data;   // 58
    uint32_t index;            // 60 (the first of three floats)
};

// src: RTTI (slot 58 of NiFloatsExtraDataPoint3Controller's vtable) and Gamebryo (CreatePoseInterpolator): a new
// point interpolator on the engine heap holding the three controlled floats.
NiPoint3Interpolator* CreatePoseInterpolator(NiFloatsExtraDataPoint3ControllerView* controller)
{
    NiFloatsExtraData* data = controller->data;
    float z = NiFloatsExtraData_GetValue(data, controller->index + 2);
    float y = NiFloatsExtraData_GetValue(data, controller->index + 1);
    float x = NiFloatsExtraData_GetValue(data, controller->index);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (memory) {
        return NiPoint3Interpolator_ctor_NiPoint3(memory, NiPoint3Value(x, y, z));
    }
    return 0;
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_CreatePoseInterpolator

// @f4 0x141c3aec0
namespace ns_NiFloatsExtraDataPoint3Controller_SynchronizePoseInterpolator {
// src: modding community (Gamebryo NiRTTI: name, then the base class's RTTI)
struct ColorControllerRTTI {
    const char* name;                  // 00
    const ColorControllerRTTI* base;   // 08
};

extern ColorControllerRTTI NiPoint3Interpolator_ms_RTTI;  // NiPoint3Interpolator::ms_RTTI (the class the interpolator must derive from)

// src: modding community (Gamebryo NiObject: GetRTTI is vtable slot 2)
class ColorControllerObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const ColorControllerRTTI* GetRTTI();  // slot 2
};

// src: reasoned layout: NiFloatsExtraData (an array of floats)
struct FloatsExtraDataView;

// src: RTTI (.?AVNiFloatsExtraDataController@@); fields from this function, names from the modding community
struct FloatsExtraDataControllerView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    FloatsExtraDataView* extraData;  // 58
    int floatsExtraDataIndex;        // 60
};

// src: modding community (Gamebryo NiIsKindOf, inlined)
inline bool IsKindOf(const ColorControllerRTTI* rtti, ColorControllerObject* object)
{
    if (!object) {
        return false;
    }
    for (const ColorControllerRTTI* r = object->GetRTTI(); r; r = r->base) {
        if (r == rtti) {
            return true;
        }
    }
    return false;
}

float NiFloatsExtraData_GetValue(FloatsExtraDataView* data, int index);           // NiFloatsExtraData::GetValue (modding-community name)
// src: Gamebryo (NiPoint3)
struct Point3PoseValue {
    float x;
    float y;
    float z;

    Point3PoseValue(float px, float py, float pz) throw() : x(px), y(py), z(pz) {}
};

void NiPoint3Interpolator_SetPoseValue(ColorControllerObject* interpolator, const Point3PoseValue& value);  // NiPoint3Interpolator::SetPoseValue (modding-community name)

// src: modding community (NiInterpController slot 59, overridden by NiFloatsExtraDataPoint3Controller) and RTTI. Gives
// the interpolator (when it is a NiPoint3Interpolator) the three controlled floats as its pose value.
void NiFloatsExtraDataPoint3Controller_SynchronizePoseInterpolator(FloatsExtraDataControllerView* controller, ColorControllerObject* interpolator)
{
    ColorControllerObject* target;
    if (!interpolator) {
        target = 0;
    } else {
        bool kind = IsKindOf(&NiPoint3Interpolator_ms_RTTI, interpolator);
        target = kind ? interpolator : 0;
    }
    FloatsExtraDataView* data = controller->extraData;
    float z = NiFloatsExtraData_GetValue(data, controller->floatsExtraDataIndex + 2);
    float y = NiFloatsExtraData_GetValue(data, controller->floatsExtraDataIndex + 1);
    float x = NiFloatsExtraData_GetValue(data, controller->floatsExtraDataIndex);
    NiPoint3Interpolator_SetPoseValue(target, Point3PoseValue(x, y, z));
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_SynchronizePoseInterpolator

// @f4 0x141c3af90
namespace ns_NiFloatsExtraDataPoint3Controller_CreateBlendInterpolator {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct Controller
{
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    char data[0x58];
};

Controller* NiBlendPoint3Interpolator_ctor(void* memory, uint8_t flag, float value, uint8_t other);

Controller* NiFloatsExtraDataPoint3Controller_CreateBlendInterpolator(void* self, void* unused, uint8_t flag, void* unused2, float value, uint8_t other)
{
    void* memory = new Controller;
    if (memory)
        return NiBlendPoint3Interpolator_ctor(memory, flag, value, other);
    return 0;
}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_CreateBlendInterpolator
