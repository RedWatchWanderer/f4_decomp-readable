// Functions of Havok/common/base/system/io/iarchive/hkIArchive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141941160
namespace ns_hkIArchive_ctor_char {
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
}   // namespace ns_hkIArchive_ctor_char

// @f4 0x1419412e0
namespace ns_hkIArchive_dtor {


class hkStreamReader : public hkReferencedObject {
public:
    virtual ~hkStreamReader() {}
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
