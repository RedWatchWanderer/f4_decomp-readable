// Functions of Havok/behavior/behavior/modifier/gethandleonbone/hkbGetHandleOnBoneModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141edd930
namespace ns_hkbGetHandleOnBoneModifier_ctor {
enum hkbNodeType { HKB_NODE_TYPE_MODIFIER = 0x5e };
extern "C" void hkStringPtr_ctor(void* stringPtr);
extern "C" void* hkbGetHandleOnBoneModifier_vftable;   // hkbGetHandleOnBoneModifier vtable

class Flag {
public:
    Flag() { m_value = 1; }
    unsigned char m_value;
};

class hkbNode {
public:
    hkbNode(hkbNodeType type);
    char m_pad[0x50];
};

class hkbGetHandleOnBoneModifier : public hkbNode {
public:
    hkbGetHandleOnBoneModifier();

    Flag m_flag;                    // +0x50
    void* m_handleOut;              // +0x58
    void* m_localFrameName;         // +0x60
    short m_ragdollBoneIndex;       // +0x68
    short m_animationBoneIndex;     // +0x6a
};

// src: PC_PDB_2019 0x141edd930
hkbGetHandleOnBoneModifier::hkbGetHandleOnBoneModifier()
    : hkbNode(HKB_NODE_TYPE_MODIFIER)
{
    ((void**)this)[m_flag.m_value - 1] = &hkbGetHandleOnBoneModifier_vftable;
    m_handleOut = nullptr;
    hkStringPtr_ctor(&m_localFrameName);
    m_ragdollBoneIndex = -1;
    m_animationBoneIndex = -1;
}
}   // namespace ns_hkbGetHandleOnBoneModifier_ctor

// @f4 0x141edd980
namespace ns_hkbGetHandleOnBoneModifier_ctor_2 {
extern uint8_t hkbModifier_vftable[];
extern uint8_t hkbGetHandleOnBoneModifier_vftable[];
extern void hkStringPtr_ctor_2(uint64_t, uint64_t);
extern void hkbNode_ctor(void);

uint64_t * hkbGetHandleOnBoneModifier_ctor(uint64_t *argument1,int64_t argument2)
{
  hkbNode_ctor();
  *argument1 = reinterpret_cast<uint64_t>(hkbModifier_vftable);
  *(uint8_t *)(argument1 + 10) = *(uint8_t *)(argument2 + 0x50);
  *argument1 = reinterpret_cast<uint64_t>(hkbGetHandleOnBoneModifier_vftable);
  argument1[0xb] = 0;
  hkStringPtr_ctor_2((uint64_t)(argument1 + 0xc), (uint64_t)(argument2 + 0x60));
  *(uint16_t *)(argument1 + 0xd) = *(uint16_t *)(argument2 + 0x68);
  *(uint16_t *)((int64_t)argument1 + 0x6a) = *(uint16_t *)(argument2 + 0x6a);
  return argument1;
}
}   // namespace ns_hkbGetHandleOnBoneModifier_ctor_2

// @f4 0x141edd9f0
namespace ns_hkbGetHandleOnBoneModifier_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    void* m58; // +0x58
    unsigned char m60; // +0x60
};


extern unsigned char hkbGetHandleOnBoneModifier_vftable[];
void hkStringPtr_dtor(void*);
void hkbNode_dtor(void*);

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

void hkbGetHandleOnBoneModifier_dtor(Object* apArg1)
{
    apArg1->m0 = hkbGetHandleOnBoneModifier_vftable;
    hkStringPtr_dtor(&apArg1->m60);
    if (apArg1->m58 != 0)
    {
        HkRemoveReference(apArg1->m58);
    }
    apArg1->m58 = 0;
    hkbNode_dtor(apArg1);
}
}   // namespace ns_hkbGetHandleOnBoneModifier_dtor

// @f4 0x141edda60
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbGetHandleOnBoneModifier_activate {
#define g_vectorfConstants g_vectorfConstants_2

class hkLocalFrame;
class hkLocalFrameGroup;
class hkbCharacter;

class hkLocalFrameCollector : public hkReferencedObject {
public:
};

class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;

  __forceinline hkbHandle() : m_rigidBody(0) {}
  __forceinline void clear() throw() {
    m_frame = 0;
    if ((&m_rigidBody)[0]) (&m_rigidBody)[0]->removeReference();
    m_rigidBody = 0;
    (&m_character)[0] = 0;
    (&m_animationBoneIndex)[0] = -1;
  }
  __forceinline void setRigidBody(hkReferencedObject *rb) throw() {
    if (rb) rb->addReference();
    if (m_rigidBody) m_rigidBody->removeReference();
    (&m_rigidBody)[0] = rb;
  }
  __forceinline bool isValid() const throw() { return (m_rigidBody != 0) || (m_character != 0); }
  __forceinline void operator=(const hkbHandle &handle) throw() {
    m_frame = handle.m_frame;
    if (handle.m_rigidBody) handle.m_rigidBody->addReference();
    if (m_rigidBody) m_rigidBody->removeReference();
    (&m_rigidBody)[0] = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
  }
};

