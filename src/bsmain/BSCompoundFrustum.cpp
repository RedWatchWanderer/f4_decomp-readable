// Functions of bsmain/BSCompoundFrustum in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "NiObject.h"
#include <xmmintrin.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include "BSTArray_inst.h"
#include "fields/BSCompoundFrustum.h"
#include "types/NiCamera.h"
#include "types/NiPlane.h"
#include "types/NiRTTI.h"
#include "types/NiCloningProcess.h"
#include "types/NiStream.h"
#include "types/NiFrustumPlanes.h"
#include "types/BSCompoundFrustum.h"
#include "shared/NiFrustum.h"
#include "types/BSOcclusionBox.h"
#include "types/BSOcclusionPlane.h"

// @f4 0x141cf06f0  bsmain/BSCompoundFrustum.cpp:43
namespace ns_BSCompoundFrustum_ctor {
class NiPlane {
    float normal[3];
    float constant;
public:
    NiPlane();
};

class __declspec(align(16)) NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes;
    unsigned m_uiBasePlaneStates;
public:
    NiFrustumPlanes() : m_uiActivePlanes(63), m_uiBasePlaneStates(63) {}
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
extern const NiPoint3 NiPoint3_ZERO;

namespace BSCoreUtils { struct BSCPUFeatures; }
extern const BSCoreUtils::BSCPUFeatures *BSGetCPUFeatures();

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator *, unsigned, unsigned);
extern bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator *, unsigned, unsigned, unsigned, unsigned, unsigned);

struct HeapAllocator : BSTArrayHeapAllocator {
    HeapAllocator() { BSTArrayHeapAllocator_ctor(this); }
};
struct ArrayBase : BSTArrayBase {
    ArrayBase() { BSTArrayBase_ctor(this); }
};
template <class T, class Allocator>
class BSTArray : public Allocator, public ArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
public:
    void SetSize(unsigned count) {
        if (count != size) {
            bool resized = true;
            if (count > capacity) {
                if (capacity == 0)
                    resized = BSTArrayHeapAllocator_Allocate(this, count, sizeof(T));
                else
                    resized = BSTArrayHeapAllocator_Reallocate(this, count, size, 0, 0, sizeof(T));
                if (!resized)
                    return;
                ConstructDefaultItems(size, count - size);
            } else if (count >= size) {
                ConstructDefaultItems(size, count - size);
            }
        }
        size = count;
    }
};

class BSCompoundFrustum {
public:
    struct FunctionOp {
        int eOp, iPass, iFail;
    };
    BSCompoundFrustum();

    BSTArray<NiFrustumPlanes, HeapAllocator> kPlanes;
    BSTArray<FunctionOp, HeapAllocator> kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    const NiCamera *pCamera;
    const BSCoreUtils::BSCPUFeatures *pCPUFeatures;
    int iFreePlane;
    int iFreeOp;
    int iFirstOp;
    bool bSkipViewFrustum;
    bool bPrethreaded;
};

extern void BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_ConstructDefaultItems(void *self, unsigned aiStartIndex, unsigned aiCount);
template <>
inline void BSTArray<NiFrustumPlanes, HeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_ConstructDefaultItems(this, aiStartIndex, aiCount);
}
template <>
inline void BSTArray<BSCompoundFrustum::FunctionOp, HeapAllocator>::ConstructDefaultItems(unsigned, unsigned) {}

// src: PC_PDB_2019 0x141cf06f0
BSCompoundFrustum::BSCompoundFrustum() {
    pCPUFeatures = BSGetCPUFeatures();
    iFreePlane = 0;
    iFreeOp = 0;
    kViewPosition = NiPoint3_ZERO;
    kPlanes.SetSize(4);
    kFunctionOperators.SetSize(10);
    bSkipViewFrustum = false;
    bPrethreaded = false;
    iFirstOp = 0;
    pCamera = 0;
}
}   // namespace ns_BSCompoundFrustum_ctor

// @f4 0x141cf08a0  bsmain/BSCompoundFrustum.cpp:73
namespace ns_BSCompoundFrustum_dtor {
struct Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSCompoundFrustum
{
    Array kPlanes;
    Array kFunctionOperators;
};

void BSTArrayBase_dtor(BSTArrayBase *base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *allocator);

void BSCompoundFrustum_dtor(BSCompoundFrustum *pair)
{
    if (pair->kPlanes.allocator.data) {
        pair->kPlanes.allocator.Deallocate();
        pair->kPlanes.base.size = 0;
    }
    if (pair->kFunctionOperators.allocator.data) {
        pair->kFunctionOperators.allocator.Deallocate();
        pair->kFunctionOperators.base.size = 0;
    }
    if (pair->kFunctionOperators.allocator.data) {
        pair->kFunctionOperators.allocator.Deallocate();
        pair->kFunctionOperators.base.size = 0;
    }
    BSTArrayBase_dtor(&pair->kFunctionOperators.base);
    BSTArrayHeapAllocator_dtor(&pair->kFunctionOperators.allocator);
    if (pair->kPlanes.allocator.data) {
        pair->kPlanes.allocator.Deallocate();
        pair->kPlanes.base.size = 0;
    }
    BSTArrayBase_dtor(&pair->kPlanes.base);
    BSTArrayHeapAllocator_dtor(&pair->kPlanes.allocator);
}
}   // namespace ns_BSCompoundFrustum_dtor

// @f4 0x141cf0930  bsmain/BSCompoundFrustum.cpp:2065
namespace ns_BSCompoundFrustum_Allocate {
// src: PC_PDB_2019 0x141cf0930
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(thread) unsigned int etMemContextS;

struct ContextGuard {
    unsigned int uiPrevious;
    ContextGuard() throw() : uiPrevious(etMemContextS) { etMemContextS = 0x18; }
    ~ContextGuard() throw() { etMemContextS = uiPrevious; }
};
struct SpinCount { unsigned int ui; };

extern volatile long CacheLock;   // BSCompoundFrustum::CacheLock
extern bool BSCompoundFrustum_bAllocateFromCache;
extern unsigned int BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags;

struct MemoryManager {
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
public:
    static MemoryManager& GetSingleton();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSCompoundFrustum;
extern BSCompoundFrustum BSCompoundFrustum_CompoundFrustumCache[];

class BSCompoundFrustum {
public:
    BSCompoundFrustum();
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static BSCompoundFrustum* Allocate() throw();
    unsigned char data[0xd0];
};

BSCompoundFrustum* BSCompoundFrustum::Allocate() throw()
{
    ContextGuard guard;
    SpinCount kSpin = { 0 };
    while (_InterlockedCompareExchange(&CacheLock, 1, 0) != 0)
    {
        if (kSpin.ui < 10000)
        {
            ++kSpin.ui;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    _mm_mfence();

    BSCompoundFrustum* pResult;
    if (BSCompoundFrustum_bAllocateFromCache && BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags)
    {
        unsigned long uiindex = 0;
        _BitScanReverse(&uiindex, BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags);
        BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags &= ~(1u << uiindex);
        pResult = &BSCompoundFrustum_CompoundFrustumCache[uiindex];
    }
    else
        pResult = new BSCompoundFrustum;

    _mm_mfence();
    _InterlockedExchange(&CacheLock, 0);
    return pResult;
}
}   // namespace ns_BSCompoundFrustum_Allocate

// @f4 0x141cf0a50  bsmain/BSCompoundFrustum.cpp:2095
namespace ns_BSCompoundFrustum_Free {
extern "C" volatile long CacheLock;
extern "C" unsigned char BSCompoundFrustum_CompoundFrustumCache[];
extern "C" uint32_t BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void BSCompoundFrustum_dtor(void* block);
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
extern "C" void (__stdcall* imp_Sleep)(uint32_t milliseconds);
extern "C" void BSCompoundFrustum_Free(BSCompoundFrustum* apFrustum)
{
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&CacheLock, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            imp_Sleep(0);
        }
        else
        {
            imp_Sleep(1);
        }
    }
    _mm_mfence();

    uintptr_t difference = (uintptr_t)apFrustum - (uintptr_t)BSCompoundFrustum_CompoundFrustumCache;
    uintptr_t index = difference / sizeof(BSCompoundFrustum);
    if (index < 0x20)
    {
        BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags |= 1u << index;
    }
    else if (apFrustum != 0)
    {
        BSCompoundFrustum_dtor(apFrustum);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(apFrustum, false);
    }

    _mm_mfence();
    _InterlockedExchange(&CacheLock, 0);
}
}   // namespace ns_BSCompoundFrustum_Free

// @f4 0x141cf0b40  bsmain/BSCompoundFrustum.cpp:79
namespace ns_BSCompoundFrustum_CopyMembers {
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes, state[3];
    NiFrustumPlanes& operator=(const NiFrustumPlanes& other) {
        for (unsigned i = 0; i < 6; ++i) m_akCullingPlanes[i] = other.m_akCullingPlanes[i];
        m_uiActivePlanes = other.m_uiActivePlanes;
        for (unsigned i = 0; i < 3; ++i) state[i] = other.state[i];
        return *this;
    }
};
struct BSCompoundFrustum_FunctionOp {
    int op, jp, jf;
};
struct FrustumPlaneArray {
    NiFrustumPlanes* entries;
    unsigned capacity, growth, size;
};
struct FrustumOpArray {
    BSCompoundFrustum_FunctionOp* entries;
    unsigned capacity, growth, size;
};
struct BSCompoundFrustum {
    FrustumPlaneArray kPlanes;
    FrustumOpArray kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    float cache[5];
    unsigned iFreePlane, iFreeOp, iFirstOp;
    bool bSkipViewFrustum, bPrethreaded;
    void CopyMembers(BSCompoundFrustum* dest) const;
};
extern void BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(FrustumOpArray*, unsigned);
extern void BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(FrustumPlaneArray*, unsigned);

void BSCompoundFrustum::CopyMembers(BSCompoundFrustum* apDest) const {
    apDest->iFreeOp = iFreeOp;
    apDest->iFreePlane = iFreePlane;
    apDest->iFirstOp = iFirstOp;
    apDest->kViewPosition = kViewPosition;
    apDest->kViewFrustum = kViewFrustum;
    apDest->bPrethreaded = bPrethreaded;
    BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(&apDest->kFunctionOperators, kFunctionOperators.size);
    for (unsigned i = 0; i < kFunctionOperators.size; ++i) {
        apDest->kFunctionOperators.entries[i].op = kFunctionOperators.entries[i].op;
        apDest->kFunctionOperators.entries[i].jp = kFunctionOperators.entries[i].jp;
        apDest->kFunctionOperators.entries[i].jf = kFunctionOperators.entries[i].jf;
    }
    BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(&apDest->kPlanes, kPlanes.size);
    for (unsigned i = 0; i < kPlanes.size; ++i)
        apDest->kPlanes.entries[i] = kPlanes.entries[i];
}
}   // namespace ns_BSCompoundFrustum_CopyMembers

