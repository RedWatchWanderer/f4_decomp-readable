// Functions of bshavok/BSClothExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "BSFixedString.h"

// @f4 0x141da6040
namespace ns_BSClothExtraData_LinkObject {
void NiExtraData_LinkObject();

void BSClothExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace ns_BSClothExtraData_LinkObject

// @f4 0x141da6050
namespace ns_BSClothExtraData_RegisterStreamables {
void NiExtraData_RegisterStreamables();

void BSClothExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace ns_BSClothExtraData_RegisterStreamables

// @f4 0x141da6230
namespace ns_BSClothExtraData_IsEqual {
void NiObject_IsEqual();

void BSClothExtraData_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace ns_BSClothExtraData_IsEqual

// @f4 0x141da6240
namespace ns_BSClothExtraData_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* BSClothExtraData_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag {
    uint32_t prev;

    AutoTag(uint32_t v)
    {
        prev = etMemContextS_2;
        etMemContextS_2 = v;
    }

    ~AutoTag()
    {
        etMemContextS_2 = prev;
    }
};

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and constructs a 0x80-byte object under TLS tag 0x32.
// src: reasoned name
void* AllocWithTag()
{
    AutoTag guard(0x32);
    void* obj = MemoryManager_Allocate(GetMemMgr(), 0x80, 0, false);
    if (obj) {
        return BSClothExtraData_ctor(obj);
    }
    return 0;
}
}   // namespace ns_BSClothExtraData_CreateObject

// @f4 0x141da6410
namespace ns_BSClothExtraData_ctor_void {
extern unsigned char BSClothExtraData_vftable[];
extern unsigned char BSTScatterTableKernel_deadbeef_378[];
extern unsigned char BSClothExtraData_ExtraDataStr[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void NiExtraData_ctor_BSFixedString(void*, void*);

static inline void InitArray(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((uint8_t*)array + 0x10);
}

void* BSClothExtraData_ctor(void* self)
{
    uint64_t zero = 0;
    NiExtraData_ctor_BSFixedString(self, &BSClothExtraData_ExtraDataStr);
    ((void**)self)[0] = &BSClothExtraData_vftable;
    InitArray((uint8_t*)self + 0x18);
    *(uint64_t*)((uint8_t*)self + 0x3c) = zero;
    *(uint32_t*)((uint8_t*)self + 0x44) = (uint32_t)zero;
    *(uint64_t*)((uint8_t*)self + 0x48) = (uint64_t)&BSTScatterTableKernel_deadbeef_378;
    *(uint64_t*)((uint8_t*)self + 0x58) = zero;
    InitArray((uint8_t*)self + 0x60);
    *(uint64_t*)((uint8_t*)self + 0x78) = zero;
    return self;
}
}   // namespace ns_BSClothExtraData_ctor_void

// @f4 0x141da6880
namespace ns_BSClothExtraData_KeepForExport {
class BSClothExtraData;

bool BSClothExtraData_KeepForExport(const BSClothExtraData*)
{
    return true;
}
}   // namespace ns_BSClothExtraData_KeepForExport

// @f4 0x141da6c00
namespace ns_BSClothExtraData_ReleaseInstances {
void BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_Clear(void* member, bool flag);

// Answers whether the count at +0x70 was non-zero, after calling BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_Clear on the member at +0x60 with the flag set.
bool BSClothExtraData_ReleaseInstances(char* object)
{
    bool had = *reinterpret_cast<uint32_t*>(object + 0x70) != 0;
    BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_Clear(object + 0x60, true);
    return had;
}
}   // namespace ns_BSClothExtraData_ReleaseInstances

// @f4 0x141da6e10
namespace ns_BSClothExtraData_HasWorld {
// BSClothExtraData_HasWorld: whether the pointer at +0x78 is set.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    void*    value;  // 78

    bool BSClothExtraData_HasWorld();
};

bool Object::BSClothExtraData_HasWorld()
{
    return value != 0;
}
}   // namespace ns_BSClothExtraData_HasWorld

// @f4 0x141da6e20
namespace ns_BSClothExtraData_Teleport {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hclClothInstance;
class hkBitField;
class hkQsTransformf {};

namespace BSClothUtils
{
    void Teleport(hclClothInstance*, const hkQsTransformf&, const hkQsTransformf&, const hkBitField*, hkQsTransformf*);
}

extern hkQsTransformf hkQsTransformf_identityStorage_2;

class BSClothExtraData
{
public:
    void Teleport(const hkQsTransformf& transform);

