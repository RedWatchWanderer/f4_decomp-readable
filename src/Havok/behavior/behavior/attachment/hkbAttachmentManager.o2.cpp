// Functions of Havok/behavior/behavior/attachment/hkbAttachmentManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418c6890
namespace ns_hkbAttachmentManager_ctor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }
    char pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hkCriticalSection
{
public:
    hkCriticalSection(int spinCount) throw();
    static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes); }
    static void operator delete(void*) {}
    char data[0x28];
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkbPhysicsInterface : public hkReferencedObject
{
public:
    char pad[0x10];
};

class hkbAttachmentManager
{
public:
    hkbAttachmentManager(hkbPhysicsInterface* physicsInterface);

    void* m_data;                       // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
    hkbPhysicsInterface* m_physicsInterface;   // 0x10
    hkCriticalSection* m_criticalSection;      // 0x18
};

// src: PC_PDB_2019 0x1418c6890
hkbAttachmentManager::hkbAttachmentManager(hkbPhysicsInterface* physicsInterface)
{
    m_data = 0;
    m_size = 0;
    m_capacityAndFlags = 0x80000000;
    if (physicsInterface)
        physicsInterface->addReference();
    m_physicsInterface = physicsInterface;
    m_criticalSection = new hkCriticalSection(0);
}
}   // namespace ns_hkbAttachmentManager_ctor

// @f4 0x1418c6930
namespace ns_hkbAttachmentManager_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkbAttachmentManager_detach(void* owner, int mode, bool present);

class TlsAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void Free(void* block, uint32_t size);
};

class GlobalAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

struct TlsData {
    uint8_t pad0[0x58];
    TlsAllocator* allocator;
};

union TokenState {
    long value;
    struct Parts {
        uint16_t count;
        uint16_t flag;
    } parts;
};

struct Token {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void release();
    TokenState state;
};

struct hkbAttachmentManager {
    void** data;
    uint32_t size;
    uint32_t capacity;
    Token* token;
    CRITICAL_SECTION* criticalSection;

    ~hkbAttachmentManager();
};

