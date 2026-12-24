// Functions of Havok/behavior/behavior/attachment/hkbAttachmentManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x1418c8180
namespace ns_hkbAttachmentManager_addConstraint {
struct hkLocalFrame;
struct hkbHandle {
  char handleHeader[16];
  const hkLocalFrame *m_frame;
  hkRefPtr<hkReferencedObject> m_rigidBody;
  char characterAndBone[16];
};
struct hkbAttachmentTargets {
  hkbHandle m_attacherHandle, m_attacheeHandle;
};
struct hkbAttachmentSetup {
  char blendAndLimits[44];
  signed char m_attachmentType;
};
struct hkbAttachmentInstance {
  hkbAttachmentSetup *m_setup;
  hkbAttachmentTargets m_targets;
  float m_timeAttached;
  hkRefPtr<hkReferencedObject> m_constraint;
};
struct hkbConstraintSetup {
  signed char m_type;
};
struct hkbConstraintInstanceSetup {
  hkReferencedObject *m_rigidBodyA, *m_rigidBodyB;
  const hkLocalFrame *m_frame;
};
class hkbRagdollInterface;
class hkbCharacterSetup;
class hkRootLevelContainer;
class hkbCharacterController;
struct hkbCharacterControllerSetup;
struct hkbCharacterControllerInstanceSetup;
class hkbRagdollController;
struct hkbRagdollControllerSetup;
struct hkbRagdollControllerInstanceSetup;
struct hkbRigidBodySetup {
  enum Type : int;
};
struct hkSimplePropertyValue;
struct hkbSpatialQueryInterface {
  virtual ~hkbSpatialQueryInterface();
  virtual hkBool castRay(hkVector4f const &, hkVector4f const &, float &,
                         hkVector4f &) = 0;
  virtual hkBool castRay(hkVector4f const &, hkVector4f const &, unsigned int,
                         float &, hkVector4f &) = 0;
  virtual void getNearbyRigidBodies(
      hkVector4f const &, float, unsigned int,
      hkArray<hkReferencedObject *, hkContainerHeapAllocator> &) const = 0;
  virtual void lock() = 0;
  virtual void unlock() = 0;
};
class hkbPhysicsInterface : public hkReferencedObject,
                            public hkbSpatialQueryInterface {
public:
  virtual hkbRagdollInterface *
  createRagdollInterface(hkbCharacterSetup const *,
                         hkRootLevelContainer const &) const = 0;
  virtual hkbCharacterController *createCharacterController(
      hkbCharacterControllerSetup const &,
      hkbCharacterControllerInstanceSetup const &) const = 0;
  virtual hkbRagdollController *
  createRagdollController(hkbRagdollControllerSetup const &,
                          hkbRagdollControllerInstanceSetup const &) const = 0;
  virtual hkBool isRigidBodyInWorld(hkReferencedObject *) const = 0;
  virtual hkBool isCollisionEnabled(unsigned int, unsigned int) const = 0;
  virtual void getGravity(hkVector4f &) const = 0;
  virtual void step(float) = 0;
  virtual void endFrame() = 0;
  virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject *,
                                            hkVector4f &) const = 0;
  virtual void setRigidBodyTransformImpl(hkReferencedObject *,
                                         hkQsTransformf const &) const = 0;
  virtual void getRigidBodyTransformImpl(hkReferencedObject *,
                                         hkQsTransformf &) const = 0;
  virtual void getRigidBodyFutureTransformImpl(hkReferencedObject *, float,
                                               hkQsTransformf &) const = 0;
  virtual hkLocalFrame const *
  getRigidBodyLocalFrameImpl(hkReferencedObject *) const = 0;
  virtual void setRigidBodyLinearVelocityImpl(hkReferencedObject *,
                                              hkVector4f const &) const = 0;
  virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject *,
                                              hkVector4f &) const = 0;
  virtual void setRigidBodyAngularVelocityImpl(hkReferencedObject *,
                                               hkVector4f const &) const = 0;
  virtual void getRigidBodyAngularVelocityImpl(hkReferencedObject *,
                                               hkVector4f &) const = 0;
  virtual hkbRigidBodySetup::Type
  getRigidBodyTypeImpl(hkReferencedObject *) const = 0;
  virtual void setRigidBodyTypeImpl(hkReferencedObject *,
                                    hkbRigidBodySetup::Type,
                                    hkbRagdollInterface *) const = 0;
  virtual unsigned int
  getRigidBodyCollisionFilterInfoImpl(hkReferencedObject *) const = 0;
  virtual void setRigidBodyCollisionFilterInfoImpl(hkReferencedObject *,
                                                   unsigned int) const = 0;
  virtual void disableRigidBodyCollisionImpl(hkReferencedObject *,
                                             hkReferencedObject *,
                                             int) const = 0;
  virtual hkSimplePropertyValue
  getRigidBodyPropertyImpl(hkReferencedObject *, unsigned short) const = 0;
  virtual void setRigidBodyPropertyImpl(hkReferencedObject *, unsigned short,
                                        hkSimplePropertyValue) const = 0;
  virtual hkReferencedObject *
  createConstraintImpl(hkbConstraintSetup const &,
                       hkbConstraintInstanceSetup const &) = 0;
};
class hkbAttachmentManager {
  hkArray<hkbAttachmentInstance *> m_attachments;
  hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
  void addConstraint(hkbAttachmentInstance *);
};

