// Functions of Havok/behavior/behavior/generator/script/lua/hkbLuaBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419f8440
namespace ns_hkbLuaBase_callLua {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1419f8440; hkbLuaBase::LuaFileInfo layout from tools\pdb_types.py); no SDK source; string literals read from the game image

class hkaRaycastInterface;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbEventBase;
class hkbEventPayload;
class hkbEventQueue;
class hkbGeneratorOutput;
class hkbGeneratorOutputListener;
namespace hkbInternal {
    struct lua_State;
}
class hkbLuaBase;
class hkbNode;
class hkbNodeInternalStateInfo;
class hkbPhysicsInterface;
class hkbSharedEventQueue;
class hkbSpatialQueryInterface;
struct hkbSyncVariableSetup;
class hkbLuaBase
{
public:
    struct LuaFileInfo
    {
        hkStringPtr m_fileName;   // 0x0
        int m_lineNumber;   // 0x8
    };
    class LuaOptions;
    class LuaOptions
    {
    public:
        bool isValid() const;   // callee 0x1419f8330
        hkbInternal::lua_State * getLuaState() const;   // callee 0x1419f8370
        const char* m_script;   // 0x0
        const char* m_rootPath;   // 0x8
        const hkbContext* m_context;   // 0x10
        hkbGeneratorOutput* m_output;   // 0x18
        const hkbEvent* m_event;   // 0x20
        hkbSpatialQueryInterface* m_queryInterface;   // 0x28
        float m_timestep;   // 0x30
        int m_refId;   // 0x34
        unsigned int m_internalData;   // 0x38
        const char* m_callerName;   // 0x40
    };
    static int callLua(hkbLuaBase::LuaOptions const * options, bool createRef, bool * returnValue);   // the target
    static void changeLuaPath(hkbInternal::lua_State * L, char const * path);   // callee 0x1419f8980
    static void hklua_setglobal(hkbInternal::lua_State * L, char const * k);   // callee 0x1419f8a00
private:
    static hkBool hkBool_check(hkbInternal::lua_State * L, int i);   // callee 0x1419fbdf0
public:
    static int getFileInfoFromFunction(void * vL, char const * functionName, hkbLuaBase::LuaFileInfo & result);   // callee 0x141a02b90
};
class hkbContext
{
public:
    hkbCharacter* m_character;   // 0x0
    hkbBehaviorGraph* m_rootBehavior;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    const hkPointerMap<hkbNode const *,int,hkContainerHeapAllocator>* m_nodeToIndexMap;   // 0x18
    hkbEventQueue* m_eventQueue;   // 0x20
    hkbSharedEventQueue* m_sharedEventQueue;   // 0x28
    hkbGeneratorOutputListener* m_generatorOutputListener;   // 0x30
    hkbSyncVariableSetup* m_syncVariableSetup;   // 0x38
    hkBool m_eventTriggeredTransition;   // 0x40
    hkPointerMap<short,hkbNodeInternalStateInfo const *,hkContainerHeapAllocator>* m_nodeIdToInternalState;   // 0x48
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;   // 0x50
    hkbAttachmentManager* m_attachmentManager;   // 0x58
};
class hkbGeneratorOutput
{
public:
    struct Tracks;
    hkbGeneratorOutput::Tracks* m_tracks;   // 0x0
    bool m_deleteTracks;   // 0x8
};
class hkbEventBase
{
public:
    int m_id;   // 0x0
    hkbEventPayload* m_payload;   // 0x8
};
class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;   // 0x10
};
class hkaRaycastInterface
{
public:
    virtual ~hkaRaycastInterface();   // the vptr at 0 (declared only)
};
class hkbSpatialQueryInterface : public hkaRaycastInterface
{
public:
};
namespace hkString {
    int strCmp(char const * a, char const * b);   // callee 0x141654840
}
namespace hkbInternal {
    void lua_pushlightuserdata(hkbInternal::lua_State * s, void * p);   // callee 0x141a56110
    int lua_pcall(hkbInternal::lua_State * s, int nargs, int nresults, int errfunc);   // call site +0x162 (?lua_pcall@hkbInternal@@YAHPEAUlua_State@1@HHH@Z)
}
namespace hkString {
    char const * strStr(char const * haystack, char const * needle);   // callee 0x141654af0
}
namespace hkbInternal {
    int luaL_loadstring(hkbInternal::lua_State * s, char const * str);   // callee 0x141a0fe90
}
namespace hkbInternal {
    void lua_rawget(hkbInternal::lua_State * s, int index);   // callee 0x141a56460
}
namespace hkbInternal {
    void lua_rawgeti(hkbInternal::lua_State * s, int index, int n);   // callee 0x141a56490
}
namespace hkbInternal {
    char const * lua_pushvfstring(hkbInternal::lua_State * s, char const * fmt, char * argp);   // callee 0x141a033d0
}
namespace hkbInternal {
    char const * lua_tostring(hkbInternal::lua_State * s, int index);   // callee 0x141a56610
}
namespace hkbInternal {
    int lua_isboolean(hkbInternal::lua_State * s, int index);   // callee 0x141a55fe0
}
namespace hkbInternal {
    int lua_gettop(hkbInternal::lua_State * s);   // callee 0x141a55fc0
}
namespace hkbInternal {
    void lua_pop(hkbInternal::lua_State * s, int n);   // callee 0x141a560c0
}
extern "C" int hkbInternal_luaL_ref(hkbInternal::lua_State * s, int t);   // hkbInternal::luaL_ref (its decorated name ?luaL_ref@hkbInternal@@YAHPEAUlua_State@1@H@Z is not in the checker's symbol map, so the call binds by address)
extern "C" int hkError_messageWarning(int id, char const * description, char const * file, int line);   // hkError::messageAssert (its decorated name ?messageAssert@hkError@@SAHHPEBD0H@Z is not in the checker's symbol map, so the call binds by address)


