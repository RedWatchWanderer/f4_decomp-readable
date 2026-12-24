// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x1420516c0
namespace ns_Scaleform_AsString_long {
extern const char string_2439[];
namespace Scaleform {
class String {
    void* data;
public:
    String();
    String(const String&);
    ~String();
};
class MsgFormat {
public:
    class Sink {
        int type;
        String* output;
        size_t capacity;
    public:
        Sink(String& string) : type(0), output(&string) {}
    };
    MsgFormat(const Sink&);
    virtual ~MsgFormat();
    void Parse(const char*);
    template<class T> void FormatD1(const T&);
    void FinishFormatD();
    void* output;
    size_t resultSize;
    char formatStorage[0x3e8];
};
// src: PC_PDB_2019 0x1420516c0
template<class T> String AsString(const T& value) {
    String result;
    MsgFormat format(result);
    format.Parse(string_2439);
    format.FormatD1(value);
    format.FinishFormatD();
    return result;
}
template String AsString<long>(const long&);
}
}   // namespace ns_Scaleform_AsString_long

// @f4 0x142051800
namespace ns_Scaleform_AsString_double {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

class String
{
public:
    String();

    UPInt HeapTypeBits;
};

// src: PC_PDB_2019 (Scaleform::MsgFormat; layout from its constructor 0x1421b5ae0, only StrSize is read here)
class MsgFormat
{
public:
    // src: PC_PDB_2019 (Scaleform::MsgFormat::Sink, 24 bytes)
    class Sink
    {
    public:
        enum DataType
        {
            tStr,
            tStrDataPtr,
            tDataPtr
        };
        union SinkDataType
        {
            void* pStr;
            struct
            {
                char* pStr;
                UPInt Size;
            } DataPtr;
        };

        Sink(String& str) : Type(tStr) { SinkData.pStr = &str; }

        DataType Type;          // 00
        SinkDataType SinkData;  // 08
    };

    MsgFormat(const Sink& result);
    virtual ~MsgFormat();

    void Parse(const char* fmt);
    template <typename T> void FormatD1(const T& v);
    void FinishFormatD();

    UPInt GetStrSize() const { return StrSize; }

    unsigned short EscapeChar;      // 08 '%'
    unsigned short Flags;           // 0a
    unsigned int ArgRange;          // 0c
    UPInt StrSize;                  // 10
    UPInt FirstArgNum;              // 18
    UPInt NonPosParamNum;           // 20
    Sink Result;                    // 28
    UPInt Records[0x34];            // 40 parsed format records
    char Buffer[0x208];             // 1e0 inline string storage
    char* pBuffer;                  // 3e8
    UPInt BufferSize;               // 3f0
};


// "{0}"
extern const char string_2439[];

template <typename T> String AsString(const T& v);

// src: PC_PDB_2019 0x142051800
template <> String AsString<double>(const double& v)
{
    String result;
    MsgFormat parsed(result);
    parsed.Parse(string_2439);
    parsed.FormatD1(v);
    parsed.FinishFormatD();
    return result;
}

}  // namespace Scaleform
}   // namespace ns_Scaleform_AsString_double

// @f4 0x1420520c0
namespace ns_Scaleform_Format_int {
struct Sink;
struct Formatter;

void Scaleform_MsgFormat_ctor(Formatter* self, const Sink& sink);
void Scaleform_MsgFormat_dtor(Formatter* self);
void Scaleform_MsgFormat_Parse(Formatter* self, const char* format);
void Scaleform_MsgFormat_FormatD1_int(Formatter* self, const int& value);
void Scaleform_MsgFormat_FinishFormatD(Formatter* self);

// Message formatter working in its own on-stack storage.
struct Formatter
{
    Formatter(const Sink& sink) { Scaleform_MsgFormat_ctor(this, sink); }
    ~Formatter() { Scaleform_MsgFormat_dtor(this); }

    void* vtable;
    uint64_t unk08;
    uint64_t length;
    char storage[0x3e8];
};

// Formats one integer argument into the sink and returns the length of the text produced.
uint64_t Scaleform_Format_int(const Sink& sink, const char* format, const int& value)
{
    Formatter formatter(sink);
    Scaleform_MsgFormat_Parse(&formatter, format);
    Scaleform_MsgFormat_FormatD1_int(&formatter, value);
    Scaleform_MsgFormat_FinishFormatD(&formatter);
    return formatter.length;
}
}   // namespace ns_Scaleform_Format_int

// @f4 0x142052300
namespace ns_Scaleform_Format_char {
// src: PC_PDB_2019 0x142052300
namespace Scaleform {

class MsgFormat
{
public:
    class Sink
    {
    public:
        int Type;
        void* SinkData[2];
    };
    MsgFormat(const Sink& r);
    virtual ~MsgFormat();
    void Parse(const char* fmt);
    void FinishFormatD();
    template <typename T> void FormatD1(const T& v);
    unsigned __int64 GetStrSize() const { return StrSize; }

    void* pad0;
    unsigned __int64 StrSize;
    char pad[0x3e8];
};

template <typename T1>
unsigned __int64 Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1)
{
    MsgFormat parsed_format(result);
    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}

template unsigned __int64 Format<const char*>(const MsgFormat::Sink& result, const char* fmt, const char* const& v1);

}
}   // namespace ns_Scaleform_Format_char

// @f4 0x142052390
namespace ns_Scaleform_Format_Scaleform_StringDataPtr_char {
// src: PC_PDB_2019 0x142052390
namespace Scaleform {

class StringDataPtr { public: const char* pStr; unsigned __int64 Size; };

class MsgFormat
{
public:
    class Sink
    {
    public:
        int Type;
        void* SinkData[2];
    };
    MsgFormat(const Sink& r);
    virtual ~MsgFormat();
    void Parse(const char* fmt);
    void FinishFormatD();
    template <typename T> void FormatD1(const T& v);
    unsigned __int64 GetStrSize() const { return StrSize; }

    void* pad0;
    unsigned __int64 StrSize;
    char pad[0x3e8];
};

template <typename T1>
unsigned __int64 Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1)
{
    MsgFormat parsed_format(result);
    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}

template <typename T1, typename T2>
unsigned __int64 Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1, const T2& v2)
{
    MsgFormat parsed_format(result);
    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}

template unsigned __int64 Format<StringDataPtr, const char*>(const MsgFormat::Sink& result, const char* fmt, const StringDataPtr& v1, const char* const& v2);

}
}   // namespace ns_Scaleform_Format_Scaleform_StringDataPtr_char

// @f4 0x142072630
namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_int {
namespace Scaleform
{

class String
{
public:
    const char* pData;
    int64_t     length;
};

class StringBuffer
{
public:
    void AppendString(const char* pstr, int64_t length);
};

extern void* Scaleform_String_InitStruct_vftable;

class Formatter
{
public:
    virtual ~Formatter();
    virtual void Convert();

private:
    void* reserved0;
    void* reserved8;
};

class LongFormatter : public Formatter
{
public:
    LongFormatter(int value);
    virtual void Convert();

    void* vtable;
    char  text[0x40];

    void GetResult(String* result);
};

} // namespace Scaleform

void* Scaleform_operator_shl_Scaleform_StringBuffer_int(Scaleform::StringBuffer* buffer, int value)
{
    Scaleform::LongFormatter formatter(value);
    formatter.Convert();

    Scaleform::String result;
    formatter.GetResult(&result);

    buffer->AppendString(result.pData, result.length);
    formatter.vtable = &Scaleform::Scaleform_String_InitStruct_vftable;
    return buffer;
}
}   // namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_int

// @f4 0x142080860
namespace ns_Scaleform_GFx_AS3_AsString_Scaleform_GFx_AS3_Value_Scaleform_GFx_AS3_StringManager {
// src: PC_PDB_2019 0x142080860 (function name, parameter names, the locals r and result)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (structs AtomicOpsRawBase, AtomicOpsRaw_4ByteImpl, AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>,
    // AtomicOpsRaw<4> and the class template AtomicOps with its ExchangeAdd_NoSync); the raw layers are the library's
    // atomic back ends, written with the intrinsic at the lowest level
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        static long ExchangeAdd_NoSync(volatile long* target, long delta) { return _InterlockedExchangeAdd(target, delta); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw;

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class T>
    class AtomicOps
    {
    public:
        typedef AtomicOpsRaw<sizeof(T)> Raw;

        union ValueAndRaw
        {
            T asValue;
            long asRaw;
        };

        static T ExchangeAdd_NoSync(volatile T* target, T delta)
        {
            ValueAndRaw amount;

            amount.asValue = delta;
            amount.asRaw = Raw::ExchangeAdd_NoSync(target, amount.asRaw);
            return amount.asValue;
        }
    };

    // src: PDB 1.10.155 (function name): the C string length through the runtime's strlen
    inline unsigned __int64 SFstrlen(const char* text)
    {
        return strlen(text);
    }

    // src: PDB 1.10.155 (class, struct DataDesc with Release, GetLengthFlagBit and GetSize, the member union, the
    // constructors, the destructor, GetData, the conversion to a C string, ToCStr, GetSize, the struct InitStruct, the
    // heap type enumeration)
    class String
    {
    protected:
        struct DataDesc
        {
            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Memory::Free(this);
            }

            // the length flag is the top bit of the size (a literal shift, the PDB lacks the enumerator)
            static unsigned __int64 GetLengthFlagBit() { return static_cast<unsigned __int64>(1) << 63; }
            unsigned __int64 GetSize() const { return Size & ~GetLengthFlagBit(); }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        // the data pointer's low bits hold the heap type
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };

        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        // the descriptor with the heap type bits cleared
        DataDesc* GetData() const
        {
            DataDescUnion word;

            word.pData = pData;
            word.HeapTypeBits = (word.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return word.pData;
        }

    public:
        struct InitStruct
        {
            virtual ~InitStruct();
            virtual void InitString(char*, unsigned __int64) const = 0;
        };

        String();
        String(const char* first, const char* second, const char* third = 0);
        ~String() { GetData()->Release(); }

        operator const char*() const { return GetData()->Data; }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }
    };

    class StringBuffer;

    // src: PDB 1.10.155 (class, base InitStruct, the nested Sink with its DataType and SinkDataType, the constructor from a
    // sink, the destructor, InitString, Parse, FormatD1, FinishFormatD, GetStrSize, the member StrSize); the members between
    // are gaps
    class MsgFormat : private String::InitStruct
    {
    public:
        class Sink
        {
        public:
            enum DataType
            {
                tStr = 0,
                tStrBuffer = 1,
                tDataPtr = 2
            };

            union SinkDataType
            {
                SinkDataType(String& text) : pStr(&text) {}

                String* pStr;
                StringBuffer* pStrBuffer;
                unsigned char unknown000[0x10];
            };

            Sink(String& text) : Type(tStr), SinkData(text) {}

            DataType Type;
            SinkDataType SinkData;
        };

        MsgFormat(const Sink& out);
        virtual ~MsgFormat();
        virtual void InitString(char*, unsigned __int64) const;

        void Parse(const char* pattern);

        template <class Datum>
        void FormatD1(const Datum& arg);

        void FinishFormatD();

        unsigned __int64 GetStrSize() const { return StrSize; }

    private:
        unsigned char unknown008[0x8];
        unsigned __int64 StrSize;
        unsigned char unknown018[0x3e0];
    };

    // The formatter's one-argument Format and the AsString of a value, as the library's formatter header defines them
    // (templates outside the class): the value is formatted by the pattern "{0}" into a new String
    // src: PC_PDB_2019 0x142052150 and 0x1420521e0 (function name; the kept copies of the long and unsigned long instances)
    template <typename Datum>
    inline unsigned __int64 Format(const MsgFormat::Sink& out, const char* pattern, const Datum& arg)
    {
        MsgFormat formatter(out);

        formatter.Parse(pattern);
        formatter.FormatD1(arg);
        formatter.FinishFormatD();
        return formatter.GetStrSize();
    }

    // src: PC_PDB_2019 0x1420516c0 and 0x142051760 (function name; the kept copies of the long and unsigned long instances)
    template <typename Number>
    String AsString(const Number& number)
    {
        String text;

        Format(text, "{0}", number);
        return text;
    }