class hkbClosestLocalFrameCollector : public hkLocalFrameCollector {
public:
  hkbClosestLocalFrameCollector(const char *localFrameName) throw();
  virtual ~hkbClosestLocalFrameCollector() throw();
  virtual void addFrame(const hkLocalFrame *frame, float distance);
  void setRigidBody(hkReferencedObject *rb) throw();
  void setCharacterAndBone(hkbCharacter *character, short animationBoneIndex) throw();

  hkbHandle m_handle;
  float m_closestDist;
  hkbHandle m_defaultHandle;
  float m_minDistance;
  const char *m_localFrameName;
  const hkLocalFrameGroup *m_group;
};

class hkLocalFrame {
public:
  virtual ~hkLocalFrame();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void getNearbyFrames(const hkVector4f &target, float maxDistance, hkLocalFrameCollector &collector) const;
  __forceinline void getNearby(const hkVector4f &target, float maxDistance, hkLocalFrameCollector &collector) const throw() {
    getNearbyFrames(target, maxDistance, collector);
  }
};

struct hkaSkeletonX {
  struct LocalFrameOnBone {
    const hkLocalFrame *m_localFrame;
    short m_boneIndex;
  };
  char pad[0x68];
  hkArray<LocalFrameOnBone> m_localFrames;
};
struct hkbCharacterSetupX {
  char pad[0x20];
  hkaSkeletonX *m_skeleton;
};

class hkbRagdollInterface {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual hkReferencedObject *getRigidBodyOfBone(int boneIndex);
  __forceinline hkReferencedObject *getRigidBody(int boneIndex) throw() { return getRigidBodyOfBone(boneIndex); }
};

class hkbCharacter {
public:
  char pad0[0x48];
  hkbRagdollInterface *m_ragdollInterface;
  char pad1[0x78 - 0x50];
  hkbCharacterSetupX *m_setup;
};

class hkbPhysicsLock {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void lock();
  virtual void unlock();
  __forceinline void lockSafe() throw() { lock(); }
  __forceinline void unlockSafe() throw() { unlock(); }
};

class hkbPhysicsInterface : public hkReferencedObject {
public:
  hkbPhysicsLock m_lock;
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
  virtual const hkLocalFrame *getLocalFrame(hkReferencedObject *rigidBody);
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void getCharacterOfRigidBody(hkbCharacter *&out, hkReferencedObject *rigidBody, int attribute);
  __forceinline const hkLocalFrame *getFrame(hkReferencedObject *rigidBody) throw() { return getLocalFrame(rigidBody); }
  __forceinline void getCharacter(hkbCharacter *&out, hkReferencedObject *rigidBody, int attribute) throw() {
    getCharacterOfRigidBody(out, rigidBody, attribute);
  }
};

class hkbContext {
public:
  hkbCharacter *m_character;
  hkbPhysicsInterface *getPhysicsInterface() const throw();
};

extern int hkString_strLen(const char *src) throw();

class hkbGetHandleOnBoneModifier {
public:
  virtual void activate(const hkbContext &context);

  char m_pad[0x58 - 8];
  hkbHandle *m_handleOut;
  hkStringPtr m_localFrameName;
  short m_ragdollBoneIndex;
  short m_animationBoneIndex;
};

