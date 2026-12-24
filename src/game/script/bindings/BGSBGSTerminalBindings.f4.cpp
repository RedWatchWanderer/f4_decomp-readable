// Functions of game/script/bindings/BGSBGSTerminalBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1413b8570
namespace ns_GameScript_BindBGSTerminalToScript {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class BGSTerminal;
extern const char str_ShowOnPipboy[];
extern const char str_Terminal[];

namespace BSScript
{
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) throw() : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct ParameterInfo
    {
        void* name;
        TypeInfo type;
    };

    class BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_
    {
    public:
        BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_(const char* name, const char* className, bool isStatic, uint32_t parameterCount) throw();
        virtual ~BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        ParameterInfo* parameters;   // 0x30
        char pad38[0x18];
    };

    template <class Base, class R>
    class NativeFunction0 : public BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_
    {
    public:
        NativeFunction0(const char* name, const char* className, void (*function)(void*)) throw()
            : BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_(name, className, false, 0), callback(function)
        {
            ScopedMemoryContext context(0x12);
            returnType = TypeInfo(0);
        }
        virtual ~NativeFunction0();

        void (*callback)(void*);     // 0x50
    };
}

class IVirtualMachine
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void RegisterFunction(BSScript::BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_* fn);
};

void GameScript_mem_Terminal_ShowOnPipboy(void* self);

void GameScript_BindBGSTerminalToScript(IVirtualMachine** vm)
{
    ScopedMemoryContext scope(0x17);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x58, 0, false);
    BSScript::NativeFunction0<BGSTerminal, void>* fn;
    if (memory)
        fn = new (memory) BSScript::NativeFunction0<BGSTerminal, void>(str_ShowOnPipboy, str_Terminal, GameScript_mem_Terminal_ShowOnPipboy);
    else
        fn = 0;
    (*vm)->RegisterFunction(fn);
}
}   // namespace ns_GameScript_BindBGSTerminalToScript
