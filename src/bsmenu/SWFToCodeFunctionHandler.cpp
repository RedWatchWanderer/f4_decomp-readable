// Functions of bsmenu/SWFToCodeFunctionHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142110090
namespace ns_SWFToCodeFunctionHandler_dtor {
struct DispatchObject { const void* dispatch; };
extern const char Scaleform_GFx_FunctionHandler_vftable[];
void Scaleform_RefCountImplCore_dtor(DispatchObject* self);

void SWFToCodeFunctionHandler_dtor(DispatchObject* self)
{
    self->dispatch = Scaleform_GFx_FunctionHandler_vftable;
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_SWFToCodeFunctionHandler_dtor

// @f4 0x1421100b0
namespace ns_SWFToCodeFunctionHandler_RegisterCodeObject {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

extern unsigned char strCodeObjName[];
extern unsigned char strCreateFuncName[];
extern void* nsSWFFunctionHandler_spMovie;
extern void* nsSWFFunctionHandler_CodeObj;
extern int nsSWFFunctionHandler_CodeObj_Type;
extern void* nsSWFFunctionHandler_CodeObj_mValue_IValue;
void* BSFixedString_QString(void*);
unsigned char Scaleform_GFx_Value_ObjectInterface_GetMember(void*, void*, void*, void*, unsigned char);
unsigned char Scaleform_GFx_Value_ObjectInterface_HasMember(void*, void*, void*, unsigned char);
void* Scaleform_GFx_Value_ObjectInterface_Invoke(void*, void*, void*, void*, __int64, __int64, unsigned char);
void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);
void* Scaleform_GFx_Movie_Release(void*);
void* Scaleform_RefCountImpl_AddRef(void*);

void SWFToCodeFunctionHandler_RegisterCodeObject(Object2* apArg1, void* apArg2, Object* apArg3)
{
    if ((apArg3->m8 & 0x8f) != 0)
    {
        void* result = BSFixedString_QString(strCodeObjName);
        unsigned char isDisplayObject = ((apArg3->m8 & 0x8f) == 0xa) ? 1 : 0;
        unsigned char result2 = Scaleform_GFx_Value_ObjectInterface_GetMember(apArg3->m0, apArg3->m10, result, &nsSWFFunctionHandler_CodeObj, isDisplayObject);
        if (result2 != 0)
        {
            if ((nsSWFFunctionHandler_CodeObj_Type & 0x8f) != 1)
            {
                if (apArg2 != 0)
                {
                    Scaleform_RefCountImpl_AddRef(apArg2);
                }
                if (nsSWFFunctionHandler_spMovie != 0)
                {
                    Scaleform_GFx_Movie_Release(nsSWFFunctionHandler_spMovie);
                }
                nsSWFFunctionHandler_spMovie = apArg2;
                apArg1->vf2();
                void* result6 = BSFixedString_QString(strCreateFuncName);
                unsigned char isDisplayObject2 = ((apArg3->m8 & 0x8f) == 0xa) ? 1 : 0;
                unsigned char result7 = Scaleform_GFx_Value_ObjectInterface_HasMember(apArg3->m0, apArg3->m10, result6, isDisplayObject2);
                if (result7 != 0)
                {
                    void* result8 = BSFixedString_QString(strCreateFuncName);
                    unsigned char isDisplayObject3 = ((apArg3->m8 & 0x8f) == 0xa) ? 1 : 0;
                    Scaleform_GFx_Value_ObjectInterface_Invoke(apArg3->m0, apArg3->m10, 0, result8, 0, 0, isDisplayObject3);
                }
                if (nsSWFFunctionHandler_spMovie != 0)
                {
                    Scaleform_GFx_Movie_Release(nsSWFFunctionHandler_spMovie);
                }
                nsSWFFunctionHandler_spMovie = 0;
                unsigned int flags = nsSWFFunctionHandler_CodeObj_Type;
                if ((((uint8_t)(flags >> 6) & 1)) != 0)
                {
                    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(nsSWFFunctionHandler_CodeObj, &nsSWFFunctionHandler_CodeObj, nsSWFFunctionHandler_CodeObj_mValue_IValue);
                    nsSWFFunctionHandler_CodeObj = 0;
                }
                nsSWFFunctionHandler_CodeObj_Type = 0;
            }
        }
    }
}
}   // namespace ns_SWFToCodeFunctionHandler_RegisterCodeObject

// @f4 0x142110220
namespace ns_SWFToCodeFunctionHandler_UnregisterCodeObject {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};

extern unsigned int nsSWFFunctionHandler_CodeObj_Type;
extern unsigned char strCodeObjName[];
extern unsigned char strCleanupFuncName[];
extern void* nsSWFFunctionHandler_CodeObj;
extern void* nsSWFFunctionHandler_CodeObj_mValue_IValue;
void* BSFixedString_QString(void*);
unsigned char Scaleform_GFx_Value_ObjectInterface_GetMember(void*, void*, void*, void*, unsigned char);
unsigned char Scaleform_GFx_Value_ObjectInterface_HasMember(void*, void*, void*, bool);
void* Scaleform_GFx_Value_ObjectInterface_Invoke(void*, void*, int, void*, __int64, __int64, unsigned char);
void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);
void* Scaleform_GFx_Value_ObjectInterface_SetMember(void*, void*, void*, void*, unsigned char);