// src: PC_PDB_2019 0x1418c6930
hkbAttachmentManager::~hkbAttachmentManager()
{
    for (int index = (int)size - 1; index >= 0; --index) {
        hkbAttachmentManager_detach(this, 0, data[index] != 0);
    }

    CRITICAL_SECTION* critical = criticalSection;
    if (critical != 0) {
        DeleteCriticalSection(critical);
        TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->allocator->Free(critical, 0x28);
    }

    Token* tok = token;
    if (tok != 0) {
        if (tok->state.parts.flag != 0) {
            long current;
            long next;
            do {
                current = tok->state.value;
                next = current ^ (((current - 1) ^ current) & 0xFFFF);
            } while (_InterlockedCompareExchange(&tok->state.value, next, current) != current);
            if ((uint16_t)next == 0)
                tok->release();
        }
    }
    (&token)[0] = 0;

    int cap = (int)capacity;
    (&size)[0] = 0;
    if (cap >= 0)
        reinterpret_cast<GlobalAllocator*>(hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 8);
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkbAttachmentManager_dtor

// @f4 0x1418c6b40
namespace ns_hkbAttachmentManager_detach {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

struct hkbRefCounted {
  void **methods;
  union {
    volatile long count;
    struct {
      unsigned short refs, allocationFlags;
    };
  };
  __forceinline void Release() {
    if (!allocationFlags)
      return;
    long expected;
    long updated;
    do {
      expected = count;
      updated = expected ^ (((expected - 1) ^ expected) & 0xffff);
    } while (_InterlockedCompareExchange(&count, updated, expected) != expected);
    if ((updated & 0xffff) == 0) {
      typedef void (*Destroy)(hkbRefCounted *);
      reinterpret_cast<Destroy>(methods[3])(this);
    }
  }
};
class hkbAttachmentSetup;
struct hkbAttachmentInstance {
  hkbAttachmentSetup *m_setup;
};
extern void *hkbAttachmentInstance_scalar_deleting_dtor(hkbAttachmentInstance *self, unsigned int flags);
class hkbPhysicsInterface;
class hkbAttachmentManager {
public:
  unsigned int detach(hkbAttachmentInstance *attachment, bool deleteAttachment);
  hkArray<hkbAttachmentInstance *> m_attachments;
  hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
  void *m_criticalSection;

private:
  void removeConstraint(hkbAttachmentInstance *attachment);
};

// src: PC_PDB_2019 0x1418c6b40
unsigned int hkbAttachmentManager::detach(hkbAttachmentInstance *attachment, bool deleteAttachment) {
  EnterCriticalSection(m_criticalSection);
  int index = m_attachments.indexOf(attachment);
  if (index >= 0) {
    removeConstraint(attachment);
    m_attachments.removeAtAndCopy(index);
    reinterpret_cast<hkbRefCounted *>(attachment->m_setup)->Release();
  }
  if (deleteAttachment && attachment) {
    hkbAttachmentInstance_scalar_deleting_dtor(attachment, 1);
  }
  LeaveCriticalSection(m_criticalSection);
  return index >= 0;
}
}   // namespace ns_hkbAttachmentManager_detach

// @f4 0x1418c6e70
namespace ns_hkbAttachmentManager_update {
// src: PC_PDB_2019 0x1418c6e70
// hkbAttachmentManager::update: advance every attachment and drive the physics side of it.

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
};

template <typename ENUM, typename STORAGE>
struct hkEnum
{
    STORAGE m_storage;

    operator ENUM() const { return static_cast<ENUM>(m_storage); }
};

struct hkbAttachmentSetup
{
    enum AttachmentType
    {
        ATTACHMENT_TYPE_KEYFRAME_RIGID_BODY = 0,
        ATTACHMENT_TYPE_BALL_SOCKET_CONSTRAINT = 1,
        ATTACHMENT_TYPE_RAGDOLL_CONSTRAINT = 2,
        ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL = 3,
        ATTACHMENT_TYPE_NONE = 4
    };

    char m_header[0x2c];
    hkEnum<AttachmentType, signed char> m_attachmentType;
};

struct hkbAttachmentInstance
{
    hkbAttachmentSetup* m_setup;
    char m_handles[0x60];
    float m_timeElapsed;
};

struct hkbSceneCharacters;
struct hkbPhysicsInterface;
struct hkCriticalSection;

class hkbAttachmentManager
{
public:
    void update(float timestep, hkbSceneCharacters& sceneCharacters, bool fixup);

private:
    void updateKeyframeRigidBody(float timestep, hkbAttachmentInstance* attachment, hkbSceneCharacters& sceneCharacters);
    void updateSetWorldFromModel(float timestep, hkbAttachmentInstance* attachment, hkbSceneCharacters& sceneCharacters, bool fixup);

    hkArray<hkbAttachmentInstance*> m_attachments;
    hkbPhysicsInterface* m_physicsInterface;
    hkCriticalSection* m_criticalSection;
};

void hkbAttachmentManager::update(float timestep, hkbSceneCharacters& sceneCharacters, bool fixup)
{
    const int numAttachments = m_attachments.getSize();
    for (int i = 0; i < numAttachments; i++)
    {
        hkbAttachmentInstance* attachment = m_attachments[i];

        if (!fixup)
        {
            attachment->m_timeElapsed += timestep;
        }

        switch (attachment->m_setup->m_attachmentType)
        {
        case hkbAttachmentSetup::ATTACHMENT_TYPE_KEYFRAME_RIGID_BODY:
            if (timestep > 0.0f && !fixup)
            {
                updateKeyframeRigidBody(timestep, attachment, sceneCharacters);
            }
            break;
        case hkbAttachmentSetup::ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL:
            if (timestep > 0.0f || fixup)
            {
                updateSetWorldFromModel(timestep, attachment, sceneCharacters, fixup);
            }
            break;
        }
    }
}
}   // namespace ns_hkbAttachmentManager_update

// @f4 0x1418c6f50
namespace ns_hkbAttachmentManager_setPhysicsInterface {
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

class hkbPhysicsInterface : public hkReferencedObject
{
};

class hkbAttachmentManager : public hkReferencedObject
{
public:
    void setPhysicsInterface(hkbPhysicsInterface* physicsInterface);


    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
};

// src: PC_PDB_2019 0x1418c6f50
void hkbAttachmentManager::setPhysicsInterface(hkbPhysicsInterface* physicsInterface)
{
    m_physicsInterface = physicsInterface;
}
}   // namespace ns_hkbAttachmentManager_setPhysicsInterface
