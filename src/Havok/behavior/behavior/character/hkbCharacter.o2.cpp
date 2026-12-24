// Functions of Havok/behavior/behavior/character/hkbCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x14187e160
namespace ns_hkbCharacter_getName {
struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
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
    void* unk78;
};

struct Inner
{
    uint8_t unk00[0x40];
    void* unk40;
};

struct Deep
{
    uint8_t unk00[0xb0];
    void* unk_b0;
};

void hkStringPtr_ctor_hkStringPtr(void* result, void* source);
void hkStringPtr_ctor_void(void* result);

void* hkbCharacter_getName(Owner* self, void* result)
{
    if ((self->unk38 & ~1ull) != 0)
    {
        hkStringPtr_ctor_hkStringPtr(result, &self->unk38);
        return result;
    }

    void* inner = self->unk78;
    if (inner != 0)
    {
        Inner* innerObj = (Inner*)inner;
        void* deep = innerObj->unk40;
        if (deep != 0)
        {
            Deep* deepObj = (Deep*)deep;
            if (deepObj->unk_b0 != 0)
            {
                hkStringPtr_ctor_hkStringPtr(result, (uint8_t*)deepObj->unk_b0 + 0xa0);
                return result;
            }
        }
    }

    hkStringPtr_ctor_void(result);
    return result;
}
}   // namespace ns_hkbCharacter_getName

// @f4 0x14187e1e0
namespace ns_hkbCharacter_getSpatialQueryInterface {
// Minimal stand-ins for the Havok types involved.
class hkaRaycastInterface {};

class hkbSpatialQueryInterface : public hkaRaycastInterface {
};

class hkbWorld {
public:
    char m_reserved[0xf8];
    void* m_spatialQueryHolder;
};

class hkbCharacter {
public:
    char m_reserved[0x98];
    hkbSpatialQueryInterface* m_spatialQueryInterface;
    hkbWorld* m_world;
    char m_tail[0x70];

    hkbSpatialQueryInterface* getSpatialQueryInterface() const;
};

// src: PC_PDB_2019 0x14187e1e0
hkbSpatialQueryInterface* hkbCharacter::getSpatialQueryInterface() const
{
    hkbSpatialQueryInterface* iface = m_spatialQueryInterface;
    if (!iface && m_world) {
        void* holder = m_world->m_spatialQueryHolder;
        if (holder) {
            iface = (hkbSpatialQueryInterface*)((char*)holder + 0x10);
            return iface;
        }
        return (hkbSpatialQueryInterface*)holder;
    }
    return iface;
}
}   // namespace ns_hkbCharacter_getSpatialQueryInterface

// @f4 0x14187e220
namespace ns_hkbCharacter_setWorld {
class hkbWorld;

// src: PC_PDB_2019 (hkbCharacter; only the world pointer at 0xa0 is used here)
class hkbCharacter {
public:
    void setWorld(hkbWorld* world);

    uint8_t unk00[0xa0];
    hkbWorld* m_world;   // a0
};

// Sets the behavior world the character belongs to.
// src: PC_PDB_2019 0x14187e220
void hkbCharacter::setWorld(hkbWorld* world)
{
    m_world = world;
}
}   // namespace ns_hkbCharacter_setWorld

// @f4 0x14187e3d0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbCharacter_getNearbyCharacters {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern const __declspec(align(16)) int hkMath_hkSse_floatThree[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatHalf[4];

struct hkbTrackHeader
{
    short m_capacity;
    short m_numData;
    short m_dataOffset;
    short m_elementSizeBytes;
    int m_pad;
    unsigned char m_flags;
    char m_pad2[3];
};

class hkbGeneratorOutputTracks
{
public:
    int m_masterHeader;
    int m_numTracks;
    char m_pad[8];
    hkbTrackHeader m_headers[1];
};

class hkbGeneratorOutput
{
public:
    hkbGeneratorOutputTracks* m_tracks;
    bool m_deleteTracks;

    const hkQsTransformf& getWorldFromModel() const
    {
        return *(const hkQsTransformf*)((const char*)m_tracks + m_tracks->m_headers[0].m_dataOffset);
    }
};

class hkbCharacter : public hkReferencedObject
{
public:
    virtual void getNearbyRigidBodies();
    virtual void getNearbyCharacters(float maxDistance, hkArray<hkbCharacter*, hkContainerHeapAllocator>& characters);

    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
};

// src: PC_PDB_2019 0x14187e3d0
void hkbCharacter::getNearbyCharacters(float maxDistance, hkArray<hkbCharacter*, hkContainerHeapAllocator>& characters)
{
    const hkVector4f& myPos = m_generatorOutput->getWorldFromModel().getTranslation();
    const int numNearby = m_nearbyCharacters.getSize();
    for (int i = 0; i < numNearby; ++i)
    {
        const hkVector4f& otherPos = m_nearbyCharacters[i]->m_generatorOutput->getWorldFromModel().getTranslation();
        const float dist = otherPos.distanceTo3(myPos);
        if (dist > maxDistance)
        {
            continue;
        }
        characters.pushBack(m_nearbyCharacters[i]);
    }
}
}   // namespace ns_hkbCharacter_getNearbyCharacters
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14187e680
namespace ns_hkbCharacter_activate {
class hkbCharacter;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbWorld;

class hkbContext
{
public:
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface = 0, hkbAttachmentManager* attachmentManager = 0) throw();
    ~hkbContext() throw();

private:
    char m_data[0x58];
};

class hkbWorldListener
{
public:
    virtual ~hkbWorldListener() {}
    virtual void characterAddedCallback(hkbCharacter* character) {}
    virtual void characterRemovedCallback(hkbCharacter* character) {}
    virtual void characterBehaviorChangedCallback(hkbCharacter* character, class hkbBehaviorGraph* oldBehavior) {}
    virtual void activeNodesChangedCallback(hkbCharacter* character) {}
    virtual void characterActivatedCallback(hkbCharacter* character) {}
};

