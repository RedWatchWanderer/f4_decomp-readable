// Functions of bsanimation/BShkbHkxDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1414a5e80
namespace ns_BShkbHkxDB_hkxDBData_LoadImpl {
namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();
    virtual unsigned int DoOpen() throw();
    virtual void DoClose() throw();

    void IncRef()
    {
        long count = flags;
        long previous;
        do {
            previous = count;
            count = _InterlockedCompareExchange(&flags, previous + 0x1000, previous);
        } while (count != previous);
    }

    void DecRef()
    {
        long count = flags;
        long previous;
        long next;
        do {
            previous = count;
            next = previous - 0x1000;
            count = _InterlockedCompareExchange(&flags, next, previous);
        } while (count != previous);

        if ((next & 0xfffff000) == 0) {
            delete this;
        }
    }

    void Open()
    {
        long previous;
        do {
            previous = flags;
        } while (_InterlockedCompareExchange(&flags, previous | 0xe, previous) != previous);
        DoOpen();
    }

    void Close()
    {
        long previous;
        do {
            previous = flags;
        } while (_InterlockedCompareExchange(&flags, previous & ~0xe, previous) != previous);
        DoClose();
    }

private:
    unsigned int totalSize;
    long flags;
};
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }

    template <class T>
    static void Release(T* object) { object->DecRef(); }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr) {
            RefManager::Acquire(pPtr);
        }
    }

    ~BSTSmartPointer()
    {
        if (pPtr) {
            RefManager::Release(pPtr);
        }
    }

    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;

class hkBool;
class hkSeekableStreamReader;

class hkStreamReader : public hkReferencedObject
{
public:
    virtual ~hkStreamReader() {}
    virtual hkBool isOk() const;
    virtual int read(void* buffer, int bytes);
};

class hkBufferedStreamReader : public hkStreamReader
{
public:
    hkBufferedStreamReader(hkStreamReader* stream, int bufferSize) throw(); // Q14: the constructor has no exception cleanup here.
    virtual ~hkBufferedStreamReader();

private:
    unsigned char bufferState[48];
};

class hkRootLevelContainer;
class hkTypeInfoRegistry;

class hkLoader : public hkReferencedObject
{
public:
    virtual hkRootLevelContainer* load(hkStreamReader*) throw(); // Q14: loading does not require an exception cleanup here.
    virtual void* load(const char*, const hkClass&);
    virtual void* load(hkStreamReader*, const hkClass&);
    virtual void* load(const char*, const hkClass&, hkTypeInfoRegistry*);
    virtual void* load(hkStreamReader*, const hkClass&, hkTypeInfoRegistry*);
    virtual hkRootLevelContainer* load(const char*);
    virtual hkRootLevelContainer* load(const void*, int);

private:
    void* resources;
    int numResources;
    int resourceCapacity;
};

class BSFixedString;

class BSAnimationDBData
{
public:
    virtual ~BSAnimationDBData();

protected:
    virtual const BSFixedString& GetDBDataTypeImpl() const = 0;
    virtual bool LoadImpl(const char*, StreamPtr&) = 0;
};

class BShkbHkxDB
{
    class StreamAdaptor : public hkStreamReader
    {
    public:
        explicit StreamAdaptor(const StreamPtr& stream) : stream(stream), position(0)
        {
            this->stream->Open();
        }

        virtual ~StreamAdaptor() { stream->Close(); }

        virtual hkBool isOk() const;
        virtual int read(void* buffer, int bytes);

    private:
        StreamPtr stream;
        uint64_t position;
    };

    class hkxDBData : public hkLoader, public BSAnimationDBData
    {
    protected:
        virtual bool LoadImpl(const char*, StreamPtr& arpStream);

        void Load(hkStreamReader& reader) { pContainer = load(&reader); }

    private:
        hkRootLevelContainer* pContainer;
    };
};

