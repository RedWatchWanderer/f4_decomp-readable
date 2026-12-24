// Functions of Havok/behavior/behavior/generator/script/lua/hkbLuaBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419fa140
namespace ns_hkbLuaBase_hklua_hkbUnloadAnimationAssets {
namespace hkbInternal
{
struct lua_State;
const char* luaL_checklstring(lua_State* L, int narg, size_t* len);
int lua_gettop(lua_State* L);
}

class hkbCharacter;
class hkbProjectAssetManager
{
public:
    void unloadAnimations(hkbCharacter& character, const hkArrayBase<const char*>* animationNames,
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
    static int hklua_hkbUnloadAnimationAssets(hkbInternal::lua_State* L);
};

extern const char string_1711[];

// src: PC_PDB_2019 0x1419fa140
int hkbLuaBase::hklua_hkbUnloadAnimationAssets(hkbInternal::lua_State* L)
{
    hklua_error(L, !isGenerating(getOptions(L)), string_1711);

    int numArgs = hkbInternal::lua_gettop(L);
    hkLocalArray<const char*> assetsToUnload(numArgs == 0 ? 1 : numArgs);
    for (int i = 0; i < numArgs; i++)
    {
        assetsToUnload.pushBack(hkbInternal::luaL_checklstring(L, i + 1, 0));
    }

    const hkbCharacter* character = accessCharacter(L, getOptions(L));
    hkbProjectAssetManager* manager = character->m_assetManager;
    if (manager)
    {
        if (assetsToUnload.getSize() > 0)
            manager->unloadAnimations(const_cast<hkbCharacter&>(*character), &assetsToUnload, 0);
        else if (numArgs == 0)
            manager->unloadAnimations(const_cast<hkbCharacter&>(*character), 0, 0);
    }
    return 0;
}
}   // namespace ns_hkbLuaBase_hklua_hkbUnloadAnimationAssets

// @f4 0x1419fa350
namespace ns_hkbLuaBase_hklua_hkbAssignLineDockingTarget {
// Assigns a line docking target built from two Lua vectors to the character's docking driver.
// hkbLuaBase::hklua_hkbAssignLineDockingTarget  // src: PC_PDB_2019 0x1419fa350

namespace hkbInternal {
struct lua_State;
}

struct Vec4 {
    __m128 m_quad;
    Vec4& operator=(const Vec4& other)
    {
        m_quad = other.m_quad;
        return *this;
    }
};

struct Quat {
    Vec4 m_vec;
    Quat& operator=(const Quat& other)
    {
        m_vec = other.m_vec;
        return *this;
    }
};

struct Transform {
    Vec4 m_translation;
    Quat m_rotation;
    Vec4 m_scale;
};

struct hkbDockingDriver;
struct hkbDockingTarget;

struct DriverRef {
    hkbDockingDriver* m_pntr;
    operator bool() const { return m_pntr != nullptr; }
};

struct __declspec(align(16)) hkbCharacter {
    char reserved[0x68];
    DriverRef m_dockingDriver;
};

struct hkbDockingTarget : hkReferencedObject {
};

struct hkBoolValue {
    char m_bool;
};

struct hkbLineDockingTarget : hkbDockingTarget {
    hkBoolValue m_active;
    hkBoolValue m_constrainRotation;
    float m_lineParam;
    Transform m_endPointA;
    Transform m_endPointB;