class hkbWorld
{
public:
    const hkArray<hkbWorldListener*>& getListeners() const throw();
    hkbPhysicsInterface* getPhysicsInterface() const { return m_physicsInterface; }
    hkbAttachmentManager* getAttachmentManager() const { return m_attachmentManager; }

private:
    char m_pad[0xf0];
    hkbAttachmentManager* m_attachmentManager;
    hkbPhysicsInterface* m_physicsInterface;
};

extern void hkStringPtr_ctor_char(void* self, const char* str) throw();

class NameRef
{
public:
    __forceinline NameRef() throw() { hkStringPtr_ctor_char(this, 0); }
private:
    const char* m_string;
};

class hkaBoneAttachment : public hkReferencedObject
{
public:
    hkaBoneAttachment() throw() : m_attachment(0), m_boneIndex(-1) {}

    NameRef m_originalSkeletonName;
    char m_pad[8];
    hkMatrix4f m_boneFromAttachment;
    void* m_attachment;
    NameRef m_name;
    hkInt16 m_boneIndex;
};

class hkbCharacterData
{
public:
    int getNumBoneAttachments() const throw();
    void getBoneAttachment(int index, hkaBoneAttachment& attachmentOut) const throw();
};

class hkbCharacterSetup
{
public:
    char m_pad[0x40];
    hkbCharacterData* m_data;
};

class hkbBehaviorGraph
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void activateVirtual(const hkbContext& context);
    __forceinline void activate(const hkbContext& context) throw() { activateVirtual(context); }

    char m_pad[0x1aa - 8];
    hkBool m_isActive;
};

class hkbCharacter
{
public:
    void activate() throw();
    void allocateOutput() throw();

    char m_pad0[0x30];
    void* m_generatorOutput;
    char m_pad1[0x78 - 0x38];
    hkbCharacterSetup* m_setup;
    hkbBehaviorGraph* m_behaviorGraph;
    char m_pad2[0xa0 - 0x88];
    hkbWorld* m_world;
    hkArray<hkaBoneAttachment*> m_boneAttachments;

    __forceinline hkbPhysicsInterface* physOrNull() const { if (m_world == 0) return 0; return m_world->getPhysicsInterface(); }
    __forceinline hkbAttachmentManager* attOrNull() const { if (m_world == 0) return 0; return m_world->getAttachmentManager(); }
private:
    void activateInternal(const hkbContext* context) throw();
};

// src: PC_PDB_2019 0x14187e680
void hkbCharacter::activate() throw()
{
    if (m_behaviorGraph && !m_behaviorGraph->m_isActive)
    {
        hkbContext context(this, physOrNull(), attOrNull());
        activateInternal(&context);
        m_behaviorGraph->activate(context);

        hkbWorld* world = m_world;
        if (world)
        {
            for (int i = 0; i < world->getListeners().getSize(); ++i)
            {
                world->getListeners()[i]->characterActivatedCallback(this);
            }
        }
    }

    hkbCharacterData* characterData = m_setup->m_data;
    for (int i = 0; i < characterData->getNumBoneAttachments(); ++i)
    {
        hkaBoneAttachment* attachment = new hkaBoneAttachment();
        characterData->getBoneAttachment(i, *attachment);
        m_boneAttachments.pushBack(attachment);
    }

    if (!m_generatorOutput)
    {
        allocateOutput();
    }
}
}   // namespace ns_hkbCharacter_activate

// @f4 0x14187e9c0
namespace ns_hkbCharacter_deactivate {
class hkbCharacter;
class hkbCharacterControllerDriver;
class hkbContext;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbRagdollDriver;
class hkbCharacter {
public:
    void deactivate(bool cleanupOutput);
private:
    void deactivateInternal(hkbContext const *);
};
class hkbCharacterControllerDriver {
public:
    void reset();
};
class hkbFootIkDriver {
public:
    void reset();
};
class hkbHandIkDriver {
public:
    void reset();
};
class hkbRagdollDriver {
public:
    void reset();
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
void hkMemoryRouter_easyFree(uint8_t *, uint8_t *);
void hkReferencedObject_removeReferences(uint8_t * *, int, int);

uint8_t hkbContext_ctor_hkbCharacter_hkbPhysicsInterface_hkbAttachmentManager(uint8_t *, uint8_t *, uint8_t *, uint8_t *);
void hkbContext_dtor(uint8_t *);

uint8_t * hkbWorld_getListeners(uint8_t *);

extern "C" __declspec(dllimport) uint8_t * __stdcall TlsGetValue(uint32_t);

inline uint8_t *GetF0_hkbCharacter_deactivate(uint8_t *p)
{
    return p == 0 ? 0 : *(uint8_t **)(p + 0xf0);
}

inline uint8_t *GetF8_hkbCharacter_deactivate(uint8_t *p)
{
    return p == 0 ? 0 : *(uint8_t **)(p + 0xf8);
}

// src: PC_PDB_2019 0x14187e9c0
void hkbCharacter::deactivate(bool cleanupOutput)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    uint64_t *v1;
    uint8_t *v2;
    uint8_t *v3;
    uint8_t * v4;
    int v5;
    int64_t v6;
    uint8_t s68[96];