    // src: PDB 1.10.155 (function name): a C string followed by a String's text, as the library's header defines it
    inline String operator+(const char* head, const String& tail)
    {
        return String(head, tail);
    }

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, IsEmpty)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            bool IsEmpty() const { return pNode->Size == 0; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, the three
        // Append overloads, the two += and the two + operators)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& source) : ASConstString(source.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void Append(const char* text, unsigned __int64 length);
            void Append(const char* text) { Append(text, strlen(text)); }
            void Append(const ASString& tail);

            void operator+=(const char* text) { Append(text); }
            void operator+=(const ASString& tail) { Append(tail); }
            ASString operator+(const char* text) const;
            ASString operator+(const ASString& tail) const;
        };

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, CreateEmptyString, CreateString,
        // CreateConstString, CreateStringNode, CreateConstStringNode, GetEmptyStringNode)
        class ASStringManager
        {
            friend class ASString;

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];

        public:
            // the shared empty string
            ASString CreateEmptyString() { return ASString(GetEmptyStringNode()); }

            // an interned string of a String's text
            ASString CreateString(const String& text) { return ASString(CreateStringNode(text.ToCStr(), text.GetSize())); }

            // an interned string over constant text the manager does not copy
            ASString CreateConstString(const char* text) { return ASString(CreateConstStringNode(text, SFstrlen(text), 0)); }

            ASStringNode* CreateStringNode(const char* text, unsigned __int64 length);
            ASStringNode* CreateConstStringNode(const char* text, unsigned __int64 length, unsigned long stringFlags);

            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
        // GetBuiltin, CreateConstString, CreateString, CreateEmptyString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;

        public:
            const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin kind) const { return Builtins[kind]; }

            // a builtin's holder read as the string it holds
            const ASString& GetBuiltin(Builtin kind) const { return (const ASString&)GetBuiltinNodeHolder(kind); }

            ASString CreateConstString(const char* text) const { return pStringManager->CreateConstString(text); }
            ASString CreateString(const String& text) const { return pStringManager->CreateString(text); }
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;
            class WeakProxy;

            namespace Abc
            {
                // src: PDB 1.10.155 (enumeration and its enumerators)
                enum NamespaceKind
                {
                    NS_Undefined = -1,
                    NS_Public = 0,
                    NS_Protected = 1,
                    NS_StaticProtected = 2,
                    NS_Private = 3,
                    NS_Explicit = 4,
                    NS_PackageInternal = 5
                };
            }

            // src: PDB 1.10.155 (enumeration and the enumerators used here)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0,
                AS3Builtin_undefined = 1,
                AS3Builtin_null = 2
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, the first three virtual slots); the members after the virtual table pointer
            // are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x20];
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class, base, the virtual slots IsGlobal and GetName); its members are one gap
            class Traits : public GASRefCountBase
            {
            public:
                virtual bool IsGlobal() const;
                virtual ASString GetName() const = 0;

            private:
                unsigned char unknown028[0xa0];
            };

            // src: PDB 1.10.155 (class template, member pObject, operator*)
            template <class Pointee>
            class SPtr
            {
            public:
                Pointee& operator*() const { return *pObject; }

                Pointee* pObject;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits); the members after pTraits are one gap
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, the members Kind, IsInterface, VMRef and Uri, GetUri, GetKind); the
                    // members after Uri are one gap
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }

                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;

                        VM& VMRef;
                        ASString Uri;
                        unsigned char unknown040[0x28];
                    };
                }
            }

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the kind enumerators, GetKind, GetObjectA,
            // AsNamespace, GetVTableInd, Convert2String, the unions Extra, V1U, V2U and VU with VU's conversion operators,
            // the struct VStruct)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                // (the library's own force-inline marker)
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                const Instances::fl::Namespace& AsNamespace() const { return *static_cast<const Instances::fl::Namespace*>(value); }
                long GetVTableInd() const { return value; }

                // Can throw exceptions: false when a script method of the object threw
                CheckResult Convert2String(ASString& result) const;

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its conversion operators)
                union V1U
                {
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    operator long() const { return VS._1.VInt; }
                    operator Instances::fl::Namespace*() const { return VS._1.VNs; }

                    double VNumber;
                    VStruct VS;
                };

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (AS3::AsString of a namespace kind: the kind's name; no shared-map name)
            const char* AsString(const Abc::NamespaceKind kind);

            // src: PC_PDB_2019 0x142080860 (function name, parameter names, the locals r and result)
            // The text of a value for messages: the primitive kinds through the value's own string conversion, the
            // internal kinds as fixed words, an object or a class as its traits' name in brackets (a null one as "null"),
            // a namespace as its kind's name followed by its URI
            ASString AsString(const Value& value, StringManager& sm)
            {
                switch (value.GetKind())
                {
                case Value::kUndefined:
                case Value::kBoolean:
                case Value::kInt:
                case Value::kUInt:
                case Value::kNumber:
                case Value::kString:
                    {
                        ASString r = sm.CreateEmptyString();
                        value.Convert2String(r).DoNotCheck();
                        return r;
                    }
                case Value::kThunk:
                    return sm.CreateConstString("thunk");
                case Value::kThunkFunction:
                    return sm.CreateConstString("thunk function");
                case Value::kVTableInd:
                    return sm.CreateString("VTable ind: " + Scaleform::AsString(value.GetVTableInd()));
                case Value::kVTableIndClosure:
                    return sm.CreateConstString("VTableIndClosure");
                case Value::kFunction:
                    return sm.CreateConstString("function Function() {}");
                case Value::kObject:
                    if (value.GetObjectA())
                        return sm.CreateConstString("[object ") + value.GetObjectA()->GetTraits().GetName() + "]";
                    else
                        return sm.GetBuiltin(AS3Builtin_null);
                case Value::kClass:
                    if (value.GetObjectA())
                        return sm.CreateConstString("[class ") + value.GetObjectA()->GetTraits().GetName() + "]";
                    else
                        return sm.GetBuiltin(AS3Builtin_null);
                case Value::kNamespace:
                    {
                        const Instances::fl::Namespace& space = value.AsNamespace();
                        ASString result = sm.CreateConstString(AsString(space.GetKind()));

                        if (!space.GetUri().IsEmpty())
                        {
                            result += " ";
                            result += space.GetUri();
                        }
                        return result;
                    }
                case Value::kThunkClosure:
                    return sm.CreateConstString("ThunkClosure");
                default:
                    break;
                }

                return sm.CreateEmptyString();
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AsString_Scaleform_GFx_AS3_Value_Scaleform_GFx_AS3_StringManager

// @f4 0x1420ba0e0
namespace ns_Scaleform_GFx_AS3_AvmTextField_OnEditorInsertingText {
// src: PC_PDB_2019 0x1420ba0e0 (function name, parameter names, the locals evt and params)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the reference count of the host's non-thread-safe objects)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (class template, members pObject and Owner, the member access)
    template <class T>
    class AutoPtr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
        bool Owner;
    };

    class String;

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetNullStringNode() { return &NullStringNode; }

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            ASStringManager* GetManager() const { return pNode->pManager; }
            bool IsNull() const;
        };

        // src: PDB 1.10.155 (class, base)
        class ASString : public ASConstString
        {
        };

        // src: PC_PDB_2019 0x1420b4550 (function name; kept copy)
        // The null string is the manager's null node (the library defines it after the manager)
        inline bool ASConstString::IsNull() const
        {
            return pNode == GetManager()->GetNullStringNode();
        }

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
        // GetBuiltin)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin type) const { return Builtins[type]; }

            // a built-in node holder read as the string it holds
            const ASString& GetBuiltin(Builtin type) const
            {
                return reinterpret_cast<const ASString&>(GetBuiltinNodeHolder(type));
            }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        class EventId;

        // src: PDB 1.10.155 (classes, bases, the member pASRoot)
        class ASMovieRootBase
        {
        public:
            virtual ~ASMovieRootBase();
        };

        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            unsigned char unknown010[0x10];
            ASMovieRootBase* pASRoot;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (class, the focus-moved enumeration)
        enum FocusMovedType
        {
            GFx_FocusMovedByMouse = 1,
            GFx_FocusMovedByKeyboard = 2,
            GFx_FocusMovedByAS = 3
        };

        // src: PDB 1.10.155 (class, base, the focus-event enumeration)
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FocusEventType
            {
                KillFocus = 0,
                SetFocus = 1
            };
        };

        // src: PDB 1.10.155 (class, the link-event enumeration)
        class TextField : public InteractiveObject
        {
        public:
            enum LinkEvent
            {
                Link_press = 0,
                Link_release = 1,
                Link_rollover = 2,
                Link_rollout = 3
            };
        };

        namespace Text
        {
            class StyleManager;
        }

        class AvmSpriteBase;
        class AvmButtonBase;
        class AvmTextFieldBase;
        class AvmDisplayObjContainerBase;
        class AvmInteractiveObjBase;

        // src: PDB 1.10.155 (class, the first twelve slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
            virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
            virtual AvmButtonBase* ToAvmButttonBase() = 0;
            virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
            virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
            virtual const char* GetAbsolutePath(String*) const = 0;
            virtual bool HasEventHandler(const EventId&) const = 0;
            virtual bool OnEvent(const EventId&) = 0;
            virtual void OnEventLoad() = 0;
            virtual void OnEventUnload() = 0;
            virtual bool OnUnloading(bool) = 0;
        };

        // src: PDB 1.10.155 (class, base, the next ten slots)
        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        public:
            virtual bool ActsAsButton() const = 0;
            virtual unsigned int GetCursorType() const = 0;
            virtual void CloneInternalData(const InteractiveObject*) = 0;
            virtual void CopyPhysicalProperties(const InteractiveObject*) = 0;
            virtual void OnFocus(InteractiveObject::FocusEventType, InteractiveObject*, unsigned int, FocusMovedType) = 0;
            virtual void OnGettingKeyboardFocus(unsigned int, FocusMovedType) = 0;
            virtual bool OnKeyEvent(const EventId&, int*) = 0;
            virtual bool OnLosingKeyboardFocus(InteractiveObject*, unsigned int, FocusMovedType) = 0;
            virtual bool IsFocusEnabled(FocusMovedType) const = 0;
            virtual bool IsTabable() const = 0;
        };

        // src: PDB 1.10.155 (class, base, the next eleven slots)
        class AvmTextFieldBase : public AvmInteractiveObjBase
        {
        public:
            virtual const Text::StyleManager* GetStyleSheet() const = 0;
            virtual bool HasStyleSheet() const = 0;
            virtual void NotifyChanged() = 0;
            virtual void OnLinkEventEx(TextField::LinkEvent, unsigned int, unsigned int);
            virtual bool OnMouseEvent(const EventId&) = 0;
            virtual bool OnCharEvent(wchar_t, unsigned int) = 0;
            virtual void OnScroll() = 0;
            virtual bool OnEditorInsertingText(unsigned __int64, unsigned __int64, const wchar_t*, unsigned int) = 0;
            virtual bool OnEditorRemovingText(unsigned __int64, unsigned __int64, unsigned int) = 0;
            virtual bool UpdateTextFromVariable() = 0;
            virtual void UpdateVariable() = 0;
        };

        // src: PDB 1.10.155 (class, vfptr)
        class AvmDisplayObjContainerBase
        {
        public:
            virtual ~AvmDisplayObjContainerBase();
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal);
            // the reference count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is
            // 0x400000 (literals, the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                enum States
                {
                    State_InUse,
                    State_InCycle,
                    State_Garbage,
                    State_Root,
                    State_Removed,
                    State_TempInUse
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return --RefCount & 0x3fffffu; }
                void ReleaseInternal() const;
                void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (Release); defined after its class, as the library's header does
            template <int Id>
            inline void RefCountBaseGC<Id>::Release() const
            {
                if (IsRefCntZero())
                    return;

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the assignment from a pointer, the conversion to a
            // pointer, the constructor and destructor); a pointer with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& operator=(T* newObject)
                {
                    return SetPtr(newObject);
                }

                T* operator->() const { return pObject; }
                operator T*() const { return pObject; }

                SPtr& SetPtr(T* newPtr)
                {
                    if (newPtr != pObject)
                    {
                        if (newPtr)
                            newPtr->AddRef();
                        Release();
                        pObject = newPtr;
                    }
                    return *this;
                }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class Value;

            // src: PDB 1.10.155 (class, base, Construct, the other slots of the property access left unnamed by offset; the
            // members after the reference count are one gap)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual void unknown040();
                virtual void unknown048();
                virtual void unknown050();
                virtual void unknown058();
                virtual void Construct(Value&, unsigned int, const Value*, bool) = 0;
                virtual void unknown068();
                virtual void unknown070();
                virtual void unknown078();
                virtual void unknown080();
                virtual void unknown088();
                virtual void unknown090();
                virtual void unknown098();

                unsigned char unknown028_[0x18];
            };

            // src: PDB 1.10.155 (class, base)
            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, members Type, CurrentTarget, Target and Phase)
                    class Event : public fl::Object
                    {
                    public:
                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                    };

                    // src: PDB 1.10.155 (class, base, member Text, SetText)
                    class TextEvent : public Event
                    {
                    public:
                        void SetText(const wchar_t* ptext);

                        ASString Text;
                    };

                    // src: PDB 1.10.155 (class, members, WillTrigger, Dispatch)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        bool WillTrigger(const ASString& type, bool useCapture) const;
                        bool Dispatch(Event* evtObj, GFx::DisplayObject* dispObject);

                        unsigned char unknown040[0x18];
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (class, base, members controllerIdx and buttonIdx)
                    class TextEventEx : public fl_events::TextEvent
                    {
                    public:
                        unsigned long controllerIdx;
                        unsigned long buttonIdx;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (classes, bases)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        unsigned char unknown058[0x18];
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, GetKind, the release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                Value() : Flags(0) {}
                Value(bool flag) : Flags(kBoolean), value(flag) {}
                Value(const ASString& v);

                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType valueKind) { return valueKind == kString; }
                bool IsString() const { return IsString(GetKind()); }
                static bool IsObject(const KindType valueKind) { return valueKind > kNamespace && valueKind < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }
                static bool IsUndefined(const KindType valueKind) { return valueKind == kUndefined; }
                bool IsUndefined() const { return IsUndefined(GetKind()); }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS._1.VObj == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Object* GetObjectA() const { return value.VS._1.VObj; }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(bool flag) { VBool = flag; }
                    VU(ASStringNode* node) { VS._1.VStr = node; }

                    operator ASStringNode*() const { return VS._1.VStr; }

                    bool VBool;
                    double VNumber;
                    VStruct VS;
                };

            public:
                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType valueKind) { return valueKind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void SetKind(KindType newKind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(newKind); }
                void SetWeakRef(bool isWeak) { Flags = (Flags & ~0x200) | (-static_cast<long>(isWeak) & 0x200); }

                void AddRefString() const { value.VS._1.VStr->AddRef(); }

                void ReleaseWeakRef();

                void ReleaseInternal();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PC_PDB_2019 0x142065bd0 (function name, parameter name)
            // @f4-second-body 0x142065bd0
            // A string value: a null string gives a null object, else the node's reference is taken
            // written after the Scaleform GFx 4.3 source
            Value::Value(const ASString& v)
                : Flags(kString)
                , value(v.GetNode())
            {
                if (v.IsNull())
                {
                    value = static_cast<ASStringNode*>(0);
                    SetKind(kObject);
                }
                else
                    AddRefString();
            }

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy the value holds let go; the value becomes undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PDB 1.10.155 (class, members HandleException and ExceptionObj, IsException, IgnoreException; the members
            // between are gaps)
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                void IgnoreException() { HandleException = false; }

                unsigned char unknown000[0xa8];
                bool HandleException;
                unsigned char unknown0a9[0x227];
            };

            // src: PDB 1.10.155 (class, base, members TextEventClass, TextEventExClass and ExtensionsEnabled,
            // ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);

            public:
                unsigned char unknown2d0[0x78];
                SPtr<Class> TextEventClass;
                SPtr<Class> TextEventExClass;
                unsigned char unknown358[0x68];
                bool ExtensionsEnabled;
                unsigned char unknown3c1[7];
            };

            // src: PC_PDB_2019 0x1420dbef0 (function name, parameter names, the local v)
            // @f4-second-body 0x1420dbef0
            bool ASVM::_constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv)
            {
                Value v;
                classObj->Construct(v, argc, argv, true);

                if (!IsException() && !v.IsNullOrUndefined())
                {
                    pobj = v.GetObjectA();
                    return true;
                }

                pobj = 0;

                if (IsException())
                    IgnoreException();

                return false;
            }

            // src: PDB 1.10.155 (enumeration and the enumerator the lookup uses)
            enum BuiltinType
            {
                AS3Builtin_textInput = 62
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetBuiltinsMgr; the members between are gaps)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }

                unsigned char unknown008[0x40];
                AutoPtr<ASVM> pAVM;
                unsigned char unknown058[0x108];
                StringManager BuiltinsMgr;
            };

            // src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
            // Flags, GetAS3Root, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                MovieRoot* GetAS3Root() const;

                // the script object of the display object; a pointer with its low bit set is read without it
                Instances::fl_display::DisplayObject* GetAS3Obj() const;

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                GFx::DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PC_PDB_2019 0x1420a0940 (function name)
            // @f4-second-body 0x1420a0940
            MovieRoot* AvmDisplayObj::GetAS3Root() const
            {
                return static_cast<MovieRoot*>(pDispObj->pASRoot);
            }

            // src: PDB 1.10.155 (GetAS3Obj); the library declares it force-inlined and defines it after the class,
            // written as the plain keyword
            __forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
            {
                union
                {
                    unsigned __int64 bits;
                    Instances::fl_display::DisplayObject* ptr;
                } holder;

                holder.ptr = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.pObject;

                if (holder.bits & 1)
                    holder.bits -= 1;

                return holder.ptr;
            }

            // src: PDB 1.10.155 (class, base)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            public:
                unsigned char unknown038[0x10];
            };

            // src: PDB 1.10.155 (class, bases)
            class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
            {
            public:
                virtual bool OnEditorInsertingText(unsigned __int64 pos, unsigned __int64 len, const wchar_t* wstr, unsigned int controllerIdx);
            };

            // src: PC_PDB_2019 0x1420ba0e0 (function name, parameter names, the locals evt and params)
            // written after the Scaleform GFx 4.3 source
            bool AvmTextField::OnEditorInsertingText(unsigned __int64 pos, unsigned __int64 len, const wchar_t* wstr, unsigned int controllerIdx)
            {
                bool dispatched = true;
                MovieRoot* movieRoot = GetAS3Root();
                Instances::fl_display::DisplayObject* scriptObj = GetAS3Obj();

                if (scriptObj)
                {
                    const ASString& eventName = movieRoot->GetBuiltinsMgr().GetBuiltin(AS3Builtin_textInput);

                    if (scriptObj->WillTrigger(eventName, false) || scriptObj->WillTrigger(eventName, true))
                    {
                        SPtr<Instances::fl_events::TextEvent> evt;
                        Value params[3] = { Value(eventName), Value(true), Value(true) };

                        ASVM* avm = GetAS3Root()->pAVM.pObject;
                        avm->ConstructInstance(evt, avm->ExtensionsEnabled ? avm->TextEventExClass : avm->TextEventClass, 3, params);

                        evt->Target = scriptObj;
                        evt->SetText(wstr);

                        if (avm->ExtensionsEnabled)
                            static_cast<Instances::fl_gfx::TextEventEx*>(evt.pObject)->controllerIdx = controllerIdx;

                        dispatched = scriptObj->Dispatch(evt, pDispObj);
                    }
                }

                return dispatched;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_OnEditorInsertingText

// @f4 0x1420bc060
namespace ns_Scaleform_GFx_AS3_AvmTextField_OnLinkEventEx {
// src: PC_PDB_2019 0x1420bc060 (function name, parameter names, the locals ptextFmt, evtEx and params)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the reference count of the host's non-thread-safe objects)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (class, the reference count with its virtual destructor)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

    protected:
        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, base, AddRef, Release)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Subject, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (class template, members pObject and Owner, GetPtr)
    template <class Owned>
    class AutoPtr
    {
    public:
        Owned* GetPtr() const { return pObject; }

        Owned* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (class template, member pObject, the member access)
    template <class Held>
    class Ptr
    {
    protected:
        Held* pObject;

    public:
        __forceinline Held* operator->() const { return pObject; }
    };

    template <class Picked>
    class Pickable;

    // src: PDB 1.10.155 (class, struct DataDesc, the member union, GetData, the conversion to a C string, GetLength,
    // the heap type enumeration)
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        operator const char*() const { return GetData()->Data; }
        unsigned __int64 GetLength() const;

    private:
        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        // the descriptor with the heap type bits cleared
        DataDesc* GetData() const
        {
            DataDescUnion plain;
            plain.pData = pData;
            plain.HeapTypeBits = (plain.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return plain.pData;
        }

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class, base)
    class StringDH : public String
    {
    private:
        unsigned __int64 unknown008;
    };

    namespace Render
    {
        namespace Text
        {
            class ParagraphFormat;

            // src: PDB 1.10.155 (class, members Url and PresentMask, GetUrl, IsUrlSet); the bit of the URL in the present
            // mask is 0x100 (a literal, the PDB lacks the enumerator)
            class TextFormat
            {
            public:
                const String& GetUrl() const { return Url; }
                bool IsUrlSet() const { return (PresentMask & 0x100) != 0 && Url.GetLength() != 0; }

            private:
                unsigned char unknown000[0x20];
                StringDH Url;
                unsigned char unknown030[0x1a];
                unsigned short PresentMask;
                unsigned char unknown04c[4];
            };

            // src: PDB 1.10.155 (class, member RTFlags, GetTextAndParagraphFormat)
            class StyledText
            {
            public:
                bool GetTextAndParagraphFormat(const TextFormat** format, const ParagraphFormat** paragraph, unsigned __int64 index);

            private:
                unsigned char unknown000[0x40];
                unsigned char RTFlags;
                unsigned char unknown041[7];
            };

            // src: PDB 1.10.155 (class, nested class DocumentText, member pDocument, GetTextAndParagraphFormat)
            class DocView
            {
            public:
                class DocumentText : public StyledText
                {
                    unsigned char unknown048[8];
                };

                bool GetTextAndParagraphFormat(const TextFormat** format, const ParagraphFormat** paragraph, unsigned __int64 index)
                {
                    return pDocument->GetTextAndParagraphFormat(format, paragraph, index);
                }

            private:
                unsigned char unknown000[0x10];
                Ptr<DocumentText> pDocument;
            };
        }
    }

    namespace GFx
    {
        class ASStringManager;
        class ASString;
        class MovieImpl;

        // src: PDB 1.10.155 (struct, members, GetManager, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            ASStringManager* GetManager() const { return pManager; }

            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            ASStringManager* GetManager() const { return pNode->GetManager(); }
            bool IsNull() const;
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, the
        // assignment, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& source) : ASConstString(source.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& source)
            {
                AssignNode(source.pNode);
            }

            __forceinline void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode, CreateStringNode,
        // CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* text);
            ASString CreateString(const char* text)
            {
                return ASString(CreateStringNode(text));
            }

            ASStringNode* GetNullStringNode() { return &NullStringNode; }

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];
        };

        // src: PC_PDB_2019 0x1420b4550 (function name; kept copy)
        // The null string is the manager's null node (the library defines it after the manager)
        inline bool ASConstString::IsNull() const
        {
            return pNode == GetManager()->GetNullStringNode();
        }

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* text) const { return pStringManager->CreateString(text); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        class EventId;

        // src: PDB 1.10.155 (class, base, member pMovieImpl, the first five slots, CheckAvm); the members after it are
        // one gap
        class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
        {
        public:
            virtual ~ASMovieRootBase();
            virtual void SetMovie(MovieImpl*);
            virtual void AdvanceFrame(bool) = 0;
            virtual void ChangeMouseCursorType(unsigned int, unsigned int) = 0;
            virtual bool CheckAvm() = 0;

        protected:
            MovieImpl* pMovieImpl;
            unsigned char unknown018[0x10];
        };

        // src: PDB 1.10.155 (class, base, member pASRoot)
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            unsigned char unknown010[0x10];
            ASMovieRootBase* pASRoot;
        };

        // src: PDB 1.10.155 (class, base, GetASMovieRoot)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }
        };

        // src: PDB 1.10.155 (class, the focus-moved enumeration)
        enum FocusMovedType
        {
            GFx_FocusMovedByMouse = 1,
            GFx_FocusMovedByKeyboard = 2,
            GFx_FocusMovedByAS = 3
        };

        // src: PDB 1.10.155 (class, base, the focus-event enumeration)
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FocusEventType
            {
                KillFocus = 0,
                SetFocus = 1
            };

        };

        // src: PDB 1.10.155 (class, base, members pDocument and Flags, the link-event enumeration,
        // GetTextAndParagraphFormat); the members around them are gaps
        class TextField : public InteractiveObject
        {
        public:
            enum LinkEvent
            {
                Link_press = 0,
                Link_release = 1,
                Link_rollover = 2,
                Link_rollout = 3
            };

            bool GetTextAndParagraphFormat(const Render::Text::TextFormat** format, const Render::Text::ParagraphFormat** paragraph, unsigned __int64 index)
            {
                return pDocument->GetTextAndParagraphFormat(format, paragraph, index);
            }

        private:
            unsigned char unknown028[0xb8];
            Ptr<Render::Text::DocView> pDocument;
            unsigned char unknown0e8[0x14];
            unsigned long Flags;
            unsigned char unknown100[0x48];
        };

        namespace Text
        {
            class StyleManager;
        }

        class AvmSpriteBase;
        class AvmButtonBase;
        class AvmTextFieldBase;
        class AvmDisplayObjContainerBase;
        class AvmInteractiveObjBase;

        // src: PDB 1.10.155 (class, the first twelve slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
            virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
            virtual AvmButtonBase* ToAvmButttonBase() = 0;
            virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
            virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
            virtual const char* GetAbsolutePath(String*) const = 0;
            virtual bool HasEventHandler(const EventId&) const = 0;
            virtual bool OnEvent(const EventId&) = 0;
            virtual void OnEventLoad() = 0;
            virtual void OnEventUnload() = 0;
            virtual bool OnUnloading(bool) = 0;
        };

        // src: PDB 1.10.155 (class, base, the next ten slots)
        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        public:
            virtual bool ActsAsButton() const = 0;
            virtual unsigned int GetCursorType() const = 0;
            virtual void CloneInternalData(const InteractiveObject*) = 0;
            virtual void CopyPhysicalProperties(const InteractiveObject*) = 0;
            virtual void OnFocus(InteractiveObject::FocusEventType, InteractiveObject*, unsigned int, FocusMovedType) = 0;
            virtual void OnGettingKeyboardFocus(unsigned int, FocusMovedType) = 0;
            virtual bool OnKeyEvent(const EventId&, int*) = 0;
            virtual bool OnLosingKeyboardFocus(InteractiveObject*, unsigned int, FocusMovedType) = 0;
            virtual bool IsFocusEnabled(FocusMovedType) const = 0;
            virtual bool IsTabable() const = 0;
        };

        // src: PDB 1.10.155 (class, base, the next eleven slots)
        class AvmTextFieldBase : public AvmInteractiveObjBase
        {
        public:
            virtual const Text::StyleManager* GetStyleSheet() const = 0;
            virtual bool HasStyleSheet() const = 0;
            virtual void NotifyChanged() = 0;
            virtual void OnLinkEventEx(TextField::LinkEvent, unsigned int, unsigned int);
            virtual bool OnMouseEvent(const EventId&) = 0;
            virtual bool OnCharEvent(wchar_t, unsigned int) = 0;
            virtual void OnScroll() = 0;
            virtual bool OnEditorInsertingText(unsigned __int64, unsigned __int64, const wchar_t*, unsigned int) = 0;
            virtual bool OnEditorRemovingText(unsigned __int64, unsigned __int64, unsigned int) = 0;
            virtual bool UpdateTextFromVariable() = 0;
            virtual void UpdateVariable() = 0;
        };

        // src: PDB 1.10.155 (class, vfptr)
        class AvmDisplayObjContainerBase
        {
        public:
            virtual ~AvmDisplayObjContainerBase();
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;
            class Value;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
            // the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap; the access and friend lines are the library's
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
                friend class RefCountCollector<Id>;
                friend class ASRefCountCollector;
                friend class Value;
                friend class STPtr;
                template <class Pointee>
                friend class SPtr;
                template <class Pointee>
                friend class APtr;
                template <class Picked>
                friend class Scaleform::Pickable;

            private:
                enum States
                {
                    State_InUse,
                    State_InCycle,
                    State_Garbage,
                    State_Root,
                    State_Removed,
                    State_TempInUse
                };

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;

                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return --RefCount & 0x3fffffu; }

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
                void ReleaseInternal() const;

            protected:
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
            template <int Id>
            inline void RefCountBaseGC<Id>::Release() const
            {
                if (IsRefCntZero())
                    return;

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the assignment from a pointer, the conversion to a
            // pointer, GetPtr, the constructor and destructor); a pointer with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& operator=(Pointee* newObject)
                {
                    return SetPtr(newObject);
                }

                Pointee* operator->() const { return pObject; }
                operator Pointee*() const { return pObject; }
                Pointee* GetPtr() const { return pObject; }

                SPtr& SetPtr(Pointee* newPtr)
                {
                    if (newPtr != pObject)
                    {
                        if (newPtr)
                            newPtr->AddRef();
                        Release();
                        pObject = newPtr;
                    }
                    return *this;
                }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                Pointee* pObject;
            };

            class Value;

            // src: PDB 1.10.155 (class, base, Construct, the other slots of the property access left unnamed by offset; the
            // members after the reference count are one gap)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual void unknown040();
                virtual void unknown048();
                virtual void unknown050();
                virtual void unknown058();
                virtual void Construct(Value&, unsigned int, const Value*, bool) = 0;
                virtual void unknown068();
                virtual void unknown070();
                virtual void unknown078();
                virtual void unknown080();
                virtual void unknown088();
                virtual void unknown090();
                virtual void unknown098();

                unsigned char unknown028_[0x18];
            };

            // src: PDB 1.10.155 (class, base)
            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, members Type, CurrentTarget, Target and Phase)
                    class Event : public fl::Object
                    {
                    public:
                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                    };

                    // src: PDB 1.10.155 (class, base, member Text, SetText)
                    class TextEvent : public Event
                    {
                    public:
                        void SetText(const ASString& text) { Text = text; }

                        ASString Text;
                    };

                    // src: PDB 1.10.155 (class, members, WillTrigger, Dispatch)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        bool WillTrigger(const ASString& eventType, bool capturing) const;
                        bool Dispatch(Event* sent, GFx::DisplayObject* owner);

                        unsigned char unknown040[0x18];
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (class, base, members controllerIdx and buttonIdx, SetControllerIdx, SetButtonIdx)
                    class TextEventEx : public fl_events::TextEvent
                    {
                    public:
                        void SetControllerIdx(unsigned int index) { controllerIdx = index; }
                        void SetButtonIdx(unsigned int index) { buttonIdx = index; }

                        unsigned long controllerIdx;
                        unsigned long buttonIdx;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (classes, bases)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        unsigned char unknown058[0x18];
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, GetKind, the release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                Value() : Flags(0) {}
                Value(bool flag) : Flags(kBoolean), value(flag) {}
                Value(const ASString& v);

                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType valueKind) { return valueKind == kString; }
                bool IsString() const { return IsString(GetKind()); }
                static bool IsObject(const KindType valueKind) { return valueKind > kNamespace && valueKind < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }
                static bool IsUndefined(const KindType valueKind) { return valueKind == kUndefined; }
                bool IsUndefined() const { return IsUndefined(GetKind()); }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS._1.VObj == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Object* GetObjectA() const { return value.VS._1.VObj; }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(bool flag) { VBool = flag; }
                    VU(ASStringNode* node) { VS._1.VStr = node; }

                    operator ASStringNode*() const { return VS._1.VStr; }

                    bool VBool;
                    double VNumber;
                    VStruct VS;
                };

            public:
                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType valueKind) { return valueKind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void SetKind(KindType newKind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(newKind); }
                void SetWeakRef(bool isWeak) { Flags = (Flags & ~0x200) | (-static_cast<long>(isWeak) & 0x200); }

                void AddRefString() const { value.VS._1.VStr->AddRef(); }

                void ReleaseWeakRef();

                void ReleaseInternal();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PC_PDB_2019 0x142065bd0 (function name, parameter name)
            // @f4-second-body 0x142065bd0
            // A string value: a null string gives a null object, else the node's reference is taken
            // written after the Scaleform GFx 4.3 source
            Value::Value(const ASString& v)
                : Flags(kString)
                , value(v.GetNode())
            {
                if (v.IsNull())
                {
                    value = static_cast<ASStringNode*>(0);
                    SetKind(kObject);
                }
                else
                    AddRefString();
            }

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy the value holds let go; the value becomes undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PDB 1.10.155 (class, members HandleException and ExceptionObj, IsException, IgnoreException; the members
            // between are gaps)
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                void IgnoreException() { HandleException = false; }

                unsigned char unknown000[0xa8];
                bool HandleException;
                unsigned char unknown0a9[0x227];
            };

            // src: PDB 1.10.155 (class, base, members TextEventClass, TextEventExClass and ExtensionsEnabled,
            // ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class Made>
                bool ConstructInstance(SPtr<Made>& result, Object* maker, unsigned int count, const Value* args)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), maker, count, args);
                }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);

            public:
                unsigned char unknown2d0[0x78];
                SPtr<Class> TextEventClass;
                SPtr<Class> TextEventExClass;
                unsigned char unknown358[0x68];
                bool ExtensionsEnabled;
                unsigned char unknown3c1[7];
            };

            // src: PC_PDB_2019 0x1420dbef0 (function name, parameter names, the local v)
            // @f4-second-body 0x1420dbef0
            bool ASVM::_constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv)
            {
                Value v;
                classObj->Construct(v, argc, argv, true);

                if (!IsException() && !v.IsNullOrUndefined())
                {
                    pobj = v.GetObjectA();
                    return true;
                }

                pobj = 0;

                if (IsException())
                    IgnoreException();

                return false;
            }

            // src: PDB 1.10.155 (enumeration)
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetStringManager, GetAVM; the members between
            // are gaps)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                __forceinline StringManager* GetStringManager() { return &BuiltinsMgr; }
                ASVM* GetAVM() const { return pAVM.GetPtr(); }

            private:
                unsigned char unknown028[0x20];
                AutoPtr<ASVM> pAVM;
                unsigned char unknown058[0x108];
                StringManager BuiltinsMgr;
            };

            // src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
            // Flags, GetDispObj, GetAS3Root, GetAVM, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                GFx::DisplayObject* GetDispObj() const { return pDispObj; }
                MovieRoot* GetAS3Root() const;
                ASVM* GetAVM();

                // the script object of the display object; a pointer with its low bit set is read without it
                Instances::fl_display::DisplayObject* GetAS3Obj() const;

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                GFx::DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PC_PDB_2019 0x1420a0940 (function name)
            // @f4-second-body 0x1420a0940
            MovieRoot* AvmDisplayObj::GetAS3Root() const
            {
                return static_cast<MovieRoot*>(pDispObj->GetASMovieRoot());
            }

            // src: PC_PDB_2019 0x1420a1790 (function name)
            // @f4-second-body 0x1420a1790
            // The movie root checks its virtual machine first; the machine is then read from the root again
            ASVM* AvmDisplayObj::GetAVM()
            {
                GetAS3Root()->CheckAvm();
                return GetAS3Root()->GetAVM();
            }

            // src: PDB 1.10.155 (GetAS3Obj); the library declares it force-inlined and defines it after the class,
            // written as the plain keyword
            __forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
            {
                union
                {
                    unsigned __int64 bits;
                    Instances::fl_display::DisplayObject* ptr;
                } holder;

                holder.ptr = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.pObject;

                if (holder.bits & 1)
                    holder.bits -= 1;

                return holder.ptr;
            }

            // src: PDB 1.10.155 (class, base)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            public:
                unsigned char unknown038[0x10];
            };

            // src: PDB 1.10.155 (class, bases, GetTextField)
            class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
            {
            public:
                __forceinline TextField* GetTextField() const { return static_cast<TextField*>(pDispObj); }

                virtual void OnLinkEventEx(TextField::LinkEvent event, unsigned int pos, unsigned int controllerIndex);
            };

            // src: PC_PDB_2019 0x1420bc060 (function name, parameter names, the locals ptextFmt, evtEx and params)
            // written after the Scaleform GFx 4.3 source
            void AvmTextField::OnLinkEventEx(TextField::LinkEvent event, unsigned int pos, unsigned int controllerIndex)
            {
                if (GetAVM()->ExtensionsEnabled)
                {
                    TextField* textField = GetTextField();
                    const Render::Text::TextFormat* ptextFmt;
                    if (textField->GetTextAndParagraphFormat(&ptextFmt, 0, pos))
                    {
                        if (ptextFmt->IsUrlSet())
                        {
                            const char* address = ptextFmt->GetUrl();

                            // only the roll-over and roll-out of a link fire an event
                            const char* eventText = 0;
                            switch (event)
                            {
                            case TextField::Link_rollover:
                                eventText = "linkMouseOver";
                                break;
                            case TextField::Link_rollout:
                                eventText = "linkMouseOut";
                                break;
                            default:
                                return;
                            }

                            const ASString& linkName = GetAS3Root()->GetStringManager()->CreateString(eventText);
                            Instances::fl_display::DisplayObject* scriptObj = GetAS3Obj();
                            if (scriptObj != 0)
                            {
                                if (scriptObj->WillTrigger(linkName, false) || scriptObj->WillTrigger(linkName, true))
                                {
                                    SPtr<Instances::fl_gfx::TextEventEx> evtEx;
                                    Value params[] = { Value(linkName), Value(true), Value(true) };
                                    ASVM* avm = GetAS3Root()->GetAVM();
                                    avm->ConstructInstance(evtEx, avm->TextEventExClass, 3, params);
                                    evtEx->Target = scriptObj;
                                    evtEx->SetText(GetAS3Root()->GetStringManager()->CreateString(address));
                                    evtEx->SetControllerIdx(controllerIndex);

                                    scriptObj->Dispatch(evtEx, GetDispObj());
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_OnLinkEventEx

// @f4 0x1420bc440
namespace ns_Scaleform_GFx_AS3_AvmTextField_OnMouseEvent {
// src: PC_PDB_2019 0x1420bc440 (function name, parameter name, the locals p, ptextFmt, evt and params)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the reference count of the host's non-thread-safe objects)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (class, the reference count with its virtual destructor)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

    protected:
        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, base, AddRef, Release)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Subject, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (class template, members pObject and Owner, GetPtr)
    template <class Owned>
    class AutoPtr
    {
    public:
        Owned* GetPtr() const { return pObject; }

        Owned* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (class template, member pObject, the constructor from a reference, the destructor, the member
    // access and the conversion to a pointer)
    template <class Held>
    class Ptr
    {
    protected:
        Held* pObject;

    public:
        __forceinline Ptr(Held& object) : pObject(&object) {}
        __forceinline ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        __forceinline Held* operator->() const { return pObject; }
        __forceinline operator Held*() const { return pObject; }
    };

    class Range;

    template <class Picked>
    class Pickable;

    namespace Alg
    {
        // src: PC_PDB_2019 0x1420b3fd0 (function name; kept copy)
        // The largest index is the "no index" mark (the library's header function)
        inline bool IsMax(unsigned __int64 value) { return value == ~static_cast<unsigned __int64>(0); }
    }

    // src: PDB 1.10.155 (class, struct DataDesc, the member union, GetData, the conversion to a C string, CompareNoCase,
    // the heap type enumeration)
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        operator const char*() const { return GetData()->Data; }

        static int CompareNoCase(const char* left, const char* right, __int64 count);

    private:
        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        // the descriptor with the heap type bits cleared
        DataDesc* GetData() const
        {
            DataDescUnion plain;
            plain.pData = pData;
            plain.HeapTypeBits = (plain.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return plain.pData;
        }

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class, base)
    class StringDH : public String
    {
    private:
        unsigned __int64 unknown008;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the empty constructor)
        template <class Coord>
        class Point
        {
        public:
            Point() {}

            Coord x;
            Coord y;
        };

        typedef Point<float> PointF;

        namespace Text
        {
            class ParagraphFormat;

            // src: PDB 1.10.155 (class, members Url and PresentMask, GetUrl, IsUrlSet)
            class TextFormat
            {
            public:
                const String& GetUrl() const { return Url; }
                bool IsUrlSet() const;

            private:
                unsigned char unknown000[0x20];
                StringDH Url;
                unsigned char unknown030[0x1a];
                unsigned short PresentMask;
                unsigned char unknown04c[4];
            };

            // src: PDB 1.10.155 (class, member RTFlags, MayHaveUrl, GetTextAndParagraphFormat); the may-have-URL flag is
            // 0x1 (a literal, the PDB lacks the enumerator)
            class StyledText
            {
            public:
                bool GetTextAndParagraphFormat(const TextFormat** format, const ParagraphFormat** paragraph, unsigned __int64 index);
                bool MayHaveUrl() const { return (RTFlags & 0x1) != 0; }

            private:
                unsigned char unknown000[0x40];
                unsigned char RTFlags;
                unsigned char unknown041[7];
            };

            // src: PDB 1.10.155 (class, nested class DocumentText, member pDocument, MayHaveUrl,
            // GetTextAndParagraphFormat, GetCharIndexAtPoint)
            class DocView
            {
            public:
                class DocumentText : public StyledText
                {
                    unsigned char unknown048[8];
                };

                bool MayHaveUrl() const { return pDocument->MayHaveUrl(); }
                bool GetTextAndParagraphFormat(const TextFormat** format, const ParagraphFormat** paragraph, unsigned __int64 index)
                {
                    return pDocument->GetTextAndParagraphFormat(format, paragraph, index);
                }
                unsigned __int64 GetCharIndexAtPoint(float atX, float atY);

            private:
                unsigned char unknown000[0x10];
                Ptr<DocumentText> pDocument;
            };
        }
    }

    // src: PDB 1.10.155 (class, member States)
    class KeyModifiers
    {
    public:
        unsigned char States;
    };

    namespace GFx
    {
        class ASStringManager;
        class ASString;
        class MovieImpl;

        // src: PDB 1.10.155 (struct, members, GetManager, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            ASStringManager* GetManager() const { return pManager; }

            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            ASStringManager* GetManager() const { return pNode->GetManager(); }
            bool IsNull() const;
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, the
        // assignment, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& source) : ASConstString(source.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& source)
            {
                AssignNode(source.pNode);
            }

            __forceinline void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode, CreateStringNode,
        // CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* text);
            ASString CreateString(const char* text)
            {
                return ASString(CreateStringNode(text));
            }

            ASStringNode* GetNullStringNode() { return &NullStringNode; }

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];
        };

        // src: PC_PDB_2019 0x1420b4550 (function name; kept copy)
        // The null string is the manager's null node (the library defines it after the manager)
        inline bool ASConstString::IsNull() const
        {
            return pNode == GetManager()->GetNullStringNode();
        }

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* text) const { return pStringManager->CreateString(text); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        // src: PDB 1.10.155 (class, members, the event enumerator the function tests); the unions are the PDB's
        class EventId
        {
        public:
            enum IdCode
            {
                Event_Click = 0x100000c
            };

            unsigned long Id;
            unsigned long WcharCode;
            unsigned long KeyCode;
            union
            {
                unsigned char AsciiCode;
                unsigned char ButtonId;
                unsigned int TouchID;
            };
            unsigned char RollOverCnt;
            union
            {
                char ControllerIndex;
                char MouseIndex;
                char KeyboardIndex;
            };
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        // src: PDB 1.10.155 (class, base, member SType, the state enumerator the function uses)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_UrlNavigator = 0x24
            };

        protected:
            StateType SType;
        };

        // src: PDB 1.10.155 (class, base, NavigateToUrl)
        class UrlNavigator : public State
        {
        public:
            virtual void NavigateToUrl(const String&) = 0;
        };

        // src: PDB 1.10.155 (class, empty base)
        class FileTypeConstants
        {
        };

        // src: PDB 1.10.155 (class, base, the first four slots, GetUrlNavigator)
        class StateBag : public FileTypeConstants
        {
        protected:
            virtual StateBag* GetStateBagImpl() const;

        public:
            virtual ~StateBag();
            virtual void SetState(State::StateType, State*);
            virtual State* GetStateAddRef(State::StateType) const;

            inline Ptr<UrlNavigator> GetUrlNavigator() const { return *static_cast<UrlNavigator*>(GetStateAddRef(State::State_UrlNavigator)); }
        };

        // src: PDB 1.10.155 (class, bases)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        };

        // src: PDB 1.10.155 (class, base)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (class, base, member pMovieImpl, GetMovieImpl); the members after it are one gap
        class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
        {
        public:
            virtual ~ASMovieRootBase();

            __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }

        protected:
            MovieImpl* pMovieImpl;
            unsigned char unknown018[0x10];
        };

        // src: PDB 1.10.155 (class, base, member pASRoot)
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            unsigned char unknown010[0x10];
            ASMovieRootBase* pASRoot;
        };

        // src: PDB 1.10.155 (class, base, GetASMovieRoot)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }
        };

        // src: PDB 1.10.155 (class, the focus-moved enumeration)
        enum FocusMovedType
        {
            GFx_FocusMovedByMouse = 1,
            GFx_FocusMovedByKeyboard = 2,
            GFx_FocusMovedByAS = 3
        };

        // src: PDB 1.10.155 (class, base, the focus-event enumeration, GetMovieImpl)
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FocusEventType
            {
                KillFocus = 0,
                SetFocus = 1
            };

            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
        };

        // src: PDB 1.10.155 (class, base, members pDocument and Flags, the link-event enumeration, GetBeginIndex,
        // GetEndIndex, IsHtml, MayHaveUrl, IsUrlUnderMouseCursor, GetCharIndexAtPoint, GetTextAndParagraphFormat); the
        // HTML flag is 0x2 (a literal, the PDB lacks the enumerator); the members around them are gaps
        class TextField : public InteractiveObject
        {
        public:
            enum LinkEvent
            {
                Link_press = 0,
                Link_release = 1,
                Link_rollover = 2,
                Link_rollout = 3
            };

            unsigned __int64 GetBeginIndex() const;
            unsigned __int64 GetEndIndex() const;
            bool IsHtml() const { return (Flags & 0x2) != 0; }
            bool MayHaveUrl() const { return pDocument->MayHaveUrl(); }
            bool IsUrlUnderMouseCursor(unsigned int mouse, Render::PointF* point = 0, Range* span = 0);
            unsigned __int64 GetCharIndexAtPoint(float atX, float atY) { return pDocument->GetCharIndexAtPoint(atX, atY); }
            bool GetTextAndParagraphFormat(const Render::Text::TextFormat** format, const Render::Text::ParagraphFormat** paragraph, unsigned __int64 index)
            {
                return pDocument->GetTextAndParagraphFormat(format, paragraph, index);
            }

        private:
            unsigned char unknown028[0xb8];
            Ptr<Render::Text::DocView> pDocument;
            unsigned char unknown0e8[0x14];
            unsigned long Flags;
            unsigned char unknown100[0x48];
        };

        namespace Text
        {
            class StyleManager;
        }

        class AvmSpriteBase;
        class AvmButtonBase;
        class AvmTextFieldBase;
        class AvmDisplayObjContainerBase;
        class AvmInteractiveObjBase;

        // src: PDB 1.10.155 (class, the first twelve slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
            virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
            virtual AvmButtonBase* ToAvmButttonBase() = 0;
            virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
            virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
            virtual const char* GetAbsolutePath(String*) const = 0;
            virtual bool HasEventHandler(const EventId&) const = 0;
            virtual bool OnEvent(const EventId&) = 0;
            virtual void OnEventLoad() = 0;
            virtual void OnEventUnload() = 0;
            virtual bool OnUnloading(bool) = 0;
        };

        // src: PDB 1.10.155 (class, base, the next ten slots)
        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        public:
            virtual bool ActsAsButton() const = 0;
            virtual unsigned int GetCursorType() const = 0;
            virtual void CloneInternalData(const InteractiveObject*) = 0;
            virtual void CopyPhysicalProperties(const InteractiveObject*) = 0;
            virtual void OnFocus(InteractiveObject::FocusEventType, InteractiveObject*, unsigned int, FocusMovedType) = 0;
            virtual void OnGettingKeyboardFocus(unsigned int, FocusMovedType) = 0;
            virtual bool OnKeyEvent(const EventId&, int*) = 0;
            virtual bool OnLosingKeyboardFocus(InteractiveObject*, unsigned int, FocusMovedType) = 0;
            virtual bool IsFocusEnabled(FocusMovedType) const = 0;
            virtual bool IsTabable() const = 0;
        };

        // src: PDB 1.10.155 (class, base, the next eleven slots)
        class AvmTextFieldBase : public AvmInteractiveObjBase
        {
        public:
            virtual const Text::StyleManager* GetStyleSheet() const = 0;
            virtual bool HasStyleSheet() const = 0;
            virtual void NotifyChanged() = 0;
            virtual void OnLinkEventEx(TextField::LinkEvent, unsigned int, unsigned int);
            virtual bool OnMouseEvent(const EventId&) = 0;
            virtual bool OnCharEvent(wchar_t, unsigned int) = 0;
            virtual void OnScroll() = 0;
            virtual bool OnEditorInsertingText(unsigned __int64, unsigned __int64, const wchar_t*, unsigned int) = 0;
            virtual bool OnEditorRemovingText(unsigned __int64, unsigned __int64, unsigned int) = 0;
            virtual bool UpdateTextFromVariable() = 0;
            virtual void UpdateVariable() = 0;
        };

        // src: PDB 1.10.155 (class, vfptr)
        class AvmDisplayObjContainerBase
        {
        public:
            virtual ~AvmDisplayObjContainerBase();
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;
            class Value;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
            // the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap; the access and friend lines are the library's
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
                friend class RefCountCollector<Id>;
                friend class ASRefCountCollector;
                friend class Value;
                friend class STPtr;
                template <class Pointee>
                friend class SPtr;
                template <class Pointee>
                friend class APtr;
                template <class Picked>
                friend class Scaleform::Pickable;

            private:
                enum States
                {
                    State_InUse,
                    State_InCycle,
                    State_Garbage,
                    State_Root,
                    State_Removed,
                    State_TempInUse
                };

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;

                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return --RefCount & 0x3fffffu; }

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
                void ReleaseInternal() const;

            protected:
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
            template <int Id>
            inline void RefCountBaseGC<Id>::Release() const
            {
                if (IsRefCntZero())
                    return;

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the assignment from a pointer, the conversion to a
            // pointer, GetPtr, the constructor and destructor); a pointer with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& operator=(Pointee* newObject)
                {
                    return SetPtr(newObject);
                }

                Pointee* operator->() const { return pObject; }
                operator Pointee*() const { return pObject; }
                Pointee* GetPtr() const { return pObject; }

                SPtr& SetPtr(Pointee* newPtr)
                {
                    if (newPtr != pObject)
                    {
                        if (newPtr)
                            newPtr->AddRef();
                        Release();
                        pObject = newPtr;
                    }
                    return *this;
                }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                Pointee* pObject;
            };

            class Value;

            // src: PDB 1.10.155 (class, base, Construct, the other slots of the property access left unnamed by offset; the
            // members after the reference count are one gap)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual void unknown040();
                virtual void unknown048();
                virtual void unknown050();
                virtual void unknown058();
                virtual void Construct(Value&, unsigned int, const Value*, bool) = 0;
                virtual void unknown068();
                virtual void unknown070();
                virtual void unknown078();
                virtual void unknown080();
                virtual void unknown088();
                virtual void unknown090();
                virtual void unknown098();

                unsigned char unknown028_[0x18];
            };

            // src: PDB 1.10.155 (class, base)
            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, members Type, CurrentTarget, Target and Phase)
                    class Event : public fl::Object
                    {
                    public:
                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                    };

                    // src: PDB 1.10.155 (class, base, member Text, SetText)
                    class TextEvent : public Event
                    {
                    public:
                        void SetText(const ASString& text) { Text = text; }

                        ASString Text;
                    };

                    // src: PDB 1.10.155 (class, members, WillTrigger, Dispatch)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        bool WillTrigger(const ASString& eventType, bool capturing) const;
                        bool Dispatch(Event* sent, GFx::DisplayObject* owner);

                        unsigned char unknown040[0x18];
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (class, base, members controllerIdx and buttonIdx, SetControllerIdx, SetButtonIdx)
                    class TextEventEx : public fl_events::TextEvent
                    {
                    public:
                        void SetControllerIdx(unsigned int index) { controllerIdx = index; }
                        void SetButtonIdx(unsigned int index) { buttonIdx = index; }

                        unsigned long controllerIdx;
                        unsigned long buttonIdx;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (classes, bases)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        unsigned char unknown058[0x18];
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, GetKind, the release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                Value() : Flags(0) {}
                Value(bool flag) : Flags(kBoolean), value(flag) {}
                Value(const ASString& v);

                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType valueKind) { return valueKind == kString; }
                bool IsString() const { return IsString(GetKind()); }
                static bool IsObject(const KindType valueKind) { return valueKind > kNamespace && valueKind < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }
                static bool IsUndefined(const KindType valueKind) { return valueKind == kUndefined; }
                bool IsUndefined() const { return IsUndefined(GetKind()); }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS._1.VObj == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Object* GetObjectA() const { return value.VS._1.VObj; }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(bool flag) { VBool = flag; }
                    VU(ASStringNode* node) { VS._1.VStr = node; }

                    operator ASStringNode*() const { return VS._1.VStr; }

                    bool VBool;
                    double VNumber;
                    VStruct VS;
                };

            public:
                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType valueKind) { return valueKind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void SetKind(KindType newKind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(newKind); }
                void SetWeakRef(bool isWeak) { Flags = (Flags & ~0x200) | (-static_cast<long>(isWeak) & 0x200); }

                void AddRefString() const { value.VS._1.VStr->AddRef(); }

                void ReleaseWeakRef();

                void ReleaseInternal();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PC_PDB_2019 0x142065bd0 (function name, parameter name)
            // @f4-second-body 0x142065bd0
            // A string value: a null string gives a null object, else the node's reference is taken
            // written after the Scaleform GFx 4.3 source
            Value::Value(const ASString& v)
                : Flags(kString)
                , value(v.GetNode())
            {
                if (v.IsNull())
                {
                    value = static_cast<ASStringNode*>(0);
                    SetKind(kObject);
                }
                else
                    AddRefString();
            }

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy the value holds let go; the value becomes undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PDB 1.10.155 (class, members HandleException and ExceptionObj, IsException, IgnoreException; the members
            // between are gaps)
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                void IgnoreException() { HandleException = false; }

                unsigned char unknown000[0xa8];
                bool HandleException;
                unsigned char unknown0a9[0x227];
            };

            // src: PDB 1.10.155 (class, base, members TextEventClass, TextEventExClass and ExtensionsEnabled,
            // ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class Made>
                bool ConstructInstance(SPtr<Made>& result, Object* maker, unsigned int count, const Value* args)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), maker, count, args);
                }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);

            public:
                unsigned char unknown2d0[0x78];
                SPtr<Class> TextEventClass;
                SPtr<Class> TextEventExClass;
                unsigned char unknown358[0x68];
                bool ExtensionsEnabled;
                unsigned char unknown3c1[7];
            };

            // src: PC_PDB_2019 0x1420dbef0 (function name, parameter names, the local v)
            // @f4-second-body 0x1420dbef0
            bool ASVM::_constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv)
            {
                Value v;
                classObj->Construct(v, argc, argv, true);

                if (!IsException() && !v.IsNullOrUndefined())
                {
                    pobj = v.GetObjectA();
                    return true;
                }

                pobj = 0;

                if (IsException())
                    IgnoreException();

                return false;
            }

            // src: PDB 1.10.155 (enumeration)
            enum BuiltinType
            {
                AS3Builtin_textInput = 62
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetStringManager, GetAVM; the members between
            // are gaps)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                __forceinline StringManager* GetStringManager() { return &BuiltinsMgr; }
                ASVM* GetAVM() const { return pAVM.GetPtr(); }

            private:
                unsigned char unknown028[0x20];
                AutoPtr<ASVM> pAVM;
                unsigned char unknown058[0x108];
                StringManager BuiltinsMgr;
            };

            // src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
            // Flags, GetDispObj, GetAS3Root, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                GFx::DisplayObject* GetDispObj() const { return pDispObj; }
                MovieRoot* GetAS3Root() const;

                // the script object of the display object; a pointer with its low bit set is read without it
                Instances::fl_display::DisplayObject* GetAS3Obj() const;

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                GFx::DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PC_PDB_2019 0x1420a0940 (function name)
            // @f4-second-body 0x1420a0940
            MovieRoot* AvmDisplayObj::GetAS3Root() const
            {
                return static_cast<MovieRoot*>(pDispObj->GetASMovieRoot());
            }

            // src: PDB 1.10.155 (GetAS3Obj); the library declares it force-inlined and defines it after the class,
            // written as the plain keyword
            __forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
            {
                union
                {
                    unsigned __int64 bits;
                    Instances::fl_display::DisplayObject* ptr;
                } holder;

                holder.ptr = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.pObject;

                if (holder.bits & 1)
                    holder.bits -= 1;

                return holder.ptr;
            }

            // src: PDB 1.10.155 (class, base, GetIntObj, GetMovieImpl)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            public:
                InteractiveObject* GetIntObj() const { return static_cast<InteractiveObject*>(pDispObj); }
                MovieImpl* GetMovieImpl() const { return GetIntObj()->GetMovieImpl(); }

                unsigned char unknown038[0x10];
            };

            // The library's AvmInteractiveObj::OnEvent is out of line and has no name in the shared map.
            // src: PC_PDB_2019 Scaleform_GFx_AS3_AvmInteractiveObj_OnEvent (no map name; PDB 1.10.155: AvmInteractiveObj::OnEvent(const EventId&))
            bool Scaleform_GFx_AS3_AvmInteractiveObj_OnEvent(AvmInteractiveObj* self, const EventId& eventId);

            // src: PDB 1.10.155 (class, bases, GetTextField)
            class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
            {
            public:
                __forceinline TextField* GetTextField() const { return static_cast<TextField*>(pDispObj); }

                virtual bool OnMouseEvent(const EventId& event);
            };

            // src: PC_PDB_2019 0x1420bc440 (function name, parameter name, the locals p, ptextFmt, evt and params)
            // written after the Scaleform GFx 4.3 source
            bool AvmTextField::OnMouseEvent(const EventId& event)
            {
                Scaleform_GFx_AS3_AvmInteractiveObj_OnEvent(this, event);

                if (event.Id == EventId::Event_Click)
                {
                    TextField* textField = GetTextField();

                    // a selection in progress fires nothing
                    if (textField->GetBeginIndex() != textField->GetEndIndex())
                        return false;

                    if (textField->IsHtml() && textField->MayHaveUrl())
                    {
                        Render::PointF p;
                        if (textField->IsUrlUnderMouseCursor(event.MouseIndex, &p))
                        {
                            unsigned __int64 charIndex = textField->GetCharIndexAtPoint(p.x, p.y);
                            if (!Alg::IsMax(charIndex))
                            {
                                const Render::Text::TextFormat* ptextFmt;
                                if (textField->GetTextAndParagraphFormat(&ptextFmt, 0, charIndex))
                                {
                                    if (ptextFmt->IsUrlSet())
                                    {
                                        const char* address = ptextFmt->GetUrl();

                                        // an "event:" link dispatches a link event with the rest of the address; any
                                        // other link goes to the movie's URL navigator
                                        MovieImpl* movie = GetMovieImpl();
                                        if (movie && String::CompareNoCase(address, "event:", sizeof("event:") - 1) == 0)
                                        {
                                            address += sizeof("event:") - 1;

                                            const ASString& linkName = GetAS3Root()->GetStringManager()->CreateString("link");
                                            Instances::fl_display::DisplayObject* scriptObj = GetAS3Obj();
                                            if (scriptObj != 0)
                                            {
                                                if (scriptObj->WillTrigger(linkName, false) || scriptObj->WillTrigger(linkName, true))
                                                {
                                                    SPtr<Instances::fl_events::TextEvent> evt;
                                                    Value params[] = { Value(linkName), Value(true), Value(true) };
                                                    ASVM* avm = GetAS3Root()->GetAVM();
                                                    avm->ConstructInstance(evt, avm->ExtensionsEnabled ? avm->TextEventExClass : avm->TextEventClass, 3, params);
                                                    evt->Target = scriptObj;
                                                    evt->SetText(GetAS3Root()->GetStringManager()->CreateString(address));

                                                    if (avm->ExtensionsEnabled)
                                                    {
                                                        Instances::fl_gfx::TextEventEx* extended = static_cast<Instances::fl_gfx::TextEventEx*>(evt.GetPtr());
                                                        extended->SetControllerIdx(event.ControllerIndex);
                                                        extended->SetButtonIdx(event.ButtonId);
                                                    }

                                                    scriptObj->Dispatch(evt, GetDispObj());
                                                }
                                            }
                                        }
                                        else
                                        {
                                            UrlNavigator* navigator = movie->GetUrlNavigator();
                                            if (!navigator)
                                                return true;

                                            navigator->NavigateToUrl(ptextFmt->GetUrl());
                                        }
                                    }
                                }
                            }
                        }
                    }

                    return true;
                }
                return false;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_OnMouseEvent

// @f4 0x1420c0320
namespace ns_Scaleform_GFx_AS3_MovieRoot_ProcessLoadQueueEntry {
// src: PC_PDB_2019 0x1420c0320 (function name, parameter names, the locals data, fileLen, binaryData, fileName, loc, rootPath, buf, url, urlStrGfx, bilinearImage, stripped, icinfo, rh, ccinfo and appDomain)
// src: PDB 1.10.155 (class, struct, enumeration, member, method names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
typedef unsigned char UByte;

struct AllocInfo;
class SysAllocPaged;

// src: PDB 1.10.155 (struct, the intrusive list node base of the heap; its two link unions are one gap)
template <class T>
struct ListNode
{
    unsigned char unknown000[0x10];
};

// src: PDB 1.10.155 (class, base and its slots up to Free)
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc;
    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, SysAllocPaged*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
    virtual void SetLimitHandler(LimitHandler*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (Free, AllocInHeap)
class Memory
{
public:
    static void Free(void* block) { Scaleform_Memory_pGlobalHeap->Free(block); }
    static void* AllocInHeap(MemoryHeap* from, size_t amount) { return from->Alloc(amount); }
};

// src: PDB 1.10.155 (class template, the placement of an object in a heap, the delete operators)
template <int Tag>
class NewOverrideBase
{
public:
    static void* operator new(size_t amount, MemoryHeap* from) { return Memory::AllocInHeap(from, amount); }
    static void operator delete(void* block) { Memory::Free(block); }
    static void operator delete(void* block, MemoryHeap*) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignments, the accessors); the library declares every member forced inline, written here as the plain keyword
template <class Elem>
class Ptr
{
public:
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(Elem& target) : pObject(&target) {}
    __forceinline Ptr(Elem* raw)
    {
        if (raw)
            raw->AddRef();
        pObject = raw;
    }
    __forceinline Ptr(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    __forceinline const Ptr& operator=(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }
    __forceinline const Ptr& operator=(Elem* raw)
    {
        if (raw)
            raw->AddRef();
        if (pObject)
            pObject->Release();
        pObject = raw;
        return *this;
    }
    __forceinline const Ptr& operator=(Elem& target)
    {
        if (pObject)
            pObject->Release();
        pObject = &target;
        return *this;
    }
    __forceinline Elem* GetPtr() const { return pObject; }
    __forceinline Elem& operator*() const { return *pObject; }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }

private:
    Elem* pObject;
};

// src: PDB 1.10.155 (class template, members pObject and Owner, the accessors)
template <class Elem>
class AutoPtr
{
public:
    Elem* GetPtr() const { return pObject; }
    Elem* operator->() const { return pObject; }
    Elem& operator*() const { return *pObject; }

private:
    Elem* pObject;
    bool Owner;
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the global-heap array allocator)
template <int StatTag>
class AllocatorBaseGH
{
public:
    static void Free(void* block)
    {
        if (block)
            Memory::Free(block);
    }
};

// src: PDB 1.10.155 (class template, the construction and destruction of plain elements)
template <class T>
class ConstructorPOD
{
public:
    static void DestructArray(T*, size_t) {}
};

// src: PDB 1.10.155 (struct template, bases)
template <class T, int StatTag>
struct AllocatorGH_POD : public AllocatorBaseGH<StatTag>, public ConstructorPOD<T>
{
};

// src: PDB 1.10.155 (class template, the construction and destruction of movable elements)
template <class T>
class ConstructorMov
{
public:
    static void DestructArray(T* items, size_t n)
    {
        for (size_t i = n; i > 0; --i)
            items[i - 1].~T();
    }
};

// src: PDB 1.10.155 (struct template, bases)
template <class T, int StatTag>
struct AllocatorGH : public AllocatorBaseGH<StatTag>, public ConstructorMov<T>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, the destructor)
template <class T, class AllocType, class PolicyType>
struct ArrayDataBase
{
    ArrayDataBase() : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        AllocType::DestructArray(Data, Size);
        AllocType::Free(Data);
    }
    T* Data;
    size_t Size;
    PolicyType Policy;
};

// src: PDB 1.10.155 (struct template, base)
template <class T, class AllocType, class PolicyType>
struct ArrayData : ArrayDataBase<T, AllocType, PolicyType>
{
};

// src: PDB 1.10.155 (class template, member Data, the constructor)
template <class DataType>
class ArrayBase
{
public:
    ArrayBase() {}
    DataType Data;
};

// src: PDB 1.10.155 (class template, base, the constructor)
template <class T, int StatTag, class Policy>
class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, StatTag>, Policy> >
{
public:
    ArrayPOD() {}
};

// src: PDB 1.10.155 (class template, base, the constructor)
template <class T, int StatTag, class Policy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, StatTag>, Policy> >
{
public:
    Array() {}
};

// src: PDB 1.10.155 (class, the reference count with its virtual destructor; the non-thread-safe counter is released out of line)
class RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImplCore();

protected:
    int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef, Release)
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    __forceinline void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
    void Release() const;
};