// src: PC_PDB_2019 0x141edda60
void hkbGetHandleOnBoneModifier::activate(const hkbContext &context) {
  if (m_handleOut) {
    m_handleOut->clear();
    if (m_ragdollBoneIndex >= 0) {
      hkbRagdollInterface *ragdoll = context.m_character ? context.m_character->m_ragdollInterface : 0;
      hkbPhysicsInterface *physics = context.getPhysicsInterface();
      if (ragdoll && physics) {
        hkReferencedObject *rigidBody = ragdoll->getRigidBody(m_ragdollBoneIndex);
        if (rigidBody) {
          const char *name = m_localFrameName.cString();
          if (name && hkString_strLen(name) > 0) {
            const hkLocalFrame *localFrame = physics->getFrame(rigidBody);
            if (localFrame) {
              hkbClosestLocalFrameCollector collector(m_localFrameName.cString());
              collector.setRigidBody(rigidBody);
              localFrame->getNearby(hkVector4f::getZero(), 3.40282e+38f, collector);
              if (collector.m_handle.isValid()) {
                *m_handleOut = collector.m_handle;
                physics->m_lock.lockSafe();
                hkbCharacter *character;
                physics->getCharacter(character, m_handleOut->m_rigidBody, 0x1400);
                physics->m_lock.unlockSafe();
                m_handleOut->m_character = character;
              }
            }
          } else {
            m_handleOut->m_character = context.m_character;
            m_handleOut->setRigidBody(rigidBody);
          }
        }
      }
    } else if (m_animationBoneIndex != -1) {
      const char *name = m_localFrameName.cString();
      if (name && hkString_strLen(name) > 0) {
        const hkaSkeletonX *skeleton = context.m_character->m_setup->m_skeleton;
        if (skeleton) {
          const hkLocalFrame *localFrame = 0;
          const int boneIndex = m_animationBoneIndex;
          for (int i = 0; i < skeleton->m_localFrames.getSize(); i++) {
            if (skeleton->m_localFrames[i].m_boneIndex == boneIndex) {
              localFrame = skeleton->m_localFrames[i].m_localFrame;
              break;
            }
            if (skeleton->m_localFrames[i].m_boneIndex > boneIndex)
              break;
          }
          if (localFrame) {
            hkbClosestLocalFrameCollector collector(m_localFrameName.cString());
            collector.setCharacterAndBone(context.m_character, m_animationBoneIndex);
            localFrame->getNearby(hkVector4f::getZero(), 3.40282e+38f, collector);
            if (collector.m_handle.isValid())
              *m_handleOut = collector.m_handle;
          }
        }
      } else {
        m_handleOut->m_character = context.m_character;
        m_handleOut->m_animationBoneIndex = m_animationBoneIndex;
      }
    } else {
      m_handleOut->m_character = context.m_character;
    }
  }
}
}   // namespace ns_hkbGetHandleOnBoneModifier_activate
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141eddee0
namespace ns_hkbGetHandleOnBoneModifier_deactivate {
// src: PC_PDB_2019 0x141eddee0

struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger {
    uint8_t unk00[0x58];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace ns_hkbGetHandleOnBoneModifier_deactivate

// @f4 0x141eddf50
namespace ns_hkbGetHandleOnBoneModifier_isValid {
extern void hkStringPtr_operator_assign_char(uint64_t, uint64_t);
extern uint64_t hkbVariableBindingSet_findBindingByMemberPath(uint64_t, uint64_t);

uint8_t hkbGetHandleOnBoneModifier_isValid(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  int64_t value1;
  int64_t value2;
  bool value3;
  bool value4;
  uint8_t value5;

  value1 = *(int64_t *)(argument1 + 0x10);
  if (*(short *)(argument1 + 0x68) < 0) {
    if (value1 != 0) {
      value2 = hkbVariableBindingSet_findBindingByMemberPath((uint64_t)(value1), (uint64_t)("ragdollBoneIndex"));
      if (value2 != 0) goto finish;
    }
    value3 = false;
  }
  else {
finish:
    value3 = true;
  }
  if (*(short *)(argument1 + 0x6a) < 0) {
    if (value1 != 0) {
      value1 = hkbVariableBindingSet_findBindingByMemberPath((uint64_t)(value1), (uint64_t)("animationBoneIndex"));
      if (value1 != 0) goto done;
    }
    value4 = false;
  }
  else {
done:
    value4 = true;
  }
  if ((value3) && (value4)) {
    hkStringPtr_operator_assign_char((uint64_t)(argument3), (uint64_t)("The animation and the ragdoll bone cannot both be set."));
    value5 = 0;
  }
  else {
    value5 = 1;
  }
  return value5;
}
}   // namespace ns_hkbGetHandleOnBoneModifier_isValid

// @f4 0x141ede000
namespace ns_hkbGetHandleOnBoneModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbGetHandleOnBoneModifier_ctor(uint64_t, uint64_t);

void hkbGetHandleOnBoneModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x70));
  if (value1 == 0) {
    return;
  }
  hkbGetHandleOnBoneModifier_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbGetHandleOnBoneModifier_cloneNode

// @f4 0x141ede090
namespace ns_hkbGetHandleOnBoneModifier_operator_new {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void* blockAlloc(int32_t a_numBytes);
};

struct hkMemoryRouter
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
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkbGetHandleOnBoneModifier
{
public:
	static void* operator new(size_t nbytes);
};

// src: PC_PDB_2019 0x141ede090
void* hkbGetHandleOnBoneModifier::operator new(size_t nbytes)
{
	hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	return router->heap->blockAlloc(static_cast<int32_t>(nbytes));
}
}   // namespace ns_hkbGetHandleOnBoneModifier_operator_new

// @f4 0x141ede0c0
namespace ns_hkbGetHandleOnBoneModifier_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbGetHandleOnBoneModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbGetHandleOnBoneModifier_operator_delete

// @f4 0x141ede110
namespace ns_hkbGetHandleOnBoneModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbGetHandleOnBoneModifier_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbGetHandleOnBoneModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbGetHandleOnBoneModifier_scalar_deleting_dtor
