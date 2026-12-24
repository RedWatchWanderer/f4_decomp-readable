// Functions of game/script/BGSGameScriptDelayFunctor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x1412d45e0
namespace ns_GameScript_DelayFunctor_dtor {
// The destructor of GameScript::DelayFunctor: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace GameScript {
// src: RTTI
class DelayFunctor {
public:
    virtual ~DelayFunctor();
};
}

GameScript::DelayFunctor::~DelayFunctor()
{
}
}   // namespace ns_GameScript_DelayFunctor_dtor

// @f4 0x1412d4600
namespace ns_GameScript_DelayFunctor_WantsRequeue {
// Always false (a trivial override).
bool GameScript_DelayFunctor_WantsRequeue()
{
    return false;
}
}   // namespace ns_GameScript_DelayFunctor_WantsRequeue

// @f4 0x1412d4610
namespace ns_GameScript_DelayFunctor_Save {
struct Cursor
{
    uint8_t  unk00[0x10];
    uint8_t* position; // 0x10
};

// A save buffer: writes go straight into memory when it has a cursor, otherwise through the virtual writer.
struct Buffer
{
    virtual void     unk00();
    virtual void     unk01();
    virtual void     unk02();
    virtual void     unk03();
    virtual void     unk04();
    virtual uint32_t WriteBytes(uint32_t size, const void* data); // slot 5

    uint32_t BSStorage_PrepareStreamBuffer(uint32_t size); // reserves room; nonzero on failure

    template <class T>
    __forceinline uint32_t Write(T value)
    {
        if (direct && cursor)
        {
            uint32_t error = BSStorage_PrepareStreamBuffer(sizeof(T));
            if (error)
            {
                return error;
            }
            Cursor* target = cursor;
            *reinterpret_cast<T*>(target->position) = value;
            target->position += sizeof(T);
            return 0;
        }
        return WriteBytes(sizeof(T), &value);
    }

    uint64_t          unk08;
    Cursor* cursor; // 0x10
    bool              direct; // 0x18
};

struct Object
{
    virtual void    unk00();
    virtual void    unk01();
    virtual void    unk02();
    virtual void    unk03();
    virtual uint8_t GetType();                        // slot 4
    virtual bool    SaveData(Buffer* buffer); // slot 5

    bool GameScript_DelayFunctor_Save(Buffer* buffer);

    uint32_t unk08;
    uint32_t id; // 0x0C
};

// Writes the object's type byte and id, then its own data.
bool Object::GameScript_DelayFunctor_Save(Buffer* buffer)
{
    uint8_t type = GetType();
    if (type < 0x1F && !buffer->Write(type) && !buffer->Write(id) && SaveData(buffer))
    {
        return true;
    }
    return false;
}
}   // namespace ns_GameScript_DelayFunctor_Save

// @f4 0x1412d4710
namespace ns_GameScript_DelayFunctor_LoadAndCreate {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t position);
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, unsigned char* destination) const;
};

class BSIntrusiveRefCounted
{
public:
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Detach(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    void reset()
    {
        T* old = pPtr;
        if (old) {
            pPtr = 0;
            RefCount::Detach(old);
        }
    }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

private:
    T* pPtr;
};

namespace GameScript
{
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~DelayFunctor();
        static bool LoadAndCreate(const BSStorage& aStorage, unsigned int aScriptSaveVersion,
            BSTSmartPointer<DelayFunctor>& arspNewFunctor, bool& arDataValid);

    private:
        bool Load(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool& arDataValid);
        unsigned int uiStackID;
    };

    class DelayFunctorFactory
    {
    public:
        virtual ~DelayFunctorFactory();
        virtual void Create(BSTSmartPointer<DelayFunctor>& arspNewFunctor) const;
    };
}

extern bool GameScript_bDelayFunctorFactoriesInitialized;
extern const GameScript::DelayFunctorFactory* GameScript_pDelayFunctorFactoriesA[31];