// @f4 0x141cf0e40  bsmain/BSCompoundFrustum.cpp:58
namespace ns_BSCompoundFrustum_Reset {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct BSCompoundFrustum
{
    void* kPlanes_pBuffer;
    uint64_t unk08;
    uint32_t kPlanes_iSize;
    uint32_t unk14;
    void* kFunctionOperators_pBuffer;
    uint64_t unk20;
    uint32_t kFunctionOperators_iSize;
    uint32_t unk2c;
    uint8_t unk30[0x70];
    float kViewPosition_x;
    float kViewPosition_y;
    float kViewPosition_z;
    uint8_t unkAC[4];
    NiCamera* pCamera;
    uint8_t unkB8[8];
    void* unkC0;
    uint32_t iFirstOp;
    uint16_t unkCC;
    void Reset();
};

void BSCompoundFrustum::Reset()
{
    unkC0 = 0;
    kViewPosition_x = NiPoint3_ZERO;
    kViewPosition_y = NiPoint3_ZERO_y;
    kViewPosition_z = NiPoint3_ZERO_z;
    if (kPlanes_pBuffer != 0)
        kPlanes_iSize = 0;
    if (kFunctionOperators_pBuffer != 0)
        kFunctionOperators_iSize = 0;
    unkCC = 0;
    iFirstOp = 0;
    pCamera = 0;
}
}   // namespace ns_BSCompoundFrustum_Reset

// @f4 0x141cf0eb0  bsmain/BSCompoundFrustum.cpp:1999
namespace ns_BSCompoundFrustum_Process_NiAVObject {
bool BSCompoundFrustum_Process_NiBound(void* a, void* part);

struct NiAVObject {
    char unk00[0xb0];
    char m_kWorldBound_m_kCenter[0xc];   // b0
    int m_kWorldBound_m_fRadius;        // bc
};

// src: reasoned; BSCompoundFrustum_Process_NiBound on the +0xb0 part when the count is set, else false. Name unknown.
bool BSCompoundFrustum_Process_NiAVObject(BSCompoundFrustum* a, NiAVObject* apObject)
{
    if (apObject->m_kWorldBound_m_fRadius) {
        return BSCompoundFrustum_Process_NiBound(a, apObject->m_kWorldBound_m_kCenter);
    }
    return false;
}
}   // namespace ns_BSCompoundFrustum_Process_NiAVObject

// @f4 0x141cf0ed0  bsmain/BSCompoundFrustum.cpp:2017
namespace ns_BSCompoundFrustum_Process_NiBound {


// src: PC_PDB_2019, with plane storage and active mask inferred from their use
class __declspec(align(16)) NiFrustumPlanes
{
public:
    NiPlane m_akCullingPlanes[6];
    uint32_t m_uiActivePlanes;
};

// src: PC_PDB_2019 (array type and allocator)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* Items() { return static_cast<T*>(this->data); }
};

namespace BSCoreUtils
{
struct BSCPUFeatures;
}

// src: PC_PDB_2019
class BSCompoundFrustum
{
public:
    bool Process(const NiBound& aBound);

protected:
    // src: PC_PDB_2019 0x141cf34e0
    bool TestNotContained(const NiBound& aBound, NiFrustumPlanes& aPlanes);

    // src: PC_PDB_2019 (type), reasoned names for the opcode and branch destinations
    struct FunctionOp
    {
        int opcode;
        uint32_t onTrue;
        uint32_t onFalse;
    };

    // src: reasoned names for the terminal and plane-test operations
    enum
    {
        Accept = 2,
        Reject = 3,
        TestOverlap = 7,
        TestContainment = 8
    };

    BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator> kPlanes;
    BSTArray<FunctionOp, BSTArrayHeapAllocator> kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    const NiCamera* pCamera;
    const BSCoreUtils::BSCPUFeatures* pCPUFeatures;
    int iFreePlane;
    int iFreeOp;
    int iFirstOp;
    bool bSkipViewFrustum;
    bool bPrethreaded;
};

// src: reasoned name for testing a bound against the frustum's active planes
static inline bool OverlapsActivePlanes(const NiBound& aBound, const NiFrustumPlanes& planes)
{
    bool passed = true;
    if (planes.m_uiActivePlanes)
    {
        const NiPlane* plane = planes.m_akCullingPlanes;
        int planeIndex = 0;
        uint32_t planeBit = 1;
        do
        {
            if (planeBit & planes.m_uiActivePlanes)
            {
                const NiPoint3& center = aBound.m_kCenter;
                const NiPoint3& normal = plane->m_kNormal;
                const float distance = normal.x * center.x + normal.y * center.y +
                                       normal.z * center.z - plane->m_fConstant;
                if (!(distance > -aBound.m_fRadius))
                    break;
            }
            planeBit = _rotl(planeBit, 1);
            ++planeIndex;
            ++plane;
        } while (planeIndex < 6);
        passed = planeIndex == 6;
    }
    return passed;
}

// src: PC_PDB_2019 0x141cf0ed0
bool BSCompoundFrustum::Process(const NiBound& aBound)
{
    bool passed = true;
    if (iFreeOp > 0)
    {
        uint32_t opIndex = iFirstOp;
        const FunctionOp* ops = kFunctionOperators.Items();
        const FunctionOp* op = &ops[opIndex];
        int opcode = op->opcode;
        while (opcode != Accept)
        {
            if (opcode == Reject)
                break;

            switch (opcode)
            {
            case TestContainment:
                passed = TestNotContained(aBound, kPlanes.Items()[static_cast<uint32_t>(ops[opIndex + 1].opcode)]);
                break;
            case TestOverlap:
            {
                const NiFrustumPlanes& planes = kPlanes.Items()[static_cast<uint32_t>(ops[opIndex + 1].opcode)];
                passed = OverlapsActivePlanes(aBound, planes);
                break;
            }
            default:
                passed = false;
                break;
            }

            if (passed)
                opIndex = op->onTrue;
            else
                opIndex = op->onFalse;

            op = &ops[opIndex];
            opcode = op->opcode;
        }
        passed = ops[opIndex].opcode == Accept;
    }
    return passed;
}
}   // namespace ns_BSCompoundFrustum_Process_NiBound