// src: PC_PDB_2019 0x1418c8180
void hkbAttachmentManager::addConstraint(hkbAttachmentInstance *attachment) {
  hkbAttachmentSetup *setup = attachment->m_setup;
  attachment->m_constraint = static_cast<hkReferencedObject *>(0);
  switch (setup->m_attachmentType) {
  case 1:
    if (m_physicsInterface) {
      hkReferencedObject *bodyA =
          attachment->m_targets.m_attacherHandle.m_rigidBody;
      hkReferencedObject *bodyB =
          attachment->m_targets.m_attacheeHandle.m_rigidBody;
      if (bodyA && bodyB) {
        hkbConstraintSetup constraintSetup = {0};
        hkbConstraintInstanceSetup instanceSetup = {
            bodyA, bodyB, attachment->m_targets.m_attacherHandle.m_frame};
        m_physicsInterface->lock();
        attachment->m_constraint = m_physicsInterface->createConstraintImpl(
            constraintSetup, instanceSetup);
        m_physicsInterface->unlock();
      }
    }
    break;
  case 2:
    if (m_physicsInterface) {
      hkReferencedObject *bodyA =
          attachment->m_targets.m_attacherHandle.m_rigidBody;
      hkReferencedObject *bodyB =
          attachment->m_targets.m_attacheeHandle.m_rigidBody;
      if (bodyA && bodyB) {
        hkbConstraintSetup constraintSetup = {1};
        hkbConstraintInstanceSetup instanceSetup = {
            bodyA, bodyB, attachment->m_targets.m_attacherHandle.m_frame};
        m_physicsInterface->lock();
        attachment->m_constraint = m_physicsInterface->createConstraintImpl(
            constraintSetup, instanceSetup);
        m_physicsInterface->unlock();
      }
    }
    break;
  }
}
}   // namespace ns_hkbAttachmentManager_addConstraint

// @f4 0x1418c83b0
namespace ns_hkbAttachmentManager_removeConstraint {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void addReference() const;
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    hkRefPtr& operator=(T* e) {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbPhysicsInterface {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void removeConstraint(hkReferencedObject* constraint);   // e8
};
class hkbAttachmentInstance {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    hkRefPtr<hkReferencedObject> m_constraint;   // 70
};
class hkbAttachmentManager {
public:
    void removeConstraint(hkbAttachmentInstance* attachment);
    uint64_t m_unk00, m_unk08;
    hkbPhysicsInterface* m_physicsInterface;   // 10
};

// src: PC_PDB_2019 0x1418c83b0
void hkbAttachmentManager::removeConstraint(hkbAttachmentInstance* attachment) {
    if (attachment->m_constraint) {
        if (m_physicsInterface)
            m_physicsInterface->removeConstraint(attachment->m_constraint);
        attachment->m_constraint = 0;
    }
}
}   // namespace ns_hkbAttachmentManager_removeConstraint

// @f4 0x1418c8480
namespace ns_hkAllocateStack_hkbAttachmentInstance {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1418c8480)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkbAttachmentInstance(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkbAttachmentInstance

// @f4 0x1418c84d0
namespace ns_hkDeallocateStack_hkbAttachmentInstance {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418c84d0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkbAttachmentInstance(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbAttachmentInstance

// @f4 0x1418c8620
namespace ns_hkbAttachmentInstance_ctor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x67];
    void* m70; // +0x70
};

void hkbAttachmentTargets_ctor(void*);

void* hkbAttachmentInstance_ctor(Object* apArg1)
{
    hkbAttachmentTargets_ctor(&apArg1->m8);
    apArg1->m70 = 0;
    return apArg1;
}
}   // namespace ns_hkbAttachmentInstance_ctor

// @f4 0x1418c8750
namespace ns_hkArray_hkbAttachmentInstance_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418c8750)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_hkbAttachmentInstance_hkContainerHeapAllocator_dtor

