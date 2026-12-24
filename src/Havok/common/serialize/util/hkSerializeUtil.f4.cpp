// Functions of Havok/common/serialize/util/hkSerializeUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141500810
namespace ns_hkSerializeUtil_load_hkSerializeUtil {
template<class T> class hkLocalBuffer {
public:
    explicit hkLocalBuffer(int count) : m_count(count), m_data(hkAllocateStack<T>(count)) {}
    ~hkLocalBuffer() { hkDeallocateStack(m_data, m_count); }
private:
    int m_count;
    T *m_data;
};
class hkResource;
class hkClassNameRegistry;
class hkTypeInfoRegistry;
class hkStreamReader : public hkReferencedObject {
public:
    virtual hkBool isOk() const;
};
class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted();
    union {
        unsigned m_memSizeAndExternalCount;
        struct { unsigned short m_externalCount, m_memSize; };
    };
    int m_count;
    void removeExternalReference() {
        --m_externalCount;
        if (!--m_count) delete this;
    }
};
class hkDataObjectImpl : public hkDataRefCounted {};
class hkDataObject {
public:
    hkDataObjectImpl *m_impl;
    ~hkDataObject() { if (m_impl) m_impl->removeExternalReference(); }
};
class hkDataWorldDict {
public:
    virtual ~hkDataWorldDict();
    hkDataWorldDict(hkMemoryAllocator *);
    virtual hkDataObject getContents() const;
private:
    void *worldState;
    void *m_tracker;
    hkMemoryAllocator *m_allocator;
    char m_typeManager[256];
};
namespace hkDataObjectUtil {
hkResource *toResourceWithRegistry(const hkDataObject &, const hkClassNameRegistry *, unsigned);
}
namespace hkSerializeUtil {
struct ErrorDetails {
    int id;
    hkStringPtr defaultMessage;
    void setErrorIfUnset(int code, const char *message) {
        if (!id) {
            id = code;
            defaultMessage = message;
        }
    }
};
struct LoadOptions {
    int flags;
    bool hasFlag(unsigned bit) const { return (static_cast<unsigned>(flags) >> bit) & 1; }
    const hkClassNameRegistry *m_classNameReg;
    const hkTypeInfoRegistry *m_typeInfoReg;
};
struct FormatDetails {
    int m_formatType, m_formatVersion;
    hkStringPtr m_version;
    unsigned m_layoutRules;
    unsigned short m_maxPredicateId;
    hkArray<unsigned short> m_truePredicates;
};
extern const hkClassNameRegistry *hkSerializeUtil_LoadOptions_getClassNameRegistry(const LoadOptions *);
extern const hkTypeInfoRegistry *hkSerializeUtil_LoadOptions_getTypeInfoRegistry(const LoadOptions *);
void detectFormat(hkStreamReader *, FormatDetails &, ErrorDetails *);
extern hkResource *loadPackfile_hkSerializeUtil(hkStreamReader *, const FormatDetails &, ErrorDetails *, const hkTypeInfoRegistry *, LoadOptions);
extern hkResult loadXmlTagfileIntoWorld(hkStreamReader *, hkDataWorldDict &, ErrorDetails *, const hkClassNameRegistry *);
extern hkResult loadBinaryTagfileIntoWorld(hkStreamReader *, hkDataWorldDict &, ErrorDetails *, const hkClassNameRegistry *);

// src: PC_PDB_2019 0x141500810
hkResource *load(hkStreamReader *streamIn, ErrorDetails *errorOut, LoadOptions options) {
    if (!streamIn) {
        if (errorOut) errorOut->setErrorIfUnset(1, "Stream pointer is null");
        return 0;
    }
    if (!streamIn->isOk()) {
        if (errorOut) errorOut->setErrorIfUnset(1, "Stream is not ok");
        return 0;
    }
    const hkClassNameRegistry *classes = hkSerializeUtil_LoadOptions_getClassNameRegistry(&options);
    const hkTypeInfoRegistry *types = hkSerializeUtil_LoadOptions_getTypeInfoRegistry(&options);
    FormatDetails details;
    detectFormat(streamIn, details, errorOut);
    switch (details.m_formatType) {
    case 2:
    case 3:
        return loadPackfile_hkSerializeUtil(streamIn, details, errorOut, types, options);
    case 4: {
        hkLocalBuffer<char> buffer(16384);
        hkMemoryAllocator &heap = hkMemoryRouter::getInstance().heap();
        hkResource *resource = 0;
        hkDataWorldDict world(&heap);
        if (loadBinaryTagfileIntoWorld(streamIn, world, errorOut, classes) == HK_SUCCESS || options.hasFlag(1))
            resource = hkDataObjectUtil::toResourceWithRegistry(world.getContents(), classes, 1);
        return resource;
    }
    case 5: {
        hkLocalBuffer<char> buffer(16384);
        hkMemoryAllocator &heap = hkMemoryRouter::getInstance().heap();
        hkResource *resource = 0;
        hkDataWorldDict world(&heap);
        if (loadXmlTagfileIntoWorld(streamIn, world, errorOut, classes) == HK_SUCCESS || options.hasFlag(1))
            resource = hkDataObjectUtil::toResourceWithRegistry(world.getContents(), classes, 1);
        return resource;
    }
    default:
        if (errorOut) errorOut->setErrorIfUnset(2, "Unable to detect format from stream");
        return 0;
    }
}
}
}   // namespace ns_hkSerializeUtil_load_hkSerializeUtil