// @f4 0x141cf1040  bsmain/BSCompoundFrustum.cpp:919
namespace ns_BSCompoundFrustum_ProcessPlane {
struct Plane{float x,y,z,w;};struct Frustum{Plane m_akCullingPlanes[6];unsigned m_uiActivePlanes,m_uiBasePlaneStates;unsigned long long m_Pad;};struct Node{unsigned type,yes,no;};struct Point{float x,y,z;};
extern const char NiPoint3_ZERO[];
class BSOcclusionPlane{public:bool WithinFrustum(Frustum*,int,const char*);bool CompletelyWithinFrustum(Frustum*);};
struct Array:BSTArrayHeapAllocator,BSTArrayBase{};class BSCompoundFrustum{public:Array kPlanes;Array kFunctionOperators;Frustum kViewFrustum;Point kViewPosition;void* pCamera;void* pCPUFeatures;int iFreePlane,iFreeOp,iFirstOp;bool bSkipViewFrustum,bPrethreaded;bool ProcessPlane(BSOcclusionPlane*);};
// src: PC_PDB_2019 0x141cf1040
bool BSCompoundFrustum::ProcessPlane(BSOcclusionPlane* apPlane){Frustum* pplanes=0;bool bvis=true;if(iFreeOp>0){unsigned index=iFirstOp;while(static_cast<Node*>(kFunctionOperators.data)[index].type!=2&&static_cast<Node*>(kFunctionOperators.data)[index].type!=3){bool bpass=false;switch(static_cast<Node*>(kFunctionOperators.data)[index].type){case 7:pplanes=&static_cast<Frustum*>(kPlanes.data)[static_cast<Node*>(kFunctionOperators.data)[index+1].type];bpass=apPlane->WithinFrustum(pplanes,0,NiPoint3_ZERO);break;case 8:pplanes=&static_cast<Frustum*>(kPlanes.data)[static_cast<Node*>(kFunctionOperators.data)[index+1].type];bpass=!apPlane->CompletelyWithinFrustum(pplanes);break;}index=bpass?static_cast<Node*>(kFunctionOperators.data)[index].yes:static_cast<Node*>(kFunctionOperators.data)[index].no;}bvis=static_cast<Node*>(kFunctionOperators.data)[index].type==2;}return bvis;}
}   // namespace ns_BSCompoundFrustum_ProcessPlane

// @f4 0x141cf1150  bsmain/BSCompoundFrustum.cpp:851
// src: PDB 1.10.155 name BSCompoundFrustum::ProcessMultiBound.
// One node of the condition tree: a type and the next node for each outcome.
struct TreeNode
{
	unsigned int op;   // 2 = pass leaf, 3 = fail leaf, 7/8 = test nodes
	unsigned int jp; // also the operand index when this is the node after a test
	unsigned int jf;
};

struct TreeOperand
{
	char data[0x70];
};

class TreeContext
{
public:
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
	virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
	virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
	virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
	virtual bool WithinFrustum(TreeOperand* op);  // slot 0x160
	virtual bool CompletelyWithinFrustum(TreeOperand* op);  // slot 0x168
};

struct ConditionTree
{
	TreeOperand* kPlanes_pBuffer;   // 0x00
	char pad08[0x10];
	TreeNode* kFunctionOperators_pBuffer;         // 0x18
	char pad20[0xa4];
	int nodeCount;           // 0xc4
	unsigned int iFirstOp;  // 0xc8

	bool ProcessMultiBound(TreeContext* context);
};

// Walks the tree from its root until a leaf; true when it ends on a pass leaf (an empty tree passes).
// description (ours): (walks typed test nodes down to a pass or fail leaf)
bool ConditionTree::ProcessMultiBound(TreeContext* context)
{
	if (nodeCount > 0)
	{
		unsigned int index = iFirstOp;
		while (kFunctionOperators_pBuffer[index].op != 2 && kFunctionOperators_pBuffer[index].op != 3)
		{
			bool result;
			switch (kFunctionOperators_pBuffer[index].op)
			{
			case 7:
				{
					TreeOperand* operand = &kPlanes_pBuffer[kFunctionOperators_pBuffer[index + 1].op];
					result = context->WithinFrustum(operand);
				}
				break;
			case 8:
				{
					TreeOperand* operand = &kPlanes_pBuffer[kFunctionOperators_pBuffer[index + 1].op];
					result = !context->CompletelyWithinFrustum(operand);
				}
				break;
			default:
				result = false;
				break;
			}
			if (result)
				index = kFunctionOperators_pBuffer[index].jp;
			else
				index = kFunctionOperators_pBuffer[index].jf;
		}
		return kFunctionOperators_pBuffer[index].op == 2 ? true : false;
	}
	return true;
}

// @f4 0x141cf1260  bsmain/BSCompoundFrustum.cpp:895
namespace ns_BSCompoundFrustum_ProcessOcclusionShape {
class BSOcclusionShape {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t GetIsPlane() = 0;
};
uint64_t BSOcclusionBox_UpdateVertices(uint64_t);
uint64_t BSCompoundFrustum_ProcessMultiBound(uint64_t, uint64_t);
uint64_t BSCompoundFrustum_ProcessPlane(uint64_t, uint64_t);

uint64_t BSCompoundFrustum_ProcessOcclusionShape(uint64_t self, uint64_t apShape)
{
    const uint64_t callResult1 = reinterpret_cast<BSOcclusionShape*>(apShape)->GetIsPlane();
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        return BSCompoundFrustum_ProcessPlane(self, apShape);
    }
    BSOcclusionBox_UpdateVertices(apShape);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(apShape + 0x1d0);
    return BSCompoundFrustum_ProcessMultiBound(self, value4);
}
}   // namespace ns_BSCompoundFrustum_ProcessOcclusionShape

// @f4 0x141cf12c0  bsmain/BSCompoundFrustum.cpp:107
namespace ns_BSCompoundFrustum_SetCamera {
struct NiCamera;
struct BSCompoundFrustum;

struct NiTransform
{
	char m_Rotate[0x30];
};


struct NiCamera
{
	char pad00[0x70];
	NiTransform m_kWorld;
	float m_kWorld_m_Translate_x;
	float m_kWorld_m_Translate_y;
	unsigned int m_kWorld_m_Translate_z;
	char padac[0xb4];
	NiFrustum m_kViewFrustum;
};


struct BSCompoundFrustum
{
	char pad00[0x30];
	NiFrustumPlanes kViewFrustum;
	float kViewPosition_x;
	float kViewPosition_y;
	unsigned int kViewPosition_z;
	char padac[0x4];
	NiCamera* pCamera;
	char padb8[0x8];
	unsigned __int64 uc0;
	unsigned int iFirstOp;
	unsigned short ucc;
    void SetCamera(NiCamera* apArg1);
};

void NiFrustumPlanes_Set_NiFrustum(void*, void*, void*);

void BSCompoundFrustum::SetCamera(NiCamera* apCamera)
{
	if (apCamera)
	{
	NiFrustumPlanes_Set_NiFrustum(&kViewFrustum, &apCamera->m_kViewFrustum, &apCamera->m_kWorld);
	kViewPosition_x = apCamera->m_kWorld_m_Translate_x;
	kViewPosition_y = apCamera->m_kWorld_m_Translate_y;
	unsigned int ua82 = apCamera->m_kWorld_m_Translate_z;
	kViewPosition_z = ua82;
	}
	pCamera = apCamera;
	uc0 = 0;
	ucc = 0;
	iFirstOp = 0;
}
}   // namespace ns_BSCompoundFrustum_SetCamera

// @f4 0x141cf1340  bsmain/BSCompoundFrustum.cpp:131
namespace ns_BSCompoundFrustum_StartGroupIntersection {
extern "C" void BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(void* self, int count);

struct BSCompoundFrustum {
    uint64_t kPlanes_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    void* kFunctionOperators_pBuffer;
    uint64_t unk20;
    int kFunctionOperators_iSize;
    uint32_t unk2c;
    uint8_t unk30[0x94];
    int iFreeOp;
};

extern "C" void BSCompoundFrustum_StartGroupIntersection(BSCompoundFrustum* self)
{
    int count = self->iFreeOp + 1;
    if (count < self->kFunctionOperators_iSize) {
    } else {
        BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(reinterpret_cast<uint8_t*>(self) + 0x18, self->kFunctionOperators_iSize + 0xA);
    }
    uint32_t index = static_cast<uint32_t>(self->iFreeOp);
    uint64_t offset = static_cast<uint64_t>(index) * 3;
    int* data = reinterpret_cast<int*>(self->kFunctionOperators_pBuffer);
    data[offset] = 4;
    ++self->iFreeOp;
}
}   // namespace ns_BSCompoundFrustum_StartGroupIntersection

