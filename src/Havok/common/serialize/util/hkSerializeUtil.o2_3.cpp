// Functions of Havok/common/serialize/util/hkSerializeUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1415007d0
namespace ns_hkSerializeUtil_LoadOptions_getClassNameRegistry {
// src: reasoned; the global at 0x145b02b90 is an object whose vtable slots 4 and 5 hand out defaults
class DefaultProvider {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04();
    virtual void* Slot05();
};

extern DefaultProvider* hkSingleton_hkBuiltinTypeRegistry_s_instance;

// src: reasoned layout: an optional pointer at +8
struct Holder {
    void* unk00;  // 00
    void* value;  // 08
};

// src: reasoned; the +8 pointer, or the global provider's slot 5 default when it is null. Name unknown.
void* hkSerializeUtil_LoadOptions_getClassNameRegistry(const Holder* holder)
{
    void* value = holder->value;
    if (!value) {
        return hkSingleton_hkBuiltinTypeRegistry_s_instance->Slot05();
    }
    return value;
}
}   // namespace ns_hkSerializeUtil_LoadOptions_getClassNameRegistry

// @f4 0x1415007f0
namespace ns_hkSerializeUtil_LoadOptions_getTypeInfoRegistry {
// src: reasoned; the global at 0x145b02b90 is an object whose vtable slots 4 and 5 hand out defaults
class DefaultProvider {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04();
    virtual void* Slot05();
};

extern DefaultProvider* hkSingleton_hkBuiltinTypeRegistry_s_instance;

// src: reasoned layout: an optional pointer at +0x10
struct Holder {
    void* unk00;  // 00
    void* unk08;  // 08
    void* value;  // 10
};

// src: reasoned; the +0x10 pointer, or the global provider's slot 4 default when it is null. Name unknown.
void* hkSerializeUtil_LoadOptions_getTypeInfoRegistry(const Holder* holder)
{
    void* value = holder->value;
    if (!value) {
        return hkSingleton_hkBuiltinTypeRegistry_s_instance->Slot04();
    }
    return value;
}
}   // namespace ns_hkSerializeUtil_LoadOptions_getTypeInfoRegistry

// @f4 0x141500bd0
namespace ns_hkSerializeUtil_load_hkSerializeUtil_2 {
struct QueryParams {
    float values[6];
};

struct NavTarget;
struct NavGuard {
    uint8_t unk00[0x10];
    NavTarget* target;
    uint64_t unk18;
};

struct NavOwner;
NavGuard* hkIstream_ctor_char(NavGuard* guard, NavOwner* owner);
void hkIstream_dtor(NavGuard* guard);
void* hkSerializeUtil_load_hkSerializeUtil(NavTarget* target, void* request, QueryParams params);

struct NavOwner {
    void* hkSerializeUtil_load_hkSerializeUtil_2(void* request, const QueryParams& params);
};

// Runs the query on the guarded navmesh target.
void* NavOwner::hkSerializeUtil_load_hkSerializeUtil_2(void* request, const QueryParams& params) {
    NavGuard guard;
    void* result = hkSerializeUtil_load_hkSerializeUtil(hkIstream_ctor_char(&guard, this)->target, request, params);
    hkIstream_dtor(&guard);
    return result;
}
}   // namespace ns_hkSerializeUtil_load_hkSerializeUtil_2

