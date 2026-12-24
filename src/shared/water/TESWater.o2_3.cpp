// Functions of shared/water/TESWater in the original source (src: PDB 1.10.155).
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x1407dc5d0
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_TESWaterNormals_dtor {
#define NIREFOBJECT_SPECIAL_MEMBERS

class NiTexture;
class BSWaterShaderMaterial {
public:
    virtual ~BSWaterShaderMaterial();
    volatile long uiRefCount;
};
class TESWaterForm;

template <class T> class NiPointer {
public:
    T *m_pObject;
};

template <class T> class BSTSmartPointer {
public:
    T *pPointer;
    ~BSTSmartPointer() throw() {
        T *old = pPointer;
        if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
            delete old;
    }
};

namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
struct EntryBase {};
class EntryDBBaseUtil {
public:
    static bool ReleaseEntryAction(EntryBase *apEntry) throw();
};
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class T, class Args> class Entry : public EntryBase {};
template <class T> class EntryQueue {
    unsigned lock;
    T *head;
    T **tail;
public:
    void Push(T *apEntry) throw();
};
template <class T, unsigned Count> struct EntryBucketQueue {
    EntryQueue<T> Buckets[Count];
    volatile unsigned uiStep;
    void PushAbsolute(T *apEntry, unsigned step) { Buckets[step % Count].Push(apEntry); }
    void Push(T *apEntry, unsigned auiStepDelay) { PushAbsolute(apEntry, uiStep + auiStepDelay); }
};
typedef EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
template <> class EntryDB<BSTextureDB::DBTraits> {
    unsigned char dbState[0x22700];
public:
    EntryBucketQueue<TextureEntry, 64> ReleaseQueue;
    static EntryDB *Instance();
};
}
extern BSResource::TextureDB *BSTSingletonSDMBase_pinstanceS_23;
inline BSResource::TextureDB *BSResource::TextureDB::Instance() { return BSTSingletonSDMBase_pinstanceS_23; }
namespace BSResource {
template <class T, class DB> class RHandleType {
    T *pEntry;
public:
    RHandleType &operator=(T *apEntry) throw();
    ~RHandleType() throw() {
        T *entry = pEntry;
        if (entry) {
            DB *db = DB::Instance();
            if (EntryDBBaseUtil::ReleaseEntryAction(entry))
                db->ReleaseQueue.Push(entry, 63);
        }
    }
};
}

class TESWaterNormals : public NiRefObject {
public:
    unsigned char ucFlags;
    TESWaterForm *pWaterType;
    float fNoiseScale;
    BSTSmartPointer<BSWaterShaderMaterial> spWaterMaterial;
    BSResource::RHandleType<BSResource::TextureEntry, BSResource::TextureDB> hNormalMap01;
    BSResource::RHandleType<BSResource::TextureEntry, BSResource::TextureDB> hNormalMap02;
    BSResource::RHandleType<BSResource::TextureEntry, BSResource::TextureDB> hNormalMap03;

    virtual ~TESWaterNormals();
};

// src: PC_PDB_2019 0x1407dc5d0
TESWaterNormals::~TESWaterNormals() {
    hNormalMap01 = 0;
    hNormalMap02 = 0;
    hNormalMap03 = 0;
}
}   // namespace ns_TESWaterNormals_dtor
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")
