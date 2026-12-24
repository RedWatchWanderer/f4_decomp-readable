// Functions of Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpFirstPersonGun in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f8ba60
namespace ns_hknpFirstPersonGun_ctor_void {
extern const char string_2[];

struct hkStringPtr {
    const char* string;
};
void hkStringPtr_ctor_char(hkStringPtr* self, const char* text) throw();

struct Flag { uint8_t v; Flag() throw() : v(0) {} };

struct hkCounts {
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    int size;
    int capacityAndFlags;
    hkCounts() throw() {}
};
struct hkArrayEmpty {
    void* data;
    hkCounts counts;
    hkArrayEmpty() throw() {}
    void Init() throw()
    {
        data = 0;
        counts.size = 0;
        counts.capacityAndFlags = DONT_DEALLOCATE;
    }
    enum { DONT_DEALLOCATE = 0x80000000 };
};

struct Header {
    uint16_t memSize;           // 0x08
    uint16_t refCount;          // 0x0a
    Header() throw() : memSize(1), refCount(0xffff) {}
};

// src: RTTI.
class hknpFirstPersonGun : public Header {
public:
    hknpFirstPersonGun() throw();
    virtual void v0();
private:
    char pad0c[4];
    Flag flag10;      // 0x10
    char pad11[7];
    hkStringPtr name; // 0x18
    uint8_t type;               // 0x20
    char pad21[7];
    hkArrayEmpty array; // 0x28
    int extra;                  // 0x38
};

hknpFirstPersonGun::hknpFirstPersonGun() throw()
{
    hkStringPtr_ctor_char(&name, string_2);
    type = 0x71;
    array.Init();
    extra = 0;
}
}   // namespace ns_hknpFirstPersonGun_ctor_void

// @f4 0x141f8bac0
namespace ns_hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag {
struct hkFinishLoadedObjectFlag {
    int32_t m_finishing;
};

struct hknpGunMember {
    __forceinline hknpGunMember() {
        hkStringPtr_ctor_hkFinishLoadedObjectFlag();
    }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();

    uint8_t unk00[0x10];
};

class hknpFirstPersonGun {
public:
    __forceinline hknpFirstPersonGun(hkFinishLoadedObjectFlag flag) : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {
        if (flag.m_finishing) {
            m_enabled = false;
        }
    }
    virtual ~hknpFirstPersonGun();

    hknpFirstPersonGun* hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag flag);

    uint64_t unk08;
    bool m_enabled;
    uint8_t unk11[7];
    hknpGunMember m_member;
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

// Constructs the gun in place (finish-loading constructor).
hknpFirstPersonGun* hknpFirstPersonGun::hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag flag) {
    this->hknpFirstPersonGun::hknpFirstPersonGun(flag);
    return this;
}
}   // namespace ns_hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f8bb10
namespace ns_hknpFirstPersonGun_dtor {
struct ReferencedObject
{
    virtual void Destroy();
    virtual void GetClass();
    virtual void GetStatistics();
    virtual void DeleteThis();

    union ReferenceState
    {
        long word;
        volatile long atomic;
        struct
        {
            uint16_t references;
            uint16_t allocationSize;
        } counts;
        struct
        {
            unsigned long references : 16;
            unsigned long allocationSize : 16;
        } bits;
    } state;

    void Release()
    {
        if (state.counts.allocationSize)
        {
            long previous;
            uint32_t next;
            do
            {
                previous = state.atomic;
                ReferenceState updated;
                updated.word = previous;
                --updated.bits.references;
                next = updated.word;
            } while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

            if (static_cast<uint16_t>(next) == 0)
            {
                DeleteThis();
            }
        }
    }
};

struct HeapAllocator
{
    const void* const* dispatch;