// @f4 0x141500c30
namespace ns_hkSerializeUtil_load_hkSerializeUtil_3 {
// hkSerializeUtil_load_hkSerializeUtil_3
//
// Reads a staged block if it was cooked by this build, and reads the source
// through a stream if it was not.  A block counts as cooked when it carries this
// build's two tags, its tag matches the tag data and its version string is the
// Havok version this executable was built with; the staged read is then taken
// directly out of the block.  Anything else - including a staged read that finds
// nothing - opens the source as a stream and reads it from there.

// The block this reads: cooked data, tagged so a mismatched build is not read.
struct StagedBlock
{
    uint32_t magic00;     // 0x00  this build's block tag
    uint32_t magic04;     // 0x04  this build's block version tag
    uint8_t gap08[8];     // 0x08
    uint32_t tag10;       // 0x10  compared against the tag data
    uint8_t gap14[0x14];  // 0x14
    char version28[0x10]; // 0x28  compared against the Havok version
};

// The header prepared for a block read.
struct StagedHeader
{
    uint32_t magic00;     // 0x00
    uint32_t magic04;     // 0x04
    uint8_t gap08[0x20];  // 0x08
    uint8_t flag28;       // 0x28
    uint8_t gap2C[0xC];   // 0x2C
    uint32_t field38;     // 0x38
    uint8_t gap3C[4];     // 0x3C
};

// Where the source is read from, as it arrives: its head is read as one
// sixteen-byte vector, and one callee reads the second word of that vector as the
// source's own device, when the source brings one.
struct StreamSource
{
    float values00[4]; // 0x00
    double value10;    // 0x10
};

// The reader's copy of the source: the same contents, on a sixteen-byte boundary.
struct __declspec(align(16)) OpenedSource
{
    __m128 unit00;   // 0x00
    double value10;  // 0x10
};

// The stream itself: it answers through its own table and reads through a device.
// It sits on a sixteen-byte boundary in the frame.
struct __declspec(align(16)) Stream
{
    void* table00;    // 0x00
    uint32_t state08; // 0x08
    void* device10;   // 0x10  what the read goes through
    uint32_t gap18;   // 0x18
};

const uint32_t kBlockMagic = 0x57e0e057;   // a block cooked by this build
const uint32_t kBlockTag = 0x10c0c010;     // the matching version tag

// The four tag bytes a cooked block's tag is compared against.
extern const char hkStructureLayout_HostLayoutRules;

// Fills and compares memory.  Both are reached through their own wrappers, so the
// sizes are 32-bit.
void hkString_memSet(void* destination, int fill, uint32_t size);
int hkString_memCmp(const void* left, const void* right, uint32_t size);

// Zero if the two strings hold the same characters.
int hkString_strCmp(const char* left, const char* right);

// The Havok version this executable was built with.
const char* hkVersionUtil_getCurrentVersion();

// The source's own stream device, or the one the running context supplies.
void* hkSerializeUtil_LoadOptions_getClassNameRegistry(StreamSource* source);

// Takes the staged entry for a block out of the block itself.
void* classSignaturesUpToDate(void* entry, StagedBlock* block, void* device);

// Reads an index of a cooked block out of it.
void* hkNativePackfileUtils_load_void_int_hkTypeInfoRegistry(StagedBlock* block, int index, int flag);

// Opens a stream over a block, and closes it again.  Opening hands back the
// stream the read goes through; the source is not passed to it, only read from.
Stream* hkIstream_ctor_void_int(Stream* stream, StagedBlock* block, int index);
void hkIstream_dtor(Stream* stream);

// Reads a stream, working out from it which format it holds.
void* hkSerializeUtil_load_hkSerializeUtil(void* device, void* format, const OpenedSource* source);

void* hkSerializeUtil_load_hkSerializeUtil_3(StagedBlock* block, int index, void* format, StreamSource* source)
{
    StagedHeader header;

    hkString_memSet(&header, -1, sizeof(header));
    header.magic00 = kBlockMagic;
    header.magic04 = kBlockTag;
    header.flag28 = 0;
    header.field38 = 0;

    if (block->magic00 == kBlockMagic && block->magic04 == kBlockTag &&
        hkString_memCmp(&block->tag10, &hkStructureLayout_HostLayoutRules, sizeof(block->tag10)) == 0 &&
        hkString_strCmp(block->version28, hkVersionUtil_getCurrentVersion()) == 0) {
        void* staged;
        void* entry = classSignaturesUpToDate(&staged, block, hkSerializeUtil_LoadOptions_getClassNameRegistry(source));
        if (*(const uint8_t*)entry != 0) {
            return hkNativePackfileUtils_load_void_int_hkTypeInfoRegistry(block, index, 0);
        }
    }

    OpenedSource opened;
    opened.unit00 = _mm_loadu_ps(source->values00);
    opened.value10 = source->value10;

    Stream stream;

    Stream* reading = hkIstream_ctor_void_int(&stream, block, index);
    void* read = hkSerializeUtil_load_hkSerializeUtil(reading->device10, format, &opened);
    hkIstream_dtor(&stream);

    return read;
}
}   // namespace ns_hkSerializeUtil_load_hkSerializeUtil_3

