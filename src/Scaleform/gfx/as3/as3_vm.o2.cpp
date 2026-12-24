// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include <type_traits>

// @f4 0x142063570
namespace ns_Scaleform_GFx_AS3_SlotInfo_ctor_void {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And4And8And10And18And20(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 0) = 0xffff8000;
    *reinterpret_cast<uint32_t*>(fields + 4) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    return fields;
}
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_ctor_void

// @f4 0x142063590
namespace ns_Scaleform_GFx_AS3_Slots_ctor {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" TargetStruct* Scaleform_GFx_AS3_Slots_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk28 = 0;

    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_ctor

// @f4 0x1420635b0
namespace ns_Scaleform_GFx_AS3_StackReader_ctor {
// A range over a 64-byte block: its start and its end.
struct BlockRange
{
	char* m_begin;  // 00
	char* m_end;    // 08

	BlockRange* Scaleform_GFx_AS3_StackReader_ctor(char* a_block);
};

// Sets the range to the 64 bytes starting at the argument; returns this range.
BlockRange* BlockRange::Scaleform_GFx_AS3_StackReader_ctor(char* a_block)
{
	m_begin = a_block;
	m_end = a_block + 0x40;
	return this;
}
}   // namespace ns_Scaleform_GFx_AS3_StackReader_ctor

// @f4 0x1420635c0
namespace ns_Scaleform_GFx_AS3_TR_StackReader_ctor {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};

Object* Scaleform_GFx_AS3_TR_StackReader_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_StackReader_ctor

// @f4 0x1420635e0
namespace ns_Scaleform_GFx_AS3_Stage_ctor {
struct RefCounted
{
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Object
{
    void* vtbl;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint8_t unk20[0x4a];
    uint16_t flags6a;
    uint8_t unk6c[0x1c];
    uint16_t flags88;
    uint8_t unk8a[0x86];
    uint64_t unk110;
    uint64_t unk118;
    RefCounted* ref;
    uint32_t unk128;
};

struct InitValue
{
    uint32_t value;
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_Stage_vftable;
extern uint8_t Scaleform_GFx_AS3_Stage_vftable_2;
extern void Scaleform_GFx_DisplayObjContainer_ctor(Object* self, uint64_t arg2, uint64_t arg3, uint64_t arg4, const InitValue* init);
extern uint8_t* Scaleform_GFx_InteractiveObject_GetStringManager(Object* self);
}

Object* Scaleform_GFx_AS3_Stage_ctor(Object* self, uint64_t arg2, uint64_t arg3, uint64_t arg4, const InitValue* init)
{
    InitValue temp = *init;
    Scaleform_GFx_DisplayObjContainer_ctor(self, arg2, arg3, arg4, &temp);

    self->vtbl = &Scaleform_GFx_AS3_Stage_vftable;
    (&self->unk18)[0] = &Scaleform_GFx_AS3_Stage_vftable_2;
    self->unk110 = 0;
    self->unk118 = 0;

    RefCounted* counted = reinterpret_cast<RefCounted*>(Scaleform_GFx_InteractiveObject_GetStringManager(self) + 0x40);
    self->ref = counted;
    ++counted->refCount;

    self->unk128 = 0;
    self->flags6a |= 0x2000;
    self->flags88 |= 1;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Stage_ctor

// @f4 0x142063670
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_GFx_AS3_TR_State_ctor_Scaleform_GFx_AS3_Tracer_u_int64 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            struct TypeInfo;
        }
    }
}

// Scaleform::GFx::AS3::fl::VerifyErrorTI
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_VerifyErrorTI;

// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const Scaleform_String_InitStruct_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    struct AllocInfo
    {
        AllocInfo(unsigned statId = 0) : StatId(statId) {}

        unsigned StatId;
    };

    // stand-in: only the slot reached here (Alloc at 0x50)
    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <int SID>
    class FixedBitSetDH
    {
    public:
        FixedBitSetDH(unsigned bitsNum, MemoryHeap* heap) : Size(bitsNum)
        {
            const unsigned bytes = (bitsNum + 7) >> 3;
            const AllocInfo info(SID);
            Data = (unsigned char*)heap->Alloc(bytes, &info);
            memset(Data, 0, bytes);
        }

        unsigned char* Data;
        unsigned Size;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        explicit ArrayDataDH(MemoryHeap* heap) : pHeap(heap) {}

        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        explicit ArrayDH(MemoryHeap* heap) : Data(heap) {}

        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        T& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> Data;
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (Scaleform_String_InitStruct_vftable) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = Scaleform_String_InitStruct_vftable; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr Scaleform_LongFormatter_GetResult() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            struct ThunkInfo;
            struct TypeInfo;

            class XMLSupport
            {
            public:
                bool IsEnabled() const { return Enabled; }

                char unk00[0x28];
                bool Enabled;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eNotImplementedError = 1001,
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                XMLSupport& GetXMLSupport() const { return *XMLSupport_; }
                void ThrowVerifyError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_VerifyErrorTI); }

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* XMLSupport_;
            };

            class Object;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}

                void Assign(const ASString& v);
                void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void AddRefWeakRef() const;
                void AddRefInternal() const;

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(UPInt ind) : Index(ind) {}
                UPInt Get() const { return Index; }

                UPInt Index;
            };

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_dxnslate = 0x07
                    };
                }

                class MethodInfo
                {
                public:
                    enum
                    {
                        SET_DXNS = 0x40
                    };

                    bool SetsDXNS() const { return (Flags & SET_DXNS) != 0; }

                    unsigned char Flags;
                };

                class MethodBodyInfo
                {
                public:
                    long GetMethodInfoInd() const { return MethodInfoInd; }
                    unsigned GetMaxLocalRegisterIndex() const { return LocalRegCount; }

                    char unk00[0x18];
                    long MethodInfoInd;
                    long MaxStackSize;
                    unsigned LocalRegCount;
                };

                // stand-in: only the tables reached here
                class File
                {
                public:
                    const MethodInfo& GetMethod(long ind) const { return *Methods[ind]; }
                    const MethodBodyInfo& GetMethodBody(UPInt ind) const { return *MethodBodies[ind]; }

                    char unk00[0xe0];
                    MethodInfo** Methods;
                    char unke8[0x70];
                    MethodBodyInfo** MethodBodies;
                };
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }
                const Abc::File& GetAbcFile() const { return *pFile; }

                char unk00[0x28];
                VM* pVM;
                char unk30[0x68];
                Abc::File* pFile;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                    long MBIIndex;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                MemoryHeap* GetHeap() const { return pHeap; }
                const Abc::MethodBodyInfo& GetMethodBodyInfo() const { return pContext->pFile->GetAbcFile().GetMethodBody(pContext->MBIIndex); }

                void* unk00[3];
                MemoryHeap* pHeap;
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: the operand and register stacks of one traced method
                class State
                {
                public:
                    State(Tracer& tr, UPInt cp);

                    Tracer* pTracer;
                    UPInt BCP;
                    UPInt OpcodeCP;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
                    FixedBitSetDH<341> RegistersAlive;
                };

                // src: PC_PDB_2019 0x142063670
                State::State(Tracer& tr, UPInt cp)
                    : pTracer(&tr)
                    , BCP(cp)
                    , OpcodeCP(cp)
                    , Registers(tr.GetHeap())
                    , OpStack(tr.GetHeap())
                    , ScopeStack(tr.GetHeap())
                    , RegistersAlive(tr.GetMethodBodyInfo().GetMaxLocalRegisterIndex(), tr.GetHeap())
                {
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_ctor_Scaleform_GFx_AS3_Tracer_u_int64
#pragma pop_macro("SF_INLINE")

// @f4 0x142063730
namespace ns_Scaleform_GFx_AS3_TR_State_ctor_Scaleform_GFx_AS3_TR_State {
struct Arg1;
struct Object;

struct Member18_Arg1
{
	char data[0x20];
};

struct Member38_Arg1
{
	char data[0x20];
};

struct Member58_Arg1
{
	char data[0x20];
};

struct Member78_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Arg1 k18;
	Member38_Arg1 k38;
	Member58_Arg1 k58;
	Member78_Arg1 k78;
};

struct Member18_Object
{
	char data[0x20];
};

struct Member38_Object
{
	char data[0x20];
};

struct Member58_Object
{
	char data[0x20];
};

struct Member78_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Object k18;
	Member38_Object k38;
	Member58_Object k58;
	Member78_Object k78;
};

void Scaleform_ArrayDataDH_ctor_AS3_All(void*, void*);
void Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_unsigned_char_341_ctor(void*, void*);

Object* Scaleform_GFx_AS3_TR_State_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	Scaleform_ArrayDataDH_ctor_AS3_All(&apThis->k18, &apArg1->k18);
	Scaleform_ArrayDataDH_ctor_AS3_All(&apThis->k38, &apArg1->k38);
	Scaleform_ArrayDataDH_ctor_AS3_All(&apThis->k58, &apArg1->k58);
	Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_unsigned_char_341_ctor(&apThis->k78, &apArg1->k78);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_ctor_Scaleform_GFx_AS3_TR_State

// @f4 0x1420637c0
namespace ns_Scaleform_GFx_AS3_RefCountCollector_Stats_ctor {
struct Object;

#pragma pack(push, 1)
struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned __int64 uc;
	unsigned __int64 u14;
};
#pragma pack(pop)

void Scaleform_RefCountImpl_AddRef(unsigned __int64);

Object* Scaleform_GFx_AS3_RefCountCollector_Stats_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1)
	{
	Scaleform_RefCountImpl_AddRef(auiArg1);
	}
	apThis->u0 = auiArg1;
	apThis->u14 = 0;
	apThis->uc = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountCollector_Stats_ctor

// @f4 0x142063830
namespace ns_Scaleform_GFx_AS3_MovieRoot_StickyVarNode_ctor {
extern unsigned char Scaleform_GFx_MovieImpl_StickyVarNode_vftable[];
extern unsigned char Scaleform_GFx_AS3_MovieRoot_StickyVarNode_vftable[];

uint64_t Scaleform_GFx_AS3_MovieRoot_StickyVarNode_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint8_t arg4)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_MovieImpl_StickyVarNode_vftable);
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value131;
    *reinterpret_cast<uint32_t*>(value131 + 0x18) = (*reinterpret_cast<const uint32_t*>(value131 + 0x18) + 1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x18) = arg4;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_MovieRoot_StickyVarNode_vftable);
    const uint32_t value451 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value451;
    const uint64_t value511 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = value511;
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value591;
    const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg3 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = value671;
    const uint32_t value751 = *reinterpret_cast<const uint32_t*>(arg3);
    if (!(static_cast<int32_t>((value751 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value751 >> 9)) & 1) == 0)) {
            const uint64_t value961 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
            *reinterpret_cast<uint32_t*>(value961) = (*reinterpret_cast<const uint32_t*>(value961) + 1);
        } else {
            if (!((value751 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value751 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value751 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value751 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value1231 = *reinterpret_cast<const uint64_t*>(arg3 + 0x18);
                            if (!(value1231 == 0)) {
                                const uint32_t value1381 = *reinterpret_cast<const uint32_t*>(value1231 + 0x20);
                                *reinterpret_cast<uint32_t*>(value1231 + 0x20) = ((value1381 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value1291 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
                        if (!(value1291 == 0)) {
                            const uint32_t value1381 = *reinterpret_cast<const uint32_t*>(value1291 + 0x20);
                            *reinterpret_cast<uint32_t*>(value1291 + 0x20) = ((value1381 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1551 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
                *reinterpret_cast<uint32_t*>(value1551 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1551 + 0x18) + 1);
            }
        }
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_StickyVarNode_ctor

// @f4 0x1420638e0
namespace ns_Scaleform_StringDataPtr_ctor_Scaleform_StringDataPtr {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* Scaleform_StringDataPtr_ctor_Scaleform_StringDataPtr(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace ns_Scaleform_StringDataPtr_ctor_Scaleform_StringDataPtr

// @f4 0x142063900
namespace ns_Scaleform_StringDataPtr_ctor_Scaleform_String {
uint64_t Scaleform_StringDataPtr_ctor_Scaleform_String(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = ((value1 & 0xfffffffffffffffcULL) + 12);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>((value3 & 0xfffffffffffffffcULL));
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (value4 & 0x7fffffffffffffffULL);
    return arg1;
}
}   // namespace ns_Scaleform_StringDataPtr_ctor_Scaleform_String

// @f4 0x142063930
namespace ns_Scaleform_StringDataPtr_ctor_char {
struct String
{
    const char* unknown000;
    size_t unknown008;
};

String* Scaleform_StringDataPtr_ctor_char(String* target, const char* text)
{
    target->unknown000 = text;
    if (text != NULL)
    {
        target->unknown008 = strlen(text);
    }
    else
    {
        target->unknown008 = 0;
    }
    return target;
}
}   // namespace ns_Scaleform_StringDataPtr_ctor_char

// @f4 0x142063960
namespace ns_Scaleform_StringDataPtr_ctor_char_u_int64 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* Scaleform_StringDataPtr_ctor_char_u_int64(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_Scaleform_StringDataPtr_ctor_char_u_int64

// @f4 0x142063970
namespace ns_Scaleform_StringDataPtr_ctor_void {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* Scaleform_StringDataPtr_ctor_void(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_StringDataPtr_ctor_void

// @f4 0x142063980
namespace ns_Scaleform_GFx_AS3_StringManager_ctor {
namespace Scaleform {
namespace GFx {

struct ASStringNode;

struct ASStringNodeHolder {
    ASStringNodeHolder() throw() : pNode(0) {}
    ASStringNode* pNode;
};

class ASStringManager {
public:
    void InitBuiltinArray(ASStringNodeHolder* holders, const char** names, unsigned int count);
};

extern const char* AS3BuiltinTable[];

namespace AS3 {

class StringManager {
public:
    // src: PC_PDB_2019 0x142063980
    StringManager(ASStringManager* pstrMgr) throw();

    ASStringNodeHolder Builtins[65];
    ASStringManager* pStrMgr;
    const char** pBuiltinNames;
};

StringManager::StringManager(ASStringManager* pstrMgr) throw()
{
    pStrMgr = pstrMgr;
    pBuiltinNames = AS3BuiltinTable;
    pstrMgr->InitBuiltinArray(Builtins, AS3BuiltinTable, 65);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_StringManager_ctor

// @f4 0x142064360
namespace ns_Scaleform_GFx_AS3_Traits_ctor {
// AS3::Traits vftable
extern const void* const Scaleform_GFx_AS3_Traits_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap;

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T, int SID>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        ArrayDefaultPolicy Policy;
    };

    template <class T, int SID>
    class ArrayDH
    {
    public:
        ArrayDH(MemoryHeap* heap) : Data(0), Size(0), pHeap(heap) {}

        T* Data;
        UPInt Size;
        ArrayDefaultPolicy Policy;
        MemoryHeap* pHeap;
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        C First;
        U Second;

        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };
    };

    template <class C, class HashF>
    class HashsetNodeEntry
    {
    public:
        SPInt NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        HashSetBase() : pTable(0) {}
        HashSetBase& operator=(const HashSetBase& src)
        {
            Assign(this, src);
            return *this;
        }
        void Assign(void* pmemAddr, const HashSetBase& src);

        struct TableType;
        TableType* pTable;
    };

    template <class C, class U, class HashF, int SID>
    class HashUncachedLH
    {
    public:
        typedef HashNode<C, U, HashF> NodeType;
        typedef HashSetBase<NodeType, typename NodeType::NodeHashF, typename NodeType::NodeAltHashF, AllocatorLH<C, SID>,
                            HashsetNodeEntry<NodeType, typename NodeType::NodeHashF> > ContainerType;

        HashUncachedLH& operator=(const HashUncachedLH& src)
        {
            mHash = src.mHash;
            return *this;
        }

        ContainerType mHash;
    };

    namespace GFx
    {
        struct ASStringNode;

        namespace AS3
        {
            class ASStringNodePtrHashFunc
            {
            };

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(SPInt ind) : Index(ind) {}

                SPInt Index;
            };

            enum BuiltinTraitsType
            {
                Traits_Unknown = 0
            };

            class Class;
            class VTable;

            template <class T>
            class AutoPtr
            {
            public:
                AutoPtr() : pObject(0), Owner(true) {}

                T* pObject;
                bool Owner;
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                SPtr(T* p) : pObject(p)
                {
                    if (p)
                        p->AddRef();
                }

                T* operator->() const { return pObject; }
                operator T*() const { return pObject; }

                T* pObject;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                void* GetGC() const { return GCpRCC; }
                MemoryHeap* GetMemoryHeap() const { return MHeap; }

                void* unk00[3];
                void* GCpRCC;
                void* unk20[2];
                MemoryHeap* MHeap;
            };

            // stand-ins without virtuals: the game's GC vftables have no symbol-map names,
            // so the ctors store them by hand.
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_Flags = 0x70400000,
                    Flag_Traits = 0x8000000
                };

                RefCountBaseGC(void* prcc) : RefCount(1) { pRCCRaw = (UPInt)prcc; }

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                const void* const* vfptr;
                UPInt pRCCRaw;
                void* pNext;
                void* pPrev;
                mutable unsigned RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            public:
                GASRefCountBase(void* prcc) : RefCountBaseGC<328>(prcc) {}
            };

            class Slots
            {
            public:
                struct Pair;

                Slots() : FirstOwnSlotNum(0), Parent(0) {}

                UPInt GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.Size; }
                void SetParent(const Slots& p)
                {
                    Parent = &p;
                    FirstOwnSlotNum = p.GetSlotInfoNum();
                    Set = p.Set;
                }

                UPInt FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                HashUncachedLH<Ptr<ASStringNode>, unsigned long, ASStringNodePtrHashFunc, 333> Set;
            };

            class Value;

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                enum
                {
                    kSystemFlag = 0x1,
                    kDynamicFlag = 0x2,
                    kFinalFlag = 0x40
                };

                Traits(VM& _vm, const Traits* pt, bool isDynamic, bool isFinal);

                bool IsSystem() const { return (Flags & kSystemFlag) != 0; }
                void SetFlag(__int64 mask, bool v) { Flags = (Flags & ~mask) | (-(__int64)v & mask); }

                AbsoluteIndex FirstOwnSlotInd;
                UPInt FixedValueSlotNumber;
                unsigned MemSize;
                __int64 Flags;
                BuiltinTraitsType TraitsType;
                VM* pVM;
                SPtr<Class> pConstructor;
                SPtr<const Traits> pParent;
                AutoPtr<VTable> pVTable;
                ArrayDH<Value, 2> InitScope;
            };

            // src: PC_PDB_2019 0x142064360
            Traits::Traits(VM& _vm, const Traits* pt, bool isDynamic, bool isFinal)
                : GASRefCountBase(_vm.GetGC()), FirstOwnSlotInd((vfptr = Scaleform_GFx_AS3_Traits_vftable, 0)), FixedValueSlotNumber(0), MemSize(0), Flags(0),
                  TraitsType(pt ? pt->TraitsType : Traits_Unknown), pVM(&_vm), pParent(pt), InitScope(_vm.GetMemoryHeap())
            {
                SetFlag(kSystemFlag, pt ? pt->IsSystem() : false);
                SetFlag(kDynamicFlag, isDynamic);
                SetFlag(kFinalFlag, isFinal);
                RefCount |= Flag_Traits;
                if (pParent)
                {
                    SetParent(*pParent);
                    FirstOwnSlotInd = AbsoluteIndex(GetSlotInfoNum());
                    FixedValueSlotNumber = pParent->FixedValueSlotNumber;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_ctor

// @f4 0x1420644b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_ctor_Scaleform_GFx_AS3_VM {
struct Object;
struct Object2;

struct Object
{
    int8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x10];
    void* m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x10];
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    int m68; // +0x68
    uint8_t pad6c[0x4];
    void* m70; // +0x70
    int m78; // +0x78
    uint8_t pad7c[0x4];
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
};

extern unsigned char Scaleform_GFx_AS3_Traits_vftable[];
extern unsigned char Scaleform_GFx_AS3_ClassTraits_Traits_vftable[];

Object2* Scaleform_GFx_AS3_ClassTraits_Traits_ctor_Scaleform_GFx_AS3_VM(Object2* apArg1, Object* apArg2)
{
    void* value = apArg2->m18;
    apArg1->m20 = 1;
    apArg1->m8 = value;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    (&apArg1->m38)[0] = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m0 = Scaleform_GFx_AS3_Traits_vftable;
    (&apArg1->m58)[0] = 0;
    (&apArg1->m70)[0] = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = apArg2;
    apArg1->m88 = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->ma0 = 1;
    void* value2 = apArg2->m30;
    apArg1->ma8 = 0;
    apArg1->mb0 = 0;
    apArg1->mb8 = 0;
    (&apArg1->mc0)[0] = value2;
    apArg1->m20 |= 0x8000000;
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_Traits_vftable;
    (&apArg1->mc8)[0] = 0;
    (*(__int64*)&apArg1->m70) |= 0x20;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_ctor_Scaleform_GFx_AS3_VM

// @f4 0x142064560
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_ctor_Scaleform_GFx_AS3_VM_Scaleform_GFx_AS3_ClassInfo {
struct VM_vol
{
    uint8_t pad0[0xf0];
    volatile __int64 mf0;
};

struct ClassTraits
{
    void* volatile m0;
    uint8_t pad0[0x68];
    int64_t m70;
    uint8_t pad78[0x10];
    void* m88;
    void* m90;
    uint8_t pad98[0x30];
    void* volatile mc8;

    ClassTraits* Scaleform_GFx_AS3_ClassTraits_Traits_ctor_Scaleform_GFx_AS3_VM_Scaleform_GFx_AS3_ClassInfo(__int64 a1, __int64 a2);
};

extern char Scaleform_GFx_AS3_ClassTraits_Traits_vftable[];
extern unsigned char Scaleform_GFx_AS3_VMAppDomain_Enabled[];
void Scaleform_GFx_AS3_Traits_ctor(ClassTraits*, __int64, __int64, unsigned char, unsigned char);
void Scaleform_GFx_AS3_Traits_Add2VT_Scaleform_GFx_AS3_ClassInfo_Scaleform_GFx_AS3_ThunkInfo(ClassTraits*, __int64, __int64);
void Scaleform_GFx_AS3_Traits_AddSlot(ClassTraits*, __int64);
void Scaleform_GFx_AS3_ClassTraits_Traits_RegisterSlots(ClassTraits*);
__int64 Scaleform_GFx_AS3_Traits_RetrieveParentClassTraits(__int64, __int64, __int64);
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(void*, __int64);

static inline __int64 GetParent(__int64 a1)
{
    __int64 v1008 = ((VM_vol*)a1)->mf0;
    __int64 v1009 = *(__int64*)((char*)(a1) + 264);
    __int64 v1010 = v1008 - 1;
    __int64 v1012 = (unsigned int)((unsigned int)v1010 & 63u);
    __int64 v1013 = (__int64)((unsigned __int64)v1010 >> 6);
    __int64 v1014 = v1012 * 136;
    __int64 v1015 = *(__int64*)((char*)v1009 + v1013 * 8);
    __int64 v1016 = *(__int64*)((char*)v1015 + v1014 + 40);
    return *(__int64*)((char*)v1016 + 48);
}

ClassTraits* ClassTraits::Scaleform_GFx_AS3_ClassTraits_Traits_ctor_Scaleform_GFx_AS3_VM_Scaleform_GFx_AS3_ClassInfo(__int64 a1, __int64 a2)
{
    __int64 v1005;
    __int64 v1006;
    ClassTraits* v1007;
    __int64 v1017;
    __int64 v1024;
    __int64 v1051;
    __int64 v1052;
    __int64 v1053;
    __int64 v1054;
    __int64 v1068;
    void* v1069;
    __int64 v1097;
    unsigned char v1098;
    unsigned int v1099;
    __int64 v1100;
    __int64 v1101;
    __int64 v1102;
    __int64 v1103;
    unsigned int v1118;
    __int64 v1119;
    unsigned char v1120;
    unsigned int v1121;
    __int64 v1122;
    __int64 v1125;
    __int64 v1126;
    __int64 v1127;
    unsigned int v1141;
    __int64 t18;
    __int64 t19;
    __int64 t24;
    v1005 = a2;
    v1006 = a1;
    v1007 = this;
    v1017 = (*(__int64*)((char*)(a1) + 240) != 0 && *(unsigned char*)Scaleform_GFx_AS3_VMAppDomain_Enabled != 0)
        ? GetParent(a1)
        : *(__int64*)((char*)(a1) + 416);
    v1024 = Scaleform_GFx_AS3_Traits_RetrieveParentClassTraits(v1006, v1005, v1017);
    Scaleform_GFx_AS3_Traits_ctor(v1007, v1006, v1024, 1, 0);
    v1007->m0 = (void*)&Scaleform_GFx_AS3_ClassTraits_Traits_vftable;
    v1007->mc8 = 0;
    v1051 = *(__int64*)((char*)(v1006) + 464);
    v1052 = *(__int64*)((char*)(v1051) + 200);
    if (*(__int64*)((char*)(v1052) + 136) == 0) {
        v1053 = *(__int64*)((char*)(v1052));
        v1054 = v1052;
        ((void (*)(__int64))(*(__int64*)((char*)(v1053) + 80)))(v1054);
    }
    v1068 = *(__int64*)((char*)(v1052) + 136);
    v1069 = &v1007->m88;
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(v1069, v1068);
    v1007->m70 |= 32;
    if (v1007->m90 == 0) {
        Scaleform_GFx_AS3_ClassTraits_Traits_RegisterSlots(v1007);
    }
    v1097 = *(__int64*)((char*)(v1005));
    v1098 = 0;
    v1099 = *(unsigned short*)((char*)(v1097) + 8);
    if ((int)(v1099) > 0) {
        do {
            v1100 = (unsigned int)(v1098);
            t18 = v1100 << 1;
            v1101 = v1100 + t18;
            v1102 = *(__int64*)((char*)(v1005) + 24);
            t19 = v1101 << 3;
            v1103 = v1102 + t19;
            Scaleform_GFx_AS3_Traits_AddSlot(v1007, v1103);
            v1098 = (unsigned char)(v1098 + 1);
            v1118 = (unsigned int)(v1098);
        } while ((int)(v1118) < (int)(v1099));
    }
    v1119 = *(__int64*)((char*)(v1005));
    v1120 = 0;
    v1121 = *(unsigned short*)((char*)(v1119) + 6);
    if ((int)(v1121) > 0) {
        do {
            v1122 = (unsigned int)(v1120);
            t24 = v1122 << 1;
            v1125 = v1122 + t24;
            v1126 = v1125 << 4;
            v1127 = v1126 + *(__int64*)((char*)(v1005) + 16);
            Scaleform_GFx_AS3_Traits_Add2VT_Scaleform_GFx_AS3_ClassInfo_Scaleform_GFx_AS3_ThunkInfo(v1007, v1005, v1127);
            v1120 = (unsigned char)(v1120 + 1);
            v1141 = (unsigned int)(v1120);
        } while ((int)(v1141) < (int)(v1121));
    }
    return v1007;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_ctor_Scaleform_GFx_AS3_VM_Scaleform_GFx_AS3_ClassInfo

// @f4 0x1420646d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_ctor_Scaleform_GFx_AS3_VM_Scaleform_GFx_AS3_ClassTraits_Traits {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    __int64 m70; // +0x70
    uint8_t pad78[0x10];
    unsigned char m88; // +0x88
    uint8_t pad89[0x7];
    void* m90; // +0x90
    uint8_t pad98[0x30];
    void* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x1d0];
    Object3* m1d0; // +0x1d0
};

struct Object3
{
    uint8_t pad0[0xc8];
    Object4* mc8; // +0xc8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10();
    uint8_t pad8[0x80];
    void* m88; // +0x88
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_Traits_vftable[];
void* Scaleform_GFx_AS3_Traits_ctor(void*, void*, void*, unsigned char, unsigned char);
void* Scaleform_GFx_AS3_ClassTraits_Traits_RegisterSlots(void*);
void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(void*, void*);

void* Scaleform_GFx_AS3_ClassTraits_Traits_ctor_Scaleform_GFx_AS3_VM_Scaleform_GFx_AS3_ClassTraits_Traits(Object* apArg1, Object2* apArg2, void* apArg3)
{
    Scaleform_GFx_AS3_Traits_ctor(apArg1, apArg2, apArg3, 1, 0);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_Traits_vftable;
    (&apArg1->mc8)[0] = 0;
    Object4* value4 = apArg2->m1d0->mc8;
    if (apArg2->m1d0->mc8->m88 == 0)
    {
        void* value2 = apArg2->m1d0->mc8;
        apArg2->m1d0->mc8->vf10();
        value4 = (Object4*)value2;
    }
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(&apArg1->m88, value4->m88);
    apArg1->m70 |= 0x20;
    if (apArg1->m90 == 0)
    {
        Scaleform_GFx_AS3_ClassTraits_Traits_RegisterSlots(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_ctor_Scaleform_GFx_AS3_VM_Scaleform_GFx_AS3_ClassTraits_Traits

// @f4 0x142064760
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_ctor {
// src: PC_PDB_2019 0x142064760

namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
};

namespace GFx {
namespace AS3 {

class VM {};
namespace Instances { namespace fl { class Namespace; } }

extern void* Scaleform_GFx_AS3_InstanceTraits_Traits_vftable[];

class Traits {
public:
    Traits(VM& vm, Traits const* pt, bool isDynamic, bool isFinal);
    void** Vfptr;
    unsigned char reserved[192];
};

namespace InstanceTraits {

class Traits : public Scaleform::GFx::AS3::Traits {
public:
    Traits(Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> ns,
           VM& vm,
           Traits const* pt,
           bool isDynamic,
           bool isFinal);
    Scaleform::GFx::AS3::Instances::fl::Namespace* Ns;
};

// src: PC_PDB_2019 0x142064760
Traits::Traits(Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> ns,
               VM& vm,
               Traits const* pt,
               bool isDynamic,
               bool isFinal)
    : Scaleform::GFx::AS3::Traits(vm, pt, isDynamic, isFinal), Ns(nullptr)
{
    Vfptr = Scaleform_GFx_AS3_InstanceTraits_Traits_vftable;
    Ns = ns.pV;
}

} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_ctor

// @f4 0x1420647b0
namespace ns_Scaleform_GFx_AS3_Classes_UDBase_ctor {
// Vtable of the derived object.  src: reasoned name
extern "C" char Scaleform_GFx_AS3_Classes_UDBase_vftable[];

// Builds the object from the source description.  src: reasoned name
void Scaleform_GFx_AS3_Class_ctor(void* self, void* source);

// Initialises the derived part from the source description.  src: reasoned name
void Scaleform_GFx_AS3_Traits_ConstructTail(void* source, void* self);

// Object built here.  src: reasoned name
struct Derived {
    void** vtable;      // +0
};

// Constructs the derived object.  src: reasoned name
Derived* Scaleform_GFx_AS3_Classes_UDBase_ctor(Derived* self, void* source)
{
    Scaleform_GFx_AS3_Class_ctor(self, source);
    self->vtable = (void**)Scaleform_GFx_AS3_Classes_UDBase_vftable;
    Scaleform_GFx_AS3_Traits_ConstructTail(source, self);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_UDBase_ctor

// @f4 0x142064800
namespace ns_Scaleform_GFx_AS3_UserDefinedFunction_ctor {
// src: PC_PDB_2019 0x142064800  Scaleform::GFx::AS3::UserDefinedFunction::UserDefinedFunction
extern uint8_t Scaleform_GFx_AS3_UserDefinedFunction_vftable[];
void Scaleform_GFx_AS3_Instances_FunctionBase_ctor(void* self, void* traits);  // FunctionBase::FunctionBase
void Scaleform_RefCountImpl_AddRef(void*);  // Scaleform::RefCountVImpl::AddRef
void Scaleform_RefCountImpl_Release(void*);  // Scaleform::RefCountVImpl::Release

namespace Scaleform { namespace GFx {

class FunctionHandler {};

namespace AS3 { namespace InstanceTraits {
class Traits {};
}}

namespace AS3 {

class UserDefinedFunction
{
public:
    UserDefinedFunction(InstanceTraits::Traits& t, FunctionHandler* pcontext, void* puserData);

    void* vptr;                            // 0x00
    uint8_t pad[0x40];                     // 0x08 .. 0x47
    FunctionHandler* volatile pContext;    // 0x48
    void* pUserData;                       // 0x50
};

UserDefinedFunction::UserDefinedFunction(InstanceTraits::Traits& t, FunctionHandler* pcontext, void* puserData)
{
    Scaleform_GFx_AS3_Instances_FunctionBase_ctor(this, &t);
    vptr = (void*)Scaleform_GFx_AS3_UserDefinedFunction_vftable;
    pContext = 0;
    if (pcontext)
        Scaleform_RefCountImpl_AddRef(pcontext);
    FunctionHandler* old = pContext;
    if (old)
        Scaleform_RefCountImpl_Release(old);
    void** pu = &this->pUserData;
    pContext = pcontext;
    *pu = puserData;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UserDefinedFunction_ctor

// @f4 0x1420655d0
namespace ns_Scaleform_GFx_AS3_VMAbcFile_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
    uint8_t pad24[0x74];
    void* m98; // +0x98
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    unsigned char md0; // +0xd0
};

struct Object2
{
    Object4* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x160];
    void* m160; // +0x160
};

extern unsigned char Scaleform_GFx_AS3_VMAbcFile_vftable[];
void Scaleform_GFx_AS3_VMFile_ctor(void*, void*, void*, void*);
void Scaleform_GFx_AS3_VM_AddVMAbcFileWeak(void*, void*);
void Scaleform_ArrayData_Resize_AS3_All_3(Object3*, void*);
void Scaleform_RefCountImpl_AddRef(void*);

void* Scaleform_GFx_AS3_VMAbcFile_ctor(Object* apArg1, void* apArg2, Object2* apArg3, void* apArg4)
{
    Scaleform_GFx_AS3_VMFile_ctor(apArg1, apArg2, apArg4, apArg4);
    apArg1->m0 = Scaleform_GFx_AS3_VMAbcFile_vftable;
    if (apArg3->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg3->m0);
    }
    apArg1->m98 = apArg3->m0;
    apArg1->ma0 = 0;
    apArg1->ma8 = 0;
    apArg1->mb0 = 0;
    apArg1->mb8 = 0;
    apArg1->mc0 = 0;
    apArg1->mc8 = 0;
    Object3* sub = (Object3*)&apArg1->md0;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0;
    apArg1->m20 |= 0x2000000;
    Scaleform_ArrayData_Resize_AS3_All_3(sub, apArg3->m0->m160);
    Scaleform_GFx_AS3_VM_AddVMAbcFileWeak(apArg2, apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VMAbcFile_ctor

// @f4 0x142065690
namespace ns_Scaleform_GFx_AS3_VMAppDomain_ctor {
struct SceneNode;

struct SceneContext {
    uint64_t contextState[3];
    void* allocator;
    uint64_t graphState[2];
    void* nodeType;
};

struct SceneChildren {
    SceneNode** entries;
    size_t count;
    size_t capacity;

    void Reset()
    {
        entries = 0;
        count = 0;
        capacity = 0;
    }
};

struct SceneNode {
    const void* dispatch;
    void* allocator;
    uint64_t objectState[2];
    uint32_t references;
    SceneNode* parent;
    void* userData;
    void* nodeType;
    SceneChildren children;
};

extern const void* const Scaleform_GFx_AS3_VMAppDomain_vftable[];
void Scaleform_GFx_AS3_VMAppDomain_AddChild(SceneNode* parent, SceneNode* child);

SceneNode* Scaleform_GFx_AS3_VMAppDomain_ctor(SceneNode* node, const SceneContext* context, SceneNode* parent)
{
    node->allocator = context->allocator;
    node->references = 1;
    node->dispatch = Scaleform_GFx_AS3_VMAppDomain_vftable;
    node->parent = 0;
    void* type = context->nodeType;
    node->userData = 0;
    node->nodeType = type;
    node->children.Reset();
    if (parent)
        Scaleform_GFx_AS3_VMAppDomain_AddChild(parent, node);
    return node;
}
}   // namespace ns_Scaleform_GFx_AS3_VMAppDomain_ctor

// @f4 0x1420656f0
namespace ns_Scaleform_GFx_AS3_VMFile_ctor {
extern const unsigned char Scaleform_GFx_AS3_VMFile_vftable[];   // VMFile vtable
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_11(void* arrayData, void* allocationTag, size_t newSize);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* stringNode);

namespace Scaleform
{
namespace GFx
{
    // Ref-counted string node; the count is shared with the string manager.
    // src: PDB 1.10.155
    class ASStringNode
    {
    public:
        const char* data;       // 0x00
        void* manager;          // 0x08
        ASStringNode* next;     // 0x10
        uint32_t refCount;      // 0x18
        uint32_t hashFlags;     // 0x1C
        uint32_t size;          // 0x20

        void AddRef() { ++refCount; }
    };

    // src: PDB 1.10.155
    class ASStringManager
    {
    public:
        char pad0[0x40];
        ASStringNode EmptyStringNode;   // 0x40
    };

namespace AS3
{
    class ASRefCountCollector;
    class VMAppDomain;

    // Counted base of every AS3 heap object; the high count bits carry GC
    // state, so an increment keeps them. src: PDB 1.10.155
    class GASRefCountBase
    {
    public:
        const unsigned char* vftable;   // 0x00
        ASRefCountCollector* rcc;       // 0x08
        const GASRefCountBase* next;    // 0x10
        const GASRefCountBase* prev;    // 0x18
        uint32_t refCount;              // 0x20
        uint32_t pad24;                 // 0x24

        void AddRef() { refCount = (refCount + 1) & 0x8FBFFFFF; }

    protected:
        GASRefCountBase(ASRefCountCollector* collector)
            : rcc(collector), refCount(1) { vftable = Scaleform_GFx_AS3_VMFile_vftable; }
    };

    // Owns one reference to a counted object. src: PDB 1.10.155
    template <class T>
    class SPtr
    {
    public:
        T* pObject;

        SPtr() : pObject(nullptr) {}
        SPtr(T* p) : pObject(p) { if (pObject != nullptr) pObject->AddRef(); }
        SPtr(const SPtr& other) : pObject(other.pObject)
        {
            if (pObject != nullptr)
                pObject->AddRef();
        }
        ~SPtr()
        {
            if (pObject != nullptr && (reinterpret_cast<size_t>(pObject) & 1) == 0 &&
                --pObject->refCount == 0)
                Scaleform_GFx_ASStringNode_ReleaseNode(pObject);
        }
    };

    // src: PDB 1.10.155
    class VMAppDomain : public GASRefCountBase
    {
    public:
        VMAppDomain* ParentDomain;      // 0x28
    };

    // src: PDB 1.10.155
    struct GCGuard
    {
        ASRefCountCollector* GC;        // 0x00
    };

    // src: PDB 1.10.155
    class StringManager
    {
    public:
        char pad0[0x208];
        GFx::ASStringManager* pStringManager;   // 0x208
    };

    // src: PDB 1.10.155
    class VM
    {
    public:
        char pad0[0x10];
        StringManager& StringManagerRef;    // 0x10
        GCGuard GC;                         // 0x18
    };

    // src: PDB 1.10.155
    struct ArrayDefaultPolicy
    {
        size_t Capacity;

        ArrayDefaultPolicy() : Capacity(0) {}
    };

    // src: PDB 1.10.155
    template <class T>
    struct ArrayData
    {
        T* Data;                        // 0x00
        size_t Size;                    // 0x08
        ArrayDefaultPolicy Policy;      // 0x10

        ArrayData() : Data(nullptr), Size(0) {}
    };

    // src: PDB 1.10.155
    template <class T>
    struct ArrayLH
    {
        ArrayData<T> Data;

        void Add(const T& value)
        {
            Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_11(&Data, this, Data.Size + 1);
            T* pSlot = &Data.Data[Data.Size - 1];
            if (pSlot != nullptr)
                new (pSlot) T(value);
        }
    };

    // src: PDB 1.10.155
    class AbcMultinameHash
    {
    public:
        void* pTable;       // 0x00

        AbcMultinameHash() : pTable(nullptr) {}
    };

    // src: PDB 1.10.155
    struct HashSetUncachedLH
    {
        void* pTable;       // 0x00

        HashSetUncachedLH() : pTable(nullptr) {}
    };

    // src: PDB 1.10.155
    class VMFile : public GASRefCountBase
    {
    public:
        VM* VMRef;                                  // 0x28
        SPtr<VMAppDomain> AppDomain;                // 0x30
        AbcMultinameHash IntNamespaces;             // 0x38
        ArrayLH<SPtr<ASStringNode> > IntNamespaceSets;  // 0x40
        ArrayLH<SPtr<ASStringNode> > IntStrings;        // 0x58
        AbcMultinameHash ActivationTraitsCache;     // 0x70
        ArrayLH<SPtr<ASStringNode> > LoadedClasses; // 0x78
        HashSetUncachedLH ASStringNodeSet;          // 0x90

        VMFile(VM& vm, VMAppDomain& appDomain);
    };

    VMFile::VMFile(VM& vm, VMAppDomain& appDomain)
        : GASRefCountBase(vm.GC.GC), VMRef(&vm), AppDomain(&appDomain)
    {
        SPtr<ASStringNode> emptyString(
            &vm.StringManagerRef.pStringManager->EmptyStringNode);
        IntStrings.Add(emptyString);
    }
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VMFile_ctor

// @f4 0x142065830
namespace ns_Scaleform_GFx_AS3_VTable_ctor {
// src: PC_PDB_2019 0x142065830 (function name, parameter names)
// src: PDB 1.10.155 (class templates, structs, members and layout of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, the array policy: the capacity member, the copy constructor that starts empty)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

    private:
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class template, ConstructArray)
    template <class T>
    class ConstructorMov
    {
    public:
        static void ConstructArray(void* p, unsigned __int64 count, const T* src);
    };

    // src: PDB 1.10.155 (struct template, base)
    template <class T, int Id>
    struct AllocatorLH : ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy, ResizeNoConstruct)
    template <class T, class AllocType, class PolicyType>
    struct ArrayDataBase
    {
        ArrayDataBase(const PolicyType& p) : Data(0), Size(0), Policy(p) {}

        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    // src: PDB 1.10.155 (struct template, base, the copy constructor, Append)
    template <class T, class AllocType, class PolicyType>
    struct ArrayData : ArrayDataBase<T, AllocType, PolicyType>
    {
        typedef ArrayDataBase<T, AllocType, PolicyType> BaseType;
        typedef ArrayData<T, AllocType, PolicyType> SelfType;

        ArrayData(const SelfType& a) : BaseType(a.Policy) { Append(a.Data, a.Size); }

        void Append(const T other[], unsigned __int64 count)
        {
            if (count)
            {
                unsigned __int64 oldSize = this->Size;

                BaseType::ResizeNoConstruct(this, this->Size + count);
                AllocType::ConstructArray(this->Data + oldSize, count, other);
            }
        }
    };

    // src: PDB 1.10.155 (class template, member Data, the copy constructor)
    template <class ArrayDataType>
    class ArrayBase
    {
    public:
        typedef ArrayBase<ArrayDataType> SelfType;

        ArrayBase(const SelfType& a) : Data(a.Data) {}

        ArrayDataType Data;
    };

    // src: PDB 1.10.155 (class template, base, the copy constructor)
    template <class T, int Id, class PolicyType>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, PolicyType> >
    {
    public:
        typedef ArrayBase<ArrayData<T, AllocatorLH<T, Id>, PolicyType> > BaseType;
        typedef ArrayLH<T, Id, PolicyType> SelfType;

        ArrayLH(const SelfType& a) : BaseType(a) {}
    };

    namespace GFx
    {
        namespace AS3
        {
            class Traits;

            // src: PDB 1.10.155 (class, 32 bytes; the members are one gap)
            class Value
            {
            public:
                unsigned char unknown000[0x20];
            };

            // src: PDB 1.10.155 (class, members pTraits and VTMethods, the constructor from traits and a parent table)
            class VTable
            {
            public:
                VTable(Traits& tr, const VTable& parent);

            private:
                Traits* pTraits;
                ArrayLH<Value, 331, ArrayDefaultPolicy> VTMethods;
            };

            // src: PC_PDB_2019 0x142065830 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            VTable::VTable(Traits& tr, const VTable& parent)
                : pTraits(&tr)
                , VTMethods(parent.VTMethods)
            {
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VTable_ctor

// @f4 0x142065b30
namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_AS3_Value_Scaleform_GFx_AS3_StrongRefType {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// Refcounted payloads reached through a Value.
struct Extra {                 // weak-ref Extra, refcount at +0x00
    unsigned int RefCount;
};
struct ASString {              // string, refcount at +0x18
    char pad[0x18];
    unsigned int RefCount;
};
struct GASObject {             // object/namespace, refcount at +0x20
    char pad[0x20];
    unsigned int RefCount;
};

enum StrongRefType { StrongRef };

class Value {
public:
    struct VU {
        uint64_t v[2];
    };

    // Flags occupies 8 bytes at +0x00; copied as a qword, read as 32-bit kind.
    uint64_t Flags;            // +0x00
    Extra* Bonus;              // +0x08
    VU value;                  // +0x10

    bool IsWeakRef(unsigned int flags) const {
        return (flags >> 9) & 1;
    }

    // src: PC_PDB_2019 0x142065b30
    Value(const Value& other, StrongRefType);

    bool MakeStrongRef();
};

static inline void addRefObject(void* p) {
    GASObject* o = (GASObject*)p;
    unsigned int r = o->RefCount + 1;
    o->RefCount = r & 0x8fbfffff;
}

Value::Value(const Value& other, StrongRefType)
{
    Bonus = 0;                                      // Extra zero-init
    _mm_prefetch((const char*)&other, _MM_HINT_T1);  // prefetch source
    Flags = other.Flags;
    Bonus = other.Bonus;
    value = other.value;

    unsigned int flags = (unsigned int)other.Flags;
    int kind = flags & 0x1f;

    if (kind > 9) {
        if (IsWeakRef(flags)) {
            ++other.Bonus->RefCount;
        } else {
            switch (kind) {
            case 10:
                ++((ASString*)other.value.v[0])->RefCount;
                break;
            case 11: case 12: case 13: case 14: case 15:
                if (other.value.v[0])
                    addRefObject((void*)other.value.v[0]);
                break;
            case 16: case 17:
                if (other.value.v[1])
                    addRefObject((void*)other.value.v[1]);
                break;
            }
        }
    }

    if (IsWeakRef((unsigned int)Flags))
        MakeStrongRef();
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_AS3_Value_Scaleform_GFx_AS3_StrongRefType

// @f4 0x142065bd0
namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_ASString {
// src: PC_PDB_2019 0x142065bd0

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ASStringData
{
    uint64_t field0;                  // 0x00
    uint64_t data;                    // 0x08
    uint8_t pad10[0x8];               // 0x10
    volatile uint32_t refCount;       // 0x18
};

struct ASString5bd
{
    ASStringData* pData;
};

struct Value5bd
{
    volatile uint32_t Flags;   // 0x00
    uint8_t pad04[4];
    volatile uint64_t Bonus;   // 0x08
    volatile uint64_t value0;  // 0x10
    volatile uint64_t value1;  // 0x18

    Value5bd(const ASString5bd& v);
};

struct Uninitialized5bd
{
    uint64_t a;
    volatile uint64_t x;
    Uninitialized5bd() {}
};

Value5bd::Value5bd(const ASString5bd& v)
{
    Uninitialized5bd u;
    Flags = 10;
    Bonus = 0;
    uint64_t p = (uint64_t)v.pData;
    value0 = p;
    ASStringData* d = v.pData;
    uint64_t end = d->data + 0x68;
    if ((uint64_t)d == end)
    {
        uint64_t saved = u.x;
        Flags &= 0xffffffec;
        Flags |= 0xc;
        value0 = 0;
        value1 = saved;
    }
    else
    {
        ASStringData* o = (ASStringData*)value0;
        ++o->refCount;
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_ASString

// @f4 0x142065cd0
namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_ASStringNode {
struct Value
{
    uint32_t Flags;                 // 0x00
    uint8_t pad[4];
    uint64_t volatile f8;           // 0x08
    uint64_t volatile p10;          // 0x10
    uint64_t volatile p18;          // 0x18
};
struct ASStringNode
{
    uint8_t pad[8];
    void* pManager;                 // 0x08
    uint8_t pad2[8];
    uint32_t RefCount;              // 0x18
};
union VU { uint64_t volatile q[2]; uint32_t d[4]; };

// src: PC_PDB_2019 0x142065cd0
Value* Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_ASStringNode(Value* self, ASStringNode* v)
{
    VU vu;
    self->Flags = 0xa;
    self->f8 = 0;
    self->p10 = (uint64_t)v;
    if (v)
    {
        if ((uint64_t)v == (uint64_t)v->pManager + 0x68)
        {
            uint64_t x = vu.q[1];
            self->p10 = 0;
            self->p18 = x;
        }
        else
        {
            ++v->RefCount;
            return self;
        }
    }
    self->Flags &= 0xffffffec;
    self->Flags |= 0xc;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_ASStringNode

// @f4 0x142065d20
namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_AS3_Class {
uint64_t Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_AS3_Class(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1) = 13;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    if (arg2 == 0) {
        return arg1;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg2 + 0x20) = ((value4 + 1) & 0x8fbfffffu);
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_AS3_Class

// @f4 0x142065d50
namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_AS3_Object {
uint64_t Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_AS3_Object(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1) = 12;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    if (arg2 == 0) {
        return arg1;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg2 + 0x20) = ((value4 + 1) & 0x8fbfffffu);
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_AS3_Object

// @f4 0x142065d80
namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_AS3_Object_Scaleform_GFx_AS3_ThunkInfo {
uint64_t Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_AS3_Object_Scaleform_GFx_AS3_ThunkInfo(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint32_t*>(arg1) = 16;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg3;
    if (arg2 == 0) {
        return arg1;
    }
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg2 + 0x20) = ((value5 + 1) & 0x8fbfffffu);
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_AS3_Object_Scaleform_GFx_AS3_ThunkInfo

// @f4 0x142065db0
namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_AS3_Object_long_bool {
struct Target_142065db0
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    uint32_t unk20;
};

struct Source_142065db0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

Target_142065db0* Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_AS3_Object_long_bool(Target_142065db0* target, Source_142065db0* source, uint32_t value, uint8_t enable)
{
    target->flags = 0x11;
    target->unk08 = 0;
    target->unk18 = source;
    target->unk10 = value;

    if (source != 0)
    {
        uint32_t flags = source->flags;
        flags = (flags + 1) & 0x8fbfffff;
        source->flags = flags;
    }

    target->flags &= 0xfffff7ff;
    target->flags |= (uint32_t)(-(int)enable) & 0x800;

    return target;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_AS3_Object_long_bool

// @f4 0x142065df0
namespace ns_Scaleform_GFx_AS3_Value_ctor_void {
struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};


Object* Scaleform_GFx_AS3_Value_ctor_void(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_void

// @f4 0x142065e00
namespace ns_Scaleform_GFx_AS3_Value_ctor_bool {
struct Result
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    uint64_t unknown008;
    uint8_t unknown010;
};

struct DelayedWrite
{
    Result* target;
    uint8_t value;

    DelayedWrite(Result* target, uint8_t value) : target(target), value(value) {}
    ~DelayedWrite() { target->unknown010 = value; }
};

Result* Scaleform_GFx_AS3_Value_ctor_bool(Result* object, uint8_t value)
{
    object->unknown000 = 1;
    object->unknown008 = 0;
    DelayedWrite delayed(object, value);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_bool

// @f4 0x142065e20
namespace ns_Scaleform_GFx_Value_ctor_wchar_t {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

Object* Scaleform_GFx_Value_ctor_wchar_t(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u0 = 0;
	apThis->u8 = 7;
	apThis->u10 = auiArg1;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_Value_ctor_wchar_t

// @f4 0x142065e40
namespace ns_Scaleform_GFx_AS3_ValueRegisterFile_ctor {
uint64_t Scaleform_GFx_AS3_ValueRegisterFile_AllocPage(uint64_t, uint32_t);

uint64_t Scaleform_GFx_AS3_ValueRegisterFile_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint16_t*>(arg1) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = Scaleform_GFx_AS3_ValueRegisterFile_AllocPage(arg1, 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = callResult1;
    *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = static_cast<uint64_t>(0);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(value9 + 0x18) = static_cast<uint64_t>(0);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (value11 + 0x20);
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ValueRegisterFile_ctor

// @f4 0x142065ea0
namespace ns_Scaleform_GFx_AS3_ValueStack_ctor {
extern "C" void* Scaleform_GFx_AS3_ValueStack_NewPage(void* self, uint32_t size);
extern "C" void Scaleform_GFx_AS3_ValueStack_Reserve(void* self, uint32_t flag);

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" Cls* Scaleform_GFx_AS3_ValueStack_ctor(Cls* self)
{
    self->unk00 = reinterpret_cast<void*>(static_cast<uintptr_t>(0xffffffffffffffe0ULL));
    self->unk08 = nullptr;
    self->unk10 = nullptr;
    self->unk18 = nullptr;
    void* rax = Scaleform_GFx_AS3_ValueStack_NewPage(self, 0x40);
    self->unk10 = rax;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x18) = nullptr;
    void* rax2 = self->unk10;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax2) + 0x20) = nullptr;
    void* rax3 = self->unk10;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax3) + 0x10) = nullptr;
    void* rax4 = self->unk10;
    rax4 = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rax4) + 0x28);
    self->unk08 = rax4;
    rax4 = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rax4) - 0x20);
    self->unk00 = rax4;
    Scaleform_GFx_AS3_ValueStack_Reserve(self, 1);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ValueStack_ctor

// @f4 0x142065f20
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Void_ctor {
extern "C" void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void* self, void* param_rdx, void* param_r8);
extern "C" void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(void* self, void* param_rdx);

extern "C" void* Scaleform_GFx_AS3_InstanceTraits_Void_CInfo;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_Prototype_vftable;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_Void_vftable;

struct Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

struct Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

struct Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Arg {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
};

extern "C" void* Scaleform_GFx_AS3_InstanceTraits_Void_ctor(Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Obj* self, Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Arg* arg)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(self, arg, &Scaleform_GFx_AS3_InstanceTraits_Void_CInfo);
    self->unk00 = (uint64_t)&Scaleform_GFx_AS3_InstanceTraits_Prototype_vftable;
    Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Sub* sub = *(Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Sub**)((uint8_t*)arg->unk1d8 + 0xc8);
    if (sub->unk88 == 0) {
        void** vtable = *(void***)sub;
        typedef void (*FUN_VTBL)(void*);
        ((FUN_VTBL)vtable[0x50 / 8])(sub);
    }
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr((uint8_t*)self + 0x88, (void*)sub->unk88);
    self->unk00 = (uint64_t)&Scaleform_GFx_AS3_InstanceTraits_Void_vftable;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Void_ctor

// @f4 0x142065fb0
namespace ns_Scaleform_GFx_MovieImpl_WideStringStorage_ctor {
// src: PC_PDB_2019 0x142065fb0
extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_GFx_MovieImpl_WideStringStorage_vftable[];
void Scaleform_UTF8Util_DecodeString(uint64_t dst, const char* src, uint64_t n);

struct ASStringNode
{
    const char* pData;            // 0x00
    uint8_t pad[0x10];            // 0x08..0x17
    volatile uint32_t RefCount;   // 0x18
    uint32_t HashFlags;           // 0x1c
    uint32_t Size;                // 0x20
};

struct WideStringStorage
{
    uint64_t vptr;        // 0
    volatile uint32_t refCount;  // 8
    uint32_t pad0c;       // 0xc
    ASStringNode* pNode;  // 0x10
    uint8_t data[8];      // 0x18
    WideStringStorage(ASStringNode* pnode);
};

WideStringStorage::WideStringStorage(ASStringNode* pnode)
{
    this->pNode = pnode;
    this->vptr = (uint64_t)Scaleform_RefCountImplCore_vftable;
    this->refCount = 1;
    this->vptr = (uint64_t)Scaleform_GFx_MovieImpl_WideStringStorage_vftable;
    ++pnode->RefCount;
    ASStringNode* n = this->pNode;
    Scaleform_UTF8Util_DecodeString((uint64_t)&this->data, (const char*)n->pData, n->Size);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_WideStringStorage_ctor

// @f4 0x142066030
namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_ctor {
typedef uint64_t code_t(...);

extern char Scaleform_GFx_AS3_XMLSupportImpl_vftable[];
void Scaleform_GFx_AS3_MultinameHash_Add(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t * Scaleform_GFx_AS3_ClassTraits_fl_XML_MakeClassTraits(uint64_t *a1);
uint64_t * Scaleform_GFx_AS3_ClassTraits_fl_XMLList_MakeClassTraits(uint64_t *a1, int64_t a2);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

struct ASStringNode
{
    uint8_t pad0[0x18];
    int refCount;
};

__forceinline void Help_1(uint64_t *& a1, uint64_t& u6)
{
    a1[1] = u6;
}

uint64_t * Scaleform_GFx_AS3_XMLSupportImpl_ctor(uint64_t *a1, int64_t a2)
{
  int64_t l3;
  int64_t l4;
  int64_t * __restrict pl5;
  uint64_t u6;
  int64_t h8;
  int64_t h10;
  uint64_t a3;
  int64_t l2;

  u6 = *(uint64_t *)(a2 + 0x18);
  Help_1(a1, u6);
  *(uint32_t *)(a1 + 4) = 1;
  *(uint8_t *)(a1 + 5) = 1;
  a1[6] = a2;
  *a1 = (uint64_t)(Scaleform_GFx_AS3_XMLSupportImpl_vftable);
  pl5 = (int64_t *)Scaleform_GFx_AS3_ClassTraits_fl_XML_MakeClassTraits(&a3);
  l3 = *pl5;
  l2 = *(int64_t *)(0x198 + a2);
  pl5 = *(int64_t **)(l3 + 200);
  l4 = *(pl5 + 0x19);
  u6 = (**(code_t **)(*pl5 + 0x20))(pl5, &h10);
  h8 = l3;
  Scaleform_GFx_AS3_MultinameHash_Add(0x30 + l2, u6, l4, (uint64_t)(&h8));
  {
    ASStringNode* node = (ASStringNode*)h10;
    if (--node->refCount == 0) Scaleform_GFx_ASStringNode_ReleaseNode(node);
  }
  a1[7] = l3;
  pl5 = (int64_t *)Scaleform_GFx_AS3_ClassTraits_fl_XMLList_MakeClassTraits(&a3, a2);
  l3 = *pl5;
  l2 = *(int64_t *)(a2 + 0x198);
  pl5 = *(int64_t **)(l3 + 200);
  l4 = pl5[0x19];
  u6 = (**(code_t **)(*pl5 + 0x20))(pl5, &h10);
  h8 = l3;
  Scaleform_GFx_AS3_MultinameHash_Add(l2 + 0x30, u6, l4, (uint64_t)(&h8));
  {
    ASStringNode* node = (ASStringNode*)h10;
    if (--node->refCount == 0) Scaleform_GFx_ASStringNode_ReleaseNode(node);
  }
  a1[8] = l3;
  return a1;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_ctor

// @f4 0x142066170
namespace ns_Scaleform_GFx_AS3_AbcMultinameHash_dtor {
void Scaleform_HashSetBase_dtor_AS3_All_9(void*);
void Scaleform_HashSetBase_Clear_AS3_All_5(void*);

void Scaleform_GFx_AS3_AbcMultinameHash_dtor(void* apArg1)
{
    Scaleform_HashSetBase_Clear_AS3_All_5(apArg1);
    Scaleform_HashSetBase_dtor_AS3_All_9(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_AbcMultinameHash_dtor

// @f4 0x1420661b0
namespace ns_Scaleform_Array_dtor_AS3_All {
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* first, void* second);

struct ObjectData
{
    void* unknown000;
    void* unknown008;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* entry);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_Array_dtor_AS3_All(ObjectData* object)
{
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        Scaleform_Memory_pGlobalHeap->unknown060(entry);
}
}   // namespace ns_Scaleform_Array_dtor_AS3_All

// @f4 0x142066490
namespace ns_Scaleform_ArrayBase_dtor_AS3_All {
struct ObjectArray
{
    void** entries;
    uint64_t count;
};

class ObjectManager
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void** entries);
};

void Scaleform_RefCountImpl_Release(void* item);

extern ObjectManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor_AS3_All(ObjectArray* object)
{
    uint64_t count = object->count;
    void** entries = object->entries;
    void** item = entries + count - 1;
    for (uint64_t remaining = count; remaining != 0; --remaining)
    {
        void* current = *item;
        if (current != NULL)
            Scaleform_RefCountImpl_Release(current);
        --item;
    }
    Scaleform_Memory_pGlobalHeap->unknown060(object->entries);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_AS3_All

// @f4 0x1420664f0
namespace ns_Scaleform_ArrayBase_dtor_AS3_All_2 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayBase_dtor_AS3_All_2(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountNTSImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_AS3_All_2

// @f4 0x142066610
namespace ns_Scaleform_ArrayBase_dtor_AS3_All_3 {
extern "C" void Scaleform_GFx_AS3_Multiname_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Container {
    void* data;
    uint64_t count;
};

extern "C" void Scaleform_ArrayBase_dtor_AS3_All_3(Container* self)
{
    uint64_t count = self->count;
    uint8_t* p = static_cast<uint8_t*>(self->data) - 0x30;
    p += count * 0x30;
    if (count != 0) {
        do {
            Scaleform_GFx_AS3_Multiname_dtor(p);
            p -= 0x30;
        } while (--count);
    }
    void** vtable = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
    void* data = self->data;
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(Scaleform_Memory_pGlobalHeap, data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_AS3_All_3

// @f4 0x142066700
namespace ns_Scaleform_ArrayBase_dtor_AS3_All_4 {
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* first, void* second);

struct ObjectData
{
    void* unknown000;
    void* unknown008;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* entry);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor_AS3_All_4(ObjectData* object)
{
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        Scaleform_Memory_pGlobalHeap->unknown060(entry);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_AS3_All_4

// @f4 0x142066740
namespace ns_Scaleform_ArrayBase_dtor_AS3_All_5 {
struct Object
{
    void* unknown000;
    void* unknown008;
};

class GlobalObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* value);
};

extern GlobalObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* first, void* second);

void Scaleform_ArrayBase_dtor_AS3_All_5(Object* object)
{
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(object->unknown000, object->unknown008);
    void* value = object->unknown000;
    Scaleform_Memory_pGlobalHeap->unknown060(value);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_AS3_All_5

// @f4 0x142066770
namespace ns_Scaleform_ArrayBase_dtor_AS3_All_6 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayBase_dtor_AS3_All_6(void** apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis[0], apThis[1]);
	Scaleform_Memory_pGlobalHeap->F12(apThis[0]);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_AS3_All_6

// @f4 0x1420667a0
namespace ns_Scaleform_ArrayBase_dtor_AS3_All_7 {
// Destroys a run of 0x20-byte elements and their owned resources.  src: reasoned name
extern "C" void Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray(void* elements, uint64_t count);

// The allocation manager singleton that owns the element block.  src: shared symbol map
extern "C" uint8_t* Scaleform_Memory_pGlobalHeap;

// The manager whose twelfth virtual slot releases a tracked block.  src: reasoned name
class AllocationManager {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void unknown48();
    virtual void unknown50();
    virtual void unknown58();
    virtual void Detach(void* block);  // 0x60
};

// A heap block and its element count.  src: reasoned name
struct ManagedArray {
    void* elements;   // 0x00
    uint64_t count;   // 0x08
};

// Destroys the elements and releases the block through the manager.  src: reasoned name
void ManagedArray_Release(ManagedArray* self)
{
    Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray(self->elements, self->count);

    if (self->elements != NULL)
        ((AllocationManager*)Scaleform_Memory_pGlobalHeap)->Detach(self->elements);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_AS3_All_7

// @f4 0x142066890
namespace ns_Scaleform_ArrayBase_dtor_AS3_All_8 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayBase_dtor_AS3_All_7(void** apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis[0], apThis[1]);
	Scaleform_Memory_pGlobalHeap->F12(apThis[0]);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_AS3_All_8

// @f4 0x1420668e0
namespace ns_Scaleform_ArrayCPP_dtor_AS3_All {
void Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray(void* first, void* second);

struct ObjectData
{
    void* unknown000;
    void* unknown008;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* entry);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayCPP_dtor_AS3_All(ObjectData* object)
{
    Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        Scaleform_Memory_pGlobalHeap->unknown060(entry);
}
}   // namespace ns_Scaleform_ArrayCPP_dtor_AS3_All

// @f4 0x142066950
namespace ns_Scaleform_ArrayDH_dtor_AS3_All {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayDH_dtor_AS3_All(void** apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis[0], apThis[1]);
	Scaleform_Memory_pGlobalHeap->F12(apThis[0]);
}
}   // namespace ns_Scaleform_ArrayDH_dtor_AS3_All

// @f4 0x142066c80
namespace ns_Scaleform_ArrayData_dtor_AS3_All {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayData_dtor_AS3_All(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayData_dtor_AS3_All

// @f4 0x142066ce0
namespace ns_Scaleform_ArrayData_dtor_AS3_All_2 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayData_dtor_AS3_All_2(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountNTSImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayData_dtor_AS3_All_2

// @f4 0x142066e00
namespace ns_Scaleform_ArrayData_dtor_AS3_All_3 {
extern "C" void Scaleform_GFx_AS3_Multiname_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Container {
    void* data;
    uint64_t count;
};

extern "C" void Scaleform_ArrayData_dtor_AS3_All_3(Container* self)
{
    uint64_t count = self->count;
    uint8_t* p = static_cast<uint8_t*>(self->data) - 0x30;
    p += count * 0x30;
    if (count != 0) {
        do {
            Scaleform_GFx_AS3_Multiname_dtor(p);
            p -= 0x30;
        } while (--count);
    }
    void** vtable = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
    void* data = self->data;
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(Scaleform_Memory_pGlobalHeap, data);
}
}   // namespace ns_Scaleform_ArrayData_dtor_AS3_All_3

// @f4 0x142066ef0
namespace ns_Scaleform_ArrayData_dtor_AS3_All_4 {
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* first, void* second);

struct ObjectData
{
    void* unknown000;
    void* unknown008;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* entry);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor_AS3_All_4(ObjectData* object)
{
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        Scaleform_Memory_pGlobalHeap->unknown060(entry);
}
}   // namespace ns_Scaleform_ArrayData_dtor_AS3_All_4

// @f4 0x142066f30
namespace ns_Scaleform_ArrayData_dtor_AS3_All_5 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayData_dtor_AS3_All_5(void** apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis[0], apThis[1]);
	Scaleform_Memory_pGlobalHeap->F12(apThis[0]);
}
}   // namespace ns_Scaleform_ArrayData_dtor_AS3_All_5

// @f4 0x142066f60
namespace ns_Scaleform_ArrayData_dtor_AS3_All_6 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayData_dtor_AS3_All_6(void** apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis[0], apThis[1]);
	Scaleform_Memory_pGlobalHeap->F12(apThis[0]);
}
}   // namespace ns_Scaleform_ArrayData_dtor_AS3_All_6

// @f4 0x142066f90
namespace ns_Scaleform_ArrayData_dtor_AS3_All_7 {
void Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray(void* first, void* second);

struct ObjectData
{
    void* unknown000;
    void* unknown008;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* entry);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor_AS3_All_7(ObjectData* object)
{
    Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        Scaleform_Memory_pGlobalHeap->unknown060(entry);
}
}   // namespace ns_Scaleform_ArrayData_dtor_AS3_All_7

// @f4 0x142067270
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All {
// src: PC_PDB_2019 0x142067270
class MemMgr
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemMgr* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
	class RefCountNTSImpl
	{
	public:
		void Release() const;
	};
}

struct Elem
{
	char m_pad0[0x28];
	Scaleform::RefCountNTSImpl* m_p;
	char m_pad1[8];

	~Elem()
	{
		if (m_p != 0)
			m_p->Release();
	}
};

class Array
{
public:
	Elem* m_pData;
	unsigned __int64 m_uiSize;

	~Array();
};

// src: PC_PDB_2019 0x142067270
Array::~Array()
{
	Elem* pData = m_pData;
	unsigned __int64 uiCount = m_uiSize;
	Elem* p = &pData[uiCount - 1];
	if (uiCount != 0)
	{
		do
		{
			p->~Elem();
			--p;
		} while (--uiCount != 0);
	}

	MemMgr& mgr = *Scaleform_Memory_pGlobalHeap;
	mgr.Free(m_pData);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All

// @f4 0x1420672e0
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_2 {
// Scaleform: the destructor of an array of fill styles. The styles are destroyed from the last to the first (each
// releases its complex fill), then the element block goes back to the global heap.
// Names from the PDB (src: PDB 1.10.155): ArrayDataBase with Data, Size and Policy, AllocatorLH, ArrayDefaultPolicy
// with Capacity, Render::FillStyleType with Color and pFill, Ptr with pObject, ComplexFill, RefCountImpl::Release (in
// a comment), MemoryHeap and its slots up to Free, Memory::pGlobalHeap (in a comment; the global keeps its
// placeholder). Compared with the Scaleform GFx 4.4 source as a private reference; no text or names from it. The
// types are private stand-ins.

namespace Scaleform {

class SysAllocPaged;   // src: PDB 1.10.155
struct AllocInfo;      // src: PDB 1.10.155

// src: PDB 1.10.155 (class and its first slots)
class MemoryHeap
{
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
    virtual void DestroyArena(size_t arena) = 0;
    virtual bool ArenaIsEmpty(size_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(size_t limit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
    virtual void* Realloc(void* old, size_t newSize) = 0;
    virtual void Free(void* memory) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155
class RefCountImpl
{
public:
    virtual ~RefCountImpl();

    void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)
};

// src: PDB 1.10.155 (member)
template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Scaleform_RefCountImpl_Release();
    }

    C* pObject;
};

namespace Render {

class ComplexFill : public RefCountImpl {};   // src: PDB 1.10.155

// src: PDB 1.10.155 (members)
struct FillStyleType
{
    unsigned long    Color;
    Ptr<ComplexFill> pFill;
};

}

// src: PDB 1.10.155 (member)
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, int StatId>
struct AllocatorLH;   // src: PDB 1.10.155

// src: PDB 1.10.155 (members)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    ~ArrayDataBase();

    T*         Data;
    size_t     Size;
    SizePolicy Policy;
};

template <>
ArrayDataBase<Render::FillStyleType, AllocatorLH<Render::FillStyleType, 2>, ArrayDefaultPolicy>::~ArrayDataBase()
{
    size_t count = Size;
    Render::FillStyleType* item = Data + count - 1;
    for (size_t i = 0; i < count; ++i, --item)
        item->~FillStyleType();
    Scaleform_Memory_pGlobalHeap->Free(Data);
}

}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_2

// @f4 0x142067350
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_3 {
struct Mem_Scaleform_ArrayDataBase_dtor_AS3_All_3 {
    void** vtable;
};

extern Mem_Scaleform_ArrayDataBase_dtor_AS3_All_3* Scaleform_Memory_pGlobalHeap;

struct Item_Scaleform_ArrayDataBase_dtor_AS3_All_3 {
    void* field0;
    void* field8;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
};

struct Items_Scaleform_ArrayDataBase_dtor_AS3_All_3 {
    Item_Scaleform_ArrayDataBase_dtor_AS3_All_3* data;
    size_t count;
    void Scaleform_ArrayDataBase_dtor_AS3_All_3();
};

typedef void (*FreeFn)(Mem_Scaleform_ArrayDataBase_dtor_AS3_All_3*, void*);

static void ReleaseBlock(void* block)
{
    Mem_Scaleform_ArrayDataBase_dtor_AS3_All_3* mem = Scaleform_Memory_pGlobalHeap;
    ((FreeFn)mem->vtable[12])(mem, block);
}

void Items_Scaleform_ArrayDataBase_dtor_AS3_All_3::Scaleform_ArrayDataBase_dtor_AS3_All_3()
{
    size_t n = count;
    Item_Scaleform_ArrayDataBase_dtor_AS3_All_3* item = data + n - 1;
    if (n) {
        do {
            ReleaseBlock(item->field20);
            ReleaseBlock(item->field8);
            --item;
            --n;
        } while (n);
    }
    ReleaseBlock(data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_3

// @f4 0x1420673d0
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_4 {
extern "C" void Scaleform_GFx_AS3_SlotInfo_dtor(void* self);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Element {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Array {
    Element* data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_4(Array* self)
{
    uint64_t count = self->size;
    Element* p = self->data;
    p = reinterpret_cast<Element*>(reinterpret_cast<uint8_t*>(p) - 0x38);
    p = reinterpret_cast<Element*>(reinterpret_cast<uint8_t*>(p) + count * 0x38);

    if (count != 0) {
        do {
            Scaleform_GFx_AS3_SlotInfo_dtor(&p->unk10);
            void* obj = p->ptr;
            if (obj != nullptr) {
                if (--*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x18) == 0) {
                    Scaleform_GFx_ASStringNode_ReleaseNode(obj);
                }
            }
            p = reinterpret_cast<Element*>(reinterpret_cast<uint8_t*>(p) - 0x38);
        } while (--count);
    }

    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* data = self->data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    typedef void (*FUN_VTABLE_FREE)(void*, void*);
    FUN_VTABLE_FREE func = reinterpret_cast<FUN_VTABLE_FREE>(vtable[0x60 / 8]);
    func(mgr, data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_4

// @f4 0x142067450
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_5 {
extern "C" void Scaleform_GFx_AS3_SlotInfo_dtor(void* self);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Element {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Array {
    Element* data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_5(Array* self)
{
    uint64_t count = self->size;
    Element* p = self->data;
    p = reinterpret_cast<Element*>(reinterpret_cast<uint8_t*>(p) - 0x38);
    p = reinterpret_cast<Element*>(reinterpret_cast<uint8_t*>(p) + count * 0x38);

    if (count != 0) {
        do {
            Scaleform_GFx_AS3_SlotInfo_dtor(&p->unk10);
            void* obj = p->ptr;
            if (obj != nullptr) {
                if (--*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x18) == 0) {
                    Scaleform_GFx_ASStringNode_ReleaseNode(obj);
                }
            }
            p = reinterpret_cast<Element*>(reinterpret_cast<uint8_t*>(p) - 0x38);
        } while (--count);
    }

    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* data = self->data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    typedef void (*FUN_VTABLE_FREE)(void*, void*);
    FUN_VTABLE_FREE func = reinterpret_cast<FUN_VTABLE_FREE>(vtable[0x60 / 8]);
    func(mgr, data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_5

// @f4 0x1420674f0
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_6 {
struct Resource;
void Scaleform_RefCountImpl_Release(Resource* resource);

struct Entry
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    Resource* primary;
    Resource* secondary;
};

struct EntryArray
{
    Entry* entries;
    size_t size;
};

struct EntryAllocator
{
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual void Unknown7();
    virtual void Unknown8();
    virtual void Unknown9();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* storage);
};

extern EntryAllocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_AS3_All_6(EntryArray* array)
{
    size_t remaining = array->size;
    uintptr_t address = reinterpret_cast<uintptr_t>(array->entries + remaining) - sizeof(Entry);
    while (remaining != 0)
    {
        const Entry& current = *reinterpret_cast<const Entry*>(address);
        if (current.secondary)
            Scaleform_RefCountImpl_Release(current.secondary);
        if (current.primary)
            Scaleform_RefCountImpl_Release(current.primary);
        address -= sizeof(Entry);
        --remaining;
    }

    Scaleform_Memory_pGlobalHeap->Free(array->entries);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_6

// @f4 0x142067570
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_7 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayDataBase_dtor_AS3_All_7(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_7

// @f4 0x1420675d0
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_8 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayDataBase_dtor_AS3_All_8(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountNTSImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_8

// @f4 0x142067630
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_9 {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* ptr);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    void** data;
    uint64_t count;
};

extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_9(Cls* self)
{
    uint64_t count = self->count;
    void** rbx = self->data + (count - 1);
    if (count != 0) {
        do {
            void* rcx = *rbx;
            if (rcx != nullptr) {
                if (reinterpret_cast<uintptr_t>(rcx) & 1) {
                    *rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(rcx) - 1);
                } else {
                    if (--*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x18) == 0) {
                        Scaleform_GFx_ASStringNode_ReleaseNode(rcx);
                    }
                }
            }
            --rbx;
        } while (--count != 0);
    }
    void* rcx = Scaleform_Memory_pGlobalHeap;
    void* rdx = self->data;
    void** rax = *static_cast<void***>(rcx);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(rax[0x60 / 8]);
    fn(rcx, rdx);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_9

// @f4 0x1420676a0
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_10 {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Array {
    void** data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_10(Array* self)
{
    uint64_t count = self->size;
    void** p = self->data + (count - 1);
    if (count != 0) {
        do {
            void* obj = *p;
            if (obj != nullptr) {
                if ((reinterpret_cast<uintptr_t>(obj) & 1) != 0) {
                    *p = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) - 1);
                } else {
                    uint32_t refs = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
                    if ((refs & 0x3fffff) != 0) {
                        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20) = refs - 1;
                        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
                    }
                }
            }
            --p;
        } while (--count);
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* data = self->data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(mgr, data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_10

// @f4 0x142067720
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_11 {
struct Object
{
    void* dispatch;
    void* owner;
    void* previous;
    void* next;
    uint32_t referenceState;
};

struct ObjectArray
{
    uintptr_t* entries;
    size_t size;
};

struct Heap
{
    void** dispatch;
};

extern Heap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Object* object);

void Scaleform_ArrayDataBase_dtor_AS3_All_11(ObjectArray* array)
{
    size_t remaining = array->size;
    uintptr_t cursor = reinterpret_cast<uintptr_t>(array->entries) + (remaining - 1) * sizeof(uintptr_t);
    if (remaining)
    {
        do
        {
            uintptr_t* entry = reinterpret_cast<uintptr_t*>(cursor);
            uintptr_t reference = *entry;
            if (reference)
            {
                if (reference & 1)
                {
                    *entry = reference - 1;
                }
                else
                {
                    Object* object = reinterpret_cast<Object*>(reference);
                    const uint32_t state = object->referenceState;
                    if (state & 0x3fffff)
                    {
                        object->referenceState = state - 1;
                        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
                    }
                }
            }
            cursor -= sizeof(uintptr_t);
        } while (--remaining);
    }
    Heap* heap = Scaleform_Memory_pGlobalHeap;
    typedef void (*Free)(Heap*, void*);
    reinterpret_cast<Free>(heap->dispatch[12])(heap, array->entries);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_11

// @f4 0x1420677a0
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_12 {
struct ManagedValue
{
    uint8_t valueState[0x20];
    uint32_t referenceFlags;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ManagedValue* value);

struct ValueArray
{
    uintptr_t* entries;
    size_t size;
};

struct ValueAllocator;

struct ValueAllocatorDispatch
{
    void (*allocationOperations[12])();
    void (*free)(ValueAllocator* allocator, void* storage);
};

struct ValueAllocator
{
    const ValueAllocatorDispatch* dispatch;
};

extern ValueAllocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_AS3_All_12(ValueArray* array)
{
    size_t remaining = array->size;
    uintptr_t address = reinterpret_cast<uintptr_t>(array->entries + remaining) - sizeof(uintptr_t);
    while (remaining != 0)
    {
        uintptr_t& entry = *reinterpret_cast<uintptr_t*>(address);
        const uintptr_t value = entry;
        if (value)
        {
            if (value & 1)
            {
                entry = value - 1;
            }
            else
            {
                ManagedValue* managed = reinterpret_cast<ManagedValue*>(value);
                const uint32_t flags = managed->referenceFlags;
                if (flags & 0x3fffff)
                {
                    managed->referenceFlags = flags - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(managed);
                }
            }
        }
        address -= sizeof(uintptr_t);
        --remaining;
    }

    ValueAllocator* allocator = Scaleform_Memory_pGlobalHeap;
    allocator->dispatch->free(allocator, array->entries);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_12

// @f4 0x142067820
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_13 {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Array {
    void** data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_13(Array* self)
{
    uint64_t count = self->size;
    void** p = self->data + (count - 1);
    if (count != 0) {
        do {
            void* obj = *p;
            if (obj != nullptr) {
                if ((reinterpret_cast<uintptr_t>(obj) & 1) != 0) {
                    *p = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) - 1);
                } else {
                    uint32_t refs = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
                    if ((refs & 0x3fffff) != 0) {
                        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20) = refs - 1;
                        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
                    }
                }
            }
            --p;
        } while (--count);
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* data = self->data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(mgr, data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_13

// @f4 0x1420678a0
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_14 {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Array {
    void** data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_14(Array* self)
{
    uint64_t count = self->size;
    void** p = self->data + (count - 1);
    if (count != 0) {
        do {
            void* obj = *p;
            if (obj != nullptr) {
                if ((reinterpret_cast<uintptr_t>(obj) & 1) != 0) {
                    *p = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) - 1);
                } else {
                    uint32_t refs = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
                    if ((refs & 0x3fffff) != 0) {
                        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20) = refs - 1;
                        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
                    }
                }
            }
            --p;
        } while (--count);
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* data = self->data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(mgr, data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_14

// @f4 0x142067920
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_15 {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Array {
    void** data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_15(Array* self)
{
    uint64_t count = self->size;
    void** p = self->data + (count - 1);
    if (count != 0) {
        do {
            void* obj = *p;
            if (obj != nullptr) {
                if ((reinterpret_cast<uintptr_t>(obj) & 1) != 0) {
                    *p = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) - 1);
                } else {
                    uint32_t refs = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
                    if ((refs & 0x3fffff) != 0) {
                        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20) = refs - 1;
                        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
                    }
                }
            }
            --p;
        } while (--count);
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* data = self->data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(mgr, data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_15

// @f4 0x1420679a0
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_16 {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Array {
    void** data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_16(Array* self)
{
    uint64_t count = self->size;
    void** p = self->data + (count - 1);
    if (count != 0) {
        do {
            void* obj = *p;
            if (obj != nullptr) {
                if ((reinterpret_cast<uintptr_t>(obj) & 1) != 0) {
                    *p = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) - 1);
                } else {
                    uint32_t refs = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
                    if ((refs & 0x3fffff) != 0) {
                        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20) = refs - 1;
                        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
                    }
                }
            }
            --p;
        } while (--count);
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* data = self->data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(mgr, data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_16

// @f4 0x142067a20
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_17 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_ArrayDataBase_dtor_AS3_All_17_Array {
    void** data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_17(Scaleform_ArrayDataBase_dtor_AS3_All_17_Array* self)
{
    void** data = self->data;
    uint64_t count = self->size;
    void** p = data + (count - 1);
    if (count != 0) {
        do {
            void* obj = *p;
            if (obj != nullptr) {
                if (--*reinterpret_cast<int32_t*>(obj) == 0) {
                    void* mgr = Scaleform_Memory_pGlobalHeap;
                    void** vtable = *reinterpret_cast<void***>(mgr);
                    reinterpret_cast<void(*)(void*, void*)>(vtable[0xc])(mgr, obj);
                }
            }
            --p;
        } while (--count);
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* block = self->data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtable[0xc])(mgr, block);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_17

// @f4 0x142067af0
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_18 {
extern "C" void Scaleform_GFx_AS3_Multiname_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Container {
    void* data;
    uint64_t count;
};

extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_18(Container* self)
{
    uint64_t count = self->count;
    uint8_t* p = static_cast<uint8_t*>(self->data) - 0x30;
    p += count * 0x30;
    if (count != 0) {
        do {
            Scaleform_GFx_AS3_Multiname_dtor(p);
            p -= 0x30;
        } while (--count);
    }
    void** vtable = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
    void* data = self->data;
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(Scaleform_Memory_pGlobalHeap, data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_18

// @f4 0x142067be0
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_19 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayDataBase_dtor_AS3_All_19(void** apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis[0], apThis[1]);
	Scaleform_Memory_pGlobalHeap->F12(apThis[0]);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_19

// @f4 0x142067c10
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_20 {
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* first, void* second);

struct ObjectData
{
    void* unknown000;
    void* unknown008;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* entry);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_AS3_All_20(ObjectData* object)
{
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        Scaleform_Memory_pGlobalHeap->unknown060(entry);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_20

// @f4 0x142067c50
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_21 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayDataBase_dtor_AS3_All_21(void** apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis[0], apThis[1]);
	Scaleform_Memory_pGlobalHeap->F12(apThis[0]);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_21

// @f4 0x142067c80
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_22 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayDataBase_dtor_AS3_All_22(void** apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis[0], apThis[1]);
	Scaleform_Memory_pGlobalHeap->F12(apThis[0]);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_22

// @f4 0x142067cb0
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_23 {
void Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray(void* first, void* second);

struct ObjectData
{
    void* unknown000;
    void* unknown008;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* entry);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_AS3_All_23(ObjectData* object)
{
    Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        Scaleform_Memory_pGlobalHeap->unknown060(entry);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_All_23

// @f4 0x142067dc0
namespace ns_Scaleform_ArrayDataDH_dtor_AS3_All {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayDataDH_dtor_AS3_All(void** apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis[0], apThis[1]);
	Scaleform_Memory_pGlobalHeap->F12(apThis[0]);
}
}   // namespace ns_Scaleform_ArrayDataDH_dtor_AS3_All

// @f4 0x142067ef0
namespace ns_Scaleform_ArrayLH_dtor_AS3_All {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayLH_dtor_AS3_All(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_AS3_All

// @f4 0x142067f50
namespace ns_Scaleform_ArrayLH_dtor_AS3_All_2 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayLH_dtor_AS3_All_2(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountNTSImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_AS3_All_2

// @f4 0x142068050
namespace ns_Scaleform_ArrayLH_dtor_AS3_All_3 {
extern "C" void Scaleform_GFx_AS3_Multiname_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Container {
    void* data;
    uint64_t count;
};

extern "C" void Scaleform_ArrayLH_dtor_AS3_All_3(Container* self)
{
    uint64_t count = self->count;
    uint8_t* p = static_cast<uint8_t*>(self->data) - 0x30;
    p += count * 0x30;
    if (count != 0) {
        do {
            Scaleform_GFx_AS3_Multiname_dtor(p);
            p -= 0x30;
        } while (--count);
    }
    void** vtable = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
    void* data = self->data;
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(Scaleform_Memory_pGlobalHeap, data);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_AS3_All_3

// @f4 0x142068120
namespace ns_Scaleform_ArrayLH_dtor_AS3_All_4 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayLH_dtor_AS3_All_4(void** apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis[0], apThis[1]);
	Scaleform_Memory_pGlobalHeap->F12(apThis[0]);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_AS3_All_4

// @f4 0x142068150
namespace ns_Scaleform_ArrayLH_dtor_AS3_All_5 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayLH_dtor_AS3_All_5(void** apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis[0], apThis[1]);
	Scaleform_Memory_pGlobalHeap->F12(apThis[0]);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_AS3_All_5

// @f4 0x1420683b0
namespace ns_Scaleform_ArrayPagedCC_Scaleform_GFx_AS3_CallFrame_6_64_329_dtor {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void Scaleform_GFx_AS3_CallFrame_dtor(Object* obj);
void Scaleform_ArrayPagedBase_ClearAndRelease_AS3_All(Object* obj);

void Scaleform_ArrayPagedCC_Scaleform_GFx_AS3_CallFrame_6_64_329_dtor(Object* obj)
{
    Scaleform_GFx_AS3_CallFrame_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    Scaleform_ArrayPagedBase_ClearAndRelease_AS3_All(obj);
}
}   // namespace ns_Scaleform_ArrayPagedCC_Scaleform_GFx_AS3_CallFrame_6_64_329_dtor

// @f4 0x1420683d0
namespace ns_Scaleform_AutoPtr_dtor_AS3_All {
// The object manager whose vtable slot 0x60 releases one object.  src: reasoned
// name (Scaleform AS2 allocation manager, see Scaleform_Memory_pGlobalHeap)
struct As2Manager {
    virtual void v00();   // 0x00
    virtual void v08();   // 0x08
    virtual void v10();   // 0x10
    virtual void v18();   // 0x18
    virtual void v20();   // 0x20
    virtual void v28();   // 0x28
    virtual void v30();   // 0x30
    virtual void v38();   // 0x38
    virtual void v40();   // 0x40
    virtual void v48();   // 0x48
    virtual void v50();   // 0x50
    virtual void v58();   // 0x58
    virtual void Free(void* object);  // 0x60
};

extern "C" As2Manager* Scaleform_Memory_pGlobalHeap;

// A smart pointer holding one managed object and a pending-release flag.
// src: reasoned name
struct ManagedRef {
    void* object;     // +0x00
    uint8_t flag;     // +0x08
};

// Releases the held object and clears the reference.  A set flag means the
// object's first field also has to be released first.  src: reasoned name
void ManagedRef_Release(ManagedRef* self)
{
    void* object = self->object;
    if (object) {
        if (self->flag) {
            self->flag = 0;
            Scaleform_Memory_pGlobalHeap->Free(*(void**)object);
            Scaleform_Memory_pGlobalHeap->Free(object);
        }
        self->object = 0;
        self->flag = 0;
        return;
    }
    self->flag = 0;
}
}   // namespace ns_Scaleform_AutoPtr_dtor_AS3_All

// @f4 0x142068440
namespace ns_Scaleform_AutoPtr_dtor_AS3_All_2 {
struct ScaleformHeap {
    const void* const* dispatch;

    void Free(void* memory)
    {
        enum { FreeSlot = 12 };
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[FreeSlot])(this, memory);
    }
};

extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

struct BufferStorage {
    void* data;
};

struct BufferOwner {
    BufferStorage* storage;
    bool ownsStorage;
    void Scaleform_AutoPtr_dtor_AS3_All();
};

void BufferOwner::Scaleform_AutoPtr_dtor_AS3_All()
{
    BufferStorage* current = storage;
    if (current) {
        if (ownsStorage) {
            ownsStorage = false;
            Scaleform_Memory_pGlobalHeap->Free(current->data);
            Scaleform_Memory_pGlobalHeap->Free(current);
        }
        storage = 0;
    }
    ownsStorage = false;
}
}   // namespace ns_Scaleform_AutoPtr_dtor_AS3_All_2

// @f4 0x1420684b0
namespace ns_Scaleform_AutoPtr_dtor_AS3_All_3 {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* object);
};

struct Object
{
    void* pointer;
    bool flag;
};

extern Interface* Scaleform_Memory_pGlobalHeap;

void Scaleform_AutoPtr_dtor_AS3_All_2(Object* object)
{
    void* pointer = object->pointer;
    if (pointer != NULL)
    {
        if (object->flag != 0)
        {
            object->flag = false;
            Scaleform_Memory_pGlobalHeap->unknown060(*(void**)pointer);
            Scaleform_Memory_pGlobalHeap->unknown060(pointer);
        }
        object->pointer = NULL;
        object->flag = false;
    }
    else
    {
        object->flag = false;
    }
}
}   // namespace ns_Scaleform_AutoPtr_dtor_AS3_All_3

// @f4 0x142068520
namespace ns_Scaleform_AutoPtr_dtor_AS3_All_4 {
// The engine's global memory heap. Only the slot this code calls is known; the others keep placeholder names.
struct MemoryHeap {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct HeldObject;
void Scaleform_ArrayDataBase_dtor_AS3_All_17(HeldObject* object);

// A pointer that may own what it points to.
struct OwningPointer {
    HeldObject* object;
    bool owned;
};

// Drops the pointer, destroying and freeing the object first when it is owned.
void Scaleform_AutoPtr_dtor_AS3_All_3(OwningPointer* pointer) {
    HeldObject* object = pointer->object;
    if (object) {
        if (pointer->owned) {
            pointer->owned = false;
            Scaleform_ArrayDataBase_dtor_AS3_All_17(object);
            Scaleform_Memory_pGlobalHeap->Free(object);
        }
        pointer->object = 0;
        pointer->owned = false;
    } else {
        pointer->owned = false;
    }
}
}   // namespace ns_Scaleform_AutoPtr_dtor_AS3_All_4

// @f4 0x142068580
namespace ns_Scaleform_AutoPtr_dtor_AS3_All_5 {
class DispatchInterface_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

void Scaleform_AutoPtr_dtor_AS3_All_4(uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value101 == 0)) {
        const uint8_t value211 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
        if (!(value211 == 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value101);
            if (!(value311 == 0)) {
                const uint64_t value391 = Scaleform_Memory_pGlobalHeap;
                const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value391);
                reinterpret_cast<DispatchInterface_31*>(value391)->Invoke(value311);
            }
            const uint64_t value521 = Scaleform_Memory_pGlobalHeap;
            const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value521);
            reinterpret_cast<DispatchInterface_41*>(value521)->Invoke(value101);
        }
        *reinterpret_cast<uint64_t*>(arg1) = 0;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
}
}   // namespace ns_Scaleform_AutoPtr_dtor_AS3_All_5

// @f4 0x1420685f0
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_ASVM_dtor {
struct Scaleform_AutoPtr_Scaleform_GFx_AS3_ASVM_dtor_Struct {
    void* ptr;
    uint8_t flag;
};

extern "C" void Scaleform_AutoPtr_Scaleform_GFx_AS3_ASVM_dtor(Scaleform_AutoPtr_Scaleform_GFx_AS3_ASVM_dtor_Struct* self)
{
    void* ptr = self->ptr;
    if (ptr != nullptr) {
        if (self->flag != 0) {
            self->flag = 0;
            void** vtable = *reinterpret_cast<void***>(ptr);
            typedef void (*ReleaseFunc)(void*, int);
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
            release(ptr, 1);
        }
        self->ptr = nullptr;
    }
    self->flag = 0;
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_ASVM_dtor

// @f4 0x142068630
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_Abc_Reader_dtor {
struct ScopedHandle
{
    void* handle;
    uint8_t owned;
};

class HandleManager
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* handle);
};

extern HandleManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_AutoPtr_Scaleform_GFx_AS3_Abc_Reader_dtor(ScopedHandle* scoped)
{
    if (scoped->handle != 0)
    {
        if (scoped->owned != 0)
        {
            scoped->owned = 0;
            Scaleform_Memory_pGlobalHeap->unk60(scoped->handle);
        }
        scoped->handle = 0;
    }
    else
    {
        scoped->owned = 0;
        return;
    }
    scoped->owned = 0;
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_Abc_Reader_dtor

// @f4 0x142068680
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_dtor {
uint64_t Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(uint64_t, uint64_t);
class DispatchInterface_3a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

void Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_dtor(uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value101 == 0)) {
        const uint8_t value211 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
        if (!(value211 == 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value101 + 0x10);
            const uint64_t value351 = *reinterpret_cast<const uint64_t*>(value101 + 0x8);
            Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(value351, value311);
            const uint64_t value441 = Scaleform_Memory_pGlobalHeap;
            const uint64_t value511 = *reinterpret_cast<const uint64_t*>(value101 + 0x8);
            const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value441);
            reinterpret_cast<DispatchInterface_3a*>(value441)->Invoke(value511);
            const uint64_t value611 = Scaleform_Memory_pGlobalHeap;
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value611);
            reinterpret_cast<DispatchInterface_4a*>(value611)->Invoke(value101);
        }
        *reinterpret_cast<uint64_t*>(arg1) = 0;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_dtor

// @f4 0x142068700
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_dtor_AS3_All {
extern "C" {
    void Scaleform_Render_StateData_destroyBag_NotEmpty(void* param);
    void Scaleform_Render_ContextImpl_EntryData_dtor(void* param);
}

void Scaleform_Render_ContextImpl_ContextData_ImplMixin_dtor_AS3_All(void* param) {
    void* rcx_ptr = (uint8_t*)param + 0x40;
    if (*(uint64_t*)rcx_ptr != 0) {
        Scaleform_Render_StateData_destroyBag_NotEmpty(rcx_ptr);
    }
    Scaleform_Render_ContextImpl_EntryData_dtor(param);
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_dtor_AS3_All

// @f4 0x1420687d0
namespace ns_Scaleform_Hash_dtor_AS3_All {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
};

struct Object
{
    Entry* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Entry* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_Hash_dtor_AS3_All(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_Hash_dtor_AS3_All

// @f4 0x142068830
namespace ns_Scaleform_Hash_dtor_AS3_All_2 {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct WideTableEntry
{
    unsigned long long key;
    void* value;
    void* extra;
    void* next;
};

struct TableData_142068830
{
    void* reserved;
    unsigned long long lastIndex;
    WideTableEntry entries[1];
};

struct WideTableOwner
{
    TableData_142068830* data;
};

void Scaleform_Hash_dtor_AS3_All_2(WideTableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->data != 0)
        {
            Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        }
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_Hash_dtor_AS3_All_2

// @f4 0x142068970
namespace ns_Scaleform_HashLH_dtor_AS3_All {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashLH_dtor_AS3_All(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashLH_dtor_AS3_All

// @f4 0x142068a30
namespace ns_Scaleform_HashNode_dtor_AS3_All {
extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_17(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
    uint8_t flag10;
};

extern "C" void Scaleform_HashNode_dtor_AS3_All(Cls* self)
{
    void* p = self->ptr08;
    if (p != nullptr) {
        if (self->flag10 != 0) {
            self->flag10 = 0;
            Scaleform_ArrayDataBase_dtor_AS3_All_17(p);
            void* obj = Scaleform_Memory_pGlobalHeap;
            void** vtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(obj, p);
        }
        self->ptr08 = nullptr;
        self->flag10 = 0;
        return;
    }
    self->flag10 = 0;
}
}   // namespace ns_Scaleform_HashNode_dtor_AS3_All

// @f4 0x142068ad0
namespace ns_Scaleform_HashNode_dtor_AS3_All_2 {
// Destructor of a small Scaleform AS3 record (name unknown) holding a counted object (+8) and a Value (+0x10):
// releases the value (a weak reference drops its proxy and clears the value; other reference kinds go through
// ReleaseInternal), then drops the object's reference (Scaleform_GFx_ASStringNode_ReleaseNode frees it on the last one).

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace GFx { namespace AS3 {

class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value) throw();  // ReleaseInternal

// src: Scaleform SDK (AS3 weak proxy: reference count first)
struct WeakProxy
{
    int32_t RefCount;
};

// src: Scaleform SDK (AS3::Value: flags with the kind in the low 5 bits, then the value storage)
class Value
{
public:
    ~Value() throw()
    {
        if ((int)kind > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    void ReleaseWeakRef() throw()
    {
        WeakProxy* p = proxy;
        if (--p->RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(p);
        proxy = 0;
        value = 0;
        value2 = 0;
        kind = 0;
        weakRef = 0;
    }

    union
    {
        uint32_t flags;  // 00
        struct
        {
            uint32_t kind : 5;
            uint32_t unknown : 4;
            uint32_t weakRef : 1;
        };
    };
    bool IsWeakRef() const { return weakRef != 0; }

    WeakProxy* proxy;   // 08
    void* value;        // 10
    void* value2;       // 18
};

// src: Scaleform SDK (AS3 RefCountBaseGC: the count at +0x18)
class RefCountBaseGC142068ad0
{
public:
    void Release() throw()
    {
        if (--RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode();
    }
    void Scaleform_GFx_ASStringNode_ReleaseNode() throw();

    char unk00[0x18];
    int32_t RefCount;   // 18
};

// A held reference that is always set.
struct ObjectRef
{
    ~ObjectRef() throw() { object->Release(); }

    RefCountBaseGC142068ad0* object;
};

struct Record
{
    ~Record();

    void* unk00;                 // 00
    ObjectRef owner;    // 08
    Value value;                 // 10
};

Record::~Record()
{
}

}}  // GFx::AS3
}   // Scaleform
}   // namespace ns_Scaleform_HashNode_dtor_AS3_All_2

// @f4 0x142068b70
namespace ns_Scaleform_HashNode_dtor_AS3_All_3 {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GcObject* object);

struct Owner {
    char pad00[0x18];
    int32_t users;  // 18
};
// Release the owner once its last user is gone.
void Scaleform_GFx_ASStringNode_ReleaseNode(Owner* owner);

// A value holding an object pointer; bit 0 set marks a tagged (unowned) pointer.
struct Value {
    Owner* owner;  // 00
    uintptr_t object;       // 08

    void Scaleform_HashNode_dtor_AS3_All_3();
};

// Release the held object and the owner.
void Value::Scaleform_HashNode_dtor_AS3_All_3()
{
    uintptr_t held = object;
    if (held != 0)
    {
        if (held & 1)
        {
            object = held - 1;
        }
        else
        {
            GcObject* gcObject = reinterpret_cast<GcObject*>(held);
            uint32_t count = gcObject->refCount;
            if (count & 0x3fffff)
            {
                gcObject->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(gcObject);
            }
        }
    }
    Owner* valueOwner = owner;
    if (--valueOwner->users == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(valueOwner);
    }
}
}   // namespace ns_Scaleform_HashNode_dtor_AS3_All_3

// @f4 0x142068bc0
namespace ns_Scaleform_HashNode_dtor_AS3_All_4 {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GcObject* object);

struct Owner {
    char pad00[0x18];
    int32_t users;  // 18
};
// Release the owner once its last user is gone.
void Scaleform_GFx_ASStringNode_ReleaseNode(Owner* owner);

// A value holding an object pointer; bit 0 set marks a tagged (unowned) pointer.
struct Value {
    Owner* owner;  // 00
    uintptr_t object;       // 08

    void Scaleform_HashNode_dtor_AS3_All_4();
};

// Release the held object and the owner.
void Value::Scaleform_HashNode_dtor_AS3_All_4()
{
    uintptr_t held = object;
    if (held != 0)
    {
        if (held & 1)
        {
            object = held - 1;
        }
        else
        {
            GcObject* gcObject = reinterpret_cast<GcObject*>(held);
            uint32_t count = gcObject->refCount;
            if (count & 0x3fffff)
            {
                gcObject->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(gcObject);
            }
        }
    }
    Owner* valueOwner = owner;
    if (--valueOwner->users == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(valueOwner);
    }
}
}   // namespace ns_Scaleform_HashNode_dtor_AS3_All_4

// @f4 0x142068c40
namespace ns_Scaleform_HashNode_dtor_AS3_All_5 {
class Allocator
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
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

struct Shared
{
    char pad00[0x18];
    int32_t refCount;                   // 0x18
};

void Scaleform_GFx_ASStringNode_ReleaseNode(Shared* s) throw();

struct Variant
{
    uint32_t flags;                     // 0x08 of owner
    uint32_t pad04;
    int32_t* block;                     // 0x10
    void* f18;
    void* f20;

    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();


    void Clear() throw()
    {
        uint32_t f = flags;
        bool heap = (f >> 9) & 1;
        if ((int)(f & 0x1f) > 9)
        {
            if (heap)
            {
                int32_t* b = block;
                if (--*b == 0)
                    Scaleform_Memory_pGlobalHeap->Free(b);
                block = 0;
                flags &= 0xfffffde0;
                f18 = 0;
                f20 = 0;
            }
            else
            {
                Scaleform_GFx_AS3_Value_ReleaseInternal();
            }
        }
    }
};

struct Value
{
    Shared* shared;           // 0x00
    Variant variant;          // 0x08

    void Scaleform_HashNode_dtor_AS3_All_5();
};

void Value::Scaleform_HashNode_dtor_AS3_All_5()
{
    variant.Clear();
    Shared* s = shared;
    if (--s->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(s);
}
}   // namespace ns_Scaleform_HashNode_dtor_AS3_All_5

// @f4 0x142068ce0
namespace ns_Scaleform_HashSet_dtor_AS3_All {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSet_dtor_AS3_All(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_AS3_All

// @f4 0x142068d40
namespace ns_Scaleform_HashSet_dtor_AS3_All_2 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSet_dtor_AS3_All_2(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_AS3_All_2

// @f4 0x142068dc0
namespace ns_Scaleform_HashSet_dtor_AS3_All_3 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSet_dtor_AS3_All_3(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_AS3_All_3

// @f4 0x142068e20
namespace ns_Scaleform_HashSet_dtor_AS3_All_4 {
// Scaleform memory heap (Free is vtable slot 12).
class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* p);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap

// Scaleform Memory::Free: frees through the global heap, ignoring null.
inline void MemoryFree(void* p)
{
    if (p) {
        Scaleform_Memory_pGlobalHeap->Free(p);
    }
}

// Scaleform HashSet storage: entry count and size mask, then 32-byte entries.
struct HashEntry
{
    int64_t  nextInChain;  // 00: -2 when empty
    uint64_t hashValue;    // 08
    uint64_t key;          // 10
    uint64_t value;        // 18

    bool IsEmpty() const { return nextInChain == -2; }
    void Clear() { nextInChain = -2; }
};

struct HashTable
{
    uint64_t  entryCount;  // 00
    uint64_t  sizeMask;    // 08
    HashEntry entries[1];  // 10
};

struct HashSetBase
{
    HashTable* pTable;

    void Clear();
};

// src: reasoned name (Scaleform HashSetBase::Clear shape: empty every entry, free the table).
void HashSetBase::Clear()
{
    if (pTable) {
        for (uint64_t i = 0, n = pTable->sizeMask; i <= n; ++i) {
            HashEntry* e = &pTable->entries[i];
            if (!e->IsEmpty()) {
                e->Clear();
            }
        }
        MemoryFree(pTable);
        pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_AS3_All_4

// @f4 0x142068f10
namespace ns_Scaleform_HashSetBase_dtor_AS3_All {
struct Allocator
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

struct Slot
{
    uint64_t key; // 0xFFFFFFFFFFFFFFFE when the slot is empty
    uint64_t unk08;
    uint64_t unk10;
};

struct Table
{
    uint64_t       unk00;
    uint64_t       mask;  // 0x08, slot count minus one
    Slot slots[1]; // 0x10
};

struct Map
{
    void Scaleform_HashSetBase_dtor_AS3_All();

    Table* table; // 0x00
};

// Empties every slot and frees the table.
void Map::Scaleform_HashSetBase_dtor_AS3_All()
{
    if (table)
    {
        uint64_t last = table->mask;
        for (uint64_t i = 0; i <= last; ++i)
        {
            if (table->slots[i].key != 0xFFFFFFFFFFFFFFFE)
            {
                table->slots[i].key = 0xFFFFFFFFFFFFFFFE;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(table);
        table = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_All

// @f4 0x142068f70
namespace ns_Scaleform_HashSetBase_dtor_AS3_All_2 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetBase_dtor_AS3_All_2(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_All_2

// @f4 0x142068fd0
namespace ns_Scaleform_HashSetBase_dtor_AS3_All_3 {
class MemoryManager {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

struct Object;

struct Slot {
    int64_t key;            // 0x00
    uint64_t unk08;         // 0x08
    Object* obj;  // 0x10
    uint8_t owned;          // 0x18
    uint8_t unk19;
    uint16_t unk1a;
    uint32_t unk1c;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;     // 0x08
    Slot slots[1];    // 0x10
};

class HandleManager;

extern HandleManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_AS3_All_17(Object* obj);

void Scaleform_HashSetBase_dtor_AS3_All_3(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                Object* obj = slot.obj;
                if (obj) {
                    if (slot.owned) {
                        slot.owned = 0;
                        Scaleform_ArrayDataBase_dtor_AS3_All_17(obj);
                        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->unk60(obj);
                    }
                    slot.obj = 0;
                }
                slot.owned = 0;
                slot.key = -2;
            }
        }
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->unk60(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_All_3

// @f4 0x1420690a0
namespace ns_Scaleform_HashSetBase_dtor_AS3_All_4 {
// src: reasoned name unknown; kept as the placeholder (Scaleform::HashSetBase<HashNode<UInt32, SPtr<Function>>...>'s
// destructor): releases every stored function pointer and frees the table.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    template <int Stat>
    class RefCountBaseGC
    {
    public:
        void Release()
        {
            if ((RefCount & 0x3fffff) == 0)
                return;
            --RefCount;
            ReleaseInternal();
        }

    private:
        void ReleaseInternal() const;

        uint8_t unk00[0x20];
        unsigned RefCount;
    };
}
}
}

typedef Scaleform::GFx::AS3::RefCountBaseGC<328> Traits;

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* p);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform's global heap

// SPtr: bit 0 set marks a pointer that holds no reference.
struct FunctionPtr
{
    ~FunctionPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (Traits*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    Traits* pObject;
};

struct Entry
{
    bool IsEmpty() const { return NextInChain == -2; }
    void Free()
    {
        Value.~FunctionPtr();
        NextInChain = -2;
    }

    intptr_t NextInChain;
    size_t HashValue;
    uint32_t Key;
    FunctionPtr Value;
};

struct Table
{
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSet
{
    void Scaleform_HashSetBase_dtor_AS3_All_4();

    Table* pTable;
};

void HashSet::Scaleform_HashSetBase_dtor_AS3_All_4()
{
    if (pTable)
    {
        size_t n = pTable->SizeMask;
        for (size_t i = 0; i <= n; i++)
        {
            Entry* e = &pTable->Entries[i];
            if (!e->IsEmpty())
                e->Free();
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
        pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_All_4

// @f4 0x142069150
namespace ns_Scaleform_HashSetBase_dtor_AS3_All_5 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetBase_dtor_AS3_All_5(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_All_5

// @f4 0x1420691b0
namespace ns_Scaleform_HashSetBase_dtor_AS3_All_6 {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct WideTableEntry
{
    unsigned long long key;
    void* value;
    void* extra;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    WideTableEntry entries[1];
};

struct WideTableOwner
{
    TableData* data;
};

void Scaleform_HashSetBase_dtor_AS3_All_6(WideTableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->data != 0)
        {
            Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        }
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_All_6

// @f4 0x142069210
namespace ns_Scaleform_HashSetBase_dtor_AS3_All_7 {
class HandleManager_142068630;

class MemoryManager {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

struct Object;

struct Slot {
    int64_t key;
    uint64_t unk08;
    Object* obj;
    uint64_t unk18;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

class HandleManager_142069210;

extern HandleManager_142068630* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_Resource_Release(Object* obj);

void Scaleform_HashSetBase_dtor_AS3_All_7(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                Object* obj = slot.obj;
                if (obj)
                    Scaleform_GFx_Resource_Release(obj);
                slot.key = -2;
            }
        }
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->unk60(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_All_7

// @f4 0x1420692a0
namespace ns_Scaleform_HashSetBase_dtor_AS3_All_8 {
// src: PC_PDB_2019 0x1420692a0
// Scaleform HashSetBase<HashNode<Object::DynAttrsKey, AS3::Value>>::~HashSetBase: destroys all used nodes, marks them empty, frees the
// table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
// The dynamic-attribute node record (destructor at 0x142068ad0).
struct Record
{
    ~Record();

    uint8_t data[0x30];
};

class Value
{
};

class Object
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
};
}
}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    GFx::AS3::Record kRecord;
};

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorLH
{
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    ~HashSetBase();

    void Clear()
    {
        if (pTable)
        {
            unsigned __int64 i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
    }

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef HashNode<GFx::AS3::Object::DynAttrsKey, GFx::AS3::Value, GFx::AS3::Object::DynAttrsKey::HashFunctor> SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorLH<GFx::AS3::Object::DynAttrsKey, 2> SetAllocator;
typedef HashsetCachedNodeEntry<SetC, SetHashF> SetEntry;

template <>
HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::~HashSetBase()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_All_8

// @f4 0x142069330
namespace ns_Scaleform_HashSetBase_dtor_AS3_All_9 {
class HandleManager_142068630;

class MemoryManager {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern HandleManager_142068630* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

struct Slot {
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t ref;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

void Scaleform_HashSetBase_dtor_AS3_All_9(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                uint64_t ref = slot.ref;
                if (ref) {
                    if (ref & 1) {
                        --ref;
                        slot.ref = ref;
                    } else {
                        uint32_t count = *(uint32_t*)(ref + 0x20);
                        if (count & 0x3fffff) {
                            --count;
                            *(uint32_t*)(ref + 0x20) = count;
                            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)ref);
                        }
                    }
                }
                slot.key = -2;
            }
        }
        (*reinterpret_cast<MemoryManager**>(&Scaleform_Memory_pGlobalHeap))->unk60(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_All_9

// @f4 0x142069560
namespace ns_Scaleform_HashSetBase_dtor_AS3_All_12 {
class HandleManager_142068630;
struct RefObject;

class MemoryManager {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern HandleManager_142068630* Scaleform_Memory_pGlobalHeap;

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;
};

struct Slot {
    int64_t key;
    RefCounted* value;
    uint64_t unk10;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject*);

void Scaleform_HashSetBase_dtor_AS3_All_12(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                RefCounted* value = slot.value;
                if (value) {
                    if (--value->refCount == 0)
                        Scaleform_GFx_ASStringNode_ReleaseNode((RefObject*)value);
                }
                slot.key = -2;
            }
        }
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->unk60(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_All_12

// @f4 0x1420695f0
namespace ns_Scaleform_HashSetBase_dtor_AS3_All_13 {
class HandleManager_142068630;

class MemoryManager {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

class HandleManager_1420695f0;

extern HandleManager_142068630* Scaleform_Memory_pGlobalHeap;

struct RefObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Slot {
    int64_t key;
    RefObject* obj;
    uint64_t unk10;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject* obj);

void Scaleform_HashSetBase_dtor_AS3_All_13(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                RefObject* obj = slot.obj;
                if (--obj->refCount == 0)
                    Scaleform_GFx_ASStringNode_ReleaseNode(obj);
                slot.key = -2;
            }
        }
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->unk60(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_All_13

// @f4 0x142069680
namespace ns_Scaleform_HashSetBase_dtor_AS3_All_14 {
class Allocator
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
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

struct Value
{
    char data[0x18];
};

struct Entry
{
    uint64_t key;                       // 0x00
    uint64_t mask;                      // 0x08 (header of the first entry)
    int64_t next;                       // 0x10
    Value value;              // 0x18
};

struct Table
{
    Entry* entries;
};

void Scaleform_HashNode_dtor_AS3_All_5(Value* value);

void Scaleform_HashSetBase_dtor_AS3_All_14(Table* table)
{
    if (table->entries)
    {
        uint64_t mask = table->entries->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            Entry* entry = &table->entries[i];
            if (entry->next != -2)
            {
                Scaleform_HashNode_dtor_AS3_All_5(&entry->value);
                entry->next = -2;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(table->entries);
        table->entries = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_All_14

// @f4 0x142069710
namespace ns_Scaleform_HashSetBase_dtor_AS3_All_15 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void Pad00() = 0;
    virtual void Pad08() = 0;
    virtual void Pad10() = 0;
    virtual void Pad18() = 0;
    virtual void Pad20() = 0;
    virtual void Pad28() = 0;
    virtual void Pad30() = 0;
    virtual void Pad38() = 0;
    virtual void Pad40() = 0;
    virtual void Pad48() = 0;
    virtual void Pad50() = 0;
    virtual void Pad58() = 0;
    virtual void Free(void* ptr) = 0;
};

} // namespace Scaleform

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

namespace GFx {
namespace AS3 {

template <int STAT>
class RefCountBaseGC {
public:
    void Release() const {
        if ((RefCount & 0x3FFFFF) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    uint8_t pad00[0x20];
    mutable uint32_t RefCount;
};

namespace Abc {
    class MbiInd {
    public:
        int32_t Value;
    };
}

namespace InstanceTraits {
    class Traits : public RefCountBaseGC<328> {};
}

template <class T>
class SPtr {
public:
    ~SPtr() {
        if (pObject) {
            if ((reinterpret_cast<uintptr_t>(pObject) & 1) != 0) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }

    T* pObject;
};

} // namespace AS3
} // namespace GFx

template <class T>
class FixedSizeHash {};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorLH {};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() {
        Value.~T();
        NextInChain = -2;
    }

    ptrdiff_t NextInChain;
    size_t HashValue;
    T Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    Entry& E(size_t index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    ~HashSetBase();

    TableType* pTable;
};

// src: PC_PDB_2019 0x142069710
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
HashSetBase<C, HashF, AltHashF, Allocator, Entry>::~HashSetBase() {
    if (pTable) {
        for (size_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            Entry& e = E(i);
            if (!e.IsEmpty()) {
                e.Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
        pTable = 0;
    }
}

typedef HashNode<GFx::AS3::Abc::MbiInd, GFx::AS3::SPtr<GFx::AS3::InstanceTraits::Traits>, FixedSizeHash<GFx::AS3::Abc::MbiInd> > TargetNode;
template HashSetBase<
    TargetNode,
    TargetNode::NodeHashF,
    TargetNode::NodeAltHashF,
    AllocatorLH<GFx::AS3::Abc::MbiInd, 340>,
    HashsetCachedNodeEntry<TargetNode, TargetNode::NodeHashF>
>::~HashSetBase();

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_All_15

// @f4 0x1420697c0
namespace ns_Scaleform_HashSetBase_dtor_AS3_All_16 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
    static void Free(void* p) { if (p) get().Free(p); }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetEntry {};

namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();     // 0x1421aca00
    char pad00[0x18];
    int32_t RefCount;               // 0x18
    uint32_t HashFlags;             // 0x1c
};

namespace AS3 { class ASStringNodePtrHashFunc {}; }

}

template <class T>
class Ptr
{
public:
    ~Ptr() throw()
    {
        T* p = pObject;
        if (p && --p->RefCount == 0)
            p->ReleaseNode();
    }
    T* pObject;
};

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    Ptr<GFx::ASStringNode> value;   // 0x08
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x1420697c0
template <>
HashSetBase<Ptr<GFx::ASStringNode>, GFx::AS3::ASStringNodePtrHashFunc, GFx::AS3::ASStringNodePtrHashFunc,
            AllocatorLH<Ptr<GFx::ASStringNode>, 340>, HashsetEntry<Ptr<GFx::ASStringNode>, GFx::AS3::ASStringNodePtrHashFunc> >::~HashSetBase()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetTable* table = pTable;
            if (table->entries[i].nextInChain != -2)
            {
                table->entries[i].value.~Ptr();
                table->entries[i].nextInChain = -2;
            }
        }
        GlobalHeap::get().Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_All_16

// @f4 0x142069850
namespace ns_Scaleform_HashSetBase_dtor_AS3_All_17 {
struct Allocator
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

// An object counted in the low 22 bits of its flags word.
struct Counted
{
    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(); // called after a reference is dropped

    uint8_t  unk00[0x20];
    uint32_t flags; // 0x20
};

struct Slot
{
    uint64_t key; // 0xFFFFFFFFFFFFFFFE when the slot is empty
    uint64_t unk08;
    uint64_t value; // 0x10, a counted object, or an odd number
};

struct Table
{
    uint64_t       unk00;
    uint64_t       mask;  // 0x08, slot count minus one
    Slot slots[1]; // 0x10
};

struct Map
{
    void Scaleform_HashSetBase_dtor_AS3_All_17();

    Table* table; // 0x00
};

// Releases every slot's value, empties the slots and frees the table.
void Map::Scaleform_HashSetBase_dtor_AS3_All_17()
{
    if (table)
    {
        uint64_t last = table->mask;
        for (uint64_t i = 0; i <= last; ++i)
        {
            Slot& slot = table->slots[i];
            if (slot.key != 0xFFFFFFFFFFFFFFFE)
            {
                if (slot.value)
                {
                    if (slot.value & 1)
                    {
                        slot.value -= 1;
                    }
                    else
                    {
                        Counted* object = reinterpret_cast<Counted*>(slot.value);
                        if (object->flags & 0x3FFFFF)
                        {
                            object->flags -= 1;
                            object->Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
                        }
                    }
                }
                slot.key = 0xFFFFFFFFFFFFFFFE;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(table);
        table = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_All_17

// @f4 0x142069900
namespace ns_Scaleform_HashSetBase_dtor_AS3_All_18 {
struct Allocator
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

// An object counted in the low 22 bits of its flags word.
struct Counted
{
    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(); // called after a reference is dropped

    uint8_t  unk00[0x20];
    uint32_t flags; // 0x20
};

struct Slot
{
    uint64_t key; // 0xFFFFFFFFFFFFFFFE when the slot is empty
    uint64_t unk08;
    uint64_t value; // 0x10, a counted object, or an odd number
};

struct Table
{
    uint64_t       unk00;
    uint64_t       mask;  // 0x08, slot count minus one
    Slot slots[1]; // 0x10
};

struct Map
{
    void Scaleform_HashSetBase_dtor_AS3_All_18();

    Table* table; // 0x00
};

// Releases every slot's value, empties the slots and frees the table.
void Map::Scaleform_HashSetBase_dtor_AS3_All_18()
{
    if (table)
    {
        uint64_t last = table->mask;
        for (uint64_t i = 0; i <= last; ++i)
        {
            Slot& slot = table->slots[i];
            if (slot.key != 0xFFFFFFFFFFFFFFFE)
            {
                if (slot.value)
                {
                    if (slot.value & 1)
                    {
                        slot.value -= 1;
                    }
                    else
                    {
                        Counted* object = reinterpret_cast<Counted*>(slot.value);
                        if (object->flags & 0x3FFFFF)
                        {
                            object->flags -= 1;
                            object->Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
                        }
                    }
                }
                slot.key = 0xFFFFFFFFFFFFFFFE;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(table);
        table = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_All_18

// @f4 0x1420699b0
namespace ns_Scaleform_HashSetBase_dtor_AS3_All_19 {
struct Counted
{
    char pad00[0x18];
    int32_t refCount;   // 0x18
};

struct Slot
{
    int64_t key;                  // 0x00: -2 marks a free slot
    void* data;                   // 0x08
    Counted* value;     // 0x10
};

struct SlotBlock
{
    uint64_t header;              // 0x00
    uint64_t mask;                // 0x08: slot count - 1
    Slot slots[1];      // 0x10
};

struct SlotTable
{
    SlotBlock* block;
};

struct Heap
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Free(void* memory);   // 0x60
};

extern Heap* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_ASStringNode_ReleaseNode(Counted* object);

// Releases every used slot's value, marks the slots free, then frees the block.
void Scaleform_HashSetBase_dtor_AS3_All_19(SlotTable* table)
{
    if (table->block)
    {
        uint64_t mask = table->block->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            Slot* slot = &table->block->slots[i];
            if (slot->key != -2)
            {
                Counted* value = slot->value;
                if (--value->refCount == 0)
                    Scaleform_GFx_ASStringNode_ReleaseNode(value);
                slot->key = -2;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(table->block);
        table->block = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_All_19

// @f4 0x142069a70
namespace ns_Scaleform_HashSetLH_dtor_AS3_All {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetLH_dtor_AS3_All(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetLH_dtor_AS3_All

// @f4 0x142069ad0
namespace ns_Scaleform_HashSetLH_dtor_AS3_All_2 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetLH_dtor_AS3_All_2(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetLH_dtor_AS3_All_2

// @f4 0x142069b70
namespace ns_Scaleform_HashUncachedLH_dtor_AS3_All {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashUncachedLH_dtor_AS3_All(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashUncachedLH_dtor_AS3_All

// @f4 0x142069c00
namespace ns_Scaleform_GFx_AS3_MultinameHash_dtor {
void Scaleform_HashSetBase_dtor_AS3_All_10(void*);
void Scaleform_HashSetBase_Clear_AS3_All_6(void*);

void Scaleform_GFx_AS3_MultinameHash_dtor(void* apArg1)
{
    Scaleform_HashSetBase_Clear_AS3_All_6(apArg1);
    Scaleform_HashSetBase_dtor_AS3_All_10(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_dtor

// @f4 0x142069c20
namespace ns_Scaleform_GFx_AS3_MultinameHash_bool_2_dtor {
void Scaleform_HashSetBase_dtor_AS3_All_11(void*);
void Scaleform_HashSetBase_Clear_AS3_All_7(void*);

void Scaleform_GFx_AS3_MultinameHash_bool_2_dtor(void* apArg1)
{
    Scaleform_HashSetBase_Clear_AS3_All_7(apArg1);
    Scaleform_HashSetBase_dtor_AS3_All_11(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_bool_2_dtor

// @f4 0x14206a070
namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_dtor {
class HandleManager;

class Manager
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern HandleManager* Scaleform_Memory_pGlobalHeap;
extern const char Scaleform_GFx_AS3_RefCountCollector_328_vftable;
extern const char Scaleform_GFx_AS3_RefCountBaseGC_328_vftable;

void Scaleform_GFx_AS3_RefCountCollector_328_Collect(void* object, uint32_t arg2, uint32_t arg3, uint32_t arg4);
void Scaleform_RefCountImpl_Release(void* arg);
void Scaleform_RefCountImplCore_dtor(void* object);

struct TableEntry
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry entries[1];
};

struct TableRef
{
    Table* table;

    void ClearKeys()
    {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index)
        {
            if (table->entries[index].key != -2)
                table->entries[index].key = -2;
        }
    }

    void Release()
    {
        if (table)
            (*reinterpret_cast<Manager**>(&Scaleform_Memory_pGlobalHeap))->unk60(table);
        table = 0;
    }
};

struct Object
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    const void* secondVtable;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    TableRef first;
    uint32_t unk90;
    uint8_t flags;
    uint8_t unk95;
    uint8_t unk96;
    uint8_t unk97;
    void* subObject;
};

void Scaleform_GFx_AS3_RefCountCollector_328_dtor(Object* object)
{
    object->flags |= 0x20;
    object->vtable = &Scaleform_GFx_AS3_RefCountCollector_328_vftable;
    Scaleform_GFx_AS3_RefCountCollector_328_Collect(object, 2, 0, 0);

    if (object->subObject)
        Scaleform_RefCountImpl_Release(object->subObject);

    if (object->first.table)
    {
        object->first.ClearKeys();
        object->first.Release();
    }

    object->secondVtable = &Scaleform_GFx_AS3_RefCountBaseGC_328_vftable;
    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_dtor

// @f4 0x14206a120
namespace ns_Scaleform_GFx_AS3_SH2_dtor_AS3_All {
class MemoryHeap {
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
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct RefCounted {
    int32_t refCount;
};

struct Value {
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
    void Scaleform_GFx_AS3_SH2_dtor_AS3_All();

    uint32_t flags;
    uint32_t pad04;
    RefCounted* object;
    void* p10;
    void* p18;
};

// Releases the value's payload.
void Value::Scaleform_GFx_AS3_SH2_dtor_AS3_All() {
    uint32_t bits = flags;
    int32_t kind = bits & 0x1f;
    if (kind > 9) {
        bool isShared = ((bits >> 9) & 1) != 0;
        if (isShared) {
            RefCounted* shared = object;
            if (--shared->refCount == 0) {
                Scaleform_Memory_pGlobalHeap->Free(shared);
            }
            object = 0;
            flags &= 0xfffffde0;
            p10 = 0;
            p18 = 0;
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SH2_dtor_AS3_All

// @f4 0x14206a180
namespace ns_Scaleform_GFx_AS3_SH2_dtor_AS3_All_2 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18;
    void Scaleform_GFx_AS3_SH2_dtor_AS3_All_2();
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    unsigned int m0;
    uint8_t pad4[0x4];
    Object4* m8;
    void* m10;
    void* m18;
};

struct Object4
{
    int m0;
};

struct Object5
{
    virtual void vf0();
    virtual void vf2();
    virtual void vf1();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object5* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

void Object::Scaleform_GFx_AS3_SH2_dtor_AS3_All_2()
{
    Object2* value = this->m18;
    int count;
    count = 2;
    void* value11;
    do
    {
        value11 = value->m0;
        count--;
        if (((int)(0x1f & value->m0->m0)) > 9)
        {
            void* __restrict value10;
            if (0 != (((uint8_t)(value->m0->m0 >> 9) & 1)))
            {
                Object3* value3 = value->m0;
                void* value6;
                value6 = value->m0->m8;
                if (--value->m0->m8->m0 == 0)
                {
                    Scaleform_Memory_pGlobalHeap->vf12(value6);
                }
                value3->m0 &= -0x220;
                value3->m8 = 0;
                value3->m10 = 0;
                value10 = value3;
                value3->m18 = 0;
            }
            else
            {
                Scaleform_GFx_AS3_Value_ReleaseInternal(value->m0);
                value10 = (value->m0);
            }
            value11 = value10;
        }
        (*(__int64*)&value->m0) += -0x20;
    } while (0 != (count));
}
}   // namespace ns_Scaleform_GFx_AS3_SH2_dtor_AS3_All_2

// @f4 0x14206ace0
namespace ns_Scaleform_Render_ShapeDataFloatTempl_dtor_AS3_All {
struct Member18
{
	char data[0x18];
};

struct Member30
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18 k18;
	Member30 k30;
};
void Scaleform_ArrayDataBase_dtor_AS3_All_6(void* apThis);
void Scaleform_ArrayDataBase_dtor_AS3_All_2(void* apThis);
void Scaleform_RefCountImplCore_dtor(Object* apThis);

void Scaleform_Render_ShapeDataFloatTempl_dtor_AS3_All(Object* apThis)
{
	Scaleform_ArrayDataBase_dtor_AS3_All_6(&apThis->k30);
	Scaleform_ArrayDataBase_dtor_AS3_All_2(&apThis->k18);
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_dtor_AS3_All

// @f4 0x14206ad10
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_long_dtor {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}

        int32_t VInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetSInt32(r);
    }
}

// The holder's destructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV0<long>::~UnboxArgV0();

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_long_dtor

// @f4 0x14206ad50
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_Scaleform_GFx_ASString_dtor {
namespace Scaleform {
namespace GFx {

struct ASStringNode;

class ASStringManager {
public:
    char pad00[0x68];
    char NullStringNode[1];
};

struct ASStringNode {
    char pad00[0x08];
    ASStringManager* pManager;
    char pad10[0x08];
    unsigned int RefCount;

    void AddRef() {
        ++RefCount;
    }
    void Release() {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    bool IsNull() const {
        return pNode == reinterpret_cast<ASStringNode*>(&pNode->pManager->NullStringNode);
    }

    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

struct VM {
    char pad00[0xA8];
    bool Exception;
};

class Value {
public:
    enum KindType {
        kString = 10,
        kObject = 12
    };

    struct VU {
        ASStringNode* VStr;
        void* VObj2;
    };

    union {
        unsigned int Flags;
        struct {
            unsigned int Kind : 5;
        } bf;
    };
    unsigned int pad04;
    void* VWeak;
    VU value;

    void SetNull() {
        bf.Kind = kObject;
        VU vu;
        vu.VStr = 0;
        value = vu;
    }

    void SetString(const ASString& s) {
        if (s.IsNull()) {
            SetNull();
        } else {
            bf.Kind = kString;
            VU vu;
            vu.VStr = s.pNode;
            value = vu;
            value.VStr->AddRef();
        }
    }
};

struct StringResult {
    VM* pVM;
    Value* pResult;
    ASString Str;

    ~StringResult();
};

StringResult::~StringResult() {
    if (!pVM->Exception) {
        pResult->SetString(Str);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_Scaleform_GFx_ASString_dtor

// @f4 0x14206ae10
namespace ns_Scaleform_GFx_ASMovieRootBase_dtor {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x10];
	unsigned __int64 u18;
};

extern char Scaleform_GFx_ASMovieRootBase_vftable[];
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_RefCountImplCore_dtor(Object*);

void Scaleform_GFx_ASMovieRootBase_dtor(Object* apThis)
{
	apThis->p0 = Scaleform_GFx_ASMovieRootBase_vftable;
	unsigned __int64 v0 = apThis->u18;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_GFx_ASMovieRootBase_dtor

// @f4 0x14206ae60
namespace ns_Scaleform_GFx_AS3_ASVM_dtor {
struct ScriptObject;
struct ScriptReference;
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ScriptReference*);
extern void Scaleform_GFx_AS3_VM_dtor(ScriptObject*);

struct ScriptReference {
    unsigned& ReferenceFlags() {
        return *reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this) + 0x20);
    }
};

inline ScriptReference*& Property(ScriptObject* object, size_t index)
{
    return *reinterpret_cast<ScriptReference**>(reinterpret_cast<char*>(object) + 0x2d8 + index * sizeof(ScriptReference*));
}

static inline void ReleaseProperty(ScriptReference*& property)
{
    ScriptReference* reference = property;
    if (reference) {
        uintptr_t tagged = reinterpret_cast<uintptr_t>(reference);
        if (tagged & 1)
            property = reinterpret_cast<ScriptReference*>(tagged - 1);
        else if (reference->ReferenceFlags() & 0x3fffff) {
            --reference->ReferenceFlags();
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(reference);
        }
    }
}

void Scaleform_GFx_AS3_ASVM_dtor(ScriptObject* object)
{
    ReleaseProperty(Property(object, 28));
    ReleaseProperty(Property(object, 27));
    ReleaseProperty(Property(object, 26));
    ReleaseProperty(Property(object, 25));
    ReleaseProperty(Property(object, 24));
    ReleaseProperty(Property(object, 23));
    ReleaseProperty(Property(object, 22));
    ReleaseProperty(Property(object, 21));
    ReleaseProperty(Property(object, 20));
    ReleaseProperty(Property(object, 19));
    ReleaseProperty(Property(object, 18));
    ReleaseProperty(Property(object, 17));
    ReleaseProperty(Property(object, 16));
    ReleaseProperty(Property(object, 15));
    ReleaseProperty(Property(object, 14));
    ReleaseProperty(Property(object, 13));
    ReleaseProperty(Property(object, 12));
    ReleaseProperty(Property(object, 11));
    ReleaseProperty(Property(object, 10));
    ReleaseProperty(Property(object, 9));
    ReleaseProperty(Property(object, 8));
    ReleaseProperty(Property(object, 7));
    ReleaseProperty(Property(object, 6));
    ReleaseProperty(Property(object, 5));
    ReleaseProperty(Property(object, 4));
    ReleaseProperty(Property(object, 3));
    ReleaseProperty(Property(object, 2));
    ReleaseProperty(Property(object, 1));
    ReleaseProperty(Property(object, 0));
    Scaleform_GFx_AS3_VM_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ASVM_dtor

// @f4 0x14206b430
namespace ns_Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_dtor {
extern "C" void* Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_vftable;
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_GFx_Resource_Release(void* self);
extern "C" void Scaleform_GFx_AS3_Abc_File_dtor(void* self);

extern "C" void Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_vftable;
    void* a = *reinterpret_cast<void**>(p + 0x178);
    if (a != nullptr) {
        Scaleform_RefCountImpl_Release(a);
    }
    void* b = *reinterpret_cast<void**>(p + 0x170);
    if (b != nullptr) {
        Scaleform_GFx_Resource_Release(b);
    }
    Scaleform_GFx_AS3_Abc_File_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_dtor

// @f4 0x14206b550
namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionQueueType_dtor {
extern "C" void Scaleform_GFx_AS3_MovieRoot_ActionQueueType_Clear(void* self);
extern "C" void Scaleform_GFx_AS3_MovieRoot_ActionEntry_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Node {
    Node* next;
};

struct Cls {
    uint8_t unk00[0xb0];
    Node* head;
};

extern "C" void Scaleform_GFx_AS3_MovieRoot_ActionQueueType_dtor(Cls* self)
{
    Scaleform_GFx_AS3_MovieRoot_ActionQueueType_Clear(self);
    Node* node = self->head;
    if (node != nullptr) {
        do {
            Node* next = node->next;
            Scaleform_GFx_AS3_MovieRoot_ActionEntry_dtor(node);
            void* obj = Scaleform_Memory_pGlobalHeap;
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, void*)>(vtable[0xc])(obj, node);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionQueueType_dtor

// @f4 0x14206b5a0
namespace ns_Scaleform_Render_Text_Allocator_dtor {
class HandleManager;

class Manager
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern HandleManager* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
};

struct Table
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry entries[1];
};

struct TableRef
{
    Table* table;

    void Clear()
    {
        if (table)
        {

            uint64_t last = table->lastIndex;
            for (uint64_t index = 0; index <= last; ++index)
            {
                if (table->entries[index].key != -2)
                    table->entries[index].key = -2;
            }

            ((Manager*)Scaleform_Memory_pGlobalHeap)->unk60(table);
            table = 0;
        }
    }
};

struct Object
{
    const void* vtable;
    uint64_t unk08;
    TableRef second;   // 10
    TableRef first;    // 18
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t member38;
};

extern const char Scaleform_Render_Text_Allocator_vftable;

void Scaleform_Render_Text_TextFormat_dtor(void* member);
void Scaleform_RefCountNTSImplCore_dtor(void* object);

void Scaleform_Render_Text_Allocator_dtor(Object* object)
{
    object->vtable = &Scaleform_Render_Text_Allocator_vftable;
    Scaleform_Render_Text_TextFormat_dtor(&object->member38);
    object->first.Clear();
    object->second.Clear();
    Scaleform_RefCountNTSImplCore_dtor(object);
}
}   // namespace ns_Scaleform_Render_Text_Allocator_dtor

// @f4 0x14206b670
namespace ns_Scaleform_AmpMovieObjectDesc_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    uint8_t unk00[0x10];
    uint64_t unk10;
    void** unk18;
    uint64_t unk20;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void Scaleform_AmpMovieObjectDesc_dtor(Cls* self)
{
    uint64_t count = self->unk20;
    void** ptr = self->unk18 + (count - 1);
    if (count != 0) {
        do {
            void* p = *ptr;
            if (p != nullptr) {
                Scaleform_RefCountImpl_Release(p);
            }
            --ptr;
            --count;
        } while (count != 0);
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, self->unk18);
    RefCounted* rc = reinterpret_cast<RefCounted*>(self->unk10 & 0xfffffffffffffffcULL);
    if (_InterlockedDecrement(&rc->refCount) == 0) {
        void* mgr2 = Scaleform_Memory_pGlobalHeap;
        void** vtbl2 = *reinterpret_cast<void***>(mgr2);
        reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xc])(mgr2, rc);
    }
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_AmpMovieObjectDesc_dtor

// @f4 0x14206b700
namespace ns_Scaleform_GFx_AS3_AvmBitmap_dtor {
struct MovieResource;
struct MovieHeap;

struct MovieRuntime
{
    void* dispatch;
    void* state;
    MovieHeap* heap;
};

struct MovieCache
{
    const void* dispatch;
};

struct MovieInstance
{
    const void* dispatch;
    uint64_t runtimeFlags;
    void* movieDefinition;
    const void* contextDispatch;
    MovieRuntime* runtime;

    bool& IsActive()
    {
        return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x6d);
    }

    MovieCache& Cache()
    {
        return *reinterpret_cast<MovieCache*>(reinterpret_cast<char*>(this) + 0x90);
    }

    MovieResource*& Movie()
    {
        return *reinterpret_cast<MovieResource**>(reinterpret_cast<char*>(this) + 0xc8);
    }

    MovieResource*& Overlay()
    {
        return *reinterpret_cast<MovieResource**>(reinterpret_cast<char*>(this) + 0xd0);
    }
};

extern const void* Scaleform_GFx_AS3_AvmBitmap_vftable[];
extern const void* Scaleform_GFx_AS3_AvmBitmap_vftable_2[];
extern const void* Scaleform_GFx_AS3_AvmBitmap_vftable_3[];

void Scaleform_GFx_MovieImpl_AddMovieDefToKillList(MovieHeap* heap, MovieResource* movie);
void Scaleform_GFx_Resource_Release(MovieResource* resource);
void Scaleform_GFx_AS3_AvmDisplayObj_dtor(MovieCache* cache);
void Scaleform_GFx_DisplayObject_dtor(MovieInstance* movie);

void Scaleform_GFx_AS3_AvmBitmap_dtor(MovieInstance* instance)
{
    MovieResource* movie = instance->Movie();
    instance->dispatch = Scaleform_GFx_AS3_AvmBitmap_vftable;
    instance->contextDispatch = Scaleform_GFx_AS3_AvmBitmap_vftable_2;
    instance->Cache().dispatch = Scaleform_GFx_AS3_AvmBitmap_vftable_3;
    if (movie)
        Scaleform_GFx_MovieImpl_AddMovieDefToKillList(instance->runtime->heap, movie);

    instance->IsActive() &= false;
    if (MovieResource* overlay = instance->Overlay())
        Scaleform_GFx_Resource_Release(overlay);
    if (MovieResource* movieToRelease = instance->Movie())
        Scaleform_GFx_Resource_Release(movieToRelease);
    Scaleform_GFx_AS3_AvmDisplayObj_dtor(&instance->Cache());
    Scaleform_GFx_DisplayObject_dtor(instance);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmBitmap_dtor

// @f4 0x14206b7c0
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_dtor {
class DispatchInterface_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

extern unsigned char Scaleform_GFx_AS3_AvmDisplayObj_vftable[];
extern uint64_t Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AvmDisplayObjBase_vftable[];

uint64_t Scaleform_GFx_AS3_AvmDisplayObj_dtor(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_AvmDisplayObj_vftable);
    const uint64_t value3 = Scaleform_Memory_pGlobalHeap;
    reinterpret_cast<DispatchInterface_21*>(value3)->Invoke(value1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value6 == 0)) {
        if (!((static_cast<uint8_t>(value6) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value6 - 0x1;
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AvmDisplayObjBase_vftable);
            return reinterpret_cast<uintptr_t>(Scaleform_GFx_AvmDisplayObjBase_vftable);
        }
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value6 + 0x20);
        if (!((value7 & 0x3fffff) == 0)) {
            *reinterpret_cast<uint32_t*>(value6 + 0x20) = (value7 - 1);
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value6);
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AvmDisplayObjBase_vftable);
            return reinterpret_cast<uintptr_t>(Scaleform_GFx_AvmDisplayObjBase_vftable);
        }
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AvmDisplayObjBase_vftable);
        return reinterpret_cast<uintptr_t>(Scaleform_GFx_AvmDisplayObjBase_vftable);
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AvmDisplayObjBase_vftable);
    return reinterpret_cast<uintptr_t>(Scaleform_GFx_AvmDisplayObjBase_vftable);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_dtor

// @f4 0x14206b8a0
namespace ns_Scaleform_GFx_AS3_AvmLoader_dtor {
extern "C" void* Scaleform_GFx_AvmDisplayObjBase_vftable;
extern "C" void* Scaleform_GFx_AS3_AvmLoader_vftable;
extern "C" void* Scaleform_GFx_AS3_AvmLoader_vftable_2;
extern "C" void* Scaleform_GFx_AS3_AvmLoader_vftable_4;
extern "C" void* Scaleform_GFx_AS3_AvmLoader_vftable_5;
extern "C" void* Scaleform_GFx_AS3_AvmInteractiveObj_vftable;
extern "C" void Scaleform_GFx_AS3_AvmDisplayObj_dtor(void* self);
extern "C" void Scaleform_GFx_DisplayObjContainer_dtor(void* self);

struct Cls {
    uint8_t unk00[0x6d];
    uint8_t unk6d;
    uint8_t unk6e[0xda];
    void* unk148;
    uint8_t unk150[8];
    void* unk158;
};

extern "C" void Scaleform_GFx_AS3_AvmLoader_dtor(Cls* self)
{
    uint8_t* rcx = (uint8_t*)self + 0x110;
    void* rdx = &Scaleform_GFx_AvmDisplayObjBase_vftable;
    self->unk6d = 0;
    *(void**)(rcx - 0x110) = &Scaleform_GFx_AS3_AvmLoader_vftable;
    *(void**)(rcx - 0xf8) = &Scaleform_GFx_AS3_AvmLoader_vftable_2;
    self->unk148 = &Scaleform_GFx_AS3_AvmLoader_vftable_4;
    self->unk158 = &Scaleform_GFx_AS3_AvmLoader_vftable_5;
    *(void**)(rcx + 0x48) = rdx;
    *(void**)(rcx) = &Scaleform_GFx_AS3_AvmInteractiveObj_vftable;
    *(void**)(rcx + 0x38) = rdx;
    Scaleform_GFx_AS3_AvmDisplayObj_dtor(rcx);
    Scaleform_GFx_DisplayObjContainer_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmLoader_dtor

// @f4 0x14206b950
namespace ns_Scaleform_GFx_AS3_AvmSprite_dtor {
struct MemoryHeap
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void Free(void* ptr);
};

extern const void* const Scaleform_GFx_AS3_AvmSprite_vftable;
extern const void* const Scaleform_GFx_AS3_AvmSprite_vftable_2;
extern const void* const Scaleform_GFx_AS3_AvmSprite_vftable_3;
extern const void* const Scaleform_GFx_AS3_AvmSprite_vftable_4;
extern const void* const Scaleform_GFx_AvmDisplayObjBase_vftable;
extern const void* const Scaleform_GFx_AS3_AvmInteractiveObj_vftable;
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct AvmSpriteLocal;
void Scaleform_GFx_AS3_AvmDisplayObj_dtor(AvmSpriteLocal* self);

struct AvmSpriteLocal
{
    const void* vftable00;
    uint8_t pad08[0x30];
    const void* vftable38;
    uint8_t pad40[0x08];
    const void* vftable48;
    const void* vftable50;
    void* pData;

    void Scaleform_GFx_AS3_AvmSprite_dtor();
};

void AvmSpriteLocal::Scaleform_GFx_AS3_AvmSprite_dtor()
{
    vftable00 = &Scaleform_GFx_AS3_AvmSprite_vftable;
    vftable38 = &Scaleform_GFx_AS3_AvmSprite_vftable_2;
    vftable48 = &Scaleform_GFx_AS3_AvmSprite_vftable_3;
    vftable50 = &Scaleform_GFx_AS3_AvmSprite_vftable_4;
    Scaleform_Memory_pGlobalHeap->Free(pData);
    vftable50 = &Scaleform_GFx_AvmDisplayObjBase_vftable;
    vftable00 = &Scaleform_GFx_AS3_AvmInteractiveObj_vftable;
    vftable48 = &Scaleform_GFx_AvmDisplayObjBase_vftable;
    vftable38 = &Scaleform_GFx_AvmDisplayObjBase_vftable;
    Scaleform_GFx_AS3_AvmDisplayObj_dtor(this);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_dtor

// @f4 0x14206ba40
namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor {
// vtables of the owning object's class hierarchy  src: RTTI
extern "C" char Scaleform_GFx_AS3_InstanceTraits_CTraits_vftable;
extern "C" char Scaleform_GFx_AS3_InstanceTraits_Traits_vftable;

// The engine's default block allocator, held in a global.  src: RTTI (vtable of the global)
class IBlockHeap {
public:
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void Release(void* block) = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
};
extern IBlockHeap* Scaleform_Memory_pGlobalHeap;

// One element of the owned array.
struct Element {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Destroys one element of the owned array.
extern "C" void Scaleform_GFx_AS3_Multiname_dtor(Element* element);
// Releases a reference-counted target.
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* target);
// Destroys the base subobject (tail call).
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* owner);

// A reference-counted target; the count word sits at +0x20.  src: RTTI
struct RefTarget {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t refCount;
};

// The owning object.  src: RTTI (the two vtables stored at +0)
struct Owner {
    void* vftable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* refPtr;
    void* unkD0;
    void* data;
    uint64_t count;

    // Tears down the owned element array and releases its block and reference.  src: reasoned name
    void ReleaseResources();
};

void Owner::ReleaseResources()
{
    void** slot = &this->vftable;
    *slot = &Scaleform_GFx_AS3_InstanceTraits_CTraits_vftable;

    Element* element = (Element*)this->data - 1;
    uint64_t count = this->count;
    element += count;
    while (count != 0) {
        Scaleform_GFx_AS3_Multiname_dtor(element);
        --element;
        --count;
    }

    Scaleform_Memory_pGlobalHeap->Release(this->data);

    void** baseSlot = &this->vftable;
    *baseSlot = &Scaleform_GFx_AS3_InstanceTraits_Traits_vftable;

    RefTarget* target = (RefTarget*)this->refPtr;
    if (target != nullptr) {
        if (((uintptr_t)target & 1) != 0) {
            this->refPtr = (RefTarget*)((uintptr_t)target - 1);
        } else {
            uint32_t refs = target->refCount;
            if ((refs & 0x3fffff) != 0) {
                target->refCount = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
            }
        }
    }

    Scaleform_GFx_AS3_Traits_dtor(this);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor

// @f4 0x14206bb00
namespace ns_Scaleform_GFx_AS3_CallFrame_dtor {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value;
class ValueRegisterFile;
class MemoryHeap;
class VMAbcFile;
class Traits;
class Namespace;

struct AbcMbiInd
{
    int value;
};

template<class T> class ArrayDH;

template<int N>
class RefCountBaseGC
{
    unsigned char pad[0x20];
    unsigned int refCount;
    void ReleaseInternal() const throw();
    template<class U> friend class SPtr;
    friend class CallFrame;
};

class Namespace : public RefCountBaseGC<328>
{
};

class Value
{
public:
    int Flags;
    unsigned int field04;
    unsigned __int64 Bonus;
    unsigned __int64 v[2];

private:
    void ReleaseInternal() throw();
    friend class CallFrame;
};

class ValueStack
{
public:
    void ReleaseReserved(Value* value);
};

class ValueRegisterFile
{
public:
    void ReleaseReserved(unsigned short count);
};

class MethodBodyInfo
{
public:
    unsigned char pad[0x20];
    unsigned short maxRegisters;
};

class MethodBodyTable
{
public:
    unsigned char pad[0x158];
    MethodBodyInfo** bodies;
};

template<class T>
class SPtr
{
public:
    T* pObject;

    SPtr() : pObject(0) {}
    SPtr(const SPtr& o) : pObject(o.pObject)
    {
        if (pObject)
            pObject->refCount = (pObject->refCount + 1) & 0x8fbfffff;
    }
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((unsigned __int64)p & 1)
                pObject = (T*)((unsigned __int64)p - 1);
            else if (p->refCount & 0x3fffff)
            {
                p->refCount--;
                p->ReleaseInternal();
            }
        }
    }
    SPtr& operator=(const SPtr& o)
    {
        if (&o != this)
        {
            if (o.pObject)
            {
                T* q = o.pObject;
                q->refCount = (q->refCount + 1) & 0x8fbfffff;
            }
            T* p = pObject;
            if (p)
            {
                if ((unsigned __int64)p & 1)
                    pObject = (T*)((unsigned __int64)p - 1);
                else if (p->refCount & 0x3fffff)
                {
                    p->refCount--;
                    p->ReleaseInternal();
                }
            }
            pObject = o.pObject;
        }
        return *this;
    }
};

class VMImpl
{
public:
    unsigned char pad0[0x40];
    ValueStack stack;
    unsigned char pad1[0x280 - 0x40 - sizeof(ValueStack)];
    SPtr<Namespace> nsSlot;
};

class VMAbcFileImpl
{
public:
    unsigned char pad0[0x28];
    VMImpl* pVM;
    unsigned char pad1[0x98 - 0x30];
    MethodBodyTable* pMethodBodies;
};

class CallFrame
{
public:
    bool DiscardResult;
    bool ACopy;
    unsigned char pad02[6];
    unsigned __int64 ScopeStackBaseInd;
    const unsigned __int64* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMAbcFile* pFile;
    AbcMbiInd MBIIndex;
    unsigned char pad34[4];
    const ArrayDH<Value>* pSavedScope;
    const Traits* OriginationTraits;
    ArrayDH<Value>* pScopeStack;
    Value* PrevInitialStackPos;
    SPtr<Namespace> DefXMLNamespace;
    Value* PrevFirstStackPos;
    Value Invoker;

    void ClearScopeStack();
    ~CallFrame() throw();
};

extern void* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x14206bb00
CallFrame::~CallFrame() throw()
{
    if (pRegisterFile && pScopeStack && ACopy)
    {
        ((VMImpl*)((VMAbcFileImpl*)pFile)->pVM)->stack.ReleaseReserved(PrevFirstStackPos);

        int index = MBIIndex.value;
        MethodBodyInfo* body = ((VMAbcFileImpl*)pFile)->pMethodBodies->bodies[index];
        pRegisterFile->ReleaseReserved(body->maxRegisters);

        ClearScopeStack();

        SPtr<Namespace> ns = DefXMLNamespace;
        ((VMImpl*)((VMAbcFileImpl*)pFile)->pVM)->nsSlot = ns;
    }

    if ((Invoker.Flags & 0x1f) > 9)
    {
        unsigned int shifted = (unsigned int)Invoker.Flags >> 9;
        bool isRef = (shifted & 1) != 0;
        if (isRef)
        {
            unsigned int* ref = (unsigned int*)Invoker.Bonus;
            if (--*ref)
            {
            }
            else
            {
                void** router = (void**)Scaleform_Memory_pGlobalHeap;
                void** vtable = (void**)*router;
                void (*release)(void*, void*) = (void (*)(void*, void*))vtable[12];
                release(Scaleform_Memory_pGlobalHeap, ref);
            }
            Invoker.Bonus = 0;
            Invoker.Flags &= 0xfffffde0;
            Invoker.v[0] = 0;
            Invoker.v[1] = 0;
        }
        else
        {
            Invoker.ReleaseInternal();
        }
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_CallFrame_dtor

// @f4 0x14206bcd0
namespace ns_Scaleform_GFx_AS3_Class_dtor {
uint64_t Scaleform_GFx_AS3_Object_dtor(uint64_t);
uint64_t Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

extern unsigned char Scaleform_GFx_AS3_Class_vftable[];

struct ObservedLayout1 {
    uint64_t field0;
    uint8_t unknown8[56];
    uint64_t field40;
    uint64_t field48;
};

uint64_t Scaleform_GFx_AS3_Class_dtor(ObservedLayout1* typed1)
{
    typed1->field0 = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_Class_vftable);
    const uint64_t value191 = typed1->field48;
    if (!(value191 == 0)) {
        if (!((static_cast<uint8_t>(value191) & 1) == 0)) {
            typed1->field48 = value191 - 0x1;
        } else {
            const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value191 + 0x20);
            if (!((value431 & 0x3fffff) == 0)) {
                *reinterpret_cast<uint32_t*>(value191 + 0x20) = (value431 - 1);
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value191);
            }
        }
    }
    const uint64_t value631 = typed1->field40;
    if (!(value631 == 0)) {
        if (!((static_cast<uint8_t>(value631) & 1) == 0)) {
            typed1->field40 = value631 - 0x1;
        } else {
            const uint32_t value981 = *reinterpret_cast<const uint32_t*>(value631 + 0x20);
            if (!((value981 & 0x3fffff) == 0)) {
                *reinterpret_cast<uint32_t*>(value631 + 0x20) = (value981 - 1);
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value631);
            }
        }
    }
    return Scaleform_GFx_AS3_Object_dtor(reinterpret_cast<uintptr_t>(typed1));
}
}   // namespace ns_Scaleform_GFx_AS3_Class_dtor

// @f4 0x14206bd60
namespace ns_Scaleform_GFx_AS3_Abc_ClassInfo_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct VTable {
    uint64_t unk_field_1[12];
    void (*func60)(void*, void*);
};

struct Object {
    void* unk00;
    uint64_t unk_field_2[5];
    void* unk30;
    uint64_t unk_field_3[2];
    void* unk48;
};

extern "C" void Scaleform_GFx_AS3_Abc_ClassInfo_dtor(Object* self)
{
    void* global = Scaleform_Memory_pGlobalHeap;
    VTable* vt = *reinterpret_cast<VTable**>(global);
    vt->func60(global, self->unk48);

    global = Scaleform_Memory_pGlobalHeap;
    vt = *reinterpret_cast<VTable**>(global);
    vt->func60(global, self->unk30);

    global = Scaleform_Memory_pGlobalHeap;
    vt = *reinterpret_cast<VTable**>(global);
    vt->func60(global, self->unk00);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_ClassInfo_dtor

// @f4 0x14206bdb0
namespace ns_Scaleform_GFx_AS3_Abc_ClassTable_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    void** data;
    uint64_t count;
};

struct Elem {
    uint8_t unk00[0x30];
    void* unk30;
    uint8_t unk38[0x10];
    void* unk48;
};

extern "C" void Scaleform_GFx_AS3_Abc_ClassTable_dtor(Cls* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        do {
            Elem* elem = static_cast<Elem*>(self->data[i]);
            if (elem != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
                reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(Scaleform_Memory_pGlobalHeap, elem->unk48);
                void** vtbl2 = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
                reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xc])(Scaleform_Memory_pGlobalHeap, elem->unk30);
                void** vtbl3 = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
                reinterpret_cast<void(*)(void*, void*)>(vtbl3[0xc])(Scaleform_Memory_pGlobalHeap, *reinterpret_cast<void**>(elem));
                void** vtbl4 = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
                reinterpret_cast<void(*)(void*, void*)>(vtbl4[0xc])(Scaleform_Memory_pGlobalHeap, elem);
            }
            ++i;
        } while (i < self->count);
    }
    void** vtbl = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(Scaleform_Memory_pGlobalHeap, self->data);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_ClassTable_dtor

// @f4 0x14206be50
namespace ns_Scaleform_Render_ComplexFill_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);

struct Obj {
    void* vtable;
    uint64_t unk08;
    void* ptr10;
    void* ptr18;
};

extern "C" void Scaleform_Render_ComplexFill_dtor(Obj* self)
{
    if (self->ptr18 != nullptr) {
        Scaleform_RefCountImpl_Release(self->ptr18);
    }
    if (self->ptr10 != nullptr) {
        void** vt = *reinterpret_cast<void***>(self->ptr10);
        reinterpret_cast<void(*)(void*)>(vt[2])(self->ptr10);
    }
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_Render_ComplexFill_dtor

// @f4 0x14206be90
namespace ns_Scaleform_GFx_AS3_Abc_ConstPool_dtor {
class DispatchInterface_1a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_3c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_5e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_74 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_GFx_AS3_Abc_ConstPool_dtor(uint64_t arg1)
{
    const uint64_t value1 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x88);
    reinterpret_cast<DispatchInterface_1a*>(value1)->Invoke(value3);
    const uint64_t value5 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    reinterpret_cast<DispatchInterface_2b*>(value5)->Invoke(value6);
    const uint64_t value9 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    reinterpret_cast<DispatchInterface_3c*>(value9)->Invoke(value10);
    const uint64_t value13 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    reinterpret_cast<DispatchInterface_4d*>(value13)->Invoke(value14);
    const uint64_t value17 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    reinterpret_cast<DispatchInterface_5e*>(value17)->Invoke(value18);
    const uint64_t value21 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value22 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return reinterpret_cast<DispatchInterface_74*>(value21)->Invoke(value22);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_ConstPool_dtor

// @f4 0x14206bfa0
namespace ns_Scaleform_GFx_AS3_FrameCounter_dtor {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* self);
extern "C" void Scaleform_GFx_InteractiveObject_dtor(void* self);
extern "C" void* Scaleform_GFx_AS3_FrameCounter_vftable;
extern "C" void* Scaleform_GFx_AS3_FrameCounter_vftable_2;

extern "C" void Scaleform_GFx_AS3_FrameCounter_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &Scaleform_GFx_AS3_FrameCounter_vftable;
    *reinterpret_cast<void**>(p + 0x18) = &Scaleform_GFx_AS3_FrameCounter_vftable_2;
    void* ptr = *reinterpret_cast<void**>(p + 0xD8);
    if (ptr != nullptr) {
        Scaleform_RefCountNTSImpl_Release(ptr);
    }
    Scaleform_GFx_InteractiveObject_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_FrameCounter_dtor

// @f4 0x14206c170
namespace ns_Scaleform_GFx_ImageResource_ImageDelegate_dtor {
struct Scaleform_Render_Image // src: reasoned
{
    void* vtable;
};

struct ImageDelegate // src: PDB 1.10.155
{
    char pad_0[0x28];
    Scaleform_Render_Image* pImage;
};

void __fastcall Scaleform_Render_Image_dtor(ImageDelegate* thisPtr); // src: PDB 1.10.155

void __fastcall Scaleform_GFx_ImageResource_ImageDelegate_dtor(ImageDelegate* thisPtr) // src: PDB 1.10.155
{
    Scaleform_Render_Image* pObject = thisPtr->pImage;
    if (pObject != nullptr)
    {
        ((void(__fastcall*)(Scaleform_Render_Image*))((void**)pObject->vtable)[2])(pObject);
    }
    Scaleform_Render_Image_dtor(thisPtr);
}
}   // namespace ns_Scaleform_GFx_ImageResource_ImageDelegate_dtor

// @f4 0x14206c1a0
namespace ns_Scaleform_Render_ImageDelegate_dtor {
extern "C" {
    typedef void (*FUN_VTABLE_CALL_14206C170)(void*);
    void Scaleform_Render_Image_dtor(void* param);
}

void Scaleform_Render_ImageDelegate_dtor(void* self) {
    void* target = *(void**)((uint8_t*)self + 0x28);
    if (target != nullptr) {
        void** vtable = (void**)(*(void**)target);
        FUN_VTABLE_CALL_14206C170 func = (FUN_VTABLE_CALL_14206C170)(*(void**)((uint8_t*)vtable + 0x10));
        func(target);
    }
    Scaleform_Render_Image_dtor(self);
}
}   // namespace ns_Scaleform_Render_ImageDelegate_dtor

// @f4 0x14206c1d0
namespace ns_Scaleform_Render_Text_ImageDesc_dtor {
extern "C" {
    typedef void (*FUN_VTABLE_CALL_14206C1D0)(void*);
    void Scaleform_RefCountNTSImplCore_dtor(void* param);
}

void Scaleform_Render_Text_ImageDesc_dtor(void* self) {
    void* target = *(void**)((uint8_t*)self + 0x10);
    if (target != nullptr) {
        void** vtable = (void**)(*(void**)target);
        FUN_VTABLE_CALL_14206C1D0 func = (FUN_VTABLE_CALL_14206C1D0)(*(void**)((uint8_t*)vtable + 0x10));
        func(target);
    }
    Scaleform_RefCountNTSImplCore_dtor(self);
}
}   // namespace ns_Scaleform_Render_Text_ImageDesc_dtor

// @f4 0x14206c290
namespace ns_Scaleform_GFx_AS3_Instance_dtor {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 u28;
};

extern char Scaleform_GFx_AS3_Instance_vftable[];
void Scaleform_GFx_AS3_Traits_DestructTail(unsigned __int64, Object*);
void Scaleform_GFx_AS3_Object_dtor(Object*);

void Scaleform_GFx_AS3_Instance_dtor(Object* apThis)
{
	apThis->p0 = Scaleform_GFx_AS3_Instance_vftable;
	Scaleform_GFx_AS3_Traits_DestructTail(apThis->u28 & 0xfffffffffffffffe, apThis);
	Scaleform_GFx_AS3_Object_dtor(apThis);
}
}   // namespace ns_Scaleform_GFx_AS3_Instance_dtor

// @f4 0x14206c2c0
namespace ns_Scaleform_GFx_AS3_Abc_Instance_dtor {
class DispatchInterface_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_GFx_AS3_Abc_Instance_dtor(uint64_t arg1)
{
    const uint64_t value1 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    reinterpret_cast<DispatchInterface_17*>(value1)->Invoke(value3);
    const uint64_t value5 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
    return reinterpret_cast<DispatchInterface_2c*>(value5)->Invoke(value6);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Instance_dtor

// @f4 0x14206c310
namespace ns_Scaleform_GFx_AS3_IntervalTimer_dtor {
// src: PC_PDB_2019 0x14206c310
// virtual Scaleform::GFx::AS3::IntervalTimer::~IntervalTimer() (Scaleform/GFx/AS3/AS3_All.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: Scaleform SDK (MemoryHeap; overloaded virtuals in reverse vtable order)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual bool ArenaIsEmpty();
    virtual MemoryHeap* CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(UPInt size, const void* info);
    virtual void* Alloc(UPInt size, UPInt align, const void* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

// src: Scaleform SDK (Memory)
class Memory
{
public:
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

// src: Scaleform SDK (ConstructorMov)
template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, UPInt count);
};

// src: Scaleform SDK (AllocatorLH)
template <class T, int SID>
struct AllocatorLH : ConstructorMov<T>
{
    static void Free(void* p) { Memory::Free(p); }
};

// src: Scaleform SDK (ArrayDefaultPolicy)
struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

// src: Scaleform SDK (ArrayDataBase)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }

    T* Data;             // 00
    UPInt Size;          // 08
    SizePolicy Policy;   // 10
};

// src: Scaleform SDK (ArrayLH)
template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH
{
public:
    ArrayDataBase<T, AllocatorLH<T, SID>, SizePolicy> Data;
};

void Scaleform_RefCountImplCore_dtor(void* object) throw();   // the reference-counted base destructor

extern void* Scaleform_GFx_ASIntervalTimerIntf_vftable[];   // ASIntervalTimerIntf vftable

namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::ASIntervalTimerIntf, reduced)
class __declspec(novtable) ASIntervalTimerIntf
{
public:
    virtual ~ASIntervalTimerIntf() throw()
    {
        *(void***)this = Scaleform_GFx_ASIntervalTimerIntf_vftable;
        Scaleform_RefCountImplCore_dtor(this);
    }

    int RefCount;   // 08
};

namespace AS3 {

class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value) throw();   // Value::ReleaseInternal

// src: Scaleform SDK (WeakProxy)
struct WeakProxy
{
    int RefCount;
};

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference bit 9)
class Value
{
public:
    ~Value() throw()
    {
        if ((int)kind > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

private:
    bool IsWeakRef() const { return ((flags >> 9) & 1) != 0; }

    void ReleaseWeakRef()
    {
        WeakProxy* proxy = pWeakProxy;
        if (--proxy->RefCount == 0)
            Memory::Free(proxy);
        pWeakProxy = 0;
        pObject = 0;
        pExtra = 0;
        flags &= ~0x21f;
    }

    union
    {
        unsigned long flags;     // 00
        struct
        {
            unsigned long kind : 5;
            unsigned long unknown : 4;
            unsigned long weakRef : 1;
        };
    };
    WeakProxy* pWeakProxy;  // 08
    void* pObject;          // 10
    void* pExtra;           // 18
};

// src: Scaleform SDK (RefCountBaseGC<Stat>)
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    void* pRCC;              // 00 (reduced: collector links before the count)
    void* pNext;             // 08
    void* pPrev;             // 10
    void* pRCCRaw;           // 18
    mutable unsigned int RefCount;   // 20
};

namespace Instances { namespace fl_utils {
// src: PC_PDB_2019
class Timer : public RefCountBaseGC<328>
{
};
} }

// src: Scaleform SDK (AS3 SPtr: bit 0 set = not owned)
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::IntervalTimer)
class __declspec(novtable) IntervalTimer : public ASIntervalTimerIntf
{
public:
    virtual ~IntervalTimer() throw();

    Value Function;                                         // 10
    SPtr<Instances::fl_utils::Timer> TimerObj;              // 30
    ArrayLH<Value, 2, ArrayDefaultPolicy> Params;           // 38
    unsigned int CurrentCount;                              // 50
    unsigned int RepeatCount;                               // 54
    unsigned long Interval;                                 // 58
    unsigned __int64 InvokeTime;                            // 60
    int Id;                                                 // 68
    bool Active;                                            // 6c
    bool Timeout;                                           // 6d
};

// src: PC_PDB_2019 0x14206c310
IntervalTimer::~IntervalTimer() throw()
{
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_IntervalTimer_dtor

// @f4 0x14206c3d0
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_dtor_AS3_All {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GcObject* object);

struct Owner {
    char pad00[0x18];
    int32_t users;  // 18
};
// Release the owner once its last user is gone.
void Scaleform_GFx_ASStringNode_ReleaseNode(Owner* owner);

// A value holding an object pointer; bit 0 set marks a tagged (unowned) pointer.
struct Value {
    Owner* owner;  // 00
    uintptr_t object;       // 08

    void Scaleform_GFx_AS3_MultinameHash_Key_dtor_AS3_All();
};

// Release the held object and the owner.
void Value::Scaleform_GFx_AS3_MultinameHash_Key_dtor_AS3_All()
{
    uintptr_t held = object;
    if (held != 0)
    {
        if (held & 1)
        {
            object = held - 1;
        }
        else
        {
            GcObject* gcObject = reinterpret_cast<GcObject*>(held);
            uint32_t count = gcObject->refCount;
            if (count & 0x3fffff)
            {
                gcObject->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(gcObject);
            }
        }
    }
    Owner* valueOwner = owner;
    if (--valueOwner->users == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(valueOwner);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_dtor_AS3_All

// @f4 0x14206c420
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_dtor_AS3_All_2 {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GcObject* object);

struct Owner {
    char pad00[0x18];
    int32_t users;  // 18
};
// Release the owner once its last user is gone.
void Scaleform_GFx_ASStringNode_ReleaseNode(Owner* owner);

// A value holding an object pointer; bit 0 set marks a tagged (unowned) pointer.
struct Value {
    Owner* owner;  // 00
    uintptr_t object;       // 08

    void Scaleform_GFx_AS3_MultinameHash_Key_dtor_AS3_All_2();
};

// Release the held object and the owner.
void Value::Scaleform_GFx_AS3_MultinameHash_Key_dtor_AS3_All_2()
{
    uintptr_t held = object;
    if (held != 0)
    {
        if (held & 1)
        {
            object = held - 1;
        }
        else
        {
            GcObject* gcObject = reinterpret_cast<GcObject*>(held);
            uint32_t count = gcObject->refCount;
            if (count & 0x3fffff)
            {
                gcObject->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(gcObject);
            }
        }
    }
    Owner* valueOwner = owner;
    if (--valueOwner->users == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(valueOwner);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_dtor_AS3_All_2

// @f4 0x14206c490
namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    Object4* m28; // +0x28
    Object3* m30; // +0x30
    Object2* m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0xf];
    void* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object5*);
};


extern Object6* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_LoadQueueEntry_vftable[];
extern unsigned char Scaleform_GFx_AS3_LoadQueueEntry_vftable[];
void* Scaleform_AutoPtr_dtor_AS3_All_4(void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void* Scaleform_RefCountImpl_Release(void*);

void Scaleform_GFx_AS3_LoadQueueEntry_dtor(Object* apArg1)
{
    apArg1->m0 = Scaleform_GFx_AS3_LoadQueueEntry_vftable;
    if (apArg1->m50 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m50);
        apArg1->m50 = 0;
    }
    if (apArg1->m50 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m50);
    }
    Scaleform_AutoPtr_dtor_AS3_All_4(&apArg1->m40);
    if (apArg1->m38 != 0)
    {
        if ((((unsigned __int64)apArg1->m38) & 1) != 0)
        {
            apArg1->m38 = (Object2*)((uint8_t*)apArg1->m38 - 1);
        }
        else
        {
            if ((apArg1->m38->m20 & 0x3fffff) != 0)
            {
                void* value5 = apArg1->m38;
                apArg1->m38->m20 = apArg1->m38->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value5);
            }
        }
    }
    if (apArg1->m30 != 0)
    {
        if ((((unsigned __int64)apArg1->m30) & 1) != 0)
        {
            apArg1->m30 = (Object3*)((uint8_t*)apArg1->m30 - 1);
        }
        else
        {
            if ((apArg1->m30->m20 & 0x3fffff) != 0)
            {
                void* value8 = apArg1->m30;
                apArg1->m30->m20 = apArg1->m30->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value8);
            }
        }
    }
    if (apArg1->m28 != 0)
    {
        if ((((unsigned __int64)apArg1->m28) & 1) != 0)
        {
            apArg1->m28 = (Object4*)((uint8_t*)apArg1->m28 - 1);
        }
        else
        {
            if ((apArg1->m28->m20 & 0x3fffff) != 0)
            {
                void* value11 = apArg1->m28;
                apArg1->m28->m20 = apArg1->m28->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value11);
            }
        }
    }
    unsigned __int64 value13 = ((unsigned __int64)apArg1->m18) & 0xfffffffffffffffc;
    apArg1->m0 = Scaleform_GFx_LoadQueueEntry_vftable;
    Object5* sub = (Object5*)value13;
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
        return;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_dtor

// @f4 0x14206c5c0
namespace ns_Scaleform_GFx_AS3_LoadQueueEntryMT_LoadMovie_dtor {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 u28;
};

extern char Scaleform_GFx_AS3_LoadQueueEntryMT_LoadMovie_vftable[];
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_GFx_LoadQueueEntryMT_dtor(Object*);

void Scaleform_GFx_AS3_LoadQueueEntryMT_LoadMovie_dtor(Object* apThis)
{
	apThis->p0 = Scaleform_GFx_AS3_LoadQueueEntryMT_LoadMovie_vftable;
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	Scaleform_GFx_LoadQueueEntryMT_dtor(apThis);
}
}   // namespace ns_Scaleform_GFx_AS3_LoadQueueEntryMT_LoadMovie_dtor

// @f4 0x14206c600
namespace ns_Scaleform_GFx_URLBuilder_LocationInfo_dtor {
// src: PC_PDB_2019 0x14206c600

namespace Scaleform {

// Stand-in for the refcounted string payload pointer.
struct String {
    void* data;
};

} // namespace Scaleform

// Vtable of the global allocator; slot 12 (+0x60) frees a block.
struct ReleaseVTable {
    void* entries[16];
};

struct Allocator {
    ReleaseVTable* vtable;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {
namespace URLBuilder {

struct LocationInfo {
    int64_t use;
    Scaleform::String FileName;
    Scaleform::String ParentPath;

    ~LocationInfo();
};

LocationInfo::~LocationInfo()
{
    uintptr_t parentRaw = (uintptr_t)ParentPath.data & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(parentRaw + 8)) == 0) {
        ReleaseVTable* vt = Scaleform_Memory_pGlobalHeap->vtable;
        ((void (*)(Allocator*, void*))vt->entries[12])(Scaleform_Memory_pGlobalHeap, (void*)parentRaw);
    }

    uintptr_t fileRaw = (uintptr_t)FileName.data & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(fileRaw + 8)) == 0) {
        ReleaseVTable* vt = Scaleform_Memory_pGlobalHeap->vtable;
        ((void (*)(Allocator*, void*))vt->entries[12])(Scaleform_Memory_pGlobalHeap, (void*)fileRaw);
    }
}

} // namespace URLBuilder
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_URLBuilder_LocationInfo_dtor

// @f4 0x14206c660
namespace ns_Scaleform_GFx_AS3_MovieRoot_MemContextPtr_dtor {
extern "C" void Scaleform_GFx_AS3_ASRefCountCollector_ForceCollect(void* self, int32_t a, int32_t b);
extern "C" void Scaleform_RefCountImpl_Release(void* self);

extern "C" void Scaleform_GFx_AS3_MovieRoot_MemContextPtr_dtor(void** self)
{
    void* obj = *self;
    Scaleform_GFx_AS3_ASRefCountCollector_ForceCollect(*(void**)((uint8_t*)obj + 0x20), 0, 1);
    void* p = *self;
    if (p != nullptr) {
        Scaleform_RefCountImpl_Release(p);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_MemContextPtr_dtor

// @f4 0x14206c6e0
namespace ns_Scaleform_GFx_AS3_Abc_MetadataTable_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Container {
    void** data;
    uint64_t count;
};

struct VTable {
    void* pad[12];
    void (*func60)(void*, void*);
};

extern "C" void Scaleform_GFx_AS3_Abc_MetadataTable_dtor(Container* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->data[i];
            if (item != nullptr) {
                VTable* vt = *reinterpret_cast<VTable**>(Scaleform_Memory_pGlobalHeap);
                vt->func60(Scaleform_Memory_pGlobalHeap, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(item) + 0x10));
                vt = *reinterpret_cast<VTable**>(Scaleform_Memory_pGlobalHeap);
                vt->func60(Scaleform_Memory_pGlobalHeap, item);
            }
            ++i;
        } while (i < self->count);
    }
    VTable* vt = *reinterpret_cast<VTable**>(Scaleform_Memory_pGlobalHeap);
    vt->func60(Scaleform_Memory_pGlobalHeap, self->data);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MetadataTable_dtor

// @f4 0x14206c760
namespace ns_Scaleform_GFx_AS3_MethodInfo_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_GFx_AS3_MethodInfo_dtor_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" void Scaleform_GFx_AS3_MethodInfo_dtor(Scaleform_GFx_AS3_MethodInfo_dtor_Struct* self)
{
    void* obj = Scaleform_Memory_pGlobalHeap;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, void*);
    Func f = reinterpret_cast<Func>(vtable[0x60 / 8]);
    f(obj, reinterpret_cast<void*>(self->unk20));
    obj = Scaleform_Memory_pGlobalHeap;
    vtable = *reinterpret_cast<void***>(obj);
    f = reinterpret_cast<Func>(vtable[0x60 / 8]);
    f(obj, reinterpret_cast<void*>(self->unk08));
}
}   // namespace ns_Scaleform_GFx_AS3_MethodInfo_dtor

// @f4 0x14206c7a0
namespace ns_Scaleform_GFx_AS3_Abc_MethodInfo_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_GFx_AS3_Abc_MethodInfo_dtor_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

extern "C" void Scaleform_GFx_AS3_Abc_MethodInfo_dtor(Scaleform_GFx_AS3_Abc_MethodInfo_dtor_Struct* self)
{
    void** obj = reinterpret_cast<void**>(Scaleform_Memory_pGlobalHeap);
    void** vtable = reinterpret_cast<void**>(*obj);
    typedef void (*FreeFunc)(void*, void*);
    FreeFunc freeFunc = reinterpret_cast<FreeFunc>(vtable[0xC]);
    freeFunc(obj, reinterpret_cast<void*>(self->unk40));
    obj = reinterpret_cast<void**>(Scaleform_Memory_pGlobalHeap);
    vtable = reinterpret_cast<void**>(*obj);
    freeFunc = reinterpret_cast<FreeFunc>(vtable[0xC]);
    freeFunc(obj, reinterpret_cast<void*>(self->unk28));
    obj = reinterpret_cast<void**>(Scaleform_Memory_pGlobalHeap);
    vtable = reinterpret_cast<void**>(*obj);
    freeFunc = reinterpret_cast<FreeFunc>(vtable[0xC]);
    freeFunc(obj, reinterpret_cast<void*>(self->unk10));
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MethodInfo_dtor

// @f4 0x14206c7f0
namespace ns_Scaleform_GFx_AS3_Abc_MethodTable_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    void** data;
    uint64_t size;
};

struct Elem {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x10];
    void* unk28;
    uint8_t unk30[0x10];
    void* unk40;
};

extern "C" void Scaleform_GFx_AS3_Abc_MethodTable_dtor(Cls* self)
{
    uint64_t i = 0;
    if (self->size > 0) {
        do {
            Elem* elem = static_cast<Elem*>(self->data[i]);
            if (elem != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
                reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(Scaleform_Memory_pGlobalHeap, elem->unk40);
                void** vtbl2 = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
                reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xc])(Scaleform_Memory_pGlobalHeap, elem->unk28);
                void** vtbl3 = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
                reinterpret_cast<void(*)(void*, void*)>(vtbl3[0xc])(Scaleform_Memory_pGlobalHeap, elem->unk10);
                void** vtbl4 = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
                reinterpret_cast<void(*)(void*, void*)>(vtbl4[0xc])(Scaleform_Memory_pGlobalHeap, elem);
            }
            ++i;
        } while (i < self->size);
    }
    void** vtbl = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(Scaleform_Memory_pGlobalHeap, self->data);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MethodTable_dtor

// @f4 0x14206c890
namespace ns_Scaleform_GFx_AS3_MovieRoot_MouseState_dtor {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* ptr);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    void** data;
    uint64_t count;
    uint64_t unk10;
    void* unk18;
};

extern "C" void Scaleform_GFx_AS3_MovieRoot_MouseState_dtor(Cls* self)
{
    if (self->unk18 != nullptr) {
        Scaleform_RefCountNTSImpl_Release(self->unk18);
    }
    uint64_t count = self->count;
    void** ptr = self->data + (count - 1);
    if (count != 0) {
        do {
            if (*ptr != nullptr) {
                Scaleform_RefCountNTSImpl_Release(*ptr);
            }
            --ptr;
            --count;
        } while (count != 0);
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void**)>(vtbl[0xc])(mgr, self->data);
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_MouseState_dtor

// @f4 0x14206c900
namespace ns_Scaleform_GFx_AS3_MovieDefRootNode_dtor {
namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* p);
};

// The global heap.
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class RefCountVImpl {
public:
    void Scaleform_RefCountImpl_Release();
};

namespace GFx {
namespace AS3 {

// Garbage-collected object: the low 22 bits of the count at +0x20 are the references.
class VMAbcFile {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal() const;

    void Release()
    {
        uint32_t count = RefCount;
        if ((count & 0x3fffff) != 0) {
            RefCount = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
        }
    }
};

// Pointer to a collected object; bit 0 marks a pointer that holds no reference.
struct AbcFilePtr {
    VMAbcFile* pObject;

    void ReleaseObject()
    {
        if (reinterpret_cast<uintptr_t>(pObject) & 1)
            pObject = reinterpret_cast<VMAbcFile*>(reinterpret_cast<uintptr_t>(pObject) - 1);
        else
            pObject->Release();
    }

    void SetNull()
    {
        if (pObject) {
            ReleaseObject();
            pObject = 0;
        }
    }

    void Destroy()
    {
        if (pObject)
            ReleaseObject();
    }
};

struct AbcFileArray {
    AbcFilePtr* Data;
    uintptr_t Size;
    uintptr_t Policy;

    void Destroy()
    {
        AbcFilePtr* item = Data + Size - 1;
        for (uintptr_t count = Size; count; --count) {
            item->Destroy();
            --item;
        }
        Scaleform_Memory_pGlobalHeap->Free(Data);
    }
};

// Vtables of AS3::MovieDefRootNode and GFx::MovieDefRootNode.
extern const void* Scaleform_GFx_AS3_MovieDefRootNode_vftable[];
extern const void* Scaleform_GFx_MovieDefRootNode_vftable[];

class MovieDefRootNode {
public:
    const void* const* vtable;
    uint8_t unk08[0x30];
    RefCountVImpl* pMovieDef;  // 38
    AbcFileArray AbcFiles;     // 40

    void Scaleform_GFx_AS3_MovieDefRootNode_dtor();
};

// Destructor: drops every ABC file reference, frees the array, then runs the base destructor.
void MovieDefRootNode::Scaleform_GFx_AS3_MovieDefRootNode_dtor()
{
    vtable = Scaleform_GFx_AS3_MovieDefRootNode_vftable;
    for (intptr_t i = static_cast<intptr_t>(AbcFiles.Size) - 1; i >= 0; --i)
        AbcFiles.Data[i].SetNull();
    AbcFiles.Destroy();
    const void* const** slot = &vtable;
    *slot = Scaleform_GFx_MovieDefRootNode_vftable;
    if (pMovieDef)
        pMovieDef->Scaleform_RefCountImpl_Release();
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_MovieDefRootNode_dtor

// @f4 0x14206ca20
namespace ns_Scaleform_GFx_AS3_MovieRoot_dtor {
struct Object;
struct RefObj;
struct Object8;
struct Object9;
struct Object10;

struct RefObj
{
    void* m0;
};

struct Object
{
    void* m0;
    bool pad8[0x10];
    void* m18;
    int8_t pad20[0x8];
    void* __restrict m28;
    int8_t pad30[0x8];
    void* m38;
    Object10* __restrict m40;
    Object9* __restrict m48;
    unsigned char m50;
    uint8_t pad51[0x7];
    int m58;
    uint8_t pad5c[0x4];
    Object8* m60;
    void* m68;
    void* __restrict m70;
    uint8_t pad78[0x10];
    unsigned char m88;
    bool pad89[0xaf];
    RefObj* __restrict m138;
    uint8_t pad140[0x10];
    bool m150;
    uint8_t pad151[0x7];
    void* m158;
    unsigned char m160;
    uint8_t pad161[0x207];
    void* m368;
    uint8_t pad370[0x10];
    void* __restrict m380;
    unsigned __int64 m388;
    uint8_t pad390[0x8];
    void* m398;
    uint8_t pad3a0[0xc8];
    uint8_t m468;
    uint8_t pad469[0xf];
    RefObj* m478;
    unsigned char m480;
    uint8_t pad481[0x7];
    RefObj* m488;
    unsigned char m490;
    uint8_t pad491[0x7];
    RefObj* m498;
    unsigned char m4a0;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*) throw();
};

struct Object8
{
    int m0;
};

struct Object9
{
    virtual void* vf0(int);
};

struct Object10
{
    uint8_t pad0[0x20];
    void* m20;
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_GFx_KeyboardState_IListener_vftable[];
extern unsigned char Scaleform_GFx_AS3_FlashUI_vftable[];
extern unsigned char Scaleform_GFx_ASMovieRootBase_vftable[];
extern unsigned char Scaleform_GFx_AS3_MovieRoot_vftable[];
extern unsigned char Scaleform_GFx_AS3_MovieRoot_vftable_2[];
extern uint8_t Scaleform_GFx_AS3_MovieRoot_vftable_3[];
void* Scaleform_HashSetBase_dtor_AS3_All_3(void*);
void* Scaleform_HashSetBase_dtor_AS3_All_7(void*);
void Scaleform_GFx_AS3_MovieRoot_ActionEntry_dtor(void*);
void* Scaleform_GFx_AS3_MovieRoot_ActionQueueType_Clear(void*);
void* Scaleform_GFx_AS3_ASRefCountCollector_ForceCollect(void*, int, int);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_RefCountNTSImpl_Release(void*);
void* Scaleform_GFx_ASStringManager_ReleaseBuiltinArray(void*, void*, int);

void Scaleform_GFx_AS3_MovieRoot_dtor(Object* apArg1)
{
    RefObj* obj498;
    RefObj* obj488;
    RefObj* obj478;

    apArg1->m0 = Scaleform_GFx_AS3_MovieRoot_vftable;
    apArg1->m28 = Scaleform_GFx_AS3_MovieRoot_vftable_2;
    (&apArg1->m38)[0] = Scaleform_GFx_AS3_MovieRoot_vftable_3;

    obj498 = apArg1->m498;
    if (obj498)
    {
        if (apArg1->m4a0 != 0)
        {
            apArg1->m4a0 = 0;
            Scaleform_Memory_pGlobalHeap->vf12((obj498->m0));
            Scaleform_Memory_pGlobalHeap->vf12(obj498);
        }
        apArg1->m498 = 0;
    }
    (&apArg1->m4a0)[0] = 0;

    obj488 = apArg1->m488;
    if (obj488 != 0)
    {
        if (apArg1->m490 != 0)
        {
            apArg1->m490 = 0;
            Scaleform_Memory_pGlobalHeap->vf12(obj488->m0);
            Scaleform_Memory_pGlobalHeap->vf12(obj488);
        }
        apArg1->m488 = 0;
    }
    (&apArg1->m490)[0] = 0;

    obj478 = apArg1->m478;
    if (obj478 != 0)
    {
        if (apArg1->m480 != 0)
        {
            apArg1->m480 = 0;
            Scaleform_Memory_pGlobalHeap->vf12(obj478->m0);
            Scaleform_Memory_pGlobalHeap->vf12(obj478);
        }
        apArg1->m478 = 0;
    }
    apArg1->m480 = 0;

    Scaleform_HashSetBase_dtor_AS3_All_7(&apArg1->m468);

    if (apArg1->m398 != 0)
    {
        auto t1 = apArg1->m398;
        Scaleform_RefCountNTSImpl_Release(t1);
    }

    unsigned __int64 count = apArg1->m388;
    RefObj** cur = (RefObj**)apArg1->m380 + (count - 1);
    while (0 != count)
    {
        if (*cur != 0)
        {
            Scaleform_RefCountNTSImpl_Release(*cur);
        }
        --cur;
        --count;
    }

    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m380);

    Scaleform_GFx_ASStringManager_ReleaseBuiltinArray(apArg1->m368, &apArg1->m160, 0x41);

    if (apArg1->m158 != 0)
    {
        Scaleform_RefCountNTSImpl_Release((apArg1->m158));
    }

    Scaleform_HashSetBase_dtor_AS3_All_3(&apArg1->m150);

    Scaleform_GFx_AS3_MovieRoot_ActionQueueType_Clear(&apArg1->m88);

    RefObj* node = apArg1->m138;
    while (node != 0)
    {
        RefObj* next = (RefObj *)(node->m0);
        Scaleform_GFx_AS3_MovieRoot_ActionEntry_dtor(node);
        Scaleform_Memory_pGlobalHeap->vf12(node);
        node = next;
    }

    unsigned int flags;
    flags = apArg1->m58;
    if ((int)(0x1f & flags) > 9)
    {
        if ((((uint8_t)(flags >> 9) & 1)) != 0)
        {
            Object8* value38 = apArg1->m60;
            if (--value38->m0 == 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value38);
            }
            apArg1->m58 &= -0x220;
            apArg1->m60 = 0;
            apArg1->m68 = 0;
            apArg1->m70 = 0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&apArg1->m58);
        }
    }

    if (apArg1->m48)
    {
        if (apArg1->m50)
        {
            apArg1->m50 = 0;
            (apArg1->m48)->vf0(1);
        }
        apArg1->m48 = 0;
    }
    (&apArg1->m50)[0] = 0;

    Scaleform_GFx_AS3_ASRefCountCollector_ForceCollect(apArg1->m40->m20, 0, 1);
    if (apArg1->m40 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m40);
    }

    apArg1->m38 = Scaleform_GFx_KeyboardState_IListener_vftable;
    apArg1->m28 = Scaleform_GFx_AS3_FlashUI_vftable;
    (&apArg1->m0)[0] = Scaleform_GFx_ASMovieRootBase_vftable;

    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }

    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_dtor

// @f4 0x14206cd90
namespace ns_Scaleform_GFx_AS3_NamespaceSet_dtor {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void Scaleform_ArrayDataBase_dtor_AS3_All_11(Object* obj);
void Scaleform_GFx_AS3_GASRefCountBase_dtor(Object* obj);

void Scaleform_GFx_AS3_NamespaceSet_dtor(Object* obj)
{
    Scaleform_ArrayDataBase_dtor_AS3_All_11(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    Scaleform_GFx_AS3_GASRefCountBase_dtor(obj);
}
}   // namespace ns_Scaleform_GFx_AS3_NamespaceSet_dtor

// @f4 0x14206cdb0
namespace ns_Scaleform_Render_TreeNode_NodeData_dtor {
extern "C" {
    void Scaleform_Render_StateData_destroyBag_NotEmpty(void* param);
    void Scaleform_Render_ContextImpl_EntryData_dtor(void* param);
}

void Scaleform_Render_TreeNode_NodeData_dtor(void* param) {
    void* rcx_ptr = (uint8_t*)param + 0x40;
    if (*(uint64_t*)rcx_ptr != 0) {
        Scaleform_Render_StateData_destroyBag_NotEmpty(rcx_ptr);
    }
    Scaleform_Render_ContextImpl_EntryData_dtor(param);
}
}   // namespace ns_Scaleform_Render_TreeNode_NodeData_dtor

// @f4 0x14206cde0
namespace ns_Scaleform_Render_TreeShape_NodeData_dtor {
extern "C" void* Scaleform_Render_TreeShape_NodeData_vftable;
extern "C" void Scaleform_Render_StateData_destroyBag_NotEmpty(void* self);
extern "C" void Scaleform_Render_ContextImpl_EntryData_dtor(void* self);

struct Scaleform_Render_TreeShape_NodeData_dtor_Struct {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    void* unk90;
};

extern "C" void Scaleform_Render_TreeShape_NodeData_dtor(Scaleform_Render_TreeShape_NodeData_dtor_Struct* self)
{
    self->unk00 = &Scaleform_Render_TreeShape_NodeData_vftable;
    void* p = self->unk90;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(p) + 0x10);
        typedef void (*Func)(void*);
        Func fn = reinterpret_cast<Func>(vtable[2]);
        fn(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
    if (self->unk40 != 0) {
        Scaleform_Render_StateData_destroyBag_NotEmpty(reinterpret_cast<uint8_t*>(self) + 0x40);
    }
    Scaleform_Render_ContextImpl_EntryData_dtor(self);
}
}   // namespace ns_Scaleform_Render_TreeShape_NodeData_dtor

// @f4 0x14206ce30
namespace ns_Scaleform_GFx_AS3_Object_dtor {
struct DisplayInstance;
struct DisplayContext;

struct Movie
{
    virtual void Release();
    virtual void Detach(void* registration, DisplayInstance* display);
};

struct MovieBinding
{
    void* registration;
    Movie* movie;
};

struct MovieAllocator
{
    typedef void (*ReleaseBinding)(MovieAllocator*, MovieBinding*);
    ReleaseBinding* dispatch;

    void Free(MovieBinding* binding)
    {
        dispatch[12](this, binding);
    }
};

struct DisplayResource
{
    const void* dispatch;
    void* collector;
    DisplayResource* previous;
    DisplayResource* next;
    uint32_t references;
};

struct DisplayInstance
{
    const void* dispatch;
    void* context;
    void* parent;
    void* displayList;
    uint32_t flags;
    uintptr_t resource;
    void* name;
    MovieBinding* binding;
};

extern const void* Scaleform_GFx_AS3_Object_vftable[];
extern MovieAllocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_ASUserData_SetLastObjectValue(Movie* movie, void* context, void* owner, bool enabled);
void Scaleform_HashSetBase_dtor_AS3_All_8(void** name);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(DisplayResource* resource);
void Scaleform_GFx_AS3_GASRefCountBase_dtor(DisplayInstance* display);

void Scaleform_GFx_AS3_Object_dtor(DisplayInstance* display)
{
    MovieBinding* binding = display->binding;
    display->dispatch = Scaleform_GFx_AS3_Object_vftable;
    if (binding)
    {
        if (binding->movie)
        {
            Scaleform_GFx_ASUserData_SetLastObjectValue(binding->movie, 0, 0, false);
            binding->movie->Detach(binding->registration, display);
            binding->movie = 0;
        }
        if (display->binding)
            Scaleform_Memory_pGlobalHeap->Free(display->binding);
    }
    Scaleform_HashSetBase_dtor_AS3_All_8(&display->name);

    const uintptr_t resource = display->resource;
    if (resource)
    {
        if (resource & 1)
        {
            display->resource = resource - 1;
            return Scaleform_GFx_AS3_GASRefCountBase_dtor(display);
        }
        DisplayResource* object = reinterpret_cast<DisplayResource*>(resource);
        const uint32_t references = object->references;
        if (references & 0x3fffff)
        {
            object->references = references - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
    Scaleform_GFx_AS3_GASRefCountBase_dtor(display);
}
}   // namespace ns_Scaleform_GFx_AS3_Object_dtor

// @f4 0x14206cf00
namespace ns_Scaleform_GFx_AS3_SlotContainerType_Pair_dtor {
struct RefCounted
{
    uint8_t unknown000[0x18];
    long refCount;
};

struct Object
{
    RefCounted* refCounted;
    uint8_t unknown008[0x8];
    uint8_t unknown010;
};

void Scaleform_GFx_AS3_SlotInfo_dtor(void* object);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted* object);

void Scaleform_GFx_AS3_SlotContainerType_Pair_dtor(Object* object)
{
    Scaleform_GFx_AS3_SlotInfo_dtor(&object->unknown010);
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && --refCounted->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(refCounted);
}
}   // namespace ns_Scaleform_GFx_AS3_SlotContainerType_Pair_dtor

// @f4 0x14206cf30
namespace ns_Scaleform_GFx_AS3_Slots_Pair_dtor {
struct RefCounted
{
    uint8_t unknown000[0x18];
    long refCount;
};

struct Object
{
    RefCounted* refCounted;
    uint8_t unknown008[0x8];
    uint8_t unknown010;
};

void Scaleform_GFx_AS3_SlotInfo_dtor(void* object);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted* object);

void Scaleform_GFx_AS3_Slots_Pair_dtor(Object* object)
{
    Scaleform_GFx_AS3_SlotInfo_dtor(&object->unknown010);
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && --refCounted->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(refCounted);
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_Pair_dtor

// @f4 0x14206cf60
namespace ns_Scaleform_GFx_AS3_PropRef_dtor {
class Allocator
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

struct Value
{
    uint32_t flags;         // 0x00
    uint32_t pad04;
    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
    int* shared;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18
};

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

struct Owner
{
    char pad00[0x10];
    Value value;  // 0x10

    void Scaleform_GFx_AS3_PropRef_dtor();
};

void Owner::Scaleform_GFx_AS3_PropRef_dtor()
{
    Value* v = &value;
    uint32_t f = v->flags;
    if (Value::Kind(f) > 9)
    {
        if (Value::IsOwned(f))
        {
            int* shared = v->shared;
            if (--*shared == 0)
                Scaleform_Memory_pGlobalHeap->Free(shared);
            v->shared = 0;
            v->second = 0;
            v->third = 0;
            v->flags &= 0xfffffde0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(v);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_PropRef_dtor

// @f4 0x14206cfd0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_RTraits_dtor {
struct Traits {
    const void* const* vtable;
    void* unk08;
    Traits* owner;
    int32_t refCount;

    void Scaleform_GFx_ASStringNode_ReleaseNode();
};

struct GCObject {
    const void* const* vtable;
    uintptr_t next;
    void* unk10;
    void* unk18;
    uint32_t refCount;

    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
    void Release()
    {
        uint32_t count = refCount;
        if (count & 0x3fffff) {
            refCount = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
        }
    }
};

// Tagged pointer: bit 0 set means a weak reference that holds no count.
struct GCPointer {
    GCObject* object;

    void Reset()
    {
        if (object) {
            if (reinterpret_cast<uintptr_t>(object) & 1) {
                object = reinterpret_cast<GCObject*>(reinterpret_cast<uintptr_t>(object) - 1);
            } else {
                object->Release();
            }
        }
    }
};

extern const void* Scaleform_GFx_AS3_InstanceTraits_RTraits_vftable[];
extern const void* Scaleform_GFx_AS3_InstanceTraits_Traits_vftable[];

struct ClassObject {
    const void* const* vtable;

    GCPointer& GetPrototype() { return *reinterpret_cast<GCPointer*>(reinterpret_cast<uint8_t*>(this) + 0xc8); }
    Traits*& GetTraits() { return *reinterpret_cast<Traits**>(reinterpret_cast<uint8_t*>(this) + 0xd0); }

    void Scaleform_GFx_AS3_Traits_dtor();
    void Scaleform_GFx_AS3_InstanceTraits_RTraits_dtor();
};

// Destructor body: drops the traits reference and the prototype, then runs the base part.
void ClassObject::Scaleform_GFx_AS3_InstanceTraits_RTraits_dtor()
{
    vtable = Scaleform_GFx_AS3_InstanceTraits_RTraits_vftable;
    Traits* traits = GetTraits();
    if (--traits->refCount == 0) {
        traits->Scaleform_GFx_ASStringNode_ReleaseNode();
    }
    vtable = Scaleform_GFx_AS3_InstanceTraits_Traits_vftable;
    GetPrototype().Reset();
    Scaleform_GFx_AS3_Traits_dtor();
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_RTraits_dtor

// @f4 0x14206d1b0
namespace ns_Scaleform_GFx_AS3_ReadArgsMn_dtor {
// Scaleform_GFx_AS3_ReadArgsMn_dtor: runs Scaleform_GFx_AS3_Multiname_dtor on its part at +0x138, then Scaleform_GFx_AS3_ReadArgs_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void Scaleform_GFx_AS3_Multiname_dtor();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    Inner part;  // 138

    void Scaleform_GFx_AS3_ReadArgs_dtor();
    void Scaleform_GFx_AS3_ReadArgsMn_dtor();
};

void Object::Scaleform_GFx_AS3_ReadArgsMn_dtor()
{
    part.Scaleform_GFx_AS3_Multiname_dtor();
    Scaleform_GFx_AS3_ReadArgs_dtor();
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgsMn_dtor

// @f4 0x14206d1e0
namespace ns_Scaleform_GFx_AS3_TR_ReadArgsMn_dtor {
// Scaleform_GFx_AS3_TR_ReadArgsMn_dtor: runs Scaleform_GFx_AS3_Multiname_dtor on its part at +0x148, then Scaleform_GFx_AS3_TR_ReadArgs_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void Scaleform_GFx_AS3_Multiname_dtor();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    Inner part;  // 148

    void Scaleform_GFx_AS3_TR_ReadArgs_dtor();
    void Scaleform_GFx_AS3_TR_ReadArgsMn_dtor();
};

void Object::Scaleform_GFx_AS3_TR_ReadArgsMn_dtor()
{
    part.Scaleform_GFx_AS3_Multiname_dtor();
    Scaleform_GFx_AS3_TR_ReadArgs_dtor();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadArgsMn_dtor

// @f4 0x14206d210
namespace ns_Scaleform_GFx_AS3_ReadArgsMnObject_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x138];
    unsigned char m148;
    uint8_t pad149[0x2f];
    unsigned char m178;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    Object3* m8;
    void* m10;
    void* m18;
};

struct Object3
{
    int m0;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object4* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_Multiname_dtor(void*);
extern "C" void Scaleform_GFx_AS3_ReadArgs_dtor(Object*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Object2*, unsigned int);

void Scaleform_GFx_AS3_ReadArgsMnObject_dtor(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m178;
    int flags = sub->m0;
    if ((flags & 0x1f) > 9)
    {
        unsigned int shifted = (unsigned int)flags >> 9;
        if ((shifted & 1) != 0)
        {
            Object3* ref = sub->m8;
            if (--ref->m0 == 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(ref);
            }
            sub->m8 = 0;
            sub->m0 &= -0x220;
            sub->m10 = 0;
            sub->m18 = 0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(sub, shifted);
        }
    }
    Scaleform_GFx_AS3_Multiname_dtor(&apArg1->m148);
    Scaleform_GFx_AS3_ReadArgs_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgsMnObject_dtor

// @f4 0x14206d290
namespace ns_Scaleform_GFx_AS3_TR_ReadArgsMnObject_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x148];
    unsigned char m148;
    uint8_t pad149[0x2f];
    unsigned char m178;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    Object3* m8;
    void* m10;
    void* m18;
};

struct Object3
{
    int m0;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object4* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_Multiname_dtor(void*);
extern "C" void Scaleform_GFx_AS3_TR_ReadArgs_dtor(Object*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Object2*, unsigned int);

void Scaleform_GFx_AS3_TR_ReadArgsMnObject_dtor(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m178;
    int flags = sub->m0;
    if ((flags & 0x1f) > 9)
    {
        unsigned int shifted = (unsigned int)flags >> 9;
        if ((shifted & 1) != 0)
        {
            Object3* ref = sub->m8;
            if (--ref->m0 == 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(ref);
            }
            sub->m8 = 0;
            sub->m0 &= -0x220;
            sub->m10 = 0;
            sub->m18 = 0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(sub, shifted);
        }
    }
    Scaleform_GFx_AS3_Multiname_dtor(&apArg1->m148);
    Scaleform_GFx_AS3_TR_ReadArgs_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadArgsMnObject_dtor

// @f4 0x14206d310
namespace ns_Scaleform_GFx_AS3_ReadArgsMnObjectRef_dtor {
// Scaleform_GFx_AS3_ReadArgsMnObjectRef_dtor: runs Scaleform_GFx_AS3_Multiname_dtor on its part at +0x138, then Scaleform_GFx_AS3_ReadArgs_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void Scaleform_GFx_AS3_Multiname_dtor();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    Inner part;  // 138

    void Scaleform_GFx_AS3_ReadArgs_dtor();
    void Scaleform_GFx_AS3_ReadArgsMnObjectRef_dtor();
};

void Object::Scaleform_GFx_AS3_ReadArgsMnObjectRef_dtor()
{
    part.Scaleform_GFx_AS3_Multiname_dtor();
    Scaleform_GFx_AS3_ReadArgs_dtor();
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgsMnObjectRef_dtor

// @f4 0x14206d3c0
namespace ns_Scaleform_GFx_AS3_TR_ReadArgsObject_dtor {
// Destructor of a Scaleform AS3 object with a Value member at +0x140 (class name unknown): releases the value (a
// weak reference drops its proxy and clears the value; other reference kinds go through ReleaseInternal), then the
// base part's destructor (Scaleform_GFx_AS3_TR_ReadArgs_dtor).

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace GFx { namespace AS3 {

class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value) throw();  // ReleaseInternal

// src: Scaleform SDK (AS3 weak proxy: reference count first)
struct WeakProxy
{
    int32_t RefCount;
};

// src: Scaleform SDK (AS3::Value: flags with the kind in the low 5 bits, then the value storage)
class Value
{
public:
    ~Value() throw()
    {
        if ((int)kind > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    void ReleaseWeakRef() throw()
    {
        WeakProxy* p = proxy;
        if (--p->RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(p);
        kind = 0;
        weakRef = 0;
        proxy = 0;
        value = 0;
        value2 = 0;
    }

    union
    {
        uint32_t flags;  // 00
        struct
        {
            uint32_t kind : 5;
            uint32_t unknown : 4;
            uint32_t weakRef : 1;
        };
    };
    bool IsWeakRef() const { return weakRef != 0; }

    WeakProxy* proxy;   // 08
    void* value;        // 10
    void* value2;       // 18
};

}}  // GFx::AS3

class ObjectBase;
void Scaleform_GFx_AS3_TR_ReadArgs_dtor(ObjectBase* object) throw();

class ObjectBase
{
public:
    ~ObjectBase() throw() { Scaleform_GFx_AS3_TR_ReadArgs_dtor(this); }

    char unk000[0x140];
};

class Object : public ObjectBase
{
public:
    ~Object() throw();

    GFx::AS3::Value member;   // 140
};

Object::~Object() throw()
{
}

}  // Scaleform
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadArgsObject_dtor

// @f4 0x14206d450
namespace ns_Scaleform_GFx_AS3_ReadArgsObjectValue_dtor {
class MemoryHeap
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Free(void* a_memory);  // 60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap

struct WeakProxy
{
	void Release()
	{
		if (--refCount == 0)
			Scaleform_Memory_pGlobalHeap->Free(this);
	}

	int32_t refCount;  // 00
};

class Value
{
public:
	void Scaleform_GFx_AS3_Value_ReleaseInternal();  // release a strong reference

	int8_t GetKind() const { return static_cast<int8_t>(flags & 0x1F); }
	bool IsWeakRef() const { return ((flags >> 9) & 1) != 0; }

	void ReleaseWeak()
	{
		proxy->Release();
		flags &= 0xFFFFFDE0;
		proxy = 0;
		object = 0;
		unk18 = 0;
	}

	static bool IsWeakFlag(uint32_t a_flags) { return ((a_flags >> 9) & 1) != 0; }

	void Release()
	{
		uint32_t f = flags;
		if (static_cast<int32_t>(f & 0x1F) > 9) {
			if (IsWeakFlag(f))
				ReleaseWeak();
			else
				Scaleform_GFx_AS3_Value_ReleaseInternal();
		}
	}

	uint32_t   flags;   // 00
	uint32_t   pad04;   // 04
	WeakProxy* proxy;   // 08
	void*      object;  // 10
	uint64_t   unk18;   // 18
};

class ValueOwner
{
public:
	void Scaleform_GFx_AS3_ReadArgsObject_dtor();
	void Scaleform_GFx_AS3_ReadArgsObjectValue_dtor();

	uint8_t unk000[0x158];
	Value   value;  // 158
};

void ValueOwner::Scaleform_GFx_AS3_ReadArgsObjectValue_dtor()
{
	value.Release();
	Scaleform_GFx_AS3_ReadArgsObject_dtor();
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgsObjectValue_dtor

// @f4 0x14206d4d0
namespace ns_Scaleform_GFx_AS3_TR_ReadArgsObjectValue_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object2
{
    int32_t flags;
    uint8_t pad4[0x4];
    Object3* ref;
    void* field10;
    void* field18;
};

struct Object
{
    uint8_t pad0[0x160];
    Object2 value;
};

struct Object3
{
    int32_t count;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object4* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_TR_ReadArgsObject_dtor(Object*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Object2*, uint32_t);

void Scaleform_GFx_AS3_TR_ReadArgsObjectValue_dtor(Object* apArg1)
{
    Object2* value = (Object2*)((uint8_t*)apArg1 + 0x160);
    int32_t flags = value->flags;
    if ((flags & 0x1f) > 9)
    {
        uint32_t shifted = (uint32_t)flags >> 9;
        if ((shifted & 1) != 0)
        {
            Object3* ref = value->ref;
            if (--ref->count == 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(ref);
            }
            value->flags &= 0xfffffde0;
            value->ref = 0;
            value->field10 = 0;
            value->field18 = 0;
            Scaleform_GFx_AS3_TR_ReadArgsObject_dtor(apArg1);
            return;
        }
        Scaleform_GFx_AS3_Value_ReleaseInternal(value, shifted);
    }
    Scaleform_GFx_AS3_TR_ReadArgsObject_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadArgsObjectValue_dtor

// @f4 0x14206d570
namespace ns_Scaleform_GFx_AS3_TR_ReadMnCtValue_dtor {
// The engine's global memory heap. Only the slot this code calls is known; the others keep placeholder names.
struct MemoryHeap {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct WeakProxy {
    int32_t refCount;
};

// A script value: the low five bits of flags give its kind, bit 9 marks a weak reference.
struct ScriptValue {
    uint32_t flags;
    WeakProxy* weakProxy;
    void* object;
    uint64_t extra;
};

void Scaleform_GFx_AS3_Value_ReleaseInternal(ScriptValue* value);

inline int32_t GetKind(const ScriptValue& value) {
    return value.flags & 0x1F;
}

inline bool IsWeakRef(const ScriptValue& value) {
    return (value.flags >> 9) & 1;
}

struct ValueHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ScriptValue value;
};

// Releases the held value; a weak reference is dropped here and the value reset to undefined.
void Scaleform_GFx_AS3_TR_ReadMnCtValue_dtor(ValueHolder* holder) {
    ScriptValue& value = holder->value;
    if (GetKind(value) > 9) {
        if (IsWeakRef(value)) {
            WeakProxy* proxy = value.weakProxy;
            if (--proxy->refCount == 0) {
                Scaleform_Memory_pGlobalHeap->Free(proxy);
            }
            value.weakProxy = 0;
            value.object = 0;
            value.extra = 0;
            value.flags &= 0xFFFFFDE0;
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadMnCtValue_dtor

// @f4 0x14206d650
namespace ns_Scaleform_GFx_AS3_TR_ReadObject_dtor {
// The global heap; slot 12 frees a block.  src: modding community (Scaleform MemoryHeap)
class MemoryHeap {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// A weak reference's shared proxy.  src: modding community (Scaleform WeakProxy)
struct WeakProxy {
    int32_t refCount;
};

// A script value: kind in the low five bits, weak flag at bit 9.  src: modding community (Scaleform AS3 Value)
struct ScriptValue;

// Releases a counted value's object.  src: reasoned name
void Scaleform_GFx_AS3_Value_ReleaseInternal(ScriptValue* value) throw();

// src: modding community (Scaleform AS3 Value)
struct ScriptValue {
    uint32_t flags;
    char unknown004[4];
    WeakProxy* weakProxy;
    void* first;
    void* second;

    int32_t Kind() const { return flags & 0x1f; }
    bool IsRefCounted() const { return Kind() > 9; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }

    void ReleaseWeakRef()
    {
        WeakProxy* proxy = weakProxy;
        if (--proxy->refCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(proxy);
        weakProxy = 0;
        flags &= 0xfffffde0;
        first = 0;
        second = 0;
    }

    void Release()
    {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

// An object holding a script value at +0x18.  src: reasoned name
struct ValueHolder {
    char unknown000[0x18];
    ScriptValue value;

    void Scaleform_GFx_AS3_TR_ReadObject_dtor();
};

// Releases the held value.
void ValueHolder::Scaleform_GFx_AS3_TR_ReadObject_dtor()
{
    value.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadObject_dtor

// @f4 0x14206d6b0
namespace ns_Scaleform_GFx_AS3_ReadValue_dtor {
// The global heap; slot 12 frees a block.  src: modding community (Scaleform MemoryHeap)
class MemoryHeap {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// A weak reference's shared proxy.  src: modding community (Scaleform WeakProxy)
struct WeakProxy {
    int32_t refCount;
};

// A script value: kind in the low five bits, weak flag at bit 9.  src: modding community (Scaleform AS3 Value)
struct ScriptValue;

// Releases a counted value's object.  src: reasoned name
void Scaleform_GFx_AS3_Value_ReleaseInternal(ScriptValue* value) throw();

// src: modding community (Scaleform AS3 Value)
struct ScriptValue {
    uint32_t flags;
    char unknown004[4];
    WeakProxy* weakProxy;
    void* first;
    void* second;

    int32_t Kind() const { return flags & 0x1f; }
    bool IsRefCounted() const { return Kind() > 9; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }

    void ReleaseWeakRef()
    {
        WeakProxy* proxy = weakProxy;
        if (--proxy->refCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(proxy);
        weakProxy = 0;
        flags &= 0xfffffde0;
        first = 0;
        second = 0;
    }

    void Release()
    {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

// An object holding a script value at +0x10.  src: reasoned name
struct ValueHolder {
    char unknown000[0x10];
    ScriptValue value;

    void Scaleform_GFx_AS3_ReadValue_dtor();
};

// Releases the held value.
void ValueHolder::Scaleform_GFx_AS3_ReadValue_dtor()
{
    value.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ReadValue_dtor

// @f4 0x14206d710
namespace ns_Scaleform_GFx_AS3_TR_ReadValue_dtor {
// The global heap; slot 12 frees a block.  src: modding community (Scaleform MemoryHeap)
class MemoryHeap {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// A weak reference's shared proxy.  src: modding community (Scaleform WeakProxy)
struct WeakProxy {
    int32_t refCount;
};

// A script value: kind in the low five bits, weak flag at bit 9.  src: modding community (Scaleform AS3 Value)
struct ScriptValue;

// Releases a counted value's object.  src: reasoned name
void Scaleform_GFx_AS3_Value_ReleaseInternal(ScriptValue* value) throw();

// src: modding community (Scaleform AS3 Value)
struct ScriptValue {
    uint32_t flags;
    char unknown004[4];
    WeakProxy* weakProxy;
    void* first;
    void* second;

    int32_t Kind() const { return flags & 0x1f; }
    bool IsRefCounted() const { return Kind() > 9; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }

    void ReleaseWeakRef()
    {
        WeakProxy* proxy = weakProxy;
        if (--proxy->refCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(proxy);
        weakProxy = 0;
        flags &= 0xfffffde0;
        first = 0;
        second = 0;
    }

    void Release()
    {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

// An object holding a script value at +0x18.  src: reasoned name
struct ValueHolder {
    char unknown000[0x18];
    ScriptValue value;

    void Scaleform_GFx_AS3_TR_ReadValue_dtor();
};

// Releases the held value.
void ValueHolder::Scaleform_GFx_AS3_TR_ReadValue_dtor()
{
    value.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadValue_dtor

// @f4 0x14206d770
namespace ns_Scaleform_GFx_AS3_ReadValueMn_dtor {
class Allocator
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value
{
    uint32_t flags;         // 0x00
    uint32_t pad04;
    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
    int* shared;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18
};

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

struct Scaleform_GFx_AS3_Multiname_dtor_
{
    ~Scaleform_GFx_AS3_Multiname_dtor_() throw();
    char data[0x30];
};

struct ReadValue
{
    char pad00[0x10];
    Value value;  // 0x10

    ~ReadValue() throw()
    {
        Value* v = &value;
        uint32_t f = v->flags;
        if (Value::Kind(f) > 9)
        {
            if (Value::IsOwned(f))
            {
                int* shared = v->shared;
                if (--*shared == 0)
                    Scaleform_Memory_pGlobalHeap->Free(shared);
                v->shared = 0;
                v->second = 0;
                v->third = 0;
                v->flags &= 0xfffffde0;
            }
            else
            {
                Scaleform_GFx_AS3_Value_ReleaseInternal(v);
            }
        }
    }
};

struct ReadValueMn : public ReadValue
{
    Scaleform_GFx_AS3_Multiname_dtor_ ArgMN;      // 0x30

    ~ReadValueMn() throw();
};

// src: PC_PDB_2019 0x14206d770
ReadValueMn::~ReadValueMn() throw()
{
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_ReadValueMn_dtor

// @f4 0x14206d7e0
namespace ns_Scaleform_GFx_AS3_TR_ReadValueMn_dtor {
struct ValueAllocator;
struct ValueAllocatorDispatch
{
    void* inheritedMethods[12];
    void (*freeValue)(ValueAllocator*, void*);
};

struct ValueAllocator
{
    const ValueAllocatorDispatch* dispatch;
};

extern ValueAllocator* Scaleform_Memory_pGlobalHeap;

struct ScriptValue
{
    int32_t flags;
    int32_t* referenceCount;
    void* payload;
    void* auxiliary;

    void ReleaseReference()
    {
        int32_t* count = referenceCount;
        if (--*count == 0)
        {
            ValueAllocator* allocator = Scaleform_Memory_pGlobalHeap;
            allocator->dispatch->freeValue(allocator, count);
        }
        referenceCount = 0;
        flags &= ~0x21f;
        payload = 0;
        auxiliary = 0;
    }
};

struct DisplayState;
void Scaleform_GFx_AS3_Multiname_dtor(DisplayState* display);
void Scaleform_GFx_AS3_Value_ReleaseInternal(ScriptValue* value);

struct DisplayValue
{
    std::aligned_storage<0x18, 8>::type objectState;
    ScriptValue value;
    void* owner;

    void Scaleform_GFx_AS3_TR_ReadValueMn_dtor();
};

void DisplayValue::Scaleform_GFx_AS3_TR_ReadValueMn_dtor()
{
    Scaleform_GFx_AS3_Multiname_dtor(reinterpret_cast<DisplayState*>(this + 1));
    const int32_t flags = value.flags;
    if ((flags & 0x1f) > 9)
    {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(flags) >> 9) & 1) ? true : false)
            value.ReleaseReference();
        else
            return Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadValueMn_dtor

// @f4 0x14206d850
namespace ns_Scaleform_GFx_AS3_ReadValueMnObject_dtor {
class Allocator
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

struct Value
{
    uint32_t flags;         // 0x00
    uint32_t pad04;
    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
    int* shared;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18

    ~Value() throw()
    {
        uint32_t f = flags;
        if (Kind(f) > 9)
        {
            if (IsOwned(f))
            {
                int* block = shared;
                if (--*block == 0)
                    Scaleform_Memory_pGlobalHeap->Free(block);
                shared = 0;
                second = 0;
                third = 0;
                flags &= 0xfffffde0;
            }
            else
            {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct ReadValueMn
{
    ~ReadValueMn() throw();
    char data[0x60];
};

struct ReadValueMnObject : public ReadValueMn
{
    ~ReadValueMnObject() throw();
    Value ArgObject;      // 0x60
};

// src: PC_PDB_2019 0x14206d850
ReadValueMnObject::~ReadValueMnObject() throw()
{
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_ReadValueMnObject_dtor

// @f4 0x14206d8d0
namespace ns_Scaleform_GFx_AS3_TR_ReadValueMnObject_dtor {
struct Allocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* p);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

struct Shared {
    int32_t flags;
    uint32_t pad1;
    int32_t* refs;
    void* second;
    void* third;

    void Scaleform_GFx_AS3_Value_ReleaseInternal();
};

struct Target {
    uint8_t pad0[0x70];
    Shared shared;

    void Scaleform_GFx_AS3_TR_ReadValueMn_dtor();
    void Scaleform_GFx_AS3_TR_ReadValueMnObject_dtor();
};

void Target::Scaleform_GFx_AS3_TR_ReadValueMnObject_dtor()
{
    Shared* s = &shared;
    if ((s->flags & 0x1f) > 9) {
        bool owned = (bool)(((uint32_t)s->flags >> 9) & 1);
        if (owned) {
            int32_t* p = s->refs;
            if (--*p == 0)
                Scaleform_Memory_pGlobalHeap->Free(p);
            s->flags &= 0xfffffde0;
            s->refs = 0;
            s->second = 0;
            s->third = 0;
            Scaleform_GFx_AS3_TR_ReadValueMn_dtor();
            return;
        }
        s->Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    Scaleform_GFx_AS3_TR_ReadValueMn_dtor();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadValueMnObject_dtor

// @f4 0x14206da10
namespace ns_Scaleform_GFx_AS3_TR_ReadValueObject_dtor {
struct MemoryHeap {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void FreeMem(void* block);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {
namespace AS3 {

void Scaleform_GFx_AS3_Value_ReleaseInternal(void* value);

struct Value {
    int flags;
    int* refCount;
    void* extra0;
    void* extra1;

    bool IsRefCounted() const { return (((unsigned)flags >> 9) & 1) != 0; }

    ~Value() throw()
    {
        if ((flags & 0x1f) > 9) {
            if (IsRefCounted()) {
                int* count = refCount;
                if (--*count == 0)
                    Scaleform_Memory_pGlobalHeap->FreeMem(count);
                flags &= ~0x21f;
                refCount = 0;
                extra0 = 0;
                extra1 = 0;
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

namespace TR {

struct ReadValue {
    void* first;
    void* second;
    void* third;
    Value result;
};

struct ReadValueObject : ReadValue {
    Value ArgObject;
    ~ReadValueObject() throw();
};

// src: PC_PDB_2019 0x14206da10
ReadValueObject::~ReadValueObject() throw() {}

} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadValueObject_dtor

// @f4 0x14206dc90
namespace ns_Scaleform_GFx_AS3_Abc_ScriptTable_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    void** data;
    uint64_t count;
};

extern "C" void Scaleform_GFx_AS3_Abc_ScriptTable_dtor(Cls* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->data[i];
            if (item != nullptr) {
                void* mgr = Scaleform_Memory_pGlobalHeap;
                void* vtbl = *reinterpret_cast<void**>(mgr);
                reinterpret_cast<void(*)(void*, void*)>(reinterpret_cast<void**>(vtbl)[0xc])(mgr, *reinterpret_cast<void**>(item));
                mgr = Scaleform_Memory_pGlobalHeap;
                vtbl = *reinterpret_cast<void**>(mgr);
                reinterpret_cast<void(*)(void*, void*)>(reinterpret_cast<void**>(vtbl)[0xc])(mgr, item);
            }
            ++i;
        } while (i < self->count);
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* vtbl = *reinterpret_cast<void**>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(reinterpret_cast<void**>(vtbl)[0xc])(mgr, self->data);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_ScriptTable_dtor

// @f4 0x14206dd10
namespace ns_Scaleform_Render_ShapeDataFloat_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_6(void* self);
extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_2(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);

struct Cls {
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint8_t unk20[0x48];
    void* ptr68;
};

extern "C" void Scaleform_Render_ShapeDataFloat_dtor(Cls* self)
{
    void* p = self->ptr68;
    if (p != nullptr) {
        void* obj = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(obj, p);
    }
    Scaleform_ArrayDataBase_dtor_AS3_All_6(reinterpret_cast<uint8_t*>(self) + 0x30);
    Scaleform_ArrayDataBase_dtor_AS3_All_2(reinterpret_cast<uint8_t*>(self) + 0x18);
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_Render_ShapeDataFloat_dtor

// @f4 0x14206dd60
namespace ns_Scaleform_GFx_AS3_ShapeObject_dtor {
uint64_t Scaleform_GFx_AS3_AvmDisplayObj_dtor(uint64_t);
uint64_t Scaleform_GFx_DisplayObject_dtor(uint64_t);
uint64_t Scaleform_GFx_Resource_Release(uint64_t);
uint64_t Scaleform_RefCountNTSImpl_Release(uint64_t);

extern unsigned char Scaleform_GFx_AS3_ShapeObject_vftable[];
extern unsigned char Scaleform_GFx_AS3_ShapeObject_vftable_2[];
extern unsigned char Scaleform_GFx_AS3_ShapeObject_vftable_3[];

uint64_t Scaleform_GFx_AS3_ShapeObject_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x6d) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_ShapeObject_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_ShapeObject_vftable_2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x90) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_ShapeObject_vftable_3);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0xd0);
    if (value5 == 0) {
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc8);
        if (value6 == 0) {
            const uint64_t callResult1 = Scaleform_GFx_AS3_AvmDisplayObj_dtor(arg1 + 0x90);
            return Scaleform_GFx_DisplayObject_dtor(arg1);
        }
        const uint64_t callResult1 = Scaleform_GFx_Resource_Release(value6);
        const uint64_t callResult2 = Scaleform_GFx_AS3_AvmDisplayObj_dtor(arg1 + 0x90);
        return Scaleform_GFx_DisplayObject_dtor(arg1);
    }
    const uint64_t callResult1 = Scaleform_RefCountNTSImpl_Release(value5);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc8);
    if (value7 == 0) {
        const uint64_t callResult2 = Scaleform_GFx_AS3_AvmDisplayObj_dtor(arg1 + 0x90);
        return Scaleform_GFx_DisplayObject_dtor(arg1);
    }
    const uint64_t callResult2 = Scaleform_GFx_Resource_Release(value7);
    Scaleform_GFx_AS3_AvmDisplayObj_dtor(arg1 + 0x90);
    return Scaleform_GFx_DisplayObject_dtor(arg1);
}
}   // namespace ns_Scaleform_GFx_AS3_ShapeObject_dtor

// @f4 0x14206dde0
namespace ns_Scaleform_GFx_AS3_SlotInfo_dtor {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    void* unk18;
};

struct RefCounted {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

static inline void DecRef(void* ptr)
{
    RefCounted* rc = static_cast<RefCounted*>(ptr);
    uint32_t v = rc->refCount;
    if ((v & 0x3fffffU) != 0) {
        rc->refCount = v - 1;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ptr);
    }
}

extern "C" void Scaleform_GFx_AS3_SlotInfo_dtor(Cls* self)
{
    void* p18 = self->unk18;
    if (p18 != nullptr) {
        if (reinterpret_cast<uintptr_t>(p18) & 1) {
            self->unk18 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p18) - 1);
        } else {
            DecRef(p18);
        }
    }
    void* p10 = self->unk10;
    if (p10 != nullptr) {
        if (reinterpret_cast<uintptr_t>(p10) & 1) {
            self->unk10 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p10) - 1);
        } else {
            DecRef(p10);
        }
    }
    void* p08 = self->unk08;
    if (p08 != nullptr) {
        if (reinterpret_cast<uintptr_t>(p08) & 1) {
            self->unk08 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p08) - 1);
        } else {
            DecRef(p08);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_dtor

// @f4 0x14206de80
namespace ns_Scaleform_GFx_AS3_Slots_dtor {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x10 and +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    First first;
    char unknown011[0x17];
    Second second;

    void Scaleform_GFx_AS3_Slots_dtor();
};

void Scaleform_HashSetBase_dtor_AS3_All_12(Second* second);
void Scaleform_ArrayDataBase_dtor_AS3_All_5(First* first);

// Tears the members down, last first.
void Owner::Scaleform_GFx_AS3_Slots_dtor()
{
    Scaleform_HashSetBase_dtor_AS3_All_12(&second);
    Scaleform_ArrayDataBase_dtor_AS3_All_5(&first);
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_dtor

// @f4 0x14206dea0
namespace ns_Scaleform_GFx_AS3_Stage_dtor {
extern const void* const Scaleform_GFx_AS3_Stage_vftable[];   // primary vtable
extern const void* const Scaleform_GFx_AS3_Stage_vftable_2[];   // vtable of the second base

// Shared object with a plain (non-atomic) reference count.
struct SharedState
{
    char     pad00[0x18];
    int32_t  refCount;      // 18
};

struct Resource;

void Scaleform_GFx_ASStringNode_ReleaseNode(SharedState* state);
void Scaleform_RefCountNTSImpl_Release(Resource* resource);

struct ResourceHolder;
void Scaleform_GFx_DisplayObjContainer_dtor(ResourceHolder* object);

struct ResourceHolder
{
    const void* const* vtable;          // 000
    uint64_t           unk008;          // 008
    uint64_t           unk010;          // 010
    const void* const* secondVtable;    // 018
    char               pad020[0x110 - 0x20];
    Resource*          first;           // 110
    Resource*          second;          // 118
    SharedState*       state;           // 120

    void Scaleform_GFx_AS3_Stage_dtor();
};

// Destructor body: releases the shared state and both resources, then runs the base destructor.
void ResourceHolder::Scaleform_GFx_AS3_Stage_dtor()
{
    vtable = Scaleform_GFx_AS3_Stage_vftable;
    secondVtable = Scaleform_GFx_AS3_Stage_vftable_2;
    SharedState* shared = state;
    if (--shared->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(shared);
    if (second)
        Scaleform_RefCountNTSImpl_Release(second);
    if (first)
        Scaleform_RefCountNTSImpl_Release(first);
    Scaleform_GFx_DisplayObjContainer_dtor(this);
}
}   // namespace ns_Scaleform_GFx_AS3_Stage_dtor

// @f4 0x14206df00
namespace ns_Scaleform_GFx_AS3_TR_State_dtor {
// A heap object reached through its function table; slot 12 frees a block.
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;

// Destroys the elements in [first, last).
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* first, void* last);

// A heap-allocated range: first, last, end of storage, then the heap it came from.
struct HeapRange {
    void* first;
    void* last;
    void* storageEnd;
    void* heap;
};

struct HeapRangeOwner {
    char header[0x18];
    HeapRange ranges[3];
    void* block;
};

// src: reasoned name (frees the owned block, then destroys and frees each of the three ranges in reverse order)
void HeapRangeOwner_Destroy(HeapRangeOwner* owner)
{
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, owner->block);
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(owner->ranges[2].first, owner->ranges[2].last);
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, owner->ranges[2].first);
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(owner->ranges[1].first, owner->ranges[1].last);
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, owner->ranges[1].first);
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(owner->ranges[0].first, owner->ranges[0].last);
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, owner->ranges[0].first);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_dtor

// @f4 0x14206dff0
namespace ns_Scaleform_GFx_AS3_MovieRoot_StickyVarNode_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Value;

struct Value
{
    int32_t m0; // +0x0
    uint8_t pad4[0x4];
    Object2* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object
{
    void* m0; // +0x0
    Object4* m8; // +0x8
    uint8_t pad10[0x10];
    Value m20; // +0x20
};

struct Object2
{
    unsigned int m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct Object4
{
    uint8_t pad0[0x18];
    unsigned int m18; // +0x18
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_MovieImpl_StickyVarNode_vftable[];
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value*, uint32_t);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_GFx_AS3_MovieRoot_StickyVarNode_dtor(Object* apArg1)
{
    Value* sub = &apArg1->m20;
    int flags = sub->m0;
    if (((int)(0x1f & flags)) > 9)
    {
        if ((1 & ((uint32_t)flags >> 9)) != 0)
        {
            void* __restrict value = sub->m8;
            if (--sub->m8->m0 == 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value);
            }
            sub->m8 = 0;
            sub->m0 &= -0x220;
            sub->m10 = 0;
            sub->m18 = 0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(sub, (uint32_t)flags >> 9);
        }
    }
    Object4* value6 = apArg1->m8;
    apArg1->m0 = Scaleform_GFx_MovieImpl_StickyVarNode_vftable;
    if (--value6->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value6);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_StickyVarNode_dtor

// @f4 0x14206e0b0
namespace ns_Scaleform_Render_StrokeStyleType_dtor {
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
}

void Scaleform_Render_StrokeStyleType_dtor(void* self) {
    void* ptr1 = *(void**)((uint8_t*)self + 0x20);
    if (ptr1 != nullptr) {
        Scaleform_RefCountImpl_Release(ptr1);
    }
    void* ptr2 = *(void**)((uint8_t*)self + 0x18);
    if (ptr2 != nullptr) {
        Scaleform_RefCountImpl_Release(ptr2);
    }
}
}   // namespace ns_Scaleform_Render_StrokeStyleType_dtor

// @f4 0x14206e100
namespace ns_Scaleform_GFx_AS3_Tracer_dtor {
typedef uint64_t vfunc_t(...);

extern uint8_t Scaleform_GFx_AS3_FlashUI_vftable;
extern uint8_t Scaleform_GFx_AS3_Tracer_vftable;
extern int64_t * Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(uint8_t *, uint64_t);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint8_t *);

void Scaleform_GFx_AS3_Tracer_dtor(uint8_t *self)
{
    uint8_t *v1;
    uint8_t *v2;
    uint64_t v3;
    uint8_t *this_00;
    uint8_t *v4;
    uint64_t v5;
    uint64_t *v6;
    int64_t v7;

    v1 = self + 0x108;
    *(uint8_t ***)self = (uint8_t **)(&Scaleform_GFx_AS3_Tracer_vftable);
    v4 = *(uint8_t **)(self + 0x110);
    while (v4 != v1) {
        v2 = *(uint8_t **)(v4 + 8);
        *(uint8_t **)(*(int64_t *)v4 + 8) = v2;
        **(int64_t **)(v4 + 8) = *(int64_t *)v4;
        *(int64_t *)v4 = -1;
        *(int64_t *)(v4 + 8) = -1;
        (*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60)))(Scaleform_Memory_pGlobalHeap);
        v4 = v2;
    }
    *(uint8_t **)v1 = v1;
    *(uint8_t **)(v1 + 8) = v1;
    v3 = *(uint64_t *)(self + 0xf0);
    v5 = 0;
    if (v3 != 0) {
        do {
            v7 = *(int64_t *)(*(int64_t *)(self + 0xe8) + v5 * 8);
            if (v7 != 0) {
                (*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60)))(Scaleform_Memory_pGlobalHeap,*(uint64_t *)(v7 + 0x78));
                Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(*(uint8_t **)(v7 + 0x58),*(uint64_t *)(v7 + 0x60));
                (*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60)))(Scaleform_Memory_pGlobalHeap,*(uint64_t *)(v7 + 0x58));
                Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(*(uint8_t **)(v7 + 0x38),*(uint64_t *)(v7 + 0x40));
                (*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60)))(Scaleform_Memory_pGlobalHeap,*(uint64_t *)(v7 + 0x38));
                Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(*(uint8_t **)(v7 + 0x18),*(uint64_t *)(v7 + 0x20));
                (*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60)))(Scaleform_Memory_pGlobalHeap,*(uint64_t *)(v7 + 0x18));
                (*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60)))(Scaleform_Memory_pGlobalHeap,v7);
            }
            v5 = v5 + 1;
        } while (v5 < v3);
    }
    v7 = *(int64_t *)(self + 0x120);
    v6 = (uint64_t *)(*(int64_t *)(self + 0x118) + (v7 + -1) * 8);
    for (; v7 != 0; v7 = v7 + -1) {
        this_00 = (uint8_t *)*v6;
        if (this_00 != (uint8_t *)0x0) {
            if (((uint64_t)this_00 & 1) != 0) {
                *v6 = (uint64_t)(this_00 + -1);
            }
            else {
                if ((*(uint32_t *)(this_00 + 0x20) & 0x3fffff) != 0) {
                    *(uint32_t *)(this_00 + 0x20) = *(uint32_t *)(this_00 + 0x20) - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this_00);
                }
            }
        }
        v6 = v6 + -1;
    }
    (*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60)))(Scaleform_Memory_pGlobalHeap,*(uint64_t *)(self + 0x118));
    (*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60)))(Scaleform_Memory_pGlobalHeap,*(uint64_t *)(self + 0xe8));
    (*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60)))(Scaleform_Memory_pGlobalHeap,*(uint64_t *)(self + 200));
    (*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60)))(Scaleform_Memory_pGlobalHeap,*(uint64_t *)(self + 0xa8));
    (*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60)))(Scaleform_Memory_pGlobalHeap,*(uint64_t *)(self + 0x88));
    (*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60)))(Scaleform_Memory_pGlobalHeap,*(uint64_t *)(self + 0x68));
    *(uint8_t ***)self = (uint8_t **)(&Scaleform_GFx_AS3_FlashUI_vftable);
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_dtor

// @f4 0x14206e340
namespace ns_Scaleform_GFx_AS3_Abc_TraitTable_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    void** data;
    uint64_t count;
};

struct Vtbl {
    uint8_t unk00[0x60];
    void (*func60)(void* self, void* arg);
};

extern "C" void Scaleform_GFx_AS3_Abc_TraitTable_dtor(Cls* self)
{
    uint64_t i = 0;
    if (self->count > i) {
        do {
            void* rsi = self->data[i];
            if (rsi != nullptr) {
                void* mgr = Scaleform_Memory_pGlobalHeap;
                void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rsi) + 0x18);
                Vtbl* vtbl = *reinterpret_cast<Vtbl**>(mgr);
                vtbl->func60(mgr, arg);
                mgr = Scaleform_Memory_pGlobalHeap;
                vtbl = *reinterpret_cast<Vtbl**>(mgr);
                vtbl->func60(mgr, rsi);
            }
            ++i;
        } while (i < self->count);
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* arg = self->data;
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(mgr);
    vtbl->func60(mgr, arg);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_TraitTable_dtor

// @f4 0x14206e3c0
namespace ns_Scaleform_GFx_AS3_Traits_dtor {
struct GcObject {
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GcObject* object);

struct GcPointer {
    uintptr_t taggedObject;

    void Release()
    {
        const uintptr_t value = taggedObject;
        if (value) {
            if (value & 1) {
                taggedObject = value - 1;
            } else {
                GcObject* object = reinterpret_cast<GcObject*>(value);
                const uint32_t state = object->referenceState;
                if (state & 0x3fffff) {
                    object->referenceState = state - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
                }
            }
        }
    }
};

struct ScaleformHeap {
    const void* const* dispatch;
    void Free(void* memory)
    {
        enum { FreeSlot = 12 };
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[FreeSlot])(this, memory);
    }
};

struct MemberValue;
struct PropertyRecord;
struct PropertyArray {
    PropertyRecord* entries;
    size_t size;
    size_t capacity;
};
struct PropertyTable {
    void* storage;
};
struct MemberOwner {
    void* resource;
    bool ownsResource;
};

void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(MemberValue* values, size_t count);
struct MemberValues {
    MemberValue* values;
    size_t count;
    void Destroy()
    {
        Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(values, count);
    }
};

struct ScriptObject {
    const void* dispatch;
    std::aligned_storage<0x30, 8>::type objectState;
    PropertyArray properties;
    PropertyTable propertyIndex;
    std::aligned_storage<0x30, 8>::type memberState;
    GcPointer objectLink;
    GcPointer ownerLink;
    MemberOwner memberOwner;
    MemberValues members;
};

extern const void* const Scaleform_GFx_AS3_Traits_vftable[];
extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(MemberValue* values, size_t count);
void Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_dtor(MemberOwner* owner);
void Scaleform_HashSetBase_dtor_AS3_All_12(PropertyTable* table);
void Scaleform_ArrayDataBase_dtor_AS3_All_5(PropertyArray* array);
void Scaleform_GFx_AS3_GASRefCountBase_dtor(ScriptObject* object);

void Scaleform_GFx_AS3_Traits_dtor(ScriptObject* object)
{
    object->dispatch = Scaleform_GFx_AS3_Traits_vftable;
    object->members.Destroy();
    Scaleform_Memory_pGlobalHeap->Free(object->members.values);
    Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_dtor(&object->memberOwner);
    object->ownerLink.Release();
    object->objectLink.Release();
    Scaleform_HashSetBase_dtor_AS3_All_12(&object->propertyIndex);
    Scaleform_ArrayDataBase_dtor_AS3_All_5(&object->properties);
    return Scaleform_GFx_AS3_GASRefCountBase_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_dtor

// @f4 0x14206e490
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_dtor {
struct SharedRef
{
    uint8_t unknown000[0x20];
    uint32_t count;
};

struct Holder
{
    uint8_t unknown000[0xc8];
    SharedRef* reference;
};

void Scaleform_GFx_AS3_Traits_dtor(Holder* holder);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(SharedRef* reference);

void Scaleform_GFx_AS3_ClassTraits_Traits_dtor(Holder* holder)
{
    SharedRef* reference = holder->reference;
    if (reference != NULL)
    {
        if (((uintptr_t)reference & 1) != 0)
        {
            holder->reference = (SharedRef*)((uintptr_t)reference - 1);
        }
        else
        {
            uint32_t count = reference->count;
            if ((count & 0x3fffff) != 0)
            {
                reference->count = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(reference);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(holder);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_dtor

// @f4 0x14206e4f0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_dtor {
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_Traits_vftable;
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);

struct Cls {
    void* vtable;
    uint8_t unk08[0xc0];
    void* ref0c8;
};

extern "C" void Scaleform_GFx_AS3_InstanceTraits_Traits_dtor(Cls* self)
{
    self->vtable = &Scaleform_GFx_AS3_InstanceTraits_Traits_vftable;
    void* p = self->ref0c8;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ref0c8 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20);
        if ((count & 0x3fffff) != 0) {
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20) = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_dtor

// @f4 0x14206e550
namespace ns_Scaleform_GFx_AS3_Classes_UDBase_dtor {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 u28;
};

extern char Scaleform_GFx_AS3_Classes_UDBase_vftable[];
void Scaleform_GFx_AS3_Traits_DestructTail(unsigned __int64, Object*);
void Scaleform_GFx_AS3_Class_dtor(Object*);

void Scaleform_GFx_AS3_Classes_UDBase_dtor(Object* apThis)
{
	apThis->p0 = Scaleform_GFx_AS3_Classes_UDBase_vftable;
	Scaleform_GFx_AS3_Traits_DestructTail(apThis->u28 & 0xfffffffffffffffe, apThis);
	Scaleform_GFx_AS3_Class_dtor(apThis);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_UDBase_dtor

// @f4 0x14206e590
namespace ns_Scaleform_GFx_AS3_UserDefinedFunction_dtor {
// An object with a member pointer at +0x48.  src: reasoned name
struct Owner {
    char pad00[0x48];
    void* member;  // +0x48
};

extern "C" void Scaleform_RefCountImpl_Release(void* member);
extern "C" void Scaleform_GFx_AS3_Instances_FunctionBase_dtor(Owner* self);

// Releases the member and then tears down the owner.  src: reasoned name
extern "C" void Scaleform_GFx_AS3_UserDefinedFunction_dtor(Owner* self)
{
    if (self->member != NULL)
        Scaleform_RefCountImpl_Release(self->member);
    Scaleform_GFx_AS3_Instances_FunctionBase_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_UserDefinedFunction_dtor

// @f4 0x14206e5c0
namespace ns_Scaleform_GFx_AS3_VM_dtor {
struct Heap {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *p) throw();
};
extern Heap *Scaleform_Memory_pGlobalHeap;
extern const void *Scaleform_GFx_AS3_VM_vftable[];

extern void Scaleform_GFx_AS3_Value_ReleaseInternal(void *self) throw();

namespace Scaleform {
class AmpStats;
template<class T, int Shift, int PageSize, class Alloc> class ArrayPagedBase {
public:
    void ClearAndRelease() throw();
    ~ArrayPagedBase() throw() { ClearAndRelease(); }
};
template<class T, int Stat> struct AllocatorPagedCC {};
namespace GFx { namespace AS3 { class Value; } }
template<class T> struct ConstructorMov {
    static void DestructArray(T *p, unsigned __int64 count) throw();
};
namespace GFx {
namespace AS3 {

struct StrNode {
    int RefCount;
};

class Value {
public:
    unsigned long Flags;
    void *Bonus;
    void *V1;
    void *V2;
    ~Value() throw() {
        if (static_cast<int>(Flags & 31) > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1) {
                StrNode *node = static_cast<StrNode *>(Bonus);
                if (--node->RefCount == 0)
                    Scaleform_Memory_pGlobalHeap->Free(node);
                Flags &= 0xfffffde0;
                Bonus = 0;
                V1 = 0;
                V2 = 0;
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

template<int Stat> class RefCountBaseGC {
protected:
    virtual ~RefCountBaseGC();
private:
    uintptr_t pRCCRaw;
    const RefCountBaseGC *pNext, *pPrev;
    mutable unsigned long RefCount;
    void ReleaseInternal() const throw();
public:
    void Release() const throw() {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
};


template<class T> class SPtr {
public:
    T *pObject;
    ~SPtr() throw() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T *>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};
class ASRefCountCollector {
public:
    void ForceCollect(AmpStats *stats, unsigned int flags) throw();
};
class CallFrame {
public:
    ~CallFrame() throw();
    char state[0x88];
};
class ValueStack {
public:
    ~ValueStack() throw();
    void *a, *b, *c, *d;
};
class ValueRegisterFile {
public:
    ~ValueRegisterFile() throw();
    void *a, *b, *c, *d, *e;
};
struct ScopeArray {
    Value *Data;
    unsigned __int64 Size;
    void *unk10;
    void *unk18;
    ~ScopeArray() throw() {
        Scaleform::ConstructorMov<Value>::DestructArray(Data, Size);
        Scaleform_Memory_pGlobalHeap->Free(Data);
    }
};
struct GlobalArray {
    void *Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    ~GlobalArray() throw() { Scaleform_Memory_pGlobalHeap->Free(Data); }
};
struct CallStackPaged : ArrayPagedBase<CallFrame, 6, 64, AllocatorPagedCC<CallFrame, 329> > {
    void *a, *b, *c, *d, *e;
    CallFrame Top;
};
struct GCGuard {
    ASRefCountCollector *pCollector;
    ~GCGuard() throw() { pCollector->ForceCollect(0, 1); }
};
struct WeakArray {
    void *Data;
    ~WeakArray() throw() { Scaleform_Memory_pGlobalHeap->Free(Data); }
};
typedef SPtr<RefCountBaseGC<328> > GP;
class VM {
public:
    ~VM() throw();
    const void *const *vtable;
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    void *StringManagerRef;
    GCGuard GC;
    void *UI;
    int InInitializer;
    void *MHeap;
    GP XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ScopeArray ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    GlobalArray GlobalObjects;
    CallStackPaged CallStack;
    GP SystemDomain, CurrentDomain, PublicNamespace, AS3Namespace, VectorNamespace, ProxyNamespace, XMLNamespace;
    GP TraitsClassClass, TraitsObject, TraitsNamespace, TraitsFunction, TraitsBoolean, TraitsNumber, TraitsInt, TraitsUint;
    GP TraitsString, TraitsArray, TraitsQName, TraitsCatch, TraitsVector, TraitsVector_int, TraitsVector_uint, TraitsVector_Number;
    GP TraitsVector_String, TraitsApplicationDomain, TraitsDomain, TraitsNull, TraitsVoid, NoFunctionTraits, DefXMLNamespace;
    GP TraitaGlobalObject, GlobalObject;
    Value GlobalObjectValue;
    WeakArray VMAbcFilesWeak;
    void UnregisterAllAbcFiles() throw();
};

// src: PC_PDB_2019 0x14206e5c0
VM::~VM() throw()
{
    vtable = Scaleform_GFx_AS3_VM_vftable;
    InDestructor = true;
    UnregisterAllAbcFiles();
}
} } }
}   // namespace ns_Scaleform_GFx_AS3_VM_dtor

// @f4 0x14206ed80
namespace ns_Scaleform_GFx_AS3_VMAbcFile_dtor {
struct Object;

struct Membera0_Object
{
	char data[0x8];
};

struct Membera8_Object
{
	char data[0x8];
};

struct Memberb0_Object
{
	char data[0x18];
};

struct Memberc8_Object
{
	char data[0x8];
};

struct Memberd0_Object
{
	char data[0x8];
};

struct Object
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 u28;
	char pad30[0x68];
	unsigned __int64 u98;
	Membera0_Object ka0;
	Membera8_Object ka8;
	Memberb0_Object kb0;
	Memberc8_Object kc8;
	Memberd0_Object kd0;
};

extern char Scaleform_GFx_AS3_VMAbcFile_vftable[];
void Scaleform_GFx_AS3_VM_RemoveVMAbcFileWeak(unsigned __int64, Object*);
void Scaleform_ArrayDataBase_dtor_AS3_All_3(void*);
void Scaleform_HashSetBase_dtor_AS3_All_4(void*);
void Scaleform_ArrayDataBase_dtor_AS3_All_15(void*);
void Scaleform_HashSetBase_dtor_AS3_All_18(void*);
void Scaleform_HashSetBase_dtor_AS3_All_17(void*);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_GFx_AS3_VMFile_dtor(Object*);

void Scaleform_GFx_AS3_VMAbcFile_dtor(Object* apThis)
{
	apThis->p0 = Scaleform_GFx_AS3_VMAbcFile_vftable;
	Scaleform_GFx_AS3_VM_RemoveVMAbcFileWeak(apThis->u28, apThis);
	Scaleform_ArrayDataBase_dtor_AS3_All_3(&apThis->kd0);
	Scaleform_HashSetBase_dtor_AS3_All_4(&apThis->kc8);
	Scaleform_ArrayDataBase_dtor_AS3_All_15(&apThis->kb0);
	Scaleform_HashSetBase_dtor_AS3_All_18(&apThis->ka8);
	Scaleform_HashSetBase_dtor_AS3_All_17(&apThis->ka0);
	unsigned __int64 v0 = apThis->u98;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	Scaleform_GFx_AS3_VMFile_dtor(apThis);
}
}   // namespace ns_Scaleform_GFx_AS3_VMAbcFile_dtor

// @f4 0x14206ee00
namespace ns_Scaleform_GFx_AS3_VMAppDomain_dtor {
extern const unsigned char Scaleform_GFx_AS3_VMAppDomain_vftable[];

void Scaleform_ArrayDataBase_dtor_AS3_All_16(__int64);
__int64 Scaleform_GFx_AS3_GASRefCountBase_dtor(__int64);
void Scaleform_HashSetBase_dtor_AS3_All_10(__int64);
void Scaleform_HashSetBase_Clear_AS3_All_6(__int64);

// VMAppDomain // src: PDB 1.10.155
struct VMAppDomain {
    void** vftable;
    char reserved[0x28];
    char classTraitsSet[0x10];
    char childDomains[0x08];
};

__int64 Scaleform_GFx_AS3_VMAppDomain_dtor(VMAppDomain* self)
{
    self->vftable = (void**)&Scaleform_GFx_AS3_VMAppDomain_vftable;
    Scaleform_ArrayDataBase_dtor_AS3_All_16((__int64)(char*)self->childDomains);
    Scaleform_HashSetBase_Clear_AS3_All_6((__int64)(char*)self->classTraitsSet);
    Scaleform_HashSetBase_dtor_AS3_All_10((__int64)(char*)self->classTraitsSet);
    return Scaleform_GFx_AS3_GASRefCountBase_dtor((__int64)self);
}
}   // namespace ns_Scaleform_GFx_AS3_VMAppDomain_dtor

// @f4 0x14206ee50
namespace ns_Scaleform_GFx_AS3_VMFile_dtor {
extern "C" void Scaleform_HashSetBase_dtor_AS3_All_16(void* self);
extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_13(void* self);
extern "C" void Scaleform_HashSetBase_dtor_AS3_All_15(void* self);
extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_9(void* self);
extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_12(void* self);
extern "C" void Scaleform_HashSetBase_Clear_AS3_All_5(void* self);
extern "C" void Scaleform_HashSetBase_dtor_AS3_All_9(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void Scaleform_GFx_AS3_GASRefCountBase_dtor(void* self);
extern "C" float Scaleform_GFx_AS3_VMFile_vftable;

struct Cls {
    uint8_t unk00[0x30];
    void* unk30;
    uint8_t unk38[0x38];
    uint8_t unk70[0x20];
};

extern "C" void Scaleform_GFx_AS3_VMFile_dtor(Cls* self)
{
    *reinterpret_cast<float**>(self) = &Scaleform_GFx_AS3_VMFile_vftable;
    Scaleform_HashSetBase_dtor_AS3_All_16(reinterpret_cast<uint8_t*>(self) + 0x90);
    Scaleform_ArrayDataBase_dtor_AS3_All_13(reinterpret_cast<uint8_t*>(self) + 0x78);
    Scaleform_HashSetBase_dtor_AS3_All_15(reinterpret_cast<uint8_t*>(self) + 0x70);
    Scaleform_ArrayDataBase_dtor_AS3_All_9(reinterpret_cast<uint8_t*>(self) + 0x58);
    Scaleform_ArrayDataBase_dtor_AS3_All_12(reinterpret_cast<uint8_t*>(self) + 0x40);
    Scaleform_HashSetBase_Clear_AS3_All_5(reinterpret_cast<uint8_t*>(self) + 0x38);
    Scaleform_HashSetBase_dtor_AS3_All_9(reinterpret_cast<uint8_t*>(self) + 0x38);
    void* p = self->unk30;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->unk30 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
            Scaleform_GFx_AS3_GASRefCountBase_dtor(self);
            return;
        }
        uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20);
        if ((v & 0x3fffff) != 0) {
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20) = v - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_GASRefCountBase_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_VMFile_dtor

// @f4 0x14206ef00
namespace ns_Scaleform_GFx_AS3_VTable_dtor {
struct Object;
class Type;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(unsigned __int64);
};

extern Type* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(unsigned __int64, unsigned __int64);

void Scaleform_GFx_AS3_VTable_dtor(Object* apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis->u8, apThis->u10);
	Scaleform_Memory_pGlobalHeap->V12(apThis->u8);
}
}   // namespace ns_Scaleform_GFx_AS3_VTable_dtor

// @f4 0x14206ef30
namespace ns_Scaleform_GFx_AS3_Value_dtor {
// The heap the script values take their memory from; its thirteenth virtual function frees a block.
class MemoryHeap {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void Slot05() throw();
    virtual void Slot06() throw();
    virtual void Slot07() throw();
    virtual void Slot08() throw();
    virtual void Slot09() throw();
    virtual void Slot10() throw();
    virtual void Slot11() throw();
    virtual void Free(void* memory) throw();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// What a weakly held value points at: a count of holders comes first.
struct WeakProxy {
    int32_t refCount;
};

class ScriptValue;
void Scaleform_GFx_AS3_Value_ReleaseInternal(ScriptValue* value) throw();

// A value of the user-interface script machine: flags (the kind in the low five bits, bit 9 for weak
// references), a weak proxy and two words of content.
class ScriptValue {
public:
    int32_t GetKind() const throw() { return kind; }
    bool IsWeakRef() const throw() { return weakRef; }

    void Scaleform_GFx_AS3_Value_dtor() throw();

    uint32_t kind : 5;
    uint32_t unk5 : 4;
    uint32_t weakRef : 1;
    uint32_t unk10 : 22;
    WeakProxy* weakProxy;
    uint64_t content0;
    uint64_t content1;
};

// Lets go of what the value holds. Simple kinds hold nothing; a weak reference drops its proxy and becomes
// undefined; everything else goes through the general release.
void ScriptValue::Scaleform_GFx_AS3_Value_dtor() throw()
{
    if (GetKind() > 9) {
        if (IsWeakRef()) {
            WeakProxy* proxy = weakProxy;
            if (--proxy->refCount == 0) {
                Scaleform_Memory_pGlobalHeap->Free(proxy);
            }
            weakProxy = 0;
            content0 = 0;
            content1 = 0;
            weakRef = 0;
            kind = 0;
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_dtor

// @f4 0x14206ef90
namespace ns_Scaleform_GFx_AS3_ValueRegisterFile_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct Object2
{
    unsigned int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

struct Object3
{
    uint16_t m0;
    uint8_t pad2[0x6];
    Object2* m8;
    uint8_t pad10[0x8];
    Object2* m18;
    Object2* m20;
};

struct Object4
{
    uint8_t pad0[0x10];
    Object2* m10;
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

void Scaleform_GFx_AS3_ValueRegisterFile_dtor(Object3* apThis)
{
    while (apThis->m20 != 0)
    {
        Object4* reserved = (Object4*)apThis->m20;
        apThis->m20 = reserved->m10;
        Scaleform_Memory_pGlobalHeap->vf12(reserved);
    }

    uint16_t i = 0;
    if (i < (&apThis->m0)[0])
    {
        do
        {
            Object2* value = (Object2*)((uint8_t*)apThis->m8 + ((uint64_t)(uint32_t)i << 5));
            unsigned int flags = value->m0;
            if ((int)(flags & 0x1f) > 9)
            {
                if (((uint8_t)(flags >> 9) & 1) != 0)
                {
                    void* ref = value->m8;
                    if (--(*(int*)ref) == 0)
                    {
                        Scaleform_Memory_pGlobalHeap->vf12(ref);
                    }
                    (&value->m0)[0] &= 0xfffffde0;
                    (&value->m8)[0] = 0;
                    (&value->m10)[0] = 0;
                    (&value->m18)[0] = 0;
                }
                else
                {
                    Scaleform_GFx_AS3_Value_ReleaseInternal(value);
                }
            }
            ++i;
        } while (i < (&apThis->m0)[0]);
    }

    Object2* currentPage = apThis->m18;
    if (currentPage != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(currentPage);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ValueRegisterFile_dtor

// @f4 0x14206f070
namespace ns_Scaleform_GFx_AS3_ValueStack_dtor {
// One pooled allocation slot: flags, a refcounted object and three links.
// src: reasoned name
struct PoolSlot {
    uint32_t flags;    // +0x00
    uint32_t pad04;
    void* reference;   // +0x08
    void* field10;     // +0x10
    PoolSlot* next;    // +0x18
};

// One page of pooled slots.  src: reasoned name
struct PoolPage {
    char pad00[8];
    void* field08;     // +0x08
    char* cursor;      // +0x10
    char pad18[8];
    PoolPage* next;    // +0x20
};

// The pool owner.  src: reasoned name
struct Pool {
    char* cursor;      // +0x00
    void* field08;     // +0x08
    PoolPage* page;    // +0x10
    PoolSlot* slots;   // +0x18
};

// The allocator singleton whose virtual slot 0x60 frees a block.
// src: reasoned name
extern "C" void* Scaleform_Memory_pGlobalHeap;

// Releases one slot in place.  src: reasoned name
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(PoolSlot* slot);

// Releases every pending slot and every page of the pool.  src: reasoned name
void Scaleform_GFx_AS3_ValueStack_dtor(Pool* self)
{
    while (self->slots != NULL)
    {
        PoolSlot* slot = self->slots;
        self->slots = slot->next;

        void** allocator = static_cast<void**>(Scaleform_Memory_pGlobalHeap);
        void** vtable = *reinterpret_cast<void***>(allocator);
        typedef void (*FreeBlock)(void*, void*);
        FreeBlock release = reinterpret_cast<FreeBlock>(vtable[0x60 / 8]);
        release(allocator, slot);
    }

    while (self->page != NULL)
    {
        while (self->cursor >= reinterpret_cast<char*>(self->page) + 0x28)
        {
            PoolSlot* slot = reinterpret_cast<PoolSlot*>(self->cursor);
            uint32_t flags = slot->flags;
            int kind = flags & 0x1F;
            if (kind > 9)
            {
                uint8_t shared = static_cast<uint8_t>(flags >> 9);
                if ((shared & 1) != 0)
                {
                    long* reference = static_cast<long*>(slot->reference);
                    if (--*reference == 0)
                    {
                        void** allocator = static_cast<void**>(Scaleform_Memory_pGlobalHeap);
                        void** vtable = *reinterpret_cast<void***>(allocator);
                        typedef void (*FreeBlock)(void*, void*);
                        FreeBlock release = reinterpret_cast<FreeBlock>(vtable[0x60 / 8]);
                        release(allocator, reference);
                    }

                    slot->flags &= 0xFFFFFDE0;
                    slot->reference = NULL;
                    slot->field10 = NULL;
                    slot->next = NULL;
                }
                else
                {
                    Scaleform_GFx_AS3_Value_ReleaseInternal(slot);
                }
            }

            self->cursor -= 0x20;
        }

        PoolPage* page = self->page;
        self->page = page->next;
        if (self->page != NULL)
        {
            self->cursor = self->page->cursor;
            self->field08 = self->page->field08;
        }

        void** allocator = static_cast<void**>(Scaleform_Memory_pGlobalHeap);
        void** vtable = *reinterpret_cast<void***>(allocator);
        typedef void (*FreeBlock)(void*, void*);
        FreeBlock release = reinterpret_cast<FreeBlock>(vtable[0x60 / 8]);
        release(allocator, page);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ValueStack_dtor

// @f4 0x14206f180
namespace ns_Scaleform_GFx_MovieImpl_WideStringStorage_dtor {
// The object's virtual table.  src: reasoned name
extern "C" char Scaleform_GFx_MovieImpl_WideStringStorage_vftable[];

// Releases the reference-counted object.  src: reasoned name
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* aObject);

// Destroys the base object.  src: reasoned name
extern "C" void Scaleform_RefCountImplCore_dtor(void* aSelf);

// The reference-counted object.  src: reasoned name
struct RefObject
{
    char pad000[0x18];
    int m_iRefCount;  // 0x18
};

// The object being destroyed.  src: reasoned name
struct Self
{
    void* m_pVtbl;       // 0x00
    char pad008[0x08];
    RefObject* m_p10;    // 0x10
};

// Destroys the object and releases its reference.
// src: reasoned name
void Scaleform_GFx_MovieImpl_WideStringStorage_dtor(Self* self)
{
    self->m_pVtbl = Scaleform_GFx_MovieImpl_WideStringStorage_vftable;
    RefObject* ref = self->m_p10;
    if (--ref->m_iRefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(ref);
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_WideStringStorage_dtor

// @f4 0x14206f1c0
namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_dtor {
uint64_t Scaleform_GFx_AS3_GASRefCountBase_dtor(uint64_t);
uint64_t Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

extern unsigned char Scaleform_GFx_AS3_XMLSupportImpl_vftable[];
extern unsigned char Scaleform_GFx_AS3_XMLSupport_vftable[];

struct ObservedLayout1 {
    uint64_t field0;
    uint8_t unknown8[48];
    uint64_t field38;
    uint64_t field40;
};

uint64_t Scaleform_GFx_AS3_XMLSupportImpl_dtor(ObservedLayout1* typed1)
{
    typed1->field0 = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_XMLSupportImpl_vftable);
    const uint64_t value191 = typed1->field40;
    if (!(value191 == 0)) {
        if (!((static_cast<uint8_t>(value191) & 1) == 0)) {
            typed1->field40 = value191 - 0x1;
        } else {
            const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value191 + 0x20);
            if (!((value431 & 0x3fffff) == 0)) {
                *reinterpret_cast<uint32_t*>(value191 + 0x20) = (value431 - 1);
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value191);
            }
        }
    }
    const uint64_t value631 = typed1->field38;
    if (!(value631 == 0)) {
        if (!((static_cast<uint8_t>(value631) & 1) == 0)) {
            typed1->field38 = value631 - 0x1;
        } else {
            const uint32_t value871 = *reinterpret_cast<const uint32_t*>(value631 + 0x20);
            if (!((value871 & 0x3fffff) == 0)) {
                *reinterpret_cast<uint32_t*>(value631 + 0x20) = (value871 - 1);
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value631);
            }
        }
    }
    typed1->field0 = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_XMLSupport_vftable);
    return Scaleform_GFx_AS3_GASRefCountBase_dtor(reinterpret_cast<uintptr_t>(typed1));
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_dtor

// @f4 0x14206f250
namespace ns_Scaleform_ArrayBase_operator_new_AS3_All {
struct UnknownClass
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070(uint64_t source, uint64_t object, int* value);
};

extern UnknownClass* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_operator_new_AS3_All(uint64_t object, uint64_t source)
{
    int value = 2;
    Scaleform_Memory_pGlobalHeap->unknown070(source, object, &value);
}
}   // namespace ns_Scaleform_ArrayBase_operator_new_AS3_All

// @f4 0x14206f2e0
namespace ns_Scaleform_ArrayBase_operator_new_AS3_All_2 {
struct UnknownClass
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070(uint64_t source, uint64_t object, int* value);
};

extern UnknownClass* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_operator_new_AS3_All_2(uint64_t object, uint64_t source)
{
    int value = 2;
    Scaleform_Memory_pGlobalHeap->unknown070(source, object, &value);
}
}   // namespace ns_Scaleform_ArrayBase_operator_new_AS3_All_2

// @f4 0x14206f510
namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountNTSImpl_74_operator_new {
struct Registry {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void* unk70(void* second, void* first, const uint32_t* type);
};

extern Registry* Scaleform_Memory_pGlobalHeap;

// Scaleform_RefCountBaseStatImpl_Scaleform_RefCountNTSImpl_74_operator_new: registers its two arguments with the registry under type 0x4a.  src: reasoned name (placeholder kept)
void* Scaleform_RefCountBaseStatImpl_Scaleform_RefCountNTSImpl_74_operator_new(void* first, void* second)
{
    uint32_t type = 0x4a;
    return Scaleform_Memory_pGlobalHeap->unk70(second, first, &type);
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountNTSImpl_74_operator_new

// @f4 0x14206f570
namespace ns_Scaleform_GFx_DisplayObjectBase_operator_new {
struct Registry {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void* unk70(void* second, void* first, const uint32_t* type);
};

extern Registry* Scaleform_Memory_pGlobalHeap;

// Scaleform_GFx_DisplayObjectBase_operator_new: registers its two arguments with the registry under type 0x142.  src: reasoned name (placeholder kept)
void* Scaleform_GFx_DisplayObjectBase_operator_new(void* first, void* second)
{
    uint32_t type = 0x142;
    return Scaleform_Memory_pGlobalHeap->unk70(second, first, &type);
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_operator_new

// @f4 0x14206f910
namespace ns_Scaleform_AutoPtr_operator_assign_AS3_All {
extern "C" void* Scaleform_Memory_pGlobalHeap;

typedef void (*FUN_VTABLE_FUNC)(void*, void*);

struct Scaleform_AutoPtr_operator_assign_AS3_All_Struct
{
    void* unk00;
    uint8_t unk08;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
};

extern "C" Scaleform_AutoPtr_operator_assign_AS3_All_Struct* Scaleform_AutoPtr_operator_assign_AS3_All(Scaleform_AutoPtr_operator_assign_AS3_All_Struct* self, void* param_rdx)
{
    void* rsi = self->unk00;
    void* rdi = param_rdx;
    if (rsi != rdi) {
        if (rsi != nullptr && self->unk08 != 0) {
            self->unk08 = 0;
            void* obj = Scaleform_Memory_pGlobalHeap;
            void* vtable = *reinterpret_cast<void**>(obj);
            FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x60));
            func(obj, *reinterpret_cast<void**>(rsi));
            void* obj2 = Scaleform_Memory_pGlobalHeap;
            void* vtable2 = *reinterpret_cast<void**>(obj2);
            FUN_VTABLE_FUNC func2 = reinterpret_cast<FUN_VTABLE_FUNC>(
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable2) + 0x60));
            func2(obj2, rsi);
        }
        self->unk00 = rdi;
    }
    self->unk08 = (rdi != nullptr) ? 1 : 0;
    return self;
}
}   // namespace ns_Scaleform_AutoPtr_operator_assign_AS3_All

// @f4 0x14206f980
namespace ns_Scaleform_AutoPtr_operator_assign_AS3_All_2 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

typedef void (*FUN_VTABLE_FUNC)(void*, void*);

struct Scaleform_AutoPtr_operator_assign_AS3_All_Struct
{
    void* unk00;
    uint8_t unk08;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
};

extern "C" Scaleform_AutoPtr_operator_assign_AS3_All_Struct* Scaleform_AutoPtr_operator_assign_AS3_All_2(Scaleform_AutoPtr_operator_assign_AS3_All_Struct* self, void* param_rdx)
{
    void* rsi = self->unk00;
    void* rdi = param_rdx;
    if (rsi != rdi) {
        if (rsi != nullptr && self->unk08 != 0) {
            self->unk08 = 0;
            void* obj = Scaleform_Memory_pGlobalHeap;
            void* vtable = *reinterpret_cast<void**>(obj);
            FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x60));
            func(obj, *reinterpret_cast<void**>(rsi));
            void* obj2 = Scaleform_Memory_pGlobalHeap;
            void* vtable2 = *reinterpret_cast<void**>(obj2);
            FUN_VTABLE_FUNC func2 = reinterpret_cast<FUN_VTABLE_FUNC>(
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable2) + 0x60));
            func2(obj2, rsi);
        }
        self->unk00 = rdi;
    }
    self->unk08 = (rdi != nullptr) ? 1 : 0;
    return self;
}
}   // namespace ns_Scaleform_AutoPtr_operator_assign_AS3_All_2

// @f4 0x14206f9f0
namespace ns_Scaleform_AutoPtr_operator_assign_AS3_All_3 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

typedef void (*FUN_VTABLE_FUNC)(void*, void*);

struct Scaleform_AutoPtr_operator_assign_AS3_All_Struct
{
    void* unk00;
    uint8_t unk08;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
};

extern "C" Scaleform_AutoPtr_operator_assign_AS3_All_Struct* Scaleform_AutoPtr_operator_assign_AS3_All_3(Scaleform_AutoPtr_operator_assign_AS3_All_Struct* self, void* param_rdx)
{
    void* rsi = self->unk00;
    void* rdi = param_rdx;
    if (rsi != rdi) {
        if (rsi != nullptr && self->unk08 != 0) {
            self->unk08 = 0;
            void* obj = Scaleform_Memory_pGlobalHeap;
            void* vtable = *reinterpret_cast<void**>(obj);
            FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x60));
            func(obj, *reinterpret_cast<void**>(rsi));
            void* obj2 = Scaleform_Memory_pGlobalHeap;
            void* vtable2 = *reinterpret_cast<void**>(obj2);
            FUN_VTABLE_FUNC func2 = reinterpret_cast<FUN_VTABLE_FUNC>(
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable2) + 0x60));
            func2(obj2, rsi);
        }
        self->unk00 = rdi;
    }
    self->unk08 = (rdi != nullptr) ? 1 : 0;
    return self;
}
}   // namespace ns_Scaleform_AutoPtr_operator_assign_AS3_All_3

// @f4 0x14206fa60
namespace ns_Scaleform_AutoPtr_operator_assign_AS3_All_4 {
extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_17(void* ptr);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    void* ptr;
    uint8_t flag;
};

extern "C" Cls* Scaleform_AutoPtr_operator_assign_AS3_All_4(Cls* self, Cls* other)
{
    if (self != other) {
        uint8_t bpl = other->flag;
        void* rsi = other->ptr;
        other->flag = 0;
        void* rdi = self->ptr;
        if (rdi != rsi) {
            if (rdi != nullptr && self->flag != 0) {
                self->flag = 0;
                Scaleform_ArrayDataBase_dtor_AS3_All_17(rdi);
                void* rcx = Scaleform_Memory_pGlobalHeap;
                void** vtbl = *static_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(rcx, rdi);
            }
            self->ptr = rsi;
        }
        self->flag = bpl;
    }
    return self;
}
}   // namespace ns_Scaleform_AutoPtr_operator_assign_AS3_All_4

// @f4 0x14206fae0
namespace ns_Scaleform_AutoPtr_operator_assign_Scaleform_ArrayPOD_u_char_2_Scaleform_ArrayDefaultPolicy {
class DispatchInterface_4e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_3e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_AutoPtr_operator_assign_Scaleform_ArrayPOD_u_char_2_Scaleform_ArrayDefaultPolicy(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value151 == arg2)) {
        if (!(value151 == 0)) {
            const uint8_t value341 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
            if (!(value341 == 0)) {
                *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value151);
                if (!(value441 == 0)) {
                    const uint64_t value521 = Scaleform_Memory_pGlobalHeap;
                    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value521);
                    reinterpret_cast<DispatchInterface_3e*>(value521)->Invoke(value441);
                }
                const uint64_t value651 = Scaleform_Memory_pGlobalHeap;
                const uint64_t value751 = *reinterpret_cast<const uint64_t*>(value651);
                reinterpret_cast<DispatchInterface_4e*>(value651)->Invoke(value151);
            }
        }
        *reinterpret_cast<uint64_t*>(arg1) = arg2;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(arg2 != 0);
    return arg1;
}
}   // namespace ns_Scaleform_AutoPtr_operator_assign_Scaleform_ArrayPOD_u_char_2_Scaleform_ArrayDefaultPolicy

// @f4 0x14206fb50
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_ASVM_operator_assign {
// AutoPtr<Scaleform::GFx::AS3::ASVM>::operator=  // src: PDB 1.10.155
// Assigns a raw pointer, releasing the previous object when this AutoPtr owns it.

class ASVM {
public:
    virtual ~ASVM();
};

struct AutoPtrASVM {
    ASVM* pObject;
    bool Owner;

    AutoPtrASVM& operator=(ASVM* p);
};

AutoPtrASVM& AutoPtrASVM::operator=(ASVM* p)
{
    ASVM* pOld = pObject;
    if (pOld != p)
    {
        if (pOld != nullptr && Owner)
        {
            Owner = false;
            delete pOld;
        }
        pObject = p;
    }
    Owner = p != nullptr;
    return *this;
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_ASVM_operator_assign

// @f4 0x14206fba0
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_operator_assign {
uint64_t Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(uint64_t, uint64_t);
class DispatchInterface_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_57 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_operator_assign(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value151 == arg2)) {
        if (!(value151 == 0)) {
            const uint8_t value341 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
            if (!(value341 == 0)) {
                *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value151 + 0x10);
                const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value151 + 0x8);
                Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(value481, value441);
                const uint64_t value571 = Scaleform_Memory_pGlobalHeap;
                const uint64_t value641 = *reinterpret_cast<const uint64_t*>(value151 + 0x8);
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value571);
                reinterpret_cast<DispatchInterface_47*>(value571)->Invoke(value641);
                const uint64_t value741 = Scaleform_Memory_pGlobalHeap;
                const uint64_t value841 = *reinterpret_cast<const uint64_t*>(value741);
                reinterpret_cast<DispatchInterface_57*>(value741)->Invoke(value151);
            }
        }
        *reinterpret_cast<uint64_t*>(arg1) = arg2;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(arg2 != 0);
    return arg1;
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_operator_assign

// @f4 0x14206fc20
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_operator_assign_AS3_All {
void Scaleform_Render_TreeNode_NodeData_operator_assign(void* apThis);

void* Scaleform_Render_ContextImpl_ContextData_ImplMixin_operator_assign_AS3_All(void* apThis)
{
	Scaleform_Render_TreeNode_NodeData_operator_assign(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_operator_assign_AS3_All

// @f4 0x14206fc60
namespace ns_Scaleform_HashNode_operator_assign_AS3_All {
void Scaleform_AutoPtr_operator_assign_AS3_All_4(void* apThis, void* apOther);

char* Scaleform_HashNode_operator_assign_AS3_All(char* apThis, char* apOther)
{
	*reinterpret_cast<int*>(apThis) = *reinterpret_cast<int*>(apOther);
	Scaleform_AutoPtr_operator_assign_AS3_All_4(apThis + 8, apOther + 8);
	return apThis;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All

// @f4 0x14206fcb0
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_2 {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);

struct Ref {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;
};

struct Obj {
    uint32_t unk00;
    Ref* ref;
};

extern "C" Obj* Scaleform_HashNode_operator_assign_AS3_All_2(Obj* self, Obj* other)
{
    self->unk00 = other->unk00;
    Ref** src = &other->ref;
    Ref** dst = &self->ref;
    if (src != dst) {
        Ref* s = *src;
        if (s != nullptr) {
            s->flags = (s->flags + 1) & 0x8fbfffff;
        }
        Ref* d = *dst;
        if (d != nullptr) {
            if ((reinterpret_cast<uintptr_t>(d) & 1) != 0) {
                *dst = reinterpret_cast<Ref*>(reinterpret_cast<uintptr_t>(d) - 1);
            } else {
                uint32_t f = d->flags;
                if ((f & 0x3fffff) != 0) {
                    d->flags = f - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(d);
                }
            }
        }
        *dst = *src;
    }
    return self;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_2

// @f4 0x14206fd30
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_3 {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();

void Scaleform_HashNode_operator_assign_AS3_All_3(uint32_t *argument1,uint64_t *argument2)

{

  uint64_t *destination1;

  uint64_t *value2;

  uint64_t value3;

  destination1 = (uint64_t *)(argument1 + 2);

  *argument1 = *(uint32_t *)*argument2;

  value2 = (uint64_t *)argument2[1];

  if (value2 != destination1) {

    value3 = *value2;

    if (value3 != 0) {

      *(uint32_t *)(value3 + 0x20) = *(int *)(value3 + 0x20) + 1U & 0x8fbfffff;

    }

    value3 = *destination1;

    if (value3 != 0) {

      if ((value3 & 1) != 0) {

        *destination1 = value3 - 1;

        *destination1 = *value2;

        return;

      }

      if ((*(uint32_t *)(value3 + 0x20) & 0x3fffff) != 0) {

        *(uint32_t *)(value3 + 0x20) = *(uint32_t *)(value3 + 0x20) - 1;

        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();

      }

    }

    *destination1 = *value2;

  }

  return;

}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_3

// @f4 0x14206fdf0
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_4 {
extern "C" void Scaleform_GFx_Resource_AddRef(void* p);
extern "C" void Scaleform_GFx_Resource_Release(void* p);

struct Cls {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" Cls* Scaleform_HashNode_operator_assign_AS3_All_4(Cls* self, Cls* src)
{
    self->unk00 = src->unk00;
    if (src->unk08 != nullptr) {
        Scaleform_GFx_Resource_AddRef(src->unk08);
    }
    if (self->unk08 != nullptr) {
        Scaleform_GFx_Resource_Release(self->unk08);
    }
    self->unk08 = src->unk08;
    self->unk10 = src->unk10;
    return self;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_4

// @f4 0x14206fe40
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_5 {
extern "C" void Scaleform_GFx_Resource_AddRef(void* p);
extern "C" void Scaleform_GFx_Resource_Release(void* p);

struct Cls {
    void* unk00;
    void* unk08;
    uint32_t unk10;
};

extern "C" void Scaleform_HashNode_operator_assign_AS3_All_5(Cls* self, void* src)
{
    void** p = *reinterpret_cast<void***>(src);
    self->unk00 = *p;
    void** q = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(src) + 8);
    void* r = *q;
    if (r != nullptr) {
        Scaleform_GFx_Resource_AddRef(r);
    }
    void* s = self->unk08;
    if (s != nullptr) {
        Scaleform_GFx_Resource_Release(s);
    }
    self->unk08 = *q;
    self->unk10 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(q) + 8);
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_5

// @f4 0x14206fe90
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_6 {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(void* dst, void* src);

struct Cls {
    uint32_t unk00;
    uint32_t pad04;
    void* ptr08;
    uint8_t unk10[0x10];
};

extern "C" Cls* Scaleform_HashNode_operator_assign_AS3_All_6(Cls* self, Cls* src)
{
    self->unk00 = src->unk00;
    void* p = src->ptr08;
    *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(p) + 0x18) += 1;
    void* q = self->ptr08;
    if (--*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(q) + 0x18) == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(q);
    }
    self->ptr08 = p;
    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&self->unk10, &src->unk10);
    return self;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_6

// @f4 0x14206fef0
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_7 {
struct CountedObject {
    uint32_t field00;
    uint32_t field04;
    uint64_t field08;
    uint64_t field10;
    uint32_t refCount;
};

struct HeldReference {
    uint32_t value;
    CountedObject* object;
};

struct VariantValue {
    uint64_t word0;
    uint64_t word8;
    uint64_t word10;
    uint64_t word18;
};

struct ReferenceSource {
    HeldReference* reference;
    VariantValue* variant;
};

struct ReferenceTarget {
    uint32_t value;
    CountedObject* object;
    VariantValue variant;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(CountedObject* object);
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(VariantValue* target, const VariantValue* source);

void Scaleform_HashNode_operator_assign_AS3_All_7(ReferenceTarget* self, const ReferenceSource* source)
{
    HeldReference* reference = source->reference;
    self->value = reference->value;

    CountedObject* next = reference->object;
    ++next->refCount;

    CountedObject* previous = self->object;
    if (--previous->refCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);
    }
    self->object = next;

    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&self->variant, source->variant);
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_7

// @f4 0x14206ff50
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_8 {
// A reference-counted target: its count shares a word with flag bits at +0x20.
// src: reasoned name (same smart pointer as the solved 0x1420718f0)
struct Target {
    uint8_t  pad000[0x20];
    uint32_t refAndFlags;   // +0x20
};

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);

// An owning pointer with a tagged low bit.  src: reasoned name
struct SmartPtr {
    void* ptr;   // +0x00

    SmartPtr& operator=(const SmartPtr& rhs)
    {
        if (&rhs != this)
        {
            Target* incoming = (Target*)rhs.ptr;
            if (incoming != NULL)
                incoming->refAndFlags = (incoming->refAndFlags + 1) & 0x8fbfffff;

            void* old = ptr;
            if (old != NULL)
            {
                if (((uintptr_t)old & 1) != 0)
                {
                    ptr = (void*)((uintptr_t)old - 1);
                }
                else
                {
                    Target* target = (Target*)old;
                    if ((target->refAndFlags & 0x3fffff) != 0)
                    {
                        --target->refAndFlags;
                        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
                    }
                }
            }

            ptr = rhs.ptr;
        }
        return *this;
    }
};

// The assigned object: two raw fields and the smart pointer at +0x10.
// src: reasoned name
struct Object {
    void*    field00;   // +0x00
    void*    field08;   // +0x08
    SmartPtr field10;   // +0x10
};

// Copies the two fields and assigns the smart pointer.  src: reasoned name
Object* Scaleform_HashNode_operator_assign_AS3_All_8(Object* self, const Object* rhs)
{
    self->field00 = rhs->field00;
    self->field08 = rhs->field08;
    self->field10 = rhs->field10;
    return self;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_8

// @f4 0x14206ffe0
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_9 {
// Scaleform::HashNode<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<
// Scaleform::GFx::AS3::Instances::fl::Namespace>,340>::Key, Scaleform::GFx::AS3::SPtr<
// Scaleform::GFx::AS3::Instances::fl::Namespace>, Scaleform::FixedSizeHash<...>>::operator=
// src: PDB 1.10.155

// Scaleform::GFx::AS3::GASRefCountBase (RefCount at 0x20). // src: PDB 1.10.155
struct GASRefCountBase
{
    void* __vftable;
    void* pRCC;
    const GASRefCountBase* pNext;
    const GASRefCountBase* pPrev;
    unsigned int RefCount;
};

struct Namespace : GASRefCountBase
{
};

// Scaleform::GFx::AS3::SPtr<T>: single tagged object pointer. // src: PDB 1.10.155
struct NamespaceSPtr
{
    Namespace* pObject;
};

// AbcMultinameHash<SPtr<Namespace>,340>::Key. // src: PDB 1.10.155
struct MultinameKey
{
    unsigned __int64 NsInd;
    __int64 NextMnInd;
};

// Scaleform::HashNode<Key, SPtr<Namespace>, Hash> with its NodeRef view. // src: PDB 1.10.155
struct MultinameHashNode
{
    MultinameKey First;
    NamespaceSPtr Second;

    struct NodeRef
    {
        const MultinameKey* pFirst;
        const NamespaceSPtr* pSecond;
    };
};

// Scaleform::GFx::AS3::RefCountBaseGC<328>::ReleaseInternal. // src: PDB 1.10.155
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GASRefCountBase* self);

// src: PDB 1.10.155
void Scaleform_HashNode_operator_assign_AS3_All_9(MultinameHashNode* this_, const MultinameHashNode::NodeRef* src)
{
    this_->First = *src->pFirst;
    NamespaceSPtr* second = &this_->Second;
    const NamespaceSPtr* srcSecond = src->pSecond;
    if (srcSecond != second)
    {
        Namespace* pNew = srcSecond->pObject;
        if (pNew != nullptr)
        {
            pNew->RefCount = (pNew->RefCount + 1) & 0x8FBFFFFF;
        }
        Namespace* pOld = second->pObject;
        if (pOld != nullptr)
        {
            if (((__int64)pOld & 1) != 0)
            {
                second->pObject = (Namespace*)((char*)pOld - 1);
            }
            else
            {
                unsigned int refCount = pOld->RefCount;
                if ((refCount & 0x3FFFFF) != 0)
                {
                    pOld->RefCount = refCount - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pOld);
                }
            }
        }
        second->pObject = srcSecond->pObject;
    }
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_9

// @f4 0x142070070
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_10 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_AS3_All();

Object* Scaleform_HashNode_operator_assign_AS3_All_10(Object* apThis, Arg1* apArg1)
{
	Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_AS3_All();
	apThis->u10 = apArg1->u10;
	return apThis;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_10

// @f4 0x1420700a0
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_11 {
struct Arg1;
struct Type1_8;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	Type1_8* p8;
};

struct Type1_8
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_AS3_All(Object*, unsigned __int64);

void Scaleform_HashNode_operator_assign_AS3_All_11(Object* apThis, Arg1* apArg1)
{
	Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_AS3_All(apThis, apArg1->u0);
	Type1_8* v0 = apArg1->p8;
	apThis->u10 = apArg1->p8->u0;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_11

// @f4 0x1420700d0
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_12 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x10];
	unsigned char u10;
};

struct Object
{
	char pad00[0x10];
	unsigned char u10;
};

void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_Scaleform_GFx_AS3_MultinameHash_bool_2_Key();

Object* Scaleform_HashNode_operator_assign_AS3_All_12(Object* apThis, Arg1* apArg1)
{
	Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_Scaleform_GFx_AS3_MultinameHash_bool_2_Key();
	apThis->u10 = (unsigned char)apArg1->u10;
	return apThis;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_12

// @f4 0x142070100
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_13 {
struct Arg1;
struct Type1_8;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	Type1_8* p8;
};

struct Type1_8
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x10];
	unsigned char u10;
};

void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_Scaleform_GFx_AS3_MultinameHash_bool_2_Key(Object*, unsigned __int64);

void Scaleform_HashNode_operator_assign_AS3_All_13(Object* apThis, Arg1* apArg1)
{
	Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_Scaleform_GFx_AS3_MultinameHash_bool_2_Key(apThis, apArg1->u0);
	Type1_8* v0 = apArg1->p8;
	apThis->u10 = (unsigned char)apArg1->p8->u0;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_13

// @f4 0x142070130
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_14 {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);

struct RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t refCount;
};

struct Ptr {
    RefCounted* ptr;
    uint32_t unk08;
};

extern "C" Ptr* Scaleform_HashNode_operator_assign_AS3_All_14(Ptr* self, Ptr* other)
{
    RefCounted* incoming = other->ptr;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted* current = self->ptr;
    if (current != nullptr) {
        if (--current->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(current);
        }
    }
    self->ptr = other->ptr;
    self->unk08 = other->unk08;
    return self;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_14

// @f4 0x142070180
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_15 {
// Scaleform::GFx::ASStringNode layout used by the hash table.
struct ASStringNode  // src: PDB 1.10.155
{
    char pad[0x18];
    int RefCount;           // 0x18
    unsigned int HashFlags; // 0x1c
};

// Scaleform::Ptr<Scaleform::GFx::ASStringNode>
struct StringNodePtr  // src: PDB 1.10.155
{
    ASStringNode* pObject; // 0x00
};

// Scaleform::HashNode<...>::NodeRef
struct NodeRef  // src: PDB 1.10.155
{
    const StringNodePtr* pFirst;  // 0x00
    const unsigned long* pSecond; // 0x08
};

// Scaleform::HashNode<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,unsigned long,Scaleform::GFx::AS3::ASStringNodePtrHashFunc>
struct StringNodeHashNode  // src: PDB 1.10.155
{
    StringNodePtr First;    // 0x00
    unsigned long Second;   // 0x08
};

// Releases a string node when its reference count reaches zero.
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* aNode);

// Scaleform::HashNode<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,unsigned long,Scaleform::GFx::AS3::ASStringNodePtrHashFunc>::operator=  // src: PDB 1.10.155
void Scaleform_HashNode_operator_assign_AS3_All_15(StringNodeHashNode* aNode, const NodeRef* aSrc)
{
    const StringNodePtr* pFirst = aSrc->pFirst;
    ASStringNode* pObject = pFirst->pObject;
    if (pObject)
        ++pObject->RefCount;
    ASStringNode* pOld = aNode->First.pObject;
    if (pOld)
    {
        if (--pOld->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(pOld);
    }
    aNode->First = *pFirst;
    aNode->Second = *aSrc->pSecond;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_15

// @f4 0x1420701e0
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_16 {
// A reference-counted object; the count lives at offset 0x18.
struct RefCountedObject {
    char padding[0x18];
    int32_t refCount;
};

// A 16-byte handle holding the object pointer and an auxiliary pointer.
struct RefHandle {
    RefCountedObject* object;
    void* auxiliary;
};

// Releases a reference-counted object when its count reaches zero.
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCountedObject* object);

// Assigns one handle from another, transferring a reference.
RefHandle* Scaleform_HashNode_operator_assign_AS3_All_16(RefHandle* thisHandle, const RefHandle* source) {
    RefCountedObject* newObject = source->object;
    ++newObject->refCount;

    RefCountedObject* oldObject = thisHandle->object;
    if (--oldObject->refCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(oldObject);
    }

    thisHandle->object = newObject;
    thisHandle->auxiliary = source->auxiliary;
    return thisHandle;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_16

// @f4 0x142070230
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_17 {
// A reference-counted object; the count lives at +0x18.  src: reasoned name
struct RefObject
{
    uint8_t  pad000[0x18];
    uint32_t count;   // +0x18
};

// The source operand pair: each member points at a wrapper holding the value.
// src: reasoned name
struct Source
{
    RefObject** first;    // +0x00
    void**      second;   // +0x08
};

// The destination object.  src: reasoned name
struct Object
{
    RefObject* first;    // +0x00
    void*      second;   // +0x08
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject* object);

// Copies the two operand references, releasing the old first reference.
// src: reasoned name
void Scaleform_HashNode_operator_assign_AS3_All_17(Object* self, const Source* source)
{
    RefObject* first = *source->first;
    ++first->count;

    RefObject* old = self->first;
    if (--old->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(old);

    self->first = first;
    self->second = *source->second;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_17

// @f4 0x142070280
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_18 {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(void* a, void* b);

struct Cls {
    void* ptr00;
    uint8_t unk08[0x10];
};

extern "C" Cls* Scaleform_HashNode_operator_assign_AS3_All_18(Cls* self, Cls* other)
{
    void* rdi = other->ptr00;
    ++*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(rdi) + 0x18);
    void* rcx = self->ptr00;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(rcx) + 0x18) == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(rcx);
    }
    self->ptr00 = rdi;
    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&self->unk08[0], &other->unk08[0]);
    return self;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_18

// @f4 0x1420702d0
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_19 {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(void* self, void* ptr);

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct Handle {
    RefCounted* ptr;
    void* unk08;
};

extern "C" void Scaleform_HashNode_operator_assign_AS3_All_19(Handle* self, Handle* other)
{
    RefCounted* obj = *reinterpret_cast<RefCounted**>(other->ptr);
    ++obj->refCount;
    RefCounted* old = self->ptr;
    if (--old->refCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(old);
    }
    self->ptr = obj;
    void* p = other->unk08;
    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&self->unk08, p);
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_19

// @f4 0x142070320
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_20 {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);

struct Ref {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;
};

struct Obj {
    uint32_t unk00;
    Ref* ref;
};

extern "C" Obj* Scaleform_HashNode_operator_assign_AS3_All_20(Obj* self, Obj* other)
{
    self->unk00 = other->unk00;
    Ref** src = &other->ref;
    Ref** dst = &self->ref;
    if (src != dst) {
        Ref* s = *src;
        if (s != nullptr) {
            s->flags = (s->flags + 1) & 0x8fbfffff;
        }
        Ref* d = *dst;
        if (d != nullptr) {
            if ((reinterpret_cast<uintptr_t>(d) & 1) != 0) {
                *dst = reinterpret_cast<Ref*>(reinterpret_cast<uintptr_t>(d) - 1);
            } else {
                uint32_t f = d->flags;
                if ((f & 0x3fffff) != 0) {
                    d->flags = f - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(d);
                }
            }
        }
        *dst = *src;
    }
    return self;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_20

// @f4 0x1420703a0
namespace ns_Scaleform_HashNode_operator_assign_AS3_All_21 {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();

void Scaleform_HashNode_operator_assign_AS3_All_21(uint32_t *argument1,uint64_t *argument2)

{

  uint64_t *destination1;

  uint64_t *value2;

  uint64_t value3;

  destination1 = (uint64_t *)(argument1 + 2);

  *argument1 = *(uint32_t *)*argument2;

  value2 = (uint64_t *)argument2[1];

  if (value2 != destination1) {

    value3 = *value2;

    if (value3 != 0) {

      *(uint32_t *)(value3 + 0x20) = *(int *)(value3 + 0x20) + 1U & 0x8fbfffff;

    }

    value3 = *destination1;

    if (value3 != 0) {

      if ((value3 & 1) != 0) {

        *destination1 = value3 - 1;

        *destination1 = *value2;

        return;

      }

      if ((*(uint32_t *)(value3 + 0x20) & 0x3fffff) != 0) {

        *(uint32_t *)(value3 + 0x20) = *(uint32_t *)(value3 + 0x20) - 1;

        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();

      }

    }

    *destination1 = *value2;

  }

  return;

}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_All_21

// @f4 0x142070580
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_operator_assign_Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328 {
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_operator_assign_Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_operator_assign_Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328

// @f4 0x1420705c0
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_operator_assign_AS3_All {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_operator_assign_Scaleform_GFx_AS3_PtrReleaseProxy_328(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_operator_assign_Scaleform_GFx_AS3_PtrReleaseProxy_328(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_operator_assign_AS3_All

// @f4 0x142070600
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASStringNode_operator_assign_Scaleform_Ptr_Scaleform_GFx_ASStringNode {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);

struct RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t refCount;
};

extern "C" RefCounted** Scaleform_Ptr_Scaleform_GFx_ASStringNode_operator_assign(RefCounted** self, RefCounted** other)
{
    RefCounted* incoming = *other;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted* current = *self;
    if (current != nullptr) {
        if (--current->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(current);
        }
    }
    *self = *other;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASStringNode_operator_assign_Scaleform_Ptr_Scaleform_GFx_ASStringNode

// @f4 0x142070650
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASStringNode_operator_assign_Scaleform_GFx_ASStringNode {
// src: reasoned name from the reference count and release path.
struct IntrusiveRefTarget {
    uintptr_t opaqueWord0;
    uintptr_t opaqueWord1;
    uintptr_t opaqueWord2;
    uint32_t refCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(IntrusiveRefTarget* target);

// src: reasoned name from the stored pointer and its ownership behavior.
struct IntrusiveRefPtr {
    IntrusiveRefTarget* target;

    IntrusiveRefPtr& Assign(IntrusiveRefTarget* replacement);
};

// src: reasoned name from replacing the stored reference.
IntrusiveRefPtr& IntrusiveRefPtr::Assign(IntrusiveRefTarget* replacement)
{
    if (replacement) {
        ++replacement->refCount;
    }

    IntrusiveRefTarget* previous = target;
    if (previous && --previous->refCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);
    }

    target = replacement;
    return *this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASStringNode_operator_assign_Scaleform_GFx_ASStringNode

// @f4 0x1420706a0
namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexFill_operator_assign_AS3_All {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_ComplexFill_operator_assign_AS3_All(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_ComplexFill_operator_assign_AS3_All(Object* other)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexFill_operator_assign_AS3_All

// @f4 0x1420706e0
namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexFill_operator_assign_Scaleform_Ptr_Scaleform_Render_ComplexFill {
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_ComplexFill_operator_assign_Scaleform_Ptr_Scaleform_Render_ComplexFill(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexFill_operator_assign_Scaleform_Ptr_Scaleform_Render_ComplexFill

// @f4 0x142070720
namespace ns_Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign {
struct Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign_Object;

struct Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign_Pointer {
    Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign_Object* object;
};

void Scaleform_RefCountImpl_AddRef(Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign_Object* object);
void Scaleform_RefCountImpl_Release(Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign_Object* object);

// Smart pointer assignment: takes a reference on the other's object, releases the current one and copies the pointer.
Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign_Pointer* Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign(Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign_Pointer* pointer, const Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign_Pointer* other)
{
    if (other->object) {
        Scaleform_RefCountImpl_AddRef(other->object);
    }
    if (pointer->object) {
        Scaleform_RefCountImpl_Release(pointer->object);
    }
    pointer->object = other->object;
    return pointer;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign

// @f4 0x142070760
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_ImageDesc_operator_assign_AS3_All {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_Text_ImageDesc_operator_assign_AS3_All(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_Text_ImageDesc_operator_assign_AS3_All(Object* other)
{
    if (object)
        Scaleform_RefCountNTSImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_ImageDesc_operator_assign_AS3_All

// @f4 0x1420707a0
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_Allocator_operator_assign {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_Text_Allocator_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_Text_Allocator_operator_assign(Object* other)
{
    if (object)
        Scaleform_RefCountNTSImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_Allocator_operator_assign

// @f4 0x1420707e0
namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObjContainer_operator_assign {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_GFx_DisplayObjContainer_operator_assign(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObjContainer_operator_assign

// @f4 0x142070830
namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_Scaleform_Ptr_Scaleform_GFx_DisplayObject {
struct Object
{
    uint64_t unk00;
    uint32_t refCount; // 0x08
};

void Scaleform_RefCountNTSImpl_Release(Object* object); // releases a reference

// A counted pointer.
struct Ptr
{
    Ptr& Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_Scaleform_Ptr_Scaleform_GFx_DisplayObject(const Ptr& other);

    Object* object;
};

// Assignment: takes a reference to the other object and releases the current one.
Ptr& Ptr::Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_Scaleform_Ptr_Scaleform_GFx_DisplayObject(const Ptr& other)
{
    if (other.object)
    {
        ++other.object->refCount;
    }
    if (object)
    {
        Scaleform_RefCountNTSImpl_Release(object);
    }
    object = other.object;
    return *this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_Scaleform_Ptr_Scaleform_GFx_DisplayObject

// @f4 0x142070870
namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_AS3_All {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_Scaleform_GFx_DisplayObject(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_AS3_All

// @f4 0x1420708c0
namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObjectBase_operator_assign {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_GFx_DisplayObjectBase_operator_assign(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObjectBase_operator_assign

// @f4 0x142070910
namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawingContext_operator_assign_AS3_All {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_DrawingContext_operator_assign_AS3_All(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_DrawingContext_operator_assign_AS3_All(Object* other)
{
    if (object)
        Scaleform_RefCountNTSImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawingContext_operator_assign_AS3_All

// @f4 0x142070950
namespace ns_Scaleform_Ptr_Scaleform_File_operator_assign_AS3_All {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_File_operator_assign_AS3_All(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_File_operator_assign_AS3_All(Object* other)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_File_operator_assign_AS3_All

// @f4 0x142070990
namespace ns_Scaleform_Ptr_Scaleform_GFx_FunctionHandler_operator_assign {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_FunctionHandler_operator_assign(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_FunctionHandler_operator_assign(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FunctionHandler_operator_assign

// @f4 0x1420709d0
namespace ns_Scaleform_Ptr_Scaleform_Render_Image_operator_assign_AS3_All {
struct RefCounted {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Release();
};

struct Holder {
    RefCounted* ptr;
};

extern "C" Holder* Scaleform_Ptr_Scaleform_Render_Image_operator_assign_AS3_All(Holder* self, RefCounted* value)
{
    RefCounted* old = self->ptr;
    if (old != nullptr) {
        old->Release();
    }
    self->ptr = value;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Image_operator_assign_AS3_All

// @f4 0x142070a10
namespace ns_Scaleform_Ptr_Scaleform_Render_Image_operator_assign_Scaleform_Ptr_Scaleform_Render_Image {
struct Cls {
    void* ptr;
};

extern "C" Cls* Scaleform_Ptr_Scaleform_Render_Image_operator_assign_Scaleform_Ptr_Scaleform_Render_Image(Cls* self, Cls* other)
{
    void* p = other->ptr;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vt[1])(p);
    }
    void* q = self->ptr;
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        reinterpret_cast<void(*)(void*)>(vt[2])(q);
    }
    self->ptr = other->ptr;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Image_operator_assign_Scaleform_Ptr_Scaleform_Render_Image

// @f4 0x142070a50
namespace ns_Scaleform_Ptr_Scaleform_Render_Image_operator_assign_AS3_All_2 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_Image_operator_assign_AS3_All_2(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Image_operator_assign_AS3_All_2

// @f4 0x142070a90
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageResource_operator_assign_AS3_All {
struct Object;
void Scaleform_GFx_Resource_AddRef(Object* object);
void Scaleform_GFx_Resource_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_ImageResource_operator_assign_AS3_All(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_ImageResource_operator_assign_AS3_All(Object* other)
{
    if (other)
        Scaleform_GFx_Resource_AddRef(other);
    if (object)
        Scaleform_GFx_Resource_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageResource_operator_assign_AS3_All

// @f4 0x142070ad0
namespace ns_Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All(Object* other)
{
    if (object)
        Scaleform_RefCountNTSImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All

// @f4 0x142070b10
namespace ns_Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_Scaleform_Ptr_Scaleform_GFx_InteractiveObject {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* self);

struct RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;
};

extern "C" RefCounted* Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_Scaleform_Ptr_Scaleform_GFx_InteractiveObject(RefCounted** self, RefCounted** other)
{
    RefCounted* incoming = *other;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted* current = *self;
    if (current != nullptr) {
        Scaleform_RefCountNTSImpl_Release(current);
    }
    *self = *other;
    return reinterpret_cast<RefCounted*>(self);
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_Scaleform_Ptr_Scaleform_GFx_InteractiveObject

// @f4 0x142070b50
namespace ns_Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All_2 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All_2(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All_2

// @f4 0x142070ba0
namespace ns_Scaleform_Ptr_Scaleform_Log_operator_assign_Scaleform_Ptr_Scaleform_Log {
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Log_operator_assign_Scaleform_Ptr_Scaleform_Log(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Log_operator_assign_Scaleform_Ptr_Scaleform_Log

// @f4 0x142070be0
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_AS3_All {
struct Object;
void Scaleform_GFx_Resource_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_AS3_All(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_AS3_All(Object* other)
{
    if (object)
        Scaleform_GFx_Resource_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_AS3_All

// @f4 0x142070c20
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl {
void Scaleform_GFx_Resource_AddRef(void* object);
void Scaleform_GFx_Resource_Release(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_GFx_Resource_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_GFx_Resource_Release(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl

// @f4 0x142070c60
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_AS3_All_2 {
struct Object;
void Scaleform_GFx_Resource_AddRef(Object* object);
void Scaleform_GFx_Resource_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_AS3_All_2(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_AS3_All_2(Object* other)
{
    if (other)
        Scaleform_GFx_Resource_AddRef(other);
    if (object)
        Scaleform_GFx_Resource_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_AS3_All_2

// @f4 0x142070ca0
namespace ns_Scaleform_Ptr_Scaleform_GFx_MoviePreloadTask_operator_assign {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_MoviePreloadTask_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_MoviePreloadTask_operator_assign(Object* other)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MoviePreloadTask_operator_assign

// @f4 0x142070ce0
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_operator_assign_Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC {
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_operator_assign_Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_operator_assign_Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC

// @f4 0x142070d20
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_operator_assign_Scaleform_GFx_AS3_NotifyLoadInitC {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_operator_assign_Scaleform_GFx_AS3_NotifyLoadInitC(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_operator_assign_Scaleform_GFx_AS3_NotifyLoadInitC(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_operator_assign_Scaleform_GFx_AS3_NotifyLoadInitC

// @f4 0x142070d60
namespace ns_Scaleform_Ptr_Scaleform_GFx_Resource_operator_assign_Scaleform_Ptr_Scaleform_GFx_Resource {
void Scaleform_GFx_Resource_AddRef(void* object);
void Scaleform_GFx_Resource_Release(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_Resource_operator_assign_Scaleform_Ptr_Scaleform_GFx_Resource(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_GFx_Resource_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_GFx_Resource_Release(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Resource_operator_assign_Scaleform_Ptr_Scaleform_GFx_Resource

// @f4 0x142070da0
namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_operator_assign_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider {
struct Intf
{
    virtual void Dummy0();
    virtual void AddRef();
    virtual void Release();
};

struct Obj
{
    char pad[0x10];
    Intf intf;
};

struct Ptr
{
    Obj* p;

    Ptr* Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_operator_assign_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider(Ptr* other);
};

Ptr* Ptr::Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_operator_assign_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider(Ptr* other)
{
    if (other->p)
        other->p->intf.AddRef();
    if (p)
        p->intf.Release();
    p = other->p;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_operator_assign_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider

// @f4 0x142070df0
namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_operator_assign_AS3_All {
// The managed object's vtable sits at +0x10; slot 1 adds a reference and
// slot 2 releases one. The holder keeps a single pointer at offset 0.
struct RefCountedPrimary {
    virtual void primary() {}
    unsigned long long refCount;
};

struct RefCountedInterface {
    virtual void query() = 0;
    virtual void addRef() = 0;
    virtual void release() = 0;
};

struct RefCountedObject : RefCountedPrimary, RefCountedInterface {};

struct RefCountedHandle {
    RefCountedObject* object;
};

// Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_operator_assign_AS3_All: reference-counted pointer assignment.
RefCountedHandle& Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_operator_assign_AS3_All(RefCountedHandle* self, RefCountedObject* value) {
    if (value)
        value->addRef();
    if (self->object)
        self->object->release();
    self->object = value;
    return *self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_operator_assign_AS3_All

// @f4 0x142070e40
namespace ns_Scaleform_Ptr_Scaleform_GFx_Sprite_operator_assign_AS3_All {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_Sprite_operator_assign_AS3_All(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_Sprite_operator_assign_AS3_All(Object* other)
{
    if (object)
        Scaleform_RefCountNTSImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Sprite_operator_assign_AS3_All

// @f4 0x142070e80
namespace ns_Scaleform_Ptr_Scaleform_GFx_Sprite_operator_assign_AS3_All_2 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_GFx_Sprite_operator_assign_AS3_All_2(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Sprite_operator_assign_AS3_All_2

// @f4 0x142070ed0
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_Stage_operator_assign_AS3_All {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_AS3_Stage_operator_assign_AS3_All(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_AS3_Stage_operator_assign_AS3_All(Object* other)
{
    if (object)
        Scaleform_RefCountNTSImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_Stage_operator_assign_AS3_All

// @f4 0x142070f10
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_Stage_operator_assign_AS3_All_2 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_GFx_AS3_Stage_operator_assign_AS3_All_2(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_Stage_operator_assign_AS3_All_2

// @f4 0x142070f60
namespace ns_Scaleform_Ptr_Scaleform_Render_TreeContainer_operator_assign_Scaleform_Ptr_Scaleform_Render_TreeContainer {
extern "C" void Scaleform_Render_ContextImpl_Entry_destroyHelper(void* self);

struct RefCounted {
    uint64_t unk00;
    uint64_t refCount;
};

struct Holder {
    RefCounted* ptr;
};

extern "C" Holder* Scaleform_Ptr_Scaleform_Render_TreeContainer_operator_assign_Scaleform_Ptr_Scaleform_Render_TreeContainer(Holder* self, Holder* other)
{
    RefCounted* incoming = other->ptr;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted* current = self->ptr;
    if (current != nullptr) {
        if (--current->refCount == 0) {
            Scaleform_Render_ContextImpl_Entry_destroyHelper(current);
        }
    }
    self->ptr = other->ptr;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TreeContainer_operator_assign_Scaleform_Ptr_Scaleform_Render_TreeContainer

// @f4 0x142070fb0
namespace ns_Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All {
struct Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All_Counted {
    uint8_t base[8];
    int64_t refCount;
};

struct Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All_Pointer {
    Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All_Counted* object;
};

void Scaleform_Render_ContextImpl_Entry_destroyHelper(Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All_Counted* object);

// Assigns a new object to the pointer, releasing the previous one and freeing it when its count reaches zero.
Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All_Pointer* Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All(Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All_Pointer* pointer, Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All_Counted* object)
{
    Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All_Counted* previous = pointer->object;
    if (previous && --previous->refCount == 0) {
        Scaleform_Render_ContextImpl_Entry_destroyHelper(previous);
    }
    pointer->object = object;
    return pointer;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All

// @f4 0x142071000
namespace ns_Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_Scaleform_Ptr_Scaleform_Render_TreeNode {
extern "C" void Scaleform_Render_ContextImpl_Entry_destroyHelper(void* self);

struct RefCounted {
    uint64_t unk00;
    uint64_t refCount;
};

struct Holder {
    RefCounted* ptr;
};

extern "C" Holder* Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_Scaleform_Ptr_Scaleform_Render_TreeNode(Holder* self, Holder* other)
{
    RefCounted* incoming = other->ptr;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted* current = self->ptr;
    if (current != nullptr) {
        if (--current->refCount == 0) {
            Scaleform_Render_ContextImpl_Entry_destroyHelper(current);
        }
    }
    self->ptr = other->ptr;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_Scaleform_Ptr_Scaleform_Render_TreeNode

// @f4 0x142071050
namespace ns_Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All_2 {
struct RefCounted
{
    uint8_t unknown000[8];
    int64_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_Render_ContextImpl_Entry_destroyHelper(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All_2(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL && --previous->refCount == 0)
    {
        Scaleform_Render_ContextImpl_Entry_destroyHelper(previous);
        holder->object = replacement;
        return holder;
    }

    holder->object = replacement;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All_2

// @f4 0x1420710a0
namespace ns_Scaleform_Ptr_Scaleform_WeakPtrProxy_operator_assign_Scaleform_WeakPtrProxy {
struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* p);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

struct Shared {
    int32_t refCount;
};

struct Handle {
    Shared* ptr;
    Handle* Scaleform_Ptr_Scaleform_WeakPtrProxy_operator_assign(Shared* newPtr);
};

Handle* Handle::Scaleform_Ptr_Scaleform_WeakPtrProxy_operator_assign(Shared* newPtr) {
    Shared* old = ptr;
    if (old && --old->refCount == 0) {
        Scaleform_Memory_pGlobalHeap->Free(old);
    }
    ptr = newPtr;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_WeakPtrProxy_operator_assign_Scaleform_WeakPtrProxy

// @f4 0x142071120
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All {
struct RefCounted
{
    uint8_t unknown000[0x20];
    uint32_t refCount;
};

struct ReferenceHolder
{
    RefCounted* data;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted* ref);

ReferenceHolder* Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All(ReferenceHolder* object, ReferenceHolder* source)
{
    if (source == object)
        return object;

    RefCounted* added = source->data;
    if (added != NULL)
        added->refCount = (added->refCount + 1) & 0x8fbfffff;

    RefCounted* removed = object->data;
    if (removed != NULL)
    {
        if (((uintptr_t)removed & 1) != 0)
        {
            object->data = (RefCounted*)((uintptr_t)removed - 1);
        }
        else if ((removed->refCount & 0x3fffff) != 0)
        {
            removed->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(removed);
        }
    }

    object->data = source->data;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All

// @f4 0x1420711a0
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_Traits {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_Traits(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_Traits

// @f4 0x142071220
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Array {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Array(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Array

// @f4 0x1420712a0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_operator_assign {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_operator_assign(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_operator_assign

// @f4 0x142071300
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_DisplayObject_operator_assign {
void Scaleform_RefCountNTSImpl_Release(void *value);

void *Scaleform_GFx_AS3_SPtr_Scaleform_GFx_DisplayObject_operator_assign(void *object, void *input) {
  if (input == *static_cast<void **>(object)) {
    return object;
  }
  if (input) {
    ++*reinterpret_cast<uint32_t *>(static_cast<char *>(input) + 8);
  }
  void *old = *static_cast<void **>(object);
  if (old) {
    uintptr_t address = reinterpret_cast<uintptr_t>(old);
    if (address & 1) {
      *static_cast<void **>(object) = reinterpret_cast<void *>(address - 1);
    } else {
      Scaleform_RefCountNTSImpl_Release(old);
    }
  }
  *static_cast<void **>(object) = input;
  return object;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_DisplayObject_operator_assign

// @f4 0x142071360
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_2 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_2(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_2

// @f4 0x1420713e0
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_3 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_3(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_3

// @f4 0x142071450
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_operator_assign_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_operator_assign_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_operator_assign_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase

// @f4 0x1420714d0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_GASRefCountBase {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_GASRefCountBase(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_GASRefCountBase

// @f4 0x142071530
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_4 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_4(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_4

// @f4 0x1420715b0
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_5 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_5(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_5

// @f4 0x142071630
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_NamespaceSet_operator_assign {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_NamespaceSet_operator_assign(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_NamespaceSet_operator_assign

// @f4 0x1420716a0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Object_operator_assign {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Object_operator_assign(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Object_operator_assign

// @f4 0x142071720
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_6 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_6(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_6

// @f4 0x142071790
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_InstanceTraits_Traits {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_InstanceTraits_Traits(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_InstanceTraits_Traits

// @f4 0x142071810
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAbcFile_operator_assign {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAbcFile_operator_assign(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAbcFile_operator_assign

// @f4 0x142071890
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XML {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XML(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XML

// @f4 0x1420718f0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_XMLSupport_operator_assign {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_XMLSupport_operator_assign(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_XMLSupport_operator_assign

// @f4 0x142071950
namespace ns_Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_operator_assign {
struct PoolAllocator {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual void Vfunc4();
    virtual void Vfunc5();
    virtual void Vfunc6();
    virtual void Vfunc7();
    virtual void Vfunc8();
    virtual void Vfunc9();
    virtual void Vfunc10();
    virtual void Vfunc11();
    virtual void Free(void* block);
};

struct StringData {
    int32_t refs;
};

extern PoolAllocator* Scaleform_Memory_pGlobalHeap;
StringData* Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(const char* text);

struct StringHandle {
    StringData* data;
    void Assign(const char* text);
};

void Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_operator_assign(StringHandle* self, const char* text) {
    if (text) {
        StringData* fresh = Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(text);
        StringData* old = self->data;
        if (old && --old->refs == 0) Scaleform_Memory_pGlobalHeap->Free(old);
        self->data = fresh;
    } else {
        StringData* old = self->data;
        if (old && --old->refs == 0) Scaleform_Memory_pGlobalHeap->Free(old);
        self->data = 0;
    }
}
}   // namespace ns_Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_operator_assign

// @f4 0x1420719c0
namespace ns_Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_operator_assign_Scaleform_GFx_InteractiveObject {
// Shared string data with a plain (single-threaded) reference count.
struct SharedString
{
    int refCount;
};

// Heap that owns shared strings; slot 12 frees one.
class StringHeap
{
public:
    virtual void Function000();
    virtual void Function001();
    virtual void Function002();
    virtual void Function003();
    virtual void Function004();
    virtual void Function005();
    virtual void Function006();
    virtual void Function007();
    virtual void Function008();
    virtual void Function009();
    virtual void Function010();
    virtual void Function011();
    virtual void Free(SharedString* string);
};

extern StringHeap* Scaleform_Memory_pGlobalHeap;

SharedString* Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(const char* text);

// Releases one reference, freeing the data on the last.
inline void ReleaseString(SharedString* string)
{
    if (string && --string->refCount == 0)
        Scaleform_Memory_pGlobalHeap->Free(string);
}

// Reference to shared string data.
struct StringRef
{
    SharedString* data;

    void Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_operator_assign_Scaleform_GFx_InteractiveObject(const char* text);
};

// Points the reference at the shared copy of text, or clears it when text is null.
void StringRef::Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_operator_assign_Scaleform_GFx_InteractiveObject(const char* text)
{
    if (text)
    {
        SharedString* newData = Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(text);
        ReleaseString(data);
        data = newData;
    }
    else
    {
        ReleaseString(data);
        data = 0;
    }
}
}   // namespace ns_Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_operator_assign_Scaleform_GFx_InteractiveObject

// @f4 0x142071a30
namespace ns_Scaleform_GFx_ASString_operator_assign_Scaleform_GFx_ASString {
// Releases the reference-counted object.  src: reasoned name
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* aObject);

// The reference-counted object.  src: reasoned name
struct RefObject
{
    char pad000[0x18];
    int m_iRefCount;  // 0x18
};

// Replaces the slot's reference with the source's.
// src: reasoned name
void Scaleform_GFx_ASString_operator_assign_Scaleform_GFx_ASString(RefObject** slot, RefObject** src)
{
    RefObject* obj = *src;
    obj->m_iRefCount++;
    RefObject* old = *slot;
    if (--old->m_iRefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(old);
    *slot = obj;
}
}   // namespace ns_Scaleform_GFx_ASString_operator_assign_Scaleform_GFx_ASString

// @f4 0x142071a70
namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_operator_assign {
struct RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;
};

struct Inner {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;
};

struct Obj {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    RefCounted* unk10;
    Inner* unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint8_t unk2c;
    uint8_t unk2d;
    uint8_t unk2e;
    uint8_t unk2f;
    uint8_t unk30;
    uint8_t unk31;
    uint8_t unk32;
    uint8_t unk33;
    uint8_t unk34[0x24];
    uint64_t unk58;
    RefCounted* unk60;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Inner*);
void Scaleform_RefCountImpl_AddRef(RefCounted*);
void Scaleform_RefCountImpl_Release(RefCounted*);

Obj* Scaleform_GFx_AS3_MovieRoot_ActionEntry_operator_assign(Obj* dest, Obj* src)
{
    dest->unk08 = src->unk08;

    RefCounted* srcRef = src->unk10;
    if (srcRef != 0)
        ++srcRef->refCount;

    RefCounted* oldRef = dest->unk10;
    if (oldRef != 0)
        Scaleform_RefCountNTSImpl_Release(oldRef);

    dest->unk10 = src->unk10;

    Inner** srcInner = &src->unk18;
    Inner** destInner = &dest->unk18;
    if (srcInner != destInner)
    {
        Inner* srcObj = *srcInner;
        if (srcObj != 0)
        {
            uint32_t flags = srcObj->flags;
            ++flags;
            flags &= 0x8fbfffff;
            srcObj->flags = flags;
        }

        Inner* oldInner = *destInner;
        if (oldInner != 0)
        {
            if ((uintptr_t)oldInner & 1)
            {
                *destInner = (Inner*)((uintptr_t)oldInner - 1);
            }
            else
            {
                uint32_t flags = oldInner->flags;
                if ((flags & 0x3fffff) != 0)
                {
                    --flags;
                    oldInner->flags = flags;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(oldInner);
                }
            }
        }
        *destInner = *srcInner;
    }

    dest->unk20 = src->unk20;
    dest->unk24 = src->unk24;
    dest->unk28 = src->unk28;
    dest->unk2c = src->unk2c;
    dest->unk30 = src->unk30;
    dest->unk31 = src->unk31;
    dest->unk32 = src->unk32;
    dest->unk33 = src->unk33;
    dest->unk58 = src->unk58;

    RefCounted* srcRef2 = src->unk60;
    if (srcRef2 != 0)
        Scaleform_RefCountImpl_AddRef(srcRef2);

    RefCounted* oldRef2 = dest->unk60;
    if (oldRef2 != 0)
        Scaleform_RefCountImpl_Release(oldRef2);

    dest->unk60 = src->unk60;
    return dest;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_operator_assign

// @f4 0x142071b80
namespace ns_Scaleform_GFx_AS3_CallFrame_operator_assign {
uint64_t Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_5(uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_CallFrame_operator_assign(uint64_t arg1, uint64_t arg2)
{
    if (arg1 == arg2) {
        return arg1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1) = 1;
    *reinterpret_cast<uint8_t*>((arg1 + 0x58) - 0x58) = static_cast<uint8_t>(static_cast<uint32_t>(value1));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x50) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>((arg2 + 0x58) - 0x48);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x48) = value6;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>((arg2 + 0x58) - 0x40);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x40) = value8;
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>((arg2 + 0x58) - 0x38);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x38) = value10;
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>((arg2 + 0x58) - 0x30);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x30) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>((arg2 + 0x58) - 0x28);
    *reinterpret_cast<uint32_t*>((arg1 + 0x58) - 0x28) = value14;
    const uint64_t value16 = *reinterpret_cast<const uint64_t*>((arg2 + 0x58) - 0x20);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x20) = value16;
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>((arg2 + 0x58) - 0x18);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x18) = value18;
    const uint64_t value20 = *reinterpret_cast<const uint64_t*>((arg2 + 0x58) - 0x10);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x10) = value20;
    const uint64_t value22 = *reinterpret_cast<const uint64_t*>((arg2 + 0x58) - 0x8);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x8) = value22;
    Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_5((arg1 + 0x58), (arg2 + 0x58));
    const uint64_t value25 = *reinterpret_cast<const uint64_t*>(arg2 + 0x60);
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = value25;
    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(arg1 + 0x68, arg2 + 0x68);
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_CallFrame_operator_assign

// @f4 0x142071c30
namespace ns_Scaleform_GFx_AS3_Object_DynAttrsKey_operator_assign {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);

struct Obj {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

extern "C" Obj* Scaleform_GFx_AS3_Object_DynAttrsKey_operator_assign(Obj* self, Obj* other)
{
    self->unk00 = other->unk00;
    void* ref = other->unk08;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(ref) + 0x18) += 1;
    void* old = self->unk08;
    if (--*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(old) + 0x18) == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(old);
    }
    self->unk08 = ref;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Object_DynAttrsKey_operator_assign

// @f4 0x142071cd0
namespace ns_Scaleform_Render_FillStyleType_operator_assign {
extern "C" void Scaleform_RefCountImpl_AddRef(void* ptr);
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);

struct Scaleform_Render_FillStyleType_operator_assign_Struct {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

extern "C" Scaleform_Render_FillStyleType_operator_assign_Struct* Scaleform_Render_FillStyleType_operator_assign(Scaleform_Render_FillStyleType_operator_assign_Struct* self, Scaleform_Render_FillStyleType_operator_assign_Struct* other)
{
    self->unk00 = other->unk00;
    if (other->unk08 != nullptr) {
        Scaleform_RefCountImpl_AddRef(other->unk08);
    }
    if (self->unk08 != nullptr) {
        Scaleform_RefCountImpl_Release(self->unk08);
    }
    self->unk08 = other->unk08;
    return self;
}
}   // namespace ns_Scaleform_Render_FillStyleType_operator_assign

// @f4 0x142071d30
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_AS3_All {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);

struct Ref {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags20;
};

struct Holder {
    Ref* ptr;
    Ref* other;
};

extern "C" Holder* Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_AS3_All(Holder* self, Holder* src)
{
    Ref* incoming = src->ptr;
    ++incoming->unk18;
    Ref* current = self->ptr;
    if (--current->unk18 == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(current);
    }
    self->ptr = incoming;
    Ref** dst = &self->other;
    Ref** srcSlot = &src->other;
    if (srcSlot != dst) {
        Ref* s = *srcSlot;
        if (s != nullptr) {
            uint32_t f = s->flags20;
            f = (f + 1) & 0x8fbfffff;
            s->flags20 = f;
        }
        Ref* d = *dst;
        if (d != nullptr) {
            if ((reinterpret_cast<uintptr_t>(d) & 1) != 0) {
                *dst = reinterpret_cast<Ref*>(reinterpret_cast<uintptr_t>(d) - 1);
            } else {
                uint32_t f = d->flags20;
                if ((f & 0x3fffff) != 0) {
                    d->flags20 = f - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(d);
                }
            }
        }
        *dst = *srcSlot;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_AS3_All

// @f4 0x142071dc0
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_Scaleform_GFx_AS3_MultinameHash_bool_2_Key {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);

struct Ref {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags20;
};

struct Holder {
    Ref* ptr;
    Ref* other;
};

extern "C" Holder* Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_Scaleform_GFx_AS3_MultinameHash_bool_2_Key(Holder* self, Holder* src)
{
    Ref* incoming = src->ptr;
    ++incoming->unk18;
    Ref* current = self->ptr;
    if (--current->unk18 == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(current);
    }
    self->ptr = incoming;
    Ref** dst = &self->other;
    Ref** srcSlot = &src->other;
    if (srcSlot != dst) {
        Ref* s = *srcSlot;
        if (s != nullptr) {
            uint32_t f = s->flags20;
            f = (f + 1) & 0x8fbfffff;
            s->flags20 = f;
        }
        Ref* d = *dst;
        if (d != nullptr) {
            if ((reinterpret_cast<uintptr_t>(d) & 1) != 0) {
                *dst = reinterpret_cast<Ref*>(reinterpret_cast<uintptr_t>(d) - 1);
            } else {
                uint32_t f = d->flags20;
                if ((f & 0x3fffff) != 0) {
                    d->flags20 = f - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(d);
                }
            }
        }
        *dst = *srcSlot;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_Scaleform_GFx_AS3_MultinameHash_bool_2_Key

// @f4 0x142071e50
namespace ns_Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_operator_assign {
extern "C" void Scaleform_GFx_Resource_AddRef(void* ptr);
extern "C" void Scaleform_GFx_Resource_Release(void* ptr);

struct Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_operator_assign_Struct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_operator_assign_Struct* Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_operator_assign(Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_operator_assign_Struct* self, Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_operator_assign_Struct* other)
{
    void* p1 = other->unk00;
    if (p1 != nullptr) {
        Scaleform_GFx_Resource_AddRef(p1);
    }
    void* p2 = self->unk00;
    if (p2 != nullptr) {
        Scaleform_GFx_Resource_Release(p2);
    }
    self->unk00 = other->unk00;
    self->unk08 = other->unk08;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_operator_assign

// @f4 0x142071eb0
namespace ns_Scaleform_Render_TreeNode_NodeData_operator_assign {
namespace Scaleform
{

typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;

namespace Render
{

template<typename T>
class Matrix3x4
{
public:
    T M[3][4];
};

template<typename T>
class Rect
{
public:
    Rect& operator=(const Rect& r)
    {
        T y2v = r.y2;
        T x2v = r.x2;
        T x1v = r.x1;
        T y1v = r.y1;
        x1 = x1v;
        y1 = y1v;
        x2 = x2v;
        y2 = y2v;
        return *this;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

class Cxform
{
public:
    __declspec(align(8)) float M[2][4];
};

class StateData
{
public:
    StateData& operator=(const StateData& src);

    const void* pData;
    UPInt       Count;
};

class StateBag : public StateData
{
};

class ContextImpl
{
public:
    class EntryData
    {
    public:
        virtual ~EntryData() {}

        UInt16 Type;
        UInt16 Flags;
    };
};

class TreeNode
{
public:
    struct NodeData : public ContextImpl::EntryData
    {
        NodeData& operator=(const NodeData& __that);

        Matrix3x4<float> M34;
        StateBag         States;
        Cxform           Cx;
        Rect<float>      AproxLocalBounds;
        Rect<float>      AproxParentBounds;
    };
};

void Scaleform_Render_StateData_assignBag(StateData*, const StateData&);

// src: PC_PDB_2019 0x142071eb0
TreeNode::NodeData& TreeNode::NodeData::operator=(const TreeNode::NodeData& __that)
{
    UInt16 typeValue = __that.Type;
    this->Type = typeValue;
    UInt16 flagsValue = __that.Flags;
    this->Flags = flagsValue;
    float m00 = __that.M34.M[0][0];
    this->M34.M[0][0] = m00;
    float m01 = __that.M34.M[0][1];
    this->M34.M[0][1] = m01;
    float m02 = __that.M34.M[0][2];
    this->M34.M[0][2] = m02;
    float m03 = __that.M34.M[0][3];
    this->M34.M[0][3] = m03;
    float m10 = __that.M34.M[1][0];
    this->M34.M[1][0] = m10;
    float m11 = __that.M34.M[1][1];
    this->M34.M[1][1] = m11;
    float m12 = __that.M34.M[1][2];
    this->M34.M[1][2] = m12;
    float m13 = __that.M34.M[1][3];
    this->M34.M[1][3] = m13;
    float m20 = __that.M34.M[2][0];
    this->M34.M[2][0] = m20;
    float m21 = __that.M34.M[2][1];
    this->M34.M[2][1] = m21;
    float m22 = __that.M34.M[2][2];
    this->M34.M[2][2] = m22;
    float m23 = __that.M34.M[2][3];
    this->M34.M[2][3] = m23;
    if ((UPInt)States.pData | (UPInt)__that.States.pData)
    {
        Scaleform_Render_StateData_assignBag(&States, __that.States);
    }
    Cx = __that.Cx;
    AproxLocalBounds = __that.AproxLocalBounds;
    AproxParentBounds = __that.AproxParentBounds;
    return *this;
}

}
}
}   // namespace ns_Scaleform_Render_TreeNode_NodeData_operator_assign

// @f4 0x142071fc0
namespace ns_Scaleform_Render_TreeShape_NodeData_operator_assign {
uint64_t Scaleform_Render_TreeNode_NodeData_operator_assign();
typedef uint64_t (*MemberCallback_40)(uint64_t);
typedef uint64_t (*MemberCallback_29)(uint64_t);

uint64_t Scaleform_Render_TreeShape_NodeData_operator_assign(uint64_t arg1, uint64_t arg2)
{
    Scaleform_Render_TreeNode_NodeData_operator_assign();
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg2 + 0x90);
    if (!(value211 == 0)) {
        const uint64_t value331 = *reinterpret_cast<const uint64_t*>(value211 + 0x10);
        (*reinterpret_cast<const MemberCallback_29*>(value331 + 0x8))((value211 + 16));
    }
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
    if (!(value441 == 0)) {
        const uint64_t value561 = *reinterpret_cast<const uint64_t*>(value441 + 0x10);
        (*reinterpret_cast<const MemberCallback_40*>(value561 + 0x10))((value441 + 16));
    }
    const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg2 + 0x90);
    *reinterpret_cast<uint64_t*>(arg1 + 0x90) = value671;
    const uint32_t value811 = *reinterpret_cast<const uint32_t*>(arg2 + 0x98);
    *reinterpret_cast<uint32_t*>(arg1 + 0x98) = value811;
    return arg1;
}
}   // namespace ns_Scaleform_Render_TreeShape_NodeData_operator_assign

// @f4 0x142072030
namespace ns_Scaleform_GFx_AS3_PropRef_operator_assign {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	Member10_Arg1 k10;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	Member10_Object k10;
};

void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(void*, void*);

Object* Scaleform_GFx_AS3_PropRef_operator_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u0 = apArg1->u0;
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&apThis->k10, &apArg1->k10);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_PropRef_operator_assign

// @f4 0x142072070
namespace ns_Scaleform_GFx_ResourceBindData_operator_assign {
extern "C" void Scaleform_GFx_Resource_AddRef(void* ptr);
extern "C" void Scaleform_GFx_Resource_Release(void* ptr);

struct Pair {
    void* first;
    void* second;
};

extern "C" Pair* Scaleform_GFx_ResourceBindData_operator_assign(Pair* self, Pair* other)
{
    void* p = other->first;
    if (p != nullptr) {
        Scaleform_GFx_Resource_AddRef(p);
    }
    void* q = self->first;
    if (q != nullptr) {
        Scaleform_GFx_Resource_Release(q);
    }
    self->first = other->first;
    self->second = other->second;
    return self;
}
}   // namespace ns_Scaleform_GFx_ResourceBindData_operator_assign

// @f4 0x1420720d0
namespace ns_Scaleform_GFx_AS3_SlotInfo_operator_assign {
namespace Scaleform {
    namespace GFx {
        namespace AS3 {
            class VMAbcFile;

            namespace Instances {
                namespace fl {
                    class Namespace;
                }
            }
            namespace ClassTraits {
                class Traits;
            }
            namespace Abc {
                struct TraitInfo;
            }

            // src: PC_PDB_2019 (class name)
            template <class T>
            class SPtr {
            public:
                SPtr& operator=(const SPtr& other);

                T* pObject;
            };

            // src: PC_PDB_2019 (class and member names, layout)
            class SlotInfo {
            public:
                SlotInfo& operator=(const SlotInfo& other);

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;                                     // 04
                SPtr<const Instances::fl::Namespace> pNs;           // 08
                SPtr<const ClassTraits::Traits> CTraits;            // 10
                SPtr<VMAbcFile> File;                               // 18
                const Abc::TraitInfo* TI;                           // 20
            };

            // src: PC_PDB_2019 0x1420720d0
            SlotInfo& SlotInfo::operator=(const SlotInfo& other)
            {
                if (this != &other) {
                    ReadOnly = other.ReadOnly;
                    DontEnum = other.DontEnum;
                    DontDelete = other.DontDelete;
                    Internal = other.Internal;
                    CppBinding = other.CppBinding;
                    BindType = other.BindType;
                    pNs = other.pNs;
                    CTraits = other.CTraits;
                    File = other.File;
                    TI = other.TI;
                    ValueInd = other.ValueInd;
                }
                return *this;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_operator_assign

// @f4 0x1420721b0
namespace ns_Scaleform_Render_StrokeStyleType_operator_assign {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned __int64 u20;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned __int64 u20;
};

void Scaleform_RefCountImpl_AddRef(unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);

Object* Scaleform_Render_StrokeStyleType_operator_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	unsigned __int64 v0 = apArg1->u18;
	if (v0)
	{
	Scaleform_RefCountImpl_AddRef(v0);
	}
	unsigned __int64 v1 = apThis->u18;
	if (v1)
	{
	Scaleform_RefCountImpl_Release(v1);
	}
	apThis->u18 = apArg1->u18;
	unsigned __int64 v2 = apArg1->u20;
	if (v2)
	{
	Scaleform_RefCountImpl_AddRef(v2);
	}
	unsigned __int64 v3 = apThis->u20;
	if (v3)
	{
	Scaleform_RefCountImpl_Release(v3);
	}
	apThis->u20 = apArg1->u20;
	return apThis;
}
}   // namespace ns_Scaleform_Render_StrokeStyleType_operator_assign

// @f4 0x142072240
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_AS3_Value {
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_AS3_Value(void* apThis)
{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_AS3_Value

// @f4 0x142072260
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_ASString {
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_ASString(void* apThis)
{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_ASString

// @f4 0x142072280
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_ASStringNode {
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASStringNode(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_ASStringNode(void* apThis)
{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASStringNode(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_ASStringNode

// @f4 0x1420722a0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_AS3_Class {
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Class(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_AS3_Class(void* apThis)
{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Class(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_AS3_Class

// @f4 0x1420722c0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_AS3_Instances_Function {
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Instances_Function(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_AS3_Instances_Function(void* apThis)
{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Instances_Function(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_AS3_Instances_Function

// @f4 0x1420722e0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_AS3_Object {
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Object();

void *Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_AS3_Object(void *object) {
  Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Object();
  return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_AS3_Object

// @f4 0x142072300
namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_Scaleform_GFx_ASString {
struct Arg1;
struct Type1_0;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	unsigned __int64 u0;
	char pad08[0x18];
	unsigned int u20;
};

void Scaleform_StringBuffer_AppendString_char_int64(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 Scaleform_operator_shl_Scaleform_StringBuffer_Scaleform_GFx_ASString(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Scaleform_StringBuffer_AppendString_char_int64(auiArg0, apArg1->p0->u0, apArg1->p0->u20);
	return auiArg0;
}
}   // namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_Scaleform_GFx_ASString

// @f4 0x142072330
namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_Scaleform_String {
extern "C" void Scaleform_StringBuffer_AppendString_char_int64(void* self, void* ptr, uint64_t value);

extern "C" void* Scaleform_operator_shl_Scaleform_StringBuffer_Scaleform_String(void* self, uint64_t* handle)
{
    uint64_t raw = *handle;
    uint64_t base = raw & 0xFFFFFFFFFFFFFFFCULL;
    uint8_t* obj = reinterpret_cast<uint8_t*>(base + 0xC);
    uint64_t value = *reinterpret_cast<uint64_t*>(obj - 0xC) & 0x7FFFFFFFFFFFFFFFULL;
    Scaleform_StringBuffer_AppendString_char_int64(self, obj, value);
    return self;
}
}   // namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_Scaleform_String

// @f4 0x142072870
namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_char {
void Scaleform_StringBuffer_AppendString_char_int64(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 Scaleform_operator_shl_Scaleform_StringBuffer_char(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Scaleform_StringBuffer_AppendString_char_int64(auiArg0, auiArg1, auiArg2 | 0xffffffffffffffff);
	return auiArg0;
}
}   // namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_char

// @f4 0x142072a30
namespace ns_Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_operator_eq {
// src: Scaleform SDK (WeakPtr<C> compared with a raw pointer): resolves the weak pointer through its proxy (an
// object whose count dropped to 0 counts as null; a proxy whose object is gone is released and forgotten), then
// compares with the given pointer. Class names reasoned.

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

struct Object
{
    void* vtable;       // 00
    int32_t RefCount;   // 08
};

// src: Scaleform SDK (WeakPtrProxy)
struct WeakPtrProxy142072a30
{
    void Release()
    {
        if (--RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }

    int32_t RefCount;              // 00
    Object* pObject;      // 08
};

// src: Scaleform SDK (WeakPtr<C>)
struct WeakPtr142072a30
{
    bool operator==(Object* p);

    WeakPtrProxy142072a30* pProxy;
};

bool WeakPtr142072a30::operator==(Object* p)
{
    Object* object = 0;
    if (pProxy) {
        if (pProxy->pObject) {
            object = pProxy->pObject;
            if (object->RefCount == 0)
                object = 0;
        } else {
            pProxy->Release();
            pProxy = 0;
        }
    }
    return object == p;
}

}   // Scaleform
}   // namespace ns_Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_operator_eq

// @f4 0x142072cb0
namespace ns_Scaleform_StringDataPtr_operator_eq {
int strncmp_2(const char* a, const char* b, size_t count);

struct StringView
{
    const char* data;   // 0x00
    size_t length;      // 0x08
};

// src: PC_PDB_2019 0x142072cb0
bool Scaleform_StringDataPtr_operator_eq(const StringView& a, const StringView& b)
{
    return b.length == a.length &&
           (b.data == a.data ||
            (a.data && b.data && strncmp_2(a.data, b.data, a.length) == 0));
}
}   // namespace ns_Scaleform_StringDataPtr_operator_eq

// @f4 0x142073a70
namespace ns_Scaleform_GFx_AS3_PropRef_operator_cast_bool {
// The flag word and the low tag byte share their first bytes.
union Flags {
    uint64_t m_uAll;    // +0x00
    uint8_t m_ucLow;    // +0x00
};

// The object holding the flags and the validity mask.  src: reasoned name
struct Self {
    Flags m_kFlags;            // +0x00
    uint8_t m_pad08[8];
    uint8_t m_ucField10;       // +0x10
};

// Tells whether the flags describe a valid state.  src: reasoned name
//
// The early-false layout comes from returning true inside the nested checks
// and false at the end; the shared-byte union keeps the byte test, the qword
// test, and the shifted bit test in the game's order.
bool Scaleform_GFx_AS3_PropRef_operator_cast_bool(Self* self)
{
    if ((self->m_ucField10 & 0x1f) != 0) {
        if (!(self->m_kFlags.m_ucLow & 1) ||
            (self->m_kFlags.m_uAll & ~1ULL) != 0) {
            uint8_t ucBit = (uint8_t)(self->m_kFlags.m_uAll >> 1) & 1;
            if (!ucBit || (self->m_kFlags.m_uAll & ~2ULL) != 0)
                return true;
        }
    }

    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_PropRef_operator_cast_bool

// @f4 0x142073aa0
namespace ns_Scaleform_StringBuffer_operator_cast_char {
extern char string_2;

struct Holder {
    const char* text;  // 00
};

// src: reasoned; the held text, or the shared empty string when it is null. Name unknown.
const char* Scaleform_StringBuffer_operator_cast_char(const Holder* holder)
{
    const char* text = holder->text;
    return text ? text : &string_2;
}
}   // namespace ns_Scaleform_StringBuffer_operator_cast_char

// @f4 0x142073ac0
namespace ns_Scaleform_GFx_AS3_Abc_StringView_operator_Scaleform_StringDataPtr {
void Scaleform_GFx_AS3_Abc_StringView_ToStringDataPtr(void*, void*);

void* Scaleform_GFx_AS3_Abc_StringView_operator_Scaleform_StringDataPtr(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_Abc_StringView_ToStringDataPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_StringView_operator_Scaleform_StringDataPtr

// @f4 0x142074b40
namespace ns_Scaleform_operator_add_char_Scaleform_String {
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};

void Scaleform_String_ctor_char_char_char(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 Scaleform_operator_add_char_Scaleform_String(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2)
{
	Scaleform_String_ctor_char_char_char(auiArg0, auiArg1, (apArg2->u0 & 0xfffffffffffffffc) + 0xc, 0);
	return auiArg0;
}
}   // namespace ns_Scaleform_operator_add_char_Scaleform_String

// @f4 0x142074b70
namespace ns_Scaleform_operator_add_char_Scaleform_GFx_ASString {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


extern Object4* Scaleform_Memory_pGlobalHeap;
void* Scaleform_String_ctor_char(void*, void*);
void* Scaleform_String_ctor_char_u_int64(void*, void*, int);
void* Scaleform_String_operator_add_Scaleform_String(void*, void*, void*);

void* Scaleform_operator_add_char_Scaleform_GFx_ASString(void* apArg1, void* apArg2, Object* apArg3)
{
    void* tmp;
    void* tmp2;
    auto t1 = apArg3->m0->m0;
    void* result = Scaleform_String_ctor_char_u_int64(&tmp, t1, apArg3->m0->m20);
    void* result2 = Scaleform_String_ctor_char(&tmp2, apArg2);
    Scaleform_String_operator_add_Scaleform_String(result2, apArg1, result);
    Object3* sub = (Object3*)(((unsigned __int64)tmp2) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    Object5* sub2 = (Object5*)(0xfffffffffffffffc & ((unsigned __int64)tmp));
    if (0 == _InterlockedDecrement((long*)&sub2->m8))
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_operator_add_char_Scaleform_GFx_ASString

// @f4 0x142074d60
namespace ns_Scaleform_FixedSizeHash_Scaleform_GFx_ASString_operator_call {
uint64_t Scaleform_FixedSizeHash_Scaleform_GFx_ASString_operator_call(const void* object, const uint8_t* source)
{
    uint64_t hash = 0x1505;
    uint64_t count = 8;
    do {
        uint8_t value = source[--count];
        hash = hash * 0x1003f + value;
    } while (count != 0);
    return hash;
}
}   // namespace ns_Scaleform_FixedSizeHash_Scaleform_GFx_ASString_operator_call

// @f4 0x142074d90
namespace ns_Scaleform_FixedSizeHash_Scaleform_GFx_AS3_Abc_MbiInd_operator_call {
uint64_t Scaleform_FixedSizeHash_Scaleform_GFx_AS3_Abc_MbiInd_operator_call(const void* object, const uint8_t* source)
{
    uint64_t hash = 0x1505;
    uint64_t count = 4;
    do {
        uint8_t value = source[--count];
        hash = hash * 0x1003f + value;
    } while (count != 0);
    return hash;
}
}   // namespace ns_Scaleform_FixedSizeHash_Scaleform_GFx_AS3_Abc_MbiInd_operator_call

// @f4 0x142074dc0
namespace ns_Scaleform_IdentityHash_int_operator_call {
__int64 Scaleform_IdentityHash_int_operator_call(const void* context, const int* value)
{
    return *value;
}
}   // namespace ns_Scaleform_IdentityHash_int_operator_call

// @f4 0x142074dd0
namespace ns_Scaleform_IdentityHash_Scaleform_GFx_MovieDefImpl_operator_call {
__int64 Scaleform_IdentityHash_Scaleform_GFx_MovieDefImpl_operator_call(const void* context, const __int64* value)
{
    return *value;
}
}   // namespace ns_Scaleform_IdentityHash_Scaleform_GFx_MovieDefImpl_operator_call

// @f4 0x142074de0
namespace ns_Scaleform_GFx_ASStringHashFunctor_operator_call {
struct Node
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int value;
};
struct Record
{
    Node* target;
};
unsigned int Scaleform_GFx_ASStringHashFunctor_operator_call(const void* context, const Record* record)
{
    return record->target->value;
}
}   // namespace ns_Scaleform_GFx_ASStringHashFunctor_operator_call

// @f4 0x142074df0
namespace ns_Scaleform_GFx_AS3_ASStringNodeHashFunc_operator_call {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
};
int Scaleform_GFx_AS3_ASStringNodeHashFunc_operator_call(const void* context, const Record* record)
{
    return record->unk1c;
}
}   // namespace ns_Scaleform_GFx_AS3_ASStringNodeHashFunc_operator_call

// @f4 0x142074e00
namespace ns_Scaleform_GFx_AS3_ASStringNodePtrHashFunc_operator_call {
struct Node
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int value;
};
struct Record
{
    Node* target;
};
unsigned int Scaleform_GFx_AS3_ASStringNodePtrHashFunc_operator_call(const void* context, const Record* record)
{
    return record->target->value;
}
}   // namespace ns_Scaleform_GFx_AS3_ASStringNodePtrHashFunc_operator_call

// @f4 0x142074e10
namespace ns_Scaleform_GFx_AS3_Object_DynAttrsKey_HashFunctor_operator_call {
// An object whose low 24 bits of the word at +0x1c are an index or id.
struct PackedId
{
	void* unk00;
	void* unk08;
	void* unk10;
	unsigned int unk18;
	unsigned int m_packed;  // 1c
};

// An object holding a pointer to such an object at +8.
struct PackedIdRef
{
	void* unk00;
	PackedId* m_target;  // 08
};

// Returns the low 24 bits of the target's packed word; the first argument is not read.
unsigned int Scaleform_GFx_AS3_Object_DynAttrsKey_HashFunctor_operator_call(void* a_unused, const PackedIdRef& a_ref)
{
	return a_ref.m_target->m_packed & 0xFFFFFF;
}
}   // namespace ns_Scaleform_GFx_AS3_Object_DynAttrsKey_HashFunctor_operator_call

// @f4 0x142074e20
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_HashFunctor_operator_call_AS3_All {
struct Inner2 {
    uint64_t unk00;       // 0x00
    uint64_t unk08;       // 0x08
    uint64_t unk10;       // 0x10
    uint32_t unk18;       // 0x18
    uint32_t field0x1c;   // 0x1c
};

struct Inner {
    uint64_t unk00;       // 0x00
    uint64_t unk08;       // 0x08
    uint64_t unk10;       // 0x10
    uint64_t unk18;       // 0x18
    uint64_t unk20;       // 0x20
    int64_t field0x28;    // 0x28
    uint64_t unk30;       // 0x30
    Inner2* field0x38;    // 0x38
};

struct Outer {
    uint64_t unk00;       // 0x00
    uint64_t unk08;       // 0x08
    uint64_t unk10;       // 0x10
    uint32_t unk18;       // 0x18
    uint32_t field0x1c;   // 0x1c
};

struct ArgType {
    Outer* field0;        // 0x00
    Inner* field8;        // 0x08
};

struct SomeClass {
    long long Scaleform_GFx_AS3_MultinameHash_Key_HashFunctor_operator_call_AS3_All(ArgType* arg2);
};

long long SomeClass::Scaleform_GFx_AS3_MultinameHash_Key_HashFunctor_operator_call_AS3_All(ArgType* arg2) {
    int64_t rax = arg2->field8->field0x28;
    rax = (rax << 60) >> 60;
    rax = (uint32_t)rax;
    int64_t rcx = (uint32_t)(arg2->field8->field0x38->field0x1c & 0xffffffu) << 2;
    rax ^= rcx;
    int64_t rdx = (uint32_t)arg2->field0->field0x1c & 0xffffffu;
    rax ^= rdx;
    return rax;
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_HashFunctor_operator_call_AS3_All

// @f4 0x142074e60
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_HashFunctor_operator_call_Scaleform_GFx_AS3_MultinameHash_bool_2_Key {
struct RefNode {
    uint8_t unknown000[0x1c];
    uint32_t unknown01c : 24;
};

struct MainNode {
    uint8_t unknown000[0x28];
    int64_t unknown028 : 4;
    uint8_t unknown030[0x8];
    RefNode* unknown038;
};

struct NodePair {
    RefNode* unknown000;
    MainNode* unknown008;
};

uint64_t Scaleform_GFx_AS3_MultinameHash_Key_HashFunctor_operator_call_Scaleform_GFx_AS3_MultinameHash_bool_2_Key(void* context, const NodePair* pair)
{
    const MainNode* mainNode = pair->unknown008;
    uint64_t hash = (uint64_t)(uint32_t)mainNode->unknown028 ^
                    (uint64_t)((uint32_t)mainNode->unknown038->unknown01c << 2);
    hash ^= (uint64_t)(uint32_t)pair->unknown000->unknown01c;
    return hash;
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_HashFunctor_operator_call_Scaleform_GFx_AS3_MultinameHash_bool_2_Key

// @f4 0x142074ea0
namespace ns_Scaleform_GFx_AS3_Value_HashFunctor_operator_call {
// Scaleform::GFx::AS3::Value::HashFunctor::operator()  // src: PDB 1.10.155

struct HashedObject {
    unsigned char reserved[0x1c];
    uint32_t hashFlags;
};

struct HashedString {
    unsigned char chars[48];
};

struct HashedValue {
    uint32_t flags;
    unsigned char reserved[12];
    union {
        uint8_t boolValue;
        uint32_t intValue;
        double doubleValue;
        const void* pointerValue;
        const HashedString* stringValue;
        const HashedObject* objectValue;
    } value;
    const void* extra;
};

static inline int64_t HashBytesBackward(const void* data, size_t size)
{
    const unsigned char* bytes = static_cast<const unsigned char*>(data);
    int64_t hash = 5381;
    while (size-- != 0) {
        hash = hash * 65599 + bytes[size];
    }
    return hash;
}

int64_t Scaleform_GFx_AS3_Value_HashFunctor_operator_call(const void*, const HashedValue& v)
{
    const int kind = static_cast<int>(v.flags & 0x1f);
    int64_t hash = 0;

    switch (kind) {
    case 1:
        hash = v.value.boolValue != 0;
        break;
    case 2:
    case 3: {
        uint32_t bits = v.value.intValue;
        hash = HashBytesBackward(&bits, sizeof(bits));
        break;
    }
    case 4: {
        double bits = v.value.doubleValue;
        hash = HashBytesBackward(&bits, sizeof(bits));
        break;
    }
    case 10:
        if (v.value.objectValue) {
            hash = v.value.objectValue->hashFlags & 0xffffff;
        }
        break;
    case 7: {
        uint32_t bits = v.value.intValue;
        const void* other = v.extra;
        hash = HashBytesBackward(&bits, sizeof(bits)) ^ HashBytesBackward(&other, sizeof(other));
        break;
    }
    case 17: {
        uint32_t bits = v.value.intValue;
        const void* other = v.extra;
        hash = HashBytesBackward(&bits, sizeof(bits)) ^ HashBytesBackward(&other, sizeof(other));
        break;
    }
    case 5:
        hash = HashBytesBackward(v.value.stringValue, 48);
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        if (v.value.pointerValue) {
            const void* pointer = v.value.pointerValue;
            hash = HashBytesBackward(&pointer, sizeof(pointer));
        }
        break;
    case 16: {
        const void* other = v.extra;
        hash = HashBytesBackward(v.value.stringValue, 48) ^ HashBytesBackward(&other, sizeof(other));
        break;
    }
    default:
        break;
    }

    return hash + kind;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_HashFunctor_operator_call

// @f4 0x142075150
namespace ns_Scaleform_Render_Matrix2x4_float_operator_mul_assign {
void Scaleform_Render_Matrix2x4_float_Prepend();

void Scaleform_Render_Matrix2x4_float_operator_mul_assign(void)
{
    Scaleform_Render_Matrix2x4_float_Prepend();
    return;
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_operator_mul_assign

// @f4 0x142075160
namespace ns_Scaleform_GFx_ASString_operator_add_assign_Scaleform_GFx_ASString {
void Scaleform_GFx_ASString_Append_Scaleform_GFx_ASString();

void Scaleform_GFx_ASString_operator_add_assign_Scaleform_GFx_ASString(void)
{
    Scaleform_GFx_ASString_Append_Scaleform_GFx_ASString();
    return;
}
}   // namespace ns_Scaleform_GFx_ASString_operator_add_assign_Scaleform_GFx_ASString

// @f4 0x142075170
namespace ns_Scaleform_GFx_ASString_operator_add_assign_char {
// Reasoned: appends a C string (its length from strlen).
struct Scaleform_GFx_ASString_operator_add_assign_char_String
{
    void Scaleform_GFx_ASString_Append_char_u_int64(const char* text, uint64_t length);
    void Scaleform_GFx_ASString_operator_add_assign_char(const char* text);
};

void Scaleform_GFx_ASString_operator_add_assign_char_String::Scaleform_GFx_ASString_operator_add_assign_char(const char* text)
{
    Scaleform_GFx_ASString_Append_char_u_int64(text, strlen(text));
}
}   // namespace ns_Scaleform_GFx_ASString_operator_add_assign_char

// @f4 0x142075190
namespace ns_Scaleform_GFx_AS3_AbsoluteIndex_operator_add_assign {
void Scaleform_GFx_AS3_AbsoluteIndex_operator_add_assign(unsigned __int64* destination, unsigned __int64 value)
{
    *destination += value;
}
}   // namespace ns_Scaleform_GFx_AS3_AbsoluteIndex_operator_add_assign

// @f4 0x1420751a0
namespace ns_Scaleform_StringBuffer_operator_add_assign_Scaleform_String {
uint64_t Scaleform_StringBuffer_AppendString_char_int64(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_StringBuffer_operator_add_assign(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(((value1 & 0xfffffffffffffffcULL) + 12) - 0xc);
    return Scaleform_StringBuffer_AppendString_char_int64(arg1, ((value1 & 0xfffffffffffffffcULL) + 12), (value2 & 0x7fffffffffffffffULL), arg4);
}
}   // namespace ns_Scaleform_StringBuffer_operator_add_assign_Scaleform_String

// @f4 0x1420751d0
namespace ns_Scaleform_StringBuffer_operator_add_assign_char {
extern void Scaleform_StringBuffer_AppendString_char_int64(void* buffer, const char* text, unsigned __int64 length);

// src: reasoned - appends a null-terminated string using the helper's length sentinel.
void AppendNullTerminatedText(void* buffer, const char* text)
{
    Scaleform_StringBuffer_AppendString_char_int64(buffer, text, ~0ULL);
}
}   // namespace ns_Scaleform_StringBuffer_operator_add_assign_char

// @f4 0x1420751dc
namespace ns_Scaleform_GFx_AS3_AvmBitmap_vector_deleting_dtor {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmBitmapPrimaryBase {
    virtual ~AvmBitmapPrimaryBase();
    char pad[0x10];
};

struct AvmBitmapSecondaryBase {
    virtual ~AvmBitmapSecondaryBase();
};

class AvmBitmap : public AvmBitmapPrimaryBase, public AvmBitmapSecondaryBase {
public:
    // src: RTTI 0x1420751dc
    virtual ~AvmBitmap();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmBitmap>();
}   // namespace ns_Scaleform_GFx_AS3_AvmBitmap_vector_deleting_dtor

// @f4 0x1420751f4
namespace ns_Scaleform_GFx_AS3_AvmButton_vector_deleting_dtor {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmButtonPrimaryBase {
    virtual ~AvmButtonPrimaryBase();
    char pad[0x30];
};

struct AvmButtonSecondaryBase {
    virtual ~AvmButtonSecondaryBase();
};

class AvmButton : public AvmButtonPrimaryBase, public AvmButtonSecondaryBase {
public:
    // src: RTTI 0x1420751f4
    virtual ~AvmButton();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmButton>();
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_vector_deleting_dtor

// @f4 0x142075200
namespace ns_Scaleform_GFx_AS3_AvmButton_vector_deleting_dtor_2 {
namespace Scaleform {
namespace GFx {
class InteractiveObject {};
class Button : public InteractiveObject {};

class AvmButtonBase
{
public:
    virtual ~AvmButtonBase();
};

namespace AS3 {
// src: reasoned from the interactive object's properties and secondary base position
class AvmInteractiveObj
{
public:
    explicit AvmInteractiveObj(InteractiveObject* object);
    virtual ~AvmInteractiveObj();

private:
    InteractiveObject* displayObject;
    class MovieRoot* movieRoot;
    class Object* scriptObject;
    class AppDomain* appDomain;
    class Class* scriptClass;
    class AvmInteractiveObj* parent;
    class AvmInteractiveObj* playListNext;
    unsigned int mouseOverCount;
    unsigned int flags;
};

// src: PC_PDB_2019 0x142076620
// The AvmButtonBase destructor entry adjusts back to the complete button.
class AvmButton : public AvmInteractiveObj, public AvmButtonBase
{
public:
    explicit AvmButton(Button* button);
    virtual ~AvmButton();
};

AvmButton::AvmButton(Button* button) : AvmInteractiveObj(button)
{
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_vector_deleting_dtor_2

// @f4 0x14207520c
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_vector_deleting_dtor {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmDisplayObjContainerPrimaryBase {
    virtual ~AvmDisplayObjContainerPrimaryBase();
    char pad[0x30];
};

struct AvmDisplayObjContainerSecondaryBase {
    virtual ~AvmDisplayObjContainerSecondaryBase();
};

class AvmDisplayObjContainer : public AvmDisplayObjContainerPrimaryBase, public AvmDisplayObjContainerSecondaryBase {
public:
    // src: RTTI 0x14207520c
    virtual ~AvmDisplayObjContainer();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmDisplayObjContainer>();
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_vector_deleting_dtor

// @f4 0x142075218
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_vector_deleting_dtor_2 {
namespace Scaleform {
namespace GFx {
class InteractiveObject;
class AvmDisplayObjContainerBase
{
public:
    virtual ~AvmDisplayObjContainerBase();
};

namespace AS3 {
// src: reasoned layout of the interactive object preceding the container interface.
class AvmInteractiveObj
{
public:
    explicit AvmInteractiveObj(InteractiveObject* object);
    virtual ~AvmInteractiveObj();
    InteractiveObject* pDispObj;
    class MovieRoot* pMovieRoot;
    class Object* pAS3Obj;
    class Traits* pTraits;
    class ApplicationDomain* pAppDomain;
    class EventHandlers* pHandlers;
    const char* pClassName;
    unsigned int Flags;
    unsigned int MouseState;
};

static_assert(sizeof(AvmInteractiveObj) == 0x48, "Container interface offset");

// src: PC_PDB_2019 0x1420766e0
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
public:
    template <class T>
    explicit AvmDisplayObjContainer(T* object) : AvmInteractiveObj(object) {}

    virtual ~AvmDisplayObjContainer();
};

// src: PC_PDB_2019 0x142075218
// The secondary interface shares the container's virtual destructor.
template AvmDisplayObjContainer::AvmDisplayObjContainer(InteractiveObject*);
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_vector_deleting_dtor_2

// @f4 0x142075224
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_vector_deleting_dtor {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmInteractiveObjPrimaryBase {
    virtual ~AvmInteractiveObjPrimaryBase();
    char pad[0x30];
};

struct AvmInteractiveObjSecondaryBase {
    virtual ~AvmInteractiveObjSecondaryBase();
};

class AvmInteractiveObj : public AvmInteractiveObjPrimaryBase, public AvmInteractiveObjSecondaryBase {
public:
    // src: RTTI 0x142075224
    virtual ~AvmInteractiveObj();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmInteractiveObj>();
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_vector_deleting_dtor

// @f4 0x142075254
namespace ns_Scaleform_GFx_AS3_AvmLoader_vector_deleting_dtor {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmLoaderPrimaryBase {
    virtual ~AvmLoaderPrimaryBase();
    char pad[0x10];
};

struct AvmLoaderSecondaryBase {
    virtual ~AvmLoaderSecondaryBase();
};

class AvmLoader : public AvmLoaderPrimaryBase, public AvmLoaderSecondaryBase {
public:
    // src: RTTI 0x142075254
    virtual ~AvmLoader();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmLoader>();
}   // namespace ns_Scaleform_GFx_AS3_AvmLoader_vector_deleting_dtor

// @f4 0x142075260
namespace ns_Scaleform_GFx_AS3_AvmMovieClip_vector_deleting_dtor {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmMovieClipPrimaryBase {
    virtual ~AvmMovieClipPrimaryBase();
    char pad[0x30];
};

struct AvmMovieClipSecondaryBase {
    virtual ~AvmMovieClipSecondaryBase();
};

class AvmMovieClip : public AvmMovieClipPrimaryBase, public AvmMovieClipSecondaryBase {
public:
    // src: RTTI 0x142075260
    virtual ~AvmMovieClip();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmMovieClip>();
}   // namespace ns_Scaleform_GFx_AS3_AvmMovieClip_vector_deleting_dtor

// @f4 0x14207526c
namespace ns_Scaleform_GFx_AS3_AvmMovieClip_vector_deleting_dtor_2 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmMovieClipPrimaryBase {
    virtual ~AvmMovieClipPrimaryBase();
    char pad[0x40];
};

struct AvmMovieClipSecondaryBase {
    virtual ~AvmMovieClipSecondaryBase();
};

class AvmMovieClip : public AvmMovieClipPrimaryBase, public AvmMovieClipSecondaryBase {
public:
    // src: RTTI 0x14207526c
    virtual ~AvmMovieClip();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmMovieClip>();
}   // namespace ns_Scaleform_GFx_AS3_AvmMovieClip_vector_deleting_dtor_2

// @f4 0x142075278
namespace ns_Scaleform_GFx_AS3_AvmMovieClip_vector_deleting_dtor_3 {
namespace Scaleform {
namespace GFx {

class Sprite;
class DisplayObject;
class ASString;
class AvmSpriteBase
{
public:
    virtual ~AvmSpriteBase();
};

namespace AS3 {

class MovieRoot;
class VMAppDomain;
class Value;
namespace Instances {
namespace fl_display {
class DisplayObject;
}
}

// src: reasoned layout from the display object and sprite interfaces.
// Only the total size of the primary base is known.
class AvmSpritePrimary
{
public:
    virtual ~AvmSpritePrimary();

private:
    DisplayObject* displayObject;
    Instances::fl_display::DisplayObject* as3Object;
    MovieRoot* movieRoot;
    VMAppDomain* appDomain;
    ASString* className;
    unsigned int flags;
    unsigned int mouseOverCount;
    Value* frameScripts;
    size_t frameScriptCount;
    size_t frameScriptCapacity;
};

class AvmSprite : public AvmSpritePrimary, public AvmSpriteBase
{
public:
    explicit AvmSprite(Sprite* sprite);
    virtual ~AvmSprite();
};

// src: PC_PDB_2019 0x1420767f0
// The secondary interface shares AvmMovieClip's deleting destructor.
class AvmMovieClip : public AvmSprite
{
public:
    explicit AvmMovieClip(Sprite* sprite);
    virtual ~AvmMovieClip();
};

// src: PC_PDB_2019 0x1422ed9f0
AvmMovieClip::AvmMovieClip(Sprite* sprite) : AvmSprite(sprite)
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_AvmMovieClip_vector_deleting_dtor_3

// @f4 0x142075284
namespace ns_Scaleform_GFx_AS3_AvmSprite_vector_deleting_dtor {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase {
    virtual ~AvmSpritePrimaryBase();
    char pad[0x30];
};

struct AvmSpriteSecondaryBase {
    virtual ~AvmSpriteSecondaryBase();
};

class AvmSprite : public AvmSpritePrimaryBase, public AvmSpriteSecondaryBase {
public:
    // src: RTTI 0x142075284
    virtual ~AvmSprite();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_vector_deleting_dtor

// @f4 0x142075290
namespace ns_Scaleform_GFx_AS3_AvmSprite_vector_deleting_dtor_2 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase {
    virtual ~AvmSpritePrimaryBase();
    char pad[0x40];
};

struct AvmSpriteSecondaryBase {
    virtual ~AvmSpriteSecondaryBase();
};

class AvmSprite : public AvmSpritePrimaryBase, public AvmSpriteSecondaryBase {
public:
    // src: RTTI 0x142075290
    virtual ~AvmSprite();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_vector_deleting_dtor_2

// @f4 0x14207529c
namespace ns_Scaleform_GFx_AS3_AvmSprite_vector_deleting_dtor_3 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase {
    virtual ~AvmSpritePrimaryBase();
    char pad[0x48];
};

struct AvmSpriteSecondaryBase {
    virtual ~AvmSpriteSecondaryBase();
};

class AvmSprite : public AvmSpritePrimaryBase, public AvmSpriteSecondaryBase {
public:
    // src: RTTI 0x14207529c
    virtual ~AvmSprite();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_vector_deleting_dtor_3

// @f4 0x1420752a8
namespace ns_Scaleform_GFx_AS3_AvmStage_vector_deleting_dtor {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmStagePrimaryBase {
    virtual ~AvmStagePrimaryBase();
    char pad[0x30];
};

struct AvmStageSecondaryBase {
    virtual ~AvmStageSecondaryBase();
};

class AvmStage : public AvmStagePrimaryBase, public AvmStageSecondaryBase {
public:
    // src: RTTI 0x1420752a8
    virtual ~AvmStage();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmStage>();
}   // namespace ns_Scaleform_GFx_AS3_AvmStage_vector_deleting_dtor

// @f4 0x1420752b4
namespace ns_Scaleform_GFx_AS3_AvmStage_vector_deleting_dtor_2 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmStagePrimaryBase {
    virtual ~AvmStagePrimaryBase();
    char pad[0x40];
};

struct AvmStageSecondaryBase {
    virtual ~AvmStageSecondaryBase();
};

class AvmStage : public AvmStagePrimaryBase, public AvmStageSecondaryBase {
public:
    // src: RTTI 0x1420752b4
    virtual ~AvmStage();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmStage>();
}   // namespace ns_Scaleform_GFx_AS3_AvmStage_vector_deleting_dtor_2

// @f4 0x1420752c0
namespace ns_Scaleform_GFx_AS3_AvmTextField_vector_deleting_dtor {
// src: PC_PDB_2019 0x1420752c0
// The destination identifies the AvmTextField deleting destructor.
// src: reasoned primary base layout from the secondary base position and accessors.
namespace Scaleform {
namespace GFx {
class InteractiveObject {};
class TextField : public InteractiveObject {};

class AvmTextFieldBase
{
public:
    virtual ~AvmTextFieldBase();
};

namespace AS3 {
class VMAppDomain;
class MovieRoot;
namespace Instances { namespace fl_display { class DisplayObject; } }

class AvmInteractiveObj
{
public:
    explicit AvmInteractiveObj(InteractiveObject* object);
    virtual ~AvmInteractiveObj();

private:
    InteractiveObject* pDispObj;
    Instances::fl_display::DisplayObject* pAS3Obj;
    VMAppDomain* pAppDomain;
    MovieRoot* pMovieRoot;
    const char* pClassName;
    unsigned int flags;
};

class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
{
public:
    template <class T>
    explicit AvmTextField(T* field) : AvmInteractiveObj(field) {}
    virtual ~AvmTextField();
};

// Instantiate the constructor so both virtual destructor entries are emitted.
template AvmTextField::AvmTextField(TextField* field);
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_vector_deleting_dtor

// @f4 0x1420752cc
namespace ns_Scaleform_GFx_AS3_AvmTextField_vector_deleting_dtor_2 {
namespace Scaleform {
namespace GFx {
    class TextField;

    class AvmTextFieldBase
    {
    public:
        virtual ~AvmTextFieldBase();
    };

    namespace AS3 {
        // src: reasoned primary base layout from the display object interfaces.
        class AvmInteractiveObj
        {
        public:
            explicit AvmInteractiveObj(TextField* field);
            virtual ~AvmInteractiveObj();

        private:
            void* displayObject;
            void* scriptObject;
            void* collectibleObject;
            void* appDomain;
            void* className;
            void* eventHandlers;
            void* parent;
            unsigned int flags;
            unsigned int focusGroup;
        };

        // src: PC_PDB_2019 0x142076900
        // The secondary interface shares the complete object's deleting destructor.
        class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
        {
        public:
            explicit AvmTextField(TextField* field);
            virtual ~AvmTextField();
        };

        // src: PC_PDB_2019 0x14205ee90
        AvmTextField::AvmTextField(TextField* field) : AvmInteractiveObj(field)
        {
        }
    }
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_vector_deleting_dtor_2

// @f4 0x1420752d8
namespace ns_Scaleform_GFx_AS3_FrameCounter_vector_deleting_dtor {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct FrameCounterPrimaryBase {
    virtual ~FrameCounterPrimaryBase();
    char pad[0x10];
};

struct FrameCounterSecondaryBase {
    virtual ~FrameCounterSecondaryBase();
};

class FrameCounter : public FrameCounterPrimaryBase, public FrameCounterSecondaryBase {
public:
    // src: RTTI 0x1420752d8
    virtual ~FrameCounter();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::FrameCounter>();
}   // namespace ns_Scaleform_GFx_AS3_FrameCounter_vector_deleting_dtor

// @f4 0x1420752e4
namespace ns_Scaleform_GFx_AS3_MovieRoot_vector_deleting_dtor {
namespace Scaleform {
namespace GFx {

class ASSupport;
class MovieImpl;

// src: PC_PDB_2019 0x14205dcc0
// src: reasoned layout of the primary base from the secondary interface offset.
class ASMovieRootBase {
public:
    explicit ASMovieRootBase(ASSupport* support);
    virtual ~ASMovieRootBase();

private:
    int refCount;
    ASSupport* support;
    MovieImpl* movie;
    unsigned __int64 flags;
};

namespace AS3 {

// src: reasoned from the second virtual destructor entry.
class MovieRootInterface {
public:
    virtual ~MovieRootInterface();
};

// src: PC_PDB_2019 0x142077310
// The secondary interface shares MovieRoot's deleting destructor.
class MovieRoot : public ASMovieRootBase, public MovieRootInterface {
public:
    template <class Support>
    explicit MovieRoot(Support* support) : ASMovieRootBase(support) {}

    virtual ~MovieRoot();
};

// src: reasoned MovieRoot destructor adjustment for the secondary interface.
// Q14: Instantiate the constructor to emit the secondary virtual table and its thunk.
template MovieRoot::MovieRoot(ASSupport* support);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_vector_deleting_dtor

// @f4 0x1420752f0
namespace ns_Scaleform_GFx_AS3_MovieRoot_vector_deleting_dtor_2 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct MovieRootPrimaryBase {
    virtual ~MovieRootPrimaryBase();
    char pad[0x30];
};

struct MovieRootSecondaryBase {
    virtual ~MovieRootSecondaryBase();
};

class MovieRoot : public MovieRootPrimaryBase, public MovieRootSecondaryBase {
public:
    // src: RTTI 0x1420752f0
    virtual ~MovieRoot();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::MovieRoot>();
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_vector_deleting_dtor_2

// @f4 0x1420752fc
namespace ns_Scaleform_GFx_AS3_ShapeObject_vector_deleting_dtor {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_ShapeObject_scalar_deleting_dtor();
    char pad[0x10];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_ShapeObject_scalar_deleting_dtor();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420752fc
    virtual void Scaleform_GFx_AS3_ShapeObject_scalar_deleting_dtor();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_ShapeObject_vector_deleting_dtor

// @f4 0x142075314
namespace ns_Scaleform_GFx_AS3_Stage_vector_deleting_dtor {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: Reasoned from the secondary base adjustment in the Stage destructor.
struct StagePrimaryBase
{
    virtual ~StagePrimaryBase();
    void* displayObject;
    void* scriptObject;
};

struct StageSecondaryBase
{
    virtual ~StageSecondaryBase();
};

// src: PC_PDB_2019 0x142075314
// The secondary base shares the complete object's deleting destructor.
class Stage : public StagePrimaryBase, public StageSecondaryBase
{
public:
    virtual ~Stage();
    template<class T>
    explicit Stage(T* object)
    {
        displayObject = object;
        scriptObject = nullptr;
    }
};

class DisplayObject;
template Stage::Stage(DisplayObject*);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Stage_vector_deleting_dtor

// @f4 0x142075320
namespace ns_Scaleform_GFx_ASStringNodeHolder_default_ctor_closure {
struct Obj {
    void* m_value;
};

void Scaleform_GFx_ASStringNodeHolder_default_ctor_closure(Obj* self) { self->m_value = 0; }
}   // namespace ns_Scaleform_GFx_ASStringNodeHolder_default_ctor_closure

// @f4 0x142075330
namespace ns_Scaleform_GFx_ASStringHash_Scaleform_GFx_AS3_Value_scalar_deleting_dtor {
extern "C" void Scaleform_HashSetBase_dtor_AS3_All_14(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_GFx_ASStringHash_Scaleform_GFx_AS3_Value_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::Scaleform_GFx_ASStringHash_Scaleform_GFx_AS3_Value_scalar_deleting_dtor(unsigned int flag)
{
    Scaleform_HashSetBase_dtor_AS3_All_14(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_GFx_ASStringHash_Scaleform_GFx_AS3_Value_scalar_deleting_dtor

// @f4 0x142075370
namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All {
extern "C" void* Scaleform_Memory_pGlobalHeap;

typedef void (*FUN_VTABLE_FUNC)(void*, void*);

struct Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_Struct
{
    void* unk00;
};

extern "C" Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_Struct* Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All(Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_Struct* self, uint32_t flags)
{
    void* mgr = Scaleform_Memory_pGlobalHeap;
    FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(
        reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr))[0xc]);
    func(mgr, self->unk00);

    if ((flags & 1) != 0) {
        void* mgr2 = Scaleform_Memory_pGlobalHeap;
        FUN_VTABLE_FUNC func2 = reinterpret_cast<FUN_VTABLE_FUNC>(
            reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr2))[0xc]);
        func2(mgr2, self);
    }

    return self;
}
}   // namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All

// @f4 0x1420753c0
namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_2 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

typedef void (*FUN_VTABLE_FUNC)(void*, void*);

struct Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_Struct
{
    void* unk00;
};

extern "C" Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_Struct* Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_2(Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_Struct* self, uint32_t flags)
{
    void* mgr = Scaleform_Memory_pGlobalHeap;
    FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(
        reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr))[0xc]);
    func(mgr, self->unk00);

    if ((flags & 1) != 0) {
        void* mgr2 = Scaleform_Memory_pGlobalHeap;
        FUN_VTABLE_FUNC func2 = reinterpret_cast<FUN_VTABLE_FUNC>(
            reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr2))[0xc]);
        func2(mgr2, self);
    }

    return self;
}
}   // namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_2

// @f4 0x142075410
namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_3 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

typedef void (*FUN_VTABLE_FUNC)(void*, void*);

struct Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_Struct
{
    void* unk00;
};

extern "C" Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_Struct* Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_3(Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_Struct* self, uint32_t flags)
{
    void* mgr = Scaleform_Memory_pGlobalHeap;
    FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(
        reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr))[0xc]);
    func(mgr, self->unk00);

    if ((flags & 1) != 0) {
        void* mgr2 = Scaleform_Memory_pGlobalHeap;
        FUN_VTABLE_FUNC func2 = reinterpret_cast<FUN_VTABLE_FUNC>(
            reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr2))[0xc]);
        func2(mgr2, self);
    }

    return self;
}
}   // namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_3

// @f4 0x142075460
namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_4 {
extern "C" void Scaleform_ArrayDataBase_dtor_AS3_All_17(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_4(unsigned int flag);
};

void *ObjectStub::Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_4(unsigned int flag)
{
    Scaleform_ArrayDataBase_dtor_AS3_All_17(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_AS3_All_4

// @f4 0x1420754a0
namespace ns_Scaleform_ArrayPOD_scalar_deleting_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    void* ptr;
};

extern "C" Cls* Scaleform_ArrayPOD_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        void* obj = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtbl[0x60 / 8]);
        fn(obj, p);
    }
    if (flags & 1) {
        void* obj = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtbl[0x60 / 8]);
        fn(obj, self);
    }
    return self;
}
}   // namespace ns_Scaleform_ArrayPOD_scalar_deleting_dtor

// @f4 0x1420754f0
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_scalar_deleting_dtor_AS3_All {
// State bag held by the render context data. // src: PDB 1.10.155
struct StateBag {
	size_t ArraySize;
};

// Render context data mix-in whose scalar deleting destructor this is. // src: PDB 1.10.155
// Name: ContextData_ImplMixin<TreeShape::NodeData,TreeNode::NodeData>::`scalar deleting destructor'. // src: PDB 1.10.155
struct ContextDataImpl {
	char reserved[0x40];
	StateBag States;
};

extern "C" void Scaleform_Render_StateData_destroyBag_NotEmpty(StateBag* states);
extern "C" void Scaleform_Render_ContextImpl_EntryData_dtor(ContextDataImpl* self);
extern "C" void operator_delete_void(void* ptr);

ContextDataImpl* Scaleform_Render_ContextImpl_ContextData_ImplMixin_scalar_deleting_dtor_AS3_All(ContextDataImpl* self, int flags)
{
	StateBag* states = &self->States;
	if (states->ArraySize != 0)
		Scaleform_Render_StateData_destroyBag_NotEmpty(states);
	Scaleform_Render_ContextImpl_EntryData_dtor(self);
	if ((flags & 1) != 0)
		operator_delete_void(self);
	return self;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_scalar_deleting_dtor_AS3_All

// @f4 0x142075540
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_AS3_All {
void FreeDefaultAlignedAllocation(void* p);
void Scaleform_ArrayDataBase_dtor_AS3_All_17(void* object);

class Pool
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Release(void* object);     // 0x60
};

extern Pool* Scaleform_Memory_pGlobalHeap;

class Holder
{
public:
    ~Holder()
    {
        void* p = object;
        if (p)
        {
            if (active)
            {
                active = false;
                Scaleform_ArrayDataBase_dtor_AS3_All_17(p);
                Scaleform_Memory_pGlobalHeap->Release(p);
            }
            object = 0;
        }
        active = false;
    }

    static void operator delete(void* memory) throw()
    {
        FreeDefaultAlignedAllocation(memory);
    }

    void* Scaleform_HashNode_scalar_deleting_dtor_AS3_All(uint32_t flags);

    void* unknown00;    // 0x00
    void* object;       // 0x08
    bool active;        // 0x10
};

void* Holder::Scaleform_HashNode_scalar_deleting_dtor_AS3_All(uint32_t flags)
{
    this->Holder::~Holder();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_AS3_All
