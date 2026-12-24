// Functions of Scaleform/gfx/as3/obj/as3_obj_xml in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x14215f020
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_37 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 36 of XML: undefined.  src: PC_PDB_2019 0x14215f020
template <>
Value GetMethodDefArg<Instances::fl::XML, 36, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_37

// @f4 0x14215f080
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_38 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 37 of XML: undefined.  src: PC_PDB_2019 0x14215f080
template <>
Value GetMethodDefArg<Instances::fl::XML, 37, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_38

// @f4 0x14215f0e0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_39 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 13 of XML: undefined.  src: PC_PDB_2019 0x14215f0e0
template <>
Value GetMethodDefArg<Instances::fl::XML, 13, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_39

// @f4 0x14215f140
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_40 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 1 of XMLList: undefined.  src: PC_PDB_2019 0x14215f140
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 1, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_40

// @f4 0x14215f1a0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_41 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 7 of XMLList: undefined.  src: PC_PDB_2019 0x14215f1a0
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 7, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_41

// @f4 0x14215f200
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_42 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 9 of XMLList: undefined.  src: PC_PDB_2019 0x14215f200
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 9, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_42

// @f4 0x14215f260
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_43 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& src);
    static const Value& GetUndefined();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

namespace Instances { namespace fl { class XMLList; } }

namespace Impl {

// src: PC_PDB_2019 0x14215f260
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Instances::fl::XMLList, 24, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_43

// @f4 0x14215f2c0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_44 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 25 of XMLList: undefined.  src: PC_PDB_2019 0x14215f2c0
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 25, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_44

// @f4 0x14215f320
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_45 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 1 of method 28 of XMLList: undefined.  src: PC_PDB_2019 0x14215f320
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 28, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_45

// @f4 0x14215f380
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_46 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 28 of XMLList: undefined.  src: PC_PDB_2019 0x14215f380
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 28, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_46

// @f4 0x14215f3e0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_47 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 1 of method 29 of XMLList: undefined.  src: PC_PDB_2019 0x14215f3e0
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 29, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_47

// @f4 0x14215f440
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_48 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 29 of XMLList: undefined.  src: PC_PDB_2019 0x14215f440
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 29, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_48

// @f4 0x14215f4a0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_49 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 34 of XMLList: undefined.  src: PC_PDB_2019 0x14215f4a0
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 34, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_49

// @f4 0x14215f500
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_50 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& src);
    static const Value& GetUndefined();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

namespace Instances { namespace fl { class XMLList; } }

namespace Impl {

// src: PC_PDB_2019 0x14215f500
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Instances::fl::XMLList, 35, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_50

// @f4 0x14215f560
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_51 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 1 of method 36 of XMLList: undefined.  src: PC_PDB_2019 0x14215f560
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 36, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_51

// @f4 0x14215f5c0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_52 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 36 of XMLList: undefined.  src: PC_PDB_2019 0x14215f5c0
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 36, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_52

// @f4 0x14215f620
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_53 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 37 of XMLList: undefined.  src: PC_PDB_2019 0x14215f620
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 37, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_53

// @f4 0x14215f680
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_54 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& src);
    static const Value& GetUndefined();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

namespace Instances { namespace fl { class XMLList; } }

namespace Impl {

// src: PC_PDB_2019 0x14215f680
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Instances::fl::XMLList, 38, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_54

// @f4 0x14215f6e0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_55 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& src);
    static const Value& GetUndefined();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

namespace Instances { namespace fl { class XMLList; } }

namespace Impl {

// src: PC_PDB_2019 0x14215f6e0
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Instances::fl::XMLList, 39, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_55

// @f4 0x14215f740
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_56 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 40 of XMLList: undefined.  src: PC_PDB_2019 0x14215f740
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 40, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_56

// @f4 0x14215f7a0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_57 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 12 of XMLList: undefined.  src: PC_PDB_2019 0x14215f7a0
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 12, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_All_57

// @f4 0x14215f800
namespace ns_Scaleform_GFx_AS3_InstanceTraits_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_Array_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_MakeInstance(void **slot, void *key)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(key);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_Array_ctor(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_MakeInstance

// @f4 0x14215f8f0
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Array {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object* apObject);
};

}
}
}

struct ScaleformPickable
{
    Scaleform::GFx::AS3::Object* pV;
};