// src: PDB 1.10.155 (class, the thread-safe reference count with its virtual destructor)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef and Release, both out of line)
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: PDB 1.10.155 (class, base, the virtual AddRef and Release)
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void AddRef();
    virtual void Release();
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, base, member pWeakProxy)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
public:
    virtual ~RefCountWeakSupportImpl();

protected:
    WeakPtrProxy* pWeakProxy;
};

// src: PDB 1.10.155 (class template, base, the delete operator)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
public:
    static void operator delete(void* block) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class template, bases)
template <class T, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, bases)
template <class T, int StatTag>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, bases)
template <class T, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};

// src: PDB 1.10.155 (struct, the base of the raw atomic operations)
struct AtomicOpsRawBase
{
};

// src: PDB 1.10.155 (struct, base, the four-byte exchange-add)
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    static long ExchangeAdd_NoSync(volatile long* target, long amount) { return _InterlockedExchangeAdd(target, amount); }
};

// src: PDB 1.10.155 (struct template, base)
template <class Ops4>
struct AtomicOpsRaw_DefImpl : public Ops4
{
};

// src: PDB 1.10.155 (struct template, the raw operations by size)
template <int Bytes>
struct AtomicOpsRaw;

// src: PDB 1.10.155 (struct, base)
template <>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};

