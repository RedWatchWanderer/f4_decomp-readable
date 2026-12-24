// Functions of gamebryo/corelibs/nimain/BSSkinInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>

// @f4 0x141bb25f0
namespace ns_BSSkin_BoneData_LoadBinary {
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid();
    virtual void Seek(int64_t aiOffset);
    virtual uint64_t GetPosition() const;
    virtual void GetBufferInfo(void* arInfo);

    size_t Read(void* pvBuffer, size_t stBytes) {
        const size_t stRead = DoRead(pvBuffer, stBytes);
        m_uiAbsoluteCurrentPos += stRead;
        return stRead;
    }

private:
    virtual size_t DoRead(void* pvBuffer, size_t stBytes);
    virtual size_t DoWrite(const void* pvBuffer, size_t stBytes);

public:
    uint64_t m_uiAbsoluteCurrentPos;
};

class NiStream {
public:
    virtual ~NiStream();

    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    void* pUnknown2D0;
    void* pUnknown2D8;
    void* pUnknown2E0;
    void* pUnknown2E8;
    void* pUnknown2F0;
    void* pUnknown2F8;
    void* pUnknown300;
    void* pUnknown308;
    void* pUnknown310;
    void* pUnknown318;
    void* pUnknown320;
    void* pUnknown328;
    void* pUnknown330;
    void* pUnknown338;
    void* pUnknown340;
    void* pUnknown348;
    void* pUnknown350;
    void* pUnknown358;
    void* pUnknown360;
    void* pUnknown368;
    void* pUnknown370;
    void* pUnknown378;
    void* pUnknown380;
    void* pUnknown388;
    void* pUnknown390;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

class NiObject {
public:
    virtual ~NiObject();

    // Unbound callee at 0x141b94a40 (the pack names it NiObject::LinkObject).
    void NiObject_LoadBinary(NiStream& arStream);

    long m_uiRefCount;
};

class NiBound {
public:
    void LoadBinary(NiStream& arStream);

    float fCenterX;
    float fCenterY;
    float fCenterZ;
    float fRadius;
};

class NiTransform {
public:
    void LoadBinary(NiStream& arStream);

    float m_pEntry[3][3];
    float fTranslateX;
    float fTranslateY;
    float fTranslateZ;
    float fScale;
};

namespace BSSkin {

struct __declspec(align(16)) BoundTransform {
    NiBound Bound;
    NiTransform Transform;
};

}  // namespace BSSkin

template <unsigned int ALIGN>
struct BSTAlignedHeapArrayAllocator {
    class Allocator {
    public:
        void* data;
        uint32_t capacity;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int auiSize);

    struct Range {
        explicit Range(const BSTArray& arArray) {
            pFirst = pLast = nullptr;
            if (arArray.size) {
                pFirst = static_cast<T*>(arArray.data);
                pLast = pFirst + arArray.size;
            }
        }

        T* pFirst;
        T* pLast;
    };
};

namespace BSSkin {

class BoneData : public NiObject {
public:
    virtual void LoadBinary(NiStream& arStream);

    BSTArray<BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator> DataA;
};

}  // namespace BSSkin

// src: PC_PDB_2019 0x141bb25f0
void BSSkin::BoneData::LoadBinary(NiStream& arStream) {
    NiObject::NiObject_LoadBinary(arStream);
    unsigned int uibones;
    arStream.m_pkIstr->Read(&uibones, sizeof(uibones));
    DataA.SetSize(uibones);
    BSTArray<BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::Range kRange(DataA);
    for (BoundTransform* pIter = kRange.pFirst; pIter != kRange.pLast; ++pIter) {
        pIter->Bound.LoadBinary(arStream);
        pIter->Transform.LoadBinary(arStream);
    }
}
}   // namespace ns_BSSkin_BoneData_LoadBinary

// @f4 0x141bb26a0
namespace ns_BSSkin_BoneData_LinkObject {
void NiObject_LinkObject();

void BSSkin_BoneData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_BSSkin_BoneData_LinkObject

// @f4 0x141bb26b0
namespace ns_BSSkin_BoneData_RegisterStreamables {
void NiObject_RegisterStreamables();

void BSSkin_BoneData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_BSSkin_BoneData_RegisterStreamables

// @f4 0x141bb26c0
namespace ns_BSSkin_BoneData_SaveBinary {
// Writes a skin's bone data (one bounding sphere and bone-to-skin transform per bone) to a stream.

class NiStream;

// A Gamebryo stream over a file or buffer.  src: PC_PDB_2019 (class name)
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual size_t DoWrite(const void* buffer, size_t bytes);  // src: reasoned name

    size_t Write(const void* buffer, size_t bytes)
    {
        size_t written = DoWrite(buffer, bytes);
        absoluteCurrentPos += written;
        return written;
    }