// @f4 0x141500d60
namespace ns_hkSerializeUtil_loadOnHeap_hkSerializeUtil {
class hkStreamReader {
public:
    virtual ~hkStreamReader();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual hkBool isOk() const;
};

class hkClassNameRegistry;
class hkTypeInfoRegistry;
class hkObjectResource;

struct hkDataObjectImpl {
    virtual ~hkDataObjectImpl();
    hkUint16 m_externalCount;
    hkUint16 m_pad;
    hkUint32 m_count;
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    ~hkDataObject() {
        hkDataObjectImpl* p = m_impl;
        if (p) {
            p->m_externalCount--;
            if (--p->m_count == 0) {
                delete p;
            }
        }
    }
};

struct hkDataWorldDict {
    hkUint8 m_pad[0x118];
    hkDataWorldDict();
    virtual ~hkDataWorldDict();
    virtual void v1();
    virtual void v2();
    virtual hkDataObject getContents() const;
};

namespace hkDataObjectUtil {
    hkObjectResource* toObjectWithRegistry(const hkDataObject& obj, const hkClassNameRegistry* classReg, const hkTypeInfoRegistry* typeReg, unsigned int flags);
}

namespace hkString {
    int strCmp(const char* a, const char* b);
}

struct hkLayoutRules {
    hkUint8 m_bytesInPointer;
    hkUint8 m_littleEndian;
    hkUint8 m_reusePaddingOptimization;
    hkUint8 m_emptyBaseClassOptimization;
};

namespace hkSerializeUtil {
    struct ErrorDetails {
        int id;
        int m_pad;
        hkStringPtr defaultMessage;
        inline void raise(int errId, const char* msg) {
            if (id == 0) {
                id = errId;
                defaultMessage = msg;
            }
        }
    };
    struct FormatDetails {
        int m_formatType;
        int m_formatVersion;
        hkStringPtr m_version;
        hkLayoutRules m_layoutRules;
        hkUint32 m_pad14;
        hkArray<hkUint16> m_extra;
    };
    void detectFormat(hkStreamReader* sr, FormatDetails& detailsOut, ErrorDetails* errorOut);
}

struct LoadOptions24 {
    hkUint8 m_flags;
    hkUint8 m_pad[0x17];
};

struct VersionHandler {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual hkObjectResource* load(hkStreamReader* sr, const hkSerializeUtil::FormatDetails* details, hkSerializeUtil::ErrorDetails* errorOut);
};

#pragma warning(disable: 4190)
extern "C" const hkClassNameRegistry* hkSerializeUtil_LoadOptions_getClassNameRegistry(const LoadOptions24* opts);
extern "C" const hkTypeInfoRegistry* hkSerializeUtil_LoadOptions_getTypeInfoRegistry(const LoadOptions24* opts);
extern "C" hkResult loadBinaryTagfileIntoWorld(hkStreamReader* sr, hkDataWorldDict* world, hkSerializeUtil::ErrorDetails* err, const hkClassNameRegistry* reg);
extern "C" hkResult loadXmlTagfileIntoWorld(hkStreamReader* sr, hkDataWorldDict* world, hkSerializeUtil::ErrorDetails* err, const hkClassNameRegistry* reg);
extern "C" hkObjectResource* loadNewPackfileOnHeap_hkSerializeUtil(hkStreamReader* sr, const hkSerializeUtil::FormatDetails* details, hkSerializeUtil::ErrorDetails* err, const hkClassNameRegistry* classReg, const hkTypeInfoRegistry* typeReg, LoadOptions24 opts);

extern "C" hkLayoutRules hkStructureLayout_HostLayoutRules;
extern "C" int hkBinaryPackfileWriter_CURRENT_FILE_VERSION;
extern "C" VersionHandler* hkSingleton_hkSerializeDeprecated_s_instance;

extern "C" hkObjectResource* hkSerializeUtil_loadOnHeap_hkSerializeUtil(hkStreamReader* sr, hkSerializeUtil::ErrorDetails* errorOut, const LoadOptions24* options) {
    if (!sr) {
        if (errorOut) {
            errorOut->raise(1, "Stream pointer is null");
        }
        return 0;
    }
    if (!sr->isOk()) {
        if (errorOut) {
            errorOut->raise(1, "Stream is not ok");
        }
        return 0;
    }

    const hkClassNameRegistry* classReg = hkSerializeUtil_LoadOptions_getClassNameRegistry(options);
    const hkTypeInfoRegistry* typeReg = hkSerializeUtil_LoadOptions_getTypeInfoRegistry(options);

    hkSerializeUtil::FormatDetails details;
    hkSerializeUtil::detectFormat(sr, details, errorOut);

    switch (details.m_formatType) {
    case 2:
        if (details.m_layoutRules.m_bytesInPointer == hkStructureLayout_HostLayoutRules.m_bytesInPointer &&
            details.m_layoutRules.m_littleEndian == hkStructureLayout_HostLayoutRules.m_littleEndian &&
            details.m_layoutRules.m_reusePaddingOptimization == hkStructureLayout_HostLayoutRules.m_reusePaddingOptimization &&
            details.m_layoutRules.m_emptyBaseClassOptimization == hkStructureLayout_HostLayoutRules.m_emptyBaseClassOptimization &&
            details.m_version.cString() != 0 &&
            hkString::strCmp(details.m_version.cString(), "hk_2014.1.0-r1") == 0 &&
            details.m_formatVersion == hkBinaryPackfileWriter_CURRENT_FILE_VERSION) {
            return loadNewPackfileOnHeap_hkSerializeUtil(sr, &details, errorOut, classReg, typeReg, *options);
        } else if (options->m_flags & 1) {
            if (errorOut) {
                errorOut->raise(4, "Packfile required versioning but versioning not supported in this context.");
            }
            return 0;
        } else {
            return hkSingleton_hkSerializeDeprecated_s_instance->load(sr, &details, errorOut);
        }
    case 3:
        return hkSingleton_hkSerializeDeprecated_s_instance->load(sr, &details, errorOut);
    case 4: {
        hkDataWorldDict world;
        if (loadBinaryTagfileIntoWorld(sr, &world, errorOut, classReg) == HK_SUCCESS) {
            return hkDataObjectUtil::toObjectWithRegistry(world.getContents(), classReg, typeReg, 1);
        }
        return 0;
    }
    case 5: {
        hkDataWorldDict world;
        if (loadXmlTagfileIntoWorld(sr, &world, errorOut, classReg) == HK_SUCCESS) {
            return hkDataObjectUtil::toObjectWithRegistry(world.getContents(), classReg, typeReg, 1);
        }
        return 0;
    }
    default:
        if (errorOut) {
            errorOut->raise(2, "Unable to detect format from stream");
        }
        return 0;
    }
}
}   // namespace ns_hkSerializeUtil_loadOnHeap_hkSerializeUtil