// src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
template <class T>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(T)> RawOps;
    union Overlay
    {
        T typed;
        long raw;
    };

public:
    static T ExchangeAdd_NoSync(volatile T* target, T amount)
    {
        Overlay cell;
        cell.typed = amount;
        cell.raw = RawOps::ExchangeAdd_NoSync(target, cell.raw);
        return cell.typed;
    }
};

// src: PDB 1.10.155 (class, the data pointer with the heap-type bits, the data descriptor and its release; the constructors, the assignments, Clear and GetLength are out of line)
class String
{
public:
    struct DataDesc
    {
        size_t Size;
        volatile long RefCount;
        char Data[1];
        void Release()
        {
            if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
    };
    String();
    String(const char*);
    String(const String&);
    ~String() { GetData()->Release(); }
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3)); }
    const char* ToCStr() const { return GetData()->Data; }
    size_t GetLength() const;
    void Clear();
    void operator=(const char*);
    void operator=(const String&);

private:
    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
};

size_t SFsprintf(char*, size_t, const char*, ...);

class Log;
class AmpStats;

// the global log's accessor is out of line and has no name in the shared map
// src: PC_PDB_2019 Scaleform_Log_GetGlobalLog (no map name; PDB 1.10.155: Log::GetGlobalLog())
Log* Scaleform_Log_GetGlobalLog();