    hkbLineDockingTarget();
};

struct hkbDockingDriver {
    char reserved[0x10];
    hkbDockingTarget* m_dockingTarget;
};

extern const char string_1712[];

extern Vec4* hkbLuaBase_hkVector4_check(hkbInternal::lua_State* L, int index);
extern Quat* hkbLuaBase_hkQuaternion_check(hkbInternal::lua_State* L, int index);
extern int hkbInternal_lua_gettop(hkbInternal::lua_State* L);
extern const void* hkbLuaBase_getOptions(hkbInternal::lua_State* L);
extern const void* hkbLuaBase_accessContext(hkbInternal::lua_State* L, const void* options);
extern const hkbCharacter* hkbLuaBase_accessCharacter_hkbInternal_lua_State_hkbContext(hkbInternal::lua_State* L, const void* behavior);
extern int hkbLuaBase_hklua_error(hkbInternal::lua_State* L, bool condition, const char* message, ...); // hklua_error is variadic

int hkbLuaBase_hklua_hkbAssignLineDockingTarget(hkbInternal::lua_State* L)
{
    Vec4* pointA = hkbLuaBase_hkVector4_check(L, 1);
    Vec4* pointB = hkbLuaBase_hkVector4_check(L, 2);

    hkbLineDockingTarget* target = new hkbLineDockingTarget;
    target->m_endPointA.m_translation = *pointA;
    target->m_endPointB.m_translation = *pointB;
    target->m_constrainRotation.m_bool = 0;

    if (hkbInternal_lua_gettop(L) == 3)
    {
        Quat* rotation = hkbLuaBase_hkQuaternion_check(L, 3);
        target->m_endPointA.m_rotation = *rotation;
        target->m_endPointB.m_rotation = *rotation;
        target->m_constrainRotation.m_bool = 1;
    }

    const void* options = hkbLuaBase_getOptions(L);
    const void* behavior = hkbLuaBase_accessContext(L, options);
    const hkbCharacter* character = hkbLuaBase_accessCharacter_hkbInternal_lua_State_hkbContext(L, behavior);
    hkbLuaBase_hklua_error(L, character->m_dockingDriver.m_pntr != nullptr, string_1712);

    hkbDockingDriver* driver = character->m_dockingDriver.m_pntr;
    target->addReference();

    hkbDockingTarget* previous = driver->m_dockingTarget;
    if (previous != nullptr)
        previous->removeReference();

    driver->m_dockingTarget = target;
    target->removeReference();
    return 0;
}
}   // namespace ns_hkbLuaBase_hklua_hkbAssignLineDockingTarget

// @f4 0x1419fa4f0
namespace ns_hkbLuaBase_hklua_hkbAssignPlaneDockingTarget {
namespace hkbInternal
{
struct lua_State;
}

class hkbContext;

class hkbDockingTarget : public hkReferencedObject
{
};

class hkbPlaneDockingTarget : public hkbDockingTarget
{
public:
    hkbPlaneDockingTarget(const hkVector4f& plane);

    hkVector4f m_plane;
    hkVector4f m_reserved;
};

class hkbDockingDriver : public hkReferencedObject
{
public:
    hkRefPtr<hkbDockingTarget> m_dockingTarget;
};

class hkbCharacter
{
public:
    char m_reserved[0x68];
    hkbDockingDriver* m_dockingDriver;
};

class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const hkbContext* context);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hklua_hkbAssignPlaneDockingTarget(hkbInternal::lua_State* L);
};

const hkbContext* hkbLuaBase_accessContext(hkbInternal::lua_State* L, const hkbLuaBase::LuaOptions* options);

extern const char string_1712[];

// src: PC_PDB_2019 0x1419fa4f0
int hkbLuaBase::hklua_hkbAssignPlaneDockingTarget(hkbInternal::lua_State* L)
{
    hkVector4f& plane = hkVector4_check(L, 1);
    hkbPlaneDockingTarget* target = new hkbPlaneDockingTarget(plane);
    const hkbCharacter* character = accessCharacter(L, hkbLuaBase_accessContext(L, getOptions(L)));
    hklua_error(L, character->m_dockingDriver != 0, string_1712);
    hkbDockingDriver* driver = character->m_dockingDriver;
    driver->m_dockingTarget = target;
    target->removeReference();
    return 0;
}
}   // namespace ns_hkbLuaBase_hklua_hkbAssignPlaneDockingTarget