    size_t absoluteCurrentPos;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class NiStream {
public:
    virtual ~NiStream();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;

    NiBinaryStream* output;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class NiObject : public NiRefObject {
public:
    // src: PC_PDB_2019 0x141b94a80
    virtual void SaveBinary(NiStream& stream);
};

// src: PC_PDB_2019 (class name)
class NiBound {
public:
    // src: PC_PDB_2019 0x141bb2570
    void SaveBinary(NiStream& stream);

    NiPoint3 center;
    float radius;
};

// A rotation matrix whose rows are padded to four floats.  src: PC_PDB_2019 (class name)
class NiMatrix3 {
public:
    float entry[3][4];
};

// src: PC_PDB_2019 (class name)
class NiTransform {
public:
    // src: PC_PDB_2019 0x141b900c0
    void SaveBinary(NiStream& stream);

    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

namespace BSSkin {

// src: PC_PDB_2019 (class name)
class BoneData : public NiObject {
public:
    // One bone's bounds and transform.  src: reasoned name
    struct BoneTransforms {
        NiBound boundingSphere;
        NiTransform boneToSkin;
    };

    void SaveBinary(NiStream& stream);

    // A BSTArray of BoneTransforms.
    class TransformArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    public:
        class iterator {
        public:
            iterator(BoneTransforms* data, uint32_t size, uint32_t index) : current(size == 0 ? 0 : data + index) {}
            BoneTransforms& operator*() const { return *current; }
            iterator& operator++()
            {
                ++current;
                return *this;
            }
            bool operator!=(const iterator& other) const { return current != other.current; }

            BoneTransforms* current;
        };

        iterator begin() { return iterator(static_cast<BoneTransforms*>(data), size, 0); }
        iterator end() { return iterator(static_cast<BoneTransforms*>(data), size, size); }
    };

    TransformArray transforms;
};

// src: PC_PDB_2019 0x141bb26c0
void BoneData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    uint32_t count = transforms.size;
    stream.output->Write(&count, sizeof(count));
    for (auto& bone : transforms) {
        bone.boundingSphere.SaveBinary(stream);
        bone.boneToSkin.SaveBinary(stream);
    }
}

}
}   // namespace ns_BSSkin_BoneData_SaveBinary

// @f4 0x141bb2760
namespace ns_BSSkin_BoneData_IsEqual {
void NiObject_IsEqual();

void BSSkin_BoneData_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace ns_BSSkin_BoneData_IsEqual

// @f4 0x141bb2770
namespace ns_BSSkin_BoneData_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kBoneData = 0x3d
};

extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

protected:
    __declspec(nothrow) NiObject();
};

// Constructors of the aligned array's pieces are bound by address in the symbol map.
extern "C" void BSTAlignedHeapArrayAllocatorBase_ctor(void* allocator);
extern "C" void BSTArrayBase_ctor(void* array);

struct BoneDataArray
{
    BoneDataArray()
    {
        BSTAlignedHeapArrayAllocatorBase_ctor(allocatorState);
        BSTArrayBase_ctor(&base);
    }

    unsigned char allocatorState[16];
    BSTArrayBase base;
    unsigned char tail[4];
};

static_assert(sizeof(BoneDataArray) == 24, "layout");

namespace BSSkin
{

class BoneData : public NiObject
{
public:
    static NiObject* CreateObject();

private:
    BoneData() {}

    BoneDataArray DataA;
};

static_assert(sizeof(BoneData) == 40, "layout");

} // namespace BSSkin

// src: PC_PDB_2019 0x141bb2770
NiObject* BSSkin::BoneData::CreateObject()
{
    AutoMemContext context(kBoneData);
    return new BSSkin::BoneData;
}
}   // namespace ns_BSSkin_BoneData_CreateObject

// @f4 0x141bb2840
namespace ns_BSSkin_Instance_CreateClone {
class BSSkinInstance;

bool BSSkin_Instance_NeedClone(BSSkinInstance* instance, void* description);
BSSkinInstance* BSSkin_Instance_MakeClone(BSSkinInstance* instance, void* description);

// BSSkin::Instance, virtual function slot 26.
BSSkinInstance* BSSkin_Instance_CreateClone(BSSkinInstance* instance, void* description)
{
    if (BSSkin_Instance_NeedClone(instance, description))
        return BSSkin_Instance_MakeClone(instance, description);
    return instance;
}
}   // namespace ns_BSSkin_Instance_CreateClone

// @f4 0x141bb2890
namespace ns_BSSkin_Instance_CopyMembers {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int uiNewRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& ptr)
    {
        return operator=(ptr.m_pObject);
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
};

class NiAVObject;
class NiPoint3A;
class NiCloningProcess;

class NiObject : public NiRefObject
{
public:
    void CopyMembers(NiObject* apDest, NiCloningProcess& arProcess);
};

namespace BSSkin
{
    // The bone bounds and transforms, a BSTArray<BoundTransform> on a 16-byte aligned heap allocator. Its
    // allocator's type name cannot be declared here, so SetSize is called through its placeholder.
    class BoundTransformArray
    {
    public:
        bool BSTArray_SetSize_BSSkinInstance(unsigned int auiSize);  // BSTArray<BSSkin::BoundTransform, ...>::SetSize

        void* data;
        unsigned int capacity;
        unsigned int size;
    };

    class BoneData : public NiRefObject
    {
    public:
        BoundTransformArray TransformsA;
    };

    class Instance : public NiObject
    {
    public:
        void CopyMembers(Instance* apDest, NiCloningProcess& arProcess);
        void SetScales(const NiPoint3A* apScales, unsigned int auiCount);

        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;
        BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;
        NiPointer<BoneData> spBoneData;
        const NiAVObject* pRootParent;
        NiPoint3A* pScaleA;
        BSSpinLock ProcessingBonesLock;
        NiTransform kPivotOriginOffset;
    };
}

// src: PC_PDB_2019 0x141bb2890
void BSSkin::Instance::CopyMembers(Instance* apDest, NiCloningProcess& arProcess)
{
    NiObject::CopyMembers(apDest, arProcess);

    apDest->spBoneData = spBoneData;

    unsigned int uiBones = BoneTransA.size;
    apDest->BoneA.SetSize(uiBones);
    apDest->BoneTransA.SetSize(uiBones);
    if (apDest->spBoneData.m_pObject)
        apDest->spBoneData.m_pObject->TransformsA.BSTArray_SetSize_BSSkinInstance(uiBones);

    apDest->kPivotOriginOffset = kPivotOriginOffset;

    if (pScaleA)
        apDest->SetScales(pScaleA, BoneTransA.size);
}
}   // namespace ns_BSSkin_Instance_CopyMembers