class File;
class ImageFileHandlerRegistry;

// src: PDB 1.10.155 (class template, the atomic value)
template <class T>
class AtomicValueBase
{
public:
    volatile T Value;
};

// src: PDB 1.10.155 (class template, base)
template <class T>
class AtomicInt : public AtomicValueBase<T>
{
};

namespace Render
{
class Image;

// src: PDB 1.10.155 (class, base)
class ImageBase : public RefCountBaseV<Image, 3>
{
};

// src: PDB 1.10.155 (class, base)
class Image : public ImageBase
{
};
}

// src: PDB 1.10.155 (class, the empty base of the file constants)
class FileConstants
{
};

// src: PDB 1.10.155 (class, bases)
class File : public RefCountBase<File, 2>, public FileConstants
{
};

namespace GFx
{
class Movie;
class MovieImpl;
class MovieDefImpl;
class MovieDefBindStates;
class ASMovieRootBase;
class ASSupport;
class LoaderImpl;
class FileOpener;
class DisplayObjContainer;
class InteractiveObject;
class DisplayObjectBase;
class DisplayObject;
class Sprite;
class Resource;
class ImageResource;
class CharacterDef;
class MovieDataDef;
class AvmInteractiveObjBase;
class AvmDisplayObjContainerBase;
class ResourceBinding;

// src: PDB 1.10.155 (class template, the virtual destructor, the verbose switch and the warning log)
template <class T>
class LogBase
{
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
    void LogScriptWarning(const char*, ...) const;
};

// src: PDB 1.10.155 (class, the empty base of the file type constants)
class FileTypeConstants
{
};

// src: PDB 1.10.155 (class, base, the first five virtual slots)
class StateBag : public FileTypeConstants
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
};