int hkbLuaBase::callLua(const hkbLuaBase::LuaOptions* options, bool createRef, bool* returnValue)
{
    if (!options || !options->m_script || !options->m_rootPath || hkString::strCmp(options->m_script, "") == 0 || !options->isValid())
    {
        return -1;
    }
    hkbInternal::lua_State* L = options->getLuaState();
    changeLuaPath(L, options->m_rootPath);
    hkbInternal::lua_pushlightuserdata(L, (void*)options);
    hklua_setglobal(L, "hkbSelf");

    int ref = options->m_refId;
    if (ref == -1)
    {
        const char* script = options->m_script;
        hkStringPtr scriptStringWithReturn;
        if (returnValue && !hkString::strStr(script, "return"))
        {
            scriptStringWithReturn.printf("return %s", script);
            script = scriptStringWithReturn.cString();
        }
        hkbInternal::luaL_loadstring(L, script);
        if (createRef)
        {
            hkbInternal::lua_rawget(L, -1);
            ref = hkbInternal_luaL_ref(L, -10000);
        }
    }
    else
    {
        hkbInternal::lua_rawgeti(L, -10000, ref);
    }


    const int err = hkbInternal::lua_pcall(L, 0, returnValue != 0, 0);
    hkStringPtr msg;
    {

        if (err)
        {
            msg.printf("\t%s\n", hkbInternal::lua_tostring(L, -1));
            hkbInternal::lua_pop(L, 1);
        }
        else if (returnValue)
        {
            if (!hkbInternal::lua_isboolean(L, -1))
            {
                msg.printf("\tError: expecting boolean return value from conditional statement.\n");
                *returnValue = true;
            }
            else
            {
                *returnValue = hkBool_check(L, -1);
            }
            if (hkbInternal::lua_gettop(L))
            {
                hkbInternal::lua_pop(L, 1);
            }
        }
    }
    if (msg.cString())
    {
        hkStringBuf scriptFunction(options->m_script);
        hkStringBuf warningMessage;
        hkbLuaBase::LuaFileInfo fileInfo;
        scriptFunction.replace(" ", "", hkStringBuf::REPLACE_ALL);
        if (scriptFunction.endsWithCase("()"))
        {
            scriptFunction.chompEnd(2);
        }
        fileInfo.m_fileName.set("", -1);
        fileInfo.m_lineNumber = -1;
        const char* callerName = options->m_callerName ? options->m_callerName : "<unknown>";
        if (getFileInfoFromFunction(L, scriptFunction, fileInfo))
        {
            hkStringBuf fileName(fileInfo.m_fileName.cString());
            fileName.pathBasename();
            warningMessage.appendJoin("Warning in file ", fileName, "(", 0, 0, 0);
            warningMessage.appendPrintf("%d", fileInfo.m_lineNumber);
            warningMessage.appendJoin(") called from ", callerName, " : \n", msg, 0, 0);
        }
        else
        {
            warningMessage.appendJoin("Warning in script ", scriptFunction, " called from ", callerName, ": \n", msg);
        }
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << warningMessage.cString();
        hkError_messageWarning(0xabbab020, assertBuf, "Generator\\Script\\Lua\\hkbLuaBase.cpp", 666);
    }
    return ref;
}
}   // namespace ns_hkbLuaBase_callLua

// @f4 0x1419f99b0
namespace ns_hkbLuaBase_hklua_hkbPrint {
// src: PC_PDB_2019 0x1419f99b0 (hkbLuaBase::hklua_hkbPrint, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding for print(): converts every argument with the global tostring, joins them with tabs and reports the
// line through the Havok error/report stream.

namespace hkbInternal
{
    struct lua_State;