    if ((*(int64_t *)(self + 0x80) != 0) && (*(char *)(*(int64_t *)(self + 0x80) + 0x1aa) != '\0')) {
        v6 = *(int64_t *)(self + 0xa0);
        hkbContext_ctor_hkbCharacter_hkbPhysicsInterface_hkbAttachmentManager(s68,self,GetF8_hkbCharacter_deactivate(*(uint8_t **)(self + 0xa0)),GetF0_hkbCharacter_deactivate(*(uint8_t **)(self + 0xa0)));
        ((hkbCharacter *)(self))->deactivateInternal((hkbContext const *)(s68));
        (*(void (**)(int64_t *, uint8_t *))(**(int64_t **)(self + 0x80) + 0x50))(*(int64_t **)(self + 0x80),s68);
        if (*(uint8_t **)(self + 0x58) != (uint8_t *)0x0) {
            ((hkbFootIkDriver *)(*(uint8_t **)(self + 0x58)))->reset();
        }
        if (*(uint8_t **)(self + 0x60) != (uint8_t *)0x0) {
            ((hkbHandIkDriver *)(*(uint8_t **)(self + 0x60)))->reset();
        }
        if (*(uint8_t **)(self + 0x50) != (uint8_t *)0x0) {
            ((hkbCharacterControllerDriver *)(*(uint8_t **)(self + 0x50)))->reset();
        }
        if (*(uint8_t **)(self + 0x40) != (uint8_t *)0x0) {
            ((hkbRagdollDriver *)(*(uint8_t **)(self + 0x40)))->reset();
        }
        this_00 = *(uint8_t **)(self + 0xa0);
        if (this_00 != (uint8_t *)0x0) {
            v5 = 0;
            v3 = hkbWorld_getListeners(this_00);
            if (0 < *(int *)(v3 + 8)) {
                v6 = 0;
                do {
                    v3 = hkbWorld_getListeners(this_00);
                    (*(void (**)(int64_t *, uint8_t *))(**(int64_t **)(v6 + *(int64_t *)v3) + 0x30))(*(int64_t **)(v6 + *(int64_t *)v3),self);
                    v5 = v5 + 1;
                    v6 = v6 + 8;
                    v3 = hkbWorld_getListeners(this_00);
                } while (v5 < *(int *)(v3 + 8));
            }
        }
        hkbContext_dtor(s68);
    }
    hkReferencedObject_removeReferences(*(uint8_t ***)(self + 0xa8),*(int *)(self + 0xb0),8);
    *(uint32_t *)(self + 0xb0) = 0;
    if ((cleanupOutput) && (v1 = *(uint64_t **)(self + 0x30), v1 != (uint64_t *)0x0)) {
        if (*(char *)(v1 + 1) != '\0') {
            v2 = (uint8_t *)*v1;
            v4 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
            hkMemoryRouter_easyFree(*(uint8_t **)((int64_t)v4 + 0x58),v2);
        }
        v4 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        (*(void (**)(int64_t *, uint64_t *, uint64_t))(**(int64_t **)((int64_t)v4 + 0x58) + 0x10))(*(int64_t **)((int64_t)v4 + 0x58),v1,0x10);
        *(uint64_t *)(self + 0x30) = 0;
    }
    return;
}
}   // namespace ns_hkbCharacter_deactivate

// @f4 0x14187ec60
namespace ns_hkbCharacter_allocateOutput {
// rewrite: shlmul (insights R1800)

// src: PC_PDB_2019 0x14187ec60 (declaration types; members are read and written at byte offsets)

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkbCharacter_getOutputSetupInternal(uint8_t*, uint8_t*);
void hkbCharacter_allocateOutputInternal(uint8_t*, uint8_t*);

void hkbCharacter_allocateOutput(uint8_t* self)
{
    uint64_t l38[6];
    uint32_t t0;
    *(uint64_t*)((uint8_t*)l38) = (uint64_t)1;
    *(uint32_t*)((uint8_t*)l38 + 0x14) = 0x15;
    *(uint32_t*)((uint8_t*)l38 + 0x24) = 0x80000000u;
    *(uint64_t*)((uint8_t*)l38 + 0x8) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l38 + 0x10) = 0;
    *(uint64_t*)((uint8_t*)l38 + 0x18) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l38 + 0x20) = 0;
    *(uint32_t*)((uint8_t*)l38 + 0x28) = 0;
    hkbCharacter_getOutputSetupInternal(self, ((uint8_t*)l38));
    hkbCharacter_allocateOutputInternal(self, ((uint8_t*)l38));
    t0 = *(uint32_t*)((uint8_t*)l38 + 0x24);
    *(uint32_t*)((uint8_t*)l38 + 0x20) = 0;
    if (((int32_t)t0 >= 0)) {
        ((void (*)(uint8_t*, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)hkContainerHeapAllocator_s_alloc + 0x20))(hkContainerHeapAllocator_s_alloc, *(uint64_t*)((uint8_t*)l38 + 0x18), ((t0 & 0x3fffffff) * 4));
    }
}
}   // namespace ns_hkbCharacter_allocateOutput

// @f4 0x14187ecf0
namespace ns_hkbCharacter_setCapabilities {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    int md0; // +0xd0
    int md4; // +0xd4
};

void hkbCharacter_ensureDriversSupportCapabilities(Object*, int);
void hkbCharacter_refreshOutput(Object*);

void hkbCharacter_setCapabilities(Object* apArg1, int apArg2)
{
    int value = apArg1->md4;
    apArg1->md0 = apArg2;
    apArg1->md4 = apArg2;
    hkbCharacter_ensureDriversSupportCapabilities(apArg1, apArg2);
    if (value != apArg1->md4)
    {
        hkbCharacter_refreshOutput(apArg1);
    }
}
}   // namespace ns_hkbCharacter_setCapabilities

