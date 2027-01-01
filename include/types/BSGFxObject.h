// BSGFxObject: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
// Not written, because a type in it has no shared header yet: 4 x function: operator new, delete or conversion, 1 x function: function text.
#pragma once
#include "f4_common.h"
#include "types/BSFixedStringCS.h"
#include "Scaleform_GFx_Value.h"
#include "shared/UsesBSGFXFunctionHandler.h"

class BSFixedStringCS;
namespace Scaleform { namespace GFx { class Movie; class Value; }}

class BSGFxObject : protected Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
public:
    struct BSGFxObjectInit;
    struct BSGFxObjectInit
    {
    public:
        BSGFxObjectInit(const char *, Scaleform::GFx::Value *, unsigned int);
        BSFixedStringCS ActionScriptClass;   // 0x0
        Scaleform::GFx::Value * pConstructorParamsA;   // 0x8
        unsigned int ConstructorParamsCount;   // 0x10
    };   // size 0x18
    static Scaleform::GFx::Value ToGFxValue(float);
    static Scaleform::GFx::Value ToGFxValue(bool);
    static Scaleform::GFx::Value ToGFxValue(int);
    static Scaleform::GFx::Value ToGFxValue(unsigned int);
    static Scaleform::GFx::Value ToGFxValue(const char *);
    static Scaleform::GFx::Value ToGFxValue(const Scaleform::GFx::Value &);
    BSGFxObject(const BSGFxObject &);
    BSGFxObject(const BSFixedStringCS &);
    BSGFxObject(const Scaleform::GFx::Value &, const char *);
    BSGFxObject(const Scaleform::GFx::Movie &, const char *);
    BSGFxObject(const Scaleform::GFx::Value &);
    BSGFxObject(Scaleform::GFx::Movie &, const BSGFxObject::BSGFxObjectInit &);
    BSGFxObject(float);
    BSGFxObject(bool);
    BSGFxObject(int);
    BSGFxObject(unsigned int);
    BSGFxObject(const char *);
    BSGFxObject();
    Scaleform::GFx::Value CreateManagedString(const char *);
    const Scaleform::GFx::Value & AsGFxValue() const;
    Scaleform::GFx::Value & AsGFxValue();
    bool Invoke(const char *, Scaleform::GFx::Value *);
    bool Invoke(const char *, Scaleform::GFx::Value *, const Scaleform::GFx::Value *, unsigned int);
    bool HasMember(const char *) const;
    Scaleform::GFx::Value GetMember(const char *) const;
    bool GetMember(const char *, Scaleform::GFx::Value *) const;
    bool SetMember(const char *, const BSGFxObject &);
    bool SetMember(const char *, const Scaleform::GFx::Value &);
    unsigned int GetArraySize() const;
    void ClearElements();
    void PushBack(const Scaleform::GFx::Value &);
    void SetElement(unsigned int, const Scaleform::GFx::Value &);
    Scaleform::GFx::Value GetMemberObjectByPath(const char *) const;
    const char * GetMemberString(const char *) const;
    bool GetMemberBool(const char *) const;
    int GetMemberInt(const char *) const;
    unsigned int GetMemberUInt(const char *) const;
    float GetMemberFloat(const char *) const;
    void SetMemberString(const char *, const char *);
    void SetMemberBool(const char *, bool);
    void SetMemberInt(const char *, int);
    void SetMemberUInt(const char *, unsigned int);
    void SetMemberFloat(const char *, float);
    Scaleform::GFx::Value GetElement(unsigned int) const;
    Scaleform::GFx::Movie & GetParentMovie();
    BSGFxObject & operator=(const BSGFxObject &);
protected:
    static Scaleform::GFx::Value AcquireFlashObjectByMemberName(const Scaleform::GFx::Value &, const char *);
    static Scaleform::GFx::Value AcquireFlashObjectByPath(const Scaleform::GFx::Movie &, const char *);
public:
};   // size 0x38

static_assert(sizeof(BSGFxObject) == 0x38, "sizeof(BSGFxObject)");