// @f4 0x141cf1390  bsmain/BSCompoundFrustum.cpp:142
namespace ns_BSCompoundFrustum_StartGroupUnion {
extern "C" void BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(void* self, int count);

struct BSCompoundFrustum {
    uint8_t unk00[0x18];
    int* kFunctionOperators_pBuffer;
    uint8_t unk20[0x8];
    int kFunctionOperators_iSize;
    uint8_t unk2c[0x98];
    int iFreeOp;
    uint8_t unkc8[0x5];
    uint8_t bPrethreaded;
};

extern "C" void BSCompoundFrustum_StartGroupUnion(BSCompoundFrustum* self)
{
    int next = self->iFreeOp + 1;
    if (next >= self->kFunctionOperators_iSize) {
        BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(&self->kFunctionOperators_pBuffer, self->kFunctionOperators_iSize + 10);
    }
    uint64_t idx = static_cast<uint32_t>(self->iFreeOp);
    self->bPrethreaded = 0;
    self->kFunctionOperators_pBuffer[idx * 3] = 5;
    self->iFreeOp = self->iFreeOp + 1;
}
}   // namespace ns_BSCompoundFrustum_StartGroupUnion

// @f4 0x141cf13f0  bsmain/BSCompoundFrustum.cpp:156
namespace ns_BSCompoundFrustum_EndGroup {
// A 12-byte record whose first dword is its kind.
struct Record {
    uint32_t kind;
    uint32_t unk04;
    uint32_t unk08;
};

// BSTArray<Record> with its resize member.
struct RecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    Record& operator[](uint32_t index) { return static_cast<Record*>(data)[index]; }
    bool BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(uint32_t newSize);
};

struct BSCompoundFrustum {
    void* kPlanes_pBuffer;
    void* unk08;
    void* unk10;
    RecordArray kFunctionOperators;   // +0x18
    uint8_t unk30[0x94];
    int32_t iFreeOp;         // +0xc4
    uint32_t iFirstOp;
    uint8_t bSkipViewFrustum;
    uint8_t bPrethreaded;       // +0xcd

    void BSCompoundFrustum_EndGroup();
};

// Appends a record of kind 6, growing the array by ten when it is full.
void BSCompoundFrustum::BSCompoundFrustum_EndGroup()
{
    if (iFreeOp + 1 >= static_cast<int32_t>(kFunctionOperators.size))
        kFunctionOperators.BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(kFunctionOperators.size + 10);
    bPrethreaded = 0;
    kFunctionOperators[iFreeOp].kind = 6;
    ++iFreeOp;
}
}   // namespace ns_BSCompoundFrustum_EndGroup

// @f4 0x141cf15a0  bsmain/BSCompoundFrustum.cpp:211
namespace ns_BSCompoundFrustum_AddOcclusionShapeIfVisible {
// src: reasoned (an object with a ready check in virtual slot 40)
class Object
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();

    virtual bool GetIsPlane(); // slot 40

    uint8_t  unk008[0x48];
    int32_t  kCullResult;   // 0x50: 1 accepted, 2 rejected
    uint8_t  unk054[0x17C];
    void*    owner;   // 0x1D0
};

// src: reasoned
struct BSCompoundFrustum
{
    bool BSCompoundFrustum_ProcessPlane(Object* object);
    bool BSCompoundFrustum_ProcessMultiBound(void* owner);
};

void BSOcclusionBox_UpdateVertices(Object* object);

// src: reasoned
struct Manager
{
    void BSCompoundFrustum_AddOcclusionShapeIfVisible(Object* object, BSCompoundFrustum* filter);
    void BSCompoundFrustum_AddOcclusionPlane(Object* object);
    bool BSCompoundFrustum_AddOcclusionBox(Object* object);
};

// Handles an object: a ready, accepted object that passes the filter is processed; otherwise it is prepared and
// its state set to accepted (1) or rejected (2).
void Manager::BSCompoundFrustum_AddOcclusionShapeIfVisible(Object* apShape, BSCompoundFrustum* apCompoundFrustum)
{
    if (apShape->GetIsPlane())
    {
        if (apShape->kCullResult == 1 && (!apCompoundFrustum || apCompoundFrustum->BSCompoundFrustum_ProcessPlane(apShape)))
        {
            BSCompoundFrustum_AddOcclusionPlane(apShape);
        }
        return;
    }
    bool bvis = false;
    BSOcclusionBox_UpdateVertices(apShape);
    if (!apCompoundFrustum || apCompoundFrustum->BSCompoundFrustum_ProcessMultiBound(apShape->owner))
    {
        bvis = BSCompoundFrustum_AddOcclusionBox(apShape);
    }
    apShape->kCullResult = bvis ? 1 : 2;
}
}   // namespace ns_BSCompoundFrustum_AddOcclusionShapeIfVisible

// @f4 0x141cf1660  bsmain/BSCompoundFrustum.cpp:242
namespace ns_BSCompoundFrustum_AddOcclusionShapeIfBaseVisible {
class NiCamera {
    unsigned char spatialState[0xa0];
public:
    NiPoint3 m_kWorld_m_Translate;
};



class BSOcclusionShape : public NiObject {
    unsigned char shapeState[0x50 - sizeof(NiObject)];

public:
    enum Visibility { Untested, Visible, Hidden };
    virtual bool IsPlane() const = 0;
    Visibility kCullResult;
};

class BSOcclusionPlane : public BSOcclusionShape {
public:
    bool WithinFrustumDistFirst(const NiFrustumPlanes& planes, const NiPoint3& position);
};

class BSOcclusionBox : public BSOcclusionShape {
public:
    bool WithinFrustum(const NiCamera& camera, const NiFrustumPlanes& planes);
};

namespace BSCoreUtils { struct BSCPUFeatures; }


class BSCompoundFrustum {
public:
    void AddOcclusionShapeIfBaseVisible(BSOcclusionShape* shape, const NiFrustumPlanes& baseFrustum, bool& startGroup);
    void StartGroupIntersection();
    void AddOcclusionPlane(BSOcclusionPlane* plane);
    bool AddOcclusionBox(BSOcclusionBox* box);

private:
    struct FunctionOp;
    BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator> kPlanes;
    BSTArray<FunctionOp, BSTArrayHeapAllocator> kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    const NiCamera* pCamera;
    const BSCoreUtils::BSCPUFeatures* pCPUFeatures;
    unsigned int iFreePlane;
    unsigned int iFreeOp;
};

// src: PC_PDB_2019 0x141cf1660
void BSCompoundFrustum::AddOcclusionShapeIfBaseVisible(BSOcclusionShape* apShape, const NiFrustumPlanes& aViewPlanes, bool& abAddIntersection)
{
    if (apShape->IsPlane()) {
        BSOcclusionPlane* plane = static_cast<BSOcclusionPlane*>(apShape);
        if (plane->kCullResult == BSOcclusionShape::Visible ||
            (plane->kCullResult == BSOcclusionShape::Untested && plane->WithinFrustumDistFirst(aViewPlanes, pCamera->m_kWorld_m_Translate))) {
            if (abAddIntersection) {
                StartGroupIntersection();
                abAddIntersection = false;
            }
            AddOcclusionPlane(plane);
        }
    } else {
        BSOcclusionBox* box = static_cast<BSOcclusionBox*>(apShape);
        bool bvis = false;
        if (box->kCullResult == BSOcclusionShape::Visible ||
            (box->kCullResult == BSOcclusionShape::Untested && box->WithinFrustum(*pCamera, aViewPlanes))) {
            if (abAddIntersection)
                StartGroupIntersection();
            const unsigned int operationsBeforeBox = iFreeOp;
            bvis = AddOcclusionBox(box);
            if (abAddIntersection) {
                if (operationsBeforeBox == iFreeOp)
                    --iFreeOp;
                else
                    abAddIntersection = false;
            }
        }
        box->kCullResult = bvis ? BSOcclusionShape::Visible : BSOcclusionShape::Hidden;
    }
}
}   // namespace ns_BSCompoundFrustum_AddOcclusionShapeIfBaseVisible