// @f4 0x1419fa740
namespace ns_hkbLuaBase_loadFile {
extern char string_1695[];
extern char string_1696[];
extern char string_1698[];

struct LuaOptions
{
    void* m0;
    const char* path;
};

struct Ostream
{
    void* a;
    void* b;
    void* c;
    void* d;
};

void hkError_messageWarning(uint32_t a1, uint64_t a2, uint64_t a3, uint32_t a4);
void* hkErrStream_ctor(void* ostr, void* buf, int bufSize);
void hkErrStream_dtor(void* ostr);
void* hkOstream_operator_shl_hkOStream_2(void* os, const char* text);
void* hkOstream_operator_shl_hkStringBuf(void* os, void* str);
void hkbProjectAssetManager_getFullNormalizedPath(const char* basePath, const char* filename, void* outPath);
void hkbLuaBase_changeLuaPath(void* state, const char* path);
void hkbLuaBase_hklua_setglobal(void* state, const char* name);
void* hkbLuaBase_convertToLuaState(void* vL);
int hkbInternal_lua_pcall(void* state, int nargs, int nresults, int errfunc);
int hkbInternal_luaL_loadfile(void* state, const char* filename);
int hkbInternal_lua_gettop(void* state);
void hkbInternal_lua_pop(void* state, int n);
void hkbInternal_lua_pushlightuserdata(void* state, const void* p);
char* hkbInternal_lua_tostring(void* state, int index);

int hkbLuaBase_loadFile(void* vL, const LuaOptions* options, const char* filename)
{
    void* luaState = hkbLuaBase_convertToLuaState(vL);
    hkStringBuf finalPath;
    hkbProjectAssetManager_getFullNormalizedPath(options->path, filename, &finalPath);
    hkbLuaBase_changeLuaPath(luaState, options->path);
    hkbInternal_lua_pushlightuserdata(luaState, options);
    hkbLuaBase_hklua_setglobal(luaState, "hkbSelf");
    if (hkbInternal_luaL_loadfile(luaState, finalPath.cString()) != 0)
    {
        const char* errString = hkbInternal_lua_tostring(luaState, -1);
        Ostream ostr;
        char assertBuf[0x200];
        hkErrStream_ctor(&ostr, assertBuf, 0x200);
        void* os = hkOstream_operator_shl_hkOStream_2(&ostr, string_1695);
        os = hkOstream_operator_shl_hkStringBuf(os, &finalPath);
        os = hkOstream_operator_shl_hkOStream_2(os, string_1696);
        hkOstream_operator_shl_hkOStream_2(os, errString);
        hkError_messageWarning(0xabbafe79, (uint64_t)assertBuf, (uint64_t)"Generator\\Script\\Lua\\hkbLuaBase.cpp", 426);
        hkErrStream_dtor(&ostr);
        hkbInternal_lua_pop(luaState, 1);
    }
    else
    {
        if (hkbInternal_lua_pcall(luaState, 0, -1, 0) != 0)
        {
            const char* errString = hkbInternal_lua_tostring(luaState, -1);
            Ostream ostr;
            char assertBuf[0x200];
            hkErrStream_ctor(&ostr, assertBuf, 0x200);
            void* os = hkOstream_operator_shl_hkOStream_2(&ostr, string_1698);
            os = hkOstream_operator_shl_hkStringBuf(os, &finalPath);
            os = hkOstream_operator_shl_hkOStream_2(os, string_1696);
            hkOstream_operator_shl_hkOStream_2(os, errString);
            hkError_messageWarning(0xabbafe79, (uint64_t)assertBuf, (uint64_t)"Generator\\Script\\Lua\\hkbLuaBase.cpp", 434);
            hkErrStream_dtor(&ostr);
            hkbInternal_lua_pop(luaState, 1);
            return hkbInternal_lua_gettop(luaState);
        }
    }
    return hkbInternal_lua_gettop(luaState);
}
}   // namespace ns_hkbLuaBase_loadFile

