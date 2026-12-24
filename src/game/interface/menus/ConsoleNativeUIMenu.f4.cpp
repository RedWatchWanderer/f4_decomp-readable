// Functions of game/interface/menus/ConsoleNativeUIMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <memory>
#include <intrin.h>

// @f4 0x141263490
namespace ns_TMenuFactory_ConsoleNativeUIMenu_g_pConsoleNativeUIMenuNameA_CreateMenu {
extern __declspec(thread) uint32_t etMemContextS_2;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }
    uint32_t saved;
};

class Allocator
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* Allocate(size_t size, uint32_t alignment) throw();
};
extern Allocator* Scaleform_Memory_pGlobalHeap;

class __declspec(novtable) SWFToCodeFunctionHandler
{
public:
    virtual void Dummy0();
    uint64_t field08;
};

class __declspec(novtable) BSInputEventUser
{
public:
    virtual void Dummy1();
    uint64_t field18;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    uint8_t pad20[0x58 - 0x20];
    uint32_t menuFlags;             // 0x58
    uint8_t pad5c[0xe0 - 0x5c];
};

class GameMenuBase_ctor_ : public IMenu
{
public:
    GameMenuBase_ctor_() throw();
};

class ConsoleNativeUIMenu : public GameMenuBase_ctor_
{
public:
    ConsoleNativeUIMenu() throw() : bFlag(false) { menuFlags |= 1; }
    static void* operator new(size_t size) throw() { return Scaleform_Memory_pGlobalHeap->Allocate(size, 0); }
    virtual void Dummy2();

    bool bFlag;                     // 0xe0
};

struct UIMessage;
extern char* g_pConsoleNativeUIMenuNameA;

template <class T, char** Name>
struct TMenuFactory
{
    static IMenu* CreateMenu(const UIMessage& arMessage);
};

// src: PC_PDB_2019 0x141263490
template <class T, char** Name>
IMenu* TMenuFactory<T, Name>::CreateMenu(const UIMessage& arMessage)
{
    ScopedMemoryContext scope(0x42);
    return new T();
}

template struct TMenuFactory<ConsoleNativeUIMenu, &g_pConsoleNativeUIMenuNameA>;
}   // namespace ns_TMenuFactory_ConsoleNativeUIMenu_g_pConsoleNativeUIMenuNameA_CreateMenu