// @f4 0x141cf1d60  bsmain/BSCompoundFrustum.cpp:452
namespace ns_BSCompoundFrustum_AddOcclusionBox {
// src: PC_PDB_2019 0x141cf1d60


struct BSCompoundFrustum_FunctionOp {
    int op;
    uint32_t jp;
    uint32_t jf;
};

struct BSTArray_BSCompoundFrustum_FunctionOp {
    BSCompoundFrustum_FunctionOp* pBuffer; // +0x00 (+0x18)
    uint64_t unk08;  // +0x08 (+0x20)
    int iSize;    // +0x10 (+0x28)
    int unk14;       // +0x14 (+0x2c)
};


struct BSCompoundFrustum {
    NiFrustumPlanes* kPlanes_pBuffer;   // +0x00
    uint64_t unk08;         // +0x08
    int kPlanes_iSize;     // +0x10
    uint32_t unk14;         // +0x14
    BSTArray_BSCompoundFrustum_FunctionOp kFunctionOperators;     // +0x18
    uint8_t unk30[0x80];    // +0x30..+0xaf
    NiCamera* pCamera;            // +0xb0
    uint64_t pCPUFeatures;         // +0xb8
    uint32_t iFreePlane;     // +0xc0
    uint32_t iFreeOp;        // +0xc4
    bool BSCompoundFrustum_AddOcclusionBox(BSOcclusionBox* box);
};

extern "C" {
    __declspec(thread) extern uint32_t etMemContextS;
    void BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(BSCompoundFrustum* self, int newCap);
    bool BSOcclusionBox_GetFrustumPlanes(BSOcclusionBox* box, void* arg2, NiFrustumPlanes* p0, NiFrustumPlanes* p1);
    void BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(BSTArray_BSCompoundFrustum_FunctionOp* ops, int newCap);
}

struct ScopedMemTag {
    uint32_t old;
    ScopedMemTag(uint32_t tag) {
        old = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedMemTag() {
        etMemContextS = old;
    }
};

bool BSCompoundFrustum::BSCompoundFrustum_AddOcclusionBox(BSOcclusionBox* apBox) {
    ScopedMemTag memTag(0x18);

    if ((int)iFreePlane + 2 >= kPlanes_iSize) {
        BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(this, kPlanes_iSize + 4);
    }
    bool bresult = BSOcclusionBox_GetFrustumPlanes(apBox, pCamera, &kPlanes_pBuffer[iFreePlane], &kPlanes_pBuffer[iFreePlane + 1]);
    if (bresult) {
        if ((int)iFreeOp + 6 >= kFunctionOperators.iSize) {
            BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(&kFunctionOperators, kFunctionOperators.iSize + 10);
        }
        kFunctionOperators.pBuffer[iFreeOp++].op = 5;
        kFunctionOperators.pBuffer[iFreeOp++].op = 8;
        kFunctionOperators.pBuffer[iFreeOp++].op = iFreePlane;
        kFunctionOperators.pBuffer[iFreeOp++].op = 8;
        kFunctionOperators.pBuffer[iFreeOp++].op = iFreePlane + 1;
        kFunctionOperators.pBuffer[iFreeOp++].op = 6;
        iFreePlane += 2;
    }

    return bresult;
}
}   // namespace ns_BSCompoundFrustum_AddOcclusionBox

// @f4 0x141cf1ee0  bsmain/BSCompoundFrustum.cpp:499
namespace ns_BSCompoundFrustum_AddCompoundFrustum {
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct NiPlane {
    NiPoint3 m_kNormal;
    float m_fConstant;
};
struct NiFrustumPlanes {
    NiPlane planes[6];
    unsigned activePlanes, state[3];
    NiFrustumPlanes& operator=(const NiFrustumPlanes& other) {
        for (unsigned i = 0; i < 6; ++i) planes[i] = other.planes[i];
        activePlanes = other.activePlanes;
        for (unsigned i = 0; i < 3; ++i) state[i] = other.state[i];
        return *this;
    }
};
struct FrustumOp {
    int operation, onPass, onFail;
};
template<class T> struct FrustumArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](unsigned i) const { return static_cast<T*>(data)[i]; }
};
typedef FrustumArray<NiFrustumPlanes> FrustumPlaneArray;
typedef FrustumArray<FrustumOp> FrustumOpArray;
struct BSCompoundFrustum {
    enum { Portal = 7, Occlusion = 8 };
    void Append(const BSCompoundFrustum* src);
    FrustumPlaneArray kPlanes;
    FrustumOpArray kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    const struct NiCamera* pCamera;
    const struct BSCPUFeatures* pCPUFeatures;
    int iFreePlane, iFreeOp, iFirstOp;
    bool bSkipViewFrustum, bPrethreaded;
};
extern void BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(FrustumOpArray*, unsigned);
extern void BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(FrustumPlaneArray*, unsigned);

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    void restore() { etMemContextS = previous; }
};
// src: reasoned from the compound frustum plane and operator arrays
void BSCompoundFrustum::Append(const BSCompoundFrustum* apFrustum) {
    MemoryContext context(24);
    if (iFreeOp + apFrustum->iFreeOp + 1 >= static_cast<int>(kFunctionOperators.size)) {
        int needed = apFrustum->iFreeOp + 1;
        BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(&kFunctionOperators, kFunctionOperators.size + (needed > 10 ? needed : 10));
    }
    if (iFreePlane + apFrustum->iFreePlane + 1 >= static_cast<int>(kPlanes.size)) {
        int needed = apFrustum->iFreePlane + 1;
        BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(&kPlanes, kPlanes.size + (needed > 4 ? needed : 4));
    }
    bPrethreaded = false;
    for (int i = 0; i < apFrustum->iFreeOp; ++i)
        kFunctionOperators[static_cast<unsigned>(iFreeOp + i)].operation = apFrustum->kFunctionOperators[static_cast<unsigned>(i)].operation;
    for (int i = 0; i < apFrustum->iFreePlane; ++i)
        kPlanes[static_cast<unsigned>(iFreePlane + i)] = apFrustum->kPlanes[static_cast<unsigned>(i)];
    if (iFreePlane) {
        for (int i = iFreeOp; i < iFreeOp + apFrustum->iFreeOp; ++i) {
            int op = kFunctionOperators[static_cast<unsigned>(i)].operation;
            if (op == Portal || op == Occlusion) {
                kFunctionOperators[static_cast<unsigned>(i + 1)].operation += iFreePlane;
                ++i;
            }
        }
    }
    iFreeOp += apFrustum->iFreeOp;
    iFreePlane += apFrustum->iFreePlane;
    context.restore();
}
}   // namespace ns_BSCompoundFrustum_AddCompoundFrustum

// @f4 0x141cf2150  bsmain/BSCompoundFrustum.cpp:555
namespace ns_BSCompoundFrustum_ShiftOps {
// src: PC_PDB_2019 0x141cf2150
struct BSCompoundFrustum_FunctionOp {
    int op;
    int jp;
    int jf;
};

struct BSCompoundFrustum_FunctionOpArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(unsigned int aiNewSize);
    BSCompoundFrustum_FunctionOp& operator[](unsigned int i) { return static_cast<BSCompoundFrustum_FunctionOp*>(data)[i]; }
};



struct NiFrustumPlanesArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSCompoundFrustum {
    NiFrustumPlanesArray kPlanes;
    BSCompoundFrustum_FunctionOpArray kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    NiCamera* pCamera;
    void* pCPUFeatures;
    int iFreePlane;
    int iFreeOp;
    int iFirstOp;
    bool bSkipViewFrustum;
    bool bPrethreaded;

    void ShiftOps(int aiShift, bool abFillNoop);
};

void BSCompoundFrustum::ShiftOps(int aiShift, bool abFillNoop)
{
    if (aiShift > 0) {
        if (iFreeOp + aiShift >= static_cast<int>(kFunctionOperators.size)) {
            int grow = aiShift > 10 ? aiShift : 10;
            kFunctionOperators.SetSize(kFunctionOperators.size + grow);
        }
        int i = iFreeOp + aiShift - 1;
        for (; i >= aiShift; --i)
            kFunctionOperators[i].op = kFunctionOperators[i - aiShift].op;
        if (abFillNoop) {
            for (; i > 0; --i)
                kFunctionOperators[i].op = 0;
        }
        iFreeOp += aiShift;
    } else if (aiShift < 0) {
        aiShift = -aiShift;
        if (iFreeOp > aiShift) {
            for (int i = 0; i < iFreeOp - aiShift; ++i)
                kFunctionOperators[i].op = kFunctionOperators[i + aiShift].op;
            iFreeOp -= aiShift;
        } else {
            iFreeOp = 0;
        }
    }
}
}   // namespace ns_BSCompoundFrustum_ShiftOps

// @f4 0x141cf22a0  bsmain/BSCompoundFrustum.cpp:602
namespace ns_BSCompoundFrustum_MakeIntoUnion {


namespace BSCoreUtils { struct BSCPUFeatures; }

class NiFrustumPlanesArray : public BSTArrayHeapAllocator, public BSTArrayBase {};

struct BSCompoundFrustum_FunctionOp {
    enum Code { GroupIntersection = 4, GroupUnion, EndGroup };
    Code code;
    unsigned int argument1;
    unsigned int argument2;
};

class BSCompoundFrustum_FunctionOpArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    BSCompoundFrustum_FunctionOp& operator[](unsigned int index) {
        return static_cast<BSCompoundFrustum_FunctionOp*>(data)[index];
    }
};

struct BSCompoundFrustum {
    void MakeIntoUnion();
    void ShiftOps(int shift, bool clearNew);

private:
    typedef BSCompoundFrustum_FunctionOp FunctionOp;