// @f4 0x141bb29f0
namespace ns_BSSkin_Instance_LoadBinary {
// Forward declarations
class NiStream;
class NiTransform;
class NiPoint3A;

// Callees
void NiObject_LoadBinary(void* pThis, NiStream& arStream); // NiObject::LoadBinary
unsigned int NiStream_ReadLinkID(NiStream& arStream); // NiStream::ReadLinkID
void NiTransform_LoadBinary(NiTransform* pkTransform, NiStream& arStream); // NiTransform::LoadBinary
unsigned int NiStream_ReadMultipleLinkIDs(NiStream& arStream); // NiStream::ReadMultipleLinkIDs
void BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_BSSkinInstance(void* pkArray, unsigned int uiSize); // BSTArray::SetSize
void BSTArray_NiTransform_BSTArrayHeapAllocator_SetSize(void* pkArray, unsigned int uiSize); // BSTArray::SetSize
void BSTArray_SetSize_BSSkinInstance(void* pkArray, unsigned int uiSize); // BSTArray::SetSize
void* MemoryManager_UpdateInitState(void* cbuffer, void* pInitFence); // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* cbuffer, unsigned __int64 size, unsigned int alignment, bool alignmentRequired); // MemoryManager::Allocate
void NiPoint3_LoadBinary_NiStream(NiPoint3A* pkPoint, NiStream& arStream); // NiPoint3::LoadBinary

extern "C" const float real_3f800000;
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

struct BSStreamHeader {
    unsigned int uiVersion; // offset 0 (0x8 in NiStream)
};

struct NiBinaryStream {
    virtual ~NiBinaryStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned int uiBytes); // slot 5 (offset 0x28)
    unsigned __int64 m_uiAbsoluteCurrentPos; // offset 8
};

class NiStream {
public:
    void** __vftable; // 0
    BSStreamHeader m_BSStreamHeader; // offset 8
    char padC[0x398 - 0xC];
    NiBinaryStream* m_pkIstr; // offset 0x398 (920)
};

class NiTransform {
public:
    char pad0[0x3c];
    float m_fScale; // 0x3c
};

class NiPoint3A {
public:
    void* operator new[](size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
    }
    float x, y, z;
    unsigned int pad;
};

namespace BSSkin {
struct BoneData {
    char pad0[0x10];
    BSTArrayBase DataA; // 0x10
};

class Instance {
public:
    virtual void LoadBinary(NiStream& arStream); // src: PC_PDB_2019 0x141bb29f0

    char pad8[8]; // 0x08
    char BoneA[0x18]; // 0x10
    char BoneTransA[0x18]; // 0x28
    BoneData* spBoneData; // 0x40
    void* pRootParent; // 0x48
    NiPoint3A* pScaleA; // 0x50
};
}

// BSSkin::Instance::LoadBinary // src: PC_PDB_2019 0x141bb29f0
void BSSkin::Instance::LoadBinary(NiStream& arStream)
{
    NiObject_LoadBinary(this, arStream);
    NiStream_ReadLinkID(arStream);
    NiStream_ReadLinkID(arStream);

    if (arStream.m_BSStreamHeader.uiVersion < 0x71) {
        NiTransform rootParentToSkin;
        rootParentToSkin.m_fScale = real_3f800000;
        NiTransform_LoadBinary(&rootParentToSkin, arStream);
    }

    unsigned int multipleLinkIDs = NiStream_ReadMultipleLinkIDs(arStream);
    BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_BSSkinInstance(&this->BoneA, multipleLinkIDs);
    BSTArray_NiTransform_BSTArrayHeapAllocator_SetSize(&this->BoneTransA, multipleLinkIDs);

    BoneData* pBoneData = this->spBoneData;
    if (pBoneData != nullptr) {
        BSTArray_SetSize_BSSkinInstance(&pBoneData->DataA, multipleLinkIDs);
    }

    if (arStream.m_BSStreamHeader.uiVersion >= 0x79) {
        NiBinaryStream* istr = arStream.m_pkIstr;
        unsigned int uiscales = 0;
        istr->m_uiAbsoluteCurrentPos += istr->DoRead(&uiscales, sizeof(uiscales));
        if (uiscales != 0) {
            this->pScaleA = new NiPoint3A[uiscales];
            for (unsigned int i = 0; i < uiscales; ++i) {
                NiPoint3_LoadBinary_NiStream(&this->pScaleA[i], arStream);
            }
        }
    }
}
}   // namespace ns_BSSkin_Instance_LoadBinary

// @f4 0x141bb2b40
namespace ns_BSSkin_Instance_LinkObject {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator cbegin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator cend() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: Gamebryo (NiObject)
class NiObject : public NiRefObject
{
};

class NiTransform;

// src: PC_PDB_2019 (NiAVObject: its world transform at 0x70)
class NiAVObject : public NiObject
{
public:
    char cData10[0x70 - 0x10];
    char cWorld[0x34];   // NiTransform at 0x70

    NiTransform* GetWorldTransform() { return reinterpret_cast<NiTransform*>(cWorld); }
};

// src: Gamebryo (NiStream)
class NiStream
{
public:
    NiObject* GetObjectFromLinkID();
    unsigned int GetNumberOfLinkIDs();
};

namespace BSSkin
{
    // src: PC_PDB_2019 (BSSkin::BoneData)
    class BoneData : public NiObject
    {
    };

