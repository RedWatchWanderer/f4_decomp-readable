// Functions of shared/tesforms/character/TESResponse in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140612680
namespace ns_TESResponse_GetSpeakerIdle {
// src: RTTI (class key)
class TESIdleForm;
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { lock.UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the speaker-idle hash table.  src: reasoned (key, value, next: 24 bytes)
struct SpeakerIdleEntry {
    const TESResponse* key;
    TESIdleForm* value;
    SpeakerIdleEntry* next;
};

// A hash table from response to speaker idle.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct SpeakerIdleMap {
    SpeakerIdleEntry* Find(const TESResponse* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        SpeakerIdleEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    SpeakerIdleEntry* sentinel;
    uint64_t pad20;
    SpeakerIdleEntry* entries;
};

// The speaker idle of each response.  src: reasoned (read by GetSpeakerIdle)
extern SpeakerIdleMap AllSpeakIdleMap;
// The lock of the speaker idle table.  src: reasoned (held while they are read)
extern BSReadWriteLock SpeakIdleMapLock;

// One line of dialogue.  src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse {
public:
    TESIdleForm* GetSpeakerIdle() const;
};

// The idle the speaker plays for this response, or none.  src: modding community (Buffout 4 PDB)
TESIdleForm* TESResponse::GetSpeakerIdle() const
{
    BSAutoReadLock locker(SpeakIdleMapLock);
    TESIdleForm* result = 0;
    SpeakerIdleEntry* entry = AllSpeakIdleMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_TESResponse_GetSpeakerIdle

// @f4 0x1406128a0
namespace ns_TESResponse_GetListenerIdle {
// src: RTTI (class key)
class TESIdleForm;
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { lock.UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the listener-idle hash table.  src: reasoned (key, value, next: 24 bytes)
struct ListenerIdleEntry {
    const TESResponse* key;
    TESIdleForm* value;
    ListenerIdleEntry* next;
};

// A hash table from response to listener idle.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ListenerIdleMap {
    ListenerIdleEntry* Find(const TESResponse* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ListenerIdleEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ListenerIdleEntry* sentinel;
    uint64_t pad20;
    ListenerIdleEntry* entries;
};

// The listener idle of each response.  src: reasoned (read by GetListenerIdle)
extern ListenerIdleMap AllListenIdleMap;
// The lock of the listener idle table.  src: reasoned (held while they are read)
extern BSReadWriteLock ListenIdleMapLock;

// One line of dialogue.  src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse {
public:
    TESIdleForm* GetListenerIdle() const;
};

// The idle the listener plays for this response, or none.  src: modding community (Buffout 4 PDB)
TESIdleForm* TESResponse::GetListenerIdle() const
{
    BSAutoReadLock locker(ListenIdleMapLock);
    TESIdleForm* result = 0;
    ListenerIdleEntry* entry = AllListenIdleMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_TESResponse_GetListenerIdle

// @f4 0x140612ac0
namespace ns_TESResponse_GetVoiceSound {
// src: RTTI (class key)
class BGSSoundDescriptorForm;
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { lock.UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the voice-sound hash table.  src: reasoned (key, value, next: 24 bytes)
struct VoiceSoundEntry {
    const TESResponse* key;
    BGSSoundDescriptorForm* value;
    VoiceSoundEntry* next;
};

// A hash table from response to voice sound.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct VoiceSoundMap {
    VoiceSoundEntry* Find(const TESResponse* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        VoiceSoundEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    VoiceSoundEntry* sentinel;
    uint64_t pad20;
    VoiceSoundEntry* entries;
};

// The voice sound of each response.  src: reasoned (read by GetVoiceSound)
extern VoiceSoundMap AllVoiceSoundMap;
// The lock of the voice sound table.  src: reasoned (held while they are read)
extern BSReadWriteLock VoiceSoundMapLock;

// One line of dialogue.  src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse {
public:
    BGSSoundDescriptorForm* GetVoiceSound() const;
};

// The sound played as this response's voice, or none.  src: modding community (Buffout 4 PDB)
BGSSoundDescriptorForm* TESResponse::GetVoiceSound() const
{
    BSAutoReadLock locker(VoiceSoundMapLock);
    BGSSoundDescriptorForm* result = 0;
    VoiceSoundEntry* entry = AllVoiceSoundMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_TESResponse_GetVoiceSound

// @f4 0x140612d40
namespace ns_TESResponse_GetCameraPath {
// src: RTTI (class key)
class BGSCameraPath;
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { lock.UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the camera-path hash table.  src: reasoned (key, value, next: 24 bytes)
struct CameraPathEntry {
    const TESResponse* key;
    BGSCameraPath* value;
    CameraPathEntry* next;
};

// A hash table from response to camera path.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct CameraPathMap {
    CameraPathEntry* Find(const TESResponse* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        CameraPathEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    CameraPathEntry* sentinel;
    uint64_t pad20;
    CameraPathEntry* entries;
};

// The camera path of each response.  src: reasoned (read by GetCameraPath)
extern CameraPathMap AllCameraPathMap;
// The lock of the camera path table.  src: reasoned (held while they are read)
extern BSReadWriteLock CameraPathMapLock;

// One line of dialogue.  src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse {
public:
    BGSCameraPath* GetCameraPath() const;
};

// The camera path used for this response, or none.  src: modding community (Buffout 4 PDB)
BGSCameraPath* TESResponse::GetCameraPath() const
{
    BSAutoReadLock locker(CameraPathMapLock);
    BGSCameraPath* result = 0;
    CameraPathEntry* entry = AllCameraPathMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_TESResponse_GetCameraPath

// @f4 0x140612f60
namespace ns_TESResponse_GetCameraTargetAlias {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { lock.UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the camera-target-alias hash table.  src: reasoned (key, value, next: 24 bytes)
struct CameraTargetAliasEntry {
    const TESResponse* key;
    uint32_t value;
    CameraTargetAliasEntry* next;
};

// A hash table from response to camera target alias.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct CameraTargetAliasMap {
    CameraTargetAliasEntry* Find(const TESResponse* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        CameraTargetAliasEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    CameraTargetAliasEntry* sentinel;
    uint64_t pad20;
    CameraTargetAliasEntry* entries;
};

// The camera target alias of each response.  src: reasoned (read by GetCameraTargetAlias)
extern CameraTargetAliasMap AllCamTargetMap;
// The lock of the camera target alias table.  src: reasoned (held while they are read)
extern BSReadWriteLock CamTargetMapLock;

// One line of dialogue.  src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse {
public:
    uint32_t GetCameraTargetAlias() const;
};

// The camera target alias of this response, or 0xFFFFFFFF when it has none.  src: modding community (Buffout 4 PDB)
uint32_t TESResponse::GetCameraTargetAlias() const
{
    BSAutoReadLock locker(CamTargetMapLock);
    uint32_t result = 0xFFFFFFFF;
    CameraTargetAliasEntry* entry = AllCamTargetMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_TESResponse_GetCameraTargetAlias

// @f4 0x140613180
namespace ns_TESResponse_GetCameraLocationAlias {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { lock.UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the camera-location-alias hash table.  src: reasoned (key, value, next: 24 bytes)
struct CameraLocationAliasEntry {
    const TESResponse* key;
    uint32_t value;
    CameraLocationAliasEntry* next;
};

// A hash table from response to camera location alias.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct CameraLocationAliasMap {
    CameraLocationAliasEntry* Find(const TESResponse* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        CameraLocationAliasEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    CameraLocationAliasEntry* sentinel;
    uint64_t pad20;
    CameraLocationAliasEntry* entries;
};

// The camera location alias of each response.  src: reasoned (read by GetCameraLocationAlias)
extern CameraLocationAliasMap AllCamLocMap;
// The lock of the camera location alias table.  src: reasoned (held while they are read)
extern BSReadWriteLock CamLocMapLock;

// One line of dialogue.  src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse {
public:
    uint32_t GetCameraLocationAlias() const;
};

// The camera location alias of this response, or 0xFFFFFFFF when it has none.  src: modding community (Buffout 4 PDB)
uint32_t TESResponse::GetCameraLocationAlias() const
{
    BSAutoReadLock locker(CamLocMapLock);
    uint32_t result = 0xFFFFFFFF;
    CameraLocationAliasEntry* entry = AllCamLocMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_TESResponse_GetCameraLocationAlias

// @f4 0x1406133a0
namespace ns_TESResponse_GetStopOnSceneEnd {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { lock.UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the stop-on-scene-end hash table.  src: reasoned (key, value, next: 24 bytes)
struct StopOnSceneEndEntry {
    const TESResponse* key;
    bool value;
    StopOnSceneEndEntry* next;
};

// A hash table from response to stop on scene end.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct StopOnSceneEndMap {
    StopOnSceneEndEntry* Find(const TESResponse* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        StopOnSceneEndEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    StopOnSceneEndEntry* sentinel;
    uint64_t pad20;
    StopOnSceneEndEntry* entries;
};

// The stop on scene end of each response.  src: reasoned (read by GetStopOnSceneEnd)
extern StopOnSceneEndMap AllStopOnSceneEndMap;
// The lock of the stop on scene end table.  src: reasoned (held while they are read)
extern BSReadWriteLock StopOnSceneEndMapLock;

// One line of dialogue.  src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse {
public:
    bool GetStopOnSceneEnd() const;
};

// The stop on scene end of this response.  src: modding community (Buffout 4 PDB)
bool TESResponse::GetStopOnSceneEnd() const
{
    BSAutoReadLock locker(StopOnSceneEndMapLock);
    bool result = false;
    StopOnSceneEndEntry* entry = AllStopOnSceneEndMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_TESResponse_GetStopOnSceneEnd

// @f4 0x140614600
namespace ns_TESFile_GetChunkDataStructStream_RESPONSE_DATA_FILE {

// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct VersionedBuffer
{
    VersionedBuffer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

struct SaveSource
{
    uint64_t unk000;
    uint64_t unk008;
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
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint16_t version;    // 2B0
    uint16_t unk2B2;
    uint32_t unk2B4;
    uint32_t dataSize;   // 2B8
};

bool TESFile_GetChunkData_void_u_int(SaveSource* a_source, void* a_data, uint32_t a_size);
void RESPONSE_DATA_FILE_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_RESPONSE_DATA_FILE(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_void_u_int(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        RESPONSE_DATA_FILE_LoadFrom(a_target, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_RESPONSE_DATA_FILE
