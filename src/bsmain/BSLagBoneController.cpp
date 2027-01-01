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
#include "shared/NiBinaryStream.h"
#include "types/BSLagBoneController.h"

// @f4 0x141cfe9e0  bsmain/BSLagBoneController.cpp:84
namespace ns_BSLagBoneController_LoadBinary {
extern __declspec(thread) uint32_t etMemContextS;

class NiStream;

class NiTimeController
{
public:
    virtual void LoadBinary(NiStream& arStream);
    uint8_t pad8[0x40];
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
    stream->Read(&fLinVelocity, 4);

    stream = ((NiStreamLocal*)&arStream)->stream;
    stream->Read(&fRotVelocity, 4);

    float minimum = 1.57f;
    fRotVelocity = fRotVelocity > minimum ? minimum : fRotVelocity;

    stream = ((NiStreamLocal*)&arStream)->stream;
    stream->Read(&fMaxDistance, 4);

    etMemContextS = saved.previousState;
}
}   // namespace ns_BSLagBoneController_LoadBinary

// @f4 0x141cfead0  bsmain/BSLagBoneController.cpp:101
namespace ns_BSLagBoneController_LinkObject {
void NiTimeController_LinkObject(void*);
void BSLagBoneController_SetTargetLocalData(void*);

void BSLagBoneController_LinkObject(void* apArg1)
{
    NiTimeController_LinkObject(apArg1);
    BSLagBoneController_SetTargetLocalData(apArg1);
}
}   // namespace ns_BSLagBoneController_LinkObject

// @f4 0x141cfeb00  bsmain/BSLagBoneController.cpp:115
void NiTimeController_RegisterStreamables();

void BSLagBoneController_RegisterStreamables(void)
{
    NiTimeController_RegisterStreamables();
}

// @f4 0x141cfeb10  bsmain/BSLagBoneController.cpp:124
// src: modding community (NiBinaryStream: DoRead is slot 5, DoWrite slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t DoWrite(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct NiStream {
    uint8_t unk000[0x398];
    PairBinaryStream* m_pkIstr;   // 398
    PairBinaryStream* m_pkOstr;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(NiStream& stream, T& value)
{
    PairBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    PairBinaryStream* output = stream.m_pkOstr;
    reinterpret_cast<NiBinaryStream*>(output)->Write(&value, sizeof(T));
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
    void* m_pkTarget;
    void* m_spNext;
    void* unk48;
    void* unk50;
    void* unk58;
    float LocalPosition_z;
    float fLinVelocity;  // 64
    float fRotVelocity;  // 68
    float fMaxDistance;  // 6C
};

void NiTimeController_SaveBinary(BSLagBoneControllerStreamView* object, NiStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSLagBoneController) and RTTI. Streams the base part, then
// 3 fields in the order the format keeps them.
void SaveBinary(BSLagBoneControllerStreamView* object, NiStream& stream)
{
    NiTimeController_SaveBinary(object, stream);
    PairSaveBinary(stream, object->fLinVelocity);
    PairSaveBinary(stream, object->fRotVelocity);
    PairSaveBinary(stream, object->fMaxDistance);
}

// @f4 0x141cfec90  bsmain/BSLagBoneController.cpp:36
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
    BSLagBoneController() : LocalRotation(NiQuaternion_IDENTITY)
    {
        LocalPosition[0] = NiPoint3_ZERO;
        LocalPosition[1] = NiPoint3_ZERO_y;
        LocalPosition[2] = NiPoint3_ZERO_z;
        fLinVelocity = 10.0f;
        fRotVelocity = 1.57f;
        fMaxDistance = -1.0f;
    }
    virtual void unk00();

    BSLagBoneController* BSLagBoneController_ctor();

    uint8_t      unk08[0x40];
    NiQuaternion LocalRotation;      // 0x48
    float        LocalPosition[3];   // 0x58
    float        fLinVelocity;    // 0x64
    float        fRotVelocity;       // 0x68
    float        fMaxDistance; // 0x6C
};

// Constructor.
BSLagBoneController* BSLagBoneController::BSLagBoneController_ctor()
{
    NiTimeController_ctor(this);
    this->BSLagBoneController::BSLagBoneController();
    return this;
}
}   // namespace ns_BSLagBoneController_ctor