// @f4 0x1415021b0
namespace ns_loadBinaryTagfileIntoWorld {
class hkStreamReader;
class hkDataWorld;
class hkClassNameRegistry : public hkReferencedObject {};

struct hkDataObjectImpl {
    virtual ~hkDataObjectImpl() {}
    hkUint16 m_externalCount;
    hkUint16 m_pad;
    hkInt32 m_count;

    __forceinline void removeExternalReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    __forceinline ~hkDataObject() {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }
};

class hkBinaryTagfileReader : public hkReferencedObject {
public:
    hkBinaryTagfileReader();
    virtual ~hkBinaryTagfileReader() {}
    virtual hkDataObject load(hkStreamReader* stream, hkDataWorld& world);
};

class hkVersionPatchManager {
public:
    class ClassWrapper : public hkBaseObject {
    public:
        hkUint8 m_pad[8];
    };
    hkResult applyPatches(hkDataWorld& world, ClassWrapper* wrapper) const;
};

class hkDefaultClassWrapper : public hkVersionPatchManager::ClassWrapper {
public:
    hkRefPtr<const hkClassNameRegistry> m_reg;
    hkDefaultClassWrapper(const hkClassNameRegistry* reg);
};

struct hkSerializeErrorDetails {
    int m_id;
    int m_pad;
    hkStringPtr m_defaultMessage;
};

extern const char versioningFailedBoilerPlate[];
extern const hkVersionPatchManager* hkSingleton_hkVersionPatchManager_s_instance;
extern int checkTagfileWorld(hkDataWorld* world, hkSerializeErrorDetails* err, const hkVersionPatchManager* vpm, const hkClassNameRegistry* reg);

hkResult loadBinaryTagfile(hkStreamReader* sr, hkDataWorld& world, hkSerializeErrorDetails* err, const hkClassNameRegistry* reg) {
    hkBinaryTagfileReader reader;
    hkDataObject obj = reader.load(sr, world);
    if (!obj.m_impl) {
        if (err && err->m_id == 0) {
            err->m_id = 4;
            err->m_defaultMessage = versioningFailedBoilerPlate;
        }
        return HK_FAILURE;
    }

    if (err && !checkTagfileWorld(&world, err, hkSingleton_hkVersionPatchManager_s_instance, reg)) {
        return HK_FAILURE;
    }

    hkDefaultClassWrapper wrapper(reg);
    hkResult res = hkSingleton_hkVersionPatchManager_s_instance->applyPatches(world, &wrapper);
    if (res != HK_SUCCESS) {
        if (err && err->m_id == 0) {
            err->m_id = 4;
            err->m_defaultMessage = versioningFailedBoilerPlate;
        }
        return HK_FAILURE;
    }

    return HK_SUCCESS;
}
}   // namespace ns_loadBinaryTagfileIntoWorld

// @f4 0x141502390
namespace ns_loadXmlTagfileIntoWorld {
class hkStreamReader;
class hkDataWorld;
class hkClassNameRegistry : public hkReferencedObject {};

struct hkDataObjectImpl {
    virtual ~hkDataObjectImpl() {}
    hkUint16 m_externalCount;
    hkUint16 m_pad;
    hkInt32 m_count;