// src: PDB 1.10.155 (class, base, the member SType)
class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_None = 0
    };
    StateType SType;
};

// src: PDB 1.10.155 (class, bases, member pLog and its accessor)
class LogState : public State, public LogBase<LogState>
{
public:
    Log* GetLog() const { return pLog ? pLog.GetPtr() : Scaleform_Log_GetGlobalLog(); }
    Ptr<Log> pLog;
};

// src: PDB 1.10.155 (class, base, members pFileOpener and pImageCreator, one gap)
class ImageCreateInfo;
class ImageCreator;

// src: PDB 1.10.155 (class, bases, the members the loader reads)
class MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
{
public:
    Ptr<FileOpener> pFileOpener;
    unsigned char unknown018[0x38];
};

// src: PDB 1.10.155 (class, base, the loader's constants)
class Loader : public StateBag
{
public:
    enum LoadConstants
    {
        LoadAll = 0,
        LoadWaitCompletion = 1,
        LoadWaitFrame1 = 2,
        LoadOrdered = 0x10,
        LoadOnThread = 0x40,
        LoadKeepBindData = 0x80,
        LoadImageFiles = 0x10000,
        LoadDisableSWF = 0x80000,
        LoadDisableImports = 0x100000,
        LoadQuietOpen = 0x200000,
        LoadDebugHeap = 0x10000000
    };
};

// src: PDB 1.10.155 (class, base, member pLog and the three accessors the loader uses)
class URLBuilder : public State
{
public:
    enum FileUse
    {
        File_Regular = 0,
        File_Import = 1,
        File_ImageImport = 2,
        File_LoadMovie = 3,
        File_LoadVars = 4,
        File_LoadXML = 5,
        File_LoadCSS = 6,
        File_Sound = 7
    };
    // src: PDB 1.10.155 (struct, members Use, FileName and ParentPath, the constructor)
    struct LocationInfo
    {
        LocationInfo(FileUse kind, const String& name, const String& parent) : Use(kind), FileName(name), ParentPath(parent) {}
        FileUse Use;
        String FileName;
        String ParentPath;
    };
    static bool ExtractFilePath(String*);
    static bool IsProtocol(const String&);
};

// src: PDB 1.10.155 (class, base, the creation of an image for a protocol, its first slot)
class ImageCreator : public State
{
public:
    virtual Render::Image* LoadProtocolImage(const ImageCreateInfo&, const String&);
};

// src: PDB 1.10.155 (class, the identifier of a resource)
class ResourceId
{
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask = 0xffff,
        IdType_Bit_TypeMask = 0xfff0000,
        IdType_Bit_SWF = 0,
        IdType_Bit_Static = 0x10000,
        IdType_Bit_Export = 0x20000,
        IdType_Bit_GenMask = 0x30000,
        IdType_Bit_TypeShift = 0x12,
        InvalidId = 0x40000
    };
    explicit ResourceId() : Id(InvalidId) {}
    explicit ResourceId(unsigned long value) : Id(value) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}

private:
    unsigned long Id;
};

class ResourceLibBase;

// src: PDB 1.10.155 (class, base, members RefCount and pLib, its virtual slots up to the resource report)
class Resource : public NewOverrideBase<2>
{
public:
    enum ResourceType
    {
        RT_CharacterDef_Bit = 0x80,
        RT_None = 0,
        RT_Image = 1,
        RT_Font = 2,
        RT_MovieDef = 3,
        RT_SoundSample = 4,
        RT_MovieDataDef = 0x80,
        RT_ButtonDef = 0x81,
        RT_TextDef = 0x82,
        RT_EditTextDef = 0x83,
        RT_SpriteDef = 0x84,
        RT_ShapeDef = 0x85,
        RT_VideoDef = 0x86,
        RT_TypeCode_Mask = 0xff00,
        RT_TypeCode_Shift = 8
    };
    enum ResourceUse
    {
        Use_None = 0,
        Use_Bitmap = 1,
        Use_Gradient = 2,
        Use_FontTexture = 3,
        Use_SoundSample = 4,
        Use_TypeCode_Mask = 0xff
    };
    virtual ~Resource();
    virtual void unknown008();
        virtual unsigned int GetResourceTypeCode() const;
    virtual void unknown018();
    void AddRef();
    void Release();
    ResourceType GetResourceType() const { return static_cast<ResourceType>((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift); }
    AtomicInt<long> RefCount;
    ResourceLibBase* pLib;
};

// src: PDB 1.10.155 (class, the creation information of an image; the constructor and SetStates)
class ImageCreateInfo
{
public:
    enum CreateType
    {
        Create_Protocol = 0,
        Create_FileImage = 1,
        Create_ExportImage = 2,
        Create_SourceImage = 3
    };
    ImageCreateInfo(CreateType kind, MemoryHeap* from = 0, unsigned imageUse = 1, Resource::ResourceUse resUse = Resource::Use_Bitmap)
    : Type(kind), pHeap(from), Use(imageUse), RUse(resUse), pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0)
    {
    }
    void SetStates(Log* logger, FileOpener* opener, ImageFileHandlerRegistry* handlers)
    {
        pFileOpener = opener;
        pLog = logger;
        pIFHRegistry = handlers;
    }
    CreateType Type;
    MemoryHeap* pHeap;
    unsigned int Use;
    Resource::ResourceUse RUse;
    Log* pLog;
    FileOpener* pFileOpener;
    ImageFileHandlerRegistry* pIFHRegistry;
    Movie* pMovie;
};

// src: PDB 1.10.155 (class, base, the constructor)
class ImageResource : public Resource
{
public:
    ImageResource(Render::Image*, ResourceUse);
    Render::ImageBase* pImage;
    unsigned char unknown020[0x40];
    ResourceUse UseType;
};

// src: PDB 1.10.155 (class, the handle of a resource, its constructor and destructor, GetResource)
class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer = 0,
        RH_Index = 1
    };
    ResourceHandle() : HType(RH_Pointer), pResource(0) {}
    ~ResourceHandle()
    {
        if (HType == RH_Pointer && pResource)
            pResource->Release();
    }
    Resource* GetResource(const ResourceBinding*) const;
    HandleType HType;
    union
    {
        unsigned int BindIndex;
        Resource* pResource;
    };
};

// src: PDB 1.10.155 (struct, members, the constructor)
struct CharacterCreateInfo
{
    CharacterCreateInfo(CharacterDef* def, MovieDefImpl* bindDef) : pCharDef(def), pBindDefImpl(bindDef), pResource(0) {}
    CharacterDef* pCharDef;
    MovieDefImpl* pBindDefImpl;
    Resource* pResource;
};

// src: PDB 1.10.155 (class, base, the identifier)
class CharacterDef : public Resource
{
public:
    enum CharacterDefType
    {
        Unknown = 0,
        Shape = 1,
        MovieData = 2,
        Sprite = 3,
        TextField = 4,
        StaticText = 5,
        Button = 6,
        Video = 7,
        Bitmap = 8,
        EmptySprite = 9
    };
    enum
    {
        CharId_ImageMovieDef_ImageResource = 0
    };
    ResourceId Id;
};

// src: PDB 1.10.155 (class, base)
class TimelineDef : public CharacterDef
{
};

// src: PDB 1.10.155 (class, vfptr)
class ResourceReport
{
public:
    virtual void unknown000();
};

// src: PDB 1.10.155 (struct, members FileLength and the rest as one gap)
struct MovieHeaderData
{
    unsigned long FileLength;
    unsigned char unknown004[0x7c];
};

// src: PDB 1.10.155 (struct, the information about a movie; its members are not read here, so one gap, and the flag constants)
struct MovieInfo
{
    enum SWFFlagConstants
    {
        SWF_Compressed = 1,
        SWF_Stripped = 0x10
    };
    unsigned char unknown000[0x24];
};

// src: PDB 1.10.155 (class, bases, the constants of the file attributes)
class MovieDef : public Resource, public StateBag
{
public:
    enum FileAttrFlags
    {
        FileAttr_UseNetwork = 1,
        FileAttr_UseActionScript3 = 8,
        FileAttr_HasMetadata = 0x10
    };
        virtual unsigned int GetVersion() const = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual unsigned int GetSWFFlags() const = 0;
    virtual const char* GetFileURL() const = 0;
};

// src: PDB 1.10.155 (class, bases, members MovieType and pData; its nested load data)
class MovieDataDef : public TimelineDef, public ResourceReport
{
public:
    enum MovieDataType
    {
        MT_Empty = 0,
        MT_Flash = 1,
        MT_Image = 2
    };
    // src: PDB 1.10.155 (class, base, the members the loader reads)
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 264>
    {
    public:
        unsigned char unknown010[0x28];
    };
    // src: PDB 1.10.155 (class, base, the members the loader reads)
    class LoadTaskData : public LoadTaskDataBase
    {
    public:
        bool GetResourceHandle(ResourceHandle*, ResourceId) const;
        unsigned char unknown038[0x18];
        MovieHeaderData Header;
        unsigned int FileAttributes;
        unsigned char unknown0d4[0x13c];
    };
    unsigned int GetFileBytes() const { return pData->Header.FileLength; }
    int GetASVersion() const { return (pData->FileAttributes & MovieDef::FileAttr_UseActionScript3) ? 3 : 2; }
    bool GetResourceHandle(ResourceHandle* handle, ResourceId id) const { return pData->GetResourceHandle(handle, id); }
    unsigned char unknown028[0x10];
    MovieDataType MovieType;
    Ptr<LoadTaskData> pData;
};

// src: PDB 1.10.155 (class, the resources of a movie definition, as one gap)
class ResourceBinding
{
public:
    MemoryHeap* pHeap;
    unsigned char unknown008[0x48];
};

// src: PDB 1.10.155 (class, base, the members after the resource binding)
class MovieDefImpl : public MovieDef
{
public:
    // src: PDB 1.10.155 (class, base, members pDataDef, LoadFlags and ResourceBinding)
    class BindTaskData : public RefCountBase<BindTaskData, 2>
    {
    public:
        MemoryHeap* pHeap;
        Ptr<MovieDataDef> pDataDef;
        MovieDefImpl* pDefImpl_Unsafe;
        unsigned int LoadFlags;
        GFx::ResourceBinding ResourceBinding;
    };
    MovieDataDef* GetDataDef() const { return pBindData->pDataDef; }
    unsigned int GetLoadFlags() const { return pBindData->LoadFlags; }
    unsigned int GetFileBytes() const { return GetDataDef()->GetFileBytes(); }
    GFx::ResourceBinding& GetResourceBinding() { return pBindData->ResourceBinding; }
    unsigned char unknown020[0x18];
    Ptr<BindTaskData> pBindData;
};

class LoadQueueEntry;