// src: PC_PDB_2019 0x1414a5e80
bool BShkbHkxDB::hkxDBData::LoadImpl(const char*, StreamPtr& arpStream)
{
    StreamAdaptor adaptor(arpStream);
    hkBufferedStreamReader reader(&adaptor, 0x400);
    Load(reader);
    return pContainer != 0;
}
}   // namespace ns_BShkbHkxDB_hkxDBData_LoadImpl

// @f4 0x1414a5fd0
namespace ns_BShkbHkxDB_DBTraits_Create {
// src: PC_PDB_2019 0x1414a5fd0
// BShkbHkxDB::DBTraits::Create — create a Havok animation database from a stream.

namespace BSResource {
class Stream {
public:
    virtual ~Stream() {}
};
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
};

struct BSFixedString {
    const char* pStr;
};

class BSAnimationDBData {
public:
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual bool Load(char const* apAssetName,
                      BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream) = 0;
};

class IBSTCreator {
public:
    virtual void reserved0() = 0;
    virtual BSAnimationDBData* Create() = 0;
    virtual void Destroy(BSAnimationDBData* apData) = 0;
};

extern const char* hkxDBDataName_BShkbHkxDB;   // BSFixedString hkxDBDataName
extern const char* ProjecthkxDBDataName_BShkbHkxDB;   // BSFixedString ProjecthkxDBDataName
extern __declspec(thread) uint32_t etMemContextS_2;
extern "C" void* BSTFactoryManager_GetFactory_BShkbHkxDB(void* apManager, const BSFixedString& arKey);
extern "C" void* BSTSingletonImplicit_QInstance_BShkbHkxDB();

struct BShkbHkxDB {
    struct DBTraits {
        class ArgsType {
        public:
            bool* pLoadedToken;
            BSFixedString DBDataType;
        };

        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream,
                           char const* apAssetName, ArgsType const& arArgs,
                           BSAnimationDBData*& arpResult, unsigned int& aruiFlags);
    };
};

void BShkbHkxDB::DBTraits::Create(
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream,
    char const* apAssetName, ArgsType const& arArgs,
    BSAnimationDBData*& arpResult, unsigned int& aruiFlags)
{
    const uint32_t isHkx = (arArgs.DBDataType.pStr == hkxDBDataName_BShkbHkxDB ||
                            arArgs.DBDataType.pStr == ProjecthkxDBDataName_BShkbHkxDB);

    // Scoped thread context: only the low byte of the selector is significant.
    struct ContextGuard {
        uint32_t old;
        ContextGuard(uint32_t v) : old(etMemContextS_2) { etMemContextS_2 = v; }
        ~ContextGuard() { etMemContextS_2 = old; }
    } guard((isHkx & 0xffu) ? 0x73 : 0x79);

    arpResult = NULL;

    IBSTCreator* pCreator = (IBSTCreator*)BSTFactoryManager_GetFactory_BShkbHkxDB(BSTSingletonImplicit_QInstance_BShkbHkxDB(), arArgs.DBDataType);
    if (pCreator) {
        BSAnimationDBData* pData = pCreator->Create();
        if (pData) {
            if (pData->Load(apAssetName, arpStream)) {
                arpResult = pData;
                aruiFlags = 0;
            } else {
                IBSTCreator* pCreator2 = (IBSTCreator*)BSTFactoryManager_GetFactory_BShkbHkxDB(BSTSingletonImplicit_QInstance_BShkbHkxDB(), arArgs.DBDataType);
                if (pCreator2) pCreator2->Destroy(pData);
            }
        }
    }

}
}   // namespace ns_BShkbHkxDB_DBTraits_Create