    void EnsureOperationSpace() {
        if (iFreeOp + 1 >= static_cast<int>(kFunctionOperators.size))
            kFunctionOperators.SetSize(kFunctionOperators.size + 10);
    }
    NiFrustumPlanesArray kPlanes;
    BSCompoundFrustum_FunctionOpArray kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    const NiCamera* pCamera;
    const BSCoreUtils::BSCPUFeatures* pCPUFeatures;
    int iFreePlane;
    int iFreeOp;
};

inline void BSCompoundFrustum::ShiftOps(int shift, bool clearNew) {
    if (shift > 0) {
        if (iFreeOp + shift >= static_cast<int>(kFunctionOperators.size)) {
            const int growth = shift > 10 ? shift : 10;
            kFunctionOperators.SetSize(kFunctionOperators.size + growth);
        }

        int index = iFreeOp + shift - 1;
        for (; index >= shift; --index)
            kFunctionOperators[index].code = kFunctionOperators[index - shift].code;
        if (clearNew) {
            for (; index > 0; --index)
                kFunctionOperators[index].code = static_cast<FunctionOp::Code>(0);
        }
        iFreeOp += shift;
    } else if (shift < 0) {
        const int removed = -shift;
        if (iFreeOp <= removed) {
            iFreeOp = 0;
        } else {
            for (int index = 0; index < iFreeOp - removed; ++index)
                kFunctionOperators[index].code = kFunctionOperators[index + removed].code;
            iFreeOp -= removed;
        }
    }
}

// src: PC_PDB_2019 0x141cf22a0
void BSCompoundFrustum::MakeIntoUnion() {
    if (kFunctionOperators[0].code == FunctionOp::GroupUnion) {
        int depth = 1;
        int opindex = 1;
        while (depth > 0 && opindex < iFreeOp) {
            switch (kFunctionOperators[opindex].code) {
            case FunctionOp::GroupIntersection:
            case FunctionOp::GroupUnion:
                ++depth;
                break;
            case FunctionOp::EndGroup:
                --depth;
                break;
            }
            ++opindex;
        }
        if (opindex == iFreeOp && depth == 0) {
            --iFreeOp;
            return;
        }
    }

    EnsureOperationSpace();
    ShiftOps(1, false);
    kFunctionOperators[0].code = FunctionOp::GroupUnion;
}
}   // namespace ns_BSCompoundFrustum_MakeIntoUnion

// @f4 0x141cf23b0  bsmain/BSCompoundFrustum.cpp:656
namespace ns_BSCompoundFrustum_MakeIntoIntersection {
// One entry of the type sequence.  src: reasoned name
struct BSCompoundFrustum_FunctionOp {
    int32_t op;   // +0x00
    int32_t jp;     // +0x04
    int32_t jf;     // +0x08
};

// The object owning the type sequence.  src: reasoned name
struct BSCompoundFrustum {
    uint8_t pad0[0x18];
    BSCompoundFrustum_FunctionOp* kFunctionOperators_pBuffer;        // +0x18
    uint8_t pad20[0x08];
    int32_t kFunctionOperators_iSize;  // +0x28
    uint8_t pad2c[0xc4 - 0x2c];
    int32_t iFreeOp;     // +0xc4
    void MakeIntoIntersection();
};

extern "C" void BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(BSCompoundFrustum_FunctionOp** dataSlot, uint32_t newCapacity);

// Consumes a balanced type run from the front or pushes a new run start.  src: reasoned name
void BSCompoundFrustum::MakeIntoIntersection()
{
    BSCompoundFrustum_FunctionOp* data = kFunctionOperators_pBuffer;
    if (data->op == 4) {
        int32_t depth = 1;
        int32_t opindex;
        for (opindex = 1; depth > 0 && opindex < iFreeOp; ++opindex) {
            int32_t v = data[(uint32_t)opindex].op;
            if (v >= 4) {
                if (v > 5) {
                    if (v == 6)
                        --depth;
                } else
                    ++depth;
            }
        }
        if (opindex == iFreeOp && depth == 0) {
            iFreeOp = iFreeOp - 1;
            return;
        }
    }
    if (iFreeOp + 1 >= kFunctionOperators_iSize)
        BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(&kFunctionOperators_pBuffer, kFunctionOperators_iSize + 0xa);
    if (iFreeOp + 1 >= kFunctionOperators_iSize)
        BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(&kFunctionOperators_pBuffer, kFunctionOperators_iSize + 0xa);
    for (int32_t j = iFreeOp; j >= 1; --j)
        kFunctionOperators_pBuffer[(uint32_t)j].op = kFunctionOperators_pBuffer[(uint32_t)(j - 1)].op;
    BSCompoundFrustum_FunctionOp* d = kFunctionOperators_pBuffer;
    ++iFreeOp;
    d->op = 4;
}
}   // namespace ns_BSCompoundFrustum_MakeIntoIntersection

// @f4 0x141cf24c0  bsmain/BSCompoundFrustum.cpp:713
namespace ns_BSCompoundFrustum_BuildForPortal {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiPlane {
  NiPoint3 normal;
  float constant;
};
struct NiFrustumPlanes {
  NiPlane m_akCullingPlanes[6];
  unsigned m_uiActivePlanes;
  float frustumState[3];
};
struct BSCompoundFrustum_FunctionOp {
  unsigned op, jp, jf;
};
struct BSPortal {
  char geometry[0x108];
  bool bDisabledPlanes[4];
  bool BSOcclusionPlane_WithinFrustumFullTest(const NiFrustumPlanes &);
  unsigned openEdges() const {
    return (((((!bDisabledPlanes[3] * 2u) | !bDisabledPlanes[2]) * 2u) |
             !bDisabledPlanes[1]) *
            2u) |
           !bDisabledPlanes[0];
  }
};
struct OperatorArray {
  BSCompoundFrustum_FunctionOp *data;
  unsigned size, capacity;
  void *allocator;
  void BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(unsigned);
};
struct BSCompoundFrustum {
  NiFrustumPlanes *kPlanes_pBuffer;
  unsigned kPlanes_iAllocSize, allocation;
  void *planeStorage;
  OperatorArray kFunctionOperators;
  char frustumState[0x90];
  unsigned iFreePlane;
  int iFreeOp;
  void BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(unsigned);
  void BSCompoundFrustum_RemoveEmptyGroups();
  // src: FNV twin BSCompoundFrustum::BuildForPortal.
  void BuildForPortal(const BSCompoundFrustum &source, BSPortal *portal);
};
void BSCompoundFrustum::BuildForPortal(const BSCompoundFrustum &apExistingFrustum,
                                       BSPortal *apPortal) {
  int opOffset = 0, frustumOffset = 0;
  int iopcount = apExistingFrustum.iFreeOp;
  kFunctionOperators.BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(iopcount);
  BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(apExistingFrustum.iFreePlane);
  for (int i = 0; i < iopcount; ++i) {
    switch (apExistingFrustum.kFunctionOperators.data[unsigned(i)].op) {
    case 7:
    case 8: {
      bool intersect = apPortal->BSOcclusionPlane_WithinFrustumFullTest(
          apExistingFrustum.kPlanes_pBuffer[apExistingFrustum.kFunctionOperators.data[unsigned(i + 1)].op]);
      kFunctionOperators.data[unsigned(i - opOffset)].op =
          apExistingFrustum.kFunctionOperators.data[unsigned(i)].op;
      ++iFreeOp;
      kFunctionOperators.data[unsigned(i - opOffset + 1)].op = iFreePlane;
      ++iFreeOp;
      const NiFrustumPlanes &original =
          apExistingFrustum.kPlanes_pBuffer[apExistingFrustum.kFunctionOperators.data[unsigned(i + 1)].op];
      kPlanes_pBuffer[unsigned(apExistingFrustum.kFunctionOperators.data[unsigned(i + 1)].op - frustumOffset)] =
          original;
      ++iFreePlane;
      if (intersect && apPortal->openEdges() == 15)
        kPlanes_pBuffer[unsigned(apExistingFrustum.kFunctionOperators.data[unsigned(i + 1)].op - frustumOffset)]
            .m_uiActivePlanes = 0;
      ++i;
      break;
    }
    default:
      kFunctionOperators.data[unsigned(i - opOffset)].op =
          apExistingFrustum.kFunctionOperators.data[unsigned(i)].op;
      ++iFreeOp;
      break;
    }
  }
  iFreeOp = iopcount - opOffset;
  BSCompoundFrustum_RemoveEmptyGroups();
}
}   // namespace ns_BSCompoundFrustum_BuildForPortal