// @f4 0x14187ed40
namespace ns_hkbCharacter_optimizeCapabilities {
extern void hkbCharacter_clearUnsupportedBits(uint64_t, uint64_t, uint8_t);
extern void hkbCharacter_refreshOutput(uint64_t);

void hkbCharacter_optimizeCapabilities(int64_t argument1)
{
  int value1;

  value1 = *(int *)(argument1 + 0xd4);
  *(uint32_t *)(argument1 + 0xd4) = *(uint32_t *)(argument1 + 0xd0);
  hkbCharacter_clearUnsupportedBits((uint64_t)(argument1), (uint64_t)(argument1 + 0xd4), (uint8_t)(1));
  if (value1 != *(int *)(argument1 + 0xd4)) {
    hkbCharacter_refreshOutput((uint64_t)(argument1));
  }
  return;
}
}   // namespace ns_hkbCharacter_optimizeCapabilities

// @f4 0x14187eda0
namespace ns_hkbCharacter_setAssetManager {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void hkbProjectAssetManager_unloadCharacterInstanceInternal(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbCharacter_setAssetManager(Object* apArg1, void* apArg2)
{
    if ((void*)apArg1->mc8 != (void*)apArg2)
    {
        if (apArg2 != 0)
        {
            HkAddReference(apArg2);
        }
        if (apArg1->mc8 != 0)
        {
            hkbProjectAssetManager_unloadCharacterInstanceInternal(apArg1->mc8, apArg1);
            HkRemoveReference(apArg1->mc8);
        }
        apArg1->mc8 = apArg2;
    }
}
}   // namespace ns_hkbCharacter_setAssetManager

// @f4 0x14187ee50
namespace ns_hkbCharacter_accessAnimationBindingSet {
struct hkbRefCounted
{
    void** methods;
    union {
        volatile long count;
        struct { unsigned short refs, allocationFlags; };
    };

    __forceinline void Release()
    {
        if (!allocationFlags)
            return;
        long expected;
        long updated;
        do {
            expected = count;
            updated = expected ^ (((expected - 1) ^ expected) & 0xffff);
        } while (_InterlockedCompareExchange(&count, updated, expected) != expected);
        if ((updated & 0xffff) == 0) {
            typedef void (*Destroy)(hkbRefCounted*);
            reinterpret_cast<Destroy>(methods[3])(this);
        }
    }
};

class hkbAnimationBindingSet : public hkReferencedObject
{
public:
    hkbAnimationBindingSet() {}
    virtual ~hkbAnimationBindingSet() {}

    hkArray<void*> m_bindings;
    hkArray<void*> m_assetBundles;
};

class hkbCharacterSetup
{
public:
    char m_pad[0x38];
    hkbAnimationBindingSet* m_animationBindingSet;
};

class hkbCharacter
{
public:
    hkbAnimationBindingSet* accessAnimationBindingSet();

    char m_pad0[0x78];
    hkbCharacterSetup* m_setup;
    char m_pad1[0x90 - 0x80];
    hkbAnimationBindingSet* m_animationBindingSet;
};

// src: PC_PDB_2019 0x14187ee50
hkbAnimationBindingSet* hkbCharacter::accessAnimationBindingSet()
{
    if (m_animationBindingSet != 0)
    {
        return m_animationBindingSet;
    }
    if (m_setup->m_animationBindingSet == 0)
    {
        hkbAnimationBindingSet* set = new hkbAnimationBindingSet();
        hkbCharacterSetup* setup = m_setup;
        hkbRefCounted* old = reinterpret_cast<hkbRefCounted*>(setup->m_animationBindingSet);
        if (old != 0 && old != reinterpret_cast<hkbRefCounted*>(set))
        {
            old->Release();
        }
        setup->m_animationBindingSet = set;
    }
    return m_setup->m_animationBindingSet;
}
}   // namespace ns_hkbCharacter_accessAnimationBindingSet

// @f4 0x14187ef50
namespace ns_hkbCharacter_setAnimationBindingSet {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbAnimationBindingSet : public hkReferencedObject
{
};

class hkbCharacter : public hkReferencedObject
{
public:
    void setAnimationBindingSet(hkbAnimationBindingSet* animationBindingSet);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
};

// src: PC_PDB_2019 0x14187ef50
void hkbCharacter::setAnimationBindingSet(hkbAnimationBindingSet* animationBindingSet)
{
    m_animationBindingSet = animationBindingSet;
}
}   // namespace ns_hkbCharacter_setAnimationBindingSet

// @f4 0x14187efe0
namespace ns_hkbCharacter_setRagdollInterface {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    void* m48; // +0x48
};


void hkbRagdollDriver_setRagdollInterface(void*, void*);
void hkbCharacter_refreshOutput(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word;
        word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (0xffff0000 & oldVal) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbCharacter_setRagdollInterface(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m48 != 0)
    {
        HkRemoveReference(apArg1->m48);
    }
    (&apArg1->m48)[0] = apArg2;
    if (apArg1->m40 != 0)
    {
        hkbRagdollDriver_setRagdollInterface(apArg1->m40, apArg2);
    }
    hkbCharacter_refreshOutput(apArg1);
}
}   // namespace ns_hkbCharacter_setRagdollInterface

// @f4 0x14187f090
namespace ns_hkbCharacter_getLuaState {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    void* mc0; // +0xc0
};


void* hkbCharacter_getLuaState(Object* apArg1)
{
    return apArg1->mc0;
}
}   // namespace ns_hkbCharacter_getLuaState

