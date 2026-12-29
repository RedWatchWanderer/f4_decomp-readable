// Functions of bsmain/BSLagBoneController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include <new>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include "shared/NiQuaternion.h"
#include "fields/BSLagBoneController.h"

// @f4 0x141cfe9e0
namespace ns_BSLagBoneController_LoadBinary {
extern const float real_3fc8f5c3;
extern __declspec(thread) uint32_t etMemContextS;

class NiStream;

class NiTimeController
{
public:
    virtual void LoadBinary(NiStream& arStream);
    uint8_t pad8[0x40];
};

class NiBinaryStream
{
public:
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual uint64_t Read(void* buffer, uint32_t size);

    uint64_t unk08;
};

struct NiStreamLocal
{
    uint8_t pad0[0x398];
    NiBinaryStream* stream;
};

class BSLagBoneController : public NiTimeController
{
public:
    virtual void LoadBinary(NiStream& arStream);

    uint8_t pad48[0x1c];
    float fLinVelocity;
    float fRotVelocity;
    float fMaxDistance;
};

// src: PC_PDB_2019 0x141cfe9e0
void BSLagBoneController::LoadBinary(NiStream& arStream)
{
    struct SavedContext { uint32_t previousState; };
    SavedContext saved;
    saved.previousState = etMemContextS;
    etMemContextS = 0x74;

    NiTimeController::LoadBinary(arStream);

    NiBinaryStream* stream = ((NiStreamLocal*)&arStream)->stream;
    stream->unk08 += stream->Read(&fLinVelocity, 4);

    stream = ((NiStreamLocal*)&arStream)->stream;
    stream->unk08 += stream->Read(&fRotVelocity, 4);

    float minimum = real_3fc8f5c3;
    fRotVelocity = fRotVelocity > minimum ? minimum : fRotVelocity;

    stream = ((NiStreamLocal*)&arStream)->stream;
    stream->unk08 += stream->Read(&fMaxDistance, 4);

    etMemContextS = saved.previousState;
}
}   // namespace ns_BSLagBoneController_LoadBinary

// @f4 0x141cfead0
namespace ns_BSLagBoneController_LinkObject {
void NiTimeController_LinkObject(void*);
void BSLagBoneController_SetTargetLocalData(void*);

void BSLagBoneController_LinkObject(void* apArg1)
{
    NiTimeController_LinkObject(apArg1);
    BSLagBoneController_SetTargetLocalData(apArg1);
}
}   // namespace ns_BSLagBoneController_LinkObject

// @f4 0x141cfeb00
namespace ns_BSLagBoneController_RegisterStreamables {
void NiTimeController_RegisterStreamables();

void BSLagBoneController_RegisterStreamables(void)
{
    NiTimeController_RegisterStreamables();
    return;
}
}   // namespace ns_BSLagBoneController_RegisterStreamables

// @f4 0x141cfeb10
namespace ns_BSLagBoneController_SaveBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSLagBoneController@@); the fields this function streams
struct BSLagBoneControllerStreamView {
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
    void* unk58;
    uint32_t unk60;
    uint32_t value64;  // 64
    uint32_t value68;  // 68
    uint32_t value6C;  // 6C
};

void NiTimeController_SaveBinary(BSLagBoneControllerStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSLagBoneController) and RTTI. Streams the base part, then
// 3 fields in the order the format keeps them.
void SaveBinary(BSLagBoneControllerStreamView* object, PairStream& stream)
{
    NiTimeController_SaveBinary(object, stream);
    PairSaveBinary(stream, object->value64);
    PairSaveBinary(stream, object->value68);
    PairSaveBinary(stream, object->value6C);
}
}   // namespace ns_BSLagBoneController_SaveBinary

// @f4 0x141cfec90
namespace ns_BSLagBoneController_ctor {

extern NiQuaternion NiQuaternion_IDENTITY; // NiQuaternion::IDENTITY
extern float NiPoint3_ZERO;        // NiPoint3::ZERO
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

class BSLagBoneController;
void NiTimeController_ctor(BSLagBoneController* controller) throw(); // base class constructor (NiTimeController)

// src: RTTI
class BSLagBoneController
{
public:
    // The base class constructor has no name to call it by yet, so this constructor installs the vtable and members.
    BSLagBoneController() : lastRotation(NiQuaternion_IDENTITY)
    {
        lastPosition[0] = NiPoint3_ZERO;
        lastPosition[1] = NiPoint3_ZERO_y;
        lastPosition[2] = NiPoint3_ZERO_z;
        linearVelocity = 10.0f;
        maxDistance = 1.57f;
        rotationalVelocity = -1.0f;
    }
    virtual void unk00();

    BSLagBoneController* BSLagBoneController_ctor();

    uint8_t      unk08[0x40];
    NiQuaternion lastRotation;      // 0x48
    float        lastPosition[3];   // 0x58
    float        linearVelocity;    // 0x64
    float        maxDistance;       // 0x68
    float        rotationalVelocity; // 0x6C
};

// Constructor.
BSLagBoneController* BSLagBoneController::BSLagBoneController_ctor()
{
    NiTimeController_ctor(this);
    this->BSLagBoneController::BSLagBoneController();
    return this;
}
}   // namespace ns_BSLagBoneController_ctor