namespace GameScript
{
    // src: PC_PDB_2019 0x1412d4710
    bool DelayFunctor::LoadAndCreate(const BSStorage& aStorage, unsigned int aScriptSaveVersion,
        BSTSmartPointer<DelayFunctor>& arspNewFunctor, bool& arDataValid)
    {
        arspNewFunctor.reset();
        unsigned char type;
        bool loaded = false;
        if (aStorage.Read(sizeof(type), &type) == BSStorageDefs::kSuccess && type < 31) {
            const DelayFunctorFactory* factory = 0;
            const int index = type;
            if (!GameScript_bDelayFunctorFactoriesInitialized) {
                memset(GameScript_pDelayFunctorFactoriesA, 0, sizeof(GameScript_pDelayFunctorFactoriesA));
                GameScript_bDelayFunctorFactoriesInitialized = true;
            }
            if (index < 31) {
                factory = GameScript_pDelayFunctorFactoriesA[index];
            }
            loaded = factory != 0;
            if (loaded) {
                factory->Create(arspNewFunctor);
                if (arspNewFunctor) {
                    loaded = arspNewFunctor->Load(aStorage, aScriptSaveVersion, arDataValid);
                }
            }
        }
        return loaded && arspNewFunctor;
    }
}
}   // namespace ns_GameScript_DelayFunctor_LoadAndCreate

// @f4 0x1412d4820
namespace ns_GameScript_DelayFunctor_Load {
class Stream
{
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual int Read(uint32_t size, void* out);
};

class Object
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual bool Load(Stream* stream, uint32_t arg, void* extra);

    bool GameScript_DelayFunctor_Load(Stream* stream, uint32_t arg, void* extra);

    char pad08[4];
    uint32_t value;     // 0x0c
};

bool Object::GameScript_DelayFunctor_Load(Stream* stream, uint32_t arg, void* extra)
{
    uint32_t v;
    if (stream->Read(4, &v) == 0)
    {
        value = v;
        if (Load(stream, arg, extra))
            return true;
    }
    return false;
}
}   // namespace ns_GameScript_DelayFunctor_Load

// @f4 0x1412d48a0
namespace ns_GameScript_DelayFunctorFactory_dtor {
// The destructor of GameScript::DelayFunctorFactory: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace GameScript {
// src: RTTI
class DelayFunctorFactory {
public:
    virtual ~DelayFunctorFactory();
};
}

GameScript::DelayFunctorFactory::~DelayFunctorFactory()
{
}
}   // namespace ns_GameScript_DelayFunctorFactory_dtor

// @f4 0x1412d48c0
namespace ns_GameScript_DelayFunctorFactory_GetFactory {
extern "C" void* memset_2(void* dest, int value, size_t size);
extern "C" char GameScript_bDelayFunctorFactoriesInitialized;
extern "C" void* GameScript_pDelayFunctorFactoriesA;

extern "C" void* GameScript_DelayFunctorFactory_GetFactory(int index)
{
    if (GameScript_bDelayFunctorFactoriesInitialized == 0) {
        memset_2(&GameScript_pDelayFunctorFactoriesA, 0, 0xF8);
        GameScript_bDelayFunctorFactoriesInitialized = 1;
    }
    if (index < 0x1F) {
        return (&GameScript_pDelayFunctorFactoriesA)[index];
    }
    return nullptr;
}
}   // namespace ns_GameScript_DelayFunctorFactory_GetFactory

// @f4 0x1412d4920
namespace ns_GameScript_DelayFunctorFactory_RegisterFactory {
extern "C" void* memset_2(void* dest, int value, size_t count);
extern "C" char GameScript_bDelayFunctorFactoriesInitialized;
extern "C" char GameScript_pDelayFunctorFactoriesA;

extern "C" void GameScript_DelayFunctorFactory_RegisterFactory(int index, void* value)
{
    if (GameScript_bDelayFunctorFactoriesInitialized == 0) {
        memset_2(&GameScript_pDelayFunctorFactoriesA, 0, 0xF8);
        GameScript_bDelayFunctorFactoriesInitialized = 1;
    }
    if (index < 0x1F) {
        reinterpret_cast<void**>(&GameScript_pDelayFunctorFactoriesA)[index] = value;
    }
}
}   // namespace ns_GameScript_DelayFunctorFactory_RegisterFactory

// @f4 0x1412d4980
namespace ns_GameScript_DelayFunctorFactory_UnregisterFactory {
extern uint8_t GameScript_bDelayFunctorFactoriesInitialized;
extern void* GameScript_pDelayFunctorFactoriesA[31];

void GameScript_DelayFunctorFactory_UnregisterFactory(int index)
{
    if (!GameScript_bDelayFunctorFactoriesInitialized)
    {
        memset(GameScript_pDelayFunctorFactoriesA, 0, sizeof(GameScript_pDelayFunctorFactoriesA));
        GameScript_bDelayFunctorFactoriesInitialized = 1;
    }

    if (index < 0x1f)
        GameScript_pDelayFunctorFactoriesA[index] = 0;
}
}   // namespace ns_GameScript_DelayFunctorFactory_UnregisterFactory