// @f4 0x14187f0a0
namespace ns_hkbCharacter_clearUnsupportedBits {
extern void hkbCharacter_ensureDriversSupportCapabilities(uint64_t, uint64_t);

void hkbCharacter_clearUnsupportedBits(int64_t argument1,uint32_t *argument2,char argument3)
{
  int64_t value1;

  if (*(int64_t *)(argument1 + 0x48) == 0) {
    *argument2 = *argument2 & 0xffffffdf;
  }
  if ((*(int64_t *)(argument1 + 0x78) == 0) ||
     (value1 = *(int64_t *)(*(int64_t *)(argument1 + 0x78) + 0x40), value1 == 0)) {
    *argument2 = *argument2 & 0xffffffa5;
  }
  else {
    if (*(int64_t *)(value1 + 0x30) == 0) {
      *argument2 = *argument2 & 0xffffffef;
    }
    if (*(int64_t *)(value1 + 0x98) == 0) {
      *argument2 = *argument2 & 0xffffffbf;
    }
    if (*(int64_t *)(value1 + 0xa0) == 0) {
      *argument2 = *argument2 & 0xfffffff7;
    }
    if (*(int64_t *)(value1 + 0xb8) == 0) {
      *argument2 = *argument2 & 0xfffffffd;
    }
  }
  if (argument3 != '\0') {
    hkbCharacter_ensureDriversSupportCapabilities((uint64_t)(argument1), (uint64_t)(*argument2));
    return;
  }
  if (*(int64_t *)(argument1 + 0x40) == 0) {
    *argument2 = *argument2 & 0xffffffdf;
  }
  if (*(int64_t *)(argument1 + 0x50) == 0) {
    *argument2 = *argument2 & 0xffffffef;
  }
  if (*(int64_t *)(argument1 + 0x58) == 0) {
    *argument2 = *argument2 & 0xffffffbf;
  }
  if (*(int64_t *)(argument1 + 0x60) == 0) {
    *argument2 = *argument2 & 0xfffffff7;
  }
  if (*(int64_t *)(argument1 + 0x68) == 0) {
    *argument2 = *argument2 & 0xfffffffb;
  }
  if (*(int64_t *)(argument1 + 0x70) == 0) {
    *argument2 = *argument2 & 0xffffff7f;
  }
  return;
}
}   // namespace ns_hkbCharacter_clearUnsupportedBits

// @f4 0x14187f150
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbCharacter_ensureDriversSupportCapabilities {
#define g_vectorfConstants g_vectorfConstants_2

class hkbCharacter;
class hkbRagdollInterface;

class hkbRagdollDriver : public hkReferencedObject {
public:
  hkbRagdollDriver(hkbCharacter *character, bool useRagdoll) throw();
  void setRagdollInterface(hkbRagdollInterface *ragdollInterface) throw();
  char m_pad[0xc0 - 0x10];
};
class hkbCharacterControllerDriver : public hkReferencedObject {
public:
  hkbCharacterControllerDriver() throw();
  char m_pad[0x90 - 0x10];
};
class hkbFootIkDriver : public hkReferencedObject {
public:
  hkbFootIkDriver() throw();
  char m_pad[0x80 - 0x10];
};
class hkbHandIkDriver : public hkReferencedObject {
public:
  hkbHandIkDriver() throw();
  char m_pad[0x28 - 0x10];
};
class hkbDockingDriver : public hkReferencedObject {
public:
  hkbDockingDriver() throw() {
    m_first.setIdentity();
    m_second.setIdentity();
  }
  hkRefPtr<hkReferencedObject> m_object;
  char m_pad0[0x20 - 0x18];
  hkQsTransformf m_first;
  hkQsTransformf m_second;
  char m_pad1[0x120 - 0x80];
};

class hkbCharacter {
public:
  void ensureDriversSupportCapabilities(int capabilities) const;

private:
  char m_pad[0x40];
  mutable hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
  hkbRagdollInterface *m_ragdollInterface;
  mutable hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
  mutable hkRefPtr<hkbFootIkDriver> m_footIkDriver;
  mutable hkRefPtr<hkbHandIkDriver> m_handIkDriver;
  mutable hkRefPtr<hkbDockingDriver> m_dockingDriver;
};

// src: PC_PDB_2019 0x14187f150
void hkbCharacter::ensureDriversSupportCapabilities(int capabilities) const {
  if (!(capabilities & 0x20)) {
    m_ragdollDriver = 0;
  } else if (!m_ragdollDriver) {
    hkbRagdollDriver *driver = new hkbRagdollDriver(const_cast<hkbCharacter *>(this), true);
    m_ragdollDriver.setAndDontIncrementRefCount(driver);
    driver->setRagdollInterface(m_ragdollInterface);
  }
  if (!(capabilities & 0x10)) {
    m_characterControllerDriver = 0;
  } else if (!m_characterControllerDriver) {
    m_characterControllerDriver.setAndDontIncrementRefCount(new hkbCharacterControllerDriver());
  }
  if (!(capabilities & 0x40)) {
    m_footIkDriver = 0;
  } else if (!m_footIkDriver) {
    m_footIkDriver.setAndDontIncrementRefCount(new hkbFootIkDriver());
  }
  if (!(capabilities & 8)) {
    m_handIkDriver = 0;
  } else if (!m_handIkDriver) {
    m_handIkDriver.setAndDontIncrementRefCount(new hkbHandIkDriver());
  }
  if (!(capabilities & 4)) {
    m_dockingDriver = 0;
  } else if (!m_dockingDriver) {
    m_dockingDriver.setAndDontIncrementRefCount(new hkbDockingDriver());
  }
}
}   // namespace ns_hkbCharacter_ensureDriversSupportCapabilities
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14187f5f0
namespace ns_hkbCharacter_getOutputSetupInternal {
class hkaBone;
class hkaBoneAttachment;
class hkaMirroredSkeleton;
class hkaSkeletonMapper;
class hkbAnimationBindingSet;
class hkbBehaviorGraph;
class hkbCharacterControllerCinfo;
class hkbCharacterControllerDriver;
class hkbCharacterPropertyInfo;
class hkbCharacterStringData;
class hkbDockingDriver;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbFootIkDriverInfo;
class hkbHandIkDriver;
class hkbHandIkDriverInfo;
class hkbMirroredSkeletonInfo;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbRagdollDriver;
class hkbSpatialQueryInterface;
class hkbSymbolIdMap;
class hkbVariableValueSet;
class hkbWorld;

// src: RTTI, with member names inferred from their use.
class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

// src: RTTI, with virtual names from the ragdoll implementations.
class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual bool isInWorld() const = 0;
    virtual hkbRagdollInterface* clone() const = 0;
    virtual void scaleBy(float scale) = 0;
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const = 0;
    virtual hkReferencedObject* getConstraintOfBone(int boneIndex) const = 0;
    virtual void updateConstraints() = 0;
    virtual const hkaSkeleton* getSkeleton() const = 0;
};