// @f4 0x1419fa930
namespace ns_hkbLuaBase_loadFileContents {
// src: PC_PDB_2019 0x1419fa930
// Runs a script held in memory. The options become the script's "hkbSelf"
// global, the buffer is loaded as a Lua chunk under the path resolved against
// the behavior's root, and a compile or run error is reported on the Havok
// error stream. Returns the number of values the chunk left on the stack.

namespace hkbInternal
{
    struct lua_State;

    int luaL_loadbuffer(lua_State* L, const char* buff, unsigned __int64 size, const char* name);
    const char* lua_tostring(lua_State* L, int idx);
    void lua_pop(lua_State* L, int n);
    void lua_pushlightuserdata(lua_State* L, void* p);
    int lua_gettop(lua_State* L);
    int lua_pcall(lua_State* L, int nargs, int nresults, int errfunc);
}

class hkbContext;
class hkbGeneratorOutput;
class hkbEvent;
class hkbSpatialQueryInterface;

class hkbLuaBase
{
public:
    class LuaOptions
    {
    public:
        const char* m_script;
        const char* m_rootPath;
        const hkbContext* m_context;
        hkbGeneratorOutput* m_output;
        const hkbEvent* m_event;
        hkbSpatialQueryInterface* m_queryInterface;
        float m_timestep;
        int m_refId;
        unsigned int m_internalData;
        const char* m_callerName;
    };

    static hkbInternal::lua_State* convertToLuaState(void* vL);
    static void changeLuaPath(hkbInternal::lua_State* L, const char* rootPath);
    static void hklua_setglobal(hkbInternal::lua_State* L, const char* name);

    static int loadFileContents(void* vL, LuaOptions const* options,
                                hkArray<char, hkContainerHeapAllocator> const* fileContents,
                                char const* filepath);
};

// hkError::messageWarning; identical-code folding put it at PC_PDB_2019 0x1416ddfb0 under the name
// hkError::messageAssert, and the symbol map has no name there, so it is called by its address name
int hkError_messageWarning(int id, const char* description, const char* file, int line);

class hkbProjectAssetManager
{
public:
    static void getFullNormalizedPath(const char* rootPath, const char* path, hkStringBuf& result);
};

int hkbLuaBase::loadFileContents(void* vL, LuaOptions const* options,
                                 hkArray<char, hkContainerHeapAllocator> const* fileContents,
                                 char const* filepath)
{
    hkbInternal::lua_State* L = convertToLuaState(vL);
    hkStringBuf finalPath;
    hkbProjectAssetManager::getFullNormalizedPath(options->m_rootPath, filepath, finalPath);
    hkbLuaBase::changeLuaPath(L, options->m_rootPath);
    hkbInternal::lua_pushlightuserdata(L, (void*)options);
    hkbLuaBase::hklua_setglobal(L, "hkbSelf");
    if (hkbInternal::luaL_loadbuffer(L, fileContents->begin(), fileContents->getSize(), finalPath.cString()) != 0)
    {
        // the warning macro's own scope: the message buffer and stream live only inside it
        {
            const char* err = hkbInternal::lua_tostring(L, -1);
            char assertBuf[512];
            hkErrStream ostr(assertBuf, 512);
            ostr << "Script could not be compiled: \n\t" << finalPath << ":\n\t\t" << err;
            hkError_messageWarning(0x3b51aa2d, assertBuf, "Generator\\Script\\Lua\\hkbLuaBase.cpp", 469);
        }
        hkbInternal::lua_pop(L, 1);
    }
    else if (hkbInternal::lua_pcall(L, 0, -1, 0) != 0)
    {
        // the warning macro's own scope: the message buffer and stream live only inside it
        {
            const char* err = hkbInternal::lua_tostring(L, -1);
            char assertBuf[512];
            hkErrStream ostr(assertBuf, 512);
            ostr << "Script could not be executed: \n\t" << finalPath << ":\n\t\t" << err;
            hkError_messageWarning(0xabbafe79, assertBuf, "Generator\\Script\\Lua\\hkbLuaBase.cpp", 477);
        }
        hkbInternal::lua_pop(L, 1);
        // Q14: the run-error path returns here, as in the verified sibling loader 0x1419fa740 (the shared return gives another epilogue)
        return hkbInternal::lua_gettop(L);
    }
    return hkbInternal::lua_gettop(L);
}
}   // namespace ns_hkbLuaBase_loadFileContents

