// Functions of game/ai/detection/ActorKnowledge in the original source (src: PDB 1.10.155).
#include <float.h>
#include "f4_common.h"

// @f4 0x140f5d620  game/ai/detection/ActorKnowledge.cpp:180
namespace ns_ActorKnowledge_RequestDetectionState {
// Returns the request's cached result (+0x28), asking the manager in pDetectionManager (DetectionManager_QueueDetectionRequest) to refresh it
// when there is none, or when the request has no fixed time (+0x4c == -FLT_MAX) and the result is older than the
// minimum age for this kind (fPriorityThresholds[kind].minAge). A result older than the kind's maximum age is not
// returned. Real names unknown.

struct AITimeStamp
{
    AITimeStamp() {}
    AITimeStamp(float value) : fTimeStamp(value) {}

    float fTimeStamp;
};

struct AgeLimits
{
    float minAge;   // 00
    float maxAge;   // 04
};

struct DetectionState
{
    char unk00[0x48];
    AITimeStamp fDetectionRunTimeStamp;   // 48
};

struct ActorKnowledge;
struct Manager
{
    void DetectionManager_QueueDetectionRequest(ActorKnowledge* request, AITimeStamp now);
};

extern float AITimer_fTimer;                    // current time
extern AgeLimits fPriorityThresholds[];     // per-kind age limits
extern Manager* pDetectionManager;

struct ActorKnowledge
{
    DetectionState* GetResult(int kind);

    char unk00[0x28];
    DetectionState* spDetectionState;   // 28
    char unk30[0x4c - 0x30];
    float fDetectionQueuedTimeStamp;           // 4c
};

DetectionState* ActorKnowledge::GetResult(int aePriority)
{
    DetectionState* pdetectionState = spDetectionState;
    float now = AITimer_fTimer;
    if (pdetectionState) {
        if (fDetectionQueuedTimeStamp != -FLT_MAX)
            return pdetectionState;
        AITimeStamp stamp = pdetectionState->fDetectionRunTimeStamp;
        float age = now - stamp.fTimeStamp;
        if (age > fPriorityThresholds[aePriority].maxAge)
            pdetectionState = 0;
        else if (!(age > fPriorityThresholds[aePriority].minAge))
            return pdetectionState;
    }
    pDetectionManager->DetectionManager_QueueDetectionRequest(this, AITimeStamp(now));
    return pdetectionState;
}
}   // namespace ns_ActorKnowledge_RequestDetectionState

// @f4 0x140f5dad0  game/ai/detection/ActorKnowledge.cpp:354
class DetectionManager;
extern DetectionManager* pDetectionManager;

void DetectionManager_QueueDetectionRequest(void* arg0, void* arg1, int arg2);

void ActorKnowledge_InitLoadGame(float* object)
{
    if (-FLT_MAX != object[19])
    {
        int fdetectionQueuedTimeStamp = *(int*)&object[19];
        void* self = object;
        *(int*)&object[19] = 0xff7fffff;
        DetectionManager_QueueDetectionRequest(pDetectionManager, self, fdetectionQueuedTimeStamp);
    }
}