// src: reasoned layout from controller setup and character data usage.
struct hkbCharacterControllerSetup
{
    float m_capsuleHeight;
    float m_capsuleRadius;
    unsigned int m_collisionFilterInfo;
    hkRefPtr<hkbCharacterControllerCinfo> m_characterControllerCinfo;
};

// src: RTTI, with member names inferred from character setup usage.
class hkbCharacterData : public hkReferencedObject
{
public:
    hkbCharacterControllerSetup m_characterControllerInfo;
    hkVector4 m_modelUpMS;
    hkVector4 m_modelForwardMS;
    hkVector4 m_modelRightMS;
    hkArray<hkbCharacterPropertyInfo> m_characterPropertyInfos;
    hkArray<hkStringPtr> m_characterPropertyNames;
    hkArray<int> m_numBonesPerLod;
    hkRefPtr<hkbVariableValueSet> m_characterPropertyValues;
    hkRefPtr<hkbFootIkDriverInfo> m_footIkDriverInfo;
    hkRefPtr<hkbHandIkDriverInfo> m_handIkDriverInfo;
    hkRefPtr<hkbCharacterStringData> m_stringData;
    hkRefPtr<hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;
    hkArray<hkaBoneAttachment> m_boneAttachments;
    hkArray<hkRefPtr<hkReferencedObject> > m_characterPropertyObjects;
    float m_scale;
    int m_characterControllerFlags;
    int m_characterFlags;
    short m_numHands;
    short m_numFloatSlots;
};

// src: RTTI, with member names inferred from character setup usage.
class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<hkaSkeletonMapper> > m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeleton> m_ragdollSkeleton;
    hkRefPtr<const hkaSkeleton> m_unscaledSkeleton;
    hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<hkbCharacterData> m_data;
};

// src: reasoned layout from the enabled track bit storage.
class hkBitField
{
    hkArray<unsigned int> m_words;
    int m_numBits;
};

// src: PC_PDB_2019 0x14187f5f0
class hkbGeneratorOutput
{
public:
    struct OutputSetup
    {
        int m_numBones;
        int m_numRagdollBones;
        int m_numAttributes;
        int m_numHands;
        int m_numFloatSlots;
        int m_numTracks;
        hkBitField m_enabledTracks;
    };
};

// src: PC_PDB_2019 0x14187f5f0
class hkbCharacter : public hkReferencedObject
{
    // src: reasoned names from the output counts each capability enables.
    enum Capability
    {
        CAPABILITY_ANIMATION = 1,
        CAPABILITY_HAND_IK = 8,
        CAPABILITY_RAGDOLL = 0x20
    };

    void getOutputSetupInternal(hkbGeneratorOutput::OutputSetup& setup) const;
    void computeOutputTracks(hkbGeneratorOutput::OutputSetup& setup) const;

    hkArray<hkbCharacter*> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<hkbProjectData> m_projectData;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkbSpatialQueryInterface* m_spatialQueryInterface;
    hkbWorld* m_world;
    hkArray<hkaBoneAttachment*> m_boneAttachments;
    hkbEventQueue* m_eventQueue;
    void* m_characterLuaState;
    hkbProjectAssetManager* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};

extern "C" int hkbBehaviorGraph_getNumAttributes(const hkbBehaviorGraph* behaviorGraph);

// src: PC_PDB_2019 0x14187f5f0
void hkbCharacter::getOutputSetupInternal(hkbGeneratorOutput::OutputSetup& setup) const
{
    setup.m_numBones = 0;
    setup.m_numRagdollBones = 0;
    setup.m_numAttributes = 0;
    setup.m_numHands = 0;
    setup.m_numFloatSlots = 0;
    computeOutputTracks(setup);

    if (m_setup)
    {
        if (m_setup->m_animationSkeleton)
        {
            int numBones;
            if (m_currentLod != -1 && m_setup->m_data)
                numBones = m_setup->m_data->m_numBonesPerLod[m_currentLod];
            else
                numBones = m_setup->m_animationSkeleton->m_bones.getSize();

            setup.m_numBones = numBones;
            if (!(m_effectiveCapabilities & CAPABILITY_ANIMATION))
                setup.m_numBones = hkMath::min2(numBones, 1);
        }

        if (m_setup->m_data)
        {
            if (m_effectiveCapabilities & CAPABILITY_HAND_IK)
                setup.m_numHands = m_setup->m_data->m_numHands;

            setup.m_numFloatSlots = m_setup->m_data->m_numFloatSlots;
        }
    }

    if (m_ragdollInterface && (m_effectiveCapabilities & CAPABILITY_RAGDOLL))
        setup.m_numRagdollBones = static_cast<short>(m_ragdollInterface->getSkeleton()->m_bones.getSize());

    if (m_behaviorGraph)
        setup.m_numAttributes = hkbBehaviorGraph_getNumAttributes(m_behaviorGraph);
}
}   // namespace ns_hkbCharacter_getOutputSetupInternal

