// Functions of shared/tesforms/gameplay/BGSMusicType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "Setting.h"

// @f4 0x1404bc020
namespace ns_ConcreteObjectFormFactory_BGSMusicType_113_68_8_ctor {
// The constructor of ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 113 (0x71); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSMusicType;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404bc020 {
public:
    IFormFactory_1404bc020(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404bc020();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1404bc020* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404bc020 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404bc020(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSMusicType_113_68_8_ctor

// @f4 0x1404bc100
namespace ns_ConcreteObjectFormFactory_BGSMusicType_113_68_8_dtor {
// The destructor of ConcreteFormFactory<BGSMusicType, 113>: clears the factory slot of form type 113 (0x71), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSMusicType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSMusicType_113_68_8_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSMusicType_113_68_8_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSMusicType, 113>::ConcreteObjectFormFactory_BGSMusicType_113_68_8_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSMusicType_113_68_8_dtor

// @f4 0x1404bc3b0
namespace ns_ConcreteFormFactory_BGSMusicType_113_Create {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
class BSIMusicType;
class BSFixedString;
extern void TESForm_ctor(TESForm*);
extern void BSIMusicType_ctor(BSIMusicType*);
extern void BSFixedString_ctor_void(BSFixedString*);

class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct TrackArray : BSTArrayHeapAllocator, BSTArrayBase {};

class __declspec(novtable) BSIMusicType {
public:
    BSIMusicType() { BSIMusicType_ctor(this); }
    virtual void DoUpdate() = 0;
    unsigned flags;
    signed char priority;
    unsigned short ducksOtherMusicBy;
    float fadeTime;
    unsigned currentTrackIndex;
    TrackArray trackHistory;
    TrackArray tracks;
    int typeStatus;
};

class BSFixedString {
public:
    BSFixedString() { BSFixedString_ctor_void(this); }
    const char* data;
};

class BGSMusicType : public TESForm, public BSIMusicType {
public:
    BGSMusicType() { formType = 113; }
    virtual ~BGSMusicType();
    virtual void DoUpdate();
    static void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    BSFixedString formEditorID;
};
template<class Form, int ID> class ConcreteFormFactory {
public:
    virtual TESForm* Create();
    const char* pName;
};

template<>
// src: PC_PDB_2019 0x1404bc3b0
TESForm* ConcreteFormFactory<BGSMusicType, 113>::Create()
{
    return new BGSMusicType;
}
}   // namespace ns_ConcreteFormFactory_BGSMusicType_113_Create

// @f4 0x142b6be50
namespace ns_atexit_sMusicTypeFactory {
// Destroys the global ConcreteFormFactory<BGSMusicType, 113>: clears the factory slot of form type 113 (0x71), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSMusicType;  // src: RTTI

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

// The global factory for BGSMusicType (form type 113).
extern ConcreteFormFactory<BGSMusicType, 113> sMusicTypeFactory;

// Destroys the global factory at shutdown.
void atexit_sMusicTypeFactory()
{
    sMusicTypeFactory.ConcreteFormFactory<BGSMusicType, 113>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sMusicTypeFactory