// @f4 0x141cff2f0  bsmain/BSLagBoneController.cpp:202
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* GetRTTI();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* m_pkTarget;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool BSLagBoneController_TargetIsRequiredType(Object* object)
{
    Child* child = object->m_pkTarget;
    if (child == nullptr)
        return false;
    Node* node = child->GetRTTI();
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

// @f4 0x141cff340  bsmain/BSLagBoneController.cpp:212
namespace ns_BSLagBoneController_SetTarget {
void NiTimeController_SetTarget(void*);
void BSLagBoneController_SetTargetLocalData(void*);

void BSLagBoneController_SetTarget(void* apArg1)
{
    NiTimeController_SetTarget(apArg1);
    BSLagBoneController_SetTargetLocalData(apArg1);
}
}   // namespace ns_BSLagBoneController_SetTarget

// @f4 0x141cff440  bsmain/BSLagBoneController.cpp:165
// Same code as 0x14019c020 (matched). Original: CreateNS_BSLagBoneController::Create
void BSLagBoneController_CreateObject();

void CreateNS_BSLagBoneController_Create(void)
{
    BSLagBoneController_CreateObject();
}

// @f4 0x141cff460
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

// @f4 0x141cff4d0  bsmain/BSLagBoneController.h:48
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

// @f4 0x141cff4e0  bsmain/BSLagBoneController.h:66
// movss xmm0, dword ptr [rcx + 0x64]. // src: reasoned name

float BSLagBoneController_QLinVelocity(void* self, void* a2)
{
    return ((fields::BSLagBoneController *)self)->fLinVelocity;
}

// @f4 0x141cff4f0  bsmain/BSLagBoneController.h:69
// lea rax, [rcx + 0x58]. // src: reasoned name

void* BSLagBoneController_QLocalPosition(void* self)
{
    return (char*)self + 0x58;
}

// @f4 0x141cff500  bsmain/BSLagBoneController.h:70
// lea rax, [rcx + 0x48]. // src: reasoned name

void* BSLagBoneController_QLocalRotation(void* self)
{
    return (char*)self + 0x48;
}

// @f4 0x141cff510  bsmain/BSLagBoneController.h:72
// movss xmm0, dword ptr [rcx + 0x6c]. // src: reasoned name

float BSLagBoneController_QMaxDistance(void* self, void* a2)
{
    return ((fields::BSLagBoneController *)self)->fMaxDistance;
}

// @f4 0x141cff520  bsmain/BSLagBoneController.h:67
// movss xmm0, dword ptr [rcx + 0x68]. // src: reasoned name

float BSLagBoneController_QRotVelocity(void* self, void* a2)
{
    return ((fields::BSLagBoneController *)self)->fRotVelocity;
}

// @f4 0x141cff530  bsmain/BSLagBoneController.h:58
// movss dword ptr [rcx + 0x64], xmm1. // src: reasoned name

void BSLagBoneController_SetLinVelocity(void* self, float afVelocity)
{
    ((fields::BSLagBoneController *)self)->fLinVelocity = afVelocity;
}

// @f4 0x141cff540  bsmain/BSLagBoneController.h:61
// src: PDB 1.10.155 name BSLagBoneController::SetLocalPosition; description (ours): copies the observed fields in order.
void BSLagBoneController_SetLocalPosition(uint32_t* dest, const uint32_t* arPos) {
    BSLagBoneController* pThis = reinterpret_cast<BSLagBoneController*>(dest);
    reinterpret_cast<uint32_t&>(pThis->LocalPosition.x) = arPos[0];
    reinterpret_cast<uint32_t&>(pThis->LocalPosition.y) = arPos[1];
    reinterpret_cast<uint32_t&>(pThis->LocalPosition.z) = arPos[2];
}

// @f4 0x141cff560  bsmain/BSLagBoneController.h:62
// src: PDB 1.10.155 name BSLagBoneController::SetLocalRotation; description (ours): copies the observed fields in order.
void BSLagBoneController_SetLocalRotation(uint32_t* dest, const uint32_t* arRot) {
    fields::BSLagBoneController* pThis = reinterpret_cast<fields::BSLagBoneController*>(dest);
    reinterpret_cast<uint32_t&>(pThis->LocalRotation_m_fW) = arRot[0];
    reinterpret_cast<uint32_t&>(pThis->LocalRotation_m_fX) = arRot[1];
    reinterpret_cast<uint32_t&>(pThis->LocalRotation_m_fY) = arRot[2];
    reinterpret_cast<uint32_t&>(pThis->LocalRotation_m_fZ) = arRot[3];
}

// @f4 0x141cff580  bsmain/BSLagBoneController.h:64
// movss dword ptr [rcx + 0x6c], xmm1. // src: reasoned name

void BSLagBoneController_SetMaxDistance(void* self, float afMax)
{
    ((fields::BSLagBoneController *)self)->fMaxDistance = afMax;
}

// @f4 0x142af59e0  bsmain/BSLagBoneController.cpp:23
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
