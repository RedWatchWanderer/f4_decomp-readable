// Functions of Scaleform/gfx/as3/abc/AS3_Abc_ConstPool in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <new>

// @f4 0x1421afe90  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.cpp:158
namespace ns_Scaleform_GFx_AS3_Abc_ConstPool_ctor {
struct ConstPool;

struct ConstPool
{
    uint8_t pad0[0x10];
    void* ConstInt_Data_Data; // +0x10
    void* ConstInt_Data_Size; // +0x18
    void* ConstInt_Data_Policy; // +0x20
    void* ConstUInt_Data_Data; // +0x28
    void* ConstUInt_Data_Size; // +0x30
    void* ConstUInt_Data_Policy; // +0x38
    void* ConstStr_Data_Data; // +0x40
    void* ConstStr_Data_Size; // +0x48
    void* ConstStr_Data_Policy; // +0x50
    void* ConstNamespace_Data_Data; // +0x58
    void* ConstNamespace_Data_Size; // +0x60
    void* ConstNamespace_Data_Policy; // +0x68
    void* const_ns_set_Data_Data; // +0x70
    void* const_ns_set_Data_Size; // +0x78
    void* const_ns_set_Data_Policy; // +0x80
    void* const_multiname_Data_Data; // +0x88
    void* const_multiname_Data_Size; // +0x90
    void* const_multiname_Data_Policy; // +0x98
    int ma0; // +0xa0
    uint8_t pada4[0x4];
    void* any_namespace_NameURI_pStr; // +0xa8
    void* any_namespace_NameURI_Size; // +0xb0
};


ConstPool* Scaleform_GFx_AS3_Abc_ConstPool_ctor(ConstPool* apArg1)
{
    apArg1->ConstInt_Data_Data = 0;
    apArg1->ConstInt_Data_Size = 0;
    apArg1->ConstInt_Data_Policy = 0;
    apArg1->ConstUInt_Data_Data = 0;
    apArg1->ConstUInt_Data_Size = 0;
    apArg1->ConstUInt_Data_Policy = 0;
    apArg1->ConstStr_Data_Data = 0;
    apArg1->ConstStr_Data_Size = 0;
    apArg1->ConstStr_Data_Policy = 0;
    apArg1->ConstNamespace_Data_Data = 0;
    apArg1->ConstNamespace_Data_Size = 0;
    apArg1->ConstNamespace_Data_Policy = 0;
    apArg1->const_ns_set_Data_Data = 0;
    apArg1->const_ns_set_Data_Size = 0;
    apArg1->const_ns_set_Data_Policy = 0;
    apArg1->const_multiname_Data_Data = 0;
    apArg1->const_multiname_Data_Size = 0;
    apArg1->const_multiname_Data_Policy = 0;
    (&apArg1->ma0)[0] = 0;
    apArg1->any_namespace_NameURI_pStr = "";
    apArg1->any_namespace_NameURI_Size = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_ConstPool_ctor

// @f4 0x1421aff10  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:92
namespace ns_Scaleform_GFx_AS3_Abc_NamespaceInfo_ctor_NamespaceKind {
struct NamespaceInfo;
struct StringDataPtr;

struct NamespaceInfo
{
    int Kind; // +0x0
    uint8_t pad4[0x4];
    void* NameURI_pStr; // +0x8
    void* NameURI_Size; // +0x10
};

struct StringDataPtr
{
    void* pStr; // +0x0
    void* Size; // +0x8
};


NamespaceInfo* Scaleform_GFx_AS3_Abc_NamespaceInfo_ctor_NamespaceKind(NamespaceInfo* apArg1, int k, StringDataPtr* uri)
{
    apArg1->Kind = k;
    apArg1->NameURI_pStr = uri->pStr;
    apArg1->NameURI_Size = uri->Size;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_NamespaceInfo_ctor_NamespaceKind

// @f4 0x1421aff30  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.cpp:179
struct Element {
    uint64_t unk00;
};

struct Holder {
    void* unk00;
    Element* Doubles;
};

float Scaleform_GFx_AS3_Abc_ReadDouble_unsigned_char(Element** element, uint64_t index);

float Scaleform_GFx_AS3_Abc_ConstPool_GetDouble(Holder* holder, uint64_t index)
{
    if (index != 0)
    {
        Element* element = &holder->Doubles[index - 1];
        return Scaleform_GFx_AS3_Abc_ReadDouble_unsigned_char(&element, index);
    }
    return 0.0f;
}

// @f4 0x1421aff70  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.cpp:197
namespace ns_Scaleform_GFx_AS3_Abc_NamespaceSetInfo_GetSize {
// src: PC_PDB_2019 0x1421aff70
// Scaleform::GFx::AS3::Abc::NamespaceSetInfo::GetSize

extern "C" int Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(const unsigned char*& p);

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

class NamespaceSetInfo
{
public:
    unsigned __int64 GetSize() const;

private:
    const unsigned char* Data;   // 0x00
};

} } } } // namespace Scaleform::GFx::AS3::Abc

unsigned __int64 Scaleform::GFx::AS3::Abc::NamespaceSetInfo::GetSize() const
{
    const unsigned char* ptr = Data;
    return static_cast<unsigned int>(Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(ptr));
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_NamespaceSetInfo_GetSize

// @f4 0x1421aff90  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.cpp:27
namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsBoolean {
// src: PC_PDB_2019 0x1421b0270

extern "C" int strncmp_2(const char* s1, const char* s2, size_t n);

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    size_t Size;

    StringDataPtr(const char* pstr, size_t sz) : pStr(pstr), Size(sz) {}

    bool operator==(const StringDataPtr& other) const {
        if (Size == other.Size) {
            if (other.pStr == pStr) {
                return true;
            }
            if (pStr && strncmp_2(pStr, other.pStr, Size) == 0) {
                return true;
            }
        }
        return false;
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

enum MultinameKind {
    MN_QName = 0,
    MN_RTQName = 1
};

template <class T>
int ReadU30(const T*& ptr);

template <class T>
Scaleform::StringDataPtr ReadStringPtr(const T*& ptr, size_t size);

struct StringView {
    const unsigned char* Data;

    Scaleform::StringDataPtr ToStringDataPtr() const {
        const unsigned char* ptr = Data;
        if (!ptr) {
            return Scaleform::StringDataPtr("", 0);
        }
        int len = ReadU30<unsigned char>(ptr);
        return ReadStringPtr<unsigned char>(ptr, static_cast<size_t>(static_cast<intptr_t>(len)));
    }
};

struct NamespaceInfo {
    uint32_t Kind;
    uint32_t pad04;
    const char* NameURI_pStr;
    size_t NameURI_Size;
};

class ConstPool {
public:
    uint8_t pad00[0x40];
    StringView* ConstStr_Data_Data;
    uint64_t pad48;
    uint64_t pad50;
    NamespaceInfo* ConstNamespace_Data_Data;
    uint8_t pad60[0x40];
    NamespaceInfo any_namespace;

    const NamespaceInfo& GetNamespace(intptr_t ind) const {
        if (ind == 0) {
            return any_namespace;
        }
        return ConstNamespace_Data_Data[ind];
    }
};

class Multiname {
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;

    bool IsQName() const {
        int k = Kind & 3;
        return k == MN_QName || k == MN_RTQName;
    }

    Scaleform::StringDataPtr GetName(const ConstPool& cp) const {
        return cp.ConstStr_Data_Data[static_cast<uint32_t>(NameIndex)].ToStringDataPtr();
    }

    bool IsBoolean(const ConstPool& cp) const;
};

bool Multiname::IsBoolean(const ConstPool& cp) const {
    if (IsQName()) {
        Scaleform::StringDataPtr name = GetName(cp);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if ((ns.Kind & ~4u) == 0 && ns.NameURI_Size == 0) {
            if (name == Scaleform::StringDataPtr("Boolean", 7)) {
                return true;
            }
        }
    }
    return false;
}

}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsBoolean

// @f4 0x1421b0070  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.cpp:108
#pragma push_macro("strncmp")
namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsFixedNumType {
extern "C" int strncmp_2(const char*, const char*, unsigned __int64);
#define strncmp strncmp_2

// src: PC_PDB_2019 0x1421b0070
// Scaleform::GFx::AS3::Abc::Multiname::IsFixedNumType(ConstPool const&) const

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    unsigned __int64 Size;
    StringDataPtr() {}
    StringDataPtr(const char* p) : pStr(p), Size(0) {}
    StringDataPtr(const char* p, unsigned __int64 s) : pStr(p), Size(s) {}
    bool IsEmpty() const { return Size == 0; }

    bool operator==(const StringDataPtr& other) const
    {
        return (other.Size == Size &&
                (other.pStr == pStr ||
                 (pStr && other.pStr && strncmp(pStr, other.pStr, Size) == 0)));
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

class ConstPool;

template <class T> int ReadU30(const T*& data);
template <class T> StringDataPtr ReadStringPtr(const T*& data, unsigned __int64 size);

enum NamespaceKind : unsigned int {
    NS_Undefined = 0xffffffffu,
    NS_Public = 0,
    NS_Explicit = 4,
};

enum MultinameKindBits : unsigned int {
    MN_NS_Mask = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime = 0x01,
};

class StringView {
public:
    const unsigned char* Data;
};

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };
template <class T> struct ArrayLH_POD { T* Data; unsigned __int64 Size; ArrayDefaultPolicy Policy; };

class NamespaceInfo {
public:
    NamespaceKind Kind;
    char pad[4];
    StringDataPtr NameURI;
    bool IsPublic() const { return IsUserDefined(); }
    bool IsUserDefined() const { return GetKind() == NS_Explicit || GetKind() == NS_Public; }
    NamespaceKind GetKind() const { return Kind; }
    const StringDataPtr& GetNameURI() const { return NameURI; }
};

class Multiname {
public:
    int Ind;
    int NextIndex;
    unsigned int NameIndex;
    unsigned int Kind;

    bool IsQName() const
    {
        const MultinameKindBits bits = (MultinameKindBits)(Kind & MN_NS_Mask);
        return bits == MN_NS_Qualified || bits == MN_NS_Runtime;
    }
    StringDataPtr GetName(const ConstPool& cp) const;
    const NamespaceInfo& GetNamespace(const ConstPool& cp) const;
    bool IsFixedNumType(const ConstPool& cp) const;
};

class ConstPool {
public:
    unsigned long DoubleCount;
    const unsigned char* Doubles;
    ArrayLH_POD<long> ConstInt;
    ArrayLH_POD<unsigned long> ConstUInt;
    ArrayLH_POD<StringView> ConstStr;
    ArrayLH_POD<NamespaceInfo> ConstNamespace;
    char pad[0x30];
    NamespaceInfo any_namespace;

    const NamespaceInfo& GetNamespace(unsigned __int64 ind) const
    {
        if (!ind)
            return any_namespace;
        return ConstNamespace.Data[ind];
    }
};

inline StringDataPtr Multiname::GetName(const ConstPool& cp) const
{
    const unsigned char* d = cp.ConstStr.Data[NameIndex].Data;
    if (d == 0)
        return "";
    const int size = ReadU30(d);
    return ReadStringPtr(d, size);
}

inline const NamespaceInfo& Multiname::GetNamespace(const ConstPool& cp) const
{
    return cp.GetNamespace(Ind);
}

bool Multiname::IsFixedNumType(const ConstPool& cp) const
{
    bool result = false;

    if (IsQName())
    {
        const StringDataPtr name = GetName(cp);
        const NamespaceInfo& ns = GetNamespace(cp);

        if (ns.IsPublic() && ns.GetNameURI().IsEmpty())
        {
            const char* p = name.pStr;
            unsigned __int64 sz = name.Size;
            result = (name == StringDataPtr("int", 3) || StringDataPtr(p, sz) == StringDataPtr("uint", 4));
        }
    }

    return result;
}

} // namespace Abc
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsFixedNumType
#pragma pop_macro("strncmp")

// @f4 0x1421b0190  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.cpp:43
namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsInt {
// src: PC_PDB_2019 0x1421b0270

extern "C" int strncmp_2(const char* s1, const char* s2, size_t n);

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    size_t Size;

    StringDataPtr(const char* pstr, size_t sz) : pStr(pstr), Size(sz) {}

    bool operator==(const StringDataPtr& other) const {
        if (Size == other.Size) {
            if (other.pStr == pStr) {
                return true;
            }
            if (pStr && strncmp_2(pStr, other.pStr, Size) == 0) {
                return true;
            }
        }
        return false;
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

enum MultinameKind {
    MN_QName = 0,
    MN_RTQName = 1
};

template <class T>
int ReadU30(const T*& ptr);

template <class T>
Scaleform::StringDataPtr ReadStringPtr(const T*& ptr, size_t size);

struct StringView {
    const unsigned char* Data;

    Scaleform::StringDataPtr ToStringDataPtr() const {
        const unsigned char* ptr = Data;
        if (!ptr) {
            return Scaleform::StringDataPtr("", 0);
        }
        int len = ReadU30<unsigned char>(ptr);
        return ReadStringPtr<unsigned char>(ptr, static_cast<size_t>(static_cast<intptr_t>(len)));
    }
};

struct NamespaceInfo {
    uint32_t Kind;
    uint32_t pad04;
    const char* NameURI_pStr;
    size_t NameURI_Size;
};

class ConstPool {
public:
    uint8_t pad00[0x40];
    StringView* ConstStr_Data_Data;
    uint64_t pad48;
    uint64_t pad50;
    NamespaceInfo* ConstNamespace_Data_Data;
    uint8_t pad60[0x40];
    NamespaceInfo any_namespace;

    const NamespaceInfo& GetNamespace(intptr_t ind) const {
        if (ind == 0) {
            return any_namespace;
        }
        return ConstNamespace_Data_Data[ind];
    }
};

class Multiname {
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;

    bool IsQName() const {
        int k = Kind & 3;
        return k == MN_QName || k == MN_RTQName;
    }

    Scaleform::StringDataPtr GetName(const ConstPool& cp) const {
        return cp.ConstStr_Data_Data[static_cast<uint32_t>(NameIndex)].ToStringDataPtr();
    }

    bool IsInt(const ConstPool& cp) const;
};

bool Multiname::IsInt(const ConstPool& cp) const {
    if (IsQName()) {
        Scaleform::StringDataPtr name = GetName(cp);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if ((ns.Kind & ~4u) == 0 && ns.NameURI_Size == 0) {
            if (name == Scaleform::StringDataPtr("int", 3)) {
                return true;
            }
        }
    }
    return false;
}

}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsInt

// @f4 0x1421b0270  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.cpp:75
namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsNumber {
// src: PC_PDB_2019 0x1421b0270

extern "C" int strncmp_2(const char* s1, const char* s2, size_t n);

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    size_t Size;

    StringDataPtr(const char* pstr, size_t sz) : pStr(pstr), Size(sz) {}

    bool operator==(const StringDataPtr& other) const {
        if (Size == other.Size) {
            if (other.pStr == pStr) {
                return true;
            }
            if (pStr && strncmp_2(pStr, other.pStr, Size) == 0) {
                return true;
            }
        }
        return false;
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

enum MultinameKind {
    MN_QName = 0,
    MN_RTQName = 1
};

template <class T>
int ReadU30(const T*& ptr);

template <class T>
Scaleform::StringDataPtr ReadStringPtr(const T*& ptr, size_t size);

struct StringView {
    const unsigned char* Data;

    Scaleform::StringDataPtr ToStringDataPtr() const {
        const unsigned char* ptr = Data;
        if (!ptr) {
            return Scaleform::StringDataPtr("", 0);
        }
        int len = ReadU30<unsigned char>(ptr);
        return ReadStringPtr<unsigned char>(ptr, static_cast<size_t>(static_cast<intptr_t>(len)));
    }
};

struct NamespaceInfo {
    uint32_t Kind;
    uint32_t pad04;
    const char* NameURI_pStr;
    size_t NameURI_Size;
};

class ConstPool {
public:
    uint8_t pad00[0x40];
    StringView* ConstStr_Data_Data;
    uint64_t pad48;
    uint64_t pad50;
    NamespaceInfo* ConstNamespace_Data_Data;
    uint8_t pad60[0x40];
    NamespaceInfo any_namespace;

    const NamespaceInfo& GetNamespace(intptr_t ind) const {
        if (ind == 0) {
            return any_namespace;
        }
        return ConstNamespace_Data_Data[ind];
    }
};

class Multiname {
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;

    bool IsQName() const {
        int k = Kind & 3;
        return k == MN_QName || k == MN_RTQName;
    }

    Scaleform::StringDataPtr GetName(const ConstPool& cp) const {
        return cp.ConstStr_Data_Data[static_cast<uint32_t>(NameIndex)].ToStringDataPtr();
    }

    bool IsNumber(const ConstPool& cp) const;
};

bool Multiname::IsNumber(const ConstPool& cp) const {
    if (IsQName()) {
        Scaleform::StringDataPtr name = GetName(cp);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if ((ns.Kind & ~4u) == 0 && ns.NameURI_Size == 0) {
            if (name == Scaleform::StringDataPtr("Number", 6)) {
                return true;
            }
        }
    }
    return false;
}

}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsNumber

// @f4 0x1421b0350  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.cpp:124
#pragma push_macro("strncmp")
namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsNumericType {
extern "C" int strncmp_2(const char*, const char*, unsigned __int64);
#define strncmp strncmp_2

// src: PC_PDB_2019 0x1421b0350
// Scaleform::GFx::AS3::Abc::Multiname::IsNumericType(ConstPool const&) const

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    unsigned __int64 Size;
    StringDataPtr() {}
    StringDataPtr(const char* p, unsigned __int64 s) : pStr(p), Size(s) {}
    bool IsEmpty() const { return Size == 0; }

    bool operator==(const StringDataPtr& other) const
    {
        return (other.Size == Size &&
                (other.pStr == pStr ||
                 (pStr && other.pStr && strncmp(pStr, other.pStr, Size) == 0)));
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

class ConstPool;

template <class T> int ReadU30(const T*& data);
template <class T> StringDataPtr ReadStringPtr(const T*& data, unsigned __int64 size);

enum MultinameKindBits : unsigned int {
    MN_NS_Mask = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime = 0x01,
};

enum NamespaceKind : unsigned int {
    NS_Public = 0,
    NS_Explicit = 4,
};

class StringView {
public:
    unsigned __int64 Data;
};

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };
template <class T> struct ArrayLH_POD { T* Data; unsigned __int64 Size; ArrayDefaultPolicy Policy; };

class NamespaceInfo {
public:
    NamespaceKind Kind;
    char pad[4];
    StringDataPtr NameURI;
    bool IsPublic() const { return Kind == NS_Explicit || Kind == NS_Public; }
    const StringDataPtr& GetNameURI() const { return NameURI; }
};

class Multiname {
public:
    int Ind;
    int NextIndex;
    unsigned int NameIndex;
    unsigned int Kind;

    bool IsFixedNumType(const ConstPool& cp) const;
    bool IsNumericType(const ConstPool& cp) const;
};

class ConstPool {
public:
    unsigned long DoubleCount;
    const unsigned char* Doubles;
    ArrayLH_POD<long> ConstInt;
    ArrayLH_POD<unsigned long> ConstUInt;
    ArrayLH_POD<StringView> ConstStr;
    ArrayLH_POD<NamespaceInfo> ConstNamespace;
    char pad[0x30];
    NamespaceInfo any_namespace;

    const NamespaceInfo& GetNamespace(unsigned __int64 ind) const
    {
        if (!ind)
            return any_namespace;
        return ConstNamespace.Data[ind];
    }
};

static inline bool isQName(unsigned int kind)
{
    unsigned int bits = kind & MN_NS_Mask;
    return bits == MN_NS_Qualified || bits == MN_NS_Runtime;
}

static inline StringDataPtr toStringDataPtr(const unsigned char* d)
{
    if (!d)
        return StringDataPtr("", 0);
    int size = ReadU30<unsigned char>(d);
    return ReadStringPtr<unsigned char>(d, size);
}

bool Multiname::IsNumericType(const ConstPool& cp) const
{
    bool result = IsFixedNumType(cp);
    if (result)
        goto done;
    if (isQName(Kind))
    {
        StringDataPtr name = toStringDataPtr((const unsigned char*)cp.ConstStr.Data[NameIndex].Data);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if (ns.IsPublic() && ns.GetNameURI().IsEmpty())
            result = (name == StringDataPtr("Number", 6));
    }
done:
    return result;
}

} // namespace Abc
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsNumericType
#pragma pop_macro("strncmp")

// @f4 0x1421b05b0  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.cpp:91
namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsString {
// src: PC_PDB_2019 0x1421b0270

extern "C" int strncmp_2(const char* s1, const char* s2, size_t n);

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    size_t Size;

    StringDataPtr(const char* pstr, size_t sz) : pStr(pstr), Size(sz) {}

    bool operator==(const StringDataPtr& other) const {
        if (Size == other.Size) {
            if (other.pStr == pStr) {
                return true;
            }
            if (pStr && strncmp_2(pStr, other.pStr, Size) == 0) {
                return true;
            }
        }
        return false;
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

enum MultinameKind {
    MN_QName = 0,
    MN_RTQName = 1
};

template <class T>
int ReadU30(const T*& ptr);

template <class T>
Scaleform::StringDataPtr ReadStringPtr(const T*& ptr, size_t size);

struct StringView {
    const unsigned char* Data;

    Scaleform::StringDataPtr ToStringDataPtr() const {
        const unsigned char* ptr = Data;
        if (!ptr) {
            return Scaleform::StringDataPtr("", 0);
        }
        int len = ReadU30<unsigned char>(ptr);
        return ReadStringPtr<unsigned char>(ptr, static_cast<size_t>(static_cast<intptr_t>(len)));
    }
};

struct NamespaceInfo {
    uint32_t Kind;
    uint32_t pad04;
    const char* NameURI_pStr;
    size_t NameURI_Size;
};

class ConstPool {
public:
    uint8_t pad00[0x40];
    StringView* ConstStr_Data_Data;
    uint64_t pad48;
    uint64_t pad50;
    NamespaceInfo* ConstNamespace_Data_Data;
    uint8_t pad60[0x40];
    NamespaceInfo any_namespace;

    const NamespaceInfo& GetNamespace(intptr_t ind) const {
        if (ind == 0) {
            return any_namespace;
        }
        return ConstNamespace_Data_Data[ind];
    }
};

class Multiname {
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;

    bool IsQName() const {
        int k = Kind & 3;
        return k == MN_QName || k == MN_RTQName;
    }

    Scaleform::StringDataPtr GetName(const ConstPool& cp) const {
        return cp.ConstStr_Data_Data[static_cast<uint32_t>(NameIndex)].ToStringDataPtr();
    }

    bool IsString(const ConstPool& cp) const;
};

bool Multiname::IsString(const ConstPool& cp) const {
    if (IsQName()) {
        Scaleform::StringDataPtr name = GetName(cp);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if ((ns.Kind & ~4u) == 0 && ns.NameURI_Size == 0) {
            if (name == Scaleform::StringDataPtr("String", 6)) {
                return true;
            }
        }
    }
    return false;
}

}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsString

// @f4 0x1421b0690  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.cpp:59
#pragma push_macro("strncmp")
namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsUInt {
extern "C" int strncmp_2(const char*, const char*, unsigned __int64);
#define strncmp strncmp_2

// src: PC_PDB_2019 0x1421b0690
// Scaleform::GFx::AS3::Abc::Multiname::IsUInt(ConstPool const&) const

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    unsigned __int64 Size;
    StringDataPtr() {}
    StringDataPtr(const char* p, unsigned __int64 s) : pStr(p), Size(s) {}
    bool IsEmpty() const { return Size == 0; }

    bool operator==(const StringDataPtr& other) const
    {
        return (other.Size == Size &&
                (other.pStr == pStr ||
                 (pStr && other.pStr && strncmp(pStr, other.pStr, Size) == 0)));
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

class ConstPool;

template <class T> int ReadU30(const T*& data);
template <class T> StringDataPtr ReadStringPtr(const T*& data, unsigned __int64 size);

enum MultinameKindBits : unsigned int {
    MN_NS_Mask = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime = 0x01,
};

enum NamespaceKind : unsigned int {
    NS_Public = 0,
    NS_Explicit = 4,
};

class StringView {
public:
    unsigned __int64 Data;
};

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };
template <class T> struct ArrayLH_POD { T* Data; unsigned __int64 Size; ArrayDefaultPolicy Policy; };

class NamespaceInfo {
public:
    NamespaceKind Kind;
    char pad[4];
    StringDataPtr NameURI;
    bool IsPublic() const { return Kind == NS_Explicit || Kind == NS_Public; }
    const StringDataPtr& GetNameURI() const { return NameURI; }
};

class Multiname {
public:
    int Ind;
    int NextIndex;
    unsigned int NameIndex;
    unsigned int Kind;

    bool IsUInt(const ConstPool& cp) const;
};

class ConstPool {
public:
    unsigned long DoubleCount;
    const unsigned char* Doubles;
    ArrayLH_POD<long> ConstInt;
    ArrayLH_POD<unsigned long> ConstUInt;
    ArrayLH_POD<StringView> ConstStr;
    ArrayLH_POD<NamespaceInfo> ConstNamespace;
    char pad[0x30];
    NamespaceInfo any_namespace;

    const NamespaceInfo& GetNamespace(unsigned __int64 ind) const
    {
        if (!ind)
            return any_namespace;
        return ConstNamespace.Data[ind];
    }
};

static inline bool isQName(unsigned int kind)
{
    unsigned int bits = kind & MN_NS_Mask;
    return bits == MN_NS_Qualified || bits == MN_NS_Runtime;
}

static inline StringDataPtr toStringDataPtr(const unsigned char* d)
{
    if (!d)
        return StringDataPtr("", 0);
    int size = ReadU30<unsigned char>(d);
    return ReadStringPtr<unsigned char>(d, size);
}

bool Multiname::IsUInt(const ConstPool& cp) const
{
    bool result = false;
    if (isQName(Kind))
    {
        StringDataPtr name = toStringDataPtr((const unsigned char*)cp.ConstStr.Data[NameIndex].Data);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if (ns.IsPublic() && ns.GetNameURI().IsEmpty())
            result = (name == StringDataPtr("uint", 4));
    }
    return result;
}

} // namespace Abc
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsUInt
#pragma pop_macro("strncmp")

// @f4 0x1421b0770  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.cpp:168
namespace ns_Scaleform_GFx_AS3_Abc_StringView_ToStringDataPtr {
struct Scaleform_GFx_AS3_Abc_StringView;
struct Scaleform_StringDataPtr;

struct Scaleform_GFx_AS3_Abc_StringView
{
    void* Data; // +0x0
};

struct Scaleform_StringDataPtr
{
    void* __restrict pStr; // +0x0
    void* Size; // +0x8
};

void Scaleform_GFx_AS3_Abc_ReadStringPtr_unsigned_char(void*, void*, __int64);
int Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(void*, Scaleform_StringDataPtr*);

void* Scaleform_GFx_AS3_Abc_StringView_ToStringDataPtr(Scaleform_GFx_AS3_Abc_StringView* apArg1, Scaleform_StringDataPtr* __restrict apArg2)
{
    void* tmp;
    tmp = apArg1->Data;
    if (apArg1->Data == 0)
    {
        apArg2->pStr = "";
        apArg2->Size = 0;
        return apArg2;
    }
    Scaleform_GFx_AS3_Abc_ReadStringPtr_unsigned_char(apArg2, &tmp, (__int64)(Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(&tmp, apArg2)));
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_StringView_ToStringDataPtr
