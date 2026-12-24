// Functions of gamebryo/corelibs/nimain/NiStream in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include <Windows.h>

// @f4 0x141bbad70
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
namespace ns_NiStream_LoadStream {
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class NiStream;
class NiCloningProcess;
class NiRTTI;
class NiSearchPath;
class NiObjectGroup;

// src: PDB 1.10.155
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid() const;
    virtual void Seek(int64_t offset);
    virtual uint64_t GetPosition() const;
};

// src: PDB 1.10.155
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void* IsNode();
    virtual void* IsNiNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriStrips();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsNiTriBasedGeom();
    virtual void* IsNiTriShape();
    virtual void* IsParticlesGeom();
    virtual void* IsParticleSystem();
    virtual void* IsLinesGeom();
    virtual void* IsLight();
    virtual void* IsBhkNiCollisionObject();
    virtual void* IsBhkBlendCollisionObject();
    virtual void* IsBhkRigidBody();
    virtual void* IsBhkLimitedHingeConstraint();
    virtual void* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& process);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    virtual void ProcessClone(NiCloningProcess& process);
    virtual void PostLinkObject(NiStream& stream);
};

// src: modding community
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object)
        {
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
            if (object)
                object->IncRefCount();
        }
        return *this;
    }

private:
    T* m_pObject;
};

// src: PDB 1.10.155
template <class T, class Size>
class NiArrayStorage
{
public:
    virtual ~NiArrayStorage();

    void RemoveAll()
    {
        for (Size index = 0; index < m_size; ++index)
            m_pBase[index] = nullptr;
        m_size = m_effectiveSize = 0;
    }

    T* m_pBase;
    Size m_maxSize;
    Size m_size;
    Size m_effectiveSize;
    Size m_growBy;
};

// src: modding community
struct BSStreamHeader
{
    uint32_t version;
    char author[64];
    uint32_t userVersion;
    char processScript[64];
    char exportScript[64];
    char maxFilePath[256];
};

// src: reasoned name from the inline group storage
struct StreamObjectGroups
{
    uint32_t capacity;
    union
    {
        NiObjectGroup** heapGroups;
        NiObjectGroup* localGroups[4];
    };
    uint32_t size;
};

// src: reasoned name from the stream's object-to-link-ID map
class RegisteredObjectMap
{
    struct Entry
    {
        Entry* next;
        const NiObject* object;
        uint32_t linkID;
    };

    virtual ~RegisteredObjectMap();
    uint32_t bucketCount;
    Entry** buckets;
    uint32_t size;
};

typedef void (*PostProcessFunction)(NiStream&, NiObject*); // src: PC_PDB_2019
extern "C" NiArrayStorage<PostProcessFunction, uint16_t>* NiStream_ms_pkPostProcessFunctions;
extern "C" CRITICAL_SECTION NiStream_ms_kCleanupCriticalSection;

// src: PC_PDB_2019 layout for the stream's scrap arrays
struct LinkIDArray : BSScrapArrayAllocator, BSTArrayBase
{
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);

extern "C" __declspec(thread) LinkIDArray* pLinkIDAS;
extern "C" __declspec(thread) LinkIDArray* pLinkIDBlocksAS;

// src: PC_PDB_2019
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(NiBinaryStream* stream);
    virtual bool Load(char* data, uint64_t size);
    virtual bool Load(const char* filename);
    virtual bool Save(NiBinaryStream* stream);
    virtual bool Save(char*& data, uint64_t& size);
    virtual bool Save(const char* filename);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* object);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object);
    virtual void SaveLinkID(const NiObject* object);
    virtual bool LoadHeader();
    virtual void SaveHeader();

    void RemoveAllObjects();

protected:
    virtual bool LoadStream();
    virtual bool SaveStream();
    virtual void RegisterObjects();
    virtual void LoadTopLevelObjects();
    virtual void SaveTopLevelObjects();
    virtual bool LoadObject();
    virtual uint64_t PreSaveObjectSizeTable();
    virtual bool SaveObjectSizeTable(uint64_t position);
    virtual bool LoadObjectSizeTable();

    bool LoadRTTI();
    bool LoadFixedStringTable();
    void LoadObjectGroups();

    BSStreamHeader m_BSStreamHeader;
    StreamObjectGroups m_kGroups;
    uint32_t m_uiNifFileVersion;
    uint32_t m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiArrayStorage<NiPointer<NiObject>, uint32_t> m_kObjects;
    NiArrayStorage<uint32_t, uint32_t> m_kObjectSizes;
    NiArrayStorage<NiPointer<NiObject>, uint32_t> m_kTopObjects;
    NiArrayStorage<BSFixedString, uint32_t> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    uint32_t m_uiLinkIndex;
    uint32_t m_uiLinkBlockIndex;
    RegisteredObjectMap m_kRegisterMap;
    uint16_t m_usNiAVObjectFlags;
    uint16_t m_usNiTimeControllerFlags;
    uint16_t m_usNiPropertyFlags;
    uint16_t StreamFlags;
    uint32_t m_uiLoad;
    uint32_t m_uiLink;
    uint32_t m_uiPostLink;
    char m_acLastLoadedRTTI[260];
    uint32_t m_uiLastError;
    char m_acLastErrorMessage[260];
    char m_acFilePath[260];
};