// @f4 0x1419face0
namespace ns_hkbLuaBase_hklua_dofile {
// src: PC_PDB_2019 0x1419face0 (function name and the locals)
// src: PDB 1.10.155 (namespace, class, struct, member, method and parameter names, the layouts of the stand-in
// types; untouched ranges are gaps named by their offset)

namespace hkbInternal
{
    // src: PDB 1.10.155 (struct, used only through a pointer here)
    struct lua_State;

    int lua_gettop(lua_State* s);
    const char* luaL_checklstring(lua_State* s, int narg, unsigned __int64* l);
    void lua_settop(lua_State* s, int index);
    void lua_getglobal(lua_State* s, const char* k);
    void lua_pop(lua_State* s, int n);
    int lua_pcall(lua_State* s, int nargs, int nresults, int errfunc);
    const char* lua_tostring(lua_State* s, int index);

    // hkbInternal::luaL_loadfile (src: PDB 1.10.155): the shared map has no name at this address
    int hkbInternal_luaL_loadfile(lua_State* s, const char* filename);
}

// hkStringBuf::compareToIgnoreCase (src: PDB 1.10.155): the shared map has no name at this address
int hkStringBuf_compareToIgnoreCase(const hkStringBuf* buffer, const char* other);

// hkError::messageWarning (src: PDB 1.10.155): the shared map has no name at this address
int hkError_messageWarning(int id, const char* description, const char* file, int line);

// a .rdata string with no name in the shared map
extern const char string_1693[];
// a .rdata string with no name in the shared map
extern const char string_1694[];
// a .rdata string with no name in the shared map
extern const char string_1695[];
// a .rdata string with no name in the shared map
extern const char string_1696[];
// a .rdata string with no name in the shared map
extern const char string_1697[];

// src: PDB 1.10.155 (class and the static member)
class hkbProjectAssetManager
{
public:
    static void getFullNormalizedPath(const char* rootPath, const char* fileName, hkStringBuf& fullPath);
};

// src: PDB 1.10.155 (class and the static member)
class hkbLuaBase
{
private:
    static int hklua_dofile(hkbInternal::lua_State* L);
};

int hkbLuaBase::hklua_dofile(hkbInternal::lua_State* L)
{
    using namespace hkbInternal;

    hkStringBuf scriptPath;
    if (lua_gettop(L) > 0)
    {
        scriptPath = luaL_checklstring(L, 1, 0);
        lua_settop(L, 0);
    }

    lua_getglobal(L, string_1693);
    hkStringBuf rootPath(luaL_checklstring(L, 1, 0));
    hkStringBuf finalPath(scriptPath);
    if (hkStringBuf_compareToIgnoreCase(&rootPath, string_1694) != 0)
    {
        hkbProjectAssetManager::getFullNormalizedPath(rootPath.cString(), scriptPath.cString(), finalPath);
    }
    lua_pop(L, 1);

    if (hkbInternal_luaL_loadfile(L, finalPath.cString()) == 0 && lua_pcall(L, 0, -1, 0) == 0)
    {
        return lua_gettop(L);
    }

    const char* errorText = lua_tostring(L, -1);
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, 512);
        ostr << string_1695 << finalPath << string_1696 << errorText;
        hkError_messageWarning(0xabbafe79, assertBuf, string_1697, 354);
    }
    lua_pop(L, 1);

    return lua_gettop(L);
}
}   // namespace ns_hkbLuaBase_hklua_dofile