// @f4 0x1412d49d0
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptDelayFunctor {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_BGSGameScriptDelayFunctor(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_BGSGameScriptDelayFunctor(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptDelayFunctor

// @f4 0x1412d4a40
namespace ns_GameScript_DelayFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVDelayFunctor@GameScript@@)
namespace GameScript {
    class DelayFunctor : public BSIntrusiveRefCounted {
    public:
        virtual ~DelayFunctor() {}
    };
}

// src: RTTI (slot 0 of GameScript::DelayFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GameScript::DelayFunctor* object, unsigned int flags)
{
    object->GameScript::DelayFunctor::~DelayFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_GameScript_DelayFunctor_scalar_deleting_dtor

// @f4 0x1412d4a90
namespace ns_GameScript_DelayFunctorFactory_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVDelayFunctorFactory@GameScript@@)
namespace GameScript {
    class DelayFunctorFactory {
    public:
        virtual ~DelayFunctorFactory() {}
    };
}

// src: RTTI (slot 0 of GameScript::DelayFunctorFactory's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GameScript::DelayFunctorFactory* object, unsigned int flags)
{
    object->GameScript::DelayFunctorFactory::~DelayFunctorFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_GameScript_DelayFunctorFactory_scalar_deleting_dtor

// @f4 0x1412d4af0
namespace ns_GameScript_InitializeFactories {
void memset_2(char*, uint32_t, uint32_t);
extern char GameScript_pDelayFunctorFactoriesA[];
extern uint8_t GameScript_bDelayFunctorFactoriesInitialized;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_InitializeFactories()
{
    uint8_t value1 = GameScript_bDelayFunctorFactoriesInitialized;
    if (value1 == 0) {
        memset_2(GameScript_pDelayFunctorFactoriesA, 0, 0xF8);
        GameScript_bDelayFunctorFactoriesInitialized = 1;
    }
}
}   // namespace ns_GameScript_InitializeFactories

// @f4 0x142ad24e0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDelayFunctor {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptDelayFunctor;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDelayFunctor();
int atexit_atonexit(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDelayFunctor()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptDelayFunctor, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDelayFunctor);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDelayFunctor

// @f4 0x142ad2510
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDelayFunctor {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptDelayFunctor[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDelayFunctor();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDelayFunctor()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptDelayFunctor, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDelayFunctor);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDelayFunctor

// @f4 0x142ad2540
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptDelayFunctor {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptDelayFunctor;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptDelayFunctor();
int atexit_atonexit(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int init_BSScript_Constants_sSelfVarNameC_BGSGameScriptDelayFunctor()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptDelayFunctor, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptDelayFunctor);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptDelayFunctor

// @f4 0x142ad2570
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptDelayFunctor {
struct BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptDelayFunctor;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptDelayFunctor();
int atexit_atonexit(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int init_BSScript_Constants_sStateVarNameC_BGSGameScriptDelayFunctor()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptDelayFunctor, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptDelayFunctor);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptDelayFunctor

// @f4 0x142ad25a0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDelayFunctor {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptDelayFunctor[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDelayFunctor();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDelayFunctor()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptDelayFunctor, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDelayFunctor);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDelayFunctor

// @f4 0x142bf6e90
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDelayFunctor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptDelayFunctor;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDelayFunctor() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptDelayFunctor); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDelayFunctor

// @f4 0x142bf6ea0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDelayFunctor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptDelayFunctor;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDelayFunctor() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptDelayFunctor); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDelayFunctor

// @f4 0x142bf6eb0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptDelayFunctor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptDelayFunctor;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptDelayFunctor() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptDelayFunctor); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptDelayFunctor

// @f4 0x142bf6ec0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptDelayFunctor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptDelayFunctor;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptDelayFunctor() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptDelayFunctor); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptDelayFunctor

// @f4 0x142bf6ed0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDelayFunctor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptDelayFunctor;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDelayFunctor() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptDelayFunctor); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDelayFunctor
