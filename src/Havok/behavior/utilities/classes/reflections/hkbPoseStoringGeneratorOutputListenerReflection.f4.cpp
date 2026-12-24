// Functions of Havok/behavior/utilities/classes/reflections/hkbPoseStoringGeneratorOutputListenerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141deee30
namespace ns_hkbPoseStoringGeneratorOutputListener_StoredPose_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// hkContainerHeapAllocator::s_alloc
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual ~hkContainerHeapAllocatorImpl();
};
extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkArray layout and flags)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;              // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

// src: Havok (hkQsTransformf: translation, rotation quaternion, scale)
struct __declspec(align(16)) hkQsTransformf
{
    float m_translation[4];  // 00
    float m_rotation[4];     // 10
    float m_scale[4];        // 20
};

// src: Havok (hkBaseObject)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

// src: Havok (hkReferencedObject)
class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}

    static void operator delete(void* p, size_t numBytes)
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
        int size = object->m_memSizeAndFlags == 0xffff ? (int)numBytes : object->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    int16_t  m_referenceCount;   // 08
    uint16_t m_memSizeAndFlags;  // 0a 0xffff: allocated with the class size
};

class hkbNode;

// src: PC_PDB_2019 (hkbPoseStoringGeneratorOutputListener)
class hkbPoseStoringGeneratorOutputListener
{
public:
    // src: PC_PDB_2019 (hkbPoseStoringGeneratorOutputListener::StoredPose)
    class StoredPose : public hkReferencedObject
    {
    public:
        StoredPose* ScalarDeletingDestructor(unsigned int flags);

        hkbNode* m_node;                                              // 10
        hkArray<hkQsTransformf, hkContainerHeapAllocator> m_pose;     // 18
        hkQsTransformf m_worldFromModel;                              // 30
        bool m_isPoseValid;                                           // 60
    };
};

// src: PC_PDB_2019 0x141deee30 (virtual slot 0, scalar deleting destructor)
hkbPoseStoringGeneratorOutputListener::StoredPose* hkbPoseStoringGeneratorOutputListener::StoredPose::ScalarDeletingDestructor(unsigned int flags)
{
    this->StoredPose::~StoredPose();
    if (flags & 1)
        operator delete(this, sizeof(StoredPose));
    return this;
}
}   // namespace ns_hkbPoseStoringGeneratorOutputListener_StoredPose_scalar_deleting_dtor