    __forceinline void removeExternalReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    __forceinline ~hkDataObject() {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }
};

class hkXmlTagfileReader : public hkReferencedObject {
public:
    hkXmlTagfileReader() : hkReferencedObject() {}
    virtual ~hkXmlTagfileReader() {}
    virtual hkDataObject load(hkStreamReader* stream, hkDataWorld& world);
};

class hkVersionPatchManager {
public:
    class ClassWrapper : public hkBaseObject {
    public:
        hkUint8 m_pad[8];
    };
    hkResult applyPatches(hkDataWorld& world, ClassWrapper* wrapper) const;
};

class hkDefaultClassWrapper : public hkVersionPatchManager::ClassWrapper {
public:
    hkRefPtr<const hkClassNameRegistry> m_reg;
    hkDefaultClassWrapper(const hkClassNameRegistry* reg);
};

struct hkSerializeErrorDetails {
    int m_id;
    int m_pad;
    hkStringPtr m_defaultMessage;
};

extern const char versioningFailedBoilerPlate[];
extern const hkVersionPatchManager* hkSingleton_hkVersionPatchManager_s_instance;
extern int checkTagfileWorld(hkDataWorld* world, hkSerializeErrorDetails* err, const hkVersionPatchManager* vpm, const hkClassNameRegistry* reg);

hkResult loadXmlTagfile(hkStreamReader* sr, hkDataWorld& world, hkSerializeErrorDetails* err, const hkClassNameRegistry* reg) {
    hkXmlTagfileReader reader;
    hkDataObject obj = reader.load(sr, world);
    if (!obj.m_impl) {
        if (err && err->m_id == 0) {
            err->m_id = 4;
            err->m_defaultMessage = versioningFailedBoilerPlate;
        }
        return HK_FAILURE;
    }

    if (err && !checkTagfileWorld(&world, err, hkSingleton_hkVersionPatchManager_s_instance, reg)) {
        return HK_FAILURE;
    }

    hkDefaultClassWrapper wrapper(reg);
    if (hkSingleton_hkVersionPatchManager_s_instance->applyPatches(world, &wrapper) != HK_SUCCESS) {
        if (err && err->m_id == 0) {
            err->m_id = 4;
            err->m_defaultMessage = versioningFailedBoilerPlate;
        }
        return HK_FAILURE;
    }

    return HK_SUCCESS;
}
}   // namespace ns_loadXmlTagfileIntoWorld