void SWFToCodeFunctionHandler_UnregisterCodeObject(void* apArg1, Object* apArg2)
{
    if ((apArg2->m8 & 0x8f) != 0)
    {
        void* result = BSFixedString_QString(strCodeObjName);
        unsigned char result2 = Scaleform_GFx_Value_ObjectInterface_GetMember(apArg2->m0, apArg2->m10, result, &nsSWFFunctionHandler_CodeObj, (((*(int*)&apArg2->m8) & 0x8f) == 0xa));
        if (result2 != 0)
        {
            if ((nsSWFFunctionHandler_CodeObj_Type & 0x8f) != 1)
            {
                void* result3 = BSFixedString_QString(strCleanupFuncName);
                unsigned char result4 = Scaleform_GFx_Value_ObjectInterface_HasMember(apArg2->m0, apArg2->m10, result3, (((*(int*)&apArg2->m8) & 0x8f) == 0xa));
                if (result4 != 0)
                {
                    void* result5 = BSFixedString_QString(strCleanupFuncName);
                    Scaleform_GFx_Value_ObjectInterface_Invoke(apArg2->m0, apArg2->m10, 0, result5, 0, 0, (((*(int*)&apArg2->m8) & 0x8f) == 0xa));
                }
                if ((((uint8_t)(nsSWFFunctionHandler_CodeObj_Type >> 6) & 1)) != 0)
                {
                    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(nsSWFFunctionHandler_CodeObj, &nsSWFFunctionHandler_CodeObj, nsSWFFunctionHandler_CodeObj_mValue_IValue);
                    nsSWFFunctionHandler_CodeObj = 0;
                }
                nsSWFFunctionHandler_CodeObj_Type = 0;
                void* result8 = BSFixedString_QString(strCodeObjName);
                Scaleform_GFx_Value_ObjectInterface_SetMember(apArg2->m0, apArg2->m10, result8, &nsSWFFunctionHandler_CodeObj, (((*(int*)&apArg2->m8) & 0x8f) == 0xa));
            }
        }
    }
}
}   // namespace ns_SWFToCodeFunctionHandler_UnregisterCodeObject

// @f4 0x142110370
namespace ns_SWFToCodeFunctionHandler_MapCodeObjectFunctions {
class ButtonBarMenu;

// src: RTTI (slot 2 of ButtonBarMenu's vtable, shared with 14 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void SWFToCodeFunctionHandler_MapCodeObjectFunctions(ButtonBarMenu* object)
{
}
}   // namespace ns_SWFToCodeFunctionHandler_MapCodeObjectFunctions

// @f4 0x142110380
namespace ns_SWFToCodeFunctionHandler_Call {
class ButtonBarMenu;

// src: RTTI (slot 1 of ButtonBarMenu's vtable, shared with 14 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void SWFToCodeFunctionHandler_Call(ButtonBarMenu* object)
{
}
}   // namespace ns_SWFToCodeFunctionHandler_Call

// @f4 0x142110390
namespace ns_SWFToCodeFunctionHandler_MapCodeMethodToASFunction {
struct ScratchBuffer {
    void* data;
    uint32_t flags;
    void* owner;

    bool IsHeapAllocated() const
    {
        return (flags >> 6) & 1;
    }

    ScratchBuffer()
        : data(0)
    {
        flags = 0;
    }
};

extern void* nsSWFFunctionHandler_spMovie;
extern void* nsSWFFunctionHandler_CodeObj;
extern uint32_t nsSWFFunctionHandler_CodeObj_Type;
extern void* nsSWFFunctionHandler_CodeObj_mValue_IValue;

void Scaleform_GFx_Movie_CreateFunction(void* context, ScratchBuffer* buffer, void* source, int64_t length);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void* target, void* extra, void* destination, ScratchBuffer* buffer, bool flag);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* data, ScratchBuffer* buffer, void* owner);

void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void* source, void* destination, int length)
{
    if (nsSWFFunctionHandler_spMovie && (nsSWFFunctionHandler_CodeObj_Type & 0x8f) != 1) {
        ScratchBuffer buffer;
        Scaleform_GFx_Movie_CreateFunction(nsSWFFunctionHandler_spMovie, &buffer, source, length);
        Scaleform_GFx_Value_ObjectInterface_SetMember(nsSWFFunctionHandler_CodeObj, nsSWFFunctionHandler_CodeObj_mValue_IValue, destination, &buffer, (nsSWFFunctionHandler_CodeObj_Type & 0x8f) == 10);
        if (buffer.IsHeapAllocated())
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(buffer.data, &buffer, buffer.owner);
    }
}
}   // namespace ns_SWFToCodeFunctionHandler_MapCodeMethodToASFunction

