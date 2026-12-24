// Functions of shared/tesforms/gameplay/TESScript in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1404e29b0
namespace ns_Script_CompileAndRun {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context
extern __declspec(thread) uint8_t Script_m_bSystemOutput;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }
    uint32_t saved;
};

enum COMPILER_NAME { COMPILER_A = 0, COMPILER_B = 1 };
class ScriptCompiler;
class TESObjectREFR;
class ScriptLocals;

class Script
{
public:
    bool Run(TESObjectREFR* apThisObject, ScriptLocals* apLocals, TESObjectREFR* apEventObject, bool abAdd);
    bool CompilePartialScript(ScriptCompiler* apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject);
    bool CompileAndRun(ScriptCompiler* apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject);
};

// src: PC_PDB_2019 0x1404e29b0
bool Script::CompileAndRun(ScriptCompiler* apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject)
{
    ScopedMemoryContext scope(0x12);
    if (!CompilePartialScript(apCompiler, aeCompilerIndex, apOwnerObject))
        return false;
    if (aeCompilerIndex == COMPILER_B)
        Script_m_bSystemOutput = (uint8_t)aeCompilerIndex;
    Run(apOwnerObject, 0, 0, true);
    Script_m_bSystemOutput = 0;
    return true;
}
}   // namespace ns_Script_CompileAndRun

// @f4 0x1404e2a60
namespace ns_Script_CompilePartialScript {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

struct SCRIPT_HEADER {
    uint32_t variableCount;
    uint32_t refObjectCount;
    uint32_t dataSize;
    uint32_t lastID;
    bool isQuestScript;
    bool isMagicEffectScript;
    bool isCompiled;
};

class Script;
class TESObjectREFR;
enum COMPILER_NAME : int;
class ScriptCompiler {
public:
    bool CompilePartialScript(Script*, TESObjectREFR*, COMPILER_NAME, bool);
};

class Script : public TESForm {
public:
    bool CompilePartialScript(ScriptCompiler* compiler, COMPILER_NAME name, TESObjectREFR* ref);

private:
    SCRIPT_HEADER header;
};

enum MEM_CONTEXT { kScriptContext = 18 };
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previousContext(etMemContextS_2) {
        etMemContextS_2 = context;
    }
    ~AutoMemContext() { etMemContextS_2 = previousContext; }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019 0x1404e2a60
bool Script::CompilePartialScript(ScriptCompiler* compiler, COMPILER_NAME name, TESObjectREFR* ref) {
    AutoMemContext context(kScriptContext, false, __FILE__, __LINE__);
    return compiler->CompilePartialScript(this, ref, name, false) && header.dataSize != 0;
}
}   // namespace ns_Script_CompilePartialScript

// @f4 0x1404e5ae0
namespace ns_ConcreteObjectFormFactory_Script_22_66_9_ctor {
// The constructor of ConcreteObjectFormFactory<Script, 22, 66, 9>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 22 (0x16); then it sets its own vtable.  src: RTTI (the vtables it stores)

class Script;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404e5ae0 {
public:
    IFormFactory_1404e5ae0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404e5ae0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1404e5ae0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404e5ae0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404e5ae0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<Script, 22, 66, 9>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_Script_22_66_9_ctor

// @f4 0x1404e5e60
namespace ns_ConcreteObjectFormFactory_Script_22_66_9_dtor {
// The destructor of ConcreteFormFactory<Script, 22>: clears the factory slot of form type 22 (0x16), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class Script;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_Script_22_66_9_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_Script_22_66_9_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<Script, 22>::ConcreteObjectFormFactory_Script_22_66_9_dtor();
}   // namespace ns_ConcreteObjectFormFactory_Script_22_66_9_dtor

// @f4 0x1429d16a0
namespace ns_init_fQuestScriptDelayTime {
// src: PC_PDB_2019 0x1429d16a0: fQuestScriptDelayTime. One definition, two functions: its dynamic initializer 0x1429d16a0 and its atexit
// destructor 0x142b6c580.
SettingT<INISettingCollection> fQuestScriptDelayTime("fQuestScriptDelayTime:MAIN", 5.0f);
}   // namespace ns_init_fQuestScriptDelayTime

// @f4 0x142b6c580
namespace ns_atexit_fQuestScriptDelayTime {
// src: PC_PDB_2019 0x1429d16a0: fQuestScriptDelayTime. One definition, two functions: its dynamic initializer 0x1429d16a0 and its atexit
// destructor 0x142b6c580.
SettingT<INISettingCollection> fQuestScriptDelayTime("fQuestScriptDelayTime:MAIN", 5.0f);
}   // namespace ns_atexit_fQuestScriptDelayTime

// @f4 0x142b6c5c0
namespace ns_atexit_sScriptFactory {
// Destroys the global ConcreteFormFactory<Script, 22>: clears the factory slot of form type 22 (0x16), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class Script;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for Script (form type 22).
extern ConcreteFormFactory<Script, 22> sScriptFactory;

// Destroys the global factory at shutdown.
void atexit_sScriptFactory()
{
    sScriptFactory.ConcreteFormFactory<Script, 22>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sScriptFactory