// @f4 0x141502580
namespace ns_loadPackfile {
class hkResource;
class hkClassNameRegistry;
class hkTypeInfoRegistry;
class hkStreamReader : public hkReferencedObject {
public:
    virtual hkBool isOk() const;
    virtual int read(void*, int);
};
class hkIstream : public hkReferencedObject {
public:
    hkIstream(const void*, int);
    virtual ~hkIstream();
    hkRefPtr<hkStreamReader> m_streamReader;
};
class hkPackfileSectionHeader {
public:
    char m_sectionTag[19], m_nullByte;
    int m_absoluteDataStart, m_localFixupsOffset, m_globalFixupsOffset;
    int m_virtualFixupsOffset, m_exportsOffset, m_importsOffset, m_endOffset;
    int m_pad[4];
};
class hkPackfileHeader {
public:
    int m_magic[2], m_userTag, m_fileVersion;
    unsigned char m_layoutRules[4];
    int m_numSections;
    int m_contentsSectionIndex, m_contentsSectionOffset;
    int m_contentsClassNameSectionIndex, m_contentsClassNameSectionOffset;
    char m_contentsVersion[16];
    int m_flags;
    unsigned short m_maxpredicate, m_predicateArraySizePlusPadding;
    hkPackfileSectionHeader* getSectionHeader(void*, int) const;
};
namespace hkSerializeUtil {
struct FormatDetails {
    int m_formatType, m_formatVersion;
    hkStringPtr m_version;
    unsigned char m_layoutRules[4];
};
struct ErrorDetails {
    int id;
    hkStringPtr defaultMessage;
    void setErrorIfUnset(int code, const char* message) {
        if (!id) { id = code; defaultMessage = message; }
    }
};
struct LoadOptions {
    unsigned flags;
    const hkClassNameRegistry* m_classNameReg;
    const hkTypeInfoRegistry* m_typeInfoReg;
};
}
using namespace hkSerializeUtil;
class hkSerializeDeprecated : public hkReferencedObject {
public:
    virtual bool isEnabled() const;
    virtual hkResult saveXmlPackfile();
    virtual int isLoadable(const FormatDetails&);
    virtual hkResource* loadOldPackfile(hkStreamReader&, const FormatDetails&, ErrorDetails*);
};
extern hkSerializeDeprecated* hkSingleton_hkSerializeDeprecated_s_instance;
extern const unsigned char hkStructureLayout_HostLayoutRules[4];
extern const int hkBinaryPackfileWriter_CURRENT_FILE_VERSION;
extern int hkString_memCmp(const void*, const void*, int);
extern const char* hkVersionUtil_getCurrentVersion();
extern const hkTypeInfoRegistry* hkSerializeUtil_LoadOptions_getClassNameRegistry(LoadOptions*);
extern hkBool classSignaturesUpToDate(const void*, const hkTypeInfoRegistry*);
extern hkResource* hkNativePackfileUtils_load_void_int_hkTypeInfoRegistry(const void*, int, const hkTypeInfoRegistry*);

// src: PC_PDB_2019 0x141502580
hkResource* loadPackfile(hkStreamReader* streamIn, const FormatDetails& details,
                         ErrorDetails* errorOut, const hkTypeInfoRegistry* typeReg,
                         LoadOptions options) {
    hkArray<char, hkContainerTempAllocator> buffer;
    if (details.m_formatType == 2) {
        if (!hkString_memCmp(details.m_layoutRules, hkStructureLayout_HostLayoutRules, 4)) {
            if (details.m_version == hkVersionUtil_getCurrentVersion() && details.m_formatVersion == hkBinaryPackfileWriter_CURRENT_FILE_VERSION) {
                buffer.expandBy(sizeof(hkPackfileHeader));
                streamIn->read(buffer.begin(), sizeof(hkPackfileHeader));
                hkPackfileHeader* header = reinterpret_cast<hkPackfileHeader*>(buffer.begin());
                int numSections = header->m_numSections;
                int sectionSize = numSections * sizeof(hkPackfileSectionHeader);
                int sectionStart = static_cast<int>(reinterpret_cast<char*>(header->getSectionHeader(header, 0)) - buffer.begin());
                if (header->m_fileVersion >= 10) {
                    unsigned short predicateSize = header->m_predicateArraySizePlusPadding;
                    streamIn->read(buffer.expandBy(predicateSize), predicateSize);
                }
                int dataSize = 0;
                buffer.expandBy(sectionSize);
                hkPackfileSectionHeader* sections = reinterpret_cast<hkPackfileSectionHeader*>(buffer.begin() + sectionStart);
                streamIn->read(sections, sectionSize);
                for (int i = 0; i < numSections; ++i) dataSize += sections[i].m_endOffset;
                int dataStart = sectionStart + sectionSize;
                buffer.reserveExactly(buffer.getSize() + dataSize);
                buffer.expandBy(dataSize);
                streamIn->read(buffer.begin() + dataStart, dataSize);
                if (classSignaturesUpToDate(buffer.begin(), hkSerializeUtil_LoadOptions_getClassNameRegistry(&options)))
                    return hkNativePackfileUtils_load_void_int_hkTypeInfoRegistry(buffer.begin(), buffer.getSize(), typeReg);
                if (options.flags & 1) {
                    if (errorOut) errorOut->setErrorIfUnset(4, "Class signatures not up to date.");
                    return 0;
                }
            }
        } else {
            if (errorOut) errorOut->setErrorIfUnset(3, "Wrong platform for packfile");
            return 0;
        }
        if (buffer.getSize()) {
            hkIstream bufferStream(buffer.begin(), buffer.getSize());
            return hkSingleton_hkSerializeDeprecated_s_instance->loadOldPackfile(*bufferStream.m_streamReader, details, errorOut);
        }
    }
    return hkSingleton_hkSerializeDeprecated_s_instance->loadOldPackfile(*streamIn, details, errorOut);
}
}   // namespace ns_loadPackfile