// @f4 0x141cff2f0
namespace ns_BSLagBoneController_TargetIsRequiredType {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool BSLagBoneController_TargetIsRequiredType(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiAVObject_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace ns_BSLagBoneController_TargetIsRequiredType

// @f4 0x141cff340
namespace ns_BSLagBoneController_SetTarget {
void NiTimeController_SetTarget(void*);
void BSLagBoneController_SetTargetLocalData(void*);

void BSLagBoneController_SetTarget(void* apArg1)
{
    NiTimeController_SetTarget(apArg1);
    BSLagBoneController_SetTargetLocalData(apArg1);
}
}   // namespace ns_BSLagBoneController_SetTarget

// @f4 0x141cff440
namespace ns_CreateNS_BSLagBoneController_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSLagBoneController_CreateObject();

void CreateNS_BSLagBoneController_Create(void)
{
    BSLagBoneController_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSLagBoneController_Create

// @f4 0x141cff460
namespace ns_BSLagBoneController_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiTimeController_dtor(void*, int);

void* BSLagBoneController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiTimeController_dtor(apArg1, apArg2);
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
}   // namespace ns_BSLagBoneController_scalar_deleting_dtor

// @f4 0x141cff4d0
namespace ns_BSLagBoneController_GetRTTI {
class NiRTTI;
class BSLagBoneController;
extern const NiRTTI BSLagBoneController_ms_RTTI;

// src: RTTI identifies the receiver of BSLagBoneController_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSLagBoneController_GetRTTI(const BSLagBoneController*)
{
    return &BSLagBoneController_ms_RTTI;
}
}   // namespace ns_BSLagBoneController_GetRTTI

// @f4 0x141cff4e0
namespace ns_BSLagBoneController_QLinVelocity {
// movss xmm0, dword ptr [rcx + 0x64]. // src: reasoned name

float BSLagBoneController_QLinVelocity(void* self, void* a2)
{
    return ((fields::BSLagBoneController *)self)->fLinVelocity;
}
}   // namespace ns_BSLagBoneController_QLinVelocity

// @f4 0x141cff4f0
namespace ns_BSLagBoneController_QLocalPosition {
// lea rax, [rcx + 0x58]. // src: reasoned name

void* BSLagBoneController_QLocalPosition(void* self)
{
    return (char*)self + 0x58;
}
}   // namespace ns_BSLagBoneController_QLocalPosition

// @f4 0x141cff500
namespace ns_BSLagBoneController_QLocalRotation {
// lea rax, [rcx + 0x48]. // src: reasoned name

void* BSLagBoneController_QLocalRotation(void* self)
{
    return (char*)self + 0x48;
}
}   // namespace ns_BSLagBoneController_QLocalRotation

// @f4 0x141cff510
namespace ns_BSLagBoneController_QMaxDistance {
// movss xmm0, dword ptr [rcx + 0x6c]. // src: reasoned name

float BSLagBoneController_QMaxDistance(void* self, void* a2)
{
    return ((fields::BSLagBoneController *)self)->fMaxDistance;
}
}   // namespace ns_BSLagBoneController_QMaxDistance

// @f4 0x141cff520
namespace ns_BSLagBoneController_QRotVelocity {
// movss xmm0, dword ptr [rcx + 0x68]. // src: reasoned name

float BSLagBoneController_QRotVelocity(void* self, void* a2)
{
    return ((fields::BSLagBoneController *)self)->fRotVelocity;
}
}   // namespace ns_BSLagBoneController_QRotVelocity

// @f4 0x141cff530
namespace ns_BSLagBoneController_SetLinVelocity {
// movss dword ptr [rcx + 0x64], xmm1. // src: reasoned name

void BSLagBoneController_SetLinVelocity(void* self, float afVelocity)
{
    ((fields::BSLagBoneController *)self)->fLinVelocity = afVelocity;
}
}   // namespace ns_BSLagBoneController_SetLinVelocity

// @f4 0x141cff540
namespace ns_BSLagBoneController_SetLocalPosition {
// src: REASONED copies the observed fields in order.
void CopyDword0To58And4To5CAnd8To60(uint32_t* dest, const uint32_t* src) {
    dest[22] = src[0];
    dest[23] = src[1];
    dest[24] = src[2];
}
}   // namespace ns_BSLagBoneController_SetLocalPosition

// @f4 0x141cff560
namespace ns_BSLagBoneController_SetLocalRotation {
// src: REASONED copies the observed fields in order.
void CopyDword0To48And4To4CAnd8To50AndCTo54(uint32_t* dest, const uint32_t* src) {
    dest[18] = src[0];
    dest[19] = src[1];
    dest[20] = src[2];
    dest[21] = src[3];
}
}   // namespace ns_BSLagBoneController_SetLocalRotation

// @f4 0x141cff580
namespace ns_BSLagBoneController_SetMaxDistance {
// movss dword ptr [rcx + 0x6c], xmm1. // src: reasoned name

void BSLagBoneController_SetMaxDistance(void* self, float afMax)
{
    ((fields::BSLagBoneController *)self)->fMaxDistance = afMax;
}
}   // namespace ns_BSLagBoneController_SetMaxDistance

// @f4 0x142af59e0
namespace ns_init_BSLagBoneController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLagBoneController_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLagBoneController type by name.  src: STRING "BSLagBoneController"
void init_BSLagBoneController_ms_RTTI()
{
    NiRTTI_ctor(&BSLagBoneController_ms_RTTI, "BSLagBoneController", &NiTimeController_ms_RTTI);
}
}   // namespace ns_init_BSLagBoneController_ms_RTTI
