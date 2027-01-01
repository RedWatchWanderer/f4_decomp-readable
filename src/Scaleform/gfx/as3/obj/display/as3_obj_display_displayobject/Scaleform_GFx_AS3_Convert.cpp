#include "f4_common.h"

class AS3Value
{
public:
    AS3Value() throw() : Flags(0), Bonus(0) {}
    ~AS3Value() throw()
    {
        if (IsRefCounted())
            Release();
    }

    enum KindType
    {
        kClassTraits = 9
    };

    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kClassTraits; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    void Release()
    {
        if (IsWeakRef())
            Scaleform_GFx_AS3_Value_ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }

    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();   // ReleaseInternal
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef() throw();   // ReleaseWeakRef

    uint32_t Flags;     // 0x00
    void* Bonus;        // 0x08
    void* object;       // 0x10
    void* extra;        // 0x18
};

extern char Scaleform_GFx_AS3_fl_filters_BitmapFilterTI;   // target type info for the conversion

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, void* type, AS3Value* result, const AS3Value* source) throw();

namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
namespace Instances { namespace fl_filters { class BitmapFilter; } }
typedef ::AS3Value Value;

template <class To, class From>
void Convert(VM& vm, To& to, const From& from);

// src: PC_PDB_2019 0x14223d290
template <>
void Convert<Instances::fl_filters::BitmapFilter*, Value>(VM& vm, Instances::fl_filters::BitmapFilter*& to, const Value& from)
{
    Value r;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&vm, &Scaleform_GFx_AS3_fl_filters_BitmapFilterTI, &r, &from);
    to = (Instances::fl_filters::BitmapFilter*)r.object;
}

} } }
