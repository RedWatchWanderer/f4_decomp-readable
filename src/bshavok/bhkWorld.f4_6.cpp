// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiTransform.h"
#include "BSReadWriteLock.h"

// @f4 0x141d6f7b0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("g_vectorfConstants")
namespace ns_bhkWorld_InitializeClothJobs {
#define g_vectorfConstants g_vectorfConstants_2
#define NIPOINT3A_SPECIAL_MEMBERS

extern unsigned long hkMonitorStream_m_instance;
extern const char string_1977[];
extern const char string_92[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    char *m_end;
    char *m_capacity;
    char *m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    void timer(const char *name) {
        TimerCommand *entry = reinterpret_cast<TimerCommand *>(m_end);
        if (m_end < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(entry + 1);
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};
class ReadGuard {
public:
    BSReadWriteLock *held;
    ReadGuard() : held(0) {}
    void Acquire(BSReadWriteLock *lock) { if (lock) { lock->LockForRead(); held = lock; } }
    ~ReadGuard() { if (held) held->UnlockRead(); }
};
class hclClothInstance;
class hkBitField;
namespace BSClothUtils {
class BSTransformSet {
public:
    char transforms[0x170];
    NiPoint3A SimulationOffset;
    hclClothInstance* pCloth;
    char frameState[56];
    const NiTransform &GetRootTransform() const;
    void BeginFrame(float previous, float current, float delta, float step, unsigned count);
};
void Teleport(hclClothInstance *, const hkQsTransformf &, const hkQsTransformf &,
              const hkBitField *, hkQsTransformf *);
}
class hclClothInstance : public hkReferencedObject {
public:
    char instanceState[0x30];
    hkArray<BSClothUtils::BSTransformSet *> m_transformSets;
    char actions[16];
};
class hclConstraintStiffnessModelUtil {
public:
    enum Type { STANDARD, LEGACY, SLOW_MOTION };
    static void setStiffnessModel(hclClothInstance *, Type, float, float);
};
struct hclOperatorExecutionData {
    float m_timeStep;
    class hclWorld* m_world;
    hclClothInstance* m_clothInstance;
    void* m_runtimeBuffer;
    hkBool m_onTheFlyNotifications;
    float m_stateTiming;
};
struct __declspec(align(16)) hclFullClothJob {
    char jobHeader[16];
    hclOperatorExecutionData m_executionData;
};
class hclBSWorld {
public:
    char header[0x10];
    hkArray<hclClothInstance *> m_clothInstances;
    char worldState[0x80];
    BSReadWriteLock WorldLock;
};
class WindListener {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Update(float frameDelta);
};
extern hkArray<hclFullClothJob> BSClothJobs_ClothJobA;
extern WindListener **bhkWorld_WindActionPoolA;
extern unsigned bhkWorld_uiactionPoolSize, bhkWorld_uiNumClothStepsS;
extern float bhkWorld_fDeltaTimeS, bhkWorld_fStepTimeS, bhkWorld_fClothUpdateRemainderS, BSTimer_fGlobalTimeMultiplier;
extern const hkQsTransformf hkQsTransformf_identityStorage_2;
extern void hclWorld_startStepMultiThreaded(hclBSWorld *, void *, unsigned, float, char *, hkArray<hclFullClothJob> *);
class bhkWorld {
public:
    char worldState[0x148];
    hclBSWorld *spClothWorld;
    char *pClothStepBuffer;
    char setup[0x18];
    bool bGlobalWindActivated, bAdded, bEnabled;
    char tail[13];
    void InitializeClothJobs(unsigned auiThreadCount);
protected:
    void ResizeClothBuffer(unsigned);
};
static_assert(sizeof(bhkWorld)==384 && sizeof(hclBSWorld)==168 && sizeof(hclClothInstance)==96, "world");
static_assert(sizeof(hclFullClothJob)==64 && sizeof(BSClothUtils::BSTransformSet)==448, "cloth");
static_assert(sizeof(hkMonitorStream)==40, "monitor");
// src: PC_PDB_2019 0x141d6f7b0
void bhkWorld::InitializeClothJobs(unsigned auiThreadCount) {
    hkMonitorStream &timer = hkMonitorStream::getInstance();
    timer.timer(string_1977);
    {
    ReadGuard guard;
    guard.Acquire(&spClothWorld->WorldLock);
    ResizeClothBuffer(auiThreadCount);
    if (bhkWorld_fStepTimeS > 0.0f) {
        float delta = bhkWorld_fDeltaTimeS;
        float accumulated = bhkWorld_fClothUpdateRemainderS + delta;
        if (!(accumulated >= bhkWorld_fStepTimeS)) {
            delta = bhkWorld_fStepTimeS - bhkWorld_fClothUpdateRemainderS;
            accumulated = bhkWorld_fStepTimeS;
        }
        if (bGlobalWindActivated) {
            for (unsigned i = 0; i < bhkWorld_uiactionPoolSize; ++i) {
                WindListener *listener = bhkWorld_WindActionPoolA[i];
                if (listener)
                    listener->Update(delta);
            }
        }
        float previous = bhkWorld_fClothUpdateRemainderS;
        unsigned steps = static_cast<unsigned>(accumulated / bhkWorld_fStepTimeS);
        bhkWorld_uiNumClothStepsS = steps < 6 ? steps : 6;
        bhkWorld_fClothUpdateRemainderS = accumulated - bhkWorld_uiNumClothStepsS * bhkWorld_fStepTimeS;
        float factor = 1.0f / BSTimer_fGlobalTimeMultiplier;
        float slowMotion = factor;
        if (!(slowMotion >= 1.0f))
            slowMotion = 1.0f;
        float stepLength = bhkWorld_fStepTimeS * factor;
        if (spClothWorld) {
            const hkArray<hclClothInstance *> &instances = spClothWorld->m_clothInstances;
            for (hclClothInstance *cloth : instances) {
                hclConstraintStiffnessModelUtil::setStiffnessModel(cloth, hclConstraintStiffnessModelUtil::SLOW_MOTION, slowMotion, 1.0f);
                if (cloth->m_transformSets.getSize() > 0) {
                    BSClothUtils::BSTransformSet *first = cloth->m_transformSets[0];
                    auto& root = first->GetRootTransform();
                    const NiPoint3& position = root.m_Translate;
                    NiPoint3 oldTranslation = {position.x - first->SimulationOffset.x,
                        position.y - first->SimulationOffset.y,
                        position.z - first->SimulationOffset.z};
                    bool teleported = false;
                    if (oldTranslation.x*oldTranslation.x + oldTranslation.y*oldTranslation.y + oldTranslation.z*oldTranslation.z > 900000000.0f) {
                        hkQsTransformf previousWorld;
                        NiPoint4 translation = {oldTranslation.x, oldTranslation.y, oldTranslation.z, 0.0f};
                        previousWorld.m_translation.m_quad = _mm_load_ps(translation.m_pt);
                        previousWorld.m_rotation.setIdentity();
                        previousWorld.m_scale.setConstant<HK_QUADREAL_1>();
                        BSClothUtils::Teleport(cloth, previousWorld, hkQsTransformf_identityStorage_2, 0, 0);
                        teleported = true;
                    }
                    for (BSClothUtils::BSTransformSet *current : cloth->m_transformSets) {
                        if (teleported)
                            {
                            __declspec(align(16)) NiPoint3A translation(position);
                            _mm_store_ps(&current->SimulationOffset.x, _mm_load_ps(&translation.x));
                        }
                        current->BeginFrame(previous, bhkWorld_fClothUpdateRemainderS, delta, bhkWorld_fStepTimeS, bhkWorld_uiNumClothStepsS);
                    }
                }
            }
            BSClothJobs_ClothJobA.reserve((spClothWorld->m_clothInstances.getSize()+2)*bhkWorld_uiNumClothStepsS - 2);
            hclWorld_startStepMultiThreaded(spClothWorld, 0, auiThreadCount, stepLength, pClothStepBuffer, &BSClothJobs_ClothJobA);
            for (int i=0; i<BSClothJobs_ClothJobA.getSize(); ++i)
                BSClothJobs_ClothJobA[i].m_executionData.m_clothInstance->addReference();
        }
    }
    }
    timer.timer(string_92);
}
}   // namespace ns_bhkWorld_InitializeClothJobs
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("g_vectorfConstants")