    uint8_t unknown000[0x60];
    hclClothInstance** cloths;
    uint8_t unknown068[0x8];
    uint32_t count;
};

void BSClothExtraData::Teleport(const hkQsTransformf& transform)
{
    hclClothInstance** current = count == 0 ? 0 : cloths;
    hclClothInstance** end = count == 0 ? 0 : cloths + count;
    for (; current != end; ++current)
        BSClothUtils::Teleport(*current, hkQsTransformf_identityStorage_2, transform, 0, 0);
}
}   // namespace ns_BSClothExtraData_Teleport

// @f4 0x141da6eb0
namespace ns_BSClothExtraData_TeleportToMatchBoneTransform {
extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
class hkMonitorStream {
public:
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : public Command {
        hkUint32 m_time0;
        hkUint32 m_time1;
        __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
    };
    static __forceinline hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
    __forceinline char *getEnd() { return m_end.val(); }
    __forceinline char *getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char *ptr) { m_end = ptr; }

    hkPadSpu<char *> m_start;
    hkPadSpu<char *> m_end;
    hkPadSpu<char *> m_capacity;
    hkPadSpu<char *> m_capacityMinus16;
};

// The body of Havok's HK_TIMER_INTERN macro.
static __forceinline void hkTimerIntern(hkMonitorStream &mStream, const char *name) {
    if (mStream.memoryAvailable()) {
        hkMonitorStream::TimerCommand *h = reinterpret_cast<hkMonitorStream::TimerCommand *>(mStream.getEnd());
        h->m_commandAndMonitor = name;
        h->setTime();
        mStream.setEnd(reinterpret_cast<char *>(h + 1));
    }
}

class hkBitField {
public:
    hkArray<hkUint32> m_words;
    int m_numBits;
};

class NiQuaternion {
public:
    void FromRotation(const NiMatrix3 &rot);

    float m_fW, m_fX, m_fY, m_fZ;
};

class NiAVObject {
public:
    char objectState00[0x10];
    BSFixedString m_name;
    char objectState18[0x18];
    NiTransform m_kLocal;
};

template <class T>
static inline T *arrayBegin(BSTArray<T, BSTArrayHeapAllocator> &array) {
    if (!array.size)
        return 0;
    return static_cast<T *>(array.data);
}

template <class T>
static inline T *arrayEnd(BSTArray<T, BSTArrayHeapAllocator> &array) {
    if (!array.size)
        return 0;
    return static_cast<T *>(array.data) + array.size;
}

class hkaSkeleton : public hkReferencedObject {
public:
    const char *m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<void *> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
};

namespace BSClothUtils {
class BSTransformSet;
}

class hclClothInstance {
public:
    char clothState00[0x40];
    hkArray<BSClothUtils::BSTransformSet *> m_transformSets;
};

class hclTransformSet : public hkReferencedObject {
public:
    virtual ~hclTransformSet();

    hkArray<hkMatrix4f> m_transforms;
    hkArray<hkMatrix4f> m_inverseTransposes;
};

namespace BSClothUtils {
class BSTransformSet : public hclTransformSet {
public:
    const NiTransform &GetRootTransform() const;
    void TransformUnparentedBones(const hkQsTransformf &arTransform);

    hkRefPtr<hkaSkeleton> spSkeleton;
    void *spUnparentedClothNode;
    hkBitField TransformsWritten;
    hkBitField TransformsNeededForScaling;
    hkBitField TransformsToPredict;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> BoneMap;
    NiAVObject *GetBone(unsigned index) const {
        return static_cast<NiPointer<NiAVObject> *>(BoneMap.data)[index];
    }
    char setStateA0[0x188 - 0xa0];
    unsigned uiRootIdx;
};

void Teleport(hclClothInstance *apCloth, const hkQsTransformf &arPreviousWorldFromModel, const hkQsTransformf &arNewWorldFromModel, const hkBitField *apTransformsToUpdate, hkQsTransformf *apWorldDelta);
}

// Mask off the scale lane when extracting translation.
extern const __m128 DirectX_g_XMMask3;

static __forceinline void NI2HK(const NiTransform &arNiTran, hkQsTransformf &arhkTran) {
    NiQuaternion niRotation;
    hkQuaternionf &rotation = arhkTran.m_rotation;
    niRotation.FromRotation(arNiTran.m_Rotate);
    rotation.m_vec(0) = niRotation.m_fX;
    rotation.m_vec(1) = niRotation.m_fY;
    rotation.m_vec(2) = niRotation.m_fZ;
    rotation.m_vec(3) = niRotation.m_fW;
    rotation.normalize();
    hkVector4f translate;
    translate.load<4>(&arNiTran.m_Translate.x);
    hkVector4f& translation = arhkTran.m_translation;
    translation.m_quad = _mm_and_ps(translate.m_quad, DirectX_g_XMMask3);
    arhkTran.m_scale.setAll(translate.getComponent<3>());
}

template <class T>
struct ArrayIterator {
    T* current;
    T& operator*() const { return *current; }
    ArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const ArrayIterator& rhs) const { return current != rhs.current; }
};

class hclClothData;
class hclBSWorld;
class BSClothExtraData {
public:
    void TeleportToMatchBoneTransform(const BSFixedString &arBoneName);