    // src: PC_PDB_2019 (BSSkin::Instance: the bones at 0x10, their world transforms at 0x28, the bone data at 0x40 and the
    // skeleton root at 0x48)
    class Instance : public NiObject
    {
    public:
        virtual void LinkObject(NiStream& arStream);

        void NiObject_LinkObject(NiStream& arStream);   // NiObject::LinkObject

        BSTArray<NiAVObject*> Bones;                   // 0x10
        BSTArray<NiTransform*> BoneWorldTransforms;    // 0x28
        NiPointer<BoneData> spBoneData;                // 0x40
        NiAVObject* pRootParent;                       // 0x48
    };

    // Resolves the stream links: the skeleton root, the bone data and each bone, then caches the bones' world transforms.
    // src: PC_PDB_2019 0x141bb2b40
    void Instance::LinkObject(NiStream& arStream)
    {
        NiObject_LinkObject(arStream);
        pRootParent = static_cast<NiAVObject*>(arStream.GetObjectFromLinkID());
        spBoneData = static_cast<BoneData*>(arStream.GetObjectFromLinkID());
        arStream.GetNumberOfLinkIDs();
        for (NiAVObject **ppBone = Bones.begin(), **ppEnd = Bones.end(); ppBone != ppEnd; ++ppBone)
            *ppBone = static_cast<NiAVObject*>(arStream.GetObjectFromLinkID());
        uint32_t uiIndex = 0;
        for (BSTArray<NiAVObject*>::const_iterator it = Bones.cbegin(), itEnd = Bones.cend(); it != itEnd; ++it)
        {
            BoneWorldTransforms[uiIndex] = *it ? (*it)->GetWorldTransform() : 0;
            ++uiIndex;
        }
    }
}
}   // namespace ns_BSSkin_Instance_LinkObject

// @f4 0x141bb2c50
namespace ns_BSSkin_Instance_RegisterStreamables {
class Child
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Visit(void* context);      // slot 29
};

bool NiObject_RegisterStreamables(void* self);

struct Instance
{
    char pad00[0x10];
    Child** data;         // 0x10
    uint32_t capacity;              // 0x18
    uint32_t pad1c;
    uint32_t size;                  // 0x20
    char pad24[0x1c];
    Child* child40;       // 0x40
    Child* child48;       // 0x48

    Child** begin() { return size == 0 ? 0 : data; }
    Child** end() { return size == 0 ? 0 : data + size; }
};

bool BSSkin_Instance_RegisterStreamables(Instance* self, void* context)
{
    if (!NiObject_RegisterStreamables(self))
        return false;
    if (self->child48)
        self->child48->Visit(context);
    self->child40->Visit(context);
    Child** it = self->begin();
    Child** last = self->end();
    for (; it != last; ++it)
    {
        if (*it)
            (*it)->Visit(context);
    }
    return true;
}
}   // namespace ns_BSSkin_Instance_RegisterStreamables

// @f4 0x141bb2d00
namespace ns_BSSkin_Instance_SaveBinary {
class SaveStream {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint64_t Write(const void* buffer, uint64_t size);

    uint64_t position;
};

class SaveObject;

class Saver {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void WriteObject(SaveObject* object);

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    SaveStream* stream;  // 3A0
};

struct Entry {
    uint64_t unk00;
    uint64_t unk08;
};

void NiObject_SaveBinary(void* object, Saver* saver);
void NiPoint3_SaveBinary_NiStream(Entry* entry, Saver* saver);

struct ObjectIterator {
    SaveObject** ptr;

    ObjectIterator(SaveObject** p) : ptr(p) {}
    SaveObject* operator*() const { return *ptr; }
    ObjectIterator& operator++() { ++ptr; return *this; }
    bool operator!=(const ObjectIterator& other) const { return ptr != other.ptr; }
};

struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ObjectIterator begin() { return base.size == 0 ? 0 : (SaveObject**)allocator.data; }
    ObjectIterator end() { return base.size == 0 ? 0 : (SaveObject**)allocator.data + base.size; }
};

struct SaveNode {
    uint64_t unk00;
    uint64_t unk08;
    ObjectArray children;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t entryCount;
    uint32_t unk3c;
    SaveObject* first;
    SaveObject* second;
    Entry* entries;

};

// Writes the base data, the two linked objects, the child objects and the entries.
void BSSkin_Instance_SaveBinary(SaveNode* node, Saver* saver)
{
    NiObject_SaveBinary(node, saver);
    saver->WriteObject(node->second);
    saver->WriteObject(node->first);

    uint32_t count = node->entryCount;
    SaveStream* stream = saver->stream;
    stream->position += stream->Write(&count, 4);

    for (SaveObject* object : node->children)
        saver->WriteObject(object);

    Entry* list = node->entries;
    uint32_t written = list ? count : 0;
    stream = saver->stream;
    stream->position += stream->Write(&written, 4);
    if (written) {
        for (uint32_t i = 0; i < written; ++i)
            NiPoint3_SaveBinary_NiStream(&list[i], saver);
    }
}
}   // namespace ns_BSSkin_Instance_SaveBinary

// @f4 0x141bb2e10
namespace ns_BSSkin_Instance_IsEqual {
void NiObject_IsEqual();

void BSSkin_Instance_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace ns_BSSkin_Instance_IsEqual

// @f4 0x141bb2f80
namespace ns_BSSkin_Instance_dtor {
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned) throw();
void NiAlignedFree(void* handle) throw();

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class SkinArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~SkinArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    volatile long refCount;   // 0x08
};

class RefCounted
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    long refCount;
};

struct SharedRef
{
    ~SharedRef() throw()
    {
        RefCounted* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }

    RefCounted* object;
};