// @f4 0x1418c8880
namespace ns_hkbAttachmentInstance_dtor {
union RefCountWord
{
    long combined;
    struct
    {
        uint16_t count;
        uint16_t flags;
    } halves;
};

struct RefCountObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;

    RefCountWord refCount;
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    RefCountObject* object;
};

void hkbAttachmentTargets_dtor(void* target);

void hkbAttachmentInstance_dtor(Holder* holder)
{
    RefCountObject* object = holder->object;
    if (object != 0 && object->refCount.halves.flags != 0)
    {
        long oldValue;
        long newValue;
        do
        {
            oldValue = object->refCount.combined;
            uint32_t mixed = (uint32_t)((oldValue - 1) ^ oldValue);
            newValue = oldValue ^ (long)(mixed & 0xffffu);
        } while (_InterlockedCompareExchange(&object->refCount.combined, newValue, oldValue) != oldValue);

        if ((uint16_t)newValue == 0)
            object->unk18();
    }

    void* target = &holder->unk08;
    holder->object = 0;
    hkbAttachmentTargets_dtor(target);
}
}   // namespace ns_hkbAttachmentInstance_dtor

// @f4 0x1418c8990
namespace ns_hkbAttachmentInstance_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbAttachmentInstance_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x78));
  return;
}
}   // namespace ns_hkbAttachmentInstance_operator_new

// @f4 0x1418c89c0
namespace ns_hkbAttachmentInstance_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadLocalBlock
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct WorkerInterface
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

void hkbAttachmentInstance_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadLocalBlock* block = (ThreadLocalBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        WorkerInterface* worker = (WorkerInterface*)block->unk58;
        worker->unk10(object, 0x78);
    }
}
}   // namespace ns_hkbAttachmentInstance_operator_delete

// @f4 0x1418c8a00
namespace ns_hkbAttachmentTargets_operator_assign {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct hkbAttachmentTargets;


struct hkbAttachmentTargets
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned short m28; // +0x28
    uint8_t pad2a[0x16];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    unsigned short m58; // +0x58
    hkbAttachmentTargets& operator=(const hkbAttachmentTargets& __that);
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// src: PC_PDB_2019 0x1418c8a00
hkbAttachmentTargets& hkbAttachmentTargets::operator=(const hkbAttachmentTargets& __that)
{
    this->m10 = __that.m10;
    if (__that.m18 != 0)
    {
        HkAddReference(__that.m18);
    }
    if (this->m18 != 0)
    {
        HkRemoveReference(this->m18);
    }
    this->m18 = __that.m18;
    this->m20 = __that.m20;
    this->m28 = __that.m28;
    this->m40 = __that.m40;
    if (__that.m48 != 0)
    {
        HkAddReference(__that.m48);
    }
    if (this->m48 != 0)
    {
        HkRemoveReference(this->m48);
    }
    this->m48 = __that.m48;
    this->m50 = __that.m50;
    this->m58 = __that.m58;
    return *this;
}
}   // namespace ns_hkbAttachmentTargets_operator_assign

// @f4 0x1418c8b60
namespace ns_hkbAttachmentInstance_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x67];
    void* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};


extern int hkMemoryRouter_s_memoryRouter;
void hkbAttachmentTargets_dtor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* hkbAttachmentInstance_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m70 != 0)
    {
        HkRemoveReference(apArg1->m70);
    }
    apArg1->m70 = 0;
    hkbAttachmentTargets_dtor(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        Object2* result2 = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x78);
    }
    return apArg1;
}
}   // namespace ns_hkbAttachmentInstance_scalar_deleting_dtor

// @f4 0x1418c8c00
namespace ns_hkArrayBase_hkbAttachmentInstance_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkbAttachmentInstance_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbAttachmentInstance_clearAndDeallocate

// @f4 0x1418c8c60
namespace ns_hkArrayBase_hkbAttachmentInstance_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

struct hkbAttachmentInstance;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1418c8c60
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbAttachmentInstance*>::_pushBack(hkMemoryAllocator& alloc, hkbAttachmentInstance* const& t);
}   // namespace ns_hkArrayBase_hkbAttachmentInstance_pushBack

// @f4 0x1418c8ce0
namespace ns_hkArray_clearAndDeallocate_hkbAttachmentManager {
// src: PC_PDB_2019 0x140060630 (twin 0x1418c8ce0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_clearAndDeallocate_hkbAttachmentManager

// @f4 0x1418c8dc0
namespace ns_hkArray_hkbAttachmentInstance_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbAttachmentInstance_hkContainerHeapAllocator_pushBack
