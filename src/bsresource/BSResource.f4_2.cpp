// Functions of bsresource/BSResource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <utility>

// @f4 0x141b7d350
namespace ns_BSResource_RegisterDBForExtension {
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

namespace BSResource {
class IEntryDB;
namespace Hash {
template <class T> struct HPol;
}
}

struct BSTScatterTableDefaultKVStorage;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int Capacity>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
};

template <class Traits> struct BSTScatterTableKernel {
    struct NoOpPreviousValueFunctor {};
};

template <class Traits> class BSTScatterTableBase {
protected:
    template <class PreviousValue>
    bool SetAtImpl(const typename Traits::KeyType& key, const typename Traits::ValueType& value,
                   PreviousValue& previousValue);
};

template <class Key, class Value, unsigned int Capacity, template <class> class Hash>
struct BSTStaticHashMapBase {
    template <class Entry> struct Allocator;
};

template <class Traits, class Key, class Value> class ExtensionMap : private BSTScatterTableBase<Traits> {
public:
    void SetAt(const Key& key, const Value& value)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        this->SetAtImpl(key, value, previousValue);
    }
};

namespace BSResource {
typedef BSTScatterTableDefaultKVStorage ExtensionStorage;
typedef BSTScatterTableEntry<unsigned int, IEntryDB*, ExtensionStorage> ExtensionEntry;
typedef BSTStaticHashMapBase<unsigned int, IEntryDB*, 128, Hash::HPol> ExtensionMapBase;
typedef BSTScatterTableTraits<unsigned int, IEntryDB*, ExtensionStorage, Hash::HPol<unsigned int>,
                              ExtensionMapBase::Allocator<ExtensionEntry>, 128> ExtensionTraits;

struct ResourceRegistry {
    unsigned int state;
    BSReadWriteLock extensionLock;
    unsigned char precedingState[12];
    ExtensionMap<ExtensionTraits, unsigned int, IEntryDB*> extensions;

    void RegisterDBForExtension(unsigned int extension, IEntryDB* database);
};

template <class LockType> struct BSAutoLockWriteLockPolicy {
    static void Lock(LockType& lock) { lock.LockForWrite(); }
    static void Unlock(LockType& lock) { lock.UnlockWrite(); }
};

inline void ResourceRegistry::RegisterDBForExtension(unsigned int extension, IEntryDB* database)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(extensionLock);
    extensions.SetAt(extension, database);
}

void RegisterDBForExtension(unsigned int extension, IEntryDB* database);
}

extern "C" BSResource::ResourceRegistry* BSTSingletonSDMBase_pinstanceS_340;

// src: PC_PDB_2019 0x141b7d350
void BSResource::RegisterDBForExtension(unsigned int extension, IEntryDB* database)
{
    BSTSingletonSDMBase_pinstanceS_340->RegisterDBForExtension(extension, database);
}
}   // namespace ns_BSResource_RegisterDBForExtension

// @f4 0x141b7d3f0
namespace ns_BSResource_GetStream {
struct Service;
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(Service* service);

// Holds the service for as long as it lives and gives it back afterwards.
struct ServiceHandle {
    ~ServiceHandle() { BSResource_SDirectory2_HandlePolicy_ReleaseReader(service); }

    Service* service;
};

ServiceHandle BSResource_SDirectory2_GetReader();

struct Request;
struct Reply;
bool BSResource_SDirectory2_Retrieve_BSResourceArchive2_2(Service* service, Request* request, Reply* reply);

// Runs the request through the service; returns 1 when the service did not handle it, 0 when it did.
uint32_t BSResource_GetStream(Request* request, Reply* reply)
{
    return !BSResource_SDirectory2_Retrieve_BSResourceArchive2_2(BSResource_SDirectory2_GetReader().service, request, reply);
}
}   // namespace ns_BSResource_GetStream

// @f4 0x141b7d4b0
namespace ns_BSResource_GetInfoAndLocation {
// src: RTTI (BSResource::Location; BSResource::(anonymous)::LocationTree, whose anonymous-namespace vtable can only be
// referenced as data here). Runs one request through a stack LocationTree rooted at the given location and the
// global root (BSTSingletonSDMBase_pinstanceS_338), using its slot-6 handler, then lets the Location part unmount if it was mounted.

struct LocationData;
extern LocationData* BSTSingletonSDMBase_pinstanceS_338;   // global root location

typedef uint32_t (*LocationTreeHandler)(void* tree, void* a, void* b, void* c);
typedef void (*LocationUnmount)(void* location);

extern const void* const BSResource_LocationTree_vftable[];   // ??_7LocationTree@?A0xf274e698@BSResource@@6B@
extern const void* const BSResource_Location_vftable[];   // ??_7Location@BSResource@@6B@

struct LocationTree141b7d4b0
{
    LocationTree141b7d4b0(LocationData* parent)
        : vtable(BSResource_LocationTree_vftable), mounted(false), parent(parent), root(BSTSingletonSDMBase_pinstanceS_338) {}
    ~LocationTree141b7d4b0() throw()
    {
        vtable = BSResource_Location_vftable;
        if (mounted)
            Unmount();
    }

