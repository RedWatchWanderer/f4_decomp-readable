#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <new>

extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

class NiObject;

class NiStream {
public:
    static int RegisterLoader(const char* apName, NiObject* (*apCreate)());
};

NiObject* CreateNS_bhkNPCollisionObject_Create();
NiObject* CreateNS_bhkPhysicsSystem_Create();
NiObject* CreateNS_bhkRagdollSystem_Create();
NiObject* CreateNS_BSClothExtraData_Create();

int BSprintf(const char* apFormat, ...);

class hkMemoryRouter;

class hkMemorySystem {
public:
    enum FlagBits { FLAG_PERSISTENT = 1, FLAG_TEMPORARY = 2, FLAG_ALL = 3 };
    typedef hkFlags<FlagBits, int> Flags;

    struct FrameInfo {
        FrameInfo(int aiSolverBufferSize);
        int m_solverBufferSize;
    };

    virtual ~hkMemorySystem();
    virtual hkMemoryRouter* mainInit(const FrameInfo& arInfo, Flags aFlags = FLAG_ALL);
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();
    virtual void Unk_48();
    virtual void Unk_50();
    virtual void Unk_58();
    virtual void Unk_60();
    virtual void Unk_68();
    virtual void Unk_70();
};

void hkMemorySystem_replaceInstance(hkMemorySystem* apSystem);

class bhkMemorySystem : public hkMemorySystem {
public:
    bhkMemorySystem();
};

namespace hkBaseSystem {
    hkResult init(hkMemoryRouter* apRouter, void (*apErrorReport)(const char*, void*), void* apErrorReportObject);
}

class bhkThreadMemoryRouter {
public:
    static void SetMainInit();
};

namespace bhkVisualDebugger {
    void AddThread();
}

namespace bhkCollisionQuery {
    void InitSDM();
}

namespace BSConnectPoint {
    void RegisterLoaders();
}

class bhkCharacterController {
public:
    static void InitSDM();
};

class bhkMultithreadedSystem {
public:
    bhkMultithreadedSystem();
};

class bhkBipedOrientationController {
public:
    bhkBipedOrientationController();
};

class bhkCollisionFilter {
public:
    bhkCollisionFilter();
};

class hknpShapeCodec : public hkReferencedObject {
};

class hknpBSShapeCodec : public hknpShapeCodec {
public:
    hknpBSShapeCodec() : cType(3) {}
    virtual void Unk_10();

    uint8_t cType;
};

class hknpModifier {
public:
    virtual ~hknpModifier();
};

class hknpBackfaceCollisionModifier : public hknpModifier {
public:
    virtual void Unk_08();
};

template <int N>
class bhkBlockStreamAllocator : public hkReferencedObject {
public:
    bhkBlockStreamAllocator();

    char cData[0x28];
};

class hclBSClothParameterizedWindAction : public hkReferencedObject {
public:
    hclBSClothParameterizedWindAction(const hkVector4f& arDirection);
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void SetWeight(float afWeight);

    char cData[0x50];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return ((T*)Allocator::data)[auiIndex]; }
    bool SetSize(uint32_t auiSize);
};

extern const char string_1972[21];   // "bhkNPCollisionObject"
extern const char string_1973[21];   // "bhknpCollisionObject"
extern const char string_1974[17];   // "bhkPhysicsSystem"
extern const char string_1975[17];   // "bhkRagdollSystem"
extern const char string_1976[17];   // "BSClothExtraData"
extern bool hkBaseSystemIsInitialized;
extern int iSolverBufferSizeSC;
extern hkMemorySystem* pmemSysS_bhkWorld;
extern char memSysBuffAS[];
extern bhkMultithreadedSystem* BSTSingletonSDMBase_pinstanceS_90;
extern char BSTSingletonSDMOpStaticBuffer_bhkMultithreadedSystem_QBuffer_cBuffer[];
extern bhkBipedOrientationController* BSTSingletonSDMBase_pinstanceS_351;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_219[];
extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_53;
extern char BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_QBuffer_cBuffer[];
extern hknpBSShapeCodec* BSTSingletonSDMBase_pinstanceS_352;
extern char BSTSingletonSDMOpStaticBuffer_hknpBSShapeCodec_QBuffer_cBuffer[];
extern hknpBackfaceCollisionModifier* BSTSingletonSDMBase_pinstanceS_67;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_220[];
extern bhkBlockStreamAllocator<2048>* pPersistentStreamAlloc_2;
extern bhkBlockStreamAllocator<2048>* pStepLocalAlloc_2;
extern bhkCollisionFilter* bhkWorld_pFilter;
extern uint32_t bhkWorld_uiactionPoolSize;
extern BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>, BSTArrayHeapAllocator> bhkWorld_WindActionPoolA;
extern float fMaxWindActionTimingDifference_uValue_str;
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;