// src: PC_PDB_2019 0x14215f8f0
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Array(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable aValue)
{
    apThis->Pick(aValue.pV);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Array

// @f4 0x14215f900
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Catch {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object* apObject);
};

}
}
}

struct ScaleformPickable
{
    Scaleform::GFx::AS3::Object* pV;
};

// src: PC_PDB_2019 0x14215f900
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Catch(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable aValue)
{
    apThis->Pick(aValue.pV);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Catch

// @f4 0x14215f910
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Date {
namespace Scaleform
{

template <class T> class Pickable
{
public:
    T* pV;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl
{
class Error : public Object
{
};
} // namespace fl
} // namespace Instances

class Value
{
public:
    void Pick(Object* pObject);
    template <class T> void Pick(Pickable<T> v);
};

template <class T> void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14215f910
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl::Error>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Error> v);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Date

// @f4 0x14215f920
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Domain {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object* apObject);
};

}
}
}

struct ScaleformPickable
{
    Scaleform::GFx::AS3::Object* pV;
};

// src: PC_PDB_2019 0x14215f920
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Domain(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable aValue)
{
    apThis->Pick(aValue.pV);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Domain

// @f4 0x14215f930
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Error {
// Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Error: 14 bytes.
// src: PC_PDB_2019 0x14215f930
namespace Scaleform { namespace GFx { namespace AS3 {
class Object {};
class Value { public: void Pick(Object* p); };
}}}

// The picked object is passed in by value in the second integer register; the
// wrapper forwards it to Value::Pick(Object*).
struct P { void* pV; };

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Error(Scaleform::GFx::AS3::Value* self, P v) {
    self->Pick((Scaleform::GFx::AS3::Object*)v.pV);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Error

// @f4 0x14215f940
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_FunctionBase {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* pV;                                  // +0x00
};

namespace GFx
{
namespace AS3
{
namespace Instances
{
class FunctionBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
};
}

class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        int iValue;
        char m_bytes[16];
    };

    template <class T>
    void Pick(Scaleform::Pickable<T> v);

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x14215f940
template <class T>
void Scaleform::GFx::AS3::Value::Pick(Scaleform::Pickable<T> v)
{
    T* pValue = v.pV;
    if ((Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
    Flags &= 0xffffffee;
    Flags |= 0xe;
    VU temp;
    temp.pObject = pValue;
    value = temp;
}

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::FunctionBase>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::FunctionBase>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_FunctionBase

// @f4 0x14215f990
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Namespace {
struct TaskState
{
    uint32_t flags;
    uint8_t unk04[0x0C];
    void* firstArgument;
    void* secondArgument;
};

extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(TaskState* state, void* argument);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(TaskState* state, void* argument);

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Namespace(TaskState* state, void* firstArgument)
{
    uint32_t flags = state->flags;
    void* argument = firstArgument;

    if ((int32_t)(flags & 0x1F) > 9)
    {
        uint8_t bit = (uint8_t)(flags >> 9);
        if ((bit & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(state, argument);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(state, argument);
    }

    struct { void* first; void* second; } pair;
    pair.first = argument;
    state->flags &= 0xFFFFFFEB;
    state->flags |= 0xB;
    *(decltype(pair)*)&state->firstArgument = pair;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Namespace

// @f4 0x14215f9e0
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_QName {
namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
};

namespace GFx {
namespace AS3 {

class Object {
};

class Value {
public:
    void Pick(Object* pObject);
    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances {
namespace fl {

class RegExp : public Object {
};

}  // namespace fl
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x14215f9e0
template <class T>
void Scaleform::GFx::AS3::Value::Pick(Scaleform::Pickable<T> v)
{
    Pick(static_cast<Object*>(v.pV));
}

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl::RegExp>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::RegExp> v);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_QName

// @f4 0x14215f9f0
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_RegExp {
// src: PC_PDB_2019 0x14215f9f0

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object {};
class RegExp : public Object {};

struct PickableRegExp {
    RegExp* pV;
};

class Value {
public:
    // Value::Pick(Object*) keeps a strong reference to the picked object.
    void Pick(Object* pObject);

    void Pick(PickableRegExp v);
};

void Value::Pick(PickableRegExp v) {
    Pick(v.pV);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_RegExp

// @f4 0x14215fa00
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_ThunkFunction {
// The AS3 value is a tagged union: a flags word, an auxiliary pointer and a
// two-word payload.  src: PDB 1.10.155
struct ValueExtra
{
    void* pWeakProxy;
};

union Value1
{
    void* VPtr;
};

union Value2
{
    void* VObj;
};

struct ValueStruct
{
    Value1 _1;
    Value2 _2;
};

union ValueUnion
{
    long double VNumber;
    ValueStruct VS;
};

struct Value
{
    unsigned int Flags;
    ValueExtra Bonus;
    ValueUnion value;
};

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* pValue);   // ReleaseInternal
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* pValue);   // ReleaseWeakRef

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_ThunkFunction(Value* thisPtr, void* pObject)
{
    unsigned int flags = thisPtr->Flags;
    if (static_cast<int>(flags & 0x1F) > 9)
    {
        unsigned char weakRef = static_cast<unsigned char>(flags >> 9);
        if ((weakRef & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(thisPtr);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(thisPtr);
    }

    ValueUnion scratch;
    ValueUnion* pScratch = &scratch;
    ValueStruct payload;
    payload._1.VPtr = pObject;
    payload._2 = pScratch->VS._2;
    thisPtr->Flags &= ~0x10u;
    thisPtr->Flags |= 0xFu;
    thisPtr->value.VS = payload;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_ThunkFunction

// @f4 0x14215fa50
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_XML {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object* apObject);
};

}
}
}

struct ScaleformPickable
{
    Scaleform::GFx::AS3::Object* pV;
};

// src: PC_PDB_2019 0x14215fa50
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_XML(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable aValue)
{
    apThis->Pick(aValue.pV);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_XML

// @f4 0x14215fa60
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_XMLText {
// src: PC_PDB_2019 0x14215fa60

// The Scaleform AS3 value type is not part of the shared headers, so the part of it this
// template instantiation needs is declared here.

namespace Scaleform
{

// A pointer that hands ownership of the object over to the value it is picked into.
template <class T>
class Pickable
{
public:
    T* pV;
};

namespace GFx
{
namespace AS3
{

// The base of every AS3 object.
class Object
{
public:
    virtual void Unk_00();

    unsigned __int64 m_state;     // 0x08
};

// An AS3 value: the type flags, the extra word and the payload.
class Value
{
public:
    // Takes ownership of the object the pickable hands over.
    template <class T>
    void Pick(Pickable<T> v)
    {
        Pick(v.pV);
    }

    void Pick(Object* pObject);

    unsigned long Flags;          // 0x00
    unsigned __int64 Bonus;       // 0x08
    unsigned __int64 value[2];    // 0x10
};

namespace Instances
{
namespace fl
{

// The object this instantiation picks.
class XMLText : public Object
{
public:
    unsigned __int64 m_data;      // 0x10
};

}  // namespace fl
}  // namespace Instances

template void Value::Pick<Instances::fl::XMLText>(Pickable<Instances::fl::XMLText> v);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_XMLText

// @f4 0x14215fa70
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_XML {
// Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_XML: 14 bytes.
// Real name (PC_PDB_2019): Scaleform::GFx::AS3::Value::PickUnsafe<Instances::fl::XMLList>
// Sets this Value to reference the picked object without checks.

namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl { struct XMLList; } }
}}}

namespace Scaleform { namespace GFx { namespace AS3 {

struct PickableXMLList {
    Instances::fl::XMLList* pV;
};

struct ValueExtra {
    uintptr_t data;
};

struct ValueVU {
    uintptr_t pointer;
    ValueExtra extra;
};

struct Value {
    unsigned long Flags;
    uint64_t reserved;
    ValueVU value;
};

// The picked object is stored into a Value by this shared helper.
void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Object(Value* self, PickableXMLList v);

void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_XML(Value* self, PickableXMLList v)
{
    Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Object(self, v);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_XML

// @f4 0x14215fa80
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XMLList {
struct XMLList;
struct Pickable {
    XMLList* pV;
};
struct Value;

extern "C" void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Object(Value* self, Pickable v);

void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XMLList(Value* self, Pickable v) { Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Object(self, v); }
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XMLList

// @f4 0x14215fa90
namespace ns_Scaleform_Alg_QuickSortSafe_AS3_Obj_All {
// src: PC_PDB_2019 0x14215fa90
extern "C" bool Scaleform_Alg_QuickSortSlicedSafe_AS3_Obj_All(void* arr, unsigned long long first, unsigned long long last, const void* cmp);
struct Compare { __m128 a; double b; };
struct Array { void* data; unsigned long long size; };
bool Scaleform_Alg_QuickSortSafe_AS3_Obj_All(Array* arr, const Compare* cmp) {
    Compare local;
    local.a = _mm_loadu_ps((const float*)cmp);
    local.b = _mm_cvtsd_f64(_mm_load_sd((const double*)((const char*)cmp + 0x10)));
    return Scaleform_Alg_QuickSortSlicedSafe_AS3_Obj_All(arr, 0, arr->size, &local);
}
}   // namespace ns_Scaleform_Alg_QuickSortSafe_AS3_Obj_All

// @f4 0x14215fac0
namespace ns_Scaleform_Alg_QuickSortSafe_AS3_Obj_All_2 {
namespace Scaleform {
struct ArrayDefaultPolicy;
template<class A, class B> struct Pair;
template<class T, int Category, class Policy> class ArrayDH {
public:
    T* Data;
    unsigned long long Size;
};
namespace GFx { namespace AS3 {
class Value;
class VM;
namespace Impl {
class CompareValuePtr {
public:
    const bool Desc;
    VM& Vm;
    const Value& Func;
};
}}}
namespace Alg {
template<class Array, class Compare>
bool QuickSortSlicedSafe(Array& arr, unsigned long long start, unsigned long long end, Compare less);
template<class Array, class Compare>
bool QuickSortSafe(Array& arr, Compare less);
}}

// src: PC_PDB_2019 0x14215fac0
template<>
bool Scaleform::Alg::QuickSortSafe(
    Scaleform::ArrayDH<Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>, 2, Scaleform::ArrayDefaultPolicy>& arr,
    Scaleform::GFx::AS3::Impl::CompareValuePtr less)
{
    return QuickSortSlicedSafe(arr, 0, arr.Size, less);
}
}   // namespace ns_Scaleform_Alg_QuickSortSafe_AS3_Obj_All_2

// @f4 0x14215faf0
namespace ns_Scaleform_Alg_QuickSortSafe_AS3_Obj_All_3 {
// src: PC_PDB_2019 0x14215faf0

namespace Scaleform {

struct ArrayDefaultPolicy {
    int unk00;
};

namespace GFx {

namespace AS3 {

class Value {
public:
    int unk00;
};

namespace Impl {

template<class A, class B, class C>
struct Triple {
    A first;
    B second;
    C third;
};

class CompareAsNumber {
public:
    const bool Desc;
};

} // namespace Impl
} // namespace AS3
} // namespace GFx

template<class T, int N, class P>
class ArrayDH {
    void* pData;
    unsigned __int64 uiSize;
    unsigned __int64 uiCapacity;
public:
    unsigned __int64 size() const { return uiSize; }
};

namespace Alg {

template<class C, class Less>
bool QuickSortSlicedSafe(C& arr, unsigned __int64 uStart, unsigned __int64 uEnd, Less less);

} // namespace Alg
} // namespace Scaleform

bool Scaleform_Alg_QuickSortSafe_AS3_Obj_All_2(
    Scaleform::ArrayDH<
        Scaleform::GFx::AS3::Impl::Triple<double, Scaleform::GFx::AS3::Value const*, unsigned long>,
        2,
        Scaleform::ArrayDefaultPolicy
    >& arr,
    Scaleform::GFx::AS3::Impl::CompareAsNumber less)
{
    return Scaleform::Alg::QuickSortSlicedSafe(arr, 0, arr.size(), less);
}
}   // namespace ns_Scaleform_Alg_QuickSortSafe_AS3_Obj_All_3

// @f4 0x14215fb10
namespace ns_Scaleform_Alg_QuickSortSafe_AS3_Obj_All_4 {
struct StackObj30
{
    unsigned short m0; // +0x0
    unsigned char m2; // +0x2
};

struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
    unsigned char m2; // +0x2
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_Alg_QuickSortSlicedSafe_AS3_Obj_All_4(Object2*, int, void*, void*);

void Scaleform_Alg_QuickSortSafe_AS3_Obj_All_3(Object2* apArg1, Object* apArg2)
{
    StackObj30 tmp;
    void* value = apArg1->m8;
    tmp.m0 = apArg2->m0;
    tmp.m2 = apArg2->m2;
    Scaleform_Alg_QuickSortSlicedSafe_AS3_Obj_All_4(apArg1, 0, value, &tmp);
}
}   // namespace ns_Scaleform_Alg_QuickSortSafe_AS3_Obj_All_4