    void Unmount() throw() { ((LocationUnmount)BSResource_Location_vftable[2])(this); }
    uint32_t Handle(void* a, void* b, void* c) throw() { return ((LocationTreeHandler)BSResource_LocationTree_vftable[6])(this, a, b, c); }

    const void* const* vtable;       // 00
    bool mounted;                    // 08
    LocationData* parent;   // 10
    LocationData* root;     // 18
};

uint32_t BSResource_GetInfoAndLocation(void* a, void* b, void* c, LocationData* parent)
{
    LocationTree141b7d4b0 tree(parent);
    return tree.Handle(a, b, c);
}
}   // namespace ns_BSResource_GetInfoAndLocation

// @f4 0x141b7d520
namespace ns_BSResource_RescanFor {

template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
    T& operator*() const { return *pPtr; }
    ~BSTSmartPointer() { Policy<T>::ReleaseReader(pPtr); }
};

namespace BSResource {
    // Field names of the resource ID and the file metadata are inferred.
    enum ErrorCode { kNone = 0 };
    struct ID {
        explicit ID(const char*);
        uint32_t uiFile, uiExtension, uiDirectory;
    };
    struct Timestamp {
        uint32_t low;
        uint32_t high;
    };
    struct Info {
        Timestamp creationTime;
        Timestamp modificationTime;
        uint64_t fileSize;
        Info() : creationTime(), modificationTime() {}
    };
    namespace SDirectory2 {
        class Cursor;
        struct HandlePolicy {
            static void ReleaseReader(Cursor*);
        };
        template<class T> struct ReaderHandlePolicy : HandlePolicy {};
        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();
        bool Exists(Cursor&, const ID&);
    }

    class Location;
    class Stream;
    class AsyncStream;
    class LocationTraverser {
    public:
        virtual ~LocationTraverser() {}
        virtual void ProcessName(const char*, Location&) = 0;
    };
    class Location {
    public:
        bool bMounted;
        Location() : bMounted(false) {}
        virtual ~Location() { Unmount(); }
        void Unmount() { if (bMounted) DoUnmount(); }
        ErrorCode GetInfo(const char* path, Info& info, LocationTraverser* scan) {
            return DoGetInfo(path, info, scan);
        }
        virtual ErrorCode DoMount();
        virtual void DoUnmount();
        virtual ErrorCode DoCreateStream(const char*, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>&, Location*&, bool, LocationTraverser*);
        virtual ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>&, Location*&, bool, LocationTraverser*);
        virtual ErrorCode DoTraversePrefix(const char*, LocationTraverser&);
        virtual ErrorCode DoGetInfo(const char*, Info&, LocationTraverser*);
        virtual ErrorCode DoGetInfo(const char*, Info&, Location*&);
    };
    namespace {
        class LocationTree : public Location {
        public:
            Location* start;
            Location* root; // inferred from the resource singleton
            explicit LocationTree(Location* aRoot) : root(aRoot) {}
            virtual ErrorCode DoGetInfo(const char*, Info&, LocationTraverser*);
        };
        class RegisterFoundStreamTraverser : public LocationTraverser {
        public:
            const ID& key;
            RegisterFoundStreamTraverser(const ID& aKey) : key(aKey) {}
            virtual void ProcessName(const char*, Location&);
        };
    }
}
extern BSResource::Location* BSTSingletonSDMBase_pinstanceS_338;
namespace BSResource {
    // src: PC_PDB_2019 0x141b7d520
    ErrorCode RescanFor(const char* apNameText, Location* apOptionalStart, bool abForceLooseScan)
    {
        ID id(apNameText);
        if (abForceLooseScan || !SDirectory2::Exists(*SDirectory2::GetReader(), id)) {
            Info scratch;
            LocationTree locs(BSTSingletonSDMBase_pinstanceS_338);
            scratch.fileSize = 0; // Q14: split the scratch and tree initializations, preserving store order.
            locs.start = apOptionalStart;
            RegisterFoundStreamTraverser traverser(id);
            return locs.GetInfo(apNameText, scratch, &traverser);
        }
        return kNone;
    }
}
}   // namespace ns_BSResource_RescanFor