    void Free(void* allocation, int32_t bytes)
    {
        typedef void (*FreeAllocation)(HeapAllocator*, void*, int32_t);
        reinterpret_cast<FreeAllocation>(dispatch[4])(this, allocation, bytes);
    }
};

struct GunName
{
    const char* text;
};

struct GunResourceArray
{
    ReferencedObject** entries;
    int32_t count;
    int32_t capacityAndFlags;
};

struct hknpFirstPersonGun
{
    const void* dispatch;
    uint32_t referenceState;
    void* userData;
    GunName name;
    uint32_t gunType;
    GunResourceArray resources;
};

extern const char hknpFirstPersonGun_vftable;
extern const char hkBaseObject_vftable;
extern HeapAllocator hkContainerHeapAllocator_s_alloc;
void hkStringPtr_dtor(GunName* name);

void hknpFirstPersonGun_dtor(hknpFirstPersonGun* gun)
{
    gun->dispatch = &hknpFirstPersonGun_vftable;
    for (int32_t index = 0; index < gun->resources.count; ++index)
    {
        gun->resources.entries[index]->Release();
    }
    const int32_t capacity = gun->resources.capacityAndFlags;
    gun->resources.count = 0;
    if (capacity >= 0)
    {
        hkContainerHeapAllocator_s_alloc.Free(gun->resources.entries, (capacity & 0x3fffffff) * sizeof(*gun->resources.entries));
    }
    gun->resources.entries = 0;
    gun->resources.capacityAndFlags = static_cast<int32_t>(0x80000000);
    hkStringPtr_dtor(&gun->name);
    gun->dispatch = &hkBaseObject_vftable;
}
}   // namespace ns_hknpFirstPersonGun_dtor

// @f4 0x141f8bc00
namespace ns_hknpFirstPersonGun_quitGun {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void hknpFirstPersonGun_quitGun(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace ns_hknpFirstPersonGun_quitGun

// @f4 0x141f8bc10
namespace ns_hknpFirstPersonGun_getName {
class hkStringPtr
{
public:
    enum { OWNED_FLAG = 0x1 };

    const char* cString() const
    {
        return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_stringAndFlag) & ~uintptr_t(OWNED_FLAG));
    }

    const char* m_stringAndFlag;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

struct hkContainerHeapAllocator;
class hknpFirstPersonGunBulletListener;

template<typename T, typename Allocator>
class hkArray
{
public:
    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

class hknpFirstPersonGun : public hkReferencedObject
{
public:
    enum Type {};
    enum KeyboardKey {};

    virtual const char* getName() const;

    hkEnum<Type, uint8_t>                                                   m_type;
    hkStringPtr                                                             m_name;
    hkEnum<KeyboardKey, uint8_t>                                            m_keyboardKey;
    hkArray<hknpFirstPersonGunBulletListener*, hkContainerHeapAllocator>    m_listeners;
    unsigned int                                                            m_collisionFilterInfo;
};

// src: PC_PDB_2019 0x141f8bc10
const char* hknpFirstPersonGun::getName() const
{
    return m_name.cString();
}
}   // namespace ns_hknpFirstPersonGun_getName

// @f4 0x141f8bf90
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpFirstPersonGun_calcVelocityToTarget {
// src: PC_PDB_2019 0x141f8bf90
// hknpFirstPersonGun::calcVelocityToTarget

// Havok's global constant tables are not in the symbol map; bind them by address for the shared prelude.
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hknpFirstPersonGun
{
public:
    static void calcVelocityToTarget(const hkVector4f& position, const hkVector4f& target, const hkVector4f& gravity,
                                     float speed, hkVector4f& velocity);
};

// Velocity that carries a projectile at the given speed from position to target, with the drop under gravity
// compensated by an extra upward component that is never faster than the speed itself.
void hknpFirstPersonGun::calcVelocityToTarget(const hkVector4f& position, const hkVector4f& target,
                                              const hkVector4f& gravity, float speed, hkVector4f& velocity)
{
    hkVector4f delta;
    delta.setSub(target, position);
    const hkSimdFloat32 distance = delta.length<3>();
    if (distance.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        hkSimdFloat32 sspeed;
        sspeed.setFromFloat(speed);

        hkSimdFloat32 time;
        time.setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>(distance, sspeed);

        hkVector4f compensation;
        compensation.setMul(-time * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>(), gravity);

        const hkSimdFloat32 compensationSpeed = compensation.length<3>();
        if (compensationSpeed.isGreater(sspeed)) {
            hkSimdFloat32 scale;
            scale.setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>(sspeed, compensationSpeed);
            compensation.mul(scale);
        }

        hkSimdFloat32 directScale;
        directScale.setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>(sspeed, distance);
        velocity.setAddMul(compensation, delta, directScale);
    } else {
        velocity = delta;
    }
}
}   // namespace ns_hknpFirstPersonGun_calcVelocityToTarget
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