// @f4 0x1414a60f0
namespace ns_BShkbHkxDB_DBTraits_Destroy {
// src: PDB 1.10.155 (class BSFixedString operator==)
inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

namespace BSResource
{
    class Stream;
}

// src: PDB 1.10.155 (class template BSTSmartPointer and its policy argument, as LoadImpl spells them)
template <class T, template <class> class TPolicy>
class BSTSmartPointer;

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class BSAnimationDBData: the constructor, the destructor, GetDBDataType,
// GetDBDataTypeImpl and LoadImpl with its parameter)
class BSAnimationDBData
{
public:
    BSAnimationDBData();

    virtual ~BSAnimationDBData();
    virtual const BSFixedString& GetDBDataTypeImpl() const = 0;
    virtual bool LoadImpl(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&) = 0;

    const BSFixedString& GetDBDataType() const { return GetDBDataTypeImpl(); }
};

// src: PDB 1.10.155 (struct template IBSTCreator: the destructor and virtual slots 1 to 2, Destroy's parameter)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
    virtual void Destroy(const T* apCreatedObject) const = 0;
};

// src: PDB 1.10.155 (class template BSTSingletonImplicit: the instance accessor)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PDB 1.10.155 (class template BSTFactoryManager: the base, GetFactory and its parameter; the size, 0x328)
template <class TKey, class TCreator, int TCount, template <class> class TSingleton>
class BSTFactoryManager : public TSingleton<BSTFactoryManager<TKey, TCreator, TCount, TSingleton> >
{
public:
    const TCreator* GetFactory(const TKey& arName);

    unsigned char unknown000[0x328];
};

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerators the code sets)
enum MEM_CONTEXT
{
    MC_HAVOK_BEHAVIOR = 0x73,
    MC_ANIMATION_TEXT_DYNAMIC = 0x79
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS_2;
        etMemContextS_2 = memContext;
    }
    void Leave() { etMemContextS_2 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// hkxDBDataName and ProjecthkxDBDataName (src: PDB 1.10.155 for their names); the shared map does not name them
extern BSFixedString hkxDBDataName_BShkbHkxDB;
extern BSFixedString ProjecthkxDBDataName_BShkbHkxDB;

static inline bool IsHavokBehavior(const BSFixedString& arType)
{
    return arType == hkxDBDataName_BShkbHkxDB || arType == ProjecthkxDBDataName_BShkbHkxDB;
}

namespace BShkbHkxDB
{
    // src: PDB 1.10.155 (struct DBTraits and Destroy with its parameter arpData)
    struct DBTraits
    {
        static void Destroy(BSAnimationDBData*& arpData);
    };
}

// src: PC_PDB_2019 0x1414a60f0
void BShkbHkxDB::DBTraits::Destroy(BSAnimationDBData*& arpData)
{
    if (!arpData)
        return;

    const BSFixedString& arType = arpData->GetDBDataType();
    MEM_CONTEXT memContextValue = IsHavokBehavior(arType) ? MC_HAVOK_BEHAVIOR : MC_ANIMATION_TEXT_DYNAMIC;
    AutoMemContext memContext(memContextValue, true, __FILE__, __LINE__);

    BSAnimationDBData* pData = arpData;
    typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAnimationDBData>, 32, BSTSingletonImplicit> FactoryManager;
    const IBSTCreator<BSAnimationDBData>* pCreator =
        BSTSingletonImplicit<FactoryManager>::QInstance().GetFactory(arType);
    if (pCreator)
        pCreator->Destroy(pData);

    arpData = 0;
}
}   // namespace ns_BShkbHkxDB_DBTraits_Destroy

