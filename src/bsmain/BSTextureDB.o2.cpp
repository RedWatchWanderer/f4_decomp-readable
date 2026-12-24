// Functions of bsmain/BSTextureDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiTransform.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "Setting.h"
#include <type_traits>

// @f4 0x141c95c20
namespace ns_BSTextureDB_DBTraits_IsReleasable {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x2c];
    Object3* m38; // +0x38
};

struct Object3
{
    uint8_t pad0[0x34];
    int m34; // +0x34
};

extern __declspec(thread) unsigned char BSTextureDB_bForceRelease;

bool BSTextureDB_DBTraits_IsReleasable(void* __formal, Object* arpTexture)
{
    if (BSTextureDB_bForceRelease == 0 && arpTexture->m0 != 0)
    {
        if (arpTexture->m0->m8 == 1)
        {
            if (!(arpTexture->m0->m38 != 0 && arpTexture->m0->m38->m34 != 1))
            {
                goto L_40;
            }
        }
        return false;
    }
    L_40: ;
    return true;
}
}   // namespace ns_BSTextureDB_DBTraits_IsReleasable

// @f4 0x141c95d10
namespace ns_BSTextureDB_NameContext_ctor {
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* BSTextureDB_NameContext_ctor(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apName, "textures\\");
	return apThis;
}
}   // namespace ns_BSTextureDB_NameContext_ctor

// @f4 0x141c95d50
namespace ns_BSTextureDB_NameContext_dtor {
// Does nothing (an empty override or callback).
void BSTextureDB_NameContext_dtor()
{
}
}   // namespace ns_BSTextureDB_NameContext_dtor

// @f4 0x141c95e90
namespace ns_BSTextureDB_KillSDM {
extern __declspec(thread) uint8_t BSTextureDB_bForceRelease;

// src: reasoned name from the thread-local allocation context override.
struct ScopedAllocationContext {
    uint32_t previous;

    void Enter(uint32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    void Leave()
    {
        etMemContextS_2 = previous;
    }
};

namespace BSResource {
    class IEntryDB;
    struct EntryBase;
    bool UnregisterDBExtension(uint32_t extensionID, IEntryDB*& database); // src: PC_PDB_2019 0x141b7d3d0

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* entry); // src: PC_PDB_2019 0x141b6e100
    };
}

// src: PC_PDB_2019 0x14036d3e0 for the type, reasoned names for the extension registrations.
namespace BSTextureDB {
    struct ExtensionRegistration {
        uint32_t baseID;
        uint32_t extensionID;
        uint32_t fallbackID;
    };

    struct TextureIDs {
        ExtensionRegistration dds;
        ExtensionRegistration tga;
        ExtensionRegistration bgsm;
    };

    void KillSDM();
}

// src: PC_PDB_2019 0x14036d3e0
template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

// src: reasoned names from entry queue and cache shutdown.
struct TextureEntryQueue {
    BSResource::EntryBase* head;
    BSResource::EntryBase* tail;
    uint64_t count;

    void BSResource_EntryQueue_Push_ModelLoader_5(BSResource::EntryBase* entry);
};

struct TextureEntryBucketQueue {
    enum { BucketCount = 64 };
    TextureEntryQueue queues[BucketCount];
    uint32_t current;

    TextureEntryQueue& BucketAtOffset(int32_t offset)
    {
        const uint32_t absoluteIndex = current + (BucketCount + offset);
        const uint32_t cycleStart = absoluteIndex & ~(BucketCount - 1u);
        return queues[absoluteIndex ^ cycleStart];
    }
};

struct TextureEntryStore;

struct ReleaseQueuedEntries {
    TextureEntryStore* store;
};

struct FindReleasableEntry {
    bool* found;
    BSResource::EntryBase** entry;
};

class _141c98c00_Lock {
public:
    void WithReadLock(void* callback);
};

void BSResource_EntryBucketQueue_Process_lambda_592d2cd0(TextureEntryBucketQueue* queue, ReleaseQueuedEntries* callback);

struct TextureEntryStore {
    std::aligned_storage<0x80, 8>::type entryPool;
    _141c98c00_Lock cacheLock;
    std::aligned_storage<0x22578, 8>::type cacheStorage;
    TextureEntryBucketQueue releaseQueue;
};

class TextureEntryDB {
public:
    virtual ~TextureEntryDB();
    virtual void Flush();

    std::aligned_storage<0xf8, 8>::type databaseState;
    TextureEntryStore store;

    void ReleaseEntry(BSResource::EntryBase* entry)
    {
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry)) {
            store.releaseQueue.BucketAtOffset(-1).BSResource_EntryQueue_Push_ModelLoader_5(entry);
        }
    }
};

class TextureDBSingletonOwner {
public:
    virtual ~TextureDBSingletonOwner();
};

extern TextureEntryDB* BSTSingletonSDMBase_pinstanceS_23;
extern TextureDBSingletonOwner* BSTextureDB_pNiTextureDB;
extern TextureDBSingletonOwner* ITextureDB_pHandler;

// src: PC_PDB_2019 0x141c95e90
void BSTextureDB::KillSDM()
{
    ScopedAllocationContext context;
    context.Enter(17);

    BSResource::IEntryDB* pDB;
    BSResource::UnregisterDBExtension(BSTSingletonImplicit<TextureIDs>::QInstance().bgsm.extensionID, pDB);
    BSResource::UnregisterDBExtension(BSTSingletonImplicit<TextureIDs>::QInstance().tga.extensionID, pDB);
    BSResource::UnregisterDBExtension(BSTSingletonImplicit<TextureIDs>::QInstance().dds.extensionID, pDB);

    BSTSingletonSDMBase_pinstanceS_23->Flush();
    TextureEntryDB* database = BSTSingletonSDMBase_pinstanceS_23;
    const uint8_t previousDrainMode = BSTextureDB_bForceRelease;
    BSTextureDB_bForceRelease = 1;
    TextureEntryStore* store = &database->store;
    TextureEntryBucketQueue* releaseQueue = &store->releaseQueue;
    ReleaseQueuedEntries drain = {store};
    size_t passes = TextureEntryBucketQueue::BucketCount;
    do {
        BSResource_EntryBucketQueue_Process_lambda_592d2cd0(releaseQueue, &drain);
    } while (--passes);
    BSTextureDB_bForceRelease = previousDrainMode;

    bool found;
    BSResource::EntryBase* entry;
    memset(&found, 0, sizeof(found));
    FindReleasableEntry finder = {&found, &entry};
    entry = nullptr;
    BSTSingletonSDMBase_pinstanceS_23->store.cacheLock.WithReadLock(&finder);
    if (entry) {
        BSTSingletonSDMBase_pinstanceS_23->ReleaseEntry(entry);
    }

    if (BSTSingletonSDMBase_pinstanceS_23) {
        BSTSingletonSDMBase_pinstanceS_23->~TextureEntryDB();
        BSTSingletonSDMBase_pinstanceS_23 = nullptr;
    }

    TextureDBSingletonOwner* owner = BSTextureDB_pNiTextureDB;
    if (owner == ITextureDB_pHandler && owner) {
        ITextureDB_pHandler = nullptr;
    }
    delete owner;

    context.Leave();
}
}   // namespace ns_BSTextureDB_KillSDM