// @f4 0x141cf2770  bsmain/BSCompoundFrustum.cpp:795
namespace ns_BSCompoundFrustum_GetActivePlaneState {
struct NiFrustumPlanes
{
    uint8_t unk00[0x60];
    uint32_t m_uiActivePlanes;
    uint8_t unk64[0x0c];
};

struct BSCompoundFrustum
{
    NiFrustumPlanes* kPlanes_pBuffer;
    uint8_t unk08[0x08];
    uint32_t kPlanes_iSize;
    uint8_t unk14[0x7c];
    uint32_t kViewFrustum_m_uiActivePlanes;
    uint8_t unk94[0x2c];
    uint32_t iFreePlane;
    void GetActivePlaneState(uint32_t* __restrict values, unsigned int auiBufferSize);
};

void BSCompoundFrustum::GetActivePlaneState(uint32_t* __restrict apPlaneState, unsigned int auiBufferSize)
{
    uint32_t limit = iFreePlane;
    apPlaneState[0] = kViewFrustum_m_uiActivePlanes;
    if (kPlanes_iSize < limit)
        limit = kPlanes_iSize;

    NiFrustumPlanes* bone = kPlanes_pBuffer;
    uint32_t* pend = apPlaneState + limit;
    if (apPlaneState != pend)
    {
        do
        {
            uint32_t boneValue = bone->m_uiActivePlanes;
            ++apPlaneState;
            ++bone;
            *apPlaneState = boneValue;
        } while (apPlaneState != pend);
    }
}
}   // namespace ns_BSCompoundFrustum_GetActivePlaneState

// @f4 0x141cf27c0  bsmain/BSCompoundFrustum.cpp:825
namespace ns_BSCompoundFrustum_SetActivePlaneState {
struct NiFrustumPlanes
{
    uint8_t unk00[0x60];
    uint32_t m_uiActivePlanes;
    uint8_t unk64[0x0c];
};

struct BSCompoundFrustum
{
    NiFrustumPlanes* kPlanes_pBuffer;
    uint8_t unk08[0x08];
    uint32_t kPlanes_iSize;
    uint8_t unk14[0x7c];
    uint32_t kViewFrustum_m_uiActivePlanes;
    uint8_t unk94[0x2c];
    uint32_t iFreePlane;
    void SetActivePlaneState(uint32_t* values, unsigned int auiBufferSize);
};

void BSCompoundFrustum::SetActivePlaneState(uint32_t* apPlaneState, unsigned int auiBufferSize)
{
    uint32_t limit = iFreePlane;
    kViewFrustum_m_uiActivePlanes = apPlaneState[0];
    if (kPlanes_iSize < limit)
        limit = kPlanes_iSize;

    NiFrustumPlanes* bone = kPlanes_pBuffer;
    uint32_t* pend = apPlaneState + limit;
    if (apPlaneState != pend)
    {
        do
        {
            ++apPlaneState;
            bone->m_uiActivePlanes = *apPlaneState;
            ++bone;
        } while (apPlaneState != pend);
    }
}
}   // namespace ns_BSCompoundFrustum_SetActivePlaneState

// @f4 0x141cf2810  bsmain/BSCompoundFrustum.cpp:970
namespace ns_BSCompoundFrustum_RemoveEmptyGroups {
struct BSCompoundFrustum_FunctionOp {int op;int jp,jf;};
struct BSCompoundFrustum {char kPlanes[0x18];BSCompoundFrustum_FunctionOp* kFunctionOperators_pBuffer;char unknown20[0xa4];int iFreeOp;void BSCompoundFrustum_RemoveEmptyGroups();};
void BSCompoundFrustum::BSCompoundFrustum_RemoveEmptyGroups() {
 int original = 0;
 int ioldfreeop = iFreeOp;
 for (int i = 0; i < iFreeOp; i++) {
  while (i < iFreeOp && iFreeOp > 0 && (kFunctionOperators_pBuffer[(unsigned)(i + original)].op == 4 || kFunctionOperators_pBuffer[(unsigned)(i + original)].op == 5) && kFunctionOperators_pBuffer[(unsigned)(i + original + 1)].op == 6) {
   original += 2;
   iFreeOp -= 2;
  }
  if (i + original < ioldfreeop) {
   int* source = &kFunctionOperators_pBuffer[(unsigned)(i + original)].op;
   kFunctionOperators_pBuffer[(unsigned)(i)].op = *source;
   if (kFunctionOperators_pBuffer[(unsigned)(i)].op == 7 || kFunctionOperators_pBuffer[(unsigned)(i)].op == 8) {
    int* next = &kFunctionOperators_pBuffer[(unsigned)(i + original + 1)].op;
    kFunctionOperators_pBuffer[(unsigned)(i + 1)].op = *next;
    i++;
   }
  }
 }
}
}   // namespace ns_BSCompoundFrustum_RemoveEmptyGroups

// @f4 0x141cf2db0  bsmain/BSCompoundFrustum.cpp:1273
extern "C" __declspec(dllimport) void __stdcall DebugBreak();

void BSCompoundFrustum_VerifyGroups(int64_t self)
{
    int op;
    int igroupstack;
    uint32_t i;

    igroupstack = 0;
    i = 0;
    if (0 < ((fields::BSCompoundFrustum *)self)->iFreeOp) {
        do {
            op = *(int*)(*(int64_t *)&((fields::BSCompoundFrustum *)self)->kFunctionOperators_pBuffer + (uint64_t)i * 0xc);
            if ((unsigned int)(op - 4) > 1) {
                if (op == 6) {
                    igroupstack = igroupstack - 1;
                }
                else if ((unsigned int)(op - 7) <= 1) {
                    i = i + 1;
                }
            }
            else {
                igroupstack = igroupstack + 1;
            }
            if (igroupstack < 0) {
                DebugBreak();
            }
            i = i + 1;
        } while ((int)i < ((fields::BSCompoundFrustum *)self)->iFreeOp);
        if (igroupstack != 0) {
            DebugBreak();
        }
    }
}

// @f4 0x141cf2e30  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_ctor

// @f4 0x141cf2e50  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141cf2e70  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_dtor {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_dtor

// @f4 0x141cf2eb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_dtor {
struct NiFrustumPlanes;  // NiFrustumPlanes
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>
struct NiFrustumPlanesArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiFrustumPlanesArray::BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_dtor

// @f4 0x141cf2f10
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSCompoundFrustum_dtor(void*, int);

void* BSCompoundFrustum_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSCompoundFrustum_dtor(apArg1, apArg2);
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

// @f4 0x141cf2f70  bscore/win32/bscoreutils_win32.inl:1321
#pragma push_macro("BIT")
namespace ns_BSGetCPUFeatures {
namespace BSCoreUtils {
struct BSCPUFeatures {
  bool bLongMode;
  bool FPU;
  bool MMX;
  bool MMXEXT;
  bool SSE;
  bool SSE2;
  bool SSE3;
  bool SSSE3;
  bool SSE41;
  bool SSE42;
  bool SSE4a;
  bool AVX;
  bool AVX2;
  bool AVX512;
  bool AVX512DQ;
  bool AVX512PF;
  bool AVX512ER;
  bool AVX512CD;
  bool AVX512BW;
  bool AVX512VL;
  bool AES;
  bool ADX;
  bool SHA;
  bool XOP;
  bool FMA3;
  bool FMA4;
};
}
extern BSCoreUtils::BSCPUFeatures pCPUFeatures_BSCompoundFrustum;
extern bool bBSCPUFeaturesInitialized;
#define BIT(x, n) (((x) & (1 << (n))) != 0)

// src: PC_PDB_2019 0x141cf2f70
const BSCoreUtils::BSCPUFeatures *const BSGetCPUFeatures() {
  if (!bBSCPUFeaturesInitialized) {
    BSCoreUtils::BSCPUFeatures &f = pCPUFeatures_BSCompoundFrustum;
    int info[4];
    __cpuid(info, 0);
    int nIds = info[0];
    if (nIds >= 1) {
      __cpuid(info, 1);
      f.SSE3 = BIT(info[2], 0);
      f.SSSE3 = BIT(info[2], 9);
      f.FMA3 = BIT(info[2], 12);
      f.SSE41 = BIT(info[2], 19);
      f.SSE42 = BIT(info[2], 20);
      f.AES = BIT(info[2], 25);
      f.AVX = BIT(info[2], 28);
      f.MMX = BIT(info[3], 23);
      f.SSE = BIT(info[3], 25);
      f.SSE2 = BIT(info[3], 26);
    }
    if (nIds >= 7) {
      __cpuid(info, 7);
      f.AVX2 = BIT(info[1], 5);
      f.AVX512 = BIT(info[1], 16);
      f.AVX512DQ = BIT(info[1], 17);
      f.ADX = BIT(info[1], 19);
      f.AVX512PF = BIT(info[1], 26);
      f.AVX512ER = BIT(info[1], 27);
      f.AVX512CD = BIT(info[1], 28);
      f.SHA = BIT(info[1], 29);
      f.AVX512BW = BIT(info[1], 30);
      f.AVX512VL = BIT(info[1], 31);
    }
    __cpuid(info, 0x80000000);
    if ((unsigned)info[0] >= 0x80000001) {
      __cpuid(info, 0x80000001);
      f.SSE4a = BIT(info[2], 6);
      f.XOP = BIT(info[2], 11);
      f.FMA4 = BIT(info[2], 16);
      f.FPU = BIT(info[3], 0);
      f.MMXEXT = BIT(info[3], 22);
      f.bLongMode = BIT(info[3], 29);
    }
    bBSCPUFeaturesInitialized = true;
  }
  return &pCPUFeatures_BSCompoundFrustum;
}
}   // namespace ns_BSGetCPUFeatures
#pragma pop_macro("BIT")