// src: PDB 1.10.155 (class, base, the members pBindStates, pLog and pImageFileHandlerRegistry and their accessors)
class LoadStates : public RefCountBase<LoadStates, 2>
{
public:
    Log* GetLog() const { return pLog ? pLog->GetLog() : 0; }
    LogState* GetLogState() const { return pLog; }
    FileOpener* GetFileOpener() const { return pBindStates->pFileOpener; }
    ImageFileHandlerRegistry* GetImageFileHandlerRegistry() const { return pImageFileHandlerRegistry; }
    File* OpenFile(const char*, unsigned = 0);
    void BuildURL(String*, const URLBuilder::LocationInfo&) const;
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
    unsigned char unknown020[0x18];
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
    unsigned char unknown040[0x50];
};

// the image creator's accessor is out of line and has no name in the shared map
// src: PC_PDB_2019 Scaleform_GFx_LoadStates_GetImageCreator (no map name; PDB 1.10.155: LoadStates::GetImageCreator() const)
ImageCreator* Scaleform_GFx_LoadStates_GetImageCreator(const LoadStates* self);

// src: PDB 1.10.155 (class, bases, the loading entry points)
class LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
{
public:
    struct LoadStackItem;
    static bool IsProtocolImage(const String&, bool*, bool* = 0);
    static MovieDefImpl* CreateMovie_LoadState(LoadStates*, const URLBuilder::LocationInfo&, unsigned, LoadStackItem* = 0, size_t = 0);
    static MovieDefImpl* CreateMovie_LoadState(LoadStates*, const ArrayPOD<UByte, 2, ArrayDefaultPolicy>&, unsigned, LoadStackItem* = 0, size_t = 0);
    unsigned char unknown020[0x58];
};

// src: PDB 1.10.155 (class, base, the members Type, URL, QuietOpen and Canceled)
class LoadQueueEntry : public NewOverrideBase<327>
{
public:
    enum LoadType
    {
        LT_LoadMovie = 0,
        LT_UnloadMovie = 1,
        LT_LoadLevel = 2,
        LT_UnloadLevel = 3,
        LT_LoadXML = 8,
        LT_LoadCSS = 0x10,
        LT_LoadText = 4,
        LT_LoadBinary = 0x20
    };
    enum LoadTypeFlags
    {
        LTF_None = 0,
        LTF_UnloadFlag = 1,
        LTF_LevelFlag = 2,
        LTF_VarsFlag = 4,
        LTF_XMLFlag = 8,
        LTF_CSSFlag = 0x10,
        LTF_BinaryFlag = 0x20
    };
    enum LoadMethod
    {
        LM_None = 0,
        LM_Get = 1,
        LM_Post = 2
    };
    virtual ~LoadQueueEntry();
    LoadQueueEntry* pNext;
    LoadType Type;
    LoadMethod Method;
    String URL;
    unsigned long EntryTime;
    bool QuietOpen;
    bool Canceled;
};

// src: PDB 1.10.155 (class, base, the log and message functions)
// the base of the interface to the script machine
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
        virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
};

// src: PDB 1.10.155 (class, base)
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
        virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
};

// src: PDB 1.10.155 (class, base)
class AvmDisplayObjContainerBase : public AvmInteractiveObjBase
{
};

// src: PDB 1.10.155 (class, base)
class AvmSpriteBase : public AvmDisplayObjContainerBase
{
};

// src: PDB 1.10.155 (class, bases, members and the slots up to SetFOV and OnEventLoad)
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
        virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknownVirtual020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void SetFOV(double);
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual MovieDefImpl* GetResourceMovieDef() const;
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void OnEventLoad();
    AvmDisplayObjBase* GetAvmObjImpl();
    unsigned char unknown020[0x4a];
    unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
    unsigned char unknown06e[2];
};

// written after the Scaleform GFx 4.3 source: the library defines this accessor outside the class, forced inline
__forceinline AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
{
    return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
}

// src: PDB 1.10.155 (class, base, the flags and the timeline object flag)
class DisplayObject : public DisplayObjectBase
{
public:
    enum FlagMasks
    {
        Mask_TimelineObject = 1,
        Mask_InstanceBasedName = 2,
        Mask_UsedAsMask = 4,
        Mask_AcceptAnimMoves = 8,
        Mask_ContinueAnimation = 0x10,
        Mask_ExecutionAborted = 0x20
    };
    void SetTimelineObjectFlag(bool on) { (on) ? Flags |= Mask_TimelineObject : Flags &= (~Mask_TimelineObject); }
    unsigned char unknown070[0x18];
    unsigned short Flags;
    unsigned char unknown08a[6];
};

// src: PDB 1.10.155 (class, base, the members and the play list)
class InteractiveObject : public DisplayObject
{
public:
    template <class T>
    void ModifyOptimizedPlayListLocal();
    unsigned char unknown090[0x48];
};

// the play list's insertion is out of line and has no name in the shared map
// src: PC_PDB_2019 Scaleform_GFx_InteractiveObject_AddToPlayList (no map name; PDB 1.10.155: InteractiveObject::AddToPlayList())
void Scaleform_GFx_InteractiveObject_AddToPlayList(InteractiveObject* self);

// src: PDB 1.10.155 (class, base, the members of the display list)
class DisplayObjContainer : public InteractiveObject
{
public:
    unsigned char unknown0d8[0x38];
};

// src: PDB 1.10.155 (class, base, the members of the timeline)
class Sprite : public DisplayObjContainer
{
public:
    void SetLoadedSeparately(bool = true);
    unsigned char unknown110[0x30];
};

// src: PDB 1.10.155 (class, base, the members and the vtable slots up to the movie)
class Movie : public RefCountBase<Movie, 327>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
};

String GetUrlStrGfx(const String&);

// src: PDB 1.10.155 (class, base, the members up to the main movie, the heap accessor and CreateImageMovieDef)
class MovieImpl : public Movie
{
public:
    MemoryHeap* GetMovieHeap() const { return pHeap; }
    __forceinline MovieDefImpl* GetMovieDefImpl() const { return pMainMovieDef; }
    InteractiveObject* GetMainContainer() const { return pMainMovie; }
    static bool ReadTextData(String*, File*, int*, bool);
    static bool ReadBinaryData(ArrayPOD<UByte, 2, ArrayDefaultPolicy>*, File*, int*);
    MovieDefImpl* CreateImageMovieDef(ImageResource*, bool, const char*, LoadStates*);
    unsigned char unknown020[0x10];
    Ptr<AmpStats> AdvanceStats;
    unsigned char unknown038[8];
    MemoryHeap* pHeap;
    Ptr<MovieDefImpl> pMainMovieDef;
    InteractiveObject* pMainMovie;
};

// src: PDB 1.10.155 (class, base, the members pMovieImpl, pASSupport and AVMVersion, the slots up to ResolveStickyVariables)
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    virtual ~ASMovieRootBase();
        virtual void SetMovie(MovieImpl*) = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void DoActions() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
    virtual void unknown0b0() = 0;
    virtual void unknown0b8() = 0;
    virtual void unknown0c0() = 0;
    virtual void unknown0c8() = 0;
    virtual void unknown0d0() = 0;
    virtual void unknown0d8() = 0;
    virtual void unknown0e0() = 0;
    virtual void unknown0e8() = 0;
    virtual void unknown0f0() = 0;
    virtual void unknown0f8() = 0;
    virtual void unknown100() = 0;
    virtual void unknown108() = 0;
    virtual void unknown110() = 0;
    virtual void unknown118() = 0;
    virtual void ProcessLoadQueueEntry(LoadQueueEntry*, LoadStates*) = 0;
    virtual void unknown128() = 0;
    virtual void unknown130() = 0;
    virtual void unknown138() = 0;
    virtual void ResolveStickyVariables(InteractiveObject*) = 0;
    __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }
    __forceinline ASSupport* GetASSupport() const { return pASSupport; }
    MovieImpl* pMovieImpl;
    Ptr<ASSupport> pASSupport;
    unsigned char AVMVersion;
};

// src: PDB 1.10.155 (class, base, the creation of a character instance)
class ASSupport : public State
{
public:
    virtual ~ASSupport();
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl*, const CharacterCreateInfo&, InteractiveObject*, ResourceId, CharacterDef::CharacterDefType) = 0;
};

class EventId;

// src: PDB 1.10.155 (class, base, the listener interface and its slots)
class KeyboardState : public RefCountBase<KeyboardState, 2>
{
public:
    class IListener
    {
    public:
        virtual ~IListener();
        virtual void OnKeyDown(InteractiveObject*, const EventId&, int) = 0;
        virtual void OnKeyUp(InteractiveObject*, const EventId&, int) = 0;
        virtual void Update(const EventId&) = 0;
    };
};

namespace AS3
{
class ASRefCountCollector;

// src: PDB 1.10.155 (class template RefCountCollector, the collector base, as declared; class template RefCountBaseGC, base, member RefCount, the first three virtual slots, AddRef, Release, ReleaseInternal); the reference count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators)
template <int Id>
class RefCountCollector : public RefCountBase<RefCountCollector<Id>, Id>
{
    unsigned char unknown010[0x98];
};

template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
    enum States
    {
        State_InUse = 0
    };
    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }
    void Release() const
    {
        if (IsRefCntZero())
            return;
        Decrement();
        ReleaseInternal();
    }

private:
    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    void Decrement() const { --RefCount; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void ReleaseInternal() const;
    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignment, GetPtr, the conversion to a pointer, AddRef, Release); a pointer with its low bit set holds no reference
template <class T>
class SPtr
{
public:
    SPtr(T* raw = 0) : pObject(raw) { AddRef(); }
    SPtr(const SPtr<T>& other) : pObject(other.pObject) { AddRef(); }
    ~SPtr() { Release(); }
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* pObject;
};

// src: PDB 1.10.155 (class, base, the members up to the user data holder)
class Object : public GASRefCountBase
{
public:
    unsigned char unknown028[0x18];
};

// src: PDB 1.10.155 (class, base)
class Instance : public Object
{
};

// src: PDB 1.10.155 (class, base, the forced collection)
class ASRefCountCollector : public RefCountCollector<328>
{
public:
    void ForceCollect(AmpStats*, unsigned = 0);
};

// src: PDB 1.10.155 (class, base, the members up to the garbage collector's guard)
class VM : public NewOverrideBase<329>
{
public:
    // src: PDB 1.10.155 (class, member GC)
    class GCGuard
    {
    public:
        ASRefCountCollector& GC;
        ASRefCountCollector& GetGC() const { return GC; }
    };
    virtual ~VM();
    ASRefCountCollector& GetGC() const { return GC.GetGC(); }
    unsigned char unknown008[0x10];
    GCGuard GC;
};

// src: PDB 1.10.155 (class, base)
class ASVM : public VM
{
};

// src: PDB 1.10.155 (class, base, the enable switch of the application domains)
class VMAppDomain : public GASRefCountBase
{
public:
    static bool IsEnabled() { return Scaleform_GFx_AS3_VMAppDomain_Enabled; }
    static bool Scaleform_GFx_AS3_VMAppDomain_Enabled;   // VMAppDomain::Enabled (src: PDB 1.10.155; no map name)
};

// src: PDB 1.10.155 (class, base, the callbacks of a loading object)
class NotifyLoadInitC : public RefCountBase<NotifyLoadInitC, 2>
{
public:
        virtual void OpenEventCallback() = 0;
    virtual void InitEventCallback() = 0;
    virtual void ErrorEventCallback() = 0;
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public Instance
{
};
}

namespace fl_events
{
// src: PDB 1.10.155 (class, base, the members as one gap)
class EventDispatcher : public fl::Object
{
public:
    unsigned char unknown040[0x18];
};
}

namespace fl_display
{
class LoaderInfo;
class Loader;

// src: PDB 1.10.155 (class, base, the members pLoaderInfo, pDispObj and pReleaseProxy, SetLoaderInfo)
class DisplayObject : public fl_events::EventDispatcher
{
public:
    void SetLoaderInfo(const Loader&);
    unsigned char unknown058[8];
    Ptr<GFx::DisplayObject> pDispObj;
    unsigned char unknown068[8];
};

// src: PDB 1.10.155 (class, base, one member)
class InteractiveObject : public DisplayObject
{
public:
    unsigned char unknown070[8];
};

// src: PDB 1.10.155 (class, base, the accessor of the container behind the object)
class DisplayObjectContainer : public InteractiveObject
{
public:
    GFx::DisplayObjContainer* GetDisplayObjContainer() const { return static_cast<GFx::DisplayObjContainer*>(pDispObj.GetPtr()); }
};

// src: PDB 1.10.155 (class, base, the member pContentLoaderInfo and the events of the loader)
class Loader : public DisplayObjectContainer
{
public:
    LoaderInfo* GetContentLoaderInfo() const;
    void ExecuteOpenEvent();
    void ExecuteErrorEvent(const char*);
    void ExecuteProgressEvent(unsigned __int64, unsigned __int64);
    void ExecuteInitEvent(GFx::DisplayObject*);
    void ExecuteCompleteEvent();
    void QueueInitEvent(GFx::DisplayObject*, Ptr<NotifyLoadInitC>);
    void QueueCompleteEvent();
    unsigned char unknown078[8];
};
}

namespace fl_system
{
// src: PDB 1.10.155 (class, base, the member VMDomain and its accessor)
class ApplicationDomain : public fl::Object
{
public:
    VMAppDomain& GetAppDomain() const { return *VMDomain; }
    SPtr<VMAppDomain> VMDomain;
};
}

namespace fl_display
{
// src: PDB 1.10.155 (class, base, the accessor of the application domain)
class LoaderInfo : public fl_events::EventDispatcher
{
public:
    SPtr<fl_system::ApplicationDomain> applicationDomainGet();
};
}

namespace fl_net
{
// src: PDB 1.10.155 (class, base, the loading functions)
class URLLoader : public fl_events::EventDispatcher
{
public:
    bool IsLoadingVariables() const;
    bool IsLoadingText() const;
    void ExecuteErrorEvent(const char*);
    void SetVariablesDataString(const char*);
    void SetTextString(const char*);
    void SetBinaryData(const ArrayPOD<UByte, 2, ArrayDefaultPolicy>&);
    void ExecuteOpenEvent();
    void ExecuteProgressEvent(unsigned long, unsigned long);
    void ExecuteCompleteEvent();
};

// the binary-format test is out of line and has no name in the shared map
// src: PC_PDB_2019 Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingBinary (no map name; PDB 1.10.155: URLLoader::IsLoadingBinary() const)
bool Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingBinary(const URLLoader* self);
}
}

// src: PDB 1.10.155 (class, base, the members mLoader, mURLLoader, mBytes and NotifyLoadInitCInterface)
class LoadQueueEntry : public GFx::LoadQueueEntry
{
public:
    SPtr<Instances::fl_display::Loader> mLoader;
    SPtr<Instances::fl_net::URLLoader> mURLLoader;
    unsigned char unknown038[8];
    AutoPtr<ArrayPOD<UByte, 2, ArrayDefaultPolicy> > mBytes;
    Ptr<NotifyLoadInitC> NotifyLoadInitCInterface;
    bool FirstExec;
};

// src: PDB 1.10.155 (class, bases, the members of the script interface of a display object)
class AvmDisplayObj : public NewOverrideBase<323>, public AvmDisplayObjBase
{
public:
        virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    bool CreateASInstanceNoCtor();
    unsigned int CallCtor(bool);
    void SetAppDomain(VMAppDomain&);
    bool HasAS3Obj() const { return pAS3RawPtr || pAS3CollectiblePtr.GetPtr(); }
    Instances::fl_display::DisplayObject* GetAS3Obj() const;
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;
    GFx::DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;
};

// written after the Scaleform GFx 4.3 source: the library defines this accessor outside the class, forced inline
__forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
{
    union
    {
        unsigned __int64 v;
        Instances::fl_display::DisplayObject* p;
    } u;
    u.p = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
    if (u.v & 1)
        u.v -= 1;
    return u.p;
}

// src: PDB 1.10.155 (class, bases, the members of the interactive script interface)
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
        virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    unsigned char MouseOverCnt;
    unsigned char Flags;
};