// @f4 0x142b153f0
namespace ns_init_nsSWFFunctionHandler_CodeObj {
void atexit_nsSWFFunctionHandler_CodeObj();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_nsSWFFunctionHandler_CodeObj()
{
    atexit_atonexit(atexit_nsSWFFunctionHandler_CodeObj);
}
}   // namespace ns_init_nsSWFFunctionHandler_CodeObj

// @f4 0x142b15400
namespace ns_init_nsSWFFunctionHandler_spMovie {
void atexit_nsSWFFunctionHandler_spMovie();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_nsSWFFunctionHandler_spMovie()
{
    atexit_atonexit(atexit_nsSWFFunctionHandler_spMovie);
}
}   // namespace ns_init_nsSWFFunctionHandler_spMovie

// @f4 0x142b15410
namespace ns_init_nsSWFFunctionHandler_strCleanupFuncName {
class BSFixedString;

extern BSFixedString strCleanupFuncName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_nsSWFFunctionHandler_strCleanupFuncName();
extern int atexit_atonexit(void (*cleanup)());

void init_nsSWFFunctionHandler_strCleanupFuncName()
{
    BSFixedString_ctor_char(&strCleanupFuncName, "onCodeObjDestruction");
    atexit_atonexit(atexit_nsSWFFunctionHandler_strCleanupFuncName);
}
}   // namespace ns_init_nsSWFFunctionHandler_strCleanupFuncName

// @f4 0x142b15440
namespace ns_init_nsSWFFunctionHandler_strCodeObjName {
class BSFixedString;

extern BSFixedString strCodeObjName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_nsSWFFunctionHandler_strCodeObjName();
extern int atexit_atonexit(void (*cleanup)());

void init_nsSWFFunctionHandler_strCodeObjName()
{
    BSFixedString_ctor_char(&strCodeObjName, "BGSCodeObj");
    atexit_atonexit(atexit_nsSWFFunctionHandler_strCodeObjName);
}
}   // namespace ns_init_nsSWFFunctionHandler_strCodeObjName

// @f4 0x142b15470
namespace ns_init_nsSWFFunctionHandler_strCreateFuncName {
class BSFixedString;

extern BSFixedString strCreateFuncName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_nsSWFFunctionHandler_strCreateFuncName();
extern int atexit_atonexit(void (*cleanup)());

void init_nsSWFFunctionHandler_strCreateFuncName()
{
    BSFixedString_ctor_char(&strCreateFuncName, "onCodeObjCreate");
    atexit_atonexit(atexit_nsSWFFunctionHandler_strCreateFuncName);
}
}   // namespace ns_init_nsSWFFunctionHandler_strCreateFuncName

// @f4 0x142c01180
namespace ns_atexit_nsSWFFunctionHandler_CodeObj {
extern void* nsSWFFunctionHandler_CodeObj;
extern uint32_t nsSWFFunctionHandler_CodeObj_Type;
extern void* nsSWFFunctionHandler_CodeObj_mValue_IValue;

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void atexit_nsSWFFunctionHandler_CodeObj()
{
    const bool isSet = (nsSWFFunctionHandler_CodeObj_Type >> 6 & 1) != 0;
    if (isSet) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(nsSWFFunctionHandler_CodeObj, &nsSWFFunctionHandler_CodeObj, nsSWFFunctionHandler_CodeObj_mValue_IValue);
        nsSWFFunctionHandler_CodeObj = 0;
    }
    nsSWFFunctionHandler_CodeObj_Type = 0;
}
}   // namespace ns_atexit_nsSWFFunctionHandler_CodeObj

// @f4 0x142c011d0
namespace ns_atexit_nsSWFFunctionHandler_spMovie {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* nsSWFFunctionHandler_spMovie;

void Scaleform_GFx_Movie_Release(void* instance);

void atexit_nsSWFFunctionHandler_spMovie()
{
    if (nsSWFFunctionHandler_spMovie) {
        Scaleform_GFx_Movie_Release(nsSWFFunctionHandler_spMovie);
    }
}
}   // namespace ns_atexit_nsSWFFunctionHandler_spMovie

// @f4 0x142c011f0
namespace ns_atexit_nsSWFFunctionHandler_strCleanupFuncName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCleanupFuncName;
void BSFixedString_dtor(void *object);

void atexit_nsSWFFunctionHandler_strCleanupFuncName() { BSFixedString_dtor(&strCleanupFuncName); }
}   // namespace ns_atexit_nsSWFFunctionHandler_strCleanupFuncName

// @f4 0x142c01200
namespace ns_atexit_nsSWFFunctionHandler_strCodeObjName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCodeObjName;
void BSFixedString_dtor(void *object);

void atexit_nsSWFFunctionHandler_strCodeObjName() { BSFixedString_dtor(&strCodeObjName); }
}   // namespace ns_atexit_nsSWFFunctionHandler_strCodeObjName

// @f4 0x142c01210
namespace ns_atexit_nsSWFFunctionHandler_strCreateFuncName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCreateFuncName;
void BSFixedString_dtor(void *object);

void atexit_nsSWFFunctionHandler_strCreateFuncName() { BSFixedString_dtor(&strCreateFuncName); }
}   // namespace ns_atexit_nsSWFFunctionHandler_strCreateFuncName
