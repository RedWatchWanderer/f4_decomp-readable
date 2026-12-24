// Functions of Havok/common/base/system/io/iarchive/hkIArchive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141941160
namespace ns_hkIArchive_ctor_char_hkBool {
class hkStreamReader : public hkReferencedObject {
};

class hkFileSystem : public hkReferencedObject {
public:
    virtual hkRefNew<hkStreamReader> openReader(const char* name, int mode = 1);
};

extern hkFileSystem* hkSingleton_hkFileSystem_s_instance;

class hkIArchive : public hkReferencedObject {
public:
    hkIArchive(const char* filename, hkBool bs);
    virtual ~hkIArchive();

    hkRefPtr<hkStreamReader> m_streamReader;
    hkBool m_byteSwap;
};

// src: PC_PDB_2019 0x141941160
hkIArchive::hkIArchive(const char* filename, hkBool bs) : m_byteSwap(bs)
{
    m_streamReader = hkSingleton_hkFileSystem_s_instance->openReader(filename);
}
}   // namespace ns_hkIArchive_ctor_char_hkBool

// @f4 0x1419412e0
namespace ns_hkIArchive_dtor {
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void reserved1() {}
    virtual void reserved2() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void deallocate() {}

    void removeReference() {
        if (m_memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = *reinterpret_cast<uint32_t*>(&m_referenceCount);
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1) & 0xFFFFu);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_referenceCount),
                                                 static_cast<long>(newValue),
                                                 static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if (static_cast<uint16_t>(newValue) == 0) {
                deallocate();
            }
        }
    }

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStreamReader : public hkReferencedObject {
public:
    virtual ~hkStreamReader() {}
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = nullptr;
    }

    T* m_pntr;
};

class hkBool {
public:
    bool m_value;
};

class hkIArchive : public hkReferencedObject {
public:
    virtual ~hkIArchive();

    hkRefPtr<hkStreamReader> m_streamReader;
    hkBool m_byteSwap;
};

// src: PC_PDB_2019 0x1419412e0
hkIArchive::~hkIArchive() {}
}   // namespace ns_hkIArchive_dtor
