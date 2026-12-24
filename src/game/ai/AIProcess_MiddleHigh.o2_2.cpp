// Functions of game/ai/AIProcess_MiddleHigh in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_AIProcess_MiddleHigh
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_AIProcess_MiddleHigh[64];

// @f4 0x140e79f30
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_AIProcess_SaveCharController {

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_AIProcess_MiddleHigh

class Actor;
class TESForm;
class BGSSaveLoadFile;

class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    virtual BGSSaveLoadFile* GetSaveFile();
    virtual TESForm* GetForm();
    virtual Actor* GetActor();

    void SaveDataEndian(const void* data, unsigned size, unsigned componentSize, unsigned flags);

    template <class T>
    __forceinline void SaveData(const T* data, unsigned count = 1, unsigned flags = 0)
    {
        if (count != 1) {
            SaveDataEndian(data, count * sizeof(T), sizeof(T), flags);
            return;
        }

        const unsigned end = size + sizeof(T);
        const T value = *data;
        if (end > capacity) {
            ExpandBuffer(end);
        }
        *reinterpret_cast<T*>(buffer + size) = value;
        size = end;
    }

    __forceinline void SaveData(const NiPoint3* point, unsigned count = 1, unsigned flags = 0)
    {
        if (count != 1) {
            SaveDataEndian(point, count * sizeof(*point), sizeof(float), flags);
            return;
        }

        const unsigned end = size + sizeof(*point);
        const float x = point->x;
        const float y = point->y;
        const float z = point->z;
        if (end > capacity) {
            ExpandBuffer(end);
        }
        NiPoint3* destination = reinterpret_cast<NiPoint3*>(buffer + size);
        destination->x = x;
        destination->y = y;
        destination->z = z;
        size = end;
    }

protected:
    void ExpandBuffer(unsigned size);

    unsigned char* buffer;
    unsigned capacity;
    unsigned size;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{};

class hknpCharacterState
{
public:
    enum hknpCharacterStateType { kNoState = 11 };
};

class hknpCharacterContext
{
public:
    hknpCharacterState::hknpCharacterStateType getState() const;

private:
    unsigned char stateData[0x60];
};

extern "C" const float fHk2BSScaleSC_AIProcess_MiddleHigh;

class bhkCharacterController
{
    struct VirtualFunctions
    {
        void (*precedingMethods[57])();
        void (*GetLinearVelocityImpl)(const bhkCharacterController*, hkVector4f&);
    };

public:
    enum { kSavePosition = 0x800 };

    void GetPosition(NiPoint3& position) const;

    __forceinline void GetLinearVelocity(NiPoint3& velocity) const
    {
        hkVector4f physicsVelocity;
        virtualFunctions->GetLinearVelocityImpl(this, physicsVelocity);
        velocity.x = physicsVelocity.getComponent(0).getReal() * fHk2BSScaleSC_AIProcess_MiddleHigh;
        velocity.y = physicsVelocity.getComponent(1).getReal() * fHk2BSScaleSC_AIProcess_MiddleHigh;
        velocity.z = physicsVelocity.getComponent(2).getReal() * fHk2BSScaleSC_AIProcess_MiddleHigh;
    }

    const VirtualFunctions* virtualFunctions;
    unsigned char controlData[0x158];
    hkVector4f desiredVelocity;
    unsigned char movementData[0x10];
    hkVector4f velocityModifier;
    unsigned char collisionData[0xc0];
    NiPoint3 movementVelocity;
    unsigned char supportData[0x44];
    hknpCharacterContext context;
    unsigned flags;
    hknpCharacterState::hknpCharacterStateType pendingState;
    unsigned char stateModifiers[0x1c];
    float fallStartTime;
    float fallStartHeight;
    float fallTime;
    float gravity;
    float pitch;
    float roll;
    float pitchRollBlend;
    unsigned char physicsData[0x100];
    unsigned char movementState;
};

class MiddleHighProcessData
{
public:
    unsigned char processData[0x3e0];
    bhkCharacterController* charController;
};

class AIProcess
{
public:
    void SaveCharController(BGSSaveFormBuffer* saveBuffer);

private:
    unsigned char processData[8];
    MiddleHighProcessData* middleHigh;
};

// src: PC_PDB_2019 0x140e79f30
void AIProcess::SaveCharController(BGSSaveFormBuffer* saveBuffer)
{
    const Actor* actor = saveBuffer->GetActor();
    if (!middleHigh) {
        return;
    }
    const bhkCharacterController* controller = middleHigh->charController;
    if (!controller) {
        return;
    }

    const unsigned char state = static_cast<unsigned char>(controller->context.getState());
    saveBuffer->SaveData(&state);
    const unsigned char pendingState = static_cast<unsigned char>(controller->pendingState);
    saveBuffer->SaveData(&pendingState);
    const unsigned flags = controller->flags;
    saveBuffer->SaveData(&flags);

    if (flags & bhkCharacterController::kSavePosition) {
        NiPoint3 position;
        controller->GetPosition(position);
        saveBuffer->SaveData(&position);
    }
    saveBuffer->SaveDataEndian(&controller->desiredVelocity, sizeof(hkVector4f), sizeof(float), 0);
    saveBuffer->SaveDataEndian(&controller->velocityModifier, sizeof(hkVector4f), sizeof(float), 0);
    saveBuffer->SaveData(&controller->movementVelocity);

    NiPoint3 velocity;
    controller->GetLinearVelocity(velocity);
    saveBuffer->SaveData(&velocity);

    float value;
    if (actor) {
        value = controller->fallStartTime;
        saveBuffer->SaveData(&value);
        value = controller->fallStartHeight;
        saveBuffer->SaveData(&value);
    } else {
        value = controller->gravity;
        saveBuffer->SaveData(&value);
    }

    value = controller->fallTime;
    saveBuffer->SaveData(&value);
    value = controller->pitch;
    saveBuffer->SaveData(&value);
    value = controller->pitchRollBlend;
    saveBuffer->SaveData(&value);
    value = controller->roll;
    saveBuffer->SaveData(&value);
    const unsigned char movementState = controller->movementState;
    saveBuffer->SaveData(&movementState);
}
}   // namespace ns_AIProcess_SaveCharController
#pragma pop_macro("HK_MASKTOCMP_F")