// @f4 0x141502a60
namespace ns_loadNewPackfileOnHeap {
class Dummy;
struct hkStringMapOperations {};
template <class Ops, class Allocator> class hkCachedHashMap {
public:
  hkCachedHashMap(Ops);
  ~hkCachedHashMap();
  bool valid(Dummy *it) const {
    hkBool result = isValid(it);
    return result;
  }
  Dummy *getIterator() const;
  Dummy *getNext(Dummy *) const;
  hkBool isValid(Dummy *) const;
  hkUlong getValue(Dummy *) const;
  hkUlong getKey(Dummy *) const;
  void insert(hkUlong, hkUlong);
  hkUlong m_mapState[3];
};
class hkTypeInfoRegistry : public hkReferencedObject {
public:
  typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>
      TypeMap;
  TypeMap m_map;
  int m_finishFlag, m_informMemoryTracker;
  hkTypeInfoRegistry(int finishFlag, int informMemoryTracker)
      : m_map(hkStringMapOperations()), m_finishFlag(finishFlag),
        m_informMemoryTracker(informMemoryTracker) {}
  void merge(const hkTypeInfoRegistry &other) {
    for (Dummy *it = other.m_map.getIterator(); other.m_map.valid(it);
         it = other.m_map.getNext(it))
      m_map.insert(other.m_map.getKey(it), other.m_map.getValue(it));
  }
};
class hkClassNameRegistry : public hkReferencedObject {
public:
  virtual const char *getName() const;
  virtual const hkClass *getClassByName(const char *) const;
};
class hkResource : public hkReferencedObject {
public:
  virtual const char *getName() const;
  virtual void callDestructors();
  struct Import;
  struct Export;
  virtual void getImportsExports(hkArray<Import> &, hkArray<Export> &) const;
  virtual void *getContentsPointer(const char *,
                                   const hkTypeInfoRegistry *) const;
  virtual const char *getContentsTypeName() const;
};
class hkObjectResource : public hkResource {};
class hkDataObjectImpl {
public:
  virtual ~hkDataObjectImpl();
  unsigned short m_externalCount, m_memSize;
  int m_count;
  void removeExternalReference() {
    --m_externalCount;
    if (!--m_count)
      delete this;
  }
};
class hkDataObject {
public:
  hkDataObjectImpl *m_impl;
  hkDataObject(hkDataObjectImpl *impl) : m_impl(impl) {
    if (impl) {
      ++impl->m_externalCount;
      ++impl->m_count;
    }
  }
  ~hkDataObject() {
    if (m_impl) {
      m_impl->removeExternalReference();
    }
  }
};
class hkDataWorldNative {
public:
  hkDataWorldNative(hkBool);
  virtual ~hkDataWorldNative();
  void setClassRegistry(const hkClassNameRegistry *);
  hkDataObjectImpl *wrapObject(void *, const hkClass &) const;
  char m_worldState[360 - sizeof(void *)];
};
namespace hkDataObjectUtil {
hkObjectResource *toObjectWithRegistry(const hkDataObject &,
                                       const hkClassNameRegistry *,
                                       const hkTypeInfoRegistry *, unsigned);
}
class hkStreamReader;
namespace hkSerializeUtil {
struct FormatDetails;
struct ErrorDetails;
struct LoadOptions {
  unsigned flags;
  const hkClassNameRegistry *m_classNameReg;
  const hkTypeInfoRegistry *m_typeInfoReg;
};
} // namespace hkSerializeUtil
extern hkResource *loadPackfile_hkSerializeUtil(hkStreamReader *,
                                 const hkSerializeUtil::FormatDetails &,
                                 hkSerializeUtil::ErrorDetails *,
                                 const hkTypeInfoRegistry *,
                                 hkSerializeUtil::LoadOptions);
// src: PC_PDB_2019 0x141502a60
hkObjectResource *loadNewPackfileOnHeap(
    hkStreamReader *streamIn, const hkSerializeUtil::FormatDetails &details,
    hkSerializeUtil::ErrorDetails *errorOut,
    const hkClassNameRegistry *classReg, const hkTypeInfoRegistry *typeReg,
    hkSerializeUtil::LoadOptions options) {
  hkTypeInfoRegistry noFinish(0, 1);
  noFinish.merge(*typeReg);
  hkRefPtr<hkResource> resource;
  resource.setAndDontIncrementRefCount(
      loadPackfile_hkSerializeUtil(streamIn, details, errorOut, &noFinish, options));
  if (resource) {
    hkDataWorldNative world(false);
    world.setClassRegistry(classReg);
    const hkClass *type =
        classReg->getClassByName(resource->getContentsTypeName());
    if (type) {
      hkDataObject contents(
          world.wrapObject(resource->getContentsPointer(0, typeReg), *type));
      return hkDataObjectUtil::toObjectWithRegistry(contents, classReg, typeReg,
                                                    1);
    }
  }
  return 0;
}
}   // namespace ns_loadNewPackfileOnHeap