namespace BSSkin
{
// src: RTTI (class name)
class Instance : public NiRefObject
{
public:
    virtual ~Instance() throw();

    SkinArray<void*> nodes;             // 0x10
    SkinArray<void*> transforms;        // 0x28
    SharedRef skinData;       // 0x40
    void* unknown48;                    // 0x48
    void* buffer;                       // 0x50
    char unknown58[0x48];               // 0x58
    void* handleA;                      // 0xa0
    void* handleB;                      // 0xa8
};
}

BSSkin::Instance::~Instance() throw()
{
    void* memory = buffer;
    if (memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
        buffer = 0;
    }
    NiAlignedFree(handleA);
    NiAlignedFree(handleB);
}
}   // namespace ns_BSSkin_Instance_dtor

// @f4 0x141bb40d0
namespace ns_lambda_32029d05_operator_call {
struct Object;
struct Arg1;
class Type2_0;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	unsigned __int64 u0;
};

class Type2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11(unsigned __int64);
};

unsigned int lambda_32029d05_operator_call(Object* apThis, Arg1* apArg1)
{
	apThis->p0->V11(apArg1->u0);
	return 1;
}
}   // namespace ns_lambda_32029d05_operator_call

// @f4 0x141bb4100
namespace ns_lambda_da81797c_operator_call {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 NiStream_GetObjectFromLinkID(unsigned __int64);

unsigned int lambda_da81797c_operator_call(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 r0 = NiStream_GetObjectFromLinkID(apThis->u0);
	apArg1->u0 = r0;
	return 1;
}
}   // namespace ns_lambda_da81797c_operator_call

// @f4 0x141bb4140
namespace ns_lambda_9ad5cb3a_operator_call {
class lambda_9ad5cb3a_operator_call_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Apply(void* value); // 0xe8
};

// Reasoned: functor; applies the value to the target if any; continues.
struct lambda_9ad5cb3a_operator_call_Functor
{
    int32_t lambda_9ad5cb3a_operator_call(lambda_9ad5cb3a_operator_call_Target** target);
    void* value; // 0x00
};

int32_t lambda_9ad5cb3a_operator_call_Functor::lambda_9ad5cb3a_operator_call(lambda_9ad5cb3a_operator_call_Target** target)
{
    if (*target)
        (*target)->Apply(value);
    return 1;
}
}   // namespace ns_lambda_9ad5cb3a_operator_call

// @f4 0x141bb4300
namespace ns_BSTArray_ForEach_lambda_03bbe8c9 {
class NiStream;

struct NiBound { void SaveBinary(NiStream& kStream); char data[0x10]; };
struct NiTransform { void SaveBinary(NiStream& kStream); char data[0x40]; };

struct BoundTransform
{
    NiBound kBound;
    NiTransform kTransform;
};

struct SaveFunctor
{
    NiStream* pStream;
};

struct BoundTransformArray
{
    BoundTransform* pData;
    uint32_t uiCapacity;
    uint32_t pad;
    uint32_t uiSize;
    int ForEach(const SaveFunctor& functor);
};

// src: PC_PDB_2019 0x141bb4300
int BoundTransformArray::ForEach(const SaveFunctor& functor)
{
    BoundTransform* last = 0;
    BoundTransform* it = 0;
    if (uiSize)
    {
        it = pData;
        last = it + uiSize;
    }
    BoundTransform* cur = it;
    for (; cur != last; ++cur)
    {
        cur->kBound.SaveBinary(*functor.pStream);
        cur->kTransform.SaveBinary(*functor.pStream);
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_03bbe8c9

// @f4 0x141bb4370
namespace ns_BSSkin_BoneData_ForEach_lambda_03bbe8c9 {
struct Element
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x3f];
};

struct Array
{
    uint8_t unknown000[0x10];
    Element* begin;
    uint8_t unknown018[0x8];
    uint32_t count;
};

void NiBound_SaveBinary(Element* element, void* source);
void NiTransform_SaveBinary(uint8_t* field, void* source);

void BSSkin_BoneData_ForEach_lambda_03bbe8c9(Array* array, void* const& source)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
    {
        NiBound_SaveBinary(element, source);
        NiTransform_SaveBinary(&element->unknown010, source);
    }
}
}   // namespace ns_BSSkin_BoneData_ForEach_lambda_03bbe8c9

// @f4 0x141bb43e0
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_32029d05 {
class Visitor
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Visit(void* item);
};

struct ItemList
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_32029d05(ItemList* list, Visitor** visitor)
{
    void** it = list->begin();
    void** last = list->end();
    for (; it != last; ++it)
        (*visitor)->Visit(*it);
    return 1;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_32029d05

// @f4 0x141bb4440
namespace ns_BSTArray_ForEach_lambda_733ccdf0 {
struct LinkedPart
{
	void NiTransform_LoadBinary(void* a_context);
};

struct LinkedEntry
{
	void NiBound_LoadBinary(void* a_context);

	uint8_t    unk00[0x10];
	LinkedPart part;  // 10
	uint8_t    unk11[0x3F];
};

struct LinkedEntryArray
{
	LinkedEntry* begin() const { return size == 0 ? 0 : data; }
	LinkedEntry* end() const { return size == 0 ? 0 : data + size; }

	LinkedEntry* data;      // 00
	uint32_t     capacity;  // 08
	uint32_t     pad0C;     // 0C
	uint32_t     size;      // 10
};

uint32_t BSTArray_ForEach_lambda_733ccdf0(LinkedEntryArray& a_entries, void* const& a_context)
{
	for (LinkedEntry* it = a_entries.begin(), *end = a_entries.end(); it != end; ++it) {
		it->NiBound_LoadBinary(a_context);
		it->part.NiTransform_LoadBinary(a_context);
	}
	return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_733ccdf0

// @f4 0x141bb44b0
namespace ns_BSSkin_BoneData_ForEach_lambda_733ccdf0 {
struct Element
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x3f];
};

struct Array
{
    uint8_t unknown000[0x10];
    Element* begin;
    uint8_t unknown018[0x8];
    uint32_t count;
};

void NiBound_LoadBinary(Element* element, void* source);
void NiTransform_LoadBinary(uint8_t* field, void* source);

void BSSkin_BoneData_ForEach_lambda_733ccdf0(Array* array, void* const& source)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
    {
        NiBound_LoadBinary(element, source);
        NiTransform_LoadBinary(&element->unknown010, source);
    }
}
}   // namespace ns_BSSkin_BoneData_ForEach_lambda_733ccdf0

