// Functions of game/ai/AIProcess_MiddleHigh in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_AIProcess_MiddleHigh
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "Actor.h"
#include "TESForm.h"
#include "types/BGSSaveLoadFile.h"
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_AIProcess_MiddleHigh[64];

// @f4 0x140e79f30  game/ai/AIProcess_MiddleHigh.cpp:6663
#pragma push_macro("HK_MASKTOCMP_F")

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_AIProcess_MiddleHigh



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
    enum hknpCharacterStateType { HK_CHARACTER_MAX_STATE_ID = 11 };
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
    hkVector4f OutVelocity;
    unsigned char InitialVelocity[0x10];
    hkVector4f VelocityMod;
    unsigned char collisionData[0xc0];
    NiPoint3 CachedLinearVelocity;
    unsigned char supportData[0x44];
    hknpCharacterContext Context;
    unsigned iFlags;
    hknpCharacterState::hknpCharacterStateType eWantState;
    unsigned char stateModifiers[0x1c];
    float fJumpHeight;
    float fFallStartHeight;
    float fFallTime;
    float fGravity;
    float fPitchAngle;
    float fRollAngle;
    float fPitchMult;
    unsigned char physicsData[0x100];
    unsigned char bUseBumper;
};

class MiddleHighProcessData
{
public:
    unsigned char processData[0x3e0];
    bhkCharacterController* spCharController;
};

class AIProcess
{
public:
    void SaveCharController(BGSSaveFormBuffer* saveBuffer);

private:
    unsigned char pMiddleLow[8];
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e79f30
void AIProcess::SaveCharController(BGSSaveFormBuffer* saveBuffer)
{
    const Actor* pactor = saveBuffer->GetActor();
    if (!pMiddleHigh) {
        return;
    }
    const bhkCharacterController* controller = pMiddleHigh->spCharController;
    if (!controller) {
        return;
    }

    const unsigned char cstate = static_cast<unsigned char>(controller->Context.getState());
    saveBuffer->SaveData(&cstate);
    const unsigned char pendingState = static_cast<unsigned char>(controller->eWantState);
    saveBuffer->SaveData(&pendingState);
    const unsigned iflags = controller->iFlags;
    saveBuffer->SaveData(&iflags);

    if (iflags & bhkCharacterController::kSavePosition) {
        NiPoint3 pos;
        controller->GetPosition(pos);
        saveBuffer->SaveData(&pos);
    }
    saveBuffer->SaveDataEndian(&controller->OutVelocity, sizeof(hkVector4f), sizeof(float), 0);
    saveBuffer->SaveDataEndian(&controller->VelocityMod, sizeof(hkVector4f), sizeof(float), 0);
    saveBuffer->SaveData(&controller->CachedLinearVelocity);

    NiPoint3 linearVelocity;
    controller->GetLinearVelocity(linearVelocity);
    saveBuffer->SaveData(&linearVelocity);

    float ftemp;
    if (pactor) {
        ftemp = controller->fJumpHeight;
        saveBuffer->SaveData(&ftemp);
        ftemp = controller->fFallStartHeight;
        saveBuffer->SaveData(&ftemp);
    } else {
        ftemp = controller->fGravity;
        saveBuffer->SaveData(&ftemp);
    }

    ftemp = controller->fFallTime;
    saveBuffer->SaveData(&ftemp);
    ftemp = controller->fPitchAngle;
    saveBuffer->SaveData(&ftemp);
    ftemp = controller->fPitchMult;
    saveBuffer->SaveData(&ftemp);
    ftemp = controller->fRollAngle;
    saveBuffer->SaveData(&ftemp);
    const unsigned char btemp = controller->bUseBumper;
    saveBuffer->SaveData(&btemp);
}
#pragma pop_macro("HK_MASKTOCMP_F")
