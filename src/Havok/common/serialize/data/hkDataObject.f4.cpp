// Functions of Havok/common/serialize/data/hkDataObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419387c0
namespace ns_hkDataWorld_addClassMemberTypeExpression {
// Havok data world: adds a class member whose type is given as a type expression.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerTempAllocator {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

// src: Havok (class name)
template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,          // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000    // src: Havok
    };

    ~hkArray() { clearAndDeallocate(); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void releaseMemory()
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
    }

    void clearAndDeallocate()
    {
        m_size = 0;
        releaseMemory();
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <class T, unsigned N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    hkInplaceArray()
    {
        this->m_data = m_storage;
        this->m_size = 0;
        this->m_capacityAndFlags = N | hkArray<T, Allocator>::DONT_DEALLOCATE_FLAG;
    }

    T m_storage[N];
};

// src: Havok (class name)
class hkStringBuf {
public:
    hkStringBuf()
    {
        m_string.m_size = 1;
        m_string.m_data[0] = 0;
    }

    const char* cString() const { return m_string.m_data; }

    // src: PC_PDB_2019 0x14175c850
    void append(const char* s, int len = -1);

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;  // src: Havok
};

// src: Havok (class name)
class hkTypeManager {
public:
    // src: Havok (class name)
    struct Type;

    // src: PC_PDB_2019 0x141936b50
    Type* parseTypeExpression(const char* expr);
};

// src: Havok (class name)
class hkDataClass;

extern const char string_1407[];  // "{"
extern const char string_722[];  // "}"

// src: Havok (class name)
class hkDataWorld {
public:
    virtual ~hkDataWorld();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual hkTypeManager& getTypeManager();  // src: Havok
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    // src: PC_PDB_2019 0x141938720
    virtual void addClassMember(hkDataClass& klass, const char* name, hkTypeManager::Type* type, const void* valuePtr);

    // src: PC_PDB_2019 0x1419387c0
    void addClassMemberTypeExpression(hkDataClass& klass, const char* name, const char* expr, const char* className, const void* valuePtr);
};

// src: PC_PDB_2019 0x1419387c0
void hkDataWorld::addClassMemberTypeExpression(hkDataClass& klass, const char* name, const char* expr, const char* className, const void* valuePtr)
{
    hkTypeManager& typeManager = getTypeManager();
    hkTypeManager::Type* type;
    if (className) {
        hkStringBuf buf;
        buf.append(expr);
        buf.append(string_1407);
        buf.append(className);
        buf.append(string_722);
        type = typeManager.parseTypeExpression(buf.cString());
    } else {
        type = typeManager.parseTypeExpression(expr);
    }
    if (type) {
        addClassMember(klass, name, type, valuePtr);
    }
}
}   // namespace ns_hkDataWorld_addClassMemberTypeExpression