// @f4 0x141bb4520
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_9ad5cb3a {
// Calls virtual slot 29 with the captured argument on every non-null object in the array; returns 1. Real name
// unknown.

class Element
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Apply(void* argument);   // slot 29
};

struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Element** begin() { Element** p = 0; if (size) p = (Element**)data; return p; }
    Element** end() { Element** p = 0; if (size) p = (Element**)data + size; return p; }
};

int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_9ad5cb3a(ElementArray& elements, void* const& argument)
{
    for (Element** it = elements.begin(), **last = elements.end(); it != last; ++it) {
        if (*it)
            (*it)->Apply(argument);
    }
    return 1;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_9ad5cb3a

// @f4 0x141bb4590
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_da81797c {
class Source;

extern "C" void* NiStream_GetObjectFromLinkID(Source* source);

class ObjectArray
{
public:
    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_da81797c(ObjectArray* object, Source* const& source)
{
    void** current = object->count == 0 ? 0 : object->items;
    void** end = object->count == 0 ? 0 : object->items + object->count;
    for (; current != end; ++current)
        *current = NiStream_GetObjectFromLinkID(source);
    return 1;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_da81797c

// @f4 0x141bb4650
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_f297fe0b {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_f297fe0b_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_f297fe0b(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_f297fe0b_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_f297fe0b

// @f4 0x141bb4730
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_19fcde81 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_19fcde81_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_19fcde81(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_19fcde81_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_19fcde81(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_19fcde81

// @f4 0x141bb4800
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ctor_BSSkinInstance {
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
RecordArray* BSTArray_NiAVObject_BSTArrayHeapAllocator_ctor_BSSkinInstance(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ctor_BSSkinInstance

// @f4 0x141bb4820
namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiTransform_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiTransform_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_ctor

// @f4 0x141bb4840
namespace ns_BSTArray_ctor_u_int_u_int_BSSkinInstance {
// The array object built here: the engine's heap allocator block, followed by
// the element count.  The element type is 0x50 bytes and never appears in this
// function.
class CountedArray : public BSTArrayHeapAllocator {
public:
    uint32_t count;  // 0x10: element count
};

void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* heap);
void BSTArrayBase_ctor(uint32_t* count);
void BSTArray_InitialSetup_BSSkinInstance(CountedArray* array, uint32_t capacity, uint32_t count);

// Initialises the allocator block, then the element count, then grows the
// array to hold max(capacity, count) elements and default-constructs count.
CountedArray* BSTArray_ctor_u_int_u_int_BSSkinInstance(CountedArray* array, uint32_t capacity, uint32_t count) {
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArray_InitialSetup_BSSkinInstance(array, capacity, count);
    return array;
}
}   // namespace ns_BSTArray_ctor_u_int_u_int_BSSkinInstance

// @f4 0x141bb4890
namespace ns_BSTArray_ctor_void_BSSkinInstance {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_void_BSSkinInstance: construct the array allocator and base, then return it.
void* BSTArray_ctor_void_BSSkinInstance(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_void_BSSkinInstance

// @f4 0x141bb4920
namespace ns_BSSkin_BoneData_ctor_u_int {
struct Object;

struct Member10_Object
{
	char data[0x10];
};

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
	Member20_Object k20;
};

extern void* BSSkin_BoneData_vftable[];
void NiObject_ctor();
void BSTAlignedHeapArrayAllocatorBase_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArray_InitialSetup_BSSkinInstance(void*, unsigned int, unsigned int);

Object* BSSkin_BoneData_ctor(Object* apThis, unsigned int auiArg1)
{
	NiObject_ctor();
	apThis->pVtable = BSSkin_BoneData_vftable;
	BSTAlignedHeapArrayAllocatorBase_ctor(&apThis->k10);
	BSTArrayBase_ctor(&apThis->k20);
	BSTArray_InitialSetup_BSSkinInstance(&apThis->k10, (unsigned int)auiArg1, (unsigned int)auiArg1);
	return apThis;
}
}   // namespace ns_BSSkin_BoneData_ctor_u_int

// @f4 0x141bb4a00
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_dtor_BSSkinInstance {
struct NiAVObject;  // NiAVObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiAVObject*, BSTArrayHeapAllocator>
struct NiAVObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NiAVObject_BSTArrayHeapAllocator_dtor_BSSkinInstance();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiAVObjectPtrArray::BSTArray_NiAVObject_BSTArrayHeapAllocator_dtor_BSSkinInstance()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_dtor_BSSkinInstance

// @f4 0x141bb4a40
namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_dtor {
struct NiTransform;  // NiTransform
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiTransform*, BSTArrayHeapAllocator>
struct NiTransformPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NiTransform_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiTransformPtrArray::BSTArray_NiTransform_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_dtor

// @f4 0x141bb4a80
namespace ns_BSTArray_dtor_BSSkinInstance {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_BSSkinInstance(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_BSSkinInstance

// @f4 0x141bb4b00
namespace ns_NiPointer_BSSkin_BoneData_dtor {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiPointer_BSSkin_BoneData_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace ns_NiPointer_BSSkin_BoneData_dtor

// @f4 0x141bb4b80
namespace ns_BSSkin_Instance_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSSkin_Instance_operator_new(size_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 16, true);
}
}   // namespace ns_BSSkin_Instance_operator_new

// @f4 0x141bb4bd0
namespace ns_BSSkin_Instance_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSSkin_Instance_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_BSSkin_Instance_operator_delete

// @f4 0x141bb4c10
namespace ns_NiPointer_BSSkin_BoneData_operator_assign_NiPointer_BSSkin_BoneData {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSSkin_BoneData_operator_assign_NiPointer_BSSkin_BoneData(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_BSSkin_BoneData_operator_assign_NiPointer_BSSkin_BoneData

// @f4 0x141bb4c50
namespace ns_NiPointer_BSSkin_BoneData_operator_assign_BSSkin_BoneData {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSSkin_BoneData_operator_assign_BSSkin_BoneData(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSSkin_BoneData_operator_assign_BSSkin_BoneData

// @f4 0x141bb4d30
namespace ns_BSSkin_BoneData_scalar_deleting_dtor {
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class BSTArrayHeapAllocator_BSTAlignedHeapArrayAllocatorBase_dtor
{
public:
    ~BSTArrayHeapAllocator_BSTAlignedHeapArrayAllocatorBase_dtor() throw();
    void BSTAlignedHeapArrayAllocatorBase_Deallocate() throw();

    void* data;
    uint32_t capacity;
    uint32_t pad;
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class BSTArray_141bb4d30 : public BSTArrayHeapAllocator_BSTAlignedHeapArrayAllocatorBase_dtor, public BSTArrayBase_dtor_
{
public:
    ~BSTArray_141bb4d30() throw()
    {
        if (data)
        {
            BSTAlignedHeapArrayAllocatorBase_Deallocate();
            size = 0;
        }
    }
};

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    volatile long refCount;   // 0x08
};

namespace BSSkin
{
// src: RTTI (class name, virtual slot 0: deleting destructor)
class BoneData : public NiRefObject
{
public:

    void* BSSkin_BoneData_scalar_deleting_dtor(uint32_t flags);

    BSTArray_141bb4d30<void*> items;    // 0x10
};
}

void* BSSkin::BoneData::BSSkin_BoneData_scalar_deleting_dtor(uint32_t flags)
{
    this->BoneData::~BoneData();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSSkin_BoneData_scalar_deleting_dtor

// @f4 0x141bb4dd0
namespace ns_BSSkin_Instance_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSSkin_Instance_dtor(void*, int);

void* BSSkin_Instance_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSSkin_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSSkin_Instance_scalar_deleting_dtor

// @f4 0x141bb4e50
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_Clear_BSSkinInstance {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfObjectPointers : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void BSTArray_NiAVObject_BSTArrayHeapAllocator_Clear(BSTArrayOfObjectPointers* self, bool freeMemory)
{
    if (self->data != nullptr) {
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_Clear_BSSkinInstance

// @f4 0x141bb4e80
namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_Clear {
struct NiTransform;  // NiTransform

// BSTArray<NiTransform*, BSTArrayHeapAllocator>
struct NiTransformPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiTransformPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_Clear

// @f4 0x141bb4eb0
namespace ns_BSTArray_Clear_BSSkinInstance {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_BSSkinInstance(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSSkinInstance

// @f4 0x141bb4f00
namespace ns_BSTArray_ConstructDefaultItems_BSSkinInstance {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

extern NiPoint3 NiPoint3_ZERO_2;

struct NiBound {
    NiPoint3 center;
    float radius;
    NiBound() : center(NiPoint3_ZERO_2), radius(0.0f) {}
};

struct NiMatrix3 {
    __declspec(align(16)) float rows[3][4];
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
    NiTransform() : scale(1.0f) {}
};

namespace BSSkin {
struct BoundTransform {
    NiBound bound;
    NiTransform transform;
};
}

template <int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator {
    public:
        void* data;
        unsigned capacity;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

// src: PC_PDB_2019 0x141bb4f00
template <>
void BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    BSSkin::BoundTransform* next = static_cast<BSSkin::BoundTransform*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSSkin::BoundTransform;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSSkinInstance

// @f4 0x141bb4f60
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_DestructItems_BSSkinInstance {
// Does nothing (an empty override or callback).
void BSTArray_NiAVObject_BSTArrayHeapAllocator_DestructItems_BSSkinInstance()
{
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_DestructItems_BSSkinInstance

// @f4 0x141bb4f70
namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_NiTransform_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_DestructItems

// @f4 0x141bb4f80
namespace ns_BSTArray_DestructItems_BSSkinInstance {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSSkinInstance()
{
}
}   // namespace ns_BSTArray_DestructItems_BSSkinInstance

// @f4 0x141bb4f90
namespace ns_BSSkin_BoneData_GetRTTI {
extern char BSSkin_BoneData_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* BSSkin_BoneData_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::BSSkin_BoneData_GetRTTI() const
{
    return &BSSkin_BoneData_ms_RTTI;
}
}   // namespace ns_BSSkin_BoneData_GetRTTI

// @f4 0x141bb4fa0
namespace ns_BSSkin_Instance_GetRTTI {
extern char BSSkin_Instance_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* BSSkin_Instance_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::BSSkin_Instance_GetRTTI() const
{
    return &BSSkin_Instance_ms_RTTI;
}
}   // namespace ns_BSSkin_Instance_GetRTTI

// @f4 0x141bb4fb0
namespace ns_BSTArray_InitialReserve_BSSkinInstance {
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

uint64_t BSTArray_InitialReserve_BSSkinInstance(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable);
    const uint64_t callResult1 = BSTArrayBase_InitialReserve((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(arg2), 0x50);
    return callResult1;
}
}   // namespace ns_BSTArray_InitialReserve_BSSkinInstance

// @f4 0x141bb4ff0
namespace ns_BSTArray_InitialSetup_BSSkinInstance {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

extern NiPoint3 NiPoint3_ZERO_2;

__declspec(align(16)) struct NiMatrix3
{
    float entry[3][4];
};

__declspec(align(16)) struct NiTransform
{
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    NiTransform() : scale(1.0f) {}
};

// One 0x50-byte element: an anchor point and a transform.
__declspec(align(16)) struct AnchoredTransform
{
    NiPoint3 point;
    uint32_t unk0C;
    NiTransform transform;

    AnchoredTransform() : point(NiPoint3_ZERO_2), unk0C(0) {}
};

template <int Alignment>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator
    {
    public:
        void* data;
        uint32_t capacity;
    };

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(Allocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        Allocator* allocator;
    };
};

bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

struct AnchoredTransformArray
{
    BSTAlignedHeapArrayAllocator<16>::Allocator allocator;
    BSTArrayBase base;

    // Default-constructs count elements starting at index.
    void ConstructItems(uint32_t index, uint32_t count)
    {
        AnchoredTransform* item = static_cast<AnchoredTransform*>(allocator.data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (item) AnchoredTransform();
            ++item;
        }
    }

    // Grows or shrinks the block to hold count elements.
    bool SetAllocSize(uint32_t count)
    {
        BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(&allocator);
        return BSTArrayBase_InitialReserve(&base, functor, count, sizeof(AnchoredTransform));
    }

    bool BSTArray_InitialSetup_BSSkinInstance(uint32_t capacity, uint32_t count);
};

// Empties the array, reserves room for max(capacity, count) elements and default-constructs count of them.
bool AnchoredTransformArray::BSTArray_InitialSetup_BSSkinInstance(uint32_t capacity, uint32_t count)
{
    base.size = 0;
    bool result = SetAllocSize(capacity > count ? capacity : count);
    if (result && count != 0) {
        ConstructItems(0, count);
        base.size = count;
    }
    return result;
}
}   // namespace ns_BSTArray_InitialSetup_BSSkinInstance

// @f4 0x141bb50c0
namespace ns_BSTAlignedHeapArrayAllocator_Allocator_Reallocate {
uint64_t BSTAlignedHeapArrayAllocatorBase_Reallocate(uint64_t, uint8_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

uint64_t BSTAlignedHeapArrayAllocator_Allocator_Reallocate(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    const uint64_t callResult1 = BSTAlignedHeapArrayAllocatorBase_Reallocate(arg1, 16, static_cast<uint32_t>(arg2), static_cast<uint32_t>(arg3), static_cast<uint32_t>(arg4), static_cast<uint32_t>(arg5), static_cast<uint32_t>(arg6));
    return callResult1;
}
}   // namespace ns_BSTAlignedHeapArrayAllocator_Allocator_Reallocate

// @f4 0x141bb5110
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_BSSkinInstance {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_141bb5110 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_BSSkinInstance(PointerArray_141bb5110* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_BSSkinInstance

// @f4 0x141bb51a0
namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_141bb51a0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_NiTransform_BSTArrayHeapAllocator_SetSize(PointerArray_141bb51a0* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_SetSize

// @f4 0x141bb5230
namespace ns_BSTArray_SetSize_BSSkinInstance {
namespace bst_ss_141bb5230 {

struct AlignedAlloc {
    void* data;
    uint32_t capacity;
};

struct Arr {
    AlignedAlloc alloc;
    BSTArrayBase base;
};

} // namespace bst_ss_141bb5230

extern "C" bool BSTAlignedHeapArrayAllocatorBase_Allocate(bst_ss_141bb5230::AlignedAlloc* alloc, uint8_t align, uint32_t count, uint32_t itemSize);
extern "C" bool BSTAlignedHeapArrayAllocatorBase_Reallocate(bst_ss_141bb5230::AlignedAlloc* alloc, uint8_t align, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
extern "C" void BSTArray_ConstructDefaultItems_BSSkinInstance(bst_ss_141bb5230::Arr* self, uint32_t startIdx, uint32_t count);

extern "C" bool BSTArray_SetSize_BSSkinInstance(bst_ss_141bb5230::Arr* self, uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (self->alloc.data) {
            self->base.size = 0;
        }
    } else if (newSize == self->base.size) {
        ok = true;
    } else {
        uint32_t oldSize = self->base.size;
        if (newSize > self->alloc.capacity) {
            if (self->alloc.capacity == 0) {
                ok = BSTAlignedHeapArrayAllocatorBase_Allocate(&self->alloc, 0x10, newSize, 0x50);
            } else {
                ok = BSTAlignedHeapArrayAllocatorBase_Reallocate(&self->alloc, 0x10, newSize, oldSize, 0, 0, 0x50);
            }
            if (ok) {
                BSTArray_ConstructDefaultItems_BSSkinInstance(self, self->base.size, newSize - self->base.size);
            }
        } else if (newSize >= oldSize) {
            BSTArray_ConstructDefaultItems_BSSkinInstance(self, oldSize, newSize - oldSize);
        }
    }
    if (ok) {
        self->base.size = newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BSSkinInstance
