// Functions of Havok/common/serialize/util/hkSerializeUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141501fb0
namespace ns_checkTagfileWorld {
class hkClass {
public:
    int getDescribedVersion() const;
};

struct hkDataClass {
    virtual ~hkDataClass();
    virtual void getWorld() const;
    virtual const char* getName() const;
    virtual int getVersion() const;
};

struct hkDataWorld {
    virtual ~hkDataWorld();
    virtual void getType() const;
    virtual void getContents() const;
    virtual void getClass() const;
    virtual void getObject() const;
    virtual void findObject() const;
    virtual void findClass() const;
    virtual void createObject() const;
    virtual void removeObject() const;
    virtual void findAllClasses(hkArrayBase<const hkDataClass*>& classesOut) const;
};

struct hkClassNameRegistry {
    virtual ~hkClassNameRegistry();
    virtual void getName() const;
    virtual void registerClass() const;
    virtual void registerList() const;
    virtual void getClasses() const;
    virtual const hkClass* getClassByName(const char* name) const;
};

struct hkVersionPatchManager {
    hkUint64 m_meta[5];
    hkMapBase<hkUint64, hkUint64> m_map;
};

struct hkTagfileError {
    int m_code;
    hkStringPtr m_message;
};

extern "C" {
    hkUint64 hkVersionPatchManager_getUid(const hkVersionPatchManager*, const char*, int);
    extern const char loadVersion0FailedBoilerPlate[];
    extern const char string_1386[];
    extern const char versioningFailedBoilerPlate[];
    extern const char string_1387[];
}

int checkVersionedClasses(
    const hkDataWorld* world,
    hkTagfileError* err,
    const hkVersionPatchManager* patchMgr,
    const hkClassNameRegistry* reg)
{
    hkArray<const hkDataClass*, hkContainerTempAllocator> classes;
    world->findAllClasses(classes);

    for (int i = 0; i < classes.getSize(); ++i) {
        const char* name = classes[i]->getName();
        int version = classes[i]->getVersion();
        const hkClass* klass = reg->getClassByName(name);
        if (!klass || klass->getDescribedVersion() != version) {
            hkUint64 key = hkVersionPatchManager_getUid(patchMgr, name, version);
            if ((int)patchMgr->m_map.getWithDefault(key, ~0ULL) == -1) {
                hkStringBuf buf;
                if (version == 0) {
                    buf.printf(string_1386, name, loadVersion0FailedBoilerPlate);
                } else {
                    buf.printf(string_1387, name, (hkInt64)version, versioningFailedBoilerPlate);
                }
                if (err->m_code == 0) {
                    err->m_code = 4;
                    err->m_message = buf.cString();
                }
                return 0;
            }
        }
    }
    return 1;
}
}   // namespace ns_checkTagfileWorld