    int lua_gettop(lua_State* L);
    void lua_getglobal(lua_State* L, const char* name);
    void lua_rawget(lua_State* L, int index);
    const char* lua_tostring(lua_State* L, int index);
    void lua_pop(lua_State* L, int n);
}

// hkbInternal::lua_call (src: PC_PDB_2019), not bound in the shared symbol map.
void hkbInternal_lua_call(hkbInternal::lua_State* L, int numArgs, int numResults);

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok (hkContainerTempAllocator)
struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

// hkContainerTempAllocator::s_alloc.  src: Havok (vtable ??_7Allocator@hkContainerTempAllocator@@6B@)
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get()
{
    return hkContainerTempAllocator_s_alloc;
}

// src: Havok (hkStringBuf, an hkInplaceArray<char, 128, hkContainerTempAllocator>)
class hkStringBuf
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkStringBuf()
    {
        m_data = m_storage;
        m_capacityAndFlags = 128 | DONT_DEALLOCATE_FLAG;
        m_size = 1;
        m_storage[0] = 0;
    }

    ~hkStringBuf()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkContainerTempAllocator::get().bufFree(m_data, m_capacityAndFlags & CAPACITY_MASK);
        }
    }

    const char* cString() const { return m_data; }

    hkStringBuf& operator+=(const char* other);

    char* m_data;               // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0c
    char m_storage[128];        // 10
};

// src: Havok (hkOstream)
class hkOstream
{
public:
    virtual ~hkOstream();

    hkOstream& operator<<(const char* str);

    int m_memSizeAndRefCount;   // 08 hkReferencedObject
    void* m_writer;             // 10 hkRefPtr<hkStreamWriter>
};

// src: Havok (hkErrStream)
class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

// src: Havok (hkError)
class hkError
{
public:
    static int messageReport(int id, const char* description, const char* file, int line);
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbPrint(hkbInternal::lua_State* L);

    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
};

int hkbLuaBase::hklua_hkbPrint(hkbInternal::lua_State* L)
{
    int numArgs = hkbInternal::lua_gettop(L);
    hkbInternal::lua_getglobal(L, "tostring");

    hkStringBuf buf;
    for (int i = 1; i <= numArgs; i++)
    {
        hkbInternal::lua_rawget(L, -1);
        hkbInternal::lua_rawget(L, i);
        hkbInternal_lua_call(L, 1, 1);
        const char* s = hkbInternal::lua_tostring(L, -1);
        hklua_error(L, s != 0, "\"tostring\" must return a string to \"print\"");
        if (i > 1)
        {
            buf += "\t";
        }
        buf += s;
        hkbInternal::lua_pop(L, 1);
    }

    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << buf.cString();
        hkError::messageReport(-1, reportBuf, "Generator\\Script\\Lua\\hkbLuaBase.cpp", 2309);
    }
    return 0;
}
}   // namespace ns_hkbLuaBase_hklua_hkbPrint

// @f4 0x1419f9f30
namespace ns_hkbLuaBase_hklua_hkbLoadAnimationAssets {
namespace hkbInternal
{
struct lua_State;
const char* luaL_checklstring(lua_State* L, int narg, size_t* len);
int lua_gettop(lua_State* L);
}

class hkbCharacter;
template <typename V, typename Allocator> class hkStringMap;

class hkbProjectAssetManager
{
public:
    void loadAnimations(hkbCharacter& character, const hkArrayBase<const char*>* animationNames,
                        const hkStringMap<int, hkContainerHeapAllocator>* animationIndices,
                        const hkArrayBase<hkbCharacter*>* characters);
};

class hkbCharacter
{
public:
    char m_reserved[0xc8];
    hkbProjectAssetManager* m_assetManager;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static bool isGenerating(const LuaOptions* options);
    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const LuaOptions* options);
    static int hklua_hkbLoadAnimationAssets(hkbInternal::lua_State* L);
};

extern const char string_1710[];

// src: PC_PDB_2019 0x1419f9f30
int hkbLuaBase::hklua_hkbLoadAnimationAssets(hkbInternal::lua_State* L)
{
    hklua_error(L, !isGenerating(getOptions(L)), string_1710);

    int numArgs = hkbInternal::lua_gettop(L);
    hkLocalArray<const char*> assetsToLoad(numArgs == 0 ? 1 : numArgs);
    for (int i = 0; i < numArgs; i++)
    {
        assetsToLoad.pushBack(hkbInternal::luaL_checklstring(L, i + 1, 0));
    }

    const hkbCharacter* character = accessCharacter(L, getOptions(L));
    hkbProjectAssetManager* manager = character->m_assetManager;
    if (manager)
    {
        if (assetsToLoad.getSize() > 0)
            manager->loadAnimations(const_cast<hkbCharacter&>(*character), &assetsToLoad, 0, 0);
        else if (numArgs == 0)
            manager->loadAnimations(const_cast<hkbCharacter&>(*character), 0, 0, 0);
    }
    return 0;
}
}   // namespace ns_hkbLuaBase_hklua_hkbLoadAnimationAssets