// @f4 0x14187f6e0
namespace ns_hkbCharacter_refreshOutput {
struct Object {
    char pad00[0x30];
    void* pTarget;
};

void hkbCharacter_allocateOutput(Object* object);

void hkbCharacter_refreshOutput(Object* object)
{
    if (object->pTarget != 0)
        hkbCharacter_allocateOutput(object);
}
}   // namespace ns_hkbCharacter_refreshOutput

// @f4 0x14187f700
namespace ns_hkbCharacter_filterRigidBodyResults {
class hkbCharacter;

class hkbPhysLockBase {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void lock() throw();
    virtual void unlock() throw();
};

class hkbPhysicsInterface {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void getCharacterFromRigidBody(hkbCharacter** out, void* rb, int flags) const;
    char m_pad[8];
    hkbPhysLockBase m_lock;
};

class hkbCharacter {
public:
    void filterRigidBodyResults(hkbPhysicsInterface* physicsInterface, hkArray<void*>& rbsInOut, bool excludeThisCharacter, bool inCharactersOnly);
};

// src: PC_PDB_2019 0x14187f700
void hkbCharacter::filterRigidBodyResults(hkbPhysicsInterface* physicsInterface, hkArray<void*>& rbsInOut, bool excludeThisCharacter, bool inCharactersOnly)
{
    if ((excludeThisCharacter || inCharactersOnly) && physicsInterface)
    {
        physicsInterface->m_lock.lock();
        for (int i = rbsInOut.getSize() - 1; i >= 0; --i)
        {
            if (rbsInOut[i] == 0)
            {
                rbsInOut.removeAt(i);
            }
            else
            {
                hkbCharacter* c;
                physicsInterface->getCharacterFromRigidBody(&c, rbsInOut[i], 0x1400);
                if ((excludeThisCharacter && c == this) || (inCharactersOnly && c == 0))
                {
                    rbsInOut.removeAt(i);
                }
            }
        }
        physicsInterface->m_lock.unlock();
    }
}
}   // namespace ns_hkbCharacter_filterRigidBodyResults

// @f4 0x14187f800
namespace ns_hkbCharacter_computeOutputTracks {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct hkbCharacter;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    unsigned char m18; // +0x18
};

struct hkbCharacter
{
    void computeOutputTracks(Object* setup) const;
    uint8_t pad0[0xd4];
    unsigned char md4; // +0xd4
};

struct Object3
{
    Object4* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};

struct Object4
{
    int m0; // +0x0
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkBitFieldBase_setSizeAndFill(void*, int, int, int);
void* hkArrayUtil_reserve(void*, void*, Object3*, int, int);

// src: PC_PDB_2019 0x14187f800
void hkbCharacter::computeOutputTracks(Object* setup) const
{
    __int64 tmp;
    setup->m14 = 0;
    hkBitFieldBase_setSizeAndFill(&setup->m18, 0, 0 + 0x17, 0);
    Object3* value4 = (Object3*)&setup->m18;
    if ((this->md4 & 0x80) != 0)
    {
        Object3* sub = (Object3*)&setup->m18;
        Object4* value3 = sub->m0;
        setup->m14 = 0x17;
        value3->m0 |= 0x600000;
        value4 = sub;
    }
    if ((this->md4 & 0x40) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 0x15;
        }
        value4->m0->m0 |= 0x100000;
    }
    if ((this->md4 & 0x20) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 0x14;
        }
        value4->m0->m0 |= 0xfe000;
    }
    if ((this->md4 & 0x10) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 0xd;
        }
        value4->m0->m0 |= 0x1000;
    }
    if ((this->md4 & 8) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 0xc;
        }
        value4->m0->m0 |= 0xf00;
    }
    if ((this->md4 & 4) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 8;
        }
        value4->m0->m0 |= 0x80;
    }
    if (setup->m14 == 0)
    {
        setup->m14 = 7;
    }
    value4->m0->m0 |= 0x7f;
    int value11 = setup->m14 + 0x1f;
    value4->m10 = setup->m14;
    if (((int)(value4->mc & 0x3fffffff)) < (value11 >> 5))
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, value4, ((value11 >> 5) < ((int)((value4->mc & 0x3fffffff) + (value4->mc & 0x3fffffff))) ? (value4->mc & 0x3fffffff) + (value4->mc & 0x3fffffff) : value11 >> 5), 4);
    }
    value4->m8 = value11 >> 5;
}
}   // namespace ns_hkbCharacter_computeOutputTracks

// @f4 0x14187f950
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbCharacter_allocateOutputInternal {
#define g_vectorfConstants g_vectorfConstants_2

extern void hkString_memCpy(void *dst, const void *src, int n) throw();

class hkbGeneratorOutput {
public:
  struct OutputSetup {
    int m_numPoseLocal;
    int m_a, m_b, m_c, m_d;
    int m_numTracks;
    hkArray<int> m_extra;
    int m_e;
    OutputSetup() throw() : m_numPoseLocal(0), m_a(0), m_b(0), m_c(0), m_d(0), m_numTracks(0), m_e(0) {}
  };
  struct TrackHeader {
    hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    hkReal m_onFraction;
    hkInt8 m_flags, m_type;
  };
  struct Tracks {
    hkInt32 m_numBytes, m_numTracks;
    hkInt8 m_unused[8];
    TrackHeader m_trackHeaders[1];
  };
  __forceinline void *operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkbGeneratorOutput)); }
  __forceinline void operator delete(void *p, hk_size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkbGeneratorOutput)); }
  hkbGeneratorOutput(const OutputSetup &setup) throw();
  ~hkbGeneratorOutput() throw() {
    if (m_deleteTracks) {
      void *p = m_tracks;
      hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), p);
    }
  }
  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  int numPoseLocal() const {
    return hasTrack(2) ? m_tracks->m_trackHeaders[2].m_numData : 0;
  }
  hkQsTransformf *poseLocal() const {
    return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[2].m_dataOffset);
  }
  hkQsTransformf *worldFromModel() const {
    return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[0].m_dataOffset);
  }
  Tracks *m_tracks;
  bool m_deleteTracks;
};

