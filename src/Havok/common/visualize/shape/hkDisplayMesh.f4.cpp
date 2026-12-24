// Functions of Havok/common/visualize/shape/hkDisplayMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141aaad10
namespace ns_hkDisplayMesh_serializeMeshData {
// Havok display mesh: serializes the mesh body into a binary tagfile kept in the mesh's own byte array.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,          // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000    // src: Havok
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    ~hkArray() { clearAndDeallocate(); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void clear() { m_size = 0; }

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
class hkBool {
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;  // src: Havok
};

// src: Havok (class name)
struct hkResult {
    int m_enum;  // src: Havok
};

class hkClass;
class hkStreamWriter;

// src: Havok (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    // src: reasoned name
    virtual void __first_virtual_table_function__();
};

// src: Havok (class name)
class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xFFFF0001) {}

    // src: reasoned name
    virtual const hkClass* getClassType() const;
    // src: PC_PDB_2019 0x1414ba340
    virtual void deleteThisReferencedObject() const;

    uint32_t m_memSizeAndRefCount;  // src: Havok SDK
};

// src: PC_PDB_2019 (class name)
class hkVtableClassRegistry : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x1417fb1e0
    virtual void registerVtable(const void* vtable, const hkClass* klass);
    virtual const hkClass* unkVirtual05(const void* vtable) const;
    // src: PC_PDB_2019 0x1415060b0
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const;
};

// src: PC_PDB_2019 (class name)
class hkBuiltinTypeRegistry : public hkReferencedObject {
public:
    virtual void* unkVirtual04();
    virtual void* unkVirtual05();
    // src: PC_PDB_2019 (member name of the hkDefaultBuiltinTypeRegistry override)
    virtual hkVtableClassRegistry* getVtableClassRegistry() = 0;
};

// hkSingleton<hkBuiltinTypeRegistry> instance
extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

// src: PC_PDB_2019 (class name)
class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted();

    // src: PC_PDB_2019 0x141504b20
    void removeReference() const
    {
        if (--m_count == 0) {
            delete this;
        }
    }

    // src: PC_PDB_2019 0x141504b00
    void removeExternalReference() const
    {
        --m_externalCount;
        removeReference();
    }

    mutable uint16_t m_externalCount;  // src: reasoned name
    int16_t unk0A;
    mutable int m_count;              // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class hkDataObjectImpl : public hkDataRefCounted {
};

// src: PC_PDB_2019 (class name)
class hkDataObject {
public:
    ~hkDataObject()
    {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }

    hkDataObjectImpl* m_impl;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class hkDataWorldNative : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x1417d8860
    hkDataWorldNative(hkBool accessible = false);
    // src: PC_PDB_2019 0x1417d8a60
    virtual ~hkDataWorldNative();

    // src: PC_PDB_2019 0x1417d8c20
    virtual hkDataObject getContents() const;

    // src: PC_PDB_2019 0x1417d9070
    void setContents(void* object, const hkClass& klass);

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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
};

// src: PC_PDB_2019 (class name)
class hkOstream : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x14174cd20
    hkOstream(hkArray<char, hkContainerHeapAllocator>& buf);
    // src: PC_PDB_2019 0x14174ceb0
    virtual ~hkOstream();

    hkStreamWriter* getStreamWriter() { return m_writer; }

    hkStreamWriter* m_writer;  // src: Havok SDK
};

// src: PC_PDB_2019 (class name)
class hkTagfileWriter : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (class name)
    class AddDataObjectListener;

    // src: PC_PDB_2019 (struct name)
    struct Options {
        Options() : unk00(false), unk01(true), unk02(false) {}

        hkBool unk00;
        hkBool unk01;
        hkBool unk02;
        hkArray<uint16_t, hkContainerHeapAllocator> unk08;
    };

    virtual hkResult save(const hkDataObject& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, const Options& options = Options()) = 0;
};

// src: PC_PDB_2019 (class name)
class hkBinaryTagfileWriter : public hkTagfileWriter {
public:
    // src: PC_PDB_2019 0x1417e81b0
    virtual hkResult save(const hkDataObject& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, const Options& options = Options());
};

class hkMeshBody;

// src: PC_PDB_2019 (class name)
class hkDisplayMesh : public hkReferencedObject {
public:
    void serializeMeshData();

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
    hkMeshBody* m_mesh;                                       // src: reasoned name
    hkArray<char, hkContainerHeapAllocator> m_meshAsTagfile;  // src: reasoned name
};

// src: PC_PDB_2019 0x141aaad10
void hkDisplayMesh::serializeMeshData()
{
    m_meshAsTagfile.clear();
    hkOstream stream(m_meshAsTagfile);
    const hkClass* klass = hkSingleton_hkBuiltinTypeRegistry_s_instance->getVtableClassRegistry()->getClassFromVirtualInstance(m_mesh);
    hkDataWorldNative world;
    world.setContents(m_mesh, *klass);
    hkBinaryTagfileWriter().save(world.getContents(), stream.getStreamWriter(), 0);
}
}   // namespace ns_hkDisplayMesh_serializeMeshData

// @f4 0x141aab070
#pragma push_macro("HKBASE")
namespace ns_hkDisplayMesh_dtor {
// src: PC_PDB_2019 0x141aab070
#define HKBASE __declspec(novtable)
struct Allocator
{
    struct VTable
    {
        void* slots[4];
        void (*bufFree)(Allocator* self, void* p, int numBytes); // +0x20
    };
    VTable* vtbl;
};
extern Allocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc

template <class T> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkArray()
    {
        for (int i = m_size - 1; i >= 0; i--)
            m_data[i].~T();
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator_s_alloc.vtbl->bufFree(&hkContainerHeapAllocator_s_alloc, m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class HKBASE hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class HKBASE hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}
    virtual void V1();
    virtual void V2();
    virtual void deleteThisReferencedObject() const; // slot 3
    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long updated;
            for (;;)
            {
                long old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }
    union
    {
        mutable long m_countAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

template <class T> class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

class __declspec(novtable) hkDisplayGeometry : public hkReferencedObject
{
public:
    virtual ~hkDisplayGeometry();
    char pad10[0x60];
};

class __declspec(novtable) hkDisplayMesh : public hkDisplayGeometry
{
public:
    virtual ~hkDisplayMesh();
    hkRefPtr<hkReferencedObject> m_mesh;   // +0x70
    hkArray<unsigned char> m_meshAsTagfile; // +0x78
    char pad88[8];
};

hkDisplayMesh::~hkDisplayMesh()
{
}
}   // namespace ns_hkDisplayMesh_dtor
#pragma pop_macro("HKBASE")
