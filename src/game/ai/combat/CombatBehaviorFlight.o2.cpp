// Functions of game/ai/combat/CombatBehaviorFlight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141151200
namespace ns_CombatBehaviorLand_SaveGame {
extern "C" void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* self, void* value);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct Writer {
    void* unk00;
    void* unk08;
    float unk10;
};

struct Buffer {
    uint64_t unk00;
    void* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void CombatBehaviorLand_SaveGame(Writer* self, Buffer* buffer)
{
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buffer, self->unk00);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buffer, self->unk08);
    float value = self->unk10;
    uint32_t newSize = buffer->size + 4;
    if (newSize > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    }
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(buffer->data) + buffer->size) = value;
    buffer->size = newSize;
}
}   // namespace ns_CombatBehaviorLand_SaveGame

// @f4 0x141151270
namespace ns_CombatBehaviorLand_LoadGame {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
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
    NiPointer() : m_pObject(0) {}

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

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatDisableActionController)
class CombatDisableActionController : public CombatObject {
};

// The base of every combat behavior action.  src: PC_PDB_2019 CombatBehaviorAction
class CombatBehaviorAction {
};

// A flight action that counts how many of its kind are running.  src: PC_PDB_2019 CombatBehaviorTrackedFlightAction
template <class T>
class CombatBehaviorTrackedFlightAction : public CombatBehaviorAction {
};

// Lands a flying actor.  src: PC_PDB_2019 CombatBehaviorLand
class CombatBehaviorLand : public CombatBehaviorTrackedFlightAction<CombatBehaviorLand> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatDisableActionController> spDisableActionController;
    float fDistance;
};

// Reads the path, the disable-action controller and the distance from a save game.  src: PC_PDB_2019 0x141151270
void CombatBehaviorLand::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spDisableActionController = static_cast<CombatDisableActionController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadDataEndian(&fDistance, 4, 4);
}
}   // namespace ns_CombatBehaviorLand_LoadGame

// @f4 0x141151310
namespace ns_CombatBehaviorLand_CheckDistance {
struct Cls {
    uint8_t unk00[0x10];
    float f10;
    uint8_t unk14[0xbc];
    __m128 v0d0;
};

extern "C" bool CombatBehaviorLand_CheckDistance(Cls* self, Cls* other, float* pos)
{
    float x = pos[0];
    float y = pos[1];
    float z = pos[2];
    __m128 p;
    p.m128_f32[0] = x;
    p.m128_f32[1] = y;
    p.m128_f32[2] = z;
    __m128 diff = _mm_sub_ps(other->v0d0, p);
    p.m128_f32[3] = 0.0f;
    float r2 = self->f10 * self->f10;
    float dx = diff.m128_f32[0];
    float dy = diff.m128_f32[1];
    float sum = dx * dx + dy * dy;
    return r2 > sum;
}
}   // namespace ns_CombatBehaviorLand_CheckDistance

// @f4 0x141151e90
namespace ns_CombatBehaviorPerchAttack_SaveGame {
struct SaveWriter;
struct ExtraData;

struct DeferredState
{
    ExtraData* originalExtraData;
    ExtraData* updatedExtraData;
    void* originalTransform;
    void* updatedTransform;
};

void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(SaveWriter* writer, ExtraData* extraData);
void AITimer_SaveGame(void** transform, SaveWriter* writer);

void CombatBehaviorPerchAttack_SaveGame(DeferredState* state, SaveWriter* writer)
{
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(writer, state->originalExtraData);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(writer, state->updatedExtraData);
    AITimer_SaveGame(&state->originalTransform, writer);
    return AITimer_SaveGame(&state->updatedTransform, writer);
}
}   // namespace ns_CombatBehaviorPerchAttack_SaveGame

// @f4 0x141151ee0
namespace ns_CombatBehaviorPerchAttack_LoadGame {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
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
    NiPointer() : m_pObject(0) {}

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

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatDisableActionController)
class CombatDisableActionController : public CombatObject {
};

// The base of every combat behavior action.  src: PC_PDB_2019 CombatBehaviorAction
class CombatBehaviorAction {
};

// A timer of the combat AI.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// Attacks from a perch.  src: PC_PDB_2019 CombatBehaviorPerchAttack
class CombatBehaviorPerchAttack : public CombatBehaviorAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatDisableActionController> spDisableActionController;
    AITimer WaitTimer;
    AITimer CheckTargetTimer;
};

// Reads the path, the disable-action controller and both timers from a save game.  src: PC_PDB_2019 0x141151ee0
void CombatBehaviorPerchAttack::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spDisableActionController = static_cast<CombatDisableActionController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    WaitTimer.LoadGame(apLoadGameBuffer);
    CheckTargetTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorPerchAttack_LoadGame

// @f4 0x141151f80
namespace ns_CombatBehaviorPerchAttack_CheckTargetAngle {
// CombatBehaviorPerchAttack_CheckTargetAngle: is the target within the allowed heading cone of the actor.

struct Vec3
{
    float x, y, z;
};

struct Actor
{
    char pad00[0xc8];
    float heading;          // 0xc8
    char pad0cc[4];
    __m128 position;        // 0xd0
};

float NiPoint3_GetZAngleFromVector(Vec3* v);
float GetAngleDelta_float_float(float a, float b);

extern float fCombatPerchMaxTargetAngle_uValue_str;
extern float DEG_1_CombatBehaviorFlight;

bool CombatBehaviorPerchAttack_CheckTargetAngle(void* context, Actor* actor, Actor* target)
{
    __m128 d = _mm_sub_ps(target->position, actor->position);
    Vec3 delta;
    delta.x = _mm_cvtss_f32(d);
    delta.y = _mm_cvtss_f32(_mm_shuffle_ps(d, d, 0x55));
    delta.z = _mm_cvtss_f32(_mm_shuffle_ps(d, d, 0xaa));
    float diff = GetAngleDelta_float_float(actor->heading, NiPoint3_GetZAngleFromVector(&delta));
    return (diff < 0.0f ? -diff : diff) < DEG_1_CombatBehaviorFlight * fCombatPerchMaxTargetAngle_uValue_str;
}
}   // namespace ns_CombatBehaviorPerchAttack_CheckTargetAngle