// @f4 0x1414a6340
namespace ns_BShkbHkxDB_ProjectDBData_dtor {
extern void BSTArrayBase_dtor(BSTArrayBase *),
    BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
extern void UniqueBehaviorServer_ReturnBehaviors(void *), BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Clear(void *, bool),
    BSTArray_Clear_BShkbHkxDB(void *, bool);
extern void BSTScatterTableBase_dtor_TESScriptFunctions_Console_2(void *), BSTScatterTableBase_dtor_BShkbHkxDB_2(void *), BSTScatterTableBase_dtor_BShkbHkxDB(void *);
class BSFixedString {
public:
  void *entry;
  ~BSFixedString();
};
struct StringArray : BSTArrayHeapAllocator, BSTArrayBase {
  ~StringArray() {
    BSFixedString *p = static_cast<BSFixedString *>(data);
    if (p) {
      if (size) {
        size_t n = size;
        do {
          p->~BSFixedString();
          ++p;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
struct HandleArray {
  BSTArrayHeapAllocator alloc;
  BSTArrayBase base;
  ~HandleArray() {
    BSTArray_Clear_BShkbHkxDB(this, true);
    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&alloc);
  }
};
struct UniqueBehaviors {
  char allocator[16];
  BSTArrayBase base;
  ~UniqueBehaviors() {
    BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Clear(this, true);
    BSTArrayBase_dtor(&base);
  }
};
struct StateMap {
  char policy[8], table[40];
  ~StateMap() { BSTScatterTableBase_dtor_BShkbHkxDB(table); }
};
struct NameMap {
  char policy[8], table[40];
  ~NameMap() { BSTScatterTableBase_dtor_BShkbHkxDB_2(table); }
};
struct EventSet {
  char policy[8], table[40];
  ~EventSet() { BSTScatterTableBase_dtor_TESScriptFunctions_Console_2(table); }
};
struct HkPtr {
  hkReferencedObject *ptr;
  ~HkPtr() {
    if (ptr)
      ptr->removeReference();
    ptr = 0;
  }
};
struct GlobalPtr {
  hkReferencedObject *ptr;
  ~GlobalPtr() {
    if (ptr)
      ptr->removeReference();
  }
};
class hkLoader {
public:
  virtual ~hkLoader();
  char resources[24];
};
class BSAnimationDBData {
public:
  virtual ~BSAnimationDBData() {}
  char state[8];
};
class BShkbHkxDB {
public:
  class hkxDBData : public hkLoader, public BSAnimationDBData {
  public:
    virtual ~hkxDBData() {}
  };
  class ProjectDBData : public hkxDBData {
  public:
    StateMap StateMachineTemplateMap;
    HandleArray HandleA;
    NameMap mNameToVariableID, mNameToEventID;
    StringArray EventNamesA, PossibleStatesA;
    EventSet SyncAnimEvents;
    unsigned __int64 Identifier;
    HkPtr spAnimationBindingSet, spCharacterPropertyIdMap;
    hkReferencedObject *phkbProjectData;
    volatile unsigned uiLoadedState;
    HkPtr spLockedSetup, spUnlockedSetup;
    GlobalPtr spGlobalTransitionData;
    UniqueBehaviors UniqueBehaviorA;
    bool bHasUserControlledClipGenerators;
    virtual ~ProjectDBData();
  };
};
// src: PC_PDB_2019 0x1414a6340
BShkbHkxDB::ProjectDBData::~ProjectDBData() {
  if (phkbProjectData)
    phkbProjectData->removeReference();
  UniqueBehaviorServer_ReturnBehaviors(&UniqueBehaviorA);
}
}   // namespace ns_BShkbHkxDB_ProjectDBData_dtor

// @f4 0x1414a6d10
namespace ns_BShkbHkxDB_Demand_BShkbHkxDB {
extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};

class BSAnimationDBData;

namespace BSResource {

enum ErrorCode {
    kSuccess = 0,
    kNotFound = 1
};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
    ID(const char* apName);
};

const char* PrepareName(char* apBuffer, unsigned int auiSize, const char* apName, const char* apExtension);

template <class TRAITS, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

template <class T, class ARGS>
class Entry;

template <class ENTRY, class DB>
class RHandleType {
public:
    RHandleType& operator=(ENTRY* apEntry);
    ENTRY* pEntry;
};

template <class DBTRAITS>
class EntryDB;

template <class TRAITS>
struct EntryDBBase {
};

}

namespace BShkbHkxDB {

struct DBTraits {
    class ArgsType {
    public:
        uint64_t uiData[2];
    };
};

typedef BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> > Traits;
typedef BSResource::Entry<BSAnimationDBData*, Traits::CArgs> EntryType;
typedef BSResource::EntryDB<DBTraits> DBType;
typedef BSResource::RHandleType<EntryType, DBType> HandleType;

}

namespace BSResource {

template <>
struct EntryDBBase<BShkbHkxDB::Traits> {
    friend class EntryDB<BShkbHkxDB::DBTraits>;
private:
    ErrorCode Demand(const char* apName, const ID& arID, BShkbHkxDB::HandleType& arResult, bool abAllowSearch, const BShkbHkxDB::DBTraits::ArgsType& arArgs);
    uint8_t pad[0x10];
};

template <>
class EntryDB<BShkbHkxDB::DBTraits> {
public:
    ErrorCode Demand(const char* apName, BShkbHkxDB::HandleType& arResult, bool abAllowSearch, const BShkbHkxDB::DBTraits::ArgsType& arArgs);
    ErrorCode DemandPrepared(const char* apName, const ID& arID, BShkbHkxDB::HandleType& arResult, bool abAllowSearch, const BShkbHkxDB::DBTraits::ArgsType& arArgs)
    {
        return Base.Demand(apName, arID, arResult, abAllowSearch, arArgs);
    }

    uint8_t pad[0x100];
    EntryDBBase<BShkbHkxDB::Traits> Base;   // 100
};

}

extern const char* sHkxDBNameContextPrefixS_uValue_str;
extern BShkbHkxDB::DBType* BSTSingletonSDMBase_pinstanceS;

namespace BShkbHkxDB {

struct NameContext {
    char buffer[0x104];
    const char* pName;
};

// src: PC_PDB_2019 0x1414a6d10
BSResource::ErrorCode Demand(char const* apNameText, HandleType& arResult, bool abAllowSearch, DBTraits::ArgsType const& arArgs)
{
     MemoryContextScope scope(0x73);
    BSResource::ErrorCode result = BSResource::kNotFound;
    if (apNameText && *apNameText) {
        NameContext ctx;
        const char* pName = ctx.pName = BSResource::PrepareName(ctx.buffer, 0x104, apNameText, sHkxDBNameContextPrefixS_uValue_str);
        DBType* pDB = BSTSingletonSDMBase_pinstanceS;
        result = pDB->DemandPrepared(pName, BSResource::ID(pName), arResult, abAllowSearch, arArgs);
        if (result == BSResource::kNotFound)
            result = BSTSingletonSDMBase_pinstanceS->Demand(apNameText, arResult, abAllowSearch, arArgs);
        if (result != BSResource::kSuccess)
            arResult = 0;
    }
    return result;

}

}
}   // namespace ns_BShkbHkxDB_Demand_BShkbHkxDB

// @f4 0x1414a6e40
namespace ns_BShkbHkxDB_Demand_BShkbHkxDB_2 {
class BSAnimationDBData;
namespace BShkbHkxDB
{
    struct DBTraits
    {
        // src: PC_PDB_2019 (BShkbHkxDB::DBTraits::ArgsType, 16 bytes)
        class ArgsType
        {
        public:
            bool* pLoadedToken;
            BSFixedString DBDataType;
        };
    };
}

namespace BSResource
{
    // Result of a resource request. // src: PC_PDB_2019 (enum name); the values are reasoned from the callers.
    enum ErrorCode
    {
        RC_OK = 0,
        RC_INVALID_ID = 1,
        RC_FAILED = 6
    };