// src: PC_PDB_2019 0x141bbad70
bool NiStream::LoadStream()
{
    LinkIDArray linkIDA;
    BSTArrayBase_ctor(&linkIDA);
    const BSTArrayAllocatorFunctor<BSScrapArrayAllocator> linkIDAllocator(&linkIDA);
    linkIDA.InitialReserve(linkIDAllocator, 64, sizeof(uint32_t));

    LinkIDArray linkIDBlocksA;
    BSTArrayBase_ctor(&linkIDBlocksA);
    const BSTArrayAllocatorFunctor<BSScrapArrayAllocator> linkIDBlocksAllocator(&linkIDBlocksA);
    linkIDBlocksA.InitialReserve(linkIDBlocksAllocator, 64, sizeof(uint32_t));
    pLinkIDAS = &linkIDA;
    pLinkIDBlocksAS = &linkIDBlocksA;

    bool loaded;
    if (LoadHeader())
    {
        m_uiLink = 0;
        m_uiPostLink = 0;
        m_uiLoad = 0;
        RemoveAllObjects();

        if (LoadRTTI() && LoadObjectSizeTable() && LoadFixedStringTable())
        {
            LoadObjectGroups();

            const uint32_t objectCount = m_kObjects.m_maxSize;
            for (; m_uiLoad < objectCount; ++m_uiLoad)
            {
                NiObject* object = m_kObjects.m_pBase[m_uiLoad];
                if (object)
                {
                    object->LoadBinary(*this);
                }
                else
                {
                    m_pkIstr->GetPosition();
                    m_pkIstr->Seek(m_kObjectSizes.m_pBase[m_uiLoad]);
                }
            }

            LoadTopLevelObjects();

            for (; m_uiLink < objectCount; ++m_uiLink)
            {
                NiObject* object = m_kObjects.m_pBase[m_uiLink];
                if (object)
                    object->LinkObject(*this);
            }

            for (; m_uiPostLink < objectCount; ++m_uiPostLink)
            {
                NiObject* object = m_kObjects.m_pBase[m_uiPostLink];
                if (object)
                    object->PostLinkObject(*this);
            }

            if (NiStream_ms_pkPostProcessFunctions->m_effectiveSize > 0)
            {
                for (uint32_t topIndex = 0; topIndex < m_kTopObjects.m_size; ++topIndex)
                {
                    NiObject* object = m_kTopObjects.m_pBase[topIndex];
                    if (object)
                    {
                        for (uint32_t callbackIndex = 0; callbackIndex < NiStream_ms_pkPostProcessFunctions->m_size; ++callbackIndex)
                        {
                            PostProcessFunction callback = NiStream_ms_pkPostProcessFunctions->m_pBase[callbackIndex];
                            if (callback)
                                callback(*this, object);
                        }
                    }
                }
            }

            EnterCriticalSection(&NiStream_ms_kCleanupCriticalSection);
            m_kObjects.RemoveAll();
            m_uiLinkIndex = m_uiLinkBlockIndex = 0;
            LeaveCriticalSection(&NiStream_ms_kCleanupCriticalSection);

            loaded = true;
        }
        else
        {
            loaded = false;
        }
    }
    else
    {
        loaded = false;
    }

    if (linkIDBlocksA.QBuffer())
    {
        linkIDBlocksA.Deallocate();
        linkIDBlocksA.size = 0;
    }
    BSTArrayBase_dtor(&linkIDBlocksA);

    if (linkIDA.QBuffer())
    {
        linkIDA.Deallocate();
        linkIDA.size = 0;
    }
    BSTArrayBase_dtor(&linkIDA);
    return loaded;
}
}   // namespace ns_NiStream_LoadStream
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
