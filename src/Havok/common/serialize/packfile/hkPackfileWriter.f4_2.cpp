// Functions of Havok/common/serialize/packfile/hkPackfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417c7370
namespace ns_chasePointers {
class hkStructureLayout {
public:
    struct LayoutRules {
        unsigned char m_bytesInPointer;
        unsigned char m_littleEndian;
        unsigned char m_reusePaddingOptimization;
        unsigned char m_emptyBaseClassOptimization;
    };
    hkStructureLayout();
    LayoutRules m_rules;
};

class hkOffsetOnlyStreamWriter : public hkStreamWriter {
public:
    hkOffsetOnlyStreamWriter();
    virtual hkBool isOk() const;
    virtual int write(const void*, int);
    int m_offset;
    int m_eofOffset;
};
class hkObjectWriter : public hkReferencedObject {};
class hkObjectCopier {
public:
    enum ObjectCopierFlagBits { FLAG_NONE = 0, FLAG_RESPECT_SERIALIZE_IGNORED = 2 };
};

class hkRelocationInfo;
class hkPlatformObjectWriter : public hkObjectWriter {
public:
    class Cache;
    hkPlatformObjectWriter(const hkStructureLayout&, Cache*, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>);
    virtual ~hkPlatformObjectWriter();
    virtual hkResult writeObject(hkStreamWriter*, const void*, const hkClass&, hkRelocationInfo&);
    hkObjectCopier* m_copier;
    Cache* m_cache;
};

// src: PC_PDB_2019 0x1417c7370
void chasePointers(const void* pointer, const hkClass& klass, hkRelocationInfo& reloc, hkBool writeSerializeIgnore) {
    hkStructureLayout layout;
    unsigned int flags = 0;
    if (!writeSerializeIgnore)
        flags = 2;
    hkPlatformObjectWriter writer(layout, 0, flags);
    hkOffsetOnlyStreamWriter stream;
    writer.writeObject(&stream, pointer, klass, reloc);
}

}   // namespace ns_chasePointers