// src: PC_PDB_2019 (bhkWorld::InitSystem, BSHavok/bhkWorld.cpp)
class bhkWorld {
public:
    static void InitSystem();
};

void bhkWorld::InitSystem()
{
    MemoryContextScope scope(0x33);
    bool bInit = !hkBaseSystemIsInitialized;
    if (!bInit)
        return;

    _mm_setcsr(_mm_getcsr() | 0x8000);

    pmemSysS_bhkWorld = new (memSysBuffAS) bhkMemorySystem();
    hkMemorySystem_replaceInstance(pmemSysS_bhkWorld);

    hkMemorySystem::FrameInfo frameInfo(iSolverBufferSizeSC);
    hkMemoryRouter* pRouter = pmemSysS_bhkWorld->mainInit(frameInfo, hkMemorySystem::FLAG_ALL);
    bhkThreadMemoryRouter::SetMainInit();
    hkBaseSystem::init(pRouter, (void (*)(const char*, void*))BSprintf, 0);
    bhkVisualDebugger::AddThread();

    NiStream::RegisterLoader(string_1972, CreateNS_bhkNPCollisionObject_Create);
    NiStream::RegisterLoader(string_1973, CreateNS_bhkNPCollisionObject_Create);
    NiStream::RegisterLoader(string_1974, CreateNS_bhkPhysicsSystem_Create);
    NiStream::RegisterLoader(string_1975, CreateNS_bhkRagdollSystem_Create);
    NiStream::RegisterLoader(string_1976, CreateNS_BSClothExtraData_Create);

    if (!BSTSingletonSDMBase_pinstanceS_90)
        BSTSingletonSDMBase_pinstanceS_90 = new (BSTSingletonSDMOpStaticBuffer_bhkMultithreadedSystem_QBuffer_cBuffer) bhkMultithreadedSystem();
    if (!BSTSingletonSDMBase_pinstanceS_351)
        BSTSingletonSDMBase_pinstanceS_351 = new (BSTSingletonSDMOpStaticBuffer_cBuffer_219) bhkBipedOrientationController();
    if (!BSTSingletonSDMBase_pinstanceS_53)
        BSTSingletonSDMBase_pinstanceS_53 = new (BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_QBuffer_cBuffer) bhkCollisionFilter();

    bhkCharacterController::InitSDM();
    bhkCollisionQuery::InitSDM();
    BSConnectPoint::RegisterLoaders();

    if (!BSTSingletonSDMBase_pinstanceS_352)
        BSTSingletonSDMBase_pinstanceS_352 = new (BSTSingletonSDMOpStaticBuffer_hknpBSShapeCodec_QBuffer_cBuffer) hknpBSShapeCodec();
    if (!BSTSingletonSDMBase_pinstanceS_67)
        BSTSingletonSDMBase_pinstanceS_67 = new (BSTSingletonSDMOpStaticBuffer_cBuffer_220) hknpBackfaceCollisionModifier();

    pPersistentStreamAlloc_2 = new bhkBlockStreamAllocator<2048>();
    pStepLocalAlloc_2 = new bhkBlockStreamAllocator<2048>();

    bhkWorld_pFilter = BSTSingletonSDMBase_pinstanceS_53;
    if (pmemSysS_bhkWorld && hkMemoryRouter::getInstancePtr())
        pmemSysS_bhkWorld->Unk_70();

    bhkWorld_uiactionPoolSize = 10;
    bhkWorld_WindActionPoolA.SetSize(bhkWorld_uiactionPoolSize);

    float fStep = fMaxWindActionTimingDifference_uValue_str / (float)bhkWorld_uiactionPoolSize;
    for (uint32_t i = 0; i < bhkWorld_uiactionPoolSize; ++i) {
        bhkWorld_WindActionPoolA[i].setAndDontIncrementRefCount(new hclBSClothParameterizedWindAction(g_vectorfConstants_2_m128_f32_0));
        bhkWorld_WindActionPoolA[i]->SetWeight((float)i * fStep);
    }
}
