// Functions of Havok/behavior/behavior/character/hkbCharacterData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x14198d7f0
namespace ns_hkbCharacterData_setStringData {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbCharacterStringData : public hkReferencedObject
{
};

class hkbCharacterData : public hkReferencedObject
{
public:
    void setStringData(hkbCharacterStringData* stringData);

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
    hkRefPtr<hkbCharacterStringData> m_stringData;
};

// src: PC_PDB_2019 0x14198d7f0
void hkbCharacterData::setStringData(hkbCharacterStringData* stringData)
{
    m_stringData = stringData;
}
}   // namespace ns_hkbCharacterData_setStringData

// @f4 0x14198d880
namespace ns_hkbCharacterData_setMirroredSkeletonInfo {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbMirroredSkeletonInfo : public hkReferencedObject
{
};

class hkbCharacterData : public hkReferencedObject
{
public:
    void setMirroredSkeletonInfo(hkbMirroredSkeletonInfo* mirroredSkeletonInfo);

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
    hkRefPtr<hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;
};

// src: PC_PDB_2019 0x14198d880
void hkbCharacterData::setMirroredSkeletonInfo(hkbMirroredSkeletonInfo* mirroredSkeletonInfo)
{
    m_mirroredSkeletonInfo = mirroredSkeletonInfo;
}
}   // namespace ns_hkbCharacterData_setMirroredSkeletonInfo

// @f4 0x14198db90
namespace ns_hkbCharacterData_getNumBoneAttachments {
struct Inner
{
    uint8_t unk00[0x28];
    int value;
};

struct Outer
{
    uint8_t unk00[0xb0];
    Inner* inner;
    uint8_t unk_b8[0x10];
    int limit;
};

int hkbCharacterData_getNumBoneAttachments(Outer* outer)
{
    Inner* inner = outer->inner;
    if (inner != 0)
    {
        int result = outer->limit;
        if (inner->value < result)
            result = inner->value;
        return result;
    }
    return 0;
}
}   // namespace ns_hkbCharacterData_getNumBoneAttachments

// @f4 0x14198dbc0
namespace ns_hkbCharacterData_ctor_hkFinishLoadedObjectFlag {
struct hkFinishLoadedObjectFlag { int m_finishing; };
struct hkStringPtr { const char* m_stringAndFlag; };
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(hkStringPtr* self, hkFinishLoadedObjectFlag flag);

// src: PC_PDB_2019 0x14198dbc0 hkbCharacterData::hkbCharacterData
class hkbCharacterData {
public:
  virtual ~hkbCharacterData();
  char pad0[0x18];
  hkStringPtr m_name;               // 0x20
  char pad1[0xe4 - 0x28];
  uint16_t m_memSizeAndFlags;       // 0xe4
  hkbCharacterData(hkFinishLoadedObjectFlag flag);
};
hkbCharacterData::hkbCharacterData(hkFinishLoadedObjectFlag flag)
{
  hkStringPtr_ctor_hkFinishLoadedObjectFlag(&m_name, flag);
  if (flag.m_finishing) m_memSizeAndFlags = 2;
}
}   // namespace ns_hkbCharacterData_ctor_hkFinishLoadedObjectFlag

// @f4 0x14198de10
namespace ns_hkbCharacterControllerSetup_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbCharacterControllerSetup_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m10);
    return apArg1;
}
}   // namespace ns_hkbCharacterControllerSetup_ctor_hkFinishLoadedObjectFlag

// @f4 0x14198de30
namespace ns_hkbCharacterControllerSetup_ctor_void {
extern void hkStringPtr_ctor_void(uint64_t);

uint32_t * hkbCharacterControllerSetup_ctor_void(uint32_t *argument1)
{
  *argument1 = 1;
  *(uint8_t *)(argument1 + 1) = 0xff;
  argument1[2] = 0x3fd9999a;
  argument1[3] = 0x3ecccccd;
  hkStringPtr_ctor_void((uint64_t)(argument1 + 4));
  *(uint8_t *)(argument1 + 6) = 0;
  *(uint64_t *)(argument1 + 8) = 0;
  return argument1;
}
}   // namespace ns_hkbCharacterControllerSetup_ctor_void

// @f4 0x14198de70
namespace ns_hkbRigidBodySetup_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbRigidBodySetup_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m10);
    return apArg1;
}
}   // namespace ns_hkbRigidBodySetup_ctor_hkFinishLoadedObjectFlag

// @f4 0x14198de90
namespace ns_hkbRigidBodySetup_ctor_void {
extern void hkStringPtr_ctor_void(uint64_t);

uint32_t * hkbRigidBodySetup_ctor_void(uint32_t *argument1)
{
  *argument1 = 1;
  *(uint8_t *)(argument1 + 1) = 0xff;
  argument1[2] = 0x3fd9999a;
  argument1[3] = 0x3ecccccd;
  hkStringPtr_ctor_void((uint64_t)(argument1 + 4));
  *(uint8_t *)(argument1 + 6) = 0;
  return argument1;
}
}   // namespace ns_hkbRigidBodySetup_ctor_void

// @f4 0x14198dee0
namespace ns_hkbShapeSetup_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbShapeSetup_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_hkbShapeSetup_ctor_hkFinishLoadedObjectFlag

// @f4 0x14198df00
namespace ns_hkbShapeSetup_ctor_void {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
};

void hkStringPtr_ctor_void(void*);

void* hkbShapeSetup_ctor_void(Object* apArg1)
{
    apArg1->m0 = 0x3fd9999a;
    apArg1->m4 = 0x3ecccccd;
    hkStringPtr_ctor_void(&apArg1->m8);
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_hkbShapeSetup_ctor_void

// @f4 0x14198df40
namespace ns_hkArray_hkMatrix4f_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14198df40)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkMatrix4f_hkContainerHeapAllocator_dtor

// @f4 0x14198dfa0
namespace ns_hkArray_hkbVariableInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x14198dfa0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Elem
{
	char m_pad[6];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14198dfa0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbVariableInfo_hkContainerHeapAllocator_dtor