extern void hkbGeneratorOutputUtils_zeroTracks(hkbGeneratorOutput &output) throw();

struct hkaSkeletonX { char pad[0x30]; int m_numBones; char pad2[4]; hkQsTransformf *m_referencePose; };
struct hkbCharacterSetupX { char pad[0x20]; hkaSkeletonX *m_skeleton; };

class hkbCharacter {
public:
  char pad0[0x30];
  hkbGeneratorOutput *m_generatorOutput;
  char pad1[0x40];
  hkbCharacterSetupX *m_setup;
  void allocateOutputInternal(hkbGeneratorOutput::OutputSetup &setup);
};

// src: PC_PDB_2019 0x14187f950
void hkbCharacter::allocateOutputInternal(hkbGeneratorOutput::OutputSetup &setup)
{
  if (m_setup && m_setup->m_skeleton) {
    setup.m_numPoseLocal = m_setup->m_skeleton->m_numBones;
  }
  hkbGeneratorOutput *output = new hkbGeneratorOutput(setup);
  hkbGeneratorOutputUtils_zeroTracks(*output);
  if (m_generatorOutput == 0) {
    output->worldFromModel()->setIdentity();
  }
  if (m_generatorOutput == 0 || m_generatorOutput->numPoseLocal() == 0) {
    if (setup.m_numPoseLocal > 0) {
      hkString_memCpy(output->poseLocal(), m_setup->m_skeleton->m_referencePose, output->numPoseLocal() * 0x30);
    }
  }
  if (m_generatorOutput) {
    *output->worldFromModel() = *m_generatorOutput->worldFromModel();
    const int newCount = output->numPoseLocal();
    const int oldCount = m_generatorOutput->numPoseLocal();
    hkString_memCpy(output->poseLocal(), m_generatorOutput->poseLocal(), (oldCount < newCount ? oldCount : newCount) * 0x30);
    delete m_generatorOutput;
  }
  m_generatorOutput = output;
}
}   // namespace ns_hkbCharacter_allocateOutputInternal
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14187fe90
namespace ns_hkaBoneAttachment_ctor_void {
void hkStringPtr_ctor_char(void* object, int flags);

extern const char hkaBoneAttachment_vftable;

struct BoneAttachment {
    const void* vtable;
    uint32_t flags;
    uint8_t unk0c[4];
    uint8_t unk10[0x50];
    uint64_t slot60;
    uint8_t unk68[8];
    int16_t unk70;
};

BoneAttachment* hkaBoneAttachment_ctor(BoneAttachment* object)
{
    const void* vtable = &hkaBoneAttachment_vftable;
    object->flags = 0xffff0001u;
    object->vtable = vtable;
    hkStringPtr_ctor_char(&object->unk10, 0);
    object->slot60 = 0;
    hkStringPtr_ctor_char(&object->unk68, 0);
    object->unk70 = -1;
    return object;
}
}   // namespace ns_hkaBoneAttachment_ctor_void

// @f4 0x14187ff40
namespace ns_hkArray_hkaBoneAttachment_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14187ff40)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkaBoneAttachment_hkContainerHeapAllocator_dtor

// @f4 0x14187ffa0
namespace ns_hkArray_hkbCharacter_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x14187ffa0
// hkArray<hkbCharacter*, hkContainerHeapAllocator>::~hkArray

class hkbCharacter;

// The allocator interface containers are released through; deallocate is the
// fifth virtual slot.
class hkMemoryAllocator
{
public:
    virtual void* BlockAlloc(int numBytes);              // 0x00
    virtual void  BlockFree(void* p, int numBytes);      // 0x08
    virtual void* BufAlloc(int& reqNumBytesInOut);       // 0x10
    virtual void  BufFree(void* p, int numBytes);        // 0x18
    virtual void  Deallocate(void* p, int numBytes);     // 0x20
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
public:
    static hkContainerHeapAllocator& GetInstance();
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;   // the shared container heap

inline hkContainerHeapAllocator& hkContainerHeapAllocator::GetInstance()
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T, typename Alloc>
class hkArray
{
public:
    enum
    {
        DontDeallocateFlag = (int)0x80000000,
        CapacityMask       = 0x3fffffff
    };

    ~hkArray()
    {
        int flags = m_capacityAndFlags;

        m_size = 0;

        if (flags >= 0)
        {
            // Owning array: hand the backing store back to the allocator.
            int numBytes = (flags & CapacityMask) * (int)sizeof(T);
            Alloc::GetInstance().Deallocate(m_data, numBytes);
            m_data = 0;
            m_capacityAndFlags = DontDeallocateFlag;
        }
        else
        {
            // Borrowed memory: nothing to hand back, just clear the array.
            m_data = 0;
            m_capacityAndFlags = DontDeallocateFlag;
        }
    }

private:
    T*   m_data;              // 0x00
    int  m_size;              // 0x08
    int  m_capacityAndFlags;  // 0x0c
};

void hkArray_hkbCharacter_hkContainerHeapAllocator_dtor(hkArray<hkbCharacter*, hkContainerHeapAllocator>* array)
{
    // hkArray's destructor is inline; it is invoked here.
    array->~hkArray();
}
}   // namespace ns_hkArray_hkbCharacter_hkContainerHeapAllocator_dtor