// @f4 0x141b7d750
namespace ns_BSResource_ReplicateAt {
class BSFixedString {
public:
    const char* QString() const;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(BSTSmartPointer&& rhs) : pPtr(rhs.pPtr) { rhs.pPtr = nullptr; }
    ~BSTSmartPointer() { Policy::Release(pPtr); }
    T& operator*() const { return *pPtr; }
private:
    T* pPtr;
};

namespace BSResource {
enum ErrorCode { kNone, kNotFound }; // Names inferred from results.
struct FileID {
    unsigned int fileHash, extension; // Names inferred from path hashing.
};
struct ID : FileID {
    explicit ID(const char*);
    unsigned int uiDir;
};
struct Info {
    Info() : ModifyTime(), CreateTime(), uiFileSize(0) {}
    FILETIME ModifyTime, CreateTime;
    uint64_t uiFileSize;
};
class Location;
class LocationTraverser {
public:
    virtual ~LocationTraverser() {}
    virtual void Visit(const char*, Location&) = 0; // Name inferred from callback use.
};
class Stream;
class AsyncStream;
class Location {
public:
    Location() : bMounted(false) {}
    virtual ~Location() { if (bMounted) Unmount(); }
    void Unmount() { DoUnmount(); }
    ErrorCode GetInfo(const char* path, Info& info, LocationTraverser* traverser) {
        return DoGetInfo(path, info, traverser);
    }
    virtual ErrorCode DoMount();
    virtual void DoUnmount();
    virtual ErrorCode DoCreateStream(const char*, BSTSmartPointer<Stream>&, Location*&, bool, LocationTraverser*);
    virtual ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<AsyncStream>&, Location*&, bool, LocationTraverser*);
    virtual ErrorCode DoTraversePrefix(const char*, LocationTraverser&);
    virtual ErrorCode DoGetInfo(const char*, Info&, LocationTraverser*);
    virtual ErrorCode DoGetInfo(const char*, Info&, Location*&);
    bool bMounted;
};

namespace SDirectory2 {
class Cursor;
class HandlePolicy {
public:
    static void ReleaseWriter(Cursor*);
};
struct WriterHandlePolicy {
    static void Release(Cursor* cursor) { HandlePolicy::ReleaseWriter(cursor); }
};
typedef BSTSmartPointer<Cursor, WriterHandlePolicy> Writer;
Writer GetWriter();
bool Exists(Cursor&, const ID&);
void ReplicateTo(const Writer&, const ID&);
void Register(const Writer&, const ID&, const char*, Location*);
}

extern Location* BSTSingletonSDMBase_pinstanceS_338; // pinstanceS
}
extern "C" const void* const BSResource_LocationTree_vftable[];
namespace BSResource {
struct LocationTree : Location {
    LocationTree(Location* start) : pStart(start) { *reinterpret_cast<const void* const**>(this) = BSResource_LocationTree_vftable; pFallback = BSTSingletonSDMBase_pinstanceS_338; }

    Location* pStart;
    Location* pFallback;
};


// src: PC_PDB_2019 0x141b7d750
ErrorCode ReplicateAt(const BSFixedString& aSourceNameText, const ID& aTargetNameID,
                      bool abRescanIfMissing, Location* apOptionalStart)
{
    ID id(aSourceNameText.QString());
    SDirectory2::Writer hw = SDirectory2::GetWriter();
    ErrorCode result = kNotFound;
    if (SDirectory2::Exists(*hw, id)) {
        SDirectory2::ReplicateTo(hw, aTargetNameID);
        result = kNone;
    } else if (abRescanIfMissing) {
        Info scratch;
        LocationTree locs(apOptionalStart);
        struct ReplicateFoundFunctor : LocationTraverser {
            ReplicateFoundFunctor(const ID& source, const ID& target, SDirectory2::Writer& hw)
                : source(source), target(target), writer(std::move(hw)) {}
            virtual void Visit(const char* path, Location& location) {
                SDirectory2::Register(writer, source, path, &location);
                SDirectory2::ReplicateTo(writer, target);
            }
            const ID& source;
            const ID& target;
            SDirectory2::Writer writer;
        } functor(id, aTargetNameID, hw);
        result = locs.GetInfo(aSourceNameText.QString(), scratch, &functor);
    }
    return result;
}
}
}   // namespace ns_BSResource_ReplicateAt