// src: PDB 1.10.155 (class, bases, the adding of a child and the slots up to ExecuteInitActionFrameTags)
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
public:
        virtual void unknown0d0();
    virtual void ExecuteInitActionFrameTags(unsigned int);
    virtual void unknown0e0();
    virtual void unknown0e8();
    void AddChild(DisplayObjectBase*);
};

// src: PDB 1.10.155 (class, bases)
class AvmSprite : public AvmDisplayObjContainer, public AvmSpriteBase
{
public:
    unsigned char unknown058[0x10];
    unsigned char Flags;
};

// src: PDB 1.10.155 (class, bases, the member pDefImpl and pImage, SetImage)
class AvmBitmap : public GFx::DisplayObject, public AvmDisplayObj
{
public:
    void SetImage(ImageResource*);
    Ptr<MovieDefImpl> pDefImpl;
    Ptr<ImageResource> pImage;
};

// the library's conversions from a display object to its script interface (null stays null); the library declares them forced inline, written as the plain keyword
__forceinline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* obj)
{
    if (!obj)
        return 0;
    return static_cast<AvmDisplayObj*>(obj->GetAvmObjImpl());
}

__forceinline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* obj)
{
    if (!obj)
        return 0;
    return static_cast<AvmDisplayObjContainer*>(obj->GetAvmObjImpl()->ToAvmDispContainerBase());
}

__forceinline AvmSprite* ToAvmSprite(InteractiveObject* obj)
{
    return static_cast<AvmSprite*>(static_cast<AvmDisplayObj*>(obj->GetAvmObjImpl()));
}

// src: PDB 1.10.155 (class, the slots of the user interface hooks, the state members)
class FlashUI
{
public:
    enum StateType
    {
        sError = 0,
        sBreakpoint = 1,
        sPreStep = 2,
        sStep = 3
    };
    virtual ~FlashUI();
    virtual void unknown008() = 0;
    virtual bool OnOpCode(unsigned __int64) = 0;
    StateType State;
    bool NeedToCheck;
};

// src: PDB 1.10.155 (class, bases, the members pAVM and the accessors the loader uses, the loading of a queue entry)
class MovieRoot : public ASMovieRootBase, public FlashUI, public KeyboardState::IListener
{
public:
    virtual ~MovieRoot();
    virtual void ProcessLoadQueueEntry(GFx::LoadQueueEntry* pentry, LoadStates* pls);
    void AddLoadedMovieDef(MovieDefImpl* pdef);
    // plain accessors
    ASVM* GetAVM() const { return pAVM.GetPtr(); }
    __forceinline MemoryHeap* GetMovieHeap() const { return pMovieImpl->GetMovieHeap(); }
    DisplayObjContainer* GetMainContainer() const { return static_cast<DisplayObjContainer*>(pMovieImpl->GetMainContainer()); }
    __forceinline MovieDefImpl* GetMovieDefImpl() const { return pMovieImpl->GetMovieDefImpl(); }
    bool GetRootFilePath(String*) const;
    unsigned char unknown040[8];
    AutoPtr<ASVM> pAVM;
};

// @f4-second-body 0x1420ce570
// src: PC_PDB_2019 0x1420ce570 (function name, parameter name)
// written after the Scaleform GFx 4.3 source (the library defines it in the display object's source file)
void AvmDisplayObj::SetAppDomain(VMAppDomain& appDomain)
{
    if (VMAppDomain::IsEnabled())
        AppDomain = &appDomain;
}

// @f4-second-body 0x1420abcb0
// src: PC_PDB_2019 0x1420abcb0 (function name, parameter name)
// written after the Scaleform GFx 4.3 source (the library defines it in the interpreter root's source file)
bool MovieRoot::GetRootFilePath(String* ppath) const
{
    if (!GetMainContainer())
    {
        ppath->Clear();
        return false;
    }
    *ppath = GetMovieDefImpl()->GetFileURL();
    if (!URLBuilder::ExtractFilePath(ppath))
    {
        ppath->Clear();
        return false;
    }
    return true;
}

// src: PC_PDB_2019 0x1420c0320 (function name, parameter names, the locals)
// written after the Scaleform GFx 4.3 source
void MovieRoot::ProcessLoadQueueEntry(GFx::LoadQueueEntry* pentry, LoadStates* pls)
{
    if (pentry->Canceled)
        return;
    LoadQueueEntry& loadEntry = static_cast<LoadQueueEntry&>(*pentry);
    if (pentry->Type & (LoadQueueEntry::LTF_VarsFlag | LoadQueueEntry::LTF_BinaryFlag))
    {
        // loading data through a URL loader
        bool failed = false;
        String data;
        ArrayPOD<UByte, 2, ArrayDefaultPolicy> binaryData;
        int fileLen = 0;
        {
            String rootPath;
            GetRootFilePath(&rootPath);
            URLBuilder::LocationInfo loc(URLBuilder::File_LoadVars, pentry->URL, rootPath);
            String fileName;
            pls->BuildURL(&fileName, loc);
            Ptr<File> openedFile;
            // the library's local for its HTTP-loading path, which this configuration leaves out
            Array<UByte, 2, ArrayDefaultPolicy> httpBytes;
            if (URLBuilder::IsProtocol(fileName))
            {
                // the build has no protocol loading
            }
            else
            {
                openedFile = *pls->OpenFile(fileName.ToCStr());
            }
            if (openedFile)
            {
                if (loadEntry.mURLLoader->IsLoadingVariables())
                    MovieImpl::ReadTextData(&data, openedFile, &fileLen, true);
                else if (loadEntry.mURLLoader->IsLoadingText())
                    MovieImpl::ReadTextData(&data, openedFile, &fileLen, false);
                else if (Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingBinary(loadEntry.mURLLoader))
                    MovieImpl::ReadBinaryData(&binaryData, openedFile, &fileLen);
            }
            else
            {
                char buf[1024];
                SFsprintf(buf, sizeof(buf), "Can't open %s", fileName.ToCStr());
                loadEntry.mURLLoader->ExecuteErrorEvent(buf);
                failed = true;
            }
        }
        if (!failed)
        {
            if (loadEntry.mURLLoader->IsLoadingVariables())
                loadEntry.mURLLoader->SetVariablesDataString(data.ToCStr());
            else if (loadEntry.mURLLoader->IsLoadingText())
                loadEntry.mURLLoader->SetTextString(data.ToCStr());
            else if (Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingBinary(loadEntry.mURLLoader))
                loadEntry.mURLLoader->SetBinaryData(binaryData);
            loadEntry.mURLLoader->ExecuteOpenEvent();
            loadEntry.mURLLoader->ExecuteProgressEvent(fileLen, fileLen);
            loadEntry.mURLLoader->ExecuteCompleteEvent();
        }
    }
    else
    {
        // loading a movie or a bitmap through a loader
        String url(pentry->URL), urlStrGfx;
        bool stripped = false;
        LogState* logState = pls->GetLogState();
        Ptr<MovieDefImpl> loadedDef;
        unsigned parentFlags = GetMovieDefImpl()->GetLoadFlags();
        if (GetMainContainer())
            stripped = ((GetMainContainer()->GetResourceMovieDef()->GetSWFFlags() & MovieInfo::SWF_Stripped) != 0);
        // a stripped file may have a stripped loadMovie too, so the gfx file is tried first
        if (stripped)
            urlStrGfx = GetUrlStrGfx(url);
        bool bilinearImage = 0;
        bool protocolImage = LoaderImpl::IsProtocolImage(url, &bilinearImage);
        if (protocolImage)
        {
            ImageCreator* imageMaker = Scaleform_GFx_LoadStates_GetImageCreator(pls);
            if (imageMaker)
            {
                ImageCreateInfo icinfo(ImageCreateInfo::Create_Protocol, GetMovieHeap());
                icinfo.SetStates(pls->GetLog(), pls->GetFileOpener(), pls->GetImageFileHandlerRegistry());
                icinfo.pMovie = GetMovieImpl();
                Ptr<Render::Image> madeImage = *imageMaker->LoadProtocolImage(icinfo, url.ToCStr());
                if (madeImage)
                {
                    Ptr<ImageResource> imageHolder = *new(GetMovieHeap()) ImageResource(madeImage, Resource::Use_Bitmap);
                    if (imageHolder)
                        loadedDef = *pMovieImpl->CreateImageMovieDef(imageHolder, bilinearImage, url.ToCStr(), pls);
                }
                else
                {
                    if (logState)
                        logState->LogScriptWarning("ImageCreator::LoadProtocolImage failed to load image \"%s\"", url.ToCStr());
                    loadEntry.mLoader->ExecuteErrorEvent(url.ToCStr());
                    goto loadDone;
                }
            }
            else
            {
                if (logState)
                    logState->LogScriptWarning("ImageCreator is not installed, failed to load image \"%s\"", url.ToCStr());
                loadEntry.mLoader->ExecuteErrorEvent(url.ToCStr());
            }
        }
        else
        {
            unsigned flagsForLoad = parentFlags | Loader::LoadImageFiles | Loader::LoadWaitCompletion;
            if (pentry->QuietOpen)
                flagsForLoad |= Loader::LoadQuietOpen;
            if (!loadEntry.mBytes.GetPtr())
            {
                String rootPath;
                GetRootFilePath(&rootPath);
                if (urlStrGfx.GetLength() > 0)
                {
                    URLBuilder::LocationInfo loc(URLBuilder::File_LoadMovie, urlStrGfx, rootPath);
                    loadedDef = *LoaderImpl::CreateMovie_LoadState(pls, loc, flagsForLoad);
                }
                if (!loadedDef)
                {
                    URLBuilder::LocationInfo loc(URLBuilder::File_LoadMovie, url, rootPath);
                    loadedDef = *LoaderImpl::CreateMovie_LoadState(pls, loc, flagsForLoad);
                }
            }
            else
            {
                // loading from a byte array
                loadedDef = *LoaderImpl::CreateMovie_LoadState(pls, *loadEntry.mBytes.GetPtr(), flagsForLoad);
            }
            if (loadedDef)
            {
                if (loadedDef->GetVersion() != ~0u && (loadedDef->GetVersion() < 9 || loadedDef->GetDataDef()->GetASVersion() < 3))
                {
                    if (logState && !pentry->QuietOpen)
                        logState->LogScriptWarning("Failed loading SWF \"%s\": ActionScript version mismatch", url.ToCStr());
                    loadEntry.mLoader->ExecuteErrorEvent(url.ToCStr());
                    if (loadEntry.NotifyLoadInitCInterface)
                        loadEntry.NotifyLoadInitCInterface->ErrorEventCallback();
                    loadedDef = NULL;
                    goto loadDone;
                }
            }
            else
            {
                if (logState && !pentry->QuietOpen)
                    logState->LogScriptWarning("Failed loading URL \"%s\"", url.ToCStr());
                loadEntry.mLoader->ExecuteErrorEvent(url.ToCStr());
                if (loadEntry.NotifyLoadInitCInterface)
                    loadEntry.NotifyLoadInitCInterface->ErrorEventCallback();
                goto loadDone;
            }
        }
        if (loadedDef)
            AddLoadedMovieDef(loadedDef);
        loadEntry.mLoader->ExecuteOpenEvent();
        if (loadEntry.NotifyLoadInitCInterface)
            loadEntry.NotifyLoadInitCInterface->OpenEventCallback();
        DisplayObjContainer* container = loadEntry.mLoader->GetDisplayObjContainer();
        ResourceId createId = ResourceId();
        Ptr<GFx::DisplayObject> resultChar;
        if (loadedDef && loadedDef->GetDataDef()->MovieType == MovieDataDef::MT_Image)
        {
            // a bitmap
            CharacterCreateInfo ccinfo(loadedDef->GetDataDef(), loadedDef);
            Ptr<AvmBitmap> bitmapChar = *static_cast<AvmBitmap*>(GetASSupport()->CreateCharacterInstance(GetMovieImpl(), ccinfo, NULL, createId, CharacterDef::Bitmap));
            ResourceHandle rh;
            if (loadedDef->GetDataDef()->GetResourceHandle(&rh, ResourceId(CharacterDef::CharId_ImageMovieDef_ImageResource)))
            {
                Resource* foundRes = rh.GetResource(&loadedDef->GetResourceBinding());
                if (foundRes)
                {
                    if (foundRes->GetResourceType() == Resource::RT_Image)
                        bitmapChar->SetImage(static_cast<ImageResource*>(foundRes));
                }
            }
            ToAvmDisplayObjContainer(container)->AddChild(bitmapChar);
            AvmDisplayObj* bitmapAvm = ToAvmDisplayObj(bitmapChar);
            if (!bitmapAvm->HasAS3Obj())
            {
                if (bitmapAvm->CreateASInstanceNoCtor())
                {
                    bitmapAvm->GetAS3Obj()->SetLoaderInfo(*loadEntry.mLoader);
                    bitmapAvm->CallCtor(true);
                }
            }
            resultChar = bitmapChar;
        }
        else
        {
            // a movie
            Ptr<Sprite> spriteChar;
            createId = ResourceId(0);
            if (loadedDef)
            {
                // everything left over is collected before the new objects are created
                if (GetAVM())
                    GetAVM()->GetGC().ForceCollect(pMovieImpl->AdvanceStats);
                loadEntry.mLoader->ExecuteProgressEvent(loadedDef->GetFileBytes(), loadedDef->GetFileBytes());
                CharacterCreateInfo ccinfo(loadedDef->GetDataDef(), loadedDef);
                spriteChar = *static_cast<Sprite*>(GetASSupport()->CreateCharacterInstance(GetMovieImpl(), ccinfo, NULL, createId, CharacterDef::Sprite));
                spriteChar->SetLoadedSeparately();
                spriteChar->SetTimelineObjectFlag(true);
                spriteChar->OnEventLoad();
                Scaleform_GFx_InteractiveObject_AddToPlayList(spriteChar);
                AvmSprite* spriteAvm = ToAvmSprite(spriteChar);
                if (loadEntry.mLoader)
                {
                    Instances::fl_display::LoaderInfo* contentInfo = loadEntry.mLoader->GetContentLoaderInfo();
                    if (contentInfo != NULL)
                    {
                        SPtr<Instances::fl_system::ApplicationDomain> appDomain = contentInfo->applicationDomainGet();
                        if (appDomain)
                            spriteAvm->SetAppDomain(appDomain->GetAppDomain());
                    }
                }
                spriteAvm->ExecuteInitActionFrameTags(0);
                spriteChar->SetFOV(55.0f);
                if (!spriteAvm->HasAS3Obj())
                {
                    if (spriteAvm->CreateASInstanceNoCtor())
                    {
                        spriteAvm->GetAS3Obj()->SetLoaderInfo(*loadEntry.mLoader);
                        spriteAvm->CallCtor(true);
                    }
                }
                ToAvmDisplayObjContainer(container)->AddChild(spriteChar);
                ResolveStickyVariables(spriteChar);
                spriteChar->ModifyOptimizedPlayListLocal<Sprite>();
            }
            bool spriteMade = (spriteChar.GetPtr() != NULL);
            if (spriteMade)
                DoActions();
            resultChar = spriteChar;
        }
        if (!protocolImage)
        {
            loadEntry.mLoader->QueueInitEvent(resultChar, loadEntry.NotifyLoadInitCInterface);
            loadEntry.mLoader->QueueCompleteEvent();
        }
        else
        {
            // a user protocol generates the events right away
            loadEntry.mLoader->ExecuteInitEvent(resultChar);
            if (loadEntry.NotifyLoadInitCInterface)
                loadEntry.NotifyLoadInitCInterface->InitEventCallback();
            loadEntry.mLoader->ExecuteCompleteEvent();
        }
    }

loadDone:;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ProcessLoadQueueEntry