    // A file name and extension, as two 32-bit keys. // src: PC_PDB_2019 (BSResource::FileID)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // A file and its directory. // src: PC_PDB_2019 (BSResource::ID, 12 bytes)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    struct EntryBase
    {
    };

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;

    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType& operator=(T_Entry* apEntry);

        T_Entry* pEntry;
    };

    typedef RHandleType<HkxEntry, EntryDB<BShkbHkxDB::DBTraits> > HkxHandle;
}

namespace BShkbHkxDB
{
    BSResource::ErrorCode Demand(const BSResource::ID& arID, BSResource::HkxHandle& arResult, bool abAllowSearch,
        const DBTraits::ArgsType& arArgs);
}

namespace BSResource
{
    template <class T_Traits>
    struct EntryDBBase
    {
    private:
        friend ErrorCode BShkbHkxDB::Demand(const ID&, HkxHandle&, bool, const BShkbHkxDB::DBTraits::ArgsType&);
        ErrorCode Demand(const char* apName, const ID& arID, HkxHandle& arResult, bool abAllowSearch,
            const BShkbHkxDB::DBTraits::ArgsType& arArgs);
    };

    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

// BSResource::EntryDB<BShkbHkxDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return BSTSingletonSDMBase_pinstanceS;
    }
}

// The thread's current memory context (the TLS slot AutoMemContext switches).
extern __declspec(thread) int etMemContextS_2;

enum MEM_CONTEXT
{
    MC_ANIMATION_DB = 115   // value from the game's code; name reasoned
};

// Switches the thread's memory context for its lifetime. // src: PC_PDB_2019 (AutoMemContext)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abPush, const char* apFile, int aiLine)
    {
        eOldContext = static_cast<MEM_CONTEXT>(etMemContextS_2);
        etMemContextS_2 = aeContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// src: PC_PDB_2019 0x1414a6e40
BSResource::ErrorCode BShkbHkxDB::Demand(const BSResource::ID& arID, BSResource::HkxHandle& arResult, bool abAllowSearch,
    const DBTraits::ArgsType& arArgs)
{
    AutoMemContext kContext(MC_ANIMATION_DB, true, 0, 0);
    BSResource::ErrorCode eResult = BSResource::RC_INVALID_ID;
    if (!((((unsigned __int64)arID.uiExt << 32) | arID.uiFile) == 0 && arID.uiDir == 0))
    {
        eResult = BSResource::EntryDB<DBTraits>::QInstance()->Demand(0, arID, arResult, abAllowSearch, arArgs);
        if (eResult != BSResource::RC_OK)
            arResult = 0;
    }
    return eResult;
}
}   // namespace ns_BShkbHkxDB_Demand_BShkbHkxDB_2

// @f4 0x1414a6fa0
namespace ns_BShkbHkxDB_QueuedHandles_dtor {
class QueuedFile
{
public:
    virtual ~QueuedFile();
    uint8_t pad08[0x58];
};

namespace BSResource
{
class IEntryDB
{
public:
    class PostFlushNotify
    {
    public:
        virtual ~PostFlushNotify();
    };
};
}

struct HandleArrayAllocator
{
    uint8_t pad00[0x38];
};

extern void BSTArrayBase_dtor(BSTArrayBase& arBase);

struct HandleArray
{
    uint8_t pad00[0x38];
    BSTArrayBase base;

    void BSTArray_Clear_TESScriptFunctions_Console_2(bool abFree);

    ~HandleArray()
    {
        BSTArray_Clear_TESScriptFunctions_Console_2(true);
        BSTArrayBase_dtor(base);
    }
};

namespace BShkbHkxDB
{

class QueuedHandles
    : public QueuedFile
    , public BSResource::IEntryDB::PostFlushNotify
{
public:
    uint8_t pad68[0x20];
    HandleArray Handles;

    virtual ~QueuedHandles();
};

// src: PC_PDB_2019 0x1414a6fa0
QueuedHandles::~QueuedHandles()
{
}

}
}   // namespace ns_BShkbHkxDB_QueuedHandles_dtor