    char extraData[24];
    BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator> ClothDataA;
    char SkeletonSet[48];
    BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator> ClothInstanceA;
    hkRefPtr<hclBSWorld> spClothWorld;
};

// src: PC_PDB_2019 0x141da6eb0
void BSClothExtraData::TeleportToMatchBoneTransform(const BSFixedString &arBoneName) {
    {
        hkMonitorStream &mStream = hkMonitorStream::getInstance();
        hkTimerIntern(mStream, "TtTeleportToMatchBoneTransform");
    }
    typedef ArrayIterator<hkRefPtr<hclClothInstance> > Iterator;
    Iterator it = { arrayBegin(ClothInstanceA) };
    Iterator itEnd = { arrayEnd(ClothInstanceA) };
    for (; it != itEnd; ++it) {
        hclClothInstance *pCloth = *it;
        if (pCloth->m_transformSets.getSize() == 0)
            continue;
        BSClothUtils::BSTransformSet *pTransformSet = pCloth->m_transformSets[0];
        unsigned uiBoneCount = pTransformSet->BoneMap.size;
        unsigned uiRootIdx = pTransformSet->uiRootIdx;
        hkaSkeleton *pSkeleton = pTransformSet->spSkeleton;
        unsigned uiBone = 0;
        for (; uiBone < uiBoneCount; ++uiBone) {
            NiAVObject *pBone = pTransformSet->GetBone(uiBone);
            if (pBone && pBone->m_name.pData == arBoneName.pData)
                break;
        }
        if (uiBone == uiBoneCount)
            continue;
        hkQsTransformf rootFromBoneReferencePose = pSkeleton->m_referencePose[uiBone];
        hkQsTransformf rootFromBoneCurrent;
        NI2HK(pTransformSet->GetBone(uiBone)->m_kLocal, rootFromBoneCurrent);
        hkInt16 sParent = pSkeleton->m_parentIndices[uiBone];
        bool bReachedRoot = true;
        while (sParent != (hkInt16)uiRootIdx) {
            if (sParent == -1 || !pTransformSet->GetBone(sParent)) {
                bReachedRoot = false;
                break;
            }
            rootFromBoneReferencePose.setMul(pSkeleton->m_referencePose[sParent], rootFromBoneReferencePose);
            hkQsTransformf parentFromCur;
            NI2HK(pTransformSet->GetBone(sParent)->m_kLocal, parentFromCur);
            rootFromBoneCurrent.setMul(parentFromCur, rootFromBoneCurrent);
            sParent = pSkeleton->m_parentIndices[sParent];
        }
        if (!bReachedRoot)
            continue;
        hkQsTransformf rootDelta;
        rootDelta.setMulMulInverse(rootFromBoneCurrent, rootFromBoneReferencePose);
        hkQsTransformf originalTransform;
        NI2HK(pTransformSet->GetRootTransform(), originalTransform);
        hkQsTransformf newTransform = originalTransform;
        newTransform.setMulEq(rootDelta);
        hkQsTransformf worldDelta;
        BSClothUtils::Teleport(pCloth, originalTransform, newTransform, 0, &worldDelta);
        worldDelta.setMulMulInverse(newTransform, originalTransform);
        for (int i = 0; i < pCloth->m_transformSets.getSize(); ++i)
            pCloth->m_transformSets[i]->TransformUnparentedBones(worldDelta);
    }
    {
        hkMonitorStream &mStream = hkMonitorStream::getInstance();
        hkTimerIntern(mStream, string_92);
    }
}
}   // namespace ns_BSClothExtraData_TeleportToMatchBoneTransform