// @f4 0x141cf3170  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_Clear {
struct BSCompoundFrustum_FunctionOp;  // BSCompoundFrustum::FunctionOp

// BSTArray<BSCompoundFrustum::FunctionOp, BSTArrayHeapAllocator>
struct BSCompoundFrustum_FunctionOpArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSCompoundFrustum_FunctionOpArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_Clear

// @f4 0x141cf31a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_Clear {
struct NiFrustumPlanes;  // NiFrustumPlanes

// BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>
struct NiFrustumPlanesArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiFrustumPlanesArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_Clear

// @f4 0x141cf31e0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_ConstructDefaultItems {
class NiPlane;
extern NiPlane* NiPlane_ctor(NiPlane*) throw();

class NiPlane {
    float m_kNormal[3];
    float m_fConstant;
public:
    NiPlane() { NiPlane_ctor(this); }
};

class __declspec(align(16)) NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes;
    unsigned m_uiBasePlaneStates;
public:
    NiFrustumPlanes() : m_uiActivePlanes(63), m_uiBasePlaneStates(63) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141cf31e0
void BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    NiFrustumPlanes* ploc = static_cast<NiFrustumPlanes*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) NiFrustumPlanes;
}
}   // namespace ns_BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x141cf3250  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSCompoundFrustum()
{
}

// @f4 0x141cf3260  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x141cf3270  bsmain/BSOcclusionPlane.h:124
struct BSOcclusionPlane_GetChildSide_Struct
{
    uint8_t unk00[0x118];
    uint64_t unk118;
};

extern "C" uint32_t BSOcclusionPlane_GetChildSide(BSOcclusionPlane_GetChildSide_Struct* self)
{
    uint32_t result = 3;
    if (self->unk118 != 0)
    {
        result = 1;
    }
    return result;
}

// @f4 0x141cf3290  bsmain/BSOcclusionPlane.h:118
namespace ns_BSOcclusionPlane_GetLinkedPlane {
struct BSOcclusionPlane
{
    void* BSOcclusionPlane_GetLinkedPlane(int32_t index) const;

    uint8_t unk00[0x110];
    void* items[1]; // 0x110
};

// Returns the item at the index.
void* BSOcclusionPlane::BSOcclusionPlane_GetLinkedPlane(int32_t akConnection) const
{
    return items[akConnection];
}
}   // namespace ns_BSOcclusionPlane_GetLinkedPlane

// @f4 0x141cf32a0  bsmain/BSOcclusionPlane.h:128
// Reasoned: 2 while the object at 0x110 is missing, else 0.
struct BSOcclusionPlane_GetParentSide_Object
{
    uint32_t BSOcclusionPlane_GetParentSide() const;

    uint8_t unk000[0x110];
    void*   object; // 0x110
};

uint32_t BSOcclusionPlane_GetParentSide_Object::BSOcclusionPlane_GetParentSide() const
{
    return object ? BSOcclusionPlane::BSOP_LINK_XNEG : BSOcclusionPlane::BSOP_LINK_ZNEG;
}

// @f4 0x141cf32c0  bsmain/BSOcclusionPlane.h:134
// src: PDB 1.10.155 name BSOcclusionPlane::QEdgeVisibleState.
struct FlagsObject {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t kHalfExtents; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8;
    uint64_t unk0C0; uint64_t unk0C8; uint64_t kCachedPlanes_m_Pad; uint64_t unk0D8;
    uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8;
    uint64_t unk100;
    uint8_t f108;
    uint8_t f109;
    uint8_t f10a;
    uint8_t f10b;

    int QEdgeVisibleState() const;
};

// description (ours): packs four zero-tests into a four-bit mask
int FlagsObject::QEdgeVisibleState() const {
    int mask = (f10b == 0);
    mask = (mask << 1) | (f10a == 0);
    mask = (mask << 1) | (f109 == 0);
    mask = (mask << 1) | (f108 == 0);
    return mask;
}

// @f4 0x141cf3310  bsmain/BSOcclusionBox.h:89
namespace ns_BSOcclusionBox_QMBShape {
class BSMultiBoundShape;
struct BSOcclusionBox {
    char m_pad_0x0[0x1d0];
    BSMultiBoundShape* pMBShape;
    BSMultiBoundShape* QMBShape();
};

BSMultiBoundShape* BSOcclusionBox::QMBShape() { return pMBShape; }
}   // namespace ns_BSOcclusionBox_QMBShape

// @f4 0x141cf3320  bsmain/BSCompoundFrustum.h:127

int BSCompoundFrustum::QOpCount() { return iFreeOp; }

// @f4 0x141cf3330  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize {
struct BSCompoundFrustum_FunctionOp;  // BSCompoundFrustum::FunctionOp
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSCompoundFrustum::FunctionOp, BSTArrayHeapAllocator>
struct BSCompoundFrustum_FunctionOpArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSCompoundFrustum_FunctionOpArray::SetSize(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        bres = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 12  /* sizeof(BSCompoundFrustum::FunctionOp) */);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 12  /* sizeof(BSCompoundFrustum::FunctionOp) */);
        }
    }
    if (bres) {
        size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize

// @f4 0x141cf33c0  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize {
struct NiFrustumPlanes;  // NiFrustumPlanes
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>
struct NiFrustumPlanesArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool NiFrustumPlanesArray::SetSize(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        bres = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 112  /* sizeof(NiFrustumPlanes) */);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 112  /* sizeof(NiFrustumPlanes) */);
        }
        if (bres) {
            BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
    }
    if (bres) {
        size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize

// @f4 0x142af5480  bsmain/BSCompoundFrustum.cpp:2055
extern "C" void BSCompoundFrustum_ctor(void* self);
extern "C" void atexit_atonexit(void* fn);
extern "C" void atexit_BSCompoundFrustum_CompoundFrustumCache();
extern "C" uint8_t BSCompoundFrustum_CompoundFrustumCache;

extern "C" void init_BSCompoundFrustum_CompoundFrustumCache()
{
    uint8_t* p = &BSCompoundFrustum_CompoundFrustumCache;
    int32_t count = 0x1F;
    do {
        BSCompoundFrustum_ctor(p);
        p += 0xD0;
        --count;
    } while (count >= 0);
    atexit_atonexit(&atexit_BSCompoundFrustum_CompoundFrustumCache);
}

// @f4 0x142af54c0  bsmain/BSCompoundFrustum.cpp:2060
void atexit_CacheLock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_CacheLock()
{
    atexit_atonexit(atexit_CacheLock);
}

// @f4 0x142bfeac0
namespace ns_atexit_BSCompoundFrustum_CompoundFrustumCache {
// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared in BSTArray.h yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<T>::DestroyItems for the two element types (trivial element destructors).
void BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_DestructItems(void* array, uint32_t first, uint32_t count);
void BSTArray_DestructItems_BSCompoundFrustum(void* array, uint32_t first, uint32_t count);

struct FirstArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ~FirstArray()
    {
        Clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    void Clear()
    {
        if (data)
        {
            BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_DestructItems(this, 0, size);
            Deallocate();
            size = 0;
        }
    }
};

struct SecondArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ~SecondArray()
    {
        Clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    void Clear()
    {
        if (data)
        {
            BSTArray_DestructItems_BSCompoundFrustum(this, 0, size);
            Deallocate();
            size = 0;
        }
    }
};

// One 0xD0-byte entry of the table; only the two arrays need cleanup.
struct TableEntry
{
    FirstArray first;    // 00
    SecondArray second;  // 18
    float values[40];    // 30
};

extern TableEntry BSCompoundFrustum_CompoundFrustumCache[32];

// Destroys the 32-entry table at exit.
void atexit_BSCompoundFrustum_CompoundFrustumCache()
{
    TableEntry* entry = BSCompoundFrustum_CompoundFrustumCache + 32;
    int count = 32;
    while (--count >= 0)
    {
        --entry;
        entry->first.Clear();
        entry->second.Clear();
        entry->second.~SecondArray();
        entry->first.~FirstArray();
    }
}
}   // namespace ns_atexit_BSCompoundFrustum_CompoundFrustumCache

// @f4 0x142bfebb0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_CacheLock()
{
}
