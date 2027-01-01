// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include <type_traits>
#include "shared/AllocatorStub.h"
#include "shared/CountedHandle.h"
#include "shared/CountedObject.h"
#include "shared/GMemoryHeap.h"
#include "shared/Member10_Object.h"
#include "shared/MemoryHeap.h"
#include "shared/ObjectData.h"
#include "shared/ObjectSlot.h"
#include "shared/RefCounted.h"
#include "shared/StringView.h"
#include "shared/TwoPointers.h"
#include "shared/WeakProxy.h"
#include "shared/TargetStruct.h"
#include "shared/ASStringNode.h"
#include "shared/ScaleformHeap.h"
#include "shared/HeldObject.h"
#include "shared/TableEntry.h"
#include "shared/HandleManager.h"
#include "shared/MemberValue.h"
#include "shared/RefObject.h"
#include "shared/Resource.h"
#include "types/Scaleform_GFx_AS3_InstanceTraits_Traits.h"
#include "types/Scaleform_MemoryHeap.h"
#include "types/Scaleform_Render_Image.h"
#include "types/Scaleform_Render_MeshProvider.h"
#include "layout/AS3_AbsoluteIndex.h"
#include "layout/AS3_Tracer.h"
#include "layout/AS3_Value.h"
#include "layout/Abc_MbiInd.h"
#include "layout/ArrayBase_ArrayDataDH_Value.h"
#include "layout/ArrayDH_Catch.h"
#include "layout/ArrayDH_POD_Recalculate.h"
#include "layout/ArrayDH_POD_unsigned_int64.h"
#include "layout/ArrayDH_State.h"
#include "layout/ArrayDH_Value.h"
#include "layout/ArrayDataDH_Catch.h"
#include "layout/ArrayDataDH_Recalculate.h"
#include "layout/ArrayDataDH_State.h"
#include "layout/ArrayDataDH_Value.h"
#include "layout/ArrayDataDH_unsigned_int64.h"
#include "layout/AutoPtr_ArrayLH_WeakPtr_DisplayObject.h"
#include "layout/DisplayObject.h"
#include "layout/HashNode_int.h"
#include "layout/InstanceTraits_Traits.h"
#include "layout/List_Block.h"
#include "layout/Ptr_MovieDefImpl.h"
#include "layout/Ptr_ShapeMeshProvider.h"
#include "layout/StringDataPtr.h"

// @f4 0x142063570  Scaleform/gfx/as3/as3_slot.cpp:45
// src: PDB 1.10.155 name Scaleform::GFx::AS3::SlotInfo::SlotInfo; description (ours): initializes the selected object fields to their observed default values.
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct SlotInfo
{
    char pad0[0x4];
    long Padding01; // +0x4
    uint64_t pNs; // +0x8
    uint64_t CTraits; // +0x10
    uint64_t File; // +0x18
    uint64_t TI; // +0x20
};
}
}
}

uint8_t* Scaleform_GFx_AS3_SlotInfo_ctor(uint8_t* fields) {
    Scaleform::GFx::AS3::SlotInfo* pThis = reinterpret_cast<Scaleform::GFx::AS3::SlotInfo*>(fields);
    *reinterpret_cast<uint32_t*>(fields + 0) = 0xffff8000;
    pThis->Padding01 = 0;
    pThis->pNs = 0;
    pThis->CTraits = 0;
    pThis->File = 0;
    pThis->TI = 0;
    return fields;
}

// @f4 0x142063590  Scaleform/gfx/as3/as3_traits.h:142
namespace ns_Scaleform_GFx_AS3_Slots_ctor {
struct Slots
{
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
};

extern "C" Slots* Scaleform_GFx_AS3_Slots_ctor(Slots* self)
{
    self->FirstOwnSlotNum = 0;
    self->Parent = 0;
    self->VArray_Data_Data = 0;
    self->VArray_Data_Size = 0;
    self->VArray_Data_Policy = 0;
    self->Set = 0;

    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_ctor

// @f4 0x1420635b0  Scaleform/gfx/as3/as3_vmread.h:36
// A range over a 64-byte block: its start and its end.
struct BlockRange
{
	char* VMRef;  // 00
	char* OpStack;    // 08

	BlockRange* Scaleform_GFx_AS3_StackReader_ctor(char* a_block);
};

// Sets the range to the 64 bytes starting at the argument; returns this range.
BlockRange* BlockRange::Scaleform_GFx_AS3_StackReader_ctor(char* a_block)
{
	VMRef = a_block;
	OpStack = a_block + 0x40;
	return this;
}

// @f4 0x1420635c0  Scaleform/gfx/as3/as3_tracer.h:680
struct StackReader;

struct StackReader
{
	unsigned __int64 VMRef;
	unsigned __int64 StateRef;
	unsigned int Num;
};

StackReader* Scaleform_GFx_AS3_TR_StackReader_ctor(StackReader* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->VMRef = auiArg1;
	apThis->StateRef = auiArg2;
	apThis->Num = 0;
	return apThis;
}

// @f4 0x1420635e0  Scaleform/gfx/as3/as3_avmstage.cpp:154
namespace ns_Scaleform_GFx_AS3_Stage_ctor {
struct RefCounted
{
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Stage
{
    void* vtbl;
    uint64_t unk08;
    uint64_t pWeakProxy;
    void* unk18;
    uint8_t unk20[0x4a];
    uint16_t flags6a;
    uint8_t unk6c[0x1c];
    uint16_t flags88;
    uint8_t unk8a[0x86];
    uint64_t pRoot;
    uint64_t FrameCounterObj;
    RefCounted* CurrentStageOrientation;
    uint32_t MouseCursorEventCnt;
};

struct InitValue
{
    uint32_t Id;
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_Stage_vftable_RefCountBaseWeakSupport;
extern uint8_t Scaleform_GFx_AS3_Stage_vftable_LogBase;
extern void Scaleform_GFx_DisplayObjContainer_ctor(Stage* self, uint64_t arg2, uint64_t arg3, uint64_t arg4, const InitValue* init);
extern uint8_t* Scaleform_GFx_InteractiveObject_GetStringManager(Stage* self);
}

Stage* Scaleform_GFx_AS3_Stage_ctor(Stage* self, uint64_t pbindingDefImpl, uint64_t pasRoot, uint64_t pparent, const InitValue* init)
{
    InitValue temp = *init;
    Scaleform_GFx_DisplayObjContainer_ctor(self, pbindingDefImpl, pasRoot, pparent, &temp);

    self->vtbl = &Scaleform_GFx_AS3_Stage_vftable_RefCountBaseWeakSupport;
    (&self->unk18)[0] = &Scaleform_GFx_AS3_Stage_vftable_LogBase;
    self->pRoot = 0;
    self->FrameCounterObj = 0;

    RefCounted* counted = reinterpret_cast<RefCounted*>(Scaleform_GFx_InteractiveObject_GetStringManager(self) + 0x40);
    self->CurrentStageOrientation = counted;
    ++counted->refCount;

    self->MouseCursorEventCnt = 0;
    self->flags6a |= 0x2000;
    self->flags88 |= 1;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Stage_ctor

// @f4 0x142063670  Scaleform/gfx/as3/as3_tracer.cpp:2110
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_GFx_AS3_TR_State_ctor_Tracer {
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
        FixedBitSetDH(unsigned bitsNum, MemoryHeap* heap) : BitsCount(bitsNum)
        {
            const unsigned bytes = (bitsNum + 7) >> 3;
            const AllocInfo info(SID);
            pData = (unsigned char*)heap->Alloc(bytes, &info);
            memset(pData, 0, bytes);
        }

        unsigned char* pData;
        unsigned BitsCount;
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
        T* pdata = p;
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
}   // namespace ns_Scaleform_GFx_AS3_TR_State_ctor_Tracer
#pragma pop_macro("SF_INLINE")

// @f4 0x142063730
namespace ns_Scaleform_GFx_AS3_TR_State_ctor_AS3_All {
struct State;
struct Scaleform_GFx_AS3_TR_State;

struct Member18_Arg1
{
	char Data[0x20];
};

struct Member38_Arg1
{
	char Data[0x20];
};

struct Member58_Arg1
{
	char Data[0x20];
};

struct Member78_Arg1
{
	char data[0x8];
};

struct State
{
	unsigned __int64 pTracer;
	unsigned __int64 BCP;
	unsigned __int64 OpcodeCP;
	Member18_Arg1 k18;
	Member38_Arg1 k38;
	Member58_Arg1 k58;
	Member78_Arg1 k78;
};

struct Member18_Object
{
	char Data[0x20];
};

struct Member38_Object
{
	char Data[0x20];
};

struct Member58_Object
{
	char Data[0x20];
};

struct Member78_Object
{
	char data[0x8];
};

struct Scaleform_GFx_AS3_TR_State
{
	unsigned __int64 pTracer;
	unsigned __int64 BCP;
	unsigned __int64 OpcodeCP;
	Member18_Object k18;
	Member38_Object k38;
	Member58_Object k58;
	Member78_Object k78;
};

void Scaleform_ArrayDataDH_ctor_AS3(void*, void*);
void Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_unsigned_char_341_ctor(void*, void*);

Scaleform_GFx_AS3_TR_State* Scaleform_GFx_AS3_TR_State_ctor(Scaleform_GFx_AS3_TR_State* apThis, State* apArg1)
{
	apThis->pTracer = apArg1->pTracer;
	apThis->BCP = apArg1->BCP;
	apThis->OpcodeCP = apArg1->OpcodeCP;
	Scaleform_ArrayDataDH_ctor_AS3(&apThis->k18, &apArg1->k18);
	Scaleform_ArrayDataDH_ctor_AS3(&apThis->k38, &apArg1->k38);
	Scaleform_ArrayDataDH_ctor_AS3(&apThis->k58, &apArg1->k58);
	Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_unsigned_char_341_ctor(&apThis->k78, &apArg1->k78);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_ctor_AS3_All

// @f4 0x1420637c0  Scaleform/gfx/as3/as3_gc.h:506
namespace ns_Scaleform_GFx_AS3_RefCountCollector_Stats_ctor {
struct Scaleform_GFx_AS3_RefCountCollector_328_Stats;

#pragma pack(push, 1)
struct Scaleform_GFx_AS3_RefCountCollector_328_Stats
{
	unsigned __int64 AdvanceStats;
	unsigned int RootsNumber;
	unsigned __int64 uc;
	unsigned __int64 u14;
};
#pragma pack(pop)

void Scaleform_RefCountImpl_AddRef(unsigned __int64);

Scaleform_GFx_AS3_RefCountCollector_328_Stats* Scaleform_GFx_AS3_RefCountCollector_Stats_ctor(Scaleform_GFx_AS3_RefCountCollector_328_Stats* apThis, unsigned __int64 advanceStats)
{
	if (advanceStats)
	{
	Scaleform_RefCountImpl_AddRef(advanceStats);
	}
	apThis->AdvanceStats = advanceStats;
	apThis->u14 = 0;
	apThis->uc = 0;
	apThis->RootsNumber = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountCollector_Stats_ctor

// @f4 0x142063830  Scaleform/gfx/as3/as3_movieroot.h:658
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct WeakProxy
{
    int RefCount; // +0x0
};
}
}
}

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct Value
{
    unsigned long Flags; // +0x0
    char pad4[0x4];
    uint64_t Bonus; // +0x8
    char pad10[0x8];
    uint64_t value_VS__2; // +0x18
};
}
}
}

namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
    char pad0[0x18];
    unsigned long RefCount; // +0x18
};
}
}

namespace Scaleform
{
namespace GFx
{
struct ASString
{
    uint64_t pNode; // +0x0
};
}
}

extern unsigned char Scaleform_GFx_MovieImpl_StickyVarNode_vftable[];
extern unsigned char Scaleform_GFx_AS3_MovieRoot_StickyVarNode_vftable[];

uint64_t Scaleform_GFx_AS3_MovieRoot_StickyVarNode_ctor(uint64_t self, uint64_t name, uint64_t value, uint8_t permanent)
{
    Scaleform::GFx::AS3::Value* pValue = reinterpret_cast<Scaleform::GFx::AS3::Value*>(value);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_GFx_MovieImpl_StickyVarNode_vftable);
    const uint64_t value131 = reinterpret_cast<Scaleform::GFx::ASString*>(name)->pNode;
    *reinterpret_cast<uint64_t*>(self + 0x8) = value131;
    reinterpret_cast<Scaleform::GFx::ASStringNode*>(value131)->RefCount = (reinterpret_cast<Scaleform::GFx::ASStringNode*>(value131)->RefCount + 1);
    *reinterpret_cast<uint64_t*>(self + 0x10) = 0;
    *reinterpret_cast<uint8_t*>(self + 0x18) = permanent;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_MovieRoot_StickyVarNode_vftable);
    const uint32_t value451 = pValue->Flags;
    *reinterpret_cast<uint32_t*>(self + 0x20) = value451;
    const uint64_t value511 = pValue->Bonus;
    *reinterpret_cast<uint64_t*>(self + 0x28) = value511;
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x30) = value591;
    const uint64_t value671 = pValue->value_VS__2;
    *reinterpret_cast<uint64_t*>(self + 0x38) = value671;
    const uint32_t value751 = pValue->Flags;
    if (!(static_cast<int32_t>((value751 & 0x1f)) <= 9)) {
        if ((static_cast<uint8_t>((value751 >> 9)) & 1) != 0) {
            const uint64_t value961 = pValue->Bonus;
            reinterpret_cast<Scaleform::GFx::AS3::WeakProxy*>(value961)->RefCount = (reinterpret_cast<Scaleform::GFx::AS3::WeakProxy*>(value961)->RefCount + 1);
        } else {
            if ((value751 & 0x1f) != 10) {
                if (!(static_cast<int32_t>((value751 & 0x1f)) <= 10)) {
                    if (!(static_cast<int32_t>((value751 & 0x1f)) <= 15)) {
                        if (!(static_cast<int32_t>((value751 & 0x1f)) > 0x11)) {
                            const uint64_t value1231 = pValue->value_VS__2;
                            if (value1231 != 0) {
                                const uint32_t value1381 = *reinterpret_cast<const uint32_t*>(value1231 + 0x20);
                                *reinterpret_cast<uint32_t*>(value1231 + 0x20) = ((value1381 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value1291 = *reinterpret_cast<const uint64_t*>(value + 0x10);
                        if (value1291 != 0) {
                            const uint32_t value1381 = *reinterpret_cast<const uint32_t*>(value1291 + 0x20);
                            *reinterpret_cast<uint32_t*>(value1291 + 0x20) = ((value1381 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1551 = *reinterpret_cast<const uint64_t*>(value + 0x10);
                *reinterpret_cast<uint32_t*>(value1551 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1551 + 0x18) + 1);
            }
        }
    }
    return self;
}

// @f4 0x1420638e0  Scaleform/kernel/SF_String.h:633

extern "C" TargetStruct* Scaleform_StringDataPtr_ctor_AS3_All(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}

// @f4 0x142063900  Scaleform/kernel/SF_String.h:639
layout::StringDataPtr* Scaleform_StringDataPtr_ctor_String(layout::StringDataPtr* self, uint64_t str)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(str);
    self->pStr = reinterpret_cast<const char*>((value1 & 0xfffffffffffffffcULL) + 12);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(str);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>((value3 & 0xfffffffffffffffcULL));
    self->Size = (value4 & 0x7fffffffffffffffULL);
    return self;
}

// @f4 0x142063930  Scaleform/kernel/SF_String.h:637
namespace ns_Scaleform_StringDataPtr_ctor_char {
struct StringDataPtr
{
    const char* pStr;
    size_t Size;
};

StringDataPtr* Scaleform_StringDataPtr_ctor_char(StringDataPtr* target, const char* pstr)
{
    target->pStr = pstr;
    if (pstr != NULL)
    {
        target->Size = strlen(pstr);
    }
    else
    {
        target->Size = 0;
    }
    return target;
}
}   // namespace ns_Scaleform_StringDataPtr_ctor_char

// @f4 0x142063960  Scaleform/kernel/SF_String.h:635
// Private stand-in (Q5 debt): a two-pointer record.
namespace Scaleform {
struct StringDataPtr {
    void* pStr;
    void* Size;
};
}

// Initializes the record from the two arguments and returns it.
Scaleform::StringDataPtr* Scaleform_StringDataPtr_ctor_uint64(Scaleform::StringDataPtr* self, void* first, void* second)
{
    self->pStr = first;
    self->Size = second;
    return self;
}

// @f4 0x142063970  Scaleform/kernel/SF_String.h:632
TwoPointers* Scaleform_StringDataPtr_ctor_AS3_All_2(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}

// @f4 0x142063980  Scaleform/gfx/as3/as3_stringmanager.cpp:121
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
    ASStringManager* pStringManager;
    const char** pStaticStrings;
};

StringManager::StringManager(ASStringManager* pstrMgr) throw()
{
    pStringManager = pstrMgr;
    pStaticStrings = AS3BuiltinTable;
    pstrMgr->InitBuiltinArray(Builtins, AS3BuiltinTable, 65);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_StringManager_ctor

// @f4 0x142064360  Scaleform/gfx/as3/as3_traits.cpp:178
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
                void* GetGC() const { return GC; }
                MemoryHeap* GetMemoryHeap() const { return MHeap; }

                void* unk00[3];
                void* GC;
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

// @f4 0x1420644b0  Scaleform/gfx/as3/as3_traits.cpp:1432
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_ctor_AS3_All {
struct VM;
struct Traits;

struct VM
{
    int8_t pad0[0x18];
    void* GC; // +0x18
    uint8_t pad20[0x10];
    void* MHeap; // +0x30
};

struct Traits
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x10];
    int RefCount; // +0x20
    uint8_t pad24[0x4];
    void* FirstOwnSlotNum; // +0x28
    void* Parent; // +0x30
    void* VArray_Data_Data; // +0x38
    void* VArray_Data_Size; // +0x40
    void* VArray_Data_Policy; // +0x48
    void* Set; // +0x50
    void* FirstOwnSlotInd; // +0x58
    void* FixedValueSlotNumber; // +0x60
    int MemSize; // +0x68
    uint8_t pad6c[0x4];
    void* Flags; // +0x70
    int TraitsType; // +0x78
    uint8_t pad7c[0x4];
    void* pVM; // +0x80
    void* pConstructor; // +0x88
    void* pParent; // +0x90
    void* pVTable_pObject; // +0x98
    unsigned char pVTable_Owner; // +0xa0
    uint8_t pada1[0x7];
    void* InitScope_Data_Data; // +0xa8
    void* InitScope_Data_Size; // +0xb0
    void* InitScope_Data_Policy; // +0xb8
    void* InitScope_Data_pHeap; // +0xc0
    void* ITraits; // +0xc8
};

extern unsigned char Scaleform_GFx_AS3_Traits_vftable[];
extern unsigned char Scaleform_GFx_AS3_ClassTraits_Traits_vftable[];

Traits* Scaleform_GFx_AS3_ClassTraits_Traits_ctor_AS3_All(Traits* apArg1, VM* vm)
{
    void* value = vm->GC;
    apArg1->RefCount = 1;
    apArg1->m8 = value;
    apArg1->FirstOwnSlotNum = 0;
    apArg1->Parent = 0;
    (&apArg1->VArray_Data_Data)[0] = 0;
    apArg1->VArray_Data_Size = 0;
    apArg1->VArray_Data_Policy = 0;
    apArg1->Set = 0;
    apArg1->m0 = Scaleform_GFx_AS3_Traits_vftable;
    (&apArg1->FirstOwnSlotInd)[0] = 0;
    (&apArg1->Flags)[0] = 0;
    apArg1->FixedValueSlotNumber = 0;
    apArg1->MemSize = 0;
    apArg1->TraitsType = 0;
    apArg1->pVM = vm;
    apArg1->pConstructor = 0;
    apArg1->pParent = 0;
    apArg1->pVTable_pObject = 0;
    apArg1->pVTable_Owner = 1;
    void* value2 = vm->MHeap;
    apArg1->InitScope_Data_Data = 0;
    apArg1->InitScope_Data_Size = 0;
    apArg1->InitScope_Data_Policy = 0;
    (&apArg1->InitScope_Data_pHeap)[0] = value2;
    apArg1->RefCount |= 0x8000000;
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_Traits_vftable;
    (&apArg1->ITraits)[0] = 0;
    (*(__int64*)&apArg1->Flags) |= 0x20;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_ctor_AS3_All

// @f4 0x142064560  Scaleform/gfx/as3/as3_traits.cpp:1399
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            struct VM
            {
                char pad0[0x1A0];
                __int64 CurrentDomain; // +0x1A0
            };
        }
    }
}

struct VM_vol
{
    uint8_t pad0[0xf0];
    volatile __int64 mf0;
};

struct Traits
{
    void* volatile m0;
    uint8_t pad0[0x68];
    int64_t Flags;
    uint8_t pad78[0x10];
    void* pConstructor;
    void* pParent;
    uint8_t pad98[0x30];
    void* volatile ITraits;

    Traits* Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(__int64 a1, __int64 a2);
};

extern char Scaleform_GFx_AS3_ClassTraits_Traits_vftable[];
extern unsigned char Scaleform_GFx_AS3_VMAppDomain_Enabled[];
void Scaleform_GFx_AS3_Traits_ctor(Traits*, __int64, __int64, unsigned char, unsigned char);
void Scaleform_GFx_AS3_Traits_Add2VT_ClassInfo(Traits*, __int64, __int64);
void Scaleform_GFx_AS3_Traits_AddSlot(Traits*, __int64);
void Scaleform_GFx_AS3_ClassTraits_Traits_RegisterSlots(Traits*);
__int64 Scaleform_GFx_AS3_Traits_RetrieveParentClassTraits(__int64, __int64, __int64);
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(void*, __int64);

static inline __int64 GetParent(__int64 a1)
{
    __int64 v1008 = ((VM_vol*)a1)->mf0;
    __int64 v1009 = *(__int64*)((char*)(a1) + 264);
    __int64 v1010 = v1008 - 1;
    __int64 v1012 = (unsigned int)v1010 & 63u;
    __int64 v1013 = (__int64)((unsigned __int64)v1010 >> 6);
    __int64 v1014 = v1012 * 136;
    __int64 v1015 = *(__int64*)(v1009 + v1013 * 8);
    __int64 v1016 = *(__int64*)(v1015 + v1014 + 40);
    return *(__int64*)(v1016 + 48);
}

Traits* Traits::Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(__int64 vm, __int64 ci)
{
    __int64 v1005;
    __int64 v1006;
    Traits* v1007;
    __int64 v1017;
    __int64 retrieveParentClassTraits;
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
    v1005 = ci;
    v1006 = vm;
    v1007 = this;
    v1017 = (*(__int64*)((char*)(vm) + 240) != 0 && *Scaleform_GFx_AS3_VMAppDomain_Enabled != 0)
        ? GetParent(vm)
        : ((Scaleform::GFx::AS3::VM*)vm)->CurrentDomain;
    retrieveParentClassTraits = Scaleform_GFx_AS3_Traits_RetrieveParentClassTraits(v1006, v1005, v1017);
    Scaleform_GFx_AS3_Traits_ctor(v1007, v1006, retrieveParentClassTraits, 1, 0);
    v1007->m0 = (void*)&Scaleform_GFx_AS3_ClassTraits_Traits_vftable;
    v1007->ITraits = 0;
    v1051 = *(__int64*)((char*)(v1006) + 464);
    v1052 = *(__int64*)((char*)(v1051) + 200);
    if (*(__int64*)((char*)(v1052) + 136) == 0) {
        v1053 = *(__int64*)((char*)(v1052));
        v1054 = v1052;
        ((void (*)(__int64))(*(__int64*)((char*)(v1053) + 80)))(v1054);
    }
    v1068 = *(__int64*)((char*)(v1052) + 136);
    v1069 = &v1007->pConstructor;
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(v1069, v1068);
    v1007->Flags |= 32;
    if (v1007->pParent == 0) {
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
            Scaleform_GFx_AS3_Traits_Add2VT_ClassInfo(v1007, v1005, v1127);
            v1120 = (unsigned char)(v1120 + 1);
            v1141 = (unsigned int)(v1120);
        } while ((int)(v1141) < (int)(v1121));
    }
    return v1007;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo

// @f4 0x1420646d0  Scaleform/gfx/as3/as3_traits.cpp:1421
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_ctor_AS3_All_2 {
struct Traits;
struct VM;
struct ClassClass;
struct Scaleform_GFx_AS3_InstanceTraits_Traits;

struct Traits
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    __int64 Flags; // +0x70
    uint8_t pad78[0x10];
    unsigned char m88; // +0x88
    uint8_t pad89[0x7];
    void* pParent; // +0x90
    uint8_t pad98[0x30];
    void* ITraits; // +0xc8
};

struct VM
{
    uint8_t pad0[0x1d0];
    ClassClass* TraitsClassClass; // +0x1d0
};

struct ClassClass
{
    uint8_t pad0[0xc8];
    Scaleform_GFx_AS3_InstanceTraits_Traits* ITraits; // +0xc8
};

struct Scaleform_GFx_AS3_InstanceTraits_Traits
{
    virtual void ForEachChild_GC();
    virtual void vf1();
    virtual void Finalize_GC();
    virtual void IsGlobal();
    virtual void GetName();
    virtual void GetQualifiedName();
    virtual void GetFixedMemSize();
    virtual void GetFilePtr();
    virtual void SetupSlotValues();
    virtual void GetGlobalObjectScript();
    virtual void* InitOnDemand();
    uint8_t pad8[0x80];
    void* pConstructor_pObject; // +0x88
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_Traits_vftable[];
void* Scaleform_GFx_AS3_Traits_ctor(void*, void*, void*, unsigned char, unsigned char);
void* Scaleform_GFx_AS3_ClassTraits_Traits_RegisterSlots(void*);
void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(void*, void*);

void* Scaleform_GFx_AS3_ClassTraits_Traits_ctor_AS3_All_2(Traits* apArg1, VM* vm, void* pt)
{
    Scaleform_GFx_AS3_Traits_ctor(apArg1, vm, pt, 1, 0);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_Traits_vftable;
    (&apArg1->ITraits)[0] = 0;
    Scaleform_GFx_AS3_InstanceTraits_Traits* value4 = vm->TraitsClassClass->ITraits;
    if (vm->TraitsClassClass->ITraits->pConstructor_pObject == 0)
    {
        void* value2 = vm->TraitsClassClass->ITraits;
        vm->TraitsClassClass->ITraits->InitOnDemand();
        value4 = (Scaleform_GFx_AS3_InstanceTraits_Traits*)value2;
    }
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(&apArg1->m88, value4->pConstructor_pObject);
    apArg1->Flags |= 0x20;
    if (apArg1->pParent == 0)
    {
        Scaleform_GFx_AS3_ClassTraits_Traits_RegisterSlots(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_ctor_AS3_All_2

// @f4 0x142064760  Scaleform/gfx/as3/as3_instance.cpp:38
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

// @f4 0x1420647b0  Scaleform/gfx/as3/as3_udbase.cpp:27
namespace ns_Scaleform_GFx_AS3_Classes_UDBase_ctor {
// Vtable of the derived object.  src: reasoned name
extern "C" char Scaleform_GFx_AS3_Classes_UDBase_vftable[];

// Builds the object from the source description.  src: reasoned name
void Scaleform_GFx_AS3_Class_ctor(void* self, void* source);

// Initialises the derived part from the source description.  src: reasoned name
void Scaleform_GFx_AS3_Traits_ConstructTail(void* source, void* self);

// Object built here.  src: reasoned name
struct UDBase {
    void** vtable;      // +0
};

// Constructs the derived object.  src: reasoned name
UDBase* Scaleform_GFx_AS3_Classes_UDBase_ctor(UDBase* self, void* t)
{
    Scaleform_GFx_AS3_Class_ctor(self, t);
    self->vtable = (void**)Scaleform_GFx_AS3_Classes_UDBase_vftable;
    Scaleform_GFx_AS3_Traits_ConstructTail(t, self);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_UDBase_ctor

// @f4 0x142064800  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:59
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
    vptr = Scaleform_GFx_AS3_UserDefinedFunction_vftable;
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

// @f4 0x1420655d0  Scaleform/gfx/as3/as3_vm.cpp:611
namespace ns_Scaleform_GFx_AS3_VMAbcFile_ctor {
struct VMAbcFile;
struct Scaleform_Ptr_Scaleform_GFx_AS3_Abc_File;
struct Object3;
struct File;

struct VMAbcFile
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int RefCount; // +0x20
    uint8_t pad24[0x74];
    void* File; // +0x98
    void* AbsObjects; // +0xa0
    void* GlobalObjects; // +0xa8
    void* Children_Data_Data; // +0xb0
    void* Children_Data_Size; // +0xb8
    void* Children_Data_Policy; // +0xc0
    void* FunctionTraitsCache; // +0xc8
    unsigned char md0; // +0xd0
};

struct Scaleform_Ptr_Scaleform_GFx_AS3_Abc_File
{
    File* pObject; // +0x0
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct File
{
    uint8_t pad0[0x160];
    void* MethodBodies_Info_Data_Size; // +0x160
};

extern unsigned char Scaleform_GFx_AS3_VMAbcFile_vftable[];
void Scaleform_GFx_AS3_VMFile_ctor(void*, void*, void*, void*);
void Scaleform_GFx_AS3_VM_AddVMAbcFileWeak(void*, void*);
void Scaleform_ArrayData_Resize_MethodInfo(Object3*, void*);
void Scaleform_RefCountImpl_AddRef(void*);

void* Scaleform_GFx_AS3_VMAbcFile_ctor(VMAbcFile* apArg1, void* vm, Scaleform_Ptr_Scaleform_GFx_AS3_Abc_File* file, void* appDomain)
{
    Scaleform_GFx_AS3_VMFile_ctor(apArg1, vm, appDomain, appDomain);
    apArg1->m0 = Scaleform_GFx_AS3_VMAbcFile_vftable;
    if (file->pObject != 0)
    {
        Scaleform_RefCountImpl_AddRef(file->pObject);
    }
    apArg1->File = file->pObject;
    apArg1->AbsObjects = 0;
    apArg1->GlobalObjects = 0;
    apArg1->Children_Data_Data = 0;
    apArg1->Children_Data_Size = 0;
    apArg1->Children_Data_Policy = 0;
    apArg1->FunctionTraitsCache = 0;
    Object3* sub = (Object3*)&apArg1->md0;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0;
    apArg1->RefCount |= 0x2000000;
    Scaleform_ArrayData_Resize_MethodInfo(sub, file->pObject->MethodBodies_Info_Data_Size);
    Scaleform_GFx_AS3_VM_AddVMAbcFileWeak(vm, apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VMAbcFile_ctor

// @f4 0x142065690  Scaleform/gfx/as3/as3_vm.cpp:1767
namespace ns_Scaleform_GFx_AS3_VMAppDomain_ctor {
struct VMAppDomain;

struct VM {
    uint64_t contextState[3];
    void* GC;
    uint64_t graphState[2];
    void* MHeap;
};

struct Scaleform_ArrayLH {
    VMAppDomain** Data_Data;
    size_t Data_Size;
    size_t Data_Policy;

    void Reset()
    {
        Data_Data = 0;
        Data_Size = 0;
        Data_Policy = 0;
    }
};

struct VMAppDomain {
    const void* dispatch;
    void* allocator;
    uint64_t objectState[2];
    uint32_t RefCount;
    VMAppDomain* ParentDomain;
    void* ClassTraitsSet_Entries_mHash_pTable;
    void* ClassTraitsSet_Entries_mHash_pHeap;
    Scaleform_ArrayLH ChildDomains;
};

extern const void* const Scaleform_GFx_AS3_VMAppDomain_vftable[];
void Scaleform_GFx_AS3_VMAppDomain_AddChild(VMAppDomain* parent, VMAppDomain* child);

VMAppDomain* Scaleform_GFx_AS3_VMAppDomain_ctor(VMAppDomain* node, const VM* vm, VMAppDomain* parentDomain)
{
    node->allocator = vm->GC;
    node->RefCount = 1;
    node->dispatch = Scaleform_GFx_AS3_VMAppDomain_vftable;
    node->ParentDomain = 0;
    void* type = vm->MHeap;
    node->ClassTraitsSet_Entries_mHash_pTable = 0;
    node->ClassTraitsSet_Entries_mHash_pHeap = type;
    node->ChildDomains.Reset();
    if (parentDomain)
        Scaleform_GFx_AS3_VMAppDomain_AddChild(parentDomain, node);
    return node;
}
}   // namespace ns_Scaleform_GFx_AS3_VMAppDomain_ctor

// @f4 0x1420656f0  Scaleform/gfx/as3/as3_vm.cpp:440
namespace ns_Scaleform_GFx_AS3_VMFile_ctor {
extern const unsigned char Scaleform_GFx_AS3_VMFile_vftable[];   // VMFile vtable
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_340(void* arrayData, void* allocationTag, size_t newSize);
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
            Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_340(&Data, this, Data.Size + 1);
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

// @f4 0x142065830  Scaleform/gfx/as3/as3_vtable.cpp:39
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

// @f4 0x142065b30  Scaleform/gfx/as3/as3_value.cpp:99
namespace ns_Scaleform_GFx_AS3_Value_ctor_StrongRefType {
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

enum StrongRefType { StrongRefValue };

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
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_StrongRefType

// @f4 0x142065bd0  Scaleform/gfx/as3/as3_value.cpp:64
namespace ns_Scaleform_GFx_AS3_Value_ctor_ASString {
// src: PC_PDB_2019 0x142065bd0

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ASStringData
{
    uint64_t pData;                  // 0x00
    uint64_t pManager;                    // 0x08
    uint8_t pad10[0x8];               // 0x10
    volatile uint32_t RefCount;       // 0x18
};

struct ASString5bd
{
    ASStringData* pNode;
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
    uint64_t p = (uint64_t)v.pNode;
    value0 = p;
    ASStringData* d = v.pNode;
    uint64_t end = d->pManager + 0x68;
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
        ++o->RefCount;
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_ASString

// @f4 0x142065cd0  Scaleform/gfx/as3/as3_value.cpp:78
namespace ns_Scaleform_GFx_AS3_Value_ctor_ASStringNode {
struct Value
{
    uint32_t Flags;                 // 0x00
    uint8_t pad[4];
    uint64_t volatile Bonus;           // 0x08
    uint64_t volatile p10;          // 0x10
    uint64_t volatile value_VS__2;          // 0x18
};
union VU { uint64_t volatile q[2]; uint32_t d[4]; };

// src: PC_PDB_2019 0x142065cd0
Value* Scaleform_GFx_AS3_Value_ctor_ASStringNode(Value* self, ASStringNode* v)
{
    VU vu;
    self->Flags = 0xa;
    self->Bonus = 0;
    self->p10 = (uint64_t)v;
    if (v)
    {
        if ((uint64_t)v == (uint64_t)v->pManager + 0x68)
        {
            uint64_t x = vu.q[1];
            self->p10 = 0;
            self->value_VS__2 = x;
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
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_ASStringNode

// @f4 0x142065d20  Scaleform/gfx/as3/as3_object.cpp:2157
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct Class
{
    char pad0[0x20];
    unsigned long RefCount; // +0x20
};
}
}
}

uint64_t Scaleform_GFx_AS3_Value_ctor_Class(uint64_t self, uint64_t v)
{
    reinterpret_cast<Scaleform::GFx::AS3::Value*>(self)->Flags = 13;
    reinterpret_cast<Scaleform::GFx::AS3::Value*>(self)->Bonus = 0;
    *reinterpret_cast<uint64_t*>(self + 0x10) = v;
    if (v == 0) {
        return self;
    }
    const uint32_t value4 = reinterpret_cast<Scaleform::GFx::AS3::Class*>(v)->RefCount;
    reinterpret_cast<Scaleform::GFx::AS3::Class*>(v)->RefCount = ((value4 + 1) & 0x8fbfffffu);
    return self;
}

// @f4 0x142065d50  Scaleform/gfx/as3/as3_object.cpp:2149
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct Object
{
    char pad0[0x20];
    unsigned long RefCount; // +0x20
};
}
}
}

uint64_t Scaleform_GFx_AS3_Value_ctor_Object(uint64_t self, uint64_t v)
{
    reinterpret_cast<Scaleform::GFx::AS3::Value*>(self)->Flags = 12;
    reinterpret_cast<Scaleform::GFx::AS3::Value*>(self)->Bonus = 0;
    *reinterpret_cast<uint64_t*>(self + 0x10) = v;
    if (v == 0) {
        return self;
    }
    const uint32_t value4 = reinterpret_cast<Scaleform::GFx::AS3::Object*>(v)->RefCount;
    reinterpret_cast<Scaleform::GFx::AS3::Object*>(v)->RefCount = ((value4 + 1) & 0x8fbfffffu);
    return self;
}

// @f4 0x142065d80  Scaleform/gfx/as3/as3_value.h:412
uint64_t Scaleform_GFx_AS3_Value_ctor_ThunkInfo(uint64_t self, uint64_t p, uint64_t f)
{
    Scaleform::GFx::AS3::Value* pThis = reinterpret_cast<Scaleform::GFx::AS3::Value*>(self);
    pThis->Flags = 16;
    pThis->Bonus = 0;
    pThis->value_VS__2 = p;
    *reinterpret_cast<uint64_t*>(self + 0x10) = f;
    if (p == 0) {
        return self;
    }
    const uint32_t value5 = reinterpret_cast<Scaleform::GFx::AS3::Object*>(p)->RefCount;
    reinterpret_cast<Scaleform::GFx::AS3::Object*>(p)->RefCount = ((value5 + 1) & 0x8fbfffffu);
    return self;
}

// @f4 0x142065db0  Scaleform/gfx/as3/as3_value.h:420
namespace ns_Scaleform_GFx_AS3_Value_ctor_long {
struct Target
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint32_t unk10;
    uint32_t unk14;
    void* value_2;
    uint32_t unk20;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t RefCount;
};

Target* Scaleform_GFx_AS3_Value_ctor_long(Target* target, Object* p, long ind, bool super)
{
    target->flags = 0x11;
    target->Bonus = 0;
    target->value_2 = p;
    target->unk10 = ind;

    if (p != 0)
    {
        uint32_t flags = p->RefCount;
        flags = (flags + 1) & 0x8fbfffff;
        p->RefCount = flags;
    }

    target->flags &= 0xfffff7ff;
    target->flags |= (uint32_t)(-(int)super) & 0x800;

    return target;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_long

// @f4 0x142065df0  Scaleform/gfx/as3/as3_value.h:323
namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_All {
struct Scaleform_GFx_AS3_Value
{
	unsigned int Flags;
	char pad04[0x4];
	unsigned __int64 Bonus;
};


Scaleform_GFx_AS3_Value* Scaleform_GFx_AS3_Value_ctor_AS3_All(Scaleform_GFx_AS3_Value* apThis)
{
	apThis->Flags = 0;
	apThis->Bonus = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_All

// @f4 0x142065e00  Scaleform/gfx/as3/as3_value.h:342
namespace ns_Scaleform_GFx_AS3_Value_ctor_bool {
struct Value
{
    uint32_t Flags;
    uint8_t unknown004[4];
    uint64_t Bonus;
    uint8_t unknown010;
};

struct DelayedWrite
{
    Value* target;
    uint8_t value;

    DelayedWrite(Value* target, uint8_t value) : target(target), value(value) {}
    ~DelayedWrite() { target->unknown010 = value; }
};

Value* Scaleform_GFx_AS3_Value_ctor_bool(Value* object, bool v)
{
    object->Flags = 1;
    object->Bonus = 0;
    DelayedWrite delayed(object, v);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_bool

// @f4 0x142065e20  Scaleform/gfx/gfx_player.h:839
namespace ns_Scaleform_GFx_Value_ctor_wchar_t {
struct Scaleform_GFx_Value;

struct Scaleform_GFx_Value
{
	unsigned __int64 pObjectInterface;
	unsigned int Type;
	char pad0c[0x4];
	unsigned __int64 mValue;
};

Scaleform_GFx_Value* Scaleform_GFx_Value_ctor_wchar_t(Scaleform_GFx_Value* apThis, unsigned __int64 ps)
{
	apThis->pObjectInterface = 0;
	apThis->Type = 7;
	apThis->mValue = ps;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_Value_ctor_wchar_t

// @f4 0x142065e40  Scaleform/gfx/as3/as3_valuestack.cpp:241
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ValueRegisterFile
{
    unsigned short ReservedNum; // +0x0
    char pad2[0x6];
    uint64_t pRF; // +0x8
    char pad10[0x8];
    uint64_t pCurrentPage; // +0x18
    uint64_t pReserved; // +0x20
};
}
}
}

uint64_t Scaleform_GFx_AS3_ValueRegisterFile_AllocPage(uint64_t, uint32_t);

uint64_t Scaleform_GFx_AS3_ValueRegisterFile_ctor(uint64_t self)
{
    Scaleform::GFx::AS3::ValueRegisterFile* pThis = reinterpret_cast<Scaleform::GFx::AS3::ValueRegisterFile*>(self);
    pThis->ReservedNum = static_cast<uint16_t>(0);
    pThis->pRF = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
    pThis->pCurrentPage = static_cast<uint64_t>(0);
    pThis->pReserved = static_cast<uint64_t>(0);
    const uint64_t callResult1 = Scaleform_GFx_AS3_ValueRegisterFile_AllocPage(self, 0);
    pThis->pCurrentPage = callResult1;
    *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = static_cast<uint64_t>(0);
    const uint64_t value9 = pThis->pCurrentPage;
    *reinterpret_cast<uint64_t*>(value9 + 0x18) = static_cast<uint64_t>(0);
    const uint64_t value11 = pThis->pCurrentPage;
    pThis->pRF = (value11 + 0x20);
    return self;
}

// @f4 0x142065ea0  Scaleform/gfx/as3/as3_valuestack.cpp:26
namespace ns_Scaleform_GFx_AS3_ValueStack_ctor {
struct Page { char pad00[0x18]; Page* pNext; };   // the members used here

extern "C" Page* Scaleform_GFx_AS3_ValueStack_NewPage(void* self, uint32_t size);
extern "C" void Scaleform_GFx_AS3_ValueStack_Reserve(void* self, uint32_t flag);

struct ValueStack {
    void* pCurrent;
    void* pStack;
    void* pCurrentPage;
    void* pReserved;
};

extern "C" ValueStack* Scaleform_GFx_AS3_ValueStack_ctor(ValueStack* self)
{
    self->pCurrent = reinterpret_cast<void*>(0xffffffffffffffe0ULL);
    self->pStack = nullptr;
    self->pCurrentPage = nullptr;
    self->pReserved = nullptr;
    Page* rax = Scaleform_GFx_AS3_ValueStack_NewPage(self, 0x40);
    self->pCurrentPage = rax;
    rax->pNext = nullptr;
    void* rax2 = self->pCurrentPage;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax2) + 0x20) = nullptr;
    void* rax3 = self->pCurrentPage;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax3) + 0x10) = nullptr;
    void* rax4 = self->pCurrentPage;
    rax4 = (reinterpret_cast<uint8_t*>(rax4) + 0x28);
    self->pStack = rax4;
    rax4 = (reinterpret_cast<uint8_t*>(rax4) - 0x20);
    self->pCurrent = rax4;
    Scaleform_GFx_AS3_ValueStack_Reserve(self, 1);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ValueStack_ctor

// @f4 0x142065f20  Scaleform/gfx/as3/as3_instance.cpp:154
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
    uint64_t pConstructor;
};

struct Void {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy_Capacity;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    uint64_t pVM;
    uint64_t pConstructor;
};

struct VM {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t StringManagerRef;
    uint64_t GC;
    uint64_t UI;
    uint64_t unk28;
    uint64_t MHeap;
    uint64_t XMLSupport_;
    uint64_t OpStack_pCurrent;
    uint64_t OpStack_pStack;
    uint64_t OpStack_pCurrentPage;
    uint64_t OpStack_pReserved;
    uint64_t unk60;
    uint64_t RegisterFile_pRF;
    uint64_t unk70;
    uint64_t RegisterFile_pCurrentPage;
    uint64_t RegisterFile_pReserved;
    uint64_t ScopeStack_Data_Data;
    uint64_t ScopeStack_Data_Size;
    uint64_t ScopeStack_Data_Policy;
    uint64_t ScopeStack_Data_pHeap;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t ExceptionObj_Bonus;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t GlobalObjects_Data_Data;
    uint64_t GlobalObjects_Data_Size;
    uint64_t GlobalObjects_Data_Policy;
    uint64_t unke8;
    uint64_t CallStack_Size;
    uint64_t CallStack_NumPages;
    uint64_t CallStack_MaxPages;
    uint64_t CallStack_Pages;
    uint64_t unk110;
    uint64_t CallStack_DefaultValue_ScopeStackBaseInd;
    uint64_t CallStack_DefaultValue_CP;
    uint64_t CallStack_DefaultValue_pRegisterFile;
    uint64_t CallStack_DefaultValue_pHeap;
    uint64_t CallStack_DefaultValue_pFile;
    uint64_t unk140;
    uint64_t CallStack_DefaultValue_pSavedScope;
    uint64_t CallStack_DefaultValue_OriginationTraits;
    uint64_t CallStack_DefaultValue_pScopeStack;
    uint64_t CallStack_DefaultValue_PrevInitialStackPos;
    uint64_t CallStack_DefaultValue_DefXMLNamespace;
    uint64_t CallStack_DefaultValue_PrevFirstStackPos;
    uint64_t unk178;
    uint64_t CallStack_DefaultValue_Invoker_Bonus;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t SystemDomain;
    uint64_t CurrentDomain;
    uint64_t PublicNamespace;
    uint64_t AS3Namespace;
    uint64_t VectorNamespace;
    uint64_t ProxyNamespace;
    uint64_t XMLNamespace;
    uint64_t TraitsClassClass;
    uint64_t TraitsObject;
};

extern "C" void* Scaleform_GFx_AS3_InstanceTraits_Void_ctor(Void* self, VM* vm)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(self, vm, &Scaleform_GFx_AS3_InstanceTraits_Void_CInfo);
    self->unk00 = (uint64_t)&Scaleform_GFx_AS3_InstanceTraits_Prototype_vftable;
    Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Sub* sub = *(Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Sub**)(vm->TraitsObject + 0xc8);
    if (sub->pConstructor == 0) {
        ((Scaleform::GFx::AS3::InstanceTraits::Traits *)sub)->InitOnDemand();
    }
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr((uint8_t*)self + 0x88, (void*)sub->pConstructor);
    self->unk00 = (uint64_t)&Scaleform_GFx_AS3_InstanceTraits_Void_vftable;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Void_ctor

// @f4 0x142065fb0  Scaleform/gfx/GFx_PlayerImpl.h:356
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
    volatile uint32_t RefCount;  // 8
    uint32_t pad0c;       // 0xc
    ASStringNode* pNode;  // 0x10
    uint8_t data[8];      // 0x18
    WideStringStorage(ASStringNode* pnode);
};

WideStringStorage::WideStringStorage(ASStringNode* pnode)
{
    this->pNode = pnode;
    this->vptr = (uint64_t)Scaleform_RefCountImplCore_vftable;
    this->RefCount = 1;
    this->vptr = (uint64_t)Scaleform_GFx_MovieImpl_WideStringStorage_vftable;
    ++pnode->RefCount;
    ASStringNode* n = this->pNode;
    Scaleform_UTF8Util_DecodeString((uint64_t)&this->data, n->pData, n->Size);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_WideStringStorage_ctor

// @f4 0x142066030  Scaleform/gfx/as3/as3_xmlsupport.cpp:88
namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_ctor {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct XMLSupportImpl
{
    char pad0[0x20];
    unsigned long RefCount; // +0x20
    char pad24[0x4];
    uint8_t Enabled; // +0x28
    char pad29[0x7];
    uint64_t VMRef; // +0x30
    uint64_t TraitsXML; // +0x38
    uint64_t TraitsXMLList; // +0x40
};
}
}
}

typedef uint64_t code_t(...);

extern char Scaleform_GFx_AS3_XMLSupportImpl_vftable[];
void Scaleform_GFx_AS3_MultinameHash_Add(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t * Scaleform_GFx_AS3_ClassTraits_fl_XML_MakeClassTraits(uint64_t *a1);
uint64_t * Scaleform_GFx_AS3_ClassTraits_fl_XMLList_MakeClassTraits(uint64_t *a1, int64_t a2);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

struct ASStringNode
{
    uint8_t pad0[0x18];
    int RefCount;
};

__forceinline void Help_1(uint64_t *& a1, uint64_t& u6)
{
    a1[1] = u6;
}

uint64_t * Scaleform_GFx_AS3_XMLSupportImpl_ctor(uint64_t *self, int64_t vm)
{
  Scaleform::GFx::AS3::XMLSupportImpl* pThis = reinterpret_cast<Scaleform::GFx::AS3::XMLSupportImpl*>(self);
  int64_t * __restrict pl5;
  int64_t h10;
  uint64_t a3;

  uint64_t u6 = *(uint64_t *)(vm + 0x18);
  Help_1(self, u6);
  pThis->RefCount = 1;
  pThis->Enabled = 1;
  pThis->VMRef = vm;
  *self = (uint64_t)(Scaleform_GFx_AS3_XMLSupportImpl_vftable);
  pl5 = (int64_t *)Scaleform_GFx_AS3_ClassTraits_fl_XML_MakeClassTraits(&a3);
  int64_t l3 = *pl5;
  int64_t l2 = *(int64_t *)(0x198 + vm);
  pl5 = *(int64_t **)(l3 + 200);
  int64_t l4 = *(pl5 + 0x19);
  u6 = (**(code_t **)(*pl5 + 0x20))(pl5, &h10);
  int64_t h8 = l3;
  Scaleform_GFx_AS3_MultinameHash_Add(0x30 + l2, u6, l4, (uint64_t)(&h8));
  {
    ASStringNode* node = (ASStringNode*)h10;
    if (--node->RefCount == 0) Scaleform_GFx_ASStringNode_ReleaseNode(node);
  }
  pThis->TraitsXML = l3;
  pl5 = (int64_t *)Scaleform_GFx_AS3_ClassTraits_fl_XMLList_MakeClassTraits(&a3, vm);
  l3 = *pl5;
  l2 = *(int64_t *)(vm + 0x198);
  pl5 = *(int64_t **)(l3 + 200);
  l4 = pl5[0x19];
  u6 = (**(code_t **)(*pl5 + 0x20))(pl5, &h10);
  h8 = l3;
  Scaleform_GFx_AS3_MultinameHash_Add(l2 + 0x30, u6, l4, (uint64_t)(&h8));
  {
    ASStringNode* node = (ASStringNode*)h10;
    if (--node->RefCount == 0) Scaleform_GFx_ASStringNode_ReleaseNode(node);
  }
  pThis->TraitsXMLList = l3;
  return self;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_ctor

// @f4 0x142066170  Scaleform/gfx/as3/as3_vm.h:300
void Scaleform_HashSetBase_dtor_AbcMultinameHash(void*);
void Scaleform_HashSetBase_Clear_AbcMultinameHash(void*);

void Scaleform_GFx_AS3_AbcMultinameHash_dtor(void* apArg1)
{
    Scaleform_HashSetBase_Clear_AbcMultinameHash(apArg1);
    Scaleform_HashSetBase_dtor_AbcMultinameHash(apArg1);
}

// @f4 0x1420661b0
namespace ns_Scaleform_Array_dtor_AS3 {
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* first, void* second);

struct MemoryHeap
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
    virtual void Free(void* entry);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Array_dtor_AS3(ObjectData* object)
{
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        Scaleform_Memory_pGlobalHeap->Free(entry);
}
}   // namespace ns_Scaleform_Array_dtor_AS3

// @f4 0x142066490
namespace ns_Scaleform_ArrayBase_dtor_AmpMovieObjectDesc {
struct Scaleform_ArrayBase
{
    void** Data_Data;
    uint64_t Data_Size;
};

class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free(void** entries);
};

void Scaleform_RefCountImpl_Release(void* item);

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor_AmpMovieObjectDesc(Scaleform_ArrayBase* object)
{
    uint64_t count = object->Data_Size;
    void** entries = object->Data_Data;
    void** item = entries + count - 1;
    for (uint64_t remaining = count; remaining != 0; --remaining)
    {
        void* current = *item;
        if (current != NULL)
            Scaleform_RefCountImpl_Release(current);
        --item;
    }
    Scaleform_Memory_pGlobalHeap->Free(object->Data_Data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_AmpMovieObjectDesc

// @f4 0x1420664f0
namespace ns_Scaleform_ArrayBase_dtor_InteractiveObject_323 {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct Scaleform_ArrayBase {
    void** Data_Data;
    uint64_t Data_Size;
};

void Scaleform_ArrayBase_dtor_InteractiveObject_323(Scaleform_ArrayBase* self) {
    uint64_t n = self->Data_Size;
    void** p = &self->Data_Data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountNTSImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->Data_Data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_InteractiveObject_323

// @f4 0x142066610
namespace ns_Scaleform_ArrayBase_dtor_Multiname {
extern "C" void Scaleform_GFx_AS3_Multiname_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_ArrayBase {
    void* Data_Data;
    uint64_t Data_Size;
};

extern "C" void Scaleform_ArrayBase_dtor_Multiname(Scaleform_ArrayBase* self)
{
    uint64_t count = self->Data_Size;
    uint8_t* p = static_cast<uint8_t*>(self->Data_Data) - 0x30;
    p += count * 0x30;
    if (count != 0) {
        do {
            Scaleform_GFx_AS3_Multiname_dtor(p);
            p -= 0x30;
        } while (--count);
    }
    void* data = self->Data_Data;
    reinterpret_cast<Scaleform::MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Free(data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_Multiname

// @f4 0x142066700
namespace ns_Scaleform_ArrayBase_dtor_AS3_Value_AllocatorGH {
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* first, void* second);

struct MemoryHeap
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
    virtual void Free(void* entry);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor_AS3_Value_AllocatorGH(ObjectData* object)
{
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        Scaleform_Memory_pGlobalHeap->Free(entry);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_AS3_Value_AllocatorGH

// @f4 0x142066740
namespace ns_Scaleform_ArrayBase_dtor_AS3_Value_AllocatorLH {
struct Scaleform_ArrayBase
{
    void* Data_Data;
    void* Data_Size;
};

class MemoryHeap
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
    virtual void Free(void* value);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* first, void* second);

void Scaleform_ArrayBase_dtor_AS3_Value_AllocatorLH(Scaleform_ArrayBase* object)
{
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(object->Data_Data, object->Data_Size);
    void* value = object->Data_Data;
    Scaleform_Memory_pGlobalHeap->Free(value);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_AS3_Value_AllocatorLH

// @f4 0x142066770
namespace ns_Scaleform_ArrayBase_dtor_AS3_331 {
struct Scaleform_ArrayBase { layout::AS3_Value* Data; unsigned __int64 Size; char pad10[0x8]; };   // the members used here
struct ArrayBase { Scaleform_ArrayBase Data; };   // the members used here

struct MemoryHeap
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
	virtual void Free(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayBase_dtor_Value_331(ArrayBase* apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis->Data.Data, *reinterpret_cast<void**>(&apThis->Data.Size));
	Scaleform_Memory_pGlobalHeap->Free(apThis->Data.Data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_AS3_331

// @f4 0x1420667a0
namespace ns_Scaleform_ArrayBase_dtor_Value_AllocatorGH_CPP {
// Destroys a run of 0x20-byte elements and their owned resources.  src: reasoned name
extern "C" void Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray(void* elements, uint64_t count);

// The allocation manager singleton that owns the element block.  src: shared symbol map
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The manager whose twelfth virtual slot releases a tracked block.  src: reasoned name
class MemoryHeap {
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
    virtual void Free(void* block);  // 0x60
};

// A heap block and its element count.  src: reasoned name
struct Scaleform_ArrayBase {
    void* Data_Data;   // 0x00
    uint64_t Data_Size;   // 0x08
};

// Destroys the elements and releases the block through the manager.  src: reasoned name
void ManagedArray_Release(Scaleform_ArrayBase* self)
{
    Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray(self->Data_Data, self->Data_Size);

    if (self->Data_Data != NULL)
        ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Free(self->Data_Data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_Value_AllocatorGH_CPP

// @f4 0x142066890
namespace ns_Scaleform_ArrayBase_dtor_AS3_Value_AllocatorDH {
struct MemoryHeap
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
	virtual void Free(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayBase_dtor_AS3_Value_AllocatorDH(layout::ArrayBase_ArrayDataDH_Value* apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis->Data.Data, *reinterpret_cast<void**>(&apThis->Data.Size));
	Scaleform_Memory_pGlobalHeap->Free(apThis->Data.Data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_AS3_Value_AllocatorDH

// @f4 0x1420668e0
namespace ns_Scaleform_ArrayCPP_dtor_Value {
void Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray(void* first, void* second);

struct MemoryHeap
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
    virtual void Free(void* entry);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayCPP_dtor_Value(ObjectData* object)
{
    Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        Scaleform_Memory_pGlobalHeap->Free(entry);
}
}   // namespace ns_Scaleform_ArrayCPP_dtor_Value

// @f4 0x142066950
namespace ns_Scaleform_ArrayDH_dtor_AS3 {
struct MemoryHeap
{
	virtual void F0();
	virtual void CreateArena();
	virtual void DestroyArena();
	virtual void ArenaIsEmpty();
	virtual void CreateHeap();
	virtual void SetLimitHandler();
	virtual void SetLimit();
	virtual void AddRef();
	virtual void Release();
	virtual void F9();
	virtual void F10();
	virtual void Realloc();
	virtual void Free(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayDH_dtor_AS3(layout::ArrayDH_Value* apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis->Data.Data, *reinterpret_cast<void**>(&apThis->Data.Size));
	Scaleform_Memory_pGlobalHeap->Free(apThis->Data.Data);
}
}   // namespace ns_Scaleform_ArrayDH_dtor_AS3

// @f4 0x142066c80
namespace ns_Scaleform_ArrayData_dtor_AmpMovieObjectDesc {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct Scaleform_ArrayData {
    void** Data;
    uint64_t Size;
};

void Scaleform_ArrayData_dtor_AmpMovieObjectDesc(Scaleform_ArrayData* self) {
    uint64_t n = self->Size;
    void** p = &self->Data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->Data);
}
}   // namespace ns_Scaleform_ArrayData_dtor_AmpMovieObjectDesc

// @f4 0x142066ce0
namespace ns_Scaleform_ArrayData_dtor_InteractiveObject_323 {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct Scaleform_ArrayData {
    void** Data;
    uint64_t Size;
};

void Scaleform_ArrayData_dtor_InteractiveObject_323(Scaleform_ArrayData* self) {
    uint64_t n = self->Size;
    void** p = &self->Data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountNTSImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->Data);
}
}   // namespace ns_Scaleform_ArrayData_dtor_InteractiveObject_323

// @f4 0x142066e00
namespace ns_Scaleform_ArrayData_dtor_Multiname {
extern "C" void Scaleform_GFx_AS3_Multiname_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_ArrayData {
    void* Data;
    uint64_t Size;
};

extern "C" void Scaleform_ArrayData_dtor_Multiname(Scaleform_ArrayData* self)
{
    uint64_t count = self->Size;
    uint8_t* p = static_cast<uint8_t*>(self->Data) - 0x30;
    p += count * 0x30;
    if (count != 0) {
        do {
            Scaleform_GFx_AS3_Multiname_dtor(p);
            p -= 0x30;
        } while (--count);
    }
    void* data = self->Data;
    reinterpret_cast<Scaleform::MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Free(data);
}
}   // namespace ns_Scaleform_ArrayData_dtor_Multiname

// @f4 0x142066ef0
namespace ns_Scaleform_ArrayData_dtor_AS3_Value_AllocatorGH {
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* first, void* second);

struct MemoryHeap
{
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free(void* entry);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor_AS3_Value_AllocatorGH(ObjectData* object)
{
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        Scaleform_Memory_pGlobalHeap->Free(entry);
}
}   // namespace ns_Scaleform_ArrayData_dtor_AS3_Value_AllocatorGH

// @f4 0x142066f30
namespace ns_Scaleform_ArrayData_dtor_AS3_Value_AllocatorLH {
struct Scaleform_ArrayData { layout::AS3_Value* Data; unsigned __int64 Size; };   // the members used here

struct MemoryHeap
{
	virtual void F0();
	virtual void CreateArena();
	virtual void DestroyArena();
	virtual void ArenaIsEmpty();
	virtual void CreateHeap();
	virtual void SetLimitHandler();
	virtual void SetLimit();
	virtual void AddRef();
	virtual void Release();
	virtual void F9();
	virtual void F10();
	virtual void Realloc();
	virtual void Free(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayData_dtor_AS3_Value_AllocatorLH(Scaleform_ArrayData* apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis->Data, *reinterpret_cast<void**>(&apThis->Size));
	Scaleform_Memory_pGlobalHeap->Free(apThis->Data);
}
}   // namespace ns_Scaleform_ArrayData_dtor_AS3_Value_AllocatorLH

// @f4 0x142066f60
namespace ns_Scaleform_ArrayData_dtor_AS3_331 {
struct Scaleform_ArrayData { layout::AS3_Value* Data; unsigned __int64 Size; };   // the members used here

struct MemoryHeap
{
	virtual void F0();
	virtual void CreateArena();
	virtual void DestroyArena();
	virtual void ArenaIsEmpty();
	virtual void CreateHeap();
	virtual void SetLimitHandler();
	virtual void SetLimit();
	virtual void AddRef();
	virtual void Release();
	virtual void F9();
	virtual void F10();
	virtual void Realloc();
	virtual void Free(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayData_dtor_AS3_331(Scaleform_ArrayData* apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis->Data, *reinterpret_cast<void**>(&apThis->Size));
	Scaleform_Memory_pGlobalHeap->Free(apThis->Data);
}
}   // namespace ns_Scaleform_ArrayData_dtor_AS3_331

// @f4 0x142066f90
namespace ns_Scaleform_ArrayData_dtor_Value_AllocatorGH_CPP {
void Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray(void* first, void* second);

struct MemoryHeap
{
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free(void* entry);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor_Value_AllocatorGH_CPP(ObjectData* object)
{
    Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        Scaleform_Memory_pGlobalHeap->Free(entry);
}
}   // namespace ns_Scaleform_ArrayData_dtor_Value_AllocatorGH_CPP

// @f4 0x142067270  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_DocView {
// src: PC_PDB_2019 0x142067270
class MemoryHeap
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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
	class RefCountNTSImpl
	{
	public:
		void Release() const;
	};
}

struct Scaleform_Render_Text_DocView_ImageSubstitutor_Element
{
	char m_pad0[0x28];
	Scaleform::RefCountNTSImpl* pImageDesc;
	char m_pad1[8];

	~Scaleform_Render_Text_DocView_ImageSubstitutor_Element()
	{
		if (pImageDesc != 0)
			pImageDesc->Release();
	}
};

class Scaleform_ArrayDataBase
{
public:
	Scaleform_Render_Text_DocView_ImageSubstitutor_Element* Data;
	unsigned __int64 Size;

	~Scaleform_ArrayDataBase();
};

// src: PC_PDB_2019 0x142067270
Scaleform_ArrayDataBase::~Scaleform_ArrayDataBase()
{
	Scaleform_Render_Text_DocView_ImageSubstitutor_Element* pData = Data;
	unsigned __int64 uiCount = Size;
	Scaleform_Render_Text_DocView_ImageSubstitutor_Element* p = &pData[uiCount - 1];
	if (uiCount != 0)
	{
		do
		{
			p->~Scaleform_Render_Text_DocView_ImageSubstitutor_Element();
			--p;
		} while (--uiCount != 0);
	}

	MemoryHeap& mgr = *Scaleform_Memory_pGlobalHeap;
	mgr.Free(Data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_DocView

// @f4 0x1420672e0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_Render_FillStyleType {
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
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Render_FillStyleType

// @f4 0x142067350  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_MethodInfo {
struct Mem_Scaleform_ArrayDataBase_dtor_MethodInfo {
    void** vtable;
};

extern Mem_Scaleform_ArrayDataBase_dtor_MethodInfo* Scaleform_Memory_pGlobalHeap;

struct MethodInfo {
    void* MaxOpStackSize;
    void* OpCode_Data_Data;
    void* OpCode_Data_Size;
    void* OpCode_Data_Policy;
    void* Exception_info_Data_Data;
    void* Exception_info_Data_Size;
    void* Exception_info_Data_Policy;
};

struct Scaleform_ArrayDataBase {
    MethodInfo* Data;
    size_t Size;
    void Scaleform_ArrayDataBase_dtor_MethodInfo();
};

typedef void (*FreeFn)(Mem_Scaleform_ArrayDataBase_dtor_MethodInfo*, void*);

static void ReleaseBlock(void* block)
{
    Mem_Scaleform_ArrayDataBase_dtor_MethodInfo* mem = Scaleform_Memory_pGlobalHeap;
    ((FreeFn)mem->vtable[12])(mem, block);
}

void Scaleform_ArrayDataBase::Scaleform_ArrayDataBase_dtor_MethodInfo()
{
    size_t n = Size;
    MethodInfo* item = Data + n - 1;
    if (n) {
        do {
            ReleaseBlock(item->Exception_info_Data_Data);
            ReleaseBlock(item->OpCode_Data_Data);
            --item;
            --n;
        } while (n);
    }
    ReleaseBlock(Data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_MethodInfo

// @f4 0x1420673d0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_SlotContainerType {
extern "C" void Scaleform_GFx_AS3_SlotInfo_dtor(void* self);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
namespace Scaleform { class MemoryHeap; }
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Scaleform_GFx_AS3_SlotContainerType_Pair {
    void* Key;
    uint64_t Prev;
    uint64_t unk10;
    uint64_t Value_pNs;
    uint64_t Value_CTraits;
    uint64_t Value_File;
    uint64_t Value_TI;
};

struct Scaleform_ArrayDataBase {
    Scaleform_GFx_AS3_SlotContainerType_Pair* Data;
    uint64_t Size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_SlotContainerType(Scaleform_ArrayDataBase* self)
{
    uint64_t count = self->Size;
    Scaleform_GFx_AS3_SlotContainerType_Pair* p = self->Data;
    p = reinterpret_cast<Scaleform_GFx_AS3_SlotContainerType_Pair*>(reinterpret_cast<uint8_t*>(p) - 0x38);
    p = reinterpret_cast<Scaleform_GFx_AS3_SlotContainerType_Pair*>(reinterpret_cast<uint8_t*>(p) + count * 0x38);

    if (count != 0) {
        do {
            Scaleform_GFx_AS3_SlotInfo_dtor(&p->unk10);
            void* obj = p->Key;
            if (obj != nullptr) {
                if (--*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x18) == 0) {
                    Scaleform_GFx_ASStringNode_ReleaseNode(obj);
                }
            }
            p = reinterpret_cast<Scaleform_GFx_AS3_SlotContainerType_Pair*>(reinterpret_cast<uint8_t*>(p) - 0x38);
        } while (--count);
    }

    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* data = self->Data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    typedef void (*FUN_VTABLE_FREE)(void*, void*);
    FUN_VTABLE_FREE func = reinterpret_cast<FUN_VTABLE_FREE>(vtable[0x60 / 8]);
    func(mgr, data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_SlotContainerType

// @f4 0x142067450  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_Slots {
extern "C" void Scaleform_GFx_AS3_SlotInfo_dtor(void* self);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
namespace Scaleform { class MemoryHeap; }
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Scaleform_GFx_AS3_Slots_Pair {
    void* Key;
    uint64_t Prev;
    uint64_t unk10;
    uint64_t Value_pNs;
    uint64_t Value_CTraits;
    uint64_t Value_File;
    uint64_t Value_TI;
};

struct Scaleform_ArrayDataBase {
    Scaleform_GFx_AS3_Slots_Pair* Data;
    uint64_t Size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_Slots(Scaleform_ArrayDataBase* self)
{
    uint64_t count = self->Size;
    Scaleform_GFx_AS3_Slots_Pair* p = self->Data;
    p = reinterpret_cast<Scaleform_GFx_AS3_Slots_Pair*>(reinterpret_cast<uint8_t*>(p) - 0x38);
    p = reinterpret_cast<Scaleform_GFx_AS3_Slots_Pair*>(reinterpret_cast<uint8_t*>(p) + count * 0x38);

    if (count != 0) {
        do {
            Scaleform_GFx_AS3_SlotInfo_dtor(&p->unk10);
            void* obj = p->Key;
            if (obj != nullptr) {
                if (--*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x18) == 0) {
                    Scaleform_GFx_ASStringNode_ReleaseNode(obj);
                }
            }
            p = reinterpret_cast<Scaleform_GFx_AS3_Slots_Pair*>(reinterpret_cast<uint8_t*>(p) - 0x38);
        } while (--count);
    }

    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* data = self->Data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    typedef void (*FUN_VTABLE_FREE)(void*, void*);
    FUN_VTABLE_FREE func = reinterpret_cast<FUN_VTABLE_FREE>(vtable[0x60 / 8]);
    func(mgr, data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Slots

// @f4 0x1420674f0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType {
struct Resource;
void Scaleform_RefCountImpl_Release(Resource* resource);

struct StrokeStyleType
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    Resource* pFill;
    Resource* pDashes;
};

struct Scaleform_ArrayDataBase
{
    StrokeStyleType* Data;
    size_t Size;
};

struct MemoryHeap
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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(Scaleform_ArrayDataBase* array)
{
    size_t remaining = array->Size;
    uintptr_t address = reinterpret_cast<uintptr_t>(array->Data + remaining) - sizeof(StrokeStyleType);
    while (remaining != 0)
    {
        const StrokeStyleType& current = *reinterpret_cast<const StrokeStyleType*>(address);
        if (current.pDashes)
            Scaleform_RefCountImpl_Release(current.pDashes);
        if (current.pFill)
            Scaleform_RefCountImpl_Release(current.pFill);
        address -= sizeof(StrokeStyleType);
        --remaining;
    }

    Scaleform_Memory_pGlobalHeap->Free(array->Data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType

// @f4 0x142067570  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_AmpMovieObjectDesc {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct Scaleform_ArrayDataBase {
    void** Data;
    uint64_t Size;
};

void Scaleform_ArrayDataBase_dtor_AmpMovieObjectDesc(Scaleform_ArrayDataBase* self) {
    uint64_t n = self->Size;
    void** p = &self->Data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->Data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AmpMovieObjectDesc

// @f4 0x1420675d0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_InteractiveObject_323 {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct Scaleform_ArrayDataBase {
    void** Data;
    uint64_t Size;
};

void Scaleform_ArrayDataBase_dtor_InteractiveObject_323(Scaleform_ArrayDataBase* self) {
    uint64_t n = self->Size;
    void** p = &self->Data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountNTSImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->Data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_InteractiveObject_323

// @f4 0x142067630  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_ASStringNode_340 {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* ptr);
namespace Scaleform { class MemoryHeap; }
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Scaleform_ArrayDataBase {
    void** Data;
    uint64_t Size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_ASStringNode_340(Scaleform_ArrayDataBase* self)
{
    uint64_t count = self->Size;
    void** rbx = self->Data + (count - 1);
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
    void* rdx = self->Data;
    void** rax = *static_cast<void***>(rcx);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(rax[0x60 / 8]);
    fn(rcx, rdx);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_ASStringNode_340

// @f4 0x1420676a0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_InstanceTraits {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_ArrayDataBase {
    void** Data;
    uint64_t Size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_InstanceTraits(Scaleform_ArrayDataBase* self)
{
    uint64_t count = self->Size;
    void** p = self->Data + (count - 1);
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
    void* data = self->Data;
    reinterpret_cast<Scaleform::MemoryHeap*>(mgr)->Free(data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_InstanceTraits

// @f4 0x142067720  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH {
struct Scaleform_GFx_AS3_RefCountBaseGC_328
{
    void* dispatch;
    void* owner;
    void* previous;
    void* next;
    uint32_t RefCount;
};

struct Scaleform_ArrayDataBase
{
    uintptr_t* Data;
    size_t Size;
};

struct Heap
{
    void** dispatch;
};

extern Heap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Scaleform_GFx_AS3_RefCountBaseGC_328* object);

void Scaleform_ArrayDataBase_dtor_Namespace(Scaleform_ArrayDataBase* array)
{
    size_t remaining = array->Size;
    uintptr_t cursor = reinterpret_cast<uintptr_t>(array->Data) + (remaining - 1) * sizeof(uintptr_t);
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
                    Scaleform_GFx_AS3_RefCountBaseGC_328* object = reinterpret_cast<Scaleform_GFx_AS3_RefCountBaseGC_328*>(reference);
                    const uint32_t state = object->RefCount;
                    if (state & 0x3fffff)
                    {
                        object->RefCount = state - 1;
                        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
                    }
                }
            }
            cursor -= sizeof(uintptr_t);
        } while (--remaining);
    }
    Heap* heap = Scaleform_Memory_pGlobalHeap;
    typedef void (*Free)(Heap*, void*);
    reinterpret_cast<Free>(heap->dispatch[12])(heap, array->Data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH

// @f4 0x1420677a0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_NamespaceSet {
struct Scaleform_GFx_AS3_RefCountBaseGC_328
{
    uint8_t valueState[0x20];
    uint32_t RefCount;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Scaleform_GFx_AS3_RefCountBaseGC_328* value);

struct Scaleform_ArrayDataBase
{
    uintptr_t* Data;
    size_t Size;
};

struct ValueAllocator;

struct ValueAllocatorDispatch
{
    void (*allocationOperations[12])();
    void (*Free)(ValueAllocator* allocator, void* storage);
};

struct ValueAllocator
{
    const ValueAllocatorDispatch* dispatch;
};

extern ValueAllocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_NamespaceSet(Scaleform_ArrayDataBase* array)
{
    size_t remaining = array->Size;
    uintptr_t address = reinterpret_cast<uintptr_t>(array->Data + remaining) - sizeof(uintptr_t);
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
                Scaleform_GFx_AS3_RefCountBaseGC_328* managed = reinterpret_cast<Scaleform_GFx_AS3_RefCountBaseGC_328*>(value);
                const uint32_t flags = managed->RefCount;
                if (flags & 0x3fffff)
                {
                    managed->RefCount = flags - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(managed);
                }
            }
        }
        address -= sizeof(uintptr_t);
        --remaining;
    }

    ValueAllocator* allocator = Scaleform_Memory_pGlobalHeap;
    allocator->dispatch->Free(allocator, array->Data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_NamespaceSet

// @f4 0x142067820  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_ClassTraits_Traits_340 {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_ArrayDataBase {
    void** Data;
    uint64_t Size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_ClassTraits_Traits_340(Scaleform_ArrayDataBase* self)
{
    uint64_t count = self->Size;
    void** p = self->Data + (count - 1);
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
    void* data = self->Data;
    reinterpret_cast<Scaleform::MemoryHeap*>(mgr)->Free(data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_ClassTraits_Traits_340

// @f4 0x1420678a0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_SPtr_VMAbcFile {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_ArrayDataBase {
    void** Data;
    uint64_t Size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_AS3_SPtr_VMAbcFile(Scaleform_ArrayDataBase* self)
{
    uint64_t count = self->Size;
    void** p = self->Data + (count - 1);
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
    void* data = self->Data;
    reinterpret_cast<Scaleform::MemoryHeap*>(mgr)->Free(data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_SPtr_VMAbcFile

// @f4 0x142067920  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_VMAbcFile_340 {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_ArrayDataBase {
    void** Data;
    uint64_t Size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_VMAbcFile_340(Scaleform_ArrayDataBase* self)
{
    uint64_t count = self->Size;
    void** p = self->Data + (count - 1);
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
    void* data = self->Data;
    reinterpret_cast<Scaleform::MemoryHeap*>(mgr)->Free(data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_VMAbcFile_340

// @f4 0x1420679a0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_VMAppDomain {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_ArrayDataBase {
    void** Data;
    uint64_t Size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_VMAppDomain(Scaleform_ArrayDataBase* self)
{
    uint64_t count = self->Size;
    void** p = self->Data + (count - 1);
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
    void* data = self->Data;
    reinterpret_cast<Scaleform::MemoryHeap*>(mgr)->Free(data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_VMAppDomain

// @f4 0x142067a20  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_DisplayObject {
namespace Scaleform { class MemoryHeap; }
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Scaleform_ArrayDataBase {
    void** Data;
    uint64_t Size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_DisplayObject(Scaleform_ArrayDataBase* self)
{
    void** data = self->Data;
    uint64_t count = self->Size;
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
    void* block = self->Data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtable[0xc])(mgr, block);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_DisplayObject

// @f4 0x142067af0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_Multiname {
extern "C" void Scaleform_GFx_AS3_Multiname_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_ArrayDataBase {
    void* Data;
    uint64_t Size;
};

extern "C" void Scaleform_ArrayDataBase_dtor_Multiname(Scaleform_ArrayDataBase* self)
{
    uint64_t count = self->Size;
    uint8_t* p = static_cast<uint8_t*>(self->Data) - 0x30;
    p += count * 0x30;
    if (count != 0) {
        do {
            Scaleform_GFx_AS3_Multiname_dtor(p);
            p -= 0x30;
        } while (--count);
    }
    void* data = self->Data;
    reinterpret_cast<Scaleform::MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Free(data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Multiname

// @f4 0x142067be0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_Value_AllocatorDH {
struct Scaleform_ArrayDataBase { layout::AS3_Value* Data; unsigned __int64 Size; };   // the members used here

struct MemoryHeap
{
	virtual void F0();
	virtual void CreateArena();
	virtual void DestroyArena();
	virtual void ArenaIsEmpty();
	virtual void CreateHeap();
	virtual void SetLimitHandler();
	virtual void SetLimit();
	virtual void AddRef();
	virtual void Release();
	virtual void F9();
	virtual void F10();
	virtual void Realloc();
	virtual void Free(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayDataBase_dtor_Value_AllocatorDH(Scaleform_ArrayDataBase* apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis->Data, *reinterpret_cast<void**>(&apThis->Size));
	Scaleform_Memory_pGlobalHeap->Free(apThis->Data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Value_AllocatorDH

// @f4 0x142067c10  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_Value_AllocatorGH {
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* first, void* second);

struct MemoryHeap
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
    virtual void Free(void* entry);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_Value_AllocatorGH(ObjectData* object)
{
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        Scaleform_Memory_pGlobalHeap->Free(entry);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Value_AllocatorGH

// @f4 0x142067c50  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_Value {
struct Scaleform_ArrayDataBase { layout::AS3_Value* Data; unsigned __int64 Size; };   // the members used here

struct MemoryHeap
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
	virtual void Free(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayDataBase_dtor_AS3_Value(Scaleform_ArrayDataBase* apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis->Data, *reinterpret_cast<void**>(&apThis->Size));
	Scaleform_Memory_pGlobalHeap->Free(apThis->Data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_Value

// @f4 0x142067c80  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_Value_331 {
struct Scaleform_ArrayDataBase { layout::AS3_Value* Data; unsigned __int64 Size; };   // the members used here

struct MemoryHeap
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
	virtual void Free(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayDataBase_dtor_Value_331(Scaleform_ArrayDataBase* apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis->Data, *reinterpret_cast<void**>(&apThis->Size));
	Scaleform_Memory_pGlobalHeap->Free(apThis->Data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Value_331

// @f4 0x142067cb0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_Value_AllocatorGH_CPP {
void Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray(void* first, void* second);

struct MemoryHeap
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
    virtual void Free(void* entry);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_Value_AllocatorGH_CPP(ObjectData* object)
{
    Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        Scaleform_Memory_pGlobalHeap->Free(entry);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Value_AllocatorGH_CPP

// @f4 0x142067dc0
namespace ns_Scaleform_ArrayDataDH_dtor_AS3 {
struct MemoryHeap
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
	virtual void Free(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayDataDH_dtor_AS3(layout::ArrayDataDH_Value* apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis->Data, *reinterpret_cast<void**>(&apThis->Size));
	Scaleform_Memory_pGlobalHeap->Free(apThis->Data);
}
}   // namespace ns_Scaleform_ArrayDataDH_dtor_AS3

// @f4 0x142067ef0
namespace ns_Scaleform_ArrayLH_dtor_AmpMovieObjectDesc {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct Scaleform_ArrayLH_Scaleform_Ptr_Scaleform_AmpMovieObjectDesc_2 {
    void** Data_Data;
    uint64_t Data_Size;
};

void Scaleform_ArrayLH_dtor_AmpMovieObjectDesc(Scaleform_ArrayLH_Scaleform_Ptr_Scaleform_AmpMovieObjectDesc_2* self) {
    uint64_t n = self->Data_Size;
    void** p = &self->Data_Data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->Data_Data);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_AmpMovieObjectDesc

// @f4 0x142067f50
namespace ns_Scaleform_ArrayLH_dtor_InteractiveObject_323 {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct Scaleform_ArrayLH {
    void** Data_Data;
    uint64_t Data_Size;
};

void Scaleform_ArrayLH_dtor_InteractiveObject_323(Scaleform_ArrayLH* self) {
    uint64_t n = self->Data_Size;
    void** p = &self->Data_Data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountNTSImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->Data_Data);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_InteractiveObject_323

// @f4 0x142068050
namespace ns_Scaleform_ArrayLH_dtor_Multiname {
extern "C" void Scaleform_GFx_AS3_Multiname_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_ArrayLH_Scaleform_GFx_AS3_Multiname_2 {
    void* Data_Data;
    uint64_t Data_Size;
};

extern "C" void Scaleform_ArrayLH_dtor_Multiname(Scaleform_ArrayLH_Scaleform_GFx_AS3_Multiname_2* self)
{
    uint64_t count = self->Data_Size;
    uint8_t* p = static_cast<uint8_t*>(self->Data_Data) - 0x30;
    p += count * 0x30;
    if (count != 0) {
        do {
            Scaleform_GFx_AS3_Multiname_dtor(p);
            p -= 0x30;
        } while (--count);
    }
    void* data = self->Data_Data;
    reinterpret_cast<Scaleform::MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Free(data);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_Multiname

// @f4 0x142068120
namespace ns_Scaleform_ArrayLH_dtor_AS3_Value {
struct Scaleform_ArrayLH_Scaleform_GFx_AS3_Value_2 { layout::AS3_Value* Data; unsigned __int64 Size; char pad10[0x8]; };   // the members used here
struct ArrayLH_Value { Scaleform_ArrayLH_Scaleform_GFx_AS3_Value_2 Data; };   // the members used here

struct MemoryHeap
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
	virtual void Free(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayLH_dtor_AS3_Value(ArrayLH_Value* apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis->Data.Data, *reinterpret_cast<void**>(&apThis->Data.Size));
	Scaleform_Memory_pGlobalHeap->Free(apThis->Data.Data);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_AS3_Value

// @f4 0x142068150
namespace ns_Scaleform_ArrayLH_dtor_Value_331 {
struct Scaleform_ArrayLH_Scaleform_GFx_AS3_Value_331 { layout::AS3_Value* Data; unsigned __int64 Size; char pad10[0x8]; };   // the members used here
struct ArrayLH_Value { Scaleform_ArrayLH_Scaleform_GFx_AS3_Value_331 Data; };   // the members used here

struct MemoryHeap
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
	virtual void Free(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void* apA, void* apB);

void Scaleform_ArrayLH_dtor_Value_331(ArrayLH_Value* apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis->Data.Data, *reinterpret_cast<void**>(&apThis->Data.Size));
	Scaleform_Memory_pGlobalHeap->Free(apThis->Data.Data);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_Value_331

// @f4 0x1420683b0
namespace ns_Scaleform_ArrayPagedCC_Scaleform_GFx_AS3_CallFrame_6_64_329_dtor {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void Scaleform_GFx_AS3_CallFrame_dtor(Object* obj);
void Scaleform_ArrayPagedBase_ClearAndRelease_AS3(Object* obj);

void Scaleform_ArrayPagedCC_Scaleform_GFx_AS3_CallFrame_6_64_329_dtor(Object* obj)
{
    Scaleform_GFx_AS3_CallFrame_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    Scaleform_ArrayPagedBase_ClearAndRelease_AS3(obj);
}
}   // namespace ns_Scaleform_ArrayPagedCC_Scaleform_GFx_AS3_CallFrame_6_64_329_dtor

// @f4 0x1420683d0  Scaleform/kernel/sf_autoptr.h:43
namespace ns_Scaleform_AutoPtr_dtor_Accelerometer {
// The object manager whose vtable slot 0x60 releases one object.  src: reasoned
// name (Scaleform AS2 allocation manager, see Scaleform_Memory_pGlobalHeap)
struct MemoryHeap {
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

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

// A smart pointer holding one managed object and a pending-release flag.
// src: reasoned name
struct Scaleform_AutoPtr {
    void* pObject;     // +0x00
    uint8_t Owner;     // +0x08
};

// Releases the held object and clears the reference.  A set flag means the
// object's first field also has to be released first.  src: reasoned name
void ManagedRef_Release(Scaleform_AutoPtr* self)
{
    void* object = self->pObject;
    if (object) {
        if (self->Owner) {
            self->Owner = 0;
            Scaleform_Memory_pGlobalHeap->Free(*(void**)object);
            Scaleform_Memory_pGlobalHeap->Free(object);
        }
        self->pObject = 0;
        self->Owner = 0;
        return;
    }
    self->Owner = 0;
}
}   // namespace ns_Scaleform_AutoPtr_dtor_Accelerometer

// @f4 0x142068440  Scaleform/kernel/sf_autoptr.h:43
namespace ns_Scaleform_AutoPtr_dtor_fl_external {

extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

struct Scaleform_ArrayLH {
    void* Data_Data;
};

struct Scaleform_AutoPtr {
    Scaleform_ArrayLH* pObject;
    bool Owner;
    void Scaleform_AutoPtr_dtor_fl_external();
};

void Scaleform_AutoPtr::Scaleform_AutoPtr_dtor_fl_external()
{
    Scaleform_ArrayLH* current = pObject;
    if (current) {
        if (Owner) {
            Owner = false;
            Scaleform_Memory_pGlobalHeap->Free(current->Data_Data);
            Scaleform_Memory_pGlobalHeap->Free(current);
        }
        pObject = 0;
    }
    Owner = false;
}
}   // namespace ns_Scaleform_AutoPtr_dtor_fl_external

// @f4 0x1420684b0  Scaleform/kernel/sf_autoptr.h:43
namespace ns_Scaleform_AutoPtr_dtor_Geolocation {
struct MemoryHeap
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
    virtual void Free(void* object);
};

struct Scaleform_AutoPtr
{
    void* pObject;
    bool Owner;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_AutoPtr_dtor_fl_sensors(Scaleform_AutoPtr* object)
{
    void* pointer = object->pObject;
    if (pointer != NULL)
    {
        if (object->Owner != 0)
        {
            object->Owner = false;
            Scaleform_Memory_pGlobalHeap->Free(*(void**)pointer);
            Scaleform_Memory_pGlobalHeap->Free(pointer);
        }
        object->pObject = NULL;
        object->Owner = false;
    }
    else
    {
        object->Owner = false;
    }
}
}   // namespace ns_Scaleform_AutoPtr_dtor_Geolocation

// @f4 0x142068520  Scaleform/kernel/sf_autoptr.h:43
namespace ns_Scaleform_AutoPtr_dtor_WeakPtr {

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_DisplayObject(HeldObject* object);

// A pointer that may own what it points to.
struct Scaleform_AutoPtr {
    HeldObject* pObject;
    bool Owner;
};

// Drops the pointer, destroying and freeing the object first when it is owned.
void Scaleform_AutoPtr_dtor_WeakPtr(Scaleform_AutoPtr* pointer) {
    HeldObject* object = pointer->pObject;
    if (object) {
        if (pointer->Owner) {
            pointer->Owner = false;
            Scaleform_ArrayDataBase_dtor_DisplayObject(object);
            Scaleform_Memory_pGlobalHeap->Free(object);
        }
        pointer->pObject = 0;
        pointer->Owner = false;
    } else {
        pointer->Owner = false;
    }
}
}   // namespace ns_Scaleform_AutoPtr_dtor_WeakPtr

// @f4 0x142068580  Scaleform/kernel/sf_autoptr.h:43
namespace ns_Scaleform_AutoPtr_dtor_ArrayPOD {
struct Scaleform_ArrayPOD_unsigned_char_2 { unsigned char* Data; char pad08[0x10]; };   // the members used here
struct ArrayPOD_unsigned_char { Scaleform_ArrayPOD_unsigned_char_2 Data; };   // the members used here
struct AutoPtr { ArrayPOD_unsigned_char* pObject; bool Owner; };   // the members used here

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
    virtual uint64_t Free(uint64_t) = 0;
};
class MemoryHeap {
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
    virtual void Free(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

void Scaleform_AutoPtr_dtor_ArrayPOD(AutoPtr* self)
{
    ArrayPOD_unsigned_char* value101 = self->pObject;
    if (value101 != 0) {
        const uint8_t value211 = self->Owner;
        if (value211 != 0) {
            self->Owner = false;
            const uint64_t value311 = reinterpret_cast<uint64_t>(value101->Data.Data);
            if (value311 != 0) {
                const uint64_t value391 = Scaleform_Memory_pGlobalHeap;
                const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value391);
                reinterpret_cast<MemoryHeap*>(value391)->Free(value311);
            }
            const uint64_t value521 = Scaleform_Memory_pGlobalHeap;
            const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value521);
            reinterpret_cast<DispatchInterface_41*>(value521)->Free(reinterpret_cast<uint64_t>(value101));
        }
        self->pObject = nullptr;
    }
    self->Owner = false;
}
}   // namespace ns_Scaleform_AutoPtr_dtor_ArrayPOD

// @f4 0x1420685f0  Scaleform/kernel/sf_autoptr.h:43
struct Scaleform_AutoPtr_Scaleform_GFx_AS3_ASVM_dtor_Struct {
    void* pObject;
    uint8_t Owner;
};

extern "C" void Scaleform_AutoPtr_Scaleform_GFx_AS3_ASVM_dtor(Scaleform_AutoPtr_Scaleform_GFx_AS3_ASVM_dtor_Struct* self)
{
    void* ptr = self->pObject;
    if (ptr != nullptr) {
        if (self->Owner != 0) {
            self->Owner = 0;
            void** vtable = *reinterpret_cast<void***>(ptr);
            typedef void (*ReleaseFunc)(void*, int);
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
            release(ptr, 1);
        }
        self->pObject = nullptr;
    }
    self->Owner = 0;
}

// @f4 0x142068630  Scaleform/kernel/sf_autoptr.h:43
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_Abc_Reader_dtor {
struct Scaleform_AutoPtr_Scaleform_GFx_AS3_Abc_Reader
{
    void* pObject;
    uint8_t Owner;
};

class HandleManager
{
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* handle);
};

extern HandleManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_AutoPtr_Scaleform_GFx_AS3_Abc_Reader_dtor(Scaleform_AutoPtr_Scaleform_GFx_AS3_Abc_Reader* scoped)
{
    if (scoped->pObject != 0)
    {
        if (scoped->Owner != 0)
        {
            scoped->Owner = 0;
            Scaleform_Memory_pGlobalHeap->Free(scoped->pObject);
        }
        scoped->pObject = 0;
    }
    else
    {
        scoped->Owner = 0;
        return;
    }
    scoped->Owner = 0;
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_Abc_Reader_dtor

// @f4 0x142068680  Scaleform/kernel/sf_autoptr.h:43
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_dtor {
struct Scaleform_ArrayLH_Scaleform_GFx_AS3_Value_331 { layout::AS3_Value* Data; unsigned __int64 Size; char pad10[0x8]; };   // the members used here
struct ArrayLH_Value { Scaleform_ArrayLH_Scaleform_GFx_AS3_Value_331 Data; };   // the members used here
struct VTable { char pad00[0x8]; ArrayLH_Value VTMethods; };   // the members used here
struct Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable { VTable* pObject; bool Owner; };   // the members used here

uint64_t Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(layout::AS3_Value*, uint64_t);
class MemoryHeap {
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
    virtual void Free(uint64_t) = 0;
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
    virtual uint64_t Free(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

void Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_dtor(Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable* self)
{
    VTable* value101 = self->pObject;
    if (value101 != 0) {
        const uint8_t value211 = self->Owner;
        if (value211 != 0) {
            self->Owner = false;
            const uint64_t value311 = value101->VTMethods.Data.Size;
            layout::AS3_Value* value351 = value101->VTMethods.Data.Data;
            Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(value351, value311);
            const uint64_t value441 = Scaleform_Memory_pGlobalHeap;
            layout::AS3_Value* value511 = value101->VTMethods.Data.Data;
            const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value441);
            reinterpret_cast<MemoryHeap*>(value441)->Free(reinterpret_cast<uint64_t>(value511));
            const uint64_t value611 = Scaleform_Memory_pGlobalHeap;
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value611);
            reinterpret_cast<DispatchInterface_4a*>(value611)->Free(reinterpret_cast<uint64_t>(value101));
        }
        self->pObject = nullptr;
    }
    self->Owner = false;
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_dtor

// @f4 0x142068700
extern "C" {
    void Scaleform_Render_StateData_destroyBag_NotEmpty(void* param);
    void Scaleform_Render_ContextImpl_EntryData_dtor(void* param);
}

void Scaleform_Render_ContextImpl_ContextData_ImplMixin_dtor_TreeShape(void* param) {
    void* rcx_ptr = (uint8_t*)param + 0x40;
    if (*(uint64_t*)rcx_ptr != 0) {
        Scaleform_Render_StateData_destroyBag_NotEmpty(rcx_ptr);
    }
    Scaleform_Render_ContextImpl_EntryData_dtor(param);
}

// @f4 0x1420687d0  Scaleform/kernel/sf_hash.h:1284
namespace ns_Scaleform_Hash_dtor_ASStringNode {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
};

struct Scaleform_Hash
{
    Entry* mHash;
};

struct MemoryHeap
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
    virtual void Free(Entry* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Hash_dtor_ASStringNode(Scaleform_Hash* object)
{
    if (object->mHash != NULL)
    {
        uint64_t count = object->mHash->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->mHash[i].unknown010 != -2)
                object->mHash[i].unknown010 = -2;
        }
        Scaleform_Memory_pGlobalHeap->Free(object->mHash);
        object->mHash = NULL;
    }
}
}   // namespace ns_Scaleform_Hash_dtor_ASStringNode

// @f4 0x142068830  Scaleform/kernel/sf_hash.h:1284
namespace ns_Scaleform_Hash_dtor_GASRefCountBase {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class MemoryHeap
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
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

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

struct Scaleform_Hash
{
    TableData* mHash;
};

void Scaleform_Hash_dtor_GASRefCountBase(Scaleform_Hash* owner)
{
    if (owner->mHash != 0)
    {
        unsigned long long lastIndex = owner->mHash->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->mHash->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->mHash->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->mHash != 0)
        {
            Scaleform_Memory_pGlobalHeap->Free(owner->mHash);
        }
        owner->mHash = 0;
    }
}
}   // namespace ns_Scaleform_Hash_dtor_GASRefCountBase

// @f4 0x142068970  Scaleform/kernel/sf_hash.h:1414
namespace ns_Scaleform_HashLH_dtor_ASStringNode {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Func09();
    virtual void Func10();
    virtual void Realloc();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct Scaleform_HashLH
{
    TableData* mHash;
};

void Scaleform_HashLH_dtor_ASStringNode(Scaleform_HashLH* owner)
{
    if (owner->mHash != 0)
    {
        unsigned long long lastIndex = owner->mHash->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->mHash->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->mHash->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(owner->mHash);
        owner->mHash = 0;
    }
}
}   // namespace ns_Scaleform_HashLH_dtor_ASStringNode

// @f4 0x142068a30
namespace ns_Scaleform_HashNode_dtor_int {
extern "C" void Scaleform_ArrayDataBase_dtor_DisplayObject(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_HashNode {
    uint8_t unk00[8];
    void* Second_pObject;
    uint8_t Second_Owner;
};

extern "C" void Scaleform_HashNode_dtor_int(Scaleform_HashNode* self)
{
    void* p = self->Second_pObject;
    if (p != nullptr) {
        if (self->Second_Owner != 0) {
            self->Second_Owner = 0;
            Scaleform_ArrayDataBase_dtor_DisplayObject(p);
            void* obj = Scaleform_Memory_pGlobalHeap;
            reinterpret_cast<Scaleform::MemoryHeap*>(obj)->Free(p);
        }
        self->Second_pObject = nullptr;
        self->Second_Owner = 0;
        return;
    }
    self->Second_Owner = 0;
}
}   // namespace ns_Scaleform_HashNode_dtor_int

// @f4 0x142068ad0
namespace ns_Scaleform_HashNode_dtor_Object {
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
        WeakProxy* p = Bonus;
        if (--p->RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(p);
        Bonus = 0;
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

    WeakProxy* Bonus;   // 08
    void* value;        // 10
    void* value2;       // 18
};

// src: Scaleform SDK (AS3 RefCountBaseGC: the count at +0x18)
class LocalRefCountBaseGC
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

    LocalRefCountBaseGC* object;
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
}   // namespace ns_Scaleform_HashNode_dtor_Object

// @f4 0x142068b70
namespace ns_Scaleform_HashNode_dtor_ClassTraits {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct Scaleform_GFx_AS3_RefCountBaseGC_328 {
    char pad00[0x20];
    uint32_t RefCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Scaleform_GFx_AS3_RefCountBaseGC_328* object);

struct ASStringNode {
    char pad00[0x18];
    int32_t RefCount;  // 18
};
// Release the owner once its last user is gone.
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* owner);

// A value holding an object pointer; bit 0 set marks a tagged (unowned) pointer.
struct Scaleform_HashNode {
    ASStringNode* First_Name;  // 00
    uintptr_t First_pNs;       // 08

    void Scaleform_HashNode_dtor_ClassTraits();
};

// Release the held object and the owner.
void Scaleform_HashNode::Scaleform_HashNode_dtor_ClassTraits()
{
    uintptr_t held = First_pNs;
    if (held != 0)
    {
        if (held & 1)
        {
            First_pNs = held - 1;
        }
        else
        {
            Scaleform_GFx_AS3_RefCountBaseGC_328* gcObject = reinterpret_cast<Scaleform_GFx_AS3_RefCountBaseGC_328*>(held);
            uint32_t count = gcObject->RefCount;
            if (count & 0x3fffff)
            {
                gcObject->RefCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(gcObject);
            }
        }
    }
    ASStringNode* valueOwner = First_Name;
    if (--valueOwner->RefCount == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(valueOwner);
    }
}
}   // namespace ns_Scaleform_HashNode_dtor_ClassTraits

// @f4 0x142068bc0
namespace ns_Scaleform_HashNode_dtor_bool {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct Scaleform_GFx_AS3_RefCountBaseGC_328 {
    char pad00[0x20];
    uint32_t RefCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Scaleform_GFx_AS3_RefCountBaseGC_328* object);

struct ASStringNode {
    char pad00[0x18];
    int32_t RefCount;  // 18
};
// Release the owner once its last user is gone.
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* owner);

// A value holding an object pointer; bit 0 set marks a tagged (unowned) pointer.
struct Scaleform_HashNode {
    ASStringNode* First_Name;  // 00
    uintptr_t First_pNs;       // 08

    void Scaleform_HashNode_dtor_bool();
};

// Release the held object and the owner.
void Scaleform_HashNode::Scaleform_HashNode_dtor_bool()
{
    uintptr_t held = First_pNs;
    if (held != 0)
    {
        if (held & 1)
        {
            First_pNs = held - 1;
        }
        else
        {
            Scaleform_GFx_AS3_RefCountBaseGC_328* gcObject = reinterpret_cast<Scaleform_GFx_AS3_RefCountBaseGC_328*>(held);
            uint32_t count = gcObject->RefCount;
            if (count & 0x3fffff)
            {
                gcObject->RefCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(gcObject);
            }
        }
    }
    ASStringNode* valueOwner = First_Name;
    if (--valueOwner->RefCount == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(valueOwner);
    }
}
}   // namespace ns_Scaleform_HashNode_dtor_bool

// @f4 0x142068c40
namespace ns_Scaleform_HashNode_dtor_ASString_ASStringHashFunctor {
class MemoryHeap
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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Scaleform_GFx_ASStringNode
{
    char pad00[0x18];
    int32_t RefCount;                   // 0x18
};

void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform_GFx_ASStringNode* s) throw();

struct Scaleform_GFx_AS3_Value
{
    uint32_t Flags;                     // 0x08 of owner
    uint32_t pad04;
    int32_t* Bonus;                     // 0x10
    void* f18;
    void* f20;

    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();


    void Clear() throw()
    {
        uint32_t f = Flags;
        bool heap = (f >> 9) & 1;
        if ((int)(f & 0x1f) > 9)
        {
            if (heap)
            {
                int32_t* b = Bonus;
                if (--*b == 0)
                    Scaleform_Memory_pGlobalHeap->Free(b);
                Bonus = 0;
                Flags &= 0xfffffde0;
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

struct Scaleform_HashNode
{
    Scaleform_GFx_ASStringNode* First;           // 0x00
    Scaleform_GFx_AS3_Value Second;          // 0x08

    void Scaleform_HashNode_dtor_ASString_ASStringHashFunctor();
};

void Scaleform_HashNode::Scaleform_HashNode_dtor_ASString_ASStringHashFunctor()
{
    Second.Clear();
    Scaleform_GFx_ASStringNode* s = First;
    if (--s->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(s);
}
}   // namespace ns_Scaleform_HashNode_dtor_ASString_ASStringHashFunctor

// @f4 0x142068ce0  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_ParagraphFormat {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Func09();
    virtual void Func10();
    virtual void Realloc();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct Scaleform_HashSet
{
    TableData* pTable;
};

void Scaleform_HashSet_dtor_ParagraphFormat(Scaleform_HashSet* owner)
{
    if (owner->pTable != 0)
    {
        unsigned long long lastIndex = owner->pTable->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->pTable->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->pTable->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(owner->pTable);
        owner->pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_ParagraphFormat

// @f4 0x142068d40  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_TextFormat {
class MemoryHeap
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
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct Scaleform_HashSet
{
    TableData* pTable;
};

void Scaleform_HashSet_dtor_TextFormat(Scaleform_HashSet* owner)
{
    if (owner->pTable != 0)
    {
        unsigned long long lastIndex = owner->pTable->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->pTable->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->pTable->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(owner->pTable);
        owner->pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_TextFormat

// @f4 0x142068dc0  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_int64 {
class MemoryHeap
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
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct Scaleform_HashSet
{
    TableData* pTable;
};

void Scaleform_HashSet_dtor_int64(Scaleform_HashSet* owner)
{
    if (owner->pTable != 0)
    {
        unsigned long long lastIndex = owner->pTable->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->pTable->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->pTable->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(owner->pTable);
        owner->pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_int64

// @f4 0x142068e20  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_GASRefCountBase {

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

struct Scaleform_HashSet
{
    HashTable* pTable;

    void Clear();
};

// src: reasoned name (Scaleform HashSetBase::Clear shape: empty every entry, free the table).
void Scaleform_HashSet::Clear()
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
}   // namespace ns_Scaleform_HashSet_dtor_GASRefCountBase

// @f4 0x142068f10  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_ParagraphFormat {
struct MemoryHeap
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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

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

struct Scaleform_HashSetBase
{
    void Scaleform_HashSetBase_dtor_ParagraphFormat();

    Table* pTable; // 0x00
};

// Empties every slot and frees the table.
void Scaleform_HashSetBase::Scaleform_HashSetBase_dtor_ParagraphFormat()
{
    if (pTable)
    {
        uint64_t last = pTable->mask;
        for (uint64_t i = 0; i <= last; ++i)
        {
            if (pTable->slots[i].key != 0xFFFFFFFFFFFFFFFE)
            {
                pTable->slots[i].key = 0xFFFFFFFFFFFFFFFE;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
        pTable = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_ParagraphFormat

// @f4 0x142068f70  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_TextFormat_74 {
class MemoryHeap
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
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct Scaleform_HashSetBase
{
    TableData* pTable;
};

void Scaleform_HashSetBase_dtor_TextFormat_74(Scaleform_HashSetBase* owner)
{
    if (owner->pTable != 0)
    {
        unsigned long long lastIndex = owner->pTable->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->pTable->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->pTable->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(owner->pTable);
        owner->pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_TextFormat_74

// @f4 0x142068fd0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_AutoPtr {
class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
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


namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_DisplayObject(Object* obj);

void Scaleform_HashSetBase_dtor_AutoPtr(Table** self)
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
                        Scaleform_ArrayDataBase_dtor_DisplayObject(obj);
                        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(obj);
                    }
                    slot.obj = 0;
                }
                slot.owned = 0;
                slot.key = -2;
            }
        }
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AutoPtr

// @f4 0x1420690a0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_Function {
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

struct Scaleform_HashSetBase
{
    void Scaleform_HashSetBase_dtor_Function();

    Table* pTable;
};

void Scaleform_HashSetBase::Scaleform_HashSetBase_dtor_Function()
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
}   // namespace ns_Scaleform_HashSetBase_dtor_Function

// @f4 0x142069150  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_int64 {
class MemoryHeap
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
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct Scaleform_HashSetBase
{
    TableData* pTable;
};

void Scaleform_HashSetBase_dtor_int64(Scaleform_HashSetBase* owner)
{
    if (owner->pTable != 0)
    {
        unsigned long long lastIndex = owner->pTable->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->pTable->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->pTable->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(owner->pTable);
        owner->pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_int64

// @f4 0x1420691b0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_WeakProxy {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class MemoryHeap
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
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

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

struct Scaleform_HashSetBase
{
    TableData* pTable;
};

void Scaleform_HashSetBase_dtor_WeakProxy(Scaleform_HashSetBase* owner)
{
    if (owner->pTable != 0)
    {
        unsigned long long lastIndex = owner->pTable->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->pTable->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->pTable->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->pTable != 0)
        {
            Scaleform_Memory_pGlobalHeap->Free(owner->pTable);
        }
        owner->pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_WeakProxy

// @f4 0x142069210  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_MovieDefImpl {

class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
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

class LocalHandleManager;

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_Resource_Release(Object* obj);

void Scaleform_HashSetBase_dtor_MovieDefImpl(Table** self)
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
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_MovieDefImpl

// @f4 0x1420692a0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_DynAttrsKey {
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
}   // namespace ns_Scaleform_HashSetBase_dtor_DynAttrsKey

// @f4 0x142069330  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_AbcMultinameHash {

class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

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

void Scaleform_HashSetBase_dtor_AbcMultinameHash(Table** self)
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
        (*reinterpret_cast<MemoryManager**>(&Scaleform_Memory_pGlobalHeap))->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AbcMultinameHash

// @f4 0x142069560  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_ulong_ASStringNodePtrHashFunc {

class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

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

void Scaleform_HashSetBase_dtor_ulong_ASStringNodePtrHashFunc(Table** self)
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
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_ulong_ASStringNodePtrHashFunc

// @f4 0x1420695f0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_MovieImpl {

class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

class LocalHandleManager;

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Scaleform_GFx_ASStringNode {
    uint64_t pData;
    uint64_t pManager;
    uint64_t unk10;
    uint32_t RefCount;
};

struct Slot {
    int64_t key;
    Scaleform_GFx_ASStringNode* obj;
    uint64_t unk10;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform_GFx_ASStringNode* obj);

void Scaleform_HashSetBase_dtor_MovieImpl(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                Scaleform_GFx_ASStringNode* obj = slot.obj;
                if (--obj->RefCount == 0)
                    Scaleform_GFx_ASStringNode_ReleaseNode(obj);
                slot.key = -2;
            }
        }
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_MovieImpl

// @f4 0x142069680  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_ASString_ASStringHashFunctor {
class MemoryHeap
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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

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

struct Scaleform_HashSetBase
{
    Entry* pTable;
};

void Scaleform_HashNode_dtor_ASString_ASStringHashFunctor(Value* value);

void Scaleform_HashSetBase_dtor_ASString_ASStringHashFunctor(Scaleform_HashSetBase* table)
{
    if (table->pTable)
    {
        uint64_t mask = table->pTable->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            Entry* entry = &table->pTable[i];
            if (entry->next != -2)
            {
                Scaleform_HashNode_dtor_ASString_ASStringHashFunctor(&entry->value);
                entry->next = -2;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(table->pTable);
        table->pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_ASString_ASStringHashFunctor

// @f4 0x142069710  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_Abc {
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
}   // namespace ns_Scaleform_HashSetBase_dtor_Abc

// @f4 0x1420697c0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_ASStringNode_ASStringNodePtrHashFunc {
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
}   // namespace ns_Scaleform_HashSetBase_dtor_ASStringNode_ASStringNodePtrHashFunc

// @f4 0x142069850  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_SPtr_GASRefCountBase {
struct MemoryHeap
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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// An object counted in the low 22 bits of its flags word.
struct Scaleform_GFx_AS3_RefCountBaseGC_328
{
    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(); // called after a reference is dropped

    uint8_t  unk00[0x20];
    uint32_t RefCount; // 0x20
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

struct Scaleform_HashSetBase
{
    void Scaleform_HashSetBase_dtor_SPtr_GASRefCountBase();

    Table* pTable; // 0x00
};

// Releases every slot's value, empties the slots and frees the table.
void Scaleform_HashSetBase::Scaleform_HashSetBase_dtor_SPtr_GASRefCountBase()
{
    if (pTable)
    {
        uint64_t last = pTable->mask;
        for (uint64_t i = 0; i <= last; ++i)
        {
            Slot& slot = pTable->slots[i];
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
                        Scaleform_GFx_AS3_RefCountBaseGC_328* object = reinterpret_cast<Scaleform_GFx_AS3_RefCountBaseGC_328*>(slot.value);
                        if (object->RefCount & 0x3FFFFF)
                        {
                            object->RefCount -= 1;
                            object->Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
                        }
                    }
                }
                slot.key = 0xFFFFFFFFFFFFFFFE;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
        pTable = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_SPtr_GASRefCountBase

// @f4 0x142069900  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_GlobalObjectScript {
struct MemoryHeap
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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// An object counted in the low 22 bits of its flags word.
struct Scaleform_GFx_AS3_RefCountBaseGC_328
{
    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(); // called after a reference is dropped

    uint8_t  unk00[0x20];
    uint32_t RefCount; // 0x20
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

struct Scaleform_HashSetBase
{
    void Scaleform_HashSetBase_dtor_GlobalObjectScript();

    Table* pTable; // 0x00
};

// Releases every slot's value, empties the slots and frees the table.
void Scaleform_HashSetBase::Scaleform_HashSetBase_dtor_GlobalObjectScript()
{
    if (pTable)
    {
        uint64_t last = pTable->mask;
        for (uint64_t i = 0; i <= last; ++i)
        {
            Slot& slot = pTable->slots[i];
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
                        Scaleform_GFx_AS3_RefCountBaseGC_328* object = reinterpret_cast<Scaleform_GFx_AS3_RefCountBaseGC_328*>(slot.value);
                        if (object->RefCount & 0x3FFFFF)
                        {
                            object->RefCount -= 1;
                            object->Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
                        }
                    }
                }
                slot.key = 0xFFFFFFFFFFFFFFFE;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
        pTable = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_GlobalObjectScript

// @f4 0x1420699b0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_ASString_AllocatorDH {
struct Scaleform_GFx_ASStringNode
{
    char pad00[0x18];
    int32_t RefCount;   // 0x18
};

struct Slot
{
    int64_t key;                  // 0x00: -2 marks a free slot
    void* data;                   // 0x08
    Scaleform_GFx_ASStringNode* value;     // 0x10
};

struct SlotBlock
{
    uint64_t header;              // 0x00
    uint64_t mask;                // 0x08: slot count - 1
    Slot slots[1];      // 0x10
};

struct Scaleform_HashSetBase
{
    SlotBlock* pTable;
};

struct MemoryHeap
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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform_GFx_ASStringNode* object);

// Releases every used slot's value, marks the slots free, then frees the block.
void Scaleform_HashSetBase_dtor_ASString_AllocatorDH(Scaleform_HashSetBase* table)
{
    if (table->pTable)
    {
        uint64_t mask = table->pTable->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            Slot* slot = &table->pTable->slots[i];
            if (slot->key != -2)
            {
                Scaleform_GFx_ASStringNode* value = slot->value;
                if (--value->RefCount == 0)
                    Scaleform_GFx_ASStringNode_ReleaseNode(value);
                slot->key = -2;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(table->pTable);
        table->pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_ASString_AllocatorDH

// @f4 0x142069a70  Scaleform/kernel/sf_hash.h:976
namespace ns_Scaleform_HashSetLH_dtor_ParagraphFormat {
class MemoryHeap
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
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct Scaleform_HashSetLH
{
    TableData* pTable;
};

void Scaleform_HashSetLH_dtor_ParagraphFormat(Scaleform_HashSetLH* owner)
{
    if (owner->pTable != 0)
    {
        unsigned long long lastIndex = owner->pTable->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->pTable->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->pTable->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(owner->pTable);
        owner->pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSetLH_dtor_ParagraphFormat

// @f4 0x142069ad0  Scaleform/kernel/sf_hash.h:976
namespace ns_Scaleform_HashSetLH_dtor_TextFormat {
class MemoryHeap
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
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct Scaleform_HashSetLH
{
    TableData* pTable;
};

void Scaleform_HashSetLH_dtor_TextFormat(Scaleform_HashSetLH* owner)
{
    if (owner->pTable != 0)
    {
        unsigned long long lastIndex = owner->pTable->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->pTable->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->pTable->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(owner->pTable);
        owner->pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSetLH_dtor_TextFormat

// @f4 0x142069b70  Scaleform/kernel/sf_hash.h:1480
namespace ns_Scaleform_HashUncachedLH_dtor_GFx {
class MemoryHeap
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
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct Scaleform_HashUncachedLH
{
    TableData* mHash;
};

void Scaleform_HashUncachedLH_dtor_GFx(Scaleform_HashUncachedLH* owner)
{
    if (owner->mHash != 0)
    {
        unsigned long long lastIndex = owner->mHash->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->mHash->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->mHash->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(owner->mHash);
        owner->mHash = 0;
    }
}
}   // namespace ns_Scaleform_HashUncachedLH_dtor_GFx

// @f4 0x142069c00  Scaleform/gfx/as3/as3_vm.h:210
void Scaleform_HashSetBase_dtor_ClassTraits(void*);
void Scaleform_HashSetBase_Clear_ClassTraits(void*);

void Scaleform_GFx_AS3_MultinameHash_dtor(void* apArg1)
{
    Scaleform_HashSetBase_Clear_ClassTraits(apArg1);
    Scaleform_HashSetBase_dtor_ClassTraits(apArg1);
}

// @f4 0x142069c20  Scaleform/gfx/as3/as3_vm.h:210
void Scaleform_HashSetBase_dtor_bool(void*);
void Scaleform_HashSetBase_Clear_bool(void*);

void Scaleform_GFx_AS3_MultinameHash_bool_2_dtor(void* apArg1)
{
    Scaleform_HashSetBase_Clear_bool(apArg1);
    Scaleform_HashSetBase_dtor_bool(apArg1);
}

// @f4 0x14206a070  Scaleform/gfx/as3/as3_gc.h:523
namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_dtor {

class MemoryHeap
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
    virtual void Free(void* block);
};

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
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

struct Scaleform_Hash
{
    Table* mHash;

    void ClearKeys()
    {
        uint64_t last = mHash->lastIndex;
        for (uint64_t index = 0; index <= last; ++index)
        {
            if (mHash->entries[index].key != -2)
                mHash->entries[index].key = -2;
        }
    }

    void Release()
    {
        if (mHash)
            (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(mHash);
        mHash = 0;
    }
};

struct Scaleform_GFx_AS3_RefCountCollector_328
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t FinalizeRoots_pRootHead;
    uint64_t unk48;
    uint64_t CollectorFunc;
    const void* secondVtable;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pLastPtr;
    Scaleform_Hash WProxyHash;
    uint32_t CurrentMaxGen;
    uint8_t Flags;
    uint8_t unk95;
    uint8_t unk96;
    uint8_t unk97;
    void* HeadDelayedPtrRelease;
};

void Scaleform_GFx_AS3_RefCountCollector_328_dtor(Scaleform_GFx_AS3_RefCountCollector_328* object)
{
    object->Flags |= 0x20;
    object->vtable = &Scaleform_GFx_AS3_RefCountCollector_328_vftable;
    Scaleform_GFx_AS3_RefCountCollector_328_Collect(object, 2, 0, 0);

    if (object->HeadDelayedPtrRelease)
        Scaleform_RefCountImpl_Release(object->HeadDelayedPtrRelease);

    if (object->WProxyHash.mHash)
    {
        object->WProxyHash.ClearKeys();
        object->WProxyHash.Release();
    }

    object->secondVtable = &Scaleform_GFx_AS3_RefCountBaseGC_328_vftable;
    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_dtor

// @f4 0x14206a120
namespace ns_Scaleform_GFx_AS3_SH2_dtor_1 {

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Scaleform_GFx_AS3_WeakProxy {
    int32_t RefCount;
};

struct Value {
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
    void Scaleform_GFx_AS3_SH2_dtor_1();

    uint32_t Flags;
    uint32_t pad04;
    Scaleform_GFx_AS3_WeakProxy* Bonus;
    void* p10;
    void* p18;
};

// Releases the value's payload.
void Value::Scaleform_GFx_AS3_SH2_dtor_1() {
    uint32_t bits = Flags;
    int32_t kind = bits & 0x1f;
    if (kind > 9) {
        bool isShared = ((bits >> 9) & 1) != 0;
        if (isShared) {
            Scaleform_GFx_AS3_WeakProxy* shared = Bonus;
            if (--shared->RefCount == 0) {
                Scaleform_Memory_pGlobalHeap->Free(shared);
            }
            Bonus = 0;
            Flags &= 0xfffffde0;
            p10 = 0;
            p18 = 0;
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SH2_dtor_1

// @f4 0x14206a180  Scaleform/gfx/as3/as3_codeexecute.h:303
namespace ns_Scaleform_GFx_AS3_SH2_dtor_2 {
struct Scaleform_GFx_AS3_SH2;
struct Scaleform_GFx_AS3_VSBase;
struct Scaleform_GFx_AS3_Value;
struct Scaleform_GFx_AS3_WeakProxy;
struct MemoryHeap;

struct Scaleform_GFx_AS3_SH2
{
    uint8_t pad0[0x18];
    Scaleform_GFx_AS3_VSBase* stack;
    void Scaleform_GFx_AS3_SH2_dtor_2();
};

struct Scaleform_GFx_AS3_VSBase
{
    Scaleform_GFx_AS3_Value* pCurrent;
};

struct Scaleform_GFx_AS3_Value
{
    unsigned int Flags;
    uint8_t pad4[0x4];
    Scaleform_GFx_AS3_WeakProxy* Bonus;
    void* m10;
    void* m18;
};

struct Scaleform_GFx_AS3_WeakProxy
{
    int RefCount;
};

struct MemoryHeap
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
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

void Scaleform_GFx_AS3_SH2::Scaleform_GFx_AS3_SH2_dtor_2()
{
    Scaleform_GFx_AS3_VSBase* value = this->stack;
    int count = 2;
    void* value11;
    do
    {
        value11 = value->pCurrent;
        count--;
        if (((int)(0x1f & value->pCurrent->Flags)) > 9)
        {
            void* __restrict value10;
            if (0 != (((uint8_t)(value->pCurrent->Flags >> 9) & 1)))
            {
                Scaleform_GFx_AS3_Value* value3 = value->pCurrent;
                void* value6 = value->pCurrent->Bonus;
                if (--value->pCurrent->Bonus->RefCount == 0)
                {
                    Scaleform_Memory_pGlobalHeap->Free(value6);
                }
                value3->Flags &= -0x220;
                value3->Bonus = 0;
                value3->m10 = 0;
                value10 = value3;
                value3->m18 = 0;
            }
            else
            {
                Scaleform_GFx_AS3_Value_ReleaseInternal(value->pCurrent);
                value10 = (value->pCurrent);
            }
            value11 = value10;
        }
        (*(__int64*)&value->pCurrent) += -0x20;
    } while (0 != (count));
}
}   // namespace ns_Scaleform_GFx_AS3_SH2_dtor_2

// @f4 0x14206ace0
namespace ns_Scaleform_Render_ShapeDataFloatTempl_dtor_Array {
struct Member18
{
	char Data[0x18];
};

struct Member30
{
	char data[0x8];
};

struct Scaleform_Render_ShapeDataFloatTempl
{
	char pad00[0x18];
	Member18 k18;
	Member30 k30;
};
void Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(void* apThis);
void Scaleform_ArrayDataBase_dtor_Render_FillStyleType(void* apThis);
void Scaleform_RefCountImplCore_dtor(Scaleform_Render_ShapeDataFloatTempl* apThis);

void Scaleform_Render_ShapeDataFloatTempl_dtor_Array(Scaleform_Render_ShapeDataFloatTempl* apThis)
{
	Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(&apThis->k30);
	Scaleform_ArrayDataBase_dtor_Render_FillStyleType(&apThis->k18);
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_dtor_Array

// @f4 0x14206ad10  Scaleform/gfx/as3/as3_marshalling.h:2156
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

    VM& Vm;
    Value& Result;
    R r;
};

template <class R>
UnboxArgV0<R>::~UnboxArgV0()
{
    if (!Vm.IsException()) {
        Value& value = Result;
        value.SetSInt32(r);
    }
}

// The holder's destructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV0<long>::~UnboxArgV0();

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_long_dtor

// @f4 0x14206ad50  Scaleform/gfx/as3/as3_marshalling.h:2156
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
    bool HandleException;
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
    void* Bonus;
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
    VM* Vm;
    Value* Result;
    ASString r;

    ~StringResult();
};

StringResult::~StringResult() {
    if (!Vm->HandleException) {
        Result->SetString(r);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_Scaleform_GFx_ASString_dtor

// @f4 0x14206ae10  Scaleform/gfx/gfx_asmovierootbase.h:55
namespace ns_Scaleform_GFx_ASMovieRootBase_dtor {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x10];
	unsigned __int64 pASSupport;
};

extern char Scaleform_GFx_ASMovieRootBase_vftable[];
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_RefCountImplCore_dtor(Object*);

void Scaleform_GFx_ASMovieRootBase_dtor(Object* apThis)
{
	apThis->p0 = Scaleform_GFx_ASMovieRootBase_vftable;
	unsigned __int64 u182 = apThis->pASSupport;
	if (u182)
	{
	Scaleform_RefCountImpl_Release(u182);
	}
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_GFx_ASMovieRootBase_dtor

// @f4 0x14206ae60
namespace ns_Scaleform_GFx_AS3_ASVM_dtor {
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ASVM;
}
}
}
struct ScriptReference;
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ScriptReference*);
extern void Scaleform_GFx_AS3_VM_dtor(Scaleform::GFx::AS3::ASVM*);

struct ScriptReference {
    unsigned& ReferenceFlags() {
        return *reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this) + 0x20);
    }
};

inline ScriptReference*& Property(Scaleform::GFx::AS3::ASVM* object, size_t index)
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

void Scaleform_GFx_AS3_ASVM_dtor(Scaleform::GFx::AS3::ASVM* object)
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

// @f4 0x14206b430  Scaleform/gfx/as3/as3_movieroot.h:351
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

// @f4 0x14206b550  Scaleform/gfx/as3/as3_movieroot.cpp:2481
namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionQueueType_dtor {
extern "C" void Scaleform_GFx_AS3_MovieRoot_ActionQueueType_Clear(void* self);
extern "C" void Scaleform_GFx_AS3_MovieRoot_ActionEntry_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct ActionEntry {
    ActionEntry* pNextEntry;
};

struct ActionQueueType {
    uint8_t unk00[0xb0];
    ActionEntry* pFreeEntry;
};

extern "C" void Scaleform_GFx_AS3_MovieRoot_ActionQueueType_dtor(ActionQueueType* self)
{
    Scaleform_GFx_AS3_MovieRoot_ActionQueueType_Clear(self);
    ActionEntry* node = self->pFreeEntry;
    if (node != nullptr) {
        do {
            ActionEntry* next = node->pNextEntry;
            Scaleform_GFx_AS3_MovieRoot_ActionEntry_dtor(node);
            void* obj = Scaleform_Memory_pGlobalHeap;
            reinterpret_cast<Scaleform::MemoryHeap*>(obj)->Free(node);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionQueueType_dtor

// @f4 0x14206b5a0  Scaleform/render/text/Text_Core.h:563
namespace ns_Scaleform_Render_Text_Allocator_dtor {

class MemoryHeap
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
    virtual void Free(void* block);
};

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct Table
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry entries[1];
};

struct TableRef
{
    Table* pTable;

    void Clear()
    {
        if (pTable)
        {

            uint64_t last = pTable->lastIndex;
            for (uint64_t index = 0; index <= last; ++index)
            {
                if (pTable->entries[index].key != -2)
                    pTable->entries[index].key = -2;
            }

            ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Free(pTable);
            pTable = 0;
        }
    }
};

struct Allocator
{
    const void* vtable;
    uint64_t unk08;
    TableRef TextFormatStorage;   // 10
    TableRef ParagraphFormatStorage;    // 18
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pHeap;
    uint64_t EntryTextFormat_pAllocator;
};

extern const char Scaleform_Render_Text_Allocator_vftable;

void Scaleform_Render_Text_TextFormat_dtor(void* member);
void Scaleform_RefCountNTSImplCore_dtor(void* object);

void Scaleform_Render_Text_Allocator_dtor(Allocator* object)
{
    object->vtable = &Scaleform_Render_Text_Allocator_vftable;
    Scaleform_Render_Text_TextFormat_dtor(&object->EntryTextFormat_pAllocator);
    object->ParagraphFormatStorage.Clear();
    object->TextFormatStorage.Clear();
    Scaleform_RefCountNTSImplCore_dtor(object);
}
}   // namespace ns_Scaleform_Render_Text_Allocator_dtor

// @f4 0x14206b670
namespace ns_Scaleform_AmpMovieObjectDesc_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct AmpMovieObjectDesc {
    uint8_t unk00[0x10];
    uint64_t Description;
    void** Children_Data_Data;
    uint64_t Children_Data_Size;
};

extern "C" void Scaleform_AmpMovieObjectDesc_dtor(AmpMovieObjectDesc* self)
{
    uint64_t count = self->Children_Data_Size;
    void** ptr = self->Children_Data_Data + (count - 1);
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
    reinterpret_cast<Scaleform::MemoryHeap*>(mgr)->Free(reinterpret_cast<void*>(self->Children_Data_Data));
    RefCounted* rc = reinterpret_cast<RefCounted*>(self->Description & 0xfffffffffffffffcULL);
    if (_InterlockedDecrement(&rc->refCount) == 0) {
        void* mgr2 = Scaleform_Memory_pGlobalHeap;
        reinterpret_cast<Scaleform::MemoryHeap*>(mgr2)->Free(rc);
    }
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_AmpMovieObjectDesc_dtor

// @f4 0x14206b700  Scaleform/gfx/as3/as3_avmbitmap.cpp:50
namespace ns_Scaleform_GFx_AS3_AvmBitmap_dtor {
struct MovieResource;
struct MovieHeap;

struct ASMovieRootBase
{
    void* dispatch;
    void* state;
    MovieHeap* pMovieImpl;
};

struct MovieCache
{
    const void* dispatch;
};

struct AvmBitmap
{
    const void* dispatch;
    uint64_t runtimeFlags;
    void* pWeakProxy;
    const void* contextDispatch;
    ASMovieRootBase* pASRoot;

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

extern const void* Scaleform_GFx_AS3_AvmBitmap_vftable_RefCountBaseWeakSupport[];
extern const void* Scaleform_GFx_AS3_AvmBitmap_vftable_LogBase[];
extern const void* Scaleform_GFx_AS3_AvmBitmap_vftable[];

void Scaleform_GFx_MovieImpl_AddMovieDefToKillList(MovieHeap* heap, MovieResource* movie);
void Scaleform_GFx_Resource_Release(MovieResource* resource);
void Scaleform_GFx_AS3_AvmDisplayObj_dtor(MovieCache* cache);
void Scaleform_GFx_DisplayObject_dtor(AvmBitmap* movie);

void Scaleform_GFx_AS3_AvmBitmap_dtor(AvmBitmap* instance)
{
    MovieResource* movie = instance->Movie();
    instance->dispatch = Scaleform_GFx_AS3_AvmBitmap_vftable_RefCountBaseWeakSupport;
    instance->contextDispatch = Scaleform_GFx_AS3_AvmBitmap_vftable_LogBase;
    instance->Cache().dispatch = Scaleform_GFx_AS3_AvmBitmap_vftable;
    if (movie)
        Scaleform_GFx_MovieImpl_AddMovieDefToKillList(instance->pASRoot->pMovieImpl, movie);

    instance->IsActive() &= false;
    if (MovieResource* overlay = instance->Overlay())
        Scaleform_GFx_Resource_Release(overlay);
    if (MovieResource* movieToRelease = instance->Movie())
        Scaleform_GFx_Resource_Release(movieToRelease);
    Scaleform_GFx_AS3_AvmDisplayObj_dtor(&instance->Cache());
    Scaleform_GFx_DisplayObject_dtor(instance);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmBitmap_dtor

// @f4 0x14206b7c0  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:40
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_dtor {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
struct DisplayObject
{
    char pad0[0x20];
    unsigned long RefCount; // +0x20
};
}
}
}
}
}

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct AvmDisplayObj
{
    char pad0[0x8];
    uint64_t pAS3CollectiblePtr; // +0x8
    char pad10[0x10];
    uint64_t pClassName; // +0x20
};
}
}
}

class MemoryHeap {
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
    virtual void Free(uint64_t) = 0;
};
uint64_t Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

extern unsigned char Scaleform_GFx_AS3_AvmDisplayObj_vftable[];
extern uint64_t Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AvmDisplayObjBase_vftable[];

uint64_t Scaleform_GFx_AS3_AvmDisplayObj_dtor(uint64_t self)
{
    Scaleform::GFx::AS3::AvmDisplayObj* pThis = reinterpret_cast<Scaleform::GFx::AS3::AvmDisplayObj*>(self);
    const uint64_t value1 = pThis->pClassName;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_AvmDisplayObj_vftable);
    const uint64_t value3 = Scaleform_Memory_pGlobalHeap;
    reinterpret_cast<MemoryHeap*>(value3)->Free(value1);
    const uint64_t value6 = pThis->pAS3CollectiblePtr;
    if (value6 != 0) {
        if ((static_cast<uint8_t>(value6) & 1) != 0) {
            pThis->pAS3CollectiblePtr = value6 - 0x1;
            *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AvmDisplayObjBase_vftable);
            return reinterpret_cast<uintptr_t>(Scaleform_GFx_AvmDisplayObjBase_vftable);
        }
        const uint32_t value7 = reinterpret_cast<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject*>(value6)->RefCount;
        if ((value7 & 0x3fffff) != 0) {
            reinterpret_cast<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject*>(value6)->RefCount = (value7 - 1);
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value6);
            *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AvmDisplayObjBase_vftable);
            return reinterpret_cast<uintptr_t>(Scaleform_GFx_AvmDisplayObjBase_vftable);
        }
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AvmDisplayObjBase_vftable);
        return reinterpret_cast<uintptr_t>(Scaleform_GFx_AvmDisplayObjBase_vftable);
    }
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AvmDisplayObjBase_vftable);
    return reinterpret_cast<uintptr_t>(Scaleform_GFx_AvmDisplayObjBase_vftable);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_dtor

// @f4 0x14206b8a0  Scaleform/gfx/as3/as3_avmloader.cpp:33
namespace ns_Scaleform_GFx_AS3_AvmLoader_dtor {
extern "C" void* Scaleform_GFx_AvmDisplayObjBase_vftable;
extern "C" void* Scaleform_GFx_AS3_AvmLoader_vftable_RefCountBaseWeakSupport;
extern "C" void* Scaleform_GFx_AS3_AvmLoader_vftable_LogBase;
extern "C" void* Scaleform_GFx_AS3_AvmLoader_vftable_AvmInteractiveObjBase;
extern "C" void* Scaleform_GFx_AS3_AvmLoader_vftable;
extern "C" void* Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmDisplayObj;
extern "C" void Scaleform_GFx_AS3_AvmDisplayObj_dtor(void* self);
extern "C" void Scaleform_GFx_DisplayObjContainer_dtor(void* self);

struct AvmLoader {
    uint8_t unk00[0x6d];
    uint8_t AvmObjOffset;
    uint8_t unk6e[0xda];
    void* unk148;
    uint8_t unk150[8];
    void* unk158;
};

extern "C" void Scaleform_GFx_AS3_AvmLoader_dtor(AvmLoader* self)
{
    uint8_t* rcx = (uint8_t*)self + 0x110;
    void* rdx = &Scaleform_GFx_AvmDisplayObjBase_vftable;
    self->AvmObjOffset = 0;
    *(void**)(rcx - 0x110) = &Scaleform_GFx_AS3_AvmLoader_vftable_RefCountBaseWeakSupport;
    *(void**)(rcx - 0xf8) = &Scaleform_GFx_AS3_AvmLoader_vftable_LogBase;
    self->unk148 = &Scaleform_GFx_AS3_AvmLoader_vftable_AvmInteractiveObjBase;
    self->unk158 = &Scaleform_GFx_AS3_AvmLoader_vftable;
    *(void**)(rcx + 0x48) = rdx;
    *(void**)(rcx) = &Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmDisplayObj;
    *(void**)(rcx + 0x38) = rdx;
    Scaleform_GFx_AS3_AvmDisplayObj_dtor(rcx);
    Scaleform_GFx_DisplayObjContainer_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmLoader_dtor

// @f4 0x14206b950  Scaleform/gfx/as3/as3_avmsprite.cpp:44
namespace ns_Scaleform_GFx_AS3_AvmSprite_dtor {

extern const void* const Scaleform_GFx_AS3_AvmSprite_vftable_AvmDisplayObj;
extern const void* const Scaleform_GFx_AS3_AvmSprite_vftable_AvmInteractiveObjBase;
extern const void* const Scaleform_GFx_AS3_AvmSprite_vftable_AvmDisplayObjContainer;
extern const void* const Scaleform_GFx_AS3_AvmSprite_vftable_AvmSpriteBase;
extern const void* const Scaleform_GFx_AvmDisplayObjBase_vftable;
extern const void* const Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmDisplayObj;
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct AvmSprite;
void Scaleform_GFx_AS3_AvmDisplayObj_dtor(AvmSprite* self);

struct AvmSprite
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

void AvmSprite::Scaleform_GFx_AS3_AvmSprite_dtor()
{
    vftable00 = &Scaleform_GFx_AS3_AvmSprite_vftable_AvmDisplayObj;
    vftable38 = &Scaleform_GFx_AS3_AvmSprite_vftable_AvmInteractiveObjBase;
    vftable48 = &Scaleform_GFx_AS3_AvmSprite_vftable_AvmDisplayObjContainer;
    vftable50 = &Scaleform_GFx_AS3_AvmSprite_vftable_AvmSpriteBase;
    Scaleform_Memory_pGlobalHeap->Free(pData);
    vftable50 = &Scaleform_GFx_AvmDisplayObjBase_vftable;
    vftable00 = &Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmDisplayObj;
    vftable48 = &Scaleform_GFx_AvmDisplayObjBase_vftable;
    vftable38 = &Scaleform_GFx_AvmDisplayObjBase_vftable;
    Scaleform_GFx_AS3_AvmDisplayObj_dtor(this);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_dtor

// @f4 0x14206ba40  Scaleform/gfx/as3/as3_instance.cpp:197
namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor {
// vtables of the owning object's class hierarchy  src: RTTI
extern "C" char Scaleform_GFx_AS3_InstanceTraits_CTraits_vftable;
extern "C" char Scaleform_GFx_AS3_InstanceTraits_Traits_vftable;

// The engine's default block allocator, held in a global.  src: RTTI (vtable of the global)
class MemoryHeap {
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
    virtual void Free(void* block) = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// One element of the owned array.
struct Element {
    void* unk00;
    void* Obj;
    void* unk10;
    void* Name_Bonus;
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
    uint32_t RefCount;
};

// The owning object.  src: RTTI (the two vtables stored at +0)
struct Scaleform_GFx_AS3_InstanceTraits_CTraits {
    void* vftable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* FirstOwnSlotNum;
    void* Parent;
    void* VArray_Data_Data;
    void* VArray_Data_Size;
    void* VArray_Data_Policy;
    void* Set;
    void* FirstOwnSlotInd;
    void* FixedValueSlotNumber;
    void* unk68;
    void* Flags;
    void* unk78;
    void* pVM;
    void* pConstructor;
    void* pParent;
    void* pVTable_pObject;
    void* unkA0;
    void* InitScope_Data_Data;
    void* InitScope_Data_Size;
    void* InitScope_Data_Policy;
    void* InitScope_Data_pHeap;
    void* Ns;
    void* CI;
    void* ImplementsInterfaces_Data_Data;
    uint64_t ImplementsInterfaces_Data_Size;

    // Tears down the owned element array and releases its block and reference.  src: reasoned name
    void ReleaseResources();
};

void Scaleform_GFx_AS3_InstanceTraits_CTraits::ReleaseResources()
{
    void** slot = &this->vftable;
    *slot = &Scaleform_GFx_AS3_InstanceTraits_CTraits_vftable;

    Element* element = (Element*)this->ImplementsInterfaces_Data_Data - 1;
    uint64_t count = this->ImplementsInterfaces_Data_Size;
    element += count;
    while (count != 0) {
        Scaleform_GFx_AS3_Multiname_dtor(element);
        --element;
        --count;
    }

    Scaleform_Memory_pGlobalHeap->Free(this->ImplementsInterfaces_Data_Data);

    void** baseSlot = &this->vftable;
    *baseSlot = &Scaleform_GFx_AS3_InstanceTraits_Traits_vftable;

    RefTarget* target = (RefTarget*)this->Ns;
    if (target != nullptr) {
        if (((uintptr_t)target & 1) != 0) {
            this->Ns = (RefTarget*)((uintptr_t)target - 1);
        } else {
            uint32_t refs = target->RefCount;
            if ((refs & 0x3fffff) != 0) {
                target->RefCount = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
            }
        }
    }

    Scaleform_GFx_AS3_Traits_dtor(this);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor

// @f4 0x14206bb00  Scaleform/gfx/as3/as3_vm.cpp:1466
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
    int Ind;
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
    unsigned __int64 value[2];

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
    MethodBodyInfo** MethodBodies_Info_Data_Data;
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
    SPtr<Namespace> DefXMLNamespace;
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
        (((VMAbcFileImpl*)pFile)->pVM)->stack.ReleaseReserved(PrevFirstStackPos);

        int index = MBIIndex.Ind;
        MethodBodyInfo* body = ((VMAbcFileImpl*)pFile)->pMethodBodies->MethodBodies_Info_Data_Data[index];
        pRegisterFile->ReleaseReserved(body->maxRegisters);

        ClearScopeStack();

        SPtr<Namespace> ns = DefXMLNamespace;
        (((VMAbcFileImpl*)pFile)->pVM)->DefXMLNamespace = ns;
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
            Invoker.value[0] = 0;
            Invoker.value[1] = 0;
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

// @f4 0x14206bcd0  Scaleform/gfx/as3/as3_object.cpp:1959
namespace ns_Scaleform_GFx_AS3_Class_dtor {
uint64_t Scaleform_GFx_AS3_Object_dtor(uint64_t);
uint64_t Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

extern unsigned char Scaleform_GFx_AS3_Class_vftable[];

struct Class {
    uint64_t field0;
    uint8_t unknown8[56];
    uint64_t ParentClass;
    uint64_t pPrototype;
};

uint64_t Scaleform_GFx_AS3_Class_dtor(Class* typed1)
{
    typed1->field0 = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_Class_vftable);
    const uint64_t value191 = typed1->pPrototype;
    if (value191 != 0) {
        if ((static_cast<uint8_t>(value191) & 1) != 0) {
            typed1->pPrototype = value191 - 0x1;
        } else {
            const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value191 + 0x20);
            if ((value431 & 0x3fffff) != 0) {
                *reinterpret_cast<uint32_t*>(value191 + 0x20) = (value431 - 1);
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value191);
            }
        }
    }
    const uint64_t value631 = typed1->ParentClass;
    if (value631 != 0) {
        if ((static_cast<uint8_t>(value631) & 1) != 0) {
            typed1->ParentClass = value631 - 0x1;
        } else {
            const uint32_t value981 = *reinterpret_cast<const uint32_t*>(value631 + 0x20);
            if ((value981 & 0x3fffff) != 0) {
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
namespace Scaleform { class MemoryHeap; }
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct VTable {
    uint64_t unk_field_1[12];
    void (*Free)(void*, void*);
};

struct ClassInfo {
    void* inst_info_obj_traits_Data_Data;
    uint64_t unk_field_2[5];
    void* inst_info_implemented_interfaces_info_Data_Data;
    uint64_t unk_field_3[2];
    void* stat_info_obj_traits_Data_Data;
};

extern "C" void Scaleform_GFx_AS3_Abc_ClassInfo_dtor(ClassInfo* self)
{
    void* global = Scaleform_Memory_pGlobalHeap;
    VTable* vt = *reinterpret_cast<VTable**>(global);
    vt->Free(global, self->stat_info_obj_traits_Data_Data);

    global = Scaleform_Memory_pGlobalHeap;
    vt = *reinterpret_cast<VTable**>(global);
    vt->Free(global, self->inst_info_implemented_interfaces_info_Data_Data);

    global = Scaleform_Memory_pGlobalHeap;
    vt = *reinterpret_cast<VTable**>(global);
    vt->Free(global, self->inst_info_obj_traits_Data_Data);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_ClassInfo_dtor

// @f4 0x14206bdb0  Scaleform/gfx/as3/abc/AS3_Abc.h:1077
namespace ns_Scaleform_GFx_AS3_Abc_ClassTable_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct ClassTable {
    void** Info_Data_Data;
    uint64_t Info_Data_Size;
};

struct Elem {
    uint8_t unk00[0x30];
    void* unk30;
    uint8_t unk38[0x10];
    void* unk48;
};

extern "C" void Scaleform_GFx_AS3_Abc_ClassTable_dtor(ClassTable* self)
{
    for (uint64_t i = 0; i < self->Info_Data_Size; ++i) {
        Elem* elem = static_cast<Elem*>(self->Info_Data_Data[i]);
        if (elem != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(Scaleform_Memory_pGlobalHeap, elem->unk48);
            reinterpret_cast<Scaleform::MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Free(elem->unk30);
            reinterpret_cast<Scaleform::MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Free(*reinterpret_cast<void**>(elem));
            reinterpret_cast<Scaleform::MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Free(elem);
        }
    }
    void** vtbl = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(Scaleform_Memory_pGlobalHeap, self->Info_Data_Data);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_ClassTable_dtor

// @f4 0x14206be50
namespace ns_Scaleform_Render_ComplexFill_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);

struct ComplexFill {
    void* vtable;
    uint64_t unk08;
    void* pImage;
    void* pGradient;
};

extern "C" void Scaleform_Render_ComplexFill_dtor(ComplexFill* self)
{
    if (self->pGradient != nullptr) {
        Scaleform_RefCountImpl_Release(self->pGradient);
    }
    if (self->pImage != nullptr) {
        reinterpret_cast<Scaleform::Render::Image*>(self->pImage)->Release();
    }
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_Render_ComplexFill_dtor

// @f4 0x14206be90
namespace ns_Scaleform_GFx_AS3_Abc_ConstPool_dtor {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Abc
{
struct ConstPool
{
    char pad0[0x10];
    uint64_t ConstInt_Data_Data; // +0x10
    char pad18[0x10];
    uint64_t ConstUInt_Data_Data; // +0x28
    char pad30[0x10];
    uint64_t ConstStr_Data_Data; // +0x40
    char pad48[0x10];
    uint64_t ConstNamespace_Data_Data; // +0x58
    char pad60[0x10];
    uint64_t const_ns_set_Data_Data; // +0x70
    char pad78[0x10];
    uint64_t const_multiname_Data_Data; // +0x88
};
}
}
}
}

class MemoryHeap {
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
    virtual void Free(uint64_t) = 0;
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
    virtual uint64_t Free(uint64_t) = 0;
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
    virtual uint64_t Free(uint64_t) = 0;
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
    virtual uint64_t Free(uint64_t) = 0;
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
    virtual uint64_t Free(uint64_t) = 0;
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
    virtual uint64_t Free(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_GFx_AS3_Abc_ConstPool_dtor(uint64_t self)
{
    Scaleform::GFx::AS3::Abc::ConstPool* pThis = reinterpret_cast<Scaleform::GFx::AS3::Abc::ConstPool*>(self);
    const uint64_t value1 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value3 = pThis->const_multiname_Data_Data;
    reinterpret_cast<MemoryHeap*>(value1)->Free(value3);
    const uint64_t value5 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value6 = pThis->const_ns_set_Data_Data;
    reinterpret_cast<DispatchInterface_2b*>(value5)->Free(value6);
    const uint64_t value9 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value10 = pThis->ConstNamespace_Data_Data;
    reinterpret_cast<DispatchInterface_3c*>(value9)->Free(value10);
    const uint64_t value13 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value14 = pThis->ConstStr_Data_Data;
    reinterpret_cast<DispatchInterface_4d*>(value13)->Free(value14);
    const uint64_t value17 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value18 = pThis->ConstUInt_Data_Data;
    reinterpret_cast<DispatchInterface_5e*>(value17)->Free(value18);
    const uint64_t value21 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value22 = pThis->ConstInt_Data_Data;
    return reinterpret_cast<DispatchInterface_74*>(value21)->Free(value22);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_ConstPool_dtor

// @f4 0x14206bfa0  Scaleform/gfx/as3/as3_avmstage.cpp:39
extern "C" void Scaleform_RefCountNTSImpl_Release(void* self);
extern "C" void Scaleform_GFx_InteractiveObject_dtor(void* self);
extern "C" void* Scaleform_GFx_AS3_FrameCounter_vftable_RefCountBaseWeakSupport;
extern "C" void* Scaleform_GFx_AS3_FrameCounter_vftable_LogBase;

extern "C" void Scaleform_GFx_AS3_FrameCounter_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &Scaleform_GFx_AS3_FrameCounter_vftable_RefCountBaseWeakSupport;
    *reinterpret_cast<void**>(p + 0x18) = &Scaleform_GFx_AS3_FrameCounter_vftable_LogBase;
    void* ptr = *reinterpret_cast<void**>(p + 0xD8);
    if (ptr != nullptr) {
        Scaleform_RefCountNTSImpl_Release(ptr);
    }
    Scaleform_GFx_InteractiveObject_dtor(self);
}

// @f4 0x14206c170
namespace ns_Scaleform_GFx_ImageResource_ImageDelegate_dtor {
struct Image // src: reasoned
{
    void* vtable;
};

struct ImageDelegate // src: PDB 1.10.155
{
    char pad_0[0x28];
    Image* pImage;
};

void __fastcall Scaleform_Render_Image_dtor(ImageDelegate* thisPtr); // src: PDB 1.10.155

void __fastcall Scaleform_GFx_ImageResource_ImageDelegate_dtor(ImageDelegate* thisPtr) // src: PDB 1.10.155
{
    Image* pObject = thisPtr->pImage;
    if (pObject != nullptr)
    {
        ((Scaleform::Render::Image *)pObject)->Release();
    }
    Scaleform_Render_Image_dtor(thisPtr);
}
}   // namespace ns_Scaleform_GFx_ImageResource_ImageDelegate_dtor

// @f4 0x14206c1a0
namespace Scaleform
{
    namespace Render
    {
        struct ImageDelegate
        {
            char pad0[0x28];
            void* pImage; // +0x28
        };
    }
}

extern "C" {
    typedef void (*FUN_VTABLE_CALL_14206C170)(void*);
    void Scaleform_Render_Image_dtor(void* param);
}

void Scaleform_Render_ImageDelegate_dtor(void* self) {
    void* target = ((Scaleform::Render::ImageDelegate*)self)->pImage;
    if (target != nullptr) {
        void** vtable = (void**)(*(void**)target);
        FUN_VTABLE_CALL_14206C170 func = (FUN_VTABLE_CALL_14206C170)(*(void**)((uint8_t*)vtable + 0x10));
        func(target);
    }
    Scaleform_Render_Image_dtor(self);
}

// @f4 0x14206c1d0
namespace Scaleform
{
    namespace Render
    {
        namespace Text
        {
            struct ImageDesc
            {
                char pad0[0x10];
                void* pImage; // +0x10
            };
        }
    }
}

extern "C" {
    typedef void (*FUN_VTABLE_CALL_14206C1D0)(void*);
    void Scaleform_RefCountNTSImplCore_dtor(void* param);
}

void Scaleform_Render_Text_ImageDesc_dtor(void* self) {
    void* target = ((Scaleform::Render::Text::ImageDesc*)self)->pImage;
    if (target != nullptr) {
        void** vtable = (void**)(*(void**)target);
        FUN_VTABLE_CALL_14206C1D0 func = (FUN_VTABLE_CALL_14206C1D0)(*(void**)((uint8_t*)vtable + 0x10));
        func(target);
    }
    Scaleform_RefCountNTSImplCore_dtor(self);
}

// @f4 0x14206c290  Scaleform/gfx/as3/as3_instance.cpp:396
namespace ns_Scaleform_GFx_AS3_Instance_dtor {
struct Instance;

struct Instance
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 pTraits;
};

extern char Scaleform_GFx_AS3_Instance_vftable[];
void Scaleform_GFx_AS3_Traits_DestructTail(unsigned __int64, Instance*);
void Scaleform_GFx_AS3_Object_dtor(Instance*);

void Scaleform_GFx_AS3_Instance_dtor(Instance* apThis)
{
	apThis->p0 = Scaleform_GFx_AS3_Instance_vftable;
	Scaleform_GFx_AS3_Traits_DestructTail(apThis->pTraits & 0xfffffffffffffffe, apThis);
	Scaleform_GFx_AS3_Object_dtor(apThis);
}
}   // namespace ns_Scaleform_GFx_AS3_Instance_dtor

// @f4 0x14206c2c0
namespace ns_Scaleform_GFx_AS3_Abc_Instance_dtor {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Abc
{
struct Instance
{
    uint64_t obj_traits_Data_Data; // +0x0
    char pad8[0x28];
    uint64_t implemented_interfaces_info_Data_Data; // +0x30
};
}
}
}
}

class MemoryHeap {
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
    virtual void Free(uint64_t) = 0;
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
    virtual uint64_t Free(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_GFx_AS3_Abc_Instance_dtor(uint64_t self)
{
    const uint64_t value1 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value3 = reinterpret_cast<Scaleform::GFx::AS3::Abc::Instance*>(self)->implemented_interfaces_info_Data_Data;
    reinterpret_cast<MemoryHeap*>(value1)->Free(value3);
    const uint64_t value5 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value6 = reinterpret_cast<Scaleform::GFx::AS3::Abc::Instance*>(self)->obj_traits_Data_Data;
    return reinterpret_cast<DispatchInterface_2c*>(value5)->Free(value6);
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
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_dtor_ClassTraits {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct Scaleform_GFx_AS3_RefCountBaseGC_328 {
    char pad00[0x20];
    uint32_t RefCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Scaleform_GFx_AS3_RefCountBaseGC_328* object);

struct Scaleform_GFx_ASStringNode {
    char pad00[0x18];
    int32_t RefCount;  // 18
};
// Release the owner once its last user is gone.
void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform_GFx_ASStringNode* owner);

// A value holding an object pointer; bit 0 set marks a tagged (unowned) pointer.
struct Scaleform_GFx_AS3_MultinameHash_Key {
    Scaleform_GFx_ASStringNode* Name;  // 00
    uintptr_t pNs;       // 08

    void Scaleform_GFx_AS3_MultinameHash_Key_dtor_ClassTraits();
};

// Release the held object and the owner.
void Scaleform_GFx_AS3_MultinameHash_Key::Scaleform_GFx_AS3_MultinameHash_Key_dtor_ClassTraits()
{
    uintptr_t held = pNs;
    if (held != 0)
    {
        if (held & 1)
        {
            pNs = held - 1;
        }
        else
        {
            Scaleform_GFx_AS3_RefCountBaseGC_328* gcObject = reinterpret_cast<Scaleform_GFx_AS3_RefCountBaseGC_328*>(held);
            uint32_t count = gcObject->RefCount;
            if (count & 0x3fffff)
            {
                gcObject->RefCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(gcObject);
            }
        }
    }
    Scaleform_GFx_ASStringNode* valueOwner = Name;
    if (--valueOwner->RefCount == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(valueOwner);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_dtor_ClassTraits

// @f4 0x14206c420
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_dtor_bool {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct Scaleform_GFx_AS3_RefCountBaseGC_328 {
    char pad00[0x20];
    uint32_t RefCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Scaleform_GFx_AS3_RefCountBaseGC_328* object);

struct Scaleform_GFx_ASStringNode {
    char pad00[0x18];
    int32_t RefCount;  // 18
};
// Release the owner once its last user is gone.
void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform_GFx_ASStringNode* owner);

// A value holding an object pointer; bit 0 set marks a tagged (unowned) pointer.
struct Scaleform_GFx_AS3_MultinameHash_bool_2_Key {
    Scaleform_GFx_ASStringNode* Name;  // 00
    uintptr_t pNs;       // 08

    void Scaleform_GFx_AS3_MultinameHash_Key_dtor_bool();
};

// Release the held object and the owner.
void Scaleform_GFx_AS3_MultinameHash_bool_2_Key::Scaleform_GFx_AS3_MultinameHash_Key_dtor_bool()
{
    uintptr_t held = pNs;
    if (held != 0)
    {
        if (held & 1)
        {
            pNs = held - 1;
        }
        else
        {
            Scaleform_GFx_AS3_RefCountBaseGC_328* gcObject = reinterpret_cast<Scaleform_GFx_AS3_RefCountBaseGC_328*>(held);
            uint32_t count = gcObject->RefCount;
            if (count & 0x3fffff)
            {
                gcObject->RefCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(gcObject);
            }
        }
    }
    Scaleform_GFx_ASStringNode* valueOwner = Name;
    if (--valueOwner->RefCount == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(valueOwner);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_dtor_bool

// @f4 0x14206c490  Scaleform/gfx/as3/as3_movieroot.cpp:3092
namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_dtor {
struct LoadQueueEntry;
struct Scaleform_GFx_AS3_Instances_fl_net_URLRequest;
struct Scaleform_GFx_AS3_Instances_fl_net_URLLoader;
struct Scaleform_GFx_AS3_Instances_fl_display_Loader;
struct Object5;
struct MemoryHeap;

struct LoadQueueEntry
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* URL; // +0x18
    uint8_t pad20[0x8];
    Scaleform_GFx_AS3_Instances_fl_display_Loader* mLoader; // +0x28
    Scaleform_GFx_AS3_Instances_fl_net_URLLoader* mURLLoader; // +0x30
    Scaleform_GFx_AS3_Instances_fl_net_URLRequest* mURLRequest; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0xf];
    void* NotifyLoadInitCInterface; // +0x50
};

struct Scaleform_GFx_AS3_Instances_fl_net_URLRequest
{
    uint8_t pad0[0x20];
    int RefCount; // +0x20
};

struct Scaleform_GFx_AS3_Instances_fl_net_URLLoader
{
    uint8_t pad0[0x20];
    int RefCount; // +0x20
};

struct Scaleform_GFx_AS3_Instances_fl_display_Loader
{
    uint8_t pad0[0x20];
    int RefCount; // +0x20
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct MemoryHeap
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
    virtual void Free(Object5*);
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_LoadQueueEntry_vftable[];
extern unsigned char Scaleform_GFx_AS3_LoadQueueEntry_vftable[];
void* Scaleform_AutoPtr_dtor_ArrayPOD(void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void* Scaleform_RefCountImpl_Release(void*);

void Scaleform_GFx_AS3_LoadQueueEntry_dtor(LoadQueueEntry* apArg1)
{
    apArg1->m0 = Scaleform_GFx_AS3_LoadQueueEntry_vftable;
    if (apArg1->NotifyLoadInitCInterface != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->NotifyLoadInitCInterface);
        apArg1->NotifyLoadInitCInterface = 0;
    }
    if (apArg1->NotifyLoadInitCInterface != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->NotifyLoadInitCInterface);
    }
    Scaleform_AutoPtr_dtor_ArrayPOD(&apArg1->m40);
    if (apArg1->mURLRequest != 0)
    {
        if ((((unsigned __int64)apArg1->mURLRequest) & 1) != 0)
        {
            apArg1->mURLRequest = (Scaleform_GFx_AS3_Instances_fl_net_URLRequest*)((uint8_t*)apArg1->mURLRequest - 1);
        }
        else
        {
            if ((apArg1->mURLRequest->RefCount & 0x3fffff) != 0)
            {
                void* value5 = apArg1->mURLRequest;
                --apArg1->mURLRequest->RefCount;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value5);
            }
        }
    }
    if (apArg1->mURLLoader != 0)
    {
        if ((((unsigned __int64)apArg1->mURLLoader) & 1) != 0)
        {
            apArg1->mURLLoader = (Scaleform_GFx_AS3_Instances_fl_net_URLLoader*)((uint8_t*)apArg1->mURLLoader - 1);
        }
        else
        {
            if ((apArg1->mURLLoader->RefCount & 0x3fffff) != 0)
            {
                void* value8 = apArg1->mURLLoader;
                --apArg1->mURLLoader->RefCount;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value8);
            }
        }
    }
    if (apArg1->mLoader != 0)
    {
        if ((((unsigned __int64)apArg1->mLoader) & 1) != 0)
        {
            apArg1->mLoader = (Scaleform_GFx_AS3_Instances_fl_display_Loader*)((uint8_t*)apArg1->mLoader - 1);
        }
        else
        {
            if ((apArg1->mLoader->RefCount & 0x3fffff) != 0)
            {
                void* value11 = apArg1->mLoader;
                --apArg1->mLoader->RefCount;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value11);
            }
        }
    }
    unsigned __int64 value13 = ((unsigned __int64)apArg1->URL) & 0xfffffffffffffffc;
    apArg1->m0 = Scaleform_GFx_LoadQueueEntry_vftable;
    Object5* sub = (Object5*)value13;
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(sub);
        return;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_dtor

// @f4 0x14206c5c0  Scaleform/gfx/as3/as3_movieroot.cpp:3140
namespace ns_Scaleform_GFx_AS3_LoadQueueEntryMT_LoadMovie_dtor {
struct LoadQueueEntryMT_LoadMovie;

struct LoadQueueEntryMT_LoadMovie
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 pPreloadTask;
};

extern char Scaleform_GFx_AS3_LoadQueueEntryMT_LoadMovie_vftable[];
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_GFx_LoadQueueEntryMT_dtor(LoadQueueEntryMT_LoadMovie*);

void Scaleform_GFx_AS3_LoadQueueEntryMT_LoadMovie_dtor(LoadQueueEntryMT_LoadMovie* apThis)
{
	apThis->p0 = Scaleform_GFx_AS3_LoadQueueEntryMT_LoadMovie_vftable;
	unsigned __int64 u282 = apThis->pPreloadTask;
	if (u282)
	{
	Scaleform_RefCountImpl_Release(u282);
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

// @f4 0x14206c660  Scaleform/gfx/as3/as3_movieroot.h:449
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

// @f4 0x14206c6e0  Scaleform/gfx/as3/abc/AS3_Abc.h:594
namespace ns_Scaleform_GFx_AS3_Abc_MetadataTable_dtor {
namespace Scaleform { class MemoryHeap; }
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct MetadataTable {
    void** Info_Data_Data;
    uint64_t Info_Data_Size;
};

struct VTable {
    void* pad[12];
    void (*Free)(void*, void*);
};

extern "C" void Scaleform_GFx_AS3_Abc_MetadataTable_dtor(MetadataTable* self)
{
    for (uint64_t i = 0; i < self->Info_Data_Size; ++i) {
        void* item = self->Info_Data_Data[i];
        if (item != nullptr) {
            VTable* vt = *reinterpret_cast<VTable**>(Scaleform_Memory_pGlobalHeap);
            vt->Free(Scaleform_Memory_pGlobalHeap, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(item) + 0x10));
            vt = *reinterpret_cast<VTable**>(Scaleform_Memory_pGlobalHeap);
            vt->Free(Scaleform_Memory_pGlobalHeap, item);
        }
    }
    VTable* vt = *reinterpret_cast<VTable**>(Scaleform_Memory_pGlobalHeap);
    vt->Free(Scaleform_Memory_pGlobalHeap, self->Info_Data_Data);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MetadataTable_dtor

// @f4 0x14206c760
namespace ns_Scaleform_GFx_AS3_MethodInfo_dtor {
namespace Scaleform { class MemoryHeap; }
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct MethodInfo {
    uint64_t MaxOpStackSize;
    uint64_t OpCode_Data_Data;
    uint64_t OpCode_Data_Size;
    uint64_t OpCode_Data_Policy;
    uint64_t Exception_info_Data_Data;
};

extern "C" void Scaleform_GFx_AS3_MethodInfo_dtor(MethodInfo* self)
{
    void* obj = Scaleform_Memory_pGlobalHeap;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, void*);
    Func f = reinterpret_cast<Func>(vtable[0x60 / 8]);
    f(obj, reinterpret_cast<void*>(self->Exception_info_Data_Data));
    obj = Scaleform_Memory_pGlobalHeap;
    vtable = *reinterpret_cast<void***>(obj);
    f = reinterpret_cast<Func>(vtable[0x60 / 8]);
    f(obj, reinterpret_cast<void*>(self->OpCode_Data_Data));
}
}   // namespace ns_Scaleform_GFx_AS3_MethodInfo_dtor

// @f4 0x14206c7a0
namespace ns_Scaleform_GFx_AS3_Abc_MethodInfo_dtor {
namespace Scaleform { class MemoryHeap; }
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct MethodInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t ParamTypes_Data_Data;
    uint64_t ParamTypes_Data_Size;
    uint64_t ParamTypes_Data_Policy;
    uint64_t OptionalParams_Data_Data;
    uint64_t OptionalParams_Data_Size;
    uint64_t OptionalParams_Data_Policy;
    uint64_t ParamNames_Data_Data;
};

extern "C" void Scaleform_GFx_AS3_Abc_MethodInfo_dtor(MethodInfo* self)
{
    void** obj = reinterpret_cast<void**>(Scaleform_Memory_pGlobalHeap);
    void** vtable = reinterpret_cast<void**>(*obj);
    typedef void (*FreeFunc)(void*, void*);
    FreeFunc freeFunc = reinterpret_cast<FreeFunc>(vtable[0xC]);
    freeFunc(obj, reinterpret_cast<void*>(self->ParamNames_Data_Data));
    obj = reinterpret_cast<void**>(Scaleform_Memory_pGlobalHeap);
    vtable = reinterpret_cast<void**>(*obj);
    freeFunc = reinterpret_cast<FreeFunc>(vtable[0xC]);
    freeFunc(obj, reinterpret_cast<void*>(self->OptionalParams_Data_Data));
    obj = reinterpret_cast<void**>(Scaleform_Memory_pGlobalHeap);
    vtable = reinterpret_cast<void**>(*obj);
    freeFunc = reinterpret_cast<FreeFunc>(vtable[0xC]);
    freeFunc(obj, reinterpret_cast<void*>(self->ParamTypes_Data_Data));
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MethodInfo_dtor

// @f4 0x14206c7f0  Scaleform/gfx/as3/abc/AS3_Abc.h:503
namespace ns_Scaleform_GFx_AS3_Abc_MethodTable_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct MethodTable {
    void** Info_Data_Data;
    uint64_t Info_Data_Size;
};

struct Elem {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x10];
    void* unk28;
    uint8_t unk30[0x10];
    void* unk40;
};

extern "C" void Scaleform_GFx_AS3_Abc_MethodTable_dtor(MethodTable* self)
{
    for (uint64_t i = 0; i < self->Info_Data_Size; ++i) {
        Elem* elem = static_cast<Elem*>(self->Info_Data_Data[i]);
        if (elem != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(Scaleform_Memory_pGlobalHeap, elem->unk40);
            reinterpret_cast<Scaleform::MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Free(elem->unk28);
            reinterpret_cast<Scaleform::MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Free(elem->unk10);
            reinterpret_cast<Scaleform::MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Free(elem);
        }
    }
    void** vtbl = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(Scaleform_Memory_pGlobalHeap, self->Info_Data_Data);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MethodTable_dtor

// @f4 0x14206c890
namespace ns_Scaleform_GFx_AS3_MovieRoot_MouseState_dtor {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* ptr);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct MouseState {
    void** RolloverStack_Data_Data;
    uint64_t RolloverStack_Data_Size;
    uint64_t RolloverStack_Data_Policy;
    void* LastMouseOverObj;
};

extern "C" void Scaleform_GFx_AS3_MovieRoot_MouseState_dtor(MouseState* self)
{
    if (self->LastMouseOverObj != nullptr) {
        Scaleform_RefCountNTSImpl_Release(self->LastMouseOverObj);
    }
    uint64_t count = self->RolloverStack_Data_Size;
    void** ptr = self->RolloverStack_Data_Data + (count - 1);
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
    reinterpret_cast<Scaleform::MemoryHeap*>(mgr)->Free(reinterpret_cast<void*>(self->RolloverStack_Data_Data));
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_MouseState_dtor

// @f4 0x14206c900  Scaleform/gfx/as3/as3_movieroot.cpp:195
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

// @f4 0x14206ca20  Scaleform/gfx/as3/as3_movieroot.cpp:237
namespace ns_Scaleform_GFx_AS3_MovieRoot_dtor {
struct MovieRoot;
struct RefObj;
struct Scaleform_GFx_AS3_WeakProxy;
struct ASVM;
struct Scaleform_GFx_AS3_MemoryContextImpl;

struct RefObj
{
    void* m0;
};

struct MovieRoot
{
    void* m0;
    bool pad8[0x10];
    void* pASSupport;
    int8_t pad20[0x8];
    void* __restrict m28;
    int8_t pad30[0x8];
    void* m38;
    Scaleform_GFx_AS3_MemoryContextImpl* __restrict MemContext;
    ASVM* __restrict pAVM_pObject;
    unsigned char pAVM_Owner;
    uint8_t pad51[0x7];
    int ExternalIntfRetVal_Flags;
    uint8_t pad5c[0x4];
    Scaleform_GFx_AS3_WeakProxy* ExternalIntfRetVal_Bonus;
    void* m68;
    void* __restrict m70;
    uint8_t pad78[0x10];
    unsigned char m88;
    bool pad89[0xaf];
    RefObj* __restrict ActionQueue_pFreeEntry;
    uint8_t pad140[0x10];
    bool m150;
    uint8_t pad151[0x7];
    void* pStage;
    unsigned char m160;
    uint8_t pad161[0x207];
    void* BuiltinsMgr_pStringManager;
    uint8_t pad370[0x10];
    void* __restrict m380;
    unsigned __int64 mMouseState_0_RolloverStack_Data_Size;
    uint8_t pad390[0x8];
    void* mMouseState_0_LastMouseOverObj;
    uint8_t pad3a0[0xc8];
    uint8_t m468;
    uint8_t pad469[0xf];
    RefObj* AccelerometerArray_pObject;
    unsigned char AccelerometerArray_Owner;
    uint8_t pad481[0x7];
    RefObj* GeolocationArray_pObject;
    unsigned char GeolocationArray_Owner;
    uint8_t pad491[0x7];
    RefObj* ExtensionContextArray_pObject;
    unsigned char ExtensionContextArray_Owner;
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void* Free(void*) throw();
};

struct Scaleform_GFx_AS3_WeakProxy
{
    int RefCount;
};

struct ASVM
{
    virtual void* vf0(int);
};

struct Scaleform_GFx_AS3_MemoryContextImpl
{
    uint8_t pad0[0x20];
    void* ASGC;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_GFx_KeyboardState_IListener_vftable[];
extern unsigned char Scaleform_GFx_AS3_FlashUI_vftable[];
extern unsigned char Scaleform_GFx_ASMovieRootBase_vftable[];
extern unsigned char Scaleform_GFx_AS3_MovieRoot_vftable_ASMovieRootBase[];
extern unsigned char Scaleform_GFx_AS3_MovieRoot_vftable_FlashUI[];
extern uint8_t Scaleform_GFx_AS3_MovieRoot_vftable_KeyboardState[];
void* Scaleform_HashSetBase_dtor_AutoPtr(void*);
void* Scaleform_HashSetBase_dtor_MovieDefImpl(void*);
void Scaleform_GFx_AS3_MovieRoot_ActionEntry_dtor(void*);
void* Scaleform_GFx_AS3_MovieRoot_ActionQueueType_Clear(void*);
void* Scaleform_GFx_AS3_ASRefCountCollector_ForceCollect(void*, int, int);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_RefCountNTSImpl_Release(void*);
void* Scaleform_GFx_ASStringManager_ReleaseBuiltinArray(void*, void*, int);

void Scaleform_GFx_AS3_MovieRoot_dtor(MovieRoot* apArg1)
{
    apArg1->m0 = Scaleform_GFx_AS3_MovieRoot_vftable_ASMovieRootBase;
    apArg1->m28 = Scaleform_GFx_AS3_MovieRoot_vftable_FlashUI;
    (&apArg1->m38)[0] = Scaleform_GFx_AS3_MovieRoot_vftable_KeyboardState;

    RefObj* obj498 = apArg1->ExtensionContextArray_pObject;
    if (obj498)
    {
        if (apArg1->ExtensionContextArray_Owner != 0)
        {
            apArg1->ExtensionContextArray_Owner = 0;
            Scaleform_Memory_pGlobalHeap->Free((obj498->m0));
            Scaleform_Memory_pGlobalHeap->Free(obj498);
        }
        apArg1->ExtensionContextArray_pObject = 0;
    }
    (&apArg1->ExtensionContextArray_Owner)[0] = 0;

    RefObj* obj488 = apArg1->GeolocationArray_pObject;
    if (obj488 != 0)
    {
        if (apArg1->GeolocationArray_Owner != 0)
        {
            apArg1->GeolocationArray_Owner = 0;
            Scaleform_Memory_pGlobalHeap->Free(obj488->m0);
            Scaleform_Memory_pGlobalHeap->Free(obj488);
        }
        apArg1->GeolocationArray_pObject = 0;
    }
    (&apArg1->GeolocationArray_Owner)[0] = 0;

    RefObj* obj478 = apArg1->AccelerometerArray_pObject;
    if (obj478 != 0)
    {
        if (apArg1->AccelerometerArray_Owner != 0)
        {
            apArg1->AccelerometerArray_Owner = 0;
            Scaleform_Memory_pGlobalHeap->Free(obj478->m0);
            Scaleform_Memory_pGlobalHeap->Free(obj478);
        }
        apArg1->AccelerometerArray_pObject = 0;
    }
    apArg1->AccelerometerArray_Owner = 0;

    Scaleform_HashSetBase_dtor_MovieDefImpl(&apArg1->m468);

    if (apArg1->mMouseState_0_LastMouseOverObj != 0)
    {
        auto t1 = apArg1->mMouseState_0_LastMouseOverObj;
        Scaleform_RefCountNTSImpl_Release(t1);
    }

    unsigned __int64 count = apArg1->mMouseState_0_RolloverStack_Data_Size;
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

    Scaleform_Memory_pGlobalHeap->Free(apArg1->m380);

    Scaleform_GFx_ASStringManager_ReleaseBuiltinArray(apArg1->BuiltinsMgr_pStringManager, &apArg1->m160, 0x41);

    if (apArg1->pStage != 0)
    {
        Scaleform_RefCountNTSImpl_Release((apArg1->pStage));
    }

    Scaleform_HashSetBase_dtor_AutoPtr(&apArg1->m150);

    Scaleform_GFx_AS3_MovieRoot_ActionQueueType_Clear(&apArg1->m88);

    RefObj* node = apArg1->ActionQueue_pFreeEntry;
    while (node != 0)
    {
        RefObj* next = (RefObj *)(node->m0);
        Scaleform_GFx_AS3_MovieRoot_ActionEntry_dtor(node);
        Scaleform_Memory_pGlobalHeap->Free(node);
        node = next;
    }

    unsigned int flags = apArg1->ExternalIntfRetVal_Flags;
    if ((int)(0x1f & flags) > 9)
    {
        if (((uint8_t)(flags >> 9) & 1) != 0)
        {
            Scaleform_GFx_AS3_WeakProxy* value38 = apArg1->ExternalIntfRetVal_Bonus;
            if (--value38->RefCount == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(value38);
            }
            apArg1->ExternalIntfRetVal_Flags &= -0x220;
            apArg1->ExternalIntfRetVal_Bonus = 0;
            apArg1->m68 = 0;
            apArg1->m70 = 0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&apArg1->ExternalIntfRetVal_Flags);
        }
    }

    if (apArg1->pAVM_pObject)
    {
        if (apArg1->pAVM_Owner)
        {
            apArg1->pAVM_Owner = 0;
            (apArg1->pAVM_pObject)->vf0(1);
        }
        apArg1->pAVM_pObject = 0;
    }
    (&apArg1->pAVM_Owner)[0] = 0;

    Scaleform_GFx_AS3_ASRefCountCollector_ForceCollect(apArg1->MemContext->ASGC, 0, 1);
    if (apArg1->MemContext != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->MemContext);
    }

    apArg1->m38 = Scaleform_GFx_KeyboardState_IListener_vftable;
    apArg1->m28 = Scaleform_GFx_AS3_FlashUI_vftable;
    (&apArg1->m0)[0] = Scaleform_GFx_ASMovieRootBase_vftable;

    if (apArg1->pASSupport != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pASSupport);
    }

    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_dtor

// @f4 0x14206cd90
namespace ns_Scaleform_GFx_AS3_NamespaceSet_dtor {
struct NamespaceSet {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void Scaleform_ArrayDataBase_dtor_Namespace(NamespaceSet* obj);
void Scaleform_GFx_AS3_GASRefCountBase_dtor(NamespaceSet* obj);

void Scaleform_GFx_AS3_NamespaceSet_dtor(NamespaceSet* obj)
{
    Scaleform_ArrayDataBase_dtor_Namespace(reinterpret_cast<NamespaceSet*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    Scaleform_GFx_AS3_GASRefCountBase_dtor(obj);
}
}   // namespace ns_Scaleform_GFx_AS3_NamespaceSet_dtor

// @f4 0x14206cdb0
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

// @f4 0x14206cde0  Scaleform/render/Render_TreeShape.h:52
namespace ns_Scaleform_Render_TreeShape_NodeData_dtor {
extern "C" void* Scaleform_Render_TreeShape_NodeData_vftable;
extern "C" void Scaleform_Render_StateData_destroyBag_NotEmpty(void* self);
extern "C" void Scaleform_Render_ContextImpl_EntryData_dtor(void* self);

struct NodeData {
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
    void* pMeshProvider;
};

extern "C" void Scaleform_Render_TreeShape_NodeData_dtor(NodeData* self)
{
    self->unk00 = &Scaleform_Render_TreeShape_NodeData_vftable;
    void* p = self->pMeshProvider;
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

// @f4 0x14206ce30  Scaleform/gfx/as3/as3_object.cpp:1365
namespace ns_Scaleform_GFx_AS3_Object_dtor {
struct Object;
struct DisplayContext;

struct Movie
{
    virtual void Release();
    virtual void OnDestroy(void* registration, Object* display);
};

struct UserDataHolder
{
    void* pMovieView;
    Movie* pUserData;
};

struct MovieAllocator
{
    typedef void (*ReleaseBinding)(MovieAllocator*, UserDataHolder*);
    ReleaseBinding* dispatch;

    void Free(UserDataHolder* binding)
    {
        dispatch[12](this, binding);
    }
};

struct Scaleform_GFx_AS3_RefCountBaseGC_328
{
    const void* dispatch;
    void* collector;
    Scaleform_GFx_AS3_RefCountBaseGC_328* previous;
    Scaleform_GFx_AS3_RefCountBaseGC_328* next;
    uint32_t RefCount;
};

struct Object
{
    const void* dispatch;
    void* context;
    void* parent;
    void* displayList;
    uint32_t RefCount;
    uintptr_t pTraits;
    void* name;
    UserDataHolder* pUserDataHolder;
};

extern const void* Scaleform_GFx_AS3_Object_vftable[];
extern MovieAllocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_ASUserData_SetLastObjectValue(Movie* movie, void* context, void* owner, bool enabled);
void Scaleform_HashSetBase_dtor_DynAttrsKey(void** name);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Scaleform_GFx_AS3_RefCountBaseGC_328* resource);
void Scaleform_GFx_AS3_GASRefCountBase_dtor(Object* display);

void Scaleform_GFx_AS3_Object_dtor(Object* display)
{
    UserDataHolder* binding = display->pUserDataHolder;
    display->dispatch = Scaleform_GFx_AS3_Object_vftable;
    if (binding)
    {
        if (binding->pUserData)
        {
            Scaleform_GFx_ASUserData_SetLastObjectValue(binding->pUserData, 0, 0, false);
            binding->pUserData->OnDestroy(binding->pMovieView, display);
            binding->pUserData = 0;
        }
        if (display->pUserDataHolder)
            Scaleform_Memory_pGlobalHeap->Free(display->pUserDataHolder);
    }
    Scaleform_HashSetBase_dtor_DynAttrsKey(&display->name);

    const uintptr_t resource = display->pTraits;
    if (resource)
    {
        if (resource & 1)
        {
            display->pTraits = resource - 1;
            return Scaleform_GFx_AS3_GASRefCountBase_dtor(display);
        }
        Scaleform_GFx_AS3_RefCountBaseGC_328* object = reinterpret_cast<Scaleform_GFx_AS3_RefCountBaseGC_328*>(resource);
        const uint32_t references = object->RefCount;
        if (references & 0x3fffff)
        {
            object->RefCount = references - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
    Scaleform_GFx_AS3_GASRefCountBase_dtor(display);
}
}   // namespace ns_Scaleform_GFx_AS3_Object_dtor

// @f4 0x14206cf00
namespace ns_Scaleform_GFx_AS3_SlotContainerType_Pair_dtor {
struct Scaleform_GFx_ASStringNode
{
    uint8_t unknown000[0x18];
    long RefCount;
};

struct Scaleform_GFx_AS3_SlotContainerType_Pair
{
    Scaleform_GFx_ASStringNode* Key;
    uint8_t unknown008[0x8];
    unsigned char Value[0x28];
};

void Scaleform_GFx_AS3_SlotInfo_dtor(void* object);
void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform_GFx_ASStringNode* object);

void Scaleform_GFx_AS3_SlotContainerType_Pair_dtor(Scaleform_GFx_AS3_SlotContainerType_Pair* object)
{
    Scaleform_GFx_AS3_SlotInfo_dtor(object->Value);
    Scaleform_GFx_ASStringNode* refCounted = object->Key;
    if (refCounted != NULL && --refCounted->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(refCounted);
}
}   // namespace ns_Scaleform_GFx_AS3_SlotContainerType_Pair_dtor

// @f4 0x14206cf30
namespace ns_Scaleform_GFx_AS3_Slots_Pair_dtor {
struct Scaleform_GFx_ASStringNode
{
    uint8_t unknown000[0x18];
    long RefCount;
};

struct Scaleform_GFx_AS3_Slots_Pair
{
    Scaleform_GFx_ASStringNode* Key;
    uint8_t unknown008[0x8];
    unsigned char Value[0x28];
};

void Scaleform_GFx_AS3_SlotInfo_dtor(void* object);
void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform_GFx_ASStringNode* object);

void Scaleform_GFx_AS3_Slots_Pair_dtor(Scaleform_GFx_AS3_Slots_Pair* object)
{
    Scaleform_GFx_AS3_SlotInfo_dtor(object->Value);
    Scaleform_GFx_ASStringNode* refCounted = object->Key;
    if (refCounted != NULL && --refCounted->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(refCounted);
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_Pair_dtor

// @f4 0x14206cf60
namespace ns_Scaleform_GFx_AS3_PropRef_dtor {
class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Value
{
    uint32_t Flags;         // 0x00
    uint32_t pad04;
    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
    int* Bonus;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18
};

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

struct PropRef
{
    char pad00[0x10];
    Value This;  // 0x10

    void Scaleform_GFx_AS3_PropRef_dtor();
};

void PropRef::Scaleform_GFx_AS3_PropRef_dtor()
{
    Value* v = &This;
    uint32_t f = v->Flags;
    if (Value::Kind(f) > 9)
    {
        if (Value::IsOwned(f))
        {
            int* shared = v->Bonus;
            if (--*shared == 0)
                Scaleform_Memory_pGlobalHeap->Free(shared);
            v->Bonus = 0;
            v->second = 0;
            v->third = 0;
            v->Flags &= 0xfffffde0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(v);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_PropRef_dtor

// @f4 0x14206cfd0  Scaleform/gfx/as3/as3_instance.cpp:289
namespace ns_Scaleform_GFx_AS3_InstanceTraits_RTraits_dtor {
struct Scaleform_GFx_ASStringNode {
    const void* const* pData;
    void* pManager;
    Scaleform_GFx_ASStringNode* owner;
    int32_t RefCount;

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

struct RTraits {
    const void* const* vtable;

    GCPointer& GetPrototype() { return *reinterpret_cast<GCPointer*>(reinterpret_cast<uint8_t*>(this) + 0xc8); }
    Scaleform_GFx_ASStringNode*& GetTraits() { return *reinterpret_cast<Scaleform_GFx_ASStringNode**>(reinterpret_cast<uint8_t*>(this) + 0xd0); }

    void Scaleform_GFx_AS3_Traits_dtor();
    void Scaleform_GFx_AS3_InstanceTraits_RTraits_dtor();
};

// Destructor body: drops the traits reference and the prototype, then runs the base part.
void RTraits::Scaleform_GFx_AS3_InstanceTraits_RTraits_dtor()
{
    vtable = Scaleform_GFx_AS3_InstanceTraits_RTraits_vftable;
    Scaleform_GFx_ASStringNode* traits = GetTraits();
    if (--traits->RefCount == 0) {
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

struct ReadArgsMn {
    uint64_t VMRef;  // 00
    uint64_t OpStack;  // 08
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
    uint64_t CallArgs_Data_Data;  // 118
    uint64_t CallArgs_Data_Size;  // 120
    uint64_t CallArgs_Data_Policy;  // 128
    uint64_t CallArgs_Data_pHeap;  // 130
    Inner part;  // 138

    void Scaleform_GFx_AS3_ReadArgs_dtor();
    void Scaleform_GFx_AS3_ReadArgsMn_dtor();
};

void ReadArgsMn::Scaleform_GFx_AS3_ReadArgsMn_dtor()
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

struct ReadArgsMn {
    uint64_t VMRef;  // 00
    uint64_t StateRef;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t CallArgs_Data_Data;  // 20
    uint64_t CallArgs_Data_Size;  // 28
    uint64_t CallArgs_Data_Policy;  // 30
    uint64_t CallArgs_Data_pHeap;  // 38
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
    uint64_t File;  // 140
    Inner part;  // 148

    void Scaleform_GFx_AS3_TR_ReadArgs_dtor();
    void Scaleform_GFx_AS3_TR_ReadArgsMn_dtor();
};

void ReadArgsMn::Scaleform_GFx_AS3_TR_ReadArgsMn_dtor()
{
    part.Scaleform_GFx_AS3_Multiname_dtor();
    Scaleform_GFx_AS3_TR_ReadArgs_dtor();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadArgsMn_dtor

// @f4 0x14206d210
namespace ns_Scaleform_GFx_AS3_ReadArgsMnObject_dtor {
struct ReadArgsMnObject;
struct Object2;
struct Object3;
struct MemoryHeap;

struct ReadArgsMnObject
{
    uint8_t pad0[0x138];
    unsigned char m148;
    uint8_t pad149[0x2f];
    unsigned char ArgObject[0x20];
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

struct MemoryHeap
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
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_Multiname_dtor(void*);
extern "C" void Scaleform_GFx_AS3_ReadArgs_dtor(ReadArgsMnObject*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Object2*, unsigned int);

void Scaleform_GFx_AS3_ReadArgsMnObject_dtor(ReadArgsMnObject* apArg1)
{
    Object2* sub = (Object2*)apArg1->ArgObject;
    int flags = sub->m0;
    if ((flags & 0x1f) > 9)
    {
        unsigned int shifted = (unsigned int)flags >> 9;
        if ((shifted & 1) != 0)
        {
            Object3* ref = sub->m8;
            if (--ref->m0 == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(ref);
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
struct ReadArgsMnObject;
struct Object2;
struct Object3;
struct MemoryHeap;

struct ReadArgsMnObject
{
    uint8_t pad0[0x148];
    unsigned char m148;
    uint8_t pad149[0x2f];
    unsigned char ArgObject[0x20];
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

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_Multiname_dtor(void*);
extern "C" void Scaleform_GFx_AS3_TR_ReadArgs_dtor(ReadArgsMnObject*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Object2*, unsigned int);

void Scaleform_GFx_AS3_TR_ReadArgsMnObject_dtor(ReadArgsMnObject* apArg1)
{
    Object2* sub = (Object2*)apArg1->ArgObject;
    int flags = sub->m0;
    if ((flags & 0x1f) > 9)
    {
        unsigned int shifted = (unsigned int)flags >> 9;
        if ((shifted & 1) != 0)
        {
            Object3* ref = sub->m8;
            if (--ref->m0 == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(ref);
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
struct Multiname {
    uint64_t unk00;  // 00

    void Scaleform_GFx_AS3_Multiname_dtor();
};

struct ReadArgsMnObjectRef {
    uint64_t VMRef;  // 00
    uint64_t OpStack;  // 08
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
    uint64_t CallArgs_Data_Data;  // 118
    uint64_t CallArgs_Data_Size;  // 120
    uint64_t CallArgs_Data_Policy;  // 128
    uint64_t CallArgs_Data_pHeap;  // 130
    Multiname part;  // 138

    void Scaleform_GFx_AS3_ReadArgs_dtor();
    void Scaleform_GFx_AS3_ReadArgsMnObjectRef_dtor();
};

void ReadArgsMnObjectRef::Scaleform_GFx_AS3_ReadArgsMnObjectRef_dtor()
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
        WeakProxy* p = Bonus;
        if (--p->RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(p);
        kind = 0;
        weakRef = 0;
        Bonus = 0;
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

    WeakProxy* Bonus;   // 08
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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap

struct WeakProxy
{
	void Release()
	{
		if (--RefCount == 0)
			Scaleform_Memory_pGlobalHeap->Free(this);
	}

	int32_t RefCount;  // 00
};

class Value
{
public:
	void Scaleform_GFx_AS3_Value_ReleaseInternal();  // release a strong reference

	int8_t GetKind() const { return static_cast<int8_t>(Flags & 0x1F); }
	bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

	void ReleaseWeak()
	{
		Bonus->Release();
		Flags &= 0xFFFFFDE0;
		Bonus = 0;
		object = 0;
		unk18 = 0;
	}

	static bool IsWeakFlag(uint32_t a_flags) { return ((a_flags >> 9) & 1) != 0; }

	void Release()
	{
		uint32_t f = Flags;
		if (static_cast<int32_t>(f & 0x1F) > 9) {
			if (IsWeakFlag(f))
				ReleaseWeak();
			else
				Scaleform_GFx_AS3_Value_ReleaseInternal();
		}
	}

	uint32_t   Flags;   // 00
	uint32_t   pad04;   // 04
	WeakProxy* Bonus;   // 08
	void*      object;  // 10
	uint64_t   unk18;   // 18
};

class ReadArgsObjectValue
{
public:
	void Scaleform_GFx_AS3_ReadArgsObject_dtor();
	void Scaleform_GFx_AS3_ReadArgsObjectValue_dtor();

	uint8_t unk000[0x158];
	Value   value;  // 158
};

void ReadArgsObjectValue::Scaleform_GFx_AS3_ReadArgsObjectValue_dtor()
{
	value.Release();
	Scaleform_GFx_AS3_ReadArgsObject_dtor();
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgsObjectValue_dtor

// @f4 0x14206d4d0
namespace ns_Scaleform_GFx_AS3_TR_ReadArgsObjectValue_dtor {
struct ReadArgsObjectValue;
struct Value;
struct WeakProxy;
struct MemoryHeap;

struct Value
{
    int32_t flags;
    uint8_t pad4[0x4];
    WeakProxy* ref;
    void* field10;
    void* value_value_VS__2;
};

struct ReadArgsObjectValue
{
    uint8_t pad0[0x160];
    Value value;
};

struct WeakProxy
{
    int32_t RefCount;
};

struct MemoryHeap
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
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_TR_ReadArgsObject_dtor(ReadArgsObjectValue*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value*, uint32_t);

void Scaleform_GFx_AS3_TR_ReadArgsObjectValue_dtor(ReadArgsObjectValue* apArg1)
{
    Value* value = (Value*)((uint8_t*)apArg1 + 0x160);
    int32_t flags = value->flags;
    if ((flags & 0x1f) > 9)
    {
        uint32_t shifted = (uint32_t)flags >> 9;
        if ((shifted & 1) != 0)
        {
            WeakProxy* ref = value->ref;
            if (--ref->RefCount == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(ref);
            }
            value->flags &= 0xfffffde0;
            value->ref = 0;
            value->field10 = 0;
            value->value_value_VS__2 = 0;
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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// A script value: the low five bits of flags give its kind, bit 9 marks a weak reference.
struct Value {
    uint32_t Flags;
    WeakProxy* Bonus;
    void* object;
    uint64_t extra;
};

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

inline int32_t GetKind(const Value& value) {
    return value.Flags & 0x1F;
}

inline bool IsWeakRef(const Value& value) {
    return (value.Flags >> 9) & 1;
}

struct ReadMnCtValue {
    uint64_t VMRef;
    uint64_t StateRef;
    uint64_t unk10;
    uint64_t File;
    uint64_t ArgMN;
    Value value;
};

// Releases the held value; a weak reference is dropped here and the value reset to undefined.
void Scaleform_GFx_AS3_TR_ReadMnCtValue_dtor(ReadMnCtValue* holder) {
    Value& value = holder->value;
    if (GetKind(value) > 9) {
        if (IsWeakRef(value)) {
            WeakProxy* proxy = value.Bonus;
            if (--proxy->refCount == 0) {
                Scaleform_Memory_pGlobalHeap->Free(proxy);
            }
            value.Bonus = 0;
            value.object = 0;
            value.extra = 0;
            value.Flags &= 0xFFFFFDE0;
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadMnCtValue_dtor

// @f4 0x14206d650
namespace ns_Scaleform_GFx_AS3_TR_ReadObject_dtor {

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// A script value: kind in the low five bits, weak flag at bit 9.  src: modding community (Scaleform AS3 Value)
struct Value;

// Releases a counted value's object.  src: reasoned name
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value) throw();

// src: modding community (Scaleform AS3 Value)
struct Value {
    uint32_t Flags;
    char unknown004[4];
    WeakProxy* Bonus;
    void* first;
    void* second;

    int32_t Kind() const { return Flags & 0x1f; }
    bool IsRefCounted() const { return Kind() > 9; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    void ReleaseWeakRef()
    {
        WeakProxy* proxy = Bonus;
        if (--proxy->refCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(proxy);
        Bonus = 0;
        Flags &= 0xfffffde0;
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
struct ReadObject {
    char unknown000[0x18];
    Value value;

    void Scaleform_GFx_AS3_TR_ReadObject_dtor();
};

// Releases the held value.
void ReadObject::Scaleform_GFx_AS3_TR_ReadObject_dtor()
{
    value.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadObject_dtor

// @f4 0x14206d6b0
namespace ns_Scaleform_GFx_AS3_ReadValue_dtor {

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// A script value: kind in the low five bits, weak flag at bit 9.  src: modding community (Scaleform AS3 Value)
struct Value;

// Releases a counted value's object.  src: reasoned name
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value) throw();

// src: modding community (Scaleform AS3 Value)
struct Value {
    uint32_t Flags;
    char unknown004[4];
    WeakProxy* Bonus;
    void* first;
    void* value_VNumber;

    int32_t Kind() const { return Flags & 0x1f; }
    bool IsRefCounted() const { return Kind() > 9; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    void ReleaseWeakRef()
    {
        WeakProxy* proxy = Bonus;
        if (--proxy->refCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(proxy);
        Bonus = 0;
        Flags &= 0xfffffde0;
        first = 0;
        value_VNumber = 0;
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
struct ReadValue {
    char unknown000[0x10];
    Value value;

    void Scaleform_GFx_AS3_ReadValue_dtor();
};

// Releases the held value.
void ReadValue::Scaleform_GFx_AS3_ReadValue_dtor()
{
    value.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ReadValue_dtor

// @f4 0x14206d710
namespace ns_Scaleform_GFx_AS3_TR_ReadValue_dtor {

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// A script value: kind in the low five bits, weak flag at bit 9.  src: modding community (Scaleform AS3 Value)
struct Value;

// Releases a counted value's object.  src: reasoned name
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value) throw();

// src: modding community (Scaleform AS3 Value)
struct Value {
    uint32_t Flags;
    char unknown004[4];
    WeakProxy* Bonus;
    void* first;
    void* value_VNumber;

    int32_t Kind() const { return Flags & 0x1f; }
    bool IsRefCounted() const { return Kind() > 9; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    void ReleaseWeakRef()
    {
        WeakProxy* proxy = Bonus;
        if (--proxy->refCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(proxy);
        Bonus = 0;
        Flags &= 0xfffffde0;
        first = 0;
        value_VNumber = 0;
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
struct ReadValue {
    char unknown000[0x18];
    Value value;

    void Scaleform_GFx_AS3_TR_ReadValue_dtor();
};

// Releases the held value.
void ReadValue::Scaleform_GFx_AS3_TR_ReadValue_dtor()
{
    value.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadValue_dtor

// @f4 0x14206d770
namespace ns_Scaleform_GFx_AS3_ReadValueMn_dtor {
class MemoryHeap
{
public:
    virtual void v00(); virtual void CreateArena(); virtual void DestroyArena(); virtual void ArenaIsEmpty();
    virtual void CreateHeap(); virtual void SetLimitHandler(); virtual void SetLimit(); virtual void AddRef();
    virtual void Release(); virtual void v09(); virtual void v0a(); virtual void Realloc();
    virtual void Free(void* block);     // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value
{
    uint32_t Flags;         // 0x00
    uint32_t pad04;
    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
    int* Bonus;            // 0x08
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
        uint32_t f = v->Flags;
        if (Value::Kind(f) > 9)
        {
            if (Value::IsOwned(f))
            {
                int* shared = v->Bonus;
                if (--*shared == 0)
                    Scaleform_Memory_pGlobalHeap->Free(shared);
                v->Bonus = 0;
                v->second = 0;
                v->third = 0;
                v->Flags &= 0xfffffde0;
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

struct Value
{
    int32_t Flags;
    int32_t* Bonus;
    void* payload;
    void* auxiliary;

    void ReleaseReference()
    {
        int32_t* count = Bonus;
        if (--*count == 0)
        {
            ValueAllocator* allocator = Scaleform_Memory_pGlobalHeap;
            allocator->dispatch->freeValue(allocator, count);
        }
        Bonus = 0;
        Flags &= ~0x21f;
        payload = 0;
        auxiliary = 0;
    }
};

struct DisplayState;
void Scaleform_GFx_AS3_Multiname_dtor(DisplayState* display);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

struct ReadValueMn
{
    std::aligned_storage<0x18, 8>::type objectState;
    Value value;
    void* owner;

    void Scaleform_GFx_AS3_TR_ReadValueMn_dtor();
};

void ReadValueMn::Scaleform_GFx_AS3_TR_ReadValueMn_dtor()
{
    Scaleform_GFx_AS3_Multiname_dtor(reinterpret_cast<DisplayState*>(this + 1));
    const int32_t flags = value.Flags;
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
class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

struct Value
{
    uint32_t Flags;         // 0x00
    uint32_t pad04;
    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
    int* Bonus;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18

    ~Value() throw()
    {
        uint32_t f = Flags;
        if (Kind(f) > 9)
        {
            if (IsOwned(f))
            {
                int* block = Bonus;
                if (--*block == 0)
                    Scaleform_Memory_pGlobalHeap->Free(block);
                Bonus = 0;
                second = 0;
                third = 0;
                Flags &= 0xfffffde0;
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
struct MemoryHeap {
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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Value {
    int32_t Flags;
    uint32_t pad1;
    int32_t* Bonus;
    void* second;
    void* third;

    void Scaleform_GFx_AS3_Value_ReleaseInternal();
};

struct ReadValueMnObject {
    uint8_t pad0[0x70];
    Value ArgObject;

    void Scaleform_GFx_AS3_TR_ReadValueMn_dtor();
    void Scaleform_GFx_AS3_TR_ReadValueMnObject_dtor();
};

void ReadValueMnObject::Scaleform_GFx_AS3_TR_ReadValueMnObject_dtor()
{
    Value* s = &ArgObject;
    if ((s->Flags & 0x1f) > 9) {
        bool owned = (bool)(((uint32_t)s->Flags >> 9) & 1);
        if (owned) {
            int32_t* p = s->Bonus;
            if (--*p == 0)
                Scaleform_Memory_pGlobalHeap->Free(p);
            s->Flags &= 0xfffffde0;
            s->Bonus = 0;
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
    virtual void Free(void* block);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {
namespace AS3 {

void Scaleform_GFx_AS3_Value_ReleaseInternal(void* value);

struct Value {
    int Flags;
    int* Bonus;
    void* extra0;
    void* extra1;

    bool IsRefCounted() const { return (((unsigned)Flags >> 9) & 1) != 0; }

    ~Value() throw()
    {
        if ((Flags & 0x1f) > 9) {
            if (IsRefCounted()) {
                int* count = Bonus;
                if (--*count == 0)
                    Scaleform_Memory_pGlobalHeap->Free(count);
                Flags &= ~0x21f;
                Bonus = 0;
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

// @f4 0x14206dc90  Scaleform/gfx/as3/abc/AS3_Abc.h:1123
namespace ns_Scaleform_GFx_AS3_Abc_ScriptTable_dtor {
namespace Scaleform { class MemoryHeap; }
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct ScriptTable {
    void** Info_Data_Data;
    uint64_t Info_Data_Size;
};

extern "C" void Scaleform_GFx_AS3_Abc_ScriptTable_dtor(ScriptTable* self)
{
    for (uint64_t i = 0; i < self->Info_Data_Size; ++i) {
        void* item = self->Info_Data_Data[i];
        if (item != nullptr) {
            void* mgr = Scaleform_Memory_pGlobalHeap;
            void* vtbl = *reinterpret_cast<void**>(mgr);
            reinterpret_cast<void(*)(void*, void*)>(reinterpret_cast<void**>(vtbl)[0xc])(mgr, *reinterpret_cast<void**>(item));
            mgr = Scaleform_Memory_pGlobalHeap;
            vtbl = *reinterpret_cast<void**>(mgr);
            reinterpret_cast<void(*)(void*, void*)>(reinterpret_cast<void**>(vtbl)[0xc])(mgr, item);
        }
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* vtbl = *reinterpret_cast<void**>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(reinterpret_cast<void**>(vtbl)[0xc])(mgr, self->Info_Data_Data);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_ScriptTable_dtor

// @f4 0x14206dd10
namespace ns_Scaleform_Render_ShapeDataFloat_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(void* self);
extern "C" void Scaleform_ArrayDataBase_dtor_Render_FillStyleType(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);

struct ShapeDataFloat {
    uint8_t unk00[0x18];
    uint64_t Fills_Data_Data;
    uint8_t unk20[0x48];
    void* Container_Data_Data;
};

extern "C" void Scaleform_Render_ShapeDataFloat_dtor(ShapeDataFloat* self)
{
    void* p = self->Container_Data_Data;
    if (p != nullptr) {
        void* obj = Scaleform_Memory_pGlobalHeap;
        reinterpret_cast<Scaleform::MemoryHeap*>(obj)->Free(p);
    }
    Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(reinterpret_cast<uint8_t*>(self) + 0x30);
    Scaleform_ArrayDataBase_dtor_Render_FillStyleType(reinterpret_cast<uint8_t*>(self) + 0x18);
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_Render_ShapeDataFloat_dtor

// @f4 0x14206dd60  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:797
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ShapeObject
{
    char pad0[0x6D];
    unsigned char AvmObjOffset; // +0x6D
    char pad6E[0x5A];
    uint64_t pDef; // +0xC8
    uint64_t pDrawing; // +0xD0
};
}
}
}

uint64_t Scaleform_GFx_AS3_AvmDisplayObj_dtor(uint64_t);
uint64_t Scaleform_GFx_DisplayObject_dtor(uint64_t);
uint64_t Scaleform_GFx_Resource_Release(uint64_t);
uint64_t Scaleform_RefCountNTSImpl_Release(uint64_t);

extern unsigned char Scaleform_GFx_AS3_ShapeObject_vftable_RefCountBaseWeakSupport[];
extern unsigned char Scaleform_GFx_AS3_ShapeObject_vftable_LogBase[];
extern unsigned char Scaleform_GFx_AS3_ShapeObject_vftable[];

uint64_t Scaleform_GFx_AS3_ShapeObject_dtor(uint64_t self)
{
    Scaleform::GFx::AS3::ShapeObject* pThis = reinterpret_cast<Scaleform::GFx::AS3::ShapeObject*>(self);
    pThis->AvmObjOffset = 0;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_ShapeObject_vftable_RefCountBaseWeakSupport);
    *reinterpret_cast<uint64_t*>(self + 0x18) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_ShapeObject_vftable_LogBase);
    *reinterpret_cast<uint64_t*>(self + 0x90) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_ShapeObject_vftable);
    const uint64_t value5 = pThis->pDrawing;
    if (value5 == 0) {
        const uint64_t value6 = pThis->pDef;
        if (value6 == 0) {
            const uint64_t callResult1 = Scaleform_GFx_AS3_AvmDisplayObj_dtor(self + 0x90);
            return Scaleform_GFx_DisplayObject_dtor(self);
        }
        const uint64_t callResult1 = Scaleform_GFx_Resource_Release(value6);
        const uint64_t callResult2 = Scaleform_GFx_AS3_AvmDisplayObj_dtor(self + 0x90);
        return Scaleform_GFx_DisplayObject_dtor(self);
    }
    const uint64_t callResult1 = Scaleform_RefCountNTSImpl_Release(value5);
    const uint64_t value7 = pThis->pDef;
    if (value7 == 0) {
        const uint64_t callResult2 = Scaleform_GFx_AS3_AvmDisplayObj_dtor(self + 0x90);
        return Scaleform_GFx_DisplayObject_dtor(self);
    }
    const uint64_t callResult2 = Scaleform_GFx_Resource_Release(value7);
    Scaleform_GFx_AS3_AvmDisplayObj_dtor(self + 0x90);
    return Scaleform_GFx_DisplayObject_dtor(self);
}

// @f4 0x14206dde0  Scaleform/gfx/as3/as3_slot.cpp:124
namespace ns_Scaleform_GFx_AS3_SlotInfo_dtor {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);

struct SlotInfo {
    uint8_t unk00[8];
    void* pNs;
    void* CTraits;
    void* File;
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

extern "C" void Scaleform_GFx_AS3_SlotInfo_dtor(SlotInfo* self)
{
    void* p18 = self->File;
    if (p18 != nullptr) {
        if (reinterpret_cast<uintptr_t>(p18) & 1) {
            self->File = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p18) - 1);
        } else {
            DecRef(p18);
        }
    }
    void* p10 = self->CTraits;
    if (p10 != nullptr) {
        if (reinterpret_cast<uintptr_t>(p10) & 1) {
            self->CTraits = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p10) - 1);
        } else {
            DecRef(p10);
        }
    }
    void* p08 = self->pNs;
    if (p08 != nullptr) {
        if (reinterpret_cast<uintptr_t>(p08) & 1) {
            self->pNs = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p08) - 1);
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
struct Slots {
    char unknown000[0x10];
    First VArray;
    char unknown011[0x17];
    Second Set;

    void Scaleform_GFx_AS3_Slots_dtor();
};

void Scaleform_HashSetBase_dtor_ulong_ASStringNodePtrHashFunc(Second* second);
void Scaleform_ArrayDataBase_dtor_Slots(First* first);

// Tears the members down, last first.
void Slots::Scaleform_GFx_AS3_Slots_dtor()
{
    Scaleform_HashSetBase_dtor_ulong_ASStringNodePtrHashFunc(&Set);
    Scaleform_ArrayDataBase_dtor_Slots(&VArray);
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_dtor

// @f4 0x14206dea0  Scaleform/gfx/as3/as3_avmstage.cpp:160
namespace ns_Scaleform_GFx_AS3_Stage_dtor {
extern const void* const Scaleform_GFx_AS3_Stage_vftable_RefCountBaseWeakSupport[];   // primary vtable
extern const void* const Scaleform_GFx_AS3_Stage_vftable_LogBase[];   // vtable of the second base



void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* state);
void Scaleform_RefCountNTSImpl_Release(Resource* resource);

struct Stage;
void Scaleform_GFx_DisplayObjContainer_dtor(Stage* object);

struct Stage
{
    const void* const* vtable;          // 000
    uint64_t           unk008;          // 008
    uint64_t           pWeakProxy;          // 010
    const void* const* secondVtable;    // 018
    char               pad020[0x110 - 0x20];
    Resource*          pRoot;           // 110
    Resource*          FrameCounterObj;          // 118
    ASStringNode*       CurrentStageOrientation;           // 120

    void Scaleform_GFx_AS3_Stage_dtor();
};

// Destructor body: releases the shared state and both resources, then runs the base destructor.
void Stage::Scaleform_GFx_AS3_Stage_dtor()
{
    vtable = Scaleform_GFx_AS3_Stage_vftable_RefCountBaseWeakSupport;
    secondVtable = Scaleform_GFx_AS3_Stage_vftable_LogBase;
    ASStringNode* shared = CurrentStageOrientation;
    if (--shared->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(shared);
    if (FrameCounterObj)
        Scaleform_RefCountNTSImpl_Release(FrameCounterObj);
    if (pRoot)
        Scaleform_RefCountNTSImpl_Release(pRoot);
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

struct Scaleform_GFx_AS3_TR_State {
    char header[0x18];
    HeapRange ranges[3];
    void* RegistersAlive_pData;
};

// src: reasoned name (frees the owned block, then destroys and frees each of the three ranges in reverse order)
void HeapRangeOwner_Destroy(Scaleform_GFx_AS3_TR_State* owner)
{
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, owner->RegistersAlive_pData);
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
struct StickyVarNode;
struct Scaleform_GFx_AS3_WeakProxy;
struct MemoryHeap;
struct ASStringNode;
struct Value;

struct Value
{
    int32_t Flags; // +0x0
    uint8_t pad4[0x4];
    Scaleform_GFx_AS3_WeakProxy* Bonus; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct StickyVarNode
{
    void* m0; // +0x0
    ASStringNode* Name; // +0x8
    uint8_t pad10[0x10];
    Value mValue; // +0x20
};

struct Scaleform_GFx_AS3_WeakProxy
{
    unsigned int RefCount; // +0x0
};

struct MemoryHeap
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
    virtual void Free(void*);
};

struct ASStringNode
{
    uint8_t pad0[0x18];
    unsigned int RefCount; // +0x18
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_MovieImpl_StickyVarNode_vftable[];
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value*, uint32_t);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_GFx_AS3_MovieRoot_StickyVarNode_dtor(StickyVarNode* apArg1)
{
    Value* sub = &apArg1->mValue;
    int flags = sub->Flags;
    if ((0x1f & flags) > 9)
    {
        if ((1 & ((uint32_t)flags >> 9)) != 0)
        {
            void* __restrict value = sub->Bonus;
            if (--sub->Bonus->RefCount == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(value);
            }
            sub->Bonus = 0;
            sub->Flags &= -0x220;
            sub->m10 = 0;
            sub->m18 = 0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(sub, (uint32_t)flags >> 9);
        }
    }
    ASStringNode* value6 = apArg1->Name;
    apArg1->m0 = Scaleform_GFx_MovieImpl_StickyVarNode_vftable;
    if (--value6->RefCount == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value6);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_StickyVarNode_dtor

// @f4 0x14206e0b0
namespace Scaleform
{
    namespace Render
    {
        struct StrokeStyleType
        {
            char pad0[0x18];
            void* pFill; // +0x18
            void* pDashes; // +0x20
        };
    }
}

extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
}

void Scaleform_Render_StrokeStyleType_dtor(void* self) {
    void* ptr1 = ((Scaleform::Render::StrokeStyleType*)self)->pDashes;
    if (ptr1 != nullptr) {
        Scaleform_RefCountImpl_Release(ptr1);
    }
    void* ptr2 = ((Scaleform::Render::StrokeStyleType*)self)->pFill;
    if (ptr2 != nullptr) {
        Scaleform_RefCountImpl_Release(ptr2);
    }
}

// @f4 0x14206e100  Scaleform/gfx/as3/as3_tracer.cpp:4354
namespace ns_Scaleform_GFx_AS3_Tracer_dtor {
typedef uint64_t vfunc_t(...);

extern uint8_t Scaleform_GFx_AS3_FlashUI_vftable;
extern uint8_t Scaleform_GFx_AS3_Tracer_vftable;
extern int64_t * Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(uint8_t *, uint64_t);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint8_t *);

void Scaleform_GFx_AS3_Tracer_dtor(layout::AS3_Tracer* self)
{
    uint8_t *v2;
    uint8_t *this_00;
    int64_t v7;

    uint8_t *v1 = reinterpret_cast<uint8_t*>(&self->Blocks);
    *(uint8_t ***)self = (uint8_t **)(&Scaleform_GFx_AS3_Tracer_vftable);
    uint8_t *v4 = *(uint8_t **)(reinterpret_cast<uint8_t*>(self) + 0x110);
    while (v4 != v1) {
        v2 = *(uint8_t **)(v4 + 8);
        *(uint8_t **)(*(int64_t *)v4 + 8) = v2;
        **(int64_t **)(v4 + 8) = *(int64_t *)v4;
        *(int64_t *)v4 = -1;
        *(int64_t *)(v4 + 8) = -1;
        // The original loop keeps the unlinked node in RDX for MemoryHeap::Free.
        (**(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap, v4);
        v4 = v2;
    }
    *(uint8_t **)v1 = v1;
    *(uint8_t **)(v1 + 8) = v1;
    uint64_t v3 = self->States.Data.Size;
    uint64_t index = 0;
    if (v3 != 0) {
        do {
            v7 = *(int64_t *)(reinterpret_cast<int64_t>(self->States.Data.Data) + index * 8);
            if (v7 != 0) {
                (**(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,*(uint64_t *)(v7 + 0x78));
                Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(*(uint8_t **)(v7 + 0x58),*(uint64_t *)(v7 + 0x60));
                (**(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,*(uint64_t *)(v7 + 0x58));
                Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(*(uint8_t **)(v7 + 0x38),*(uint64_t *)(v7 + 0x40));
                (**(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,*(uint64_t *)(v7 + 0x38));
                Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(*(uint8_t **)(v7 + 0x18),*(uint64_t *)(v7 + 0x20));
                (**(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,*(uint64_t *)(v7 + 0x18));
                (**(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,v7);
            }
            ++index;
        } while (index < v3);
    }
    v7 = self->CatchTraits.Data.Size;
    uint64_t *v6 = (uint64_t *)(reinterpret_cast<int64_t>(self->CatchTraits.Data.Data) + (v7 - 1) * 8);
    for (; v7 != 0; --v7) {
        this_00 = (uint8_t *)*v6;
        if (this_00 != nullptr) {
            if (((uint64_t)this_00 & 1) != 0) {
                *v6 = (uint64_t)(this_00 - 1);
            }
            else {
                if ((*(uint32_t *)(this_00 + 0x20) & 0x3fffff) != 0) {
                    --*(uint32_t *)(this_00 + 0x20);
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this_00);
                }
            }
        }
        --v6;
    }
    (**(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,reinterpret_cast<uint64_t>(self->CatchTraits.Data.Data));
    (**(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,reinterpret_cast<uint64_t>(self->States.Data.Data));
    (**(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,reinterpret_cast<uint64_t>(self->Orig2newPosMap.Data.Data));
    (**(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,reinterpret_cast<uint64_t>(self->PosToRecalculate.Data.Data));
    (**(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,reinterpret_cast<uint64_t>(self->NewOpcodePos.Data.Data));
    (**(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,reinterpret_cast<uint64_t>(self->OrigOpcodePos.Data.Data));
    *(uint8_t ***)self = (uint8_t **)(&Scaleform_GFx_AS3_FlashUI_vftable);
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_dtor

// @f4 0x14206e340  Scaleform/gfx/as3/abc/AS3_Abc.h:803
namespace ns_Scaleform_GFx_AS3_Abc_TraitTable_dtor {
namespace Scaleform { class MemoryHeap; }
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct TraitTable {
    void** TraitInfos_Data_Data;
    uint64_t TraitInfos_Data_Size;
};

struct Vtbl {
    uint8_t unk00[0x60];
    void (*Free)(void* self, void* arg);
};

extern "C" void Scaleform_GFx_AS3_Abc_TraitTable_dtor(TraitTable* self)
{
    for (uint64_t i = 0; i < self->TraitInfos_Data_Size; ++i) {
        void* rsi = self->TraitInfos_Data_Data[i];
        if (rsi != nullptr) {
            void* mgr = Scaleform_Memory_pGlobalHeap;
            void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rsi) + 0x18);
            Vtbl* vtbl = *reinterpret_cast<Vtbl**>(mgr);
            vtbl->Free(mgr, arg);
            mgr = Scaleform_Memory_pGlobalHeap;
            vtbl = *reinterpret_cast<Vtbl**>(mgr);
            vtbl->Free(mgr, rsi);
        }
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* arg = self->TraitInfos_Data_Data;
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(mgr);
    vtbl->Free(mgr, arg);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_TraitTable_dtor

// @f4 0x14206e3c0  Scaleform/gfx/as3/as3_traits.cpp:228
namespace ns_Scaleform_GFx_AS3_Traits_dtor {
struct Scaleform_GFx_AS3_RefCountBaseGC_328 {
    void* dispatch;
    uintptr_t collectorAndFlags;
    Scaleform_GFx_AS3_RefCountBaseGC_328* next;
    Scaleform_GFx_AS3_RefCountBaseGC_328* previous;
    uint32_t RefCount;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Scaleform_GFx_AS3_RefCountBaseGC_328* object);

struct GcPointer {
    uintptr_t taggedObject;

    void Release()
    {
        const uintptr_t value = taggedObject;
        if (value) {
            if (value & 1) {
                taggedObject = value - 1;
            } else {
                Scaleform_GFx_AS3_RefCountBaseGC_328* object = reinterpret_cast<Scaleform_GFx_AS3_RefCountBaseGC_328*>(value);
                const uint32_t state = object->RefCount;
                if (state & 0x3fffff) {
                    object->RefCount = state - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
                }
            }
        }
    }
};


struct PropertyRecord;
struct PropertyArray {
    PropertyRecord* Data_Data;
    size_t Data_Size;
    size_t Data_Policy;
};
struct PropertyTable {
    void* mHash;
};
struct MemberOwner {
    void* pObject;
    bool Owner;
};

void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(MemberValue* values, size_t count);
struct Scaleform_ArrayDH_Scaleform_GFx_AS3_Value_2 {
    MemberValue* Data_Data;
    size_t Data_Size;
    void Destroy()
    {
        Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(Data_Data, Data_Size);
    }
};

struct Traits {
    const void* dispatch;
    std::aligned_storage<0x30, 8>::type objectState;
    PropertyArray VArray;
    PropertyTable Set;
    std::aligned_storage<0x30, 8>::type memberState;
    GcPointer pConstructor;
    GcPointer pParent;
    MemberOwner pVTable;
    Scaleform_ArrayDH_Scaleform_GFx_AS3_Value_2 InitScope;
};

extern const void* const Scaleform_GFx_AS3_Traits_vftable[];
extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(MemberValue* values, size_t count);
void Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_dtor(MemberOwner* owner);
void Scaleform_HashSetBase_dtor_ulong_ASStringNodePtrHashFunc(PropertyTable* table);
void Scaleform_ArrayDataBase_dtor_Slots(PropertyArray* array);
void Scaleform_GFx_AS3_GASRefCountBase_dtor(Traits* object);

void Scaleform_GFx_AS3_Traits_dtor(Traits* object)
{
    object->dispatch = Scaleform_GFx_AS3_Traits_vftable;
    object->InitScope.Destroy();
    Scaleform_Memory_pGlobalHeap->Free(object->InitScope.Data_Data);
    Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_dtor(&object->pVTable);
    object->pParent.Release();
    object->pConstructor.Release();
    Scaleform_HashSetBase_dtor_ulong_ASStringNodePtrHashFunc(&object->Set);
    Scaleform_ArrayDataBase_dtor_Slots(&object->VArray);
    return Scaleform_GFx_AS3_GASRefCountBase_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_dtor

// @f4 0x14206e490
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_dtor {
struct SharedRef
{
    uint8_t unknown000[0x20];
    uint32_t RefCount;
};

struct Traits
{
    uint8_t unknown000[0xc8];
    SharedRef* ITraits;
};

void Scaleform_GFx_AS3_Traits_dtor(Traits* holder);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(SharedRef* reference);

void Scaleform_GFx_AS3_ClassTraits_Traits_dtor(Traits* holder)
{
    SharedRef* reference = holder->ITraits;
    if (reference != NULL)
    {
        if (((uintptr_t)reference & 1) != 0)
        {
            holder->ITraits = (SharedRef*)((uintptr_t)reference - 1);
        }
        else
        {
            uint32_t count = reference->RefCount;
            if ((count & 0x3fffff) != 0)
            {
                reference->RefCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(reference);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(holder);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_dtor

// @f4 0x14206e4f0  Scaleform/gfx/as3/as3_instance.cpp:42
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_dtor {
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_Traits_vftable;
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);

struct Traits {
    void* vtable;
    uint8_t unk08[0xc0];
    void* Ns;
};

extern "C" void Scaleform_GFx_AS3_InstanceTraits_Traits_dtor(Traits* self)
{
    self->vtable = &Scaleform_GFx_AS3_InstanceTraits_Traits_vftable;
    void* p = self->Ns;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->Ns = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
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

// @f4 0x14206e550  Scaleform/gfx/as3/as3_udbase.cpp:32
namespace ns_Scaleform_GFx_AS3_Classes_UDBase_dtor {
struct UDBase;

struct UDBase
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 pTraits;
};

extern char Scaleform_GFx_AS3_Classes_UDBase_vftable[];
void Scaleform_GFx_AS3_Traits_DestructTail(unsigned __int64, UDBase*);
void Scaleform_GFx_AS3_Class_dtor(UDBase*);

void Scaleform_GFx_AS3_Classes_UDBase_dtor(UDBase* apThis)
{
	apThis->p0 = Scaleform_GFx_AS3_Classes_UDBase_vftable;
	Scaleform_GFx_AS3_Traits_DestructTail(apThis->pTraits & 0xfffffffffffffffe, apThis);
	Scaleform_GFx_AS3_Class_dtor(apThis);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_UDBase_dtor

// @f4 0x14206e590
namespace ns_Scaleform_GFx_AS3_UserDefinedFunction_dtor {
// An object with a member pointer at +0x48.  src: reasoned name
struct UserDefinedFunction {
    char pad00[0x48];
    void* pContext;  // +0x48
};

extern "C" void Scaleform_RefCountImpl_Release(void* member);
extern "C" void Scaleform_GFx_AS3_Instances_FunctionBase_dtor(UserDefinedFunction* self);

// Releases the member and then tears down the owner.  src: reasoned name
extern "C" void Scaleform_GFx_AS3_UserDefinedFunction_dtor(UserDefinedFunction* self)
{
    if (self->pContext != NULL)
        Scaleform_RefCountImpl_Release(self->pContext);
    Scaleform_GFx_AS3_Instances_FunctionBase_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_UserDefinedFunction_dtor

// @f4 0x14206e5c0  Scaleform/gfx/as3/as3_vm.cpp:2031
namespace ns_Scaleform_GFx_AS3_VM_dtor {
struct MemoryHeap {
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
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;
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

// @f4 0x14206ed80  Scaleform/gfx/as3/as3_vm.cpp:624
namespace ns_Scaleform_GFx_AS3_VMAbcFile_dtor {
struct VMAbcFile;

struct Membera0_Object
{
	char pTable[0x8];
};

struct Membera8_Object
{
	char pTable[0x8];
};

struct Memberb0_Object
{
	char Data[0x18];
};

struct Memberc8_Object
{
	char mHash[0x8];
};

struct Memberd0_Object
{
	char data[0x8];
};

struct VMAbcFile
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 VMRef;
	char pad30[0x68];
	unsigned __int64 File;
	Membera0_Object AbsObjects;
	Membera8_Object GlobalObjects;
	Memberb0_Object Children;
	Memberc8_Object FunctionTraitsCache;
	Memberd0_Object MethodInfoArray;
};

extern char Scaleform_GFx_AS3_VMAbcFile_vftable[];
void Scaleform_GFx_AS3_VM_RemoveVMAbcFileWeak(unsigned __int64, VMAbcFile*);
void Scaleform_ArrayDataBase_dtor_MethodInfo(void*);
void Scaleform_HashSetBase_dtor_Function(void*);
void Scaleform_ArrayDataBase_dtor_VMAbcFile_340(void*);
void Scaleform_HashSetBase_dtor_GlobalObjectScript(void*);
void Scaleform_HashSetBase_dtor_SPtr_GASRefCountBase(void*);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_GFx_AS3_VMFile_dtor(VMAbcFile*);

void Scaleform_GFx_AS3_VMAbcFile_dtor(VMAbcFile* apThis)
{
	apThis->p0 = Scaleform_GFx_AS3_VMAbcFile_vftable;
	Scaleform_GFx_AS3_VM_RemoveVMAbcFileWeak(apThis->VMRef, apThis);
	Scaleform_ArrayDataBase_dtor_MethodInfo(&apThis->MethodInfoArray);
	Scaleform_HashSetBase_dtor_Function(&apThis->FunctionTraitsCache);
	Scaleform_ArrayDataBase_dtor_VMAbcFile_340(&apThis->Children);
	Scaleform_HashSetBase_dtor_GlobalObjectScript(&apThis->GlobalObjects);
	Scaleform_HashSetBase_dtor_SPtr_GASRefCountBase(&apThis->AbsObjects);
	unsigned __int64 u982 = apThis->File;
	if (u982)
	{
	Scaleform_RefCountImpl_Release(u982);
	}
	Scaleform_GFx_AS3_VMFile_dtor(apThis);
}
}   // namespace ns_Scaleform_GFx_AS3_VMAbcFile_dtor

// @f4 0x14206ee00  Scaleform/gfx/as3/as3_vm.cpp:1773
namespace ns_Scaleform_GFx_AS3_VMAppDomain_dtor {
extern const unsigned char Scaleform_GFx_AS3_VMAppDomain_vftable[];

void Scaleform_ArrayDataBase_dtor_VMAppDomain(__int64);
__int64 Scaleform_GFx_AS3_GASRefCountBase_dtor(__int64);
void Scaleform_HashSetBase_dtor_ClassTraits(__int64);
void Scaleform_HashSetBase_Clear_ClassTraits(__int64);

// VMAppDomain // src: PDB 1.10.155
struct VMAppDomain {
    void** vftable;
    char reserved[0x28];
    char ClassTraitsSet[0x10];
    char ChildDomains_Data_Data[0x08];
};

__int64 Scaleform_GFx_AS3_VMAppDomain_dtor(VMAppDomain* self)
{
    self->vftable = (void**)&Scaleform_GFx_AS3_VMAppDomain_vftable;
    Scaleform_ArrayDataBase_dtor_VMAppDomain((__int64)self->ChildDomains_Data_Data);
    Scaleform_HashSetBase_Clear_ClassTraits((__int64)self->ClassTraitsSet);
    Scaleform_HashSetBase_dtor_ClassTraits((__int64)self->ClassTraitsSet);
    return Scaleform_GFx_AS3_GASRefCountBase_dtor((__int64)self);
}
}   // namespace ns_Scaleform_GFx_AS3_VMAppDomain_dtor

// @f4 0x14206ee50  Scaleform/gfx/as3/as3_vm.cpp:446
namespace ns_Scaleform_GFx_AS3_VMFile_dtor {
extern "C" void Scaleform_HashSetBase_dtor_ASStringNode_ASStringNodePtrHashFunc(void* self);
extern "C" void Scaleform_ArrayDataBase_dtor_ClassTraits_Traits_340(void* self);
extern "C" void Scaleform_HashSetBase_dtor_Abc(void* self);
extern "C" void Scaleform_ArrayDataBase_dtor_ASStringNode_340(void* self);
extern "C" void Scaleform_ArrayDataBase_dtor_NamespaceSet(void* self);
extern "C" void Scaleform_HashSetBase_Clear_AbcMultinameHash(void* self);
extern "C" void Scaleform_HashSetBase_dtor_AbcMultinameHash(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void Scaleform_GFx_AS3_GASRefCountBase_dtor(void* self);
extern "C" float Scaleform_GFx_AS3_VMFile_vftable;

struct VMFile {
    uint8_t unk00[0x30];
    void* AppDomain;
    uint8_t unk38[0x38];
    uint8_t unk70[0x20];
};

extern "C" void Scaleform_GFx_AS3_VMFile_dtor(VMFile* self)
{
    *reinterpret_cast<float**>(self) = &Scaleform_GFx_AS3_VMFile_vftable;
    Scaleform_HashSetBase_dtor_ASStringNode_ASStringNodePtrHashFunc(reinterpret_cast<uint8_t*>(self) + 0x90);
    Scaleform_ArrayDataBase_dtor_ClassTraits_Traits_340(reinterpret_cast<uint8_t*>(self) + 0x78);
    Scaleform_HashSetBase_dtor_Abc(reinterpret_cast<uint8_t*>(self) + 0x70);
    Scaleform_ArrayDataBase_dtor_ASStringNode_340(reinterpret_cast<uint8_t*>(self) + 0x58);
    Scaleform_ArrayDataBase_dtor_NamespaceSet(reinterpret_cast<uint8_t*>(self) + 0x40);
    Scaleform_HashSetBase_Clear_AbcMultinameHash(reinterpret_cast<uint8_t*>(self) + 0x38);
    Scaleform_HashSetBase_dtor_AbcMultinameHash(reinterpret_cast<uint8_t*>(self) + 0x38);
    void* p = self->AppDomain;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->AppDomain = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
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
struct VTable;
class MemoryHeap;

struct VTable
{
	char pad00[0x8];
	unsigned __int64 VTMethods_Data_Data;
	unsigned __int64 VTMethods_Data_Size;
};

class MemoryHeap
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
	virtual void Free(unsigned __int64);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(unsigned __int64, unsigned __int64);

void Scaleform_GFx_AS3_VTable_dtor(VTable* apThis)
{
	Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(apThis->VTMethods_Data_Data, apThis->VTMethods_Data_Size);
	Scaleform_Memory_pGlobalHeap->Free(apThis->VTMethods_Data_Data);
}
}   // namespace ns_Scaleform_GFx_AS3_VTable_dtor

// @f4 0x14206ef30  Scaleform/gfx/as3/as3_value.h:427
namespace ns_Scaleform_GFx_AS3_Value_dtor {

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value) throw();

// A value of the user-interface script machine: flags (the kind in the low five bits, bit 9 for weak
// references), a weak proxy and two words of content.
class Value {
public:
    int32_t GetKind() const throw() { return kind; }
    bool IsWeakRef() const throw() { return weakRef; }

    void Scaleform_GFx_AS3_Value_dtor() throw();

    uint32_t kind : 5;
    uint32_t unk5 : 4;
    uint32_t weakRef : 1;
    uint32_t unk10 : 22;
    WeakProxy* Bonus;
    uint64_t value_VNumber;
    uint64_t value_2;
};

// Lets go of what the value holds. Simple kinds hold nothing; a weak reference drops its proxy and becomes
// undefined; everything else goes through the general release.
void Value::Scaleform_GFx_AS3_Value_dtor() throw()
{
    if (GetKind() > 9) {
        if (IsWeakRef()) {
            WeakProxy* proxy = Bonus;
            if (--proxy->refCount == 0) {
                Scaleform_Memory_pGlobalHeap->Free(proxy);
            }
            Bonus = 0;
            value_VNumber = 0;
            value_2 = 0;
            weakRef = 0;
            kind = 0;
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_dtor

// @f4 0x14206ef90  Scaleform/gfx/as3/as3_valuestack.cpp:250
namespace ns_Scaleform_GFx_AS3_ValueRegisterFile_dtor {
struct MemoryHeap;
struct Object2;
struct ValueRegisterFile;
struct Object4;

struct MemoryHeap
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
    virtual void Free(void*);
};

struct Object2
{
    unsigned int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

struct ValueRegisterFile
{
    uint16_t ReservedNum;
    uint8_t pad2[0x6];
    Object2* pRF;
    uint8_t pad10[0x8];
    Object2* pCurrentPage;
    Object2* pReserved;
};

struct Object4
{
    uint8_t pad0[0x10];
    Object2* pNext;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

void Scaleform_GFx_AS3_ValueRegisterFile_dtor(ValueRegisterFile* apThis)
{
    while (apThis->pReserved != 0)
    {
        Object4* reserved = (Object4*)apThis->pReserved;
        apThis->pReserved = reserved->pNext;
        Scaleform_Memory_pGlobalHeap->Free(reserved);
    }

    for (uint16_t i = 0; i < (&apThis->ReservedNum)[0]; ++i)
    {
        Object2* value = (Object2*)((uint8_t*)apThis->pRF + ((uint64_t)(uint32_t)i << 5));
        unsigned int flags = value->m0;
        if ((int)(flags & 0x1f) > 9)
        {
            if (((uint8_t)(flags >> 9) & 1) != 0)
            {
                void* ref = value->m8;
                if (--(*(int*)ref) == 0)
                {
                    Scaleform_Memory_pGlobalHeap->Free(ref);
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
    }

    Object2* currentPage = apThis->pCurrentPage;
    if (currentPage != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(currentPage);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ValueRegisterFile_dtor

// @f4 0x14206f070  Scaleform/gfx/as3/as3_valuestack.cpp:49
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
struct Page {
    char pad00[8];
    void* pFirst;     // +0x08
    char* pCurrent;      // +0x10
    char pad18[8];
    Page* pPrev;    // +0x20
};

// The pool owner.  src: reasoned name
struct ValueStack {
    char* pCurrent;      // +0x00
    void* pStack;     // +0x08
    Page* pCurrentPage;    // +0x10
    PoolSlot* pReserved;   // +0x18
};

// The allocator singleton whose virtual slot 0x60 frees a block.
// src: reasoned name
extern "C" void* Scaleform_Memory_pGlobalHeap;

// Releases one slot in place.  src: reasoned name
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(PoolSlot* slot);

// Releases every pending slot and every page of the pool.  src: reasoned name
void Scaleform_GFx_AS3_ValueStack_dtor(ValueStack* self)
{
    while (self->pReserved != NULL)
    {
        PoolSlot* slot = self->pReserved;
        self->pReserved = slot->next;

        void** allocator = static_cast<void**>(Scaleform_Memory_pGlobalHeap);
        void** vtable = *reinterpret_cast<void***>(allocator);
        typedef void (*FreeBlock)(void*, void*);
        FreeBlock release = reinterpret_cast<FreeBlock>(vtable[0x60 / 8]);
        release(allocator, slot);
    }

    while (self->pCurrentPage != NULL)
    {
        while (self->pCurrent >= reinterpret_cast<char*>(self->pCurrentPage) + 0x28)
        {
            PoolSlot* slot = reinterpret_cast<PoolSlot*>(self->pCurrent);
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

            self->pCurrent -= 0x20;
        }

        Page* page = self->pCurrentPage;
        self->pCurrentPage = page->pPrev;
        if (self->pCurrentPage != NULL)
        {
            self->pCurrent = self->pCurrentPage->pCurrent;
            self->pStack = self->pCurrentPage->pFirst;
        }

        void** allocator = static_cast<void**>(Scaleform_Memory_pGlobalHeap);
        void** vtable = *reinterpret_cast<void***>(allocator);
        typedef void (*FreeBlock)(void*, void*);
        FreeBlock release = reinterpret_cast<FreeBlock>(vtable[0x60 / 8]);
        release(allocator, page);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ValueStack_dtor

// @f4 0x14206f180  Scaleform/gfx/GFx_PlayerImpl.h:361
namespace ns_Scaleform_GFx_MovieImpl_WideStringStorage_dtor {
// The object's virtual table.  src: reasoned name
extern "C" char Scaleform_GFx_MovieImpl_WideStringStorage_vftable[];

// Releases the reference-counted object.  src: reasoned name
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* aObject);

// Destroys the base object.  src: reasoned name
extern "C" void Scaleform_RefCountImplCore_dtor(void* aSelf);


// The object being destroyed.  src: reasoned name
struct WideStringStorage
{
    void* m_pVtbl;       // 0x00
    char pad008[0x08];
    ASStringNode* pNode;    // 0x10
};

// Destroys the object and releases its reference.
// src: reasoned name
void Scaleform_GFx_MovieImpl_WideStringStorage_dtor(WideStringStorage* self)
{
    self->m_pVtbl = Scaleform_GFx_MovieImpl_WideStringStorage_vftable;
    ASStringNode* ref = self->pNode;
    if (--ref->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(ref);
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_WideStringStorage_dtor

// @f4 0x14206f1c0  Scaleform/gfx/as3/as3_xmlsupport.cpp:92
namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_dtor {
uint64_t Scaleform_GFx_AS3_GASRefCountBase_dtor(uint64_t);
uint64_t Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

extern unsigned char Scaleform_GFx_AS3_XMLSupportImpl_vftable[];
extern unsigned char Scaleform_GFx_AS3_XMLSupport_vftable[];

struct XMLSupportImpl {
    uint64_t field0;
    uint8_t unknown8[48];
    uint64_t TraitsXML;
    uint64_t TraitsXMLList;
};

uint64_t Scaleform_GFx_AS3_XMLSupportImpl_dtor(XMLSupportImpl* typed1)
{
    typed1->field0 = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_XMLSupportImpl_vftable);
    const uint64_t value191 = typed1->TraitsXMLList;
    if (value191 != 0) {
        if ((static_cast<uint8_t>(value191) & 1) != 0) {
            typed1->TraitsXMLList = value191 - 0x1;
        } else {
            const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value191 + 0x20);
            if ((value431 & 0x3fffff) != 0) {
                *reinterpret_cast<uint32_t*>(value191 + 0x20) = (value431 - 1);
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value191);
            }
        }
    }
    const uint64_t value631 = typed1->TraitsXML;
    if (value631 != 0) {
        if ((static_cast<uint8_t>(value631) & 1) != 0) {
            typed1->TraitsXML = value631 - 0x1;
        } else {
            const uint32_t value871 = *reinterpret_cast<const uint32_t*>(value631 + 0x20);
            if ((value871 & 0x3fffff) != 0) {
                *reinterpret_cast<uint32_t*>(value631 + 0x20) = (value871 - 1);
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value631);
            }
        }
    }
    typed1->field0 = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_XMLSupport_vftable);
    return Scaleform_GFx_AS3_GASRefCountBase_dtor(reinterpret_cast<uintptr_t>(typed1));
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_dtor

// @f4 0x14206f250  Scaleform/kernel/sf_array.h:428
namespace ns_Scaleform_ArrayBase_operator_new_uchar {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free();
    virtual void unknown068();
    virtual void AllocAutoHeap(uint64_t source, uint64_t object, int* value);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_operator_new_uchar(uint64_t sz, uint64_t adr)
{
    int value = 2;
    Scaleform_Memory_pGlobalHeap->AllocAutoHeap(adr, sz, &value);
}
}   // namespace ns_Scaleform_ArrayBase_operator_new_uchar

// @f4 0x14206f2e0  Scaleform/kernel/sf_array.h:428
namespace ns_Scaleform_ArrayBase_operator_new_WeakPtr {
struct MemoryHeap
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
    virtual void AllocAutoHeap(uint64_t source, uint64_t object, int* value);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_operator_new_WeakPtr(uint64_t sz, uint64_t adr)
{
    int value = 2;
    Scaleform_Memory_pGlobalHeap->AllocAutoHeap(adr, sz, &value);
}
}   // namespace ns_Scaleform_ArrayBase_operator_new_WeakPtr

// @f4 0x14206f510  Scaleform/kernel/SF_RefCount.h:223
namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountNTSImpl_74_operator_new {
struct MemoryHeap {
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free();
    virtual void unk68();
    virtual void* AllocAutoHeap(void* second, void* first, const uint32_t* type);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Scaleform_RefCountBaseStatImpl_Scaleform_RefCountNTSImpl_74_operator_new: registers its two arguments with the registry under type 0x4a.  src: reasoned name (placeholder kept)
void* Scaleform_RefCountBaseStatImpl_Scaleform_RefCountNTSImpl_74_operator_new(void* sz, void* adr)
{
    uint32_t type = 0x4a;
    return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(adr, sz, &type);
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountNTSImpl_74_operator_new

// @f4 0x14206f570  Scaleform/gfx/GFx_DisplayObject.h:705
namespace ns_Scaleform_GFx_DisplayObjectBase_operator_new {
struct MemoryHeap {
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
    virtual void* AllocAutoHeap(void* second, void* first, const uint32_t* type);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Scaleform_GFx_DisplayObjectBase_operator_new: registers its two arguments with the registry under type 0x142.  src: reasoned name (placeholder kept)
void* Scaleform_GFx_DisplayObjectBase_operator_new(void* sz, void* adr)
{
    uint32_t type = 0x142;
    return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(adr, sz, &type);
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_operator_new

// @f4 0x14206f910  Scaleform/kernel/sf_autoptr.h:57
namespace ns_Scaleform_AutoPtr_operator_assign_Accelerometer {
namespace Scaleform { class MemoryHeap; }
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

typedef void (*FUN_VTABLE_FUNC)(void*, void*);

struct Scaleform_AutoPtr_operator_assign_Accelerometer_Struct
{
    void* pObject;
    bool Owner;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
};

extern "C" Scaleform_AutoPtr_operator_assign_Accelerometer_Struct* Scaleform_AutoPtr_operator_assign_Accelerometer(Scaleform_AutoPtr_operator_assign_Accelerometer_Struct* self, void* p)
{
    void* rsi = self->pObject;
    void* rdi = p;
    if (rsi != rdi) {
        if (rsi != nullptr && self->Owner != 0) {
            self->Owner = 0;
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
        self->pObject = rdi;
    }
    self->Owner = (rdi != nullptr) ? 1 : 0;
    return self;
}
}   // namespace ns_Scaleform_AutoPtr_operator_assign_Accelerometer

// @f4 0x14206f980  Scaleform/kernel/sf_autoptr.h:57
namespace ns_Scaleform_AutoPtr_operator_assign_fl_external {
namespace Scaleform { class MemoryHeap; }
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

typedef void (*FUN_VTABLE_FUNC)(void*, void*);

struct Scaleform_AutoPtr_operator_assign_Accelerometer_Struct
{
    void* pObject;
    bool Owner;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
};

extern "C" Scaleform_AutoPtr_operator_assign_Accelerometer_Struct* Scaleform_AutoPtr_operator_assign_fl_external(Scaleform_AutoPtr_operator_assign_Accelerometer_Struct* self, void* p)
{
    void* rsi = self->pObject;
    void* rdi = p;
    if (rsi != rdi) {
        if (rsi != nullptr && self->Owner != 0) {
            self->Owner = 0;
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
        self->pObject = rdi;
    }
    self->Owner = (rdi != nullptr) ? 1 : 0;
    return self;
}
}   // namespace ns_Scaleform_AutoPtr_operator_assign_fl_external

// @f4 0x14206f9f0  Scaleform/kernel/sf_autoptr.h:57
namespace ns_Scaleform_AutoPtr_operator_assign_Geolocation {
namespace Scaleform { class MemoryHeap; }
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

typedef void (*FUN_VTABLE_FUNC)(void*, void*);

struct Scaleform_AutoPtr_operator_assign_Accelerometer_Struct
{
    void* pObject;
    bool Owner;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
};

extern "C" Scaleform_AutoPtr_operator_assign_Accelerometer_Struct* Scaleform_AutoPtr_operator_assign_Geolocation(Scaleform_AutoPtr_operator_assign_Accelerometer_Struct* self, void* p)
{
    void* rsi = self->pObject;
    void* rdi = p;
    if (rsi != rdi) {
        if (rsi != nullptr && self->Owner != 0) {
            self->Owner = 0;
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
        self->pObject = rdi;
    }
    self->Owner = (rdi != nullptr) ? 1 : 0;
    return self;
}
}   // namespace ns_Scaleform_AutoPtr_operator_assign_Geolocation

// @f4 0x14206fa60  Scaleform/kernel/sf_autoptr.h:46
namespace ns_Scaleform_AutoPtr_operator_assign_WeakPtr {
extern "C" void Scaleform_ArrayDataBase_dtor_DisplayObject(void* ptr);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_AutoPtr {
    void* pObject;
    uint8_t Owner;
};

extern "C" Scaleform_AutoPtr* Scaleform_AutoPtr_operator_assign_WeakPtr(Scaleform_AutoPtr* self, Scaleform_AutoPtr* p)
{
    if (self != p) {
        uint8_t bpl = p->Owner;
        void* rsi = p->pObject;
        p->Owner = 0;
        void* rdi = self->pObject;
        if (rdi != rsi) {
            if (rdi != nullptr && self->Owner != 0) {
                self->Owner = 0;
                Scaleform_ArrayDataBase_dtor_DisplayObject(rdi);
                void* rcx = Scaleform_Memory_pGlobalHeap;
                reinterpret_cast<Scaleform::MemoryHeap*>(rcx)->Free(rdi);
            }
            self->pObject = rsi;
        }
        self->Owner = bpl;
    }
    return self;
}
}   // namespace ns_Scaleform_AutoPtr_operator_assign_WeakPtr

// @f4 0x14206fae0  Scaleform/kernel/sf_autoptr.h:57
namespace ns_Scaleform_AutoPtr_operator_assign_ArrayPOD {
struct ArrayData_unsigned_char { unsigned char* Data; char pad08[0x10]; };   // the members used here
struct Scaleform_ArrayPOD_unsigned_char_2 { ArrayData_unsigned_char Data; };   // the members used here
struct AutoPtr { Scaleform_ArrayPOD_unsigned_char_2* pObject; bool Owner; };   // the members used here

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
    virtual uint64_t Free(uint64_t) = 0;
};
class MemoryHeap {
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
    virtual uint64_t Free(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

AutoPtr* Scaleform_AutoPtr_operator_assign_ArrayPOD(AutoPtr* self, uint64_t p)
{
    Scaleform_ArrayPOD_unsigned_char_2* value151 = self->pObject;
    if (reinterpret_cast<uint64_t>(value151) != p) {
        if (value151 != 0) {
            const uint8_t value341 = self->Owner;
            if (value341 != 0) {
                self->Owner = false;
                const uint64_t value441 = reinterpret_cast<uint64_t>(value151->Data.Data);
                if (value441 != 0) {
                    const uint64_t value521 = Scaleform_Memory_pGlobalHeap;
                    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value521);
                    reinterpret_cast<MemoryHeap*>(value521)->Free(value441);
                }
                const uint64_t value651 = Scaleform_Memory_pGlobalHeap;
                const uint64_t value751 = *reinterpret_cast<const uint64_t*>(value651);
                reinterpret_cast<DispatchInterface_4e*>(value651)->Free(reinterpret_cast<uint64_t>(value151));
            }
        }
        self->pObject = reinterpret_cast<Scaleform_ArrayPOD_unsigned_char_2*>(p);
    }
    self->Owner = static_cast<uint8_t>(p != 0);
    return self;
}
}   // namespace ns_Scaleform_AutoPtr_operator_assign_ArrayPOD

// @f4 0x14206fb50  Scaleform/kernel/sf_autoptr.h:57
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

// @f4 0x14206fba0  Scaleform/kernel/sf_autoptr.h:57
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_operator_assign {
struct Scaleform_ArrayLH_Scaleform_GFx_AS3_Value_331 { layout::AS3_Value* Data; unsigned __int64 Size; char pad10[0x8]; };   // the members used here
struct ArrayLH_Value { Scaleform_ArrayLH_Scaleform_GFx_AS3_Value_331 Data; };   // the members used here
struct VTable { char pad00[0x8]; ArrayLH_Value VTMethods; };   // the members used here
struct Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable { VTable* pObject; bool Owner; };   // the members used here

uint64_t Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(layout::AS3_Value*, uint64_t);
class MemoryHeap {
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
    virtual void Free(uint64_t) = 0;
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
    virtual uint64_t Free(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable* Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_operator_assign(Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable* self, uint64_t p)
{
    VTable* value151 = self->pObject;
    if (reinterpret_cast<uint64_t>(value151) != p) {
        if (value151 != 0) {
            const uint8_t value341 = self->Owner;
            if (value341 != 0) {
                self->Owner = false;
                const uint64_t value441 = value151->VTMethods.Data.Size;
                layout::AS3_Value* value481 = value151->VTMethods.Data.Data;
                Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(value481, value441);
                const uint64_t value571 = Scaleform_Memory_pGlobalHeap;
                layout::AS3_Value* value641 = value151->VTMethods.Data.Data;
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value571);
                reinterpret_cast<MemoryHeap*>(value571)->Free(reinterpret_cast<uint64_t>(value641));
                const uint64_t value741 = Scaleform_Memory_pGlobalHeap;
                const uint64_t value841 = *reinterpret_cast<const uint64_t*>(value741);
                reinterpret_cast<DispatchInterface_57*>(value741)->Free(reinterpret_cast<uint64_t>(value151));
            }
        }
        self->pObject = reinterpret_cast<VTable*>(p);
    }
    self->Owner = static_cast<uint8_t>(p != 0);
    return self;
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_operator_assign

// @f4 0x14206fc20
void Scaleform_Render_TreeNode_NodeData_operator_assign(void* apThis);

void* Scaleform_Render_ContextImpl_ContextData_ImplMixin_operator_assign_TreeShape(void* apThis)
{
	Scaleform_Render_TreeNode_NodeData_operator_assign(apThis);
	return apThis;
}

// @f4 0x14206fc60
void Scaleform_AutoPtr_operator_assign_WeakPtr(void* apThis, void* apOther);

layout::HashNode_int* Scaleform_HashNode_operator_assign_int(layout::HashNode_int* apThis, layout::HashNode_int* apOther)
{
	apThis->First = apOther->First;
	Scaleform_AutoPtr_operator_assign_WeakPtr(&apThis->Second, &apOther->Second);
	return apThis;
}

// @f4 0x14206fcb0
namespace ns_Scaleform_HashNode_operator_assign_ulong_AS3_All {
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
    uint32_t RefCount;
};

struct Scaleform_HashNode {
    uint32_t First;
    Ref* Second;
};

extern "C" Scaleform_HashNode* Scaleform_HashNode_operator_assign_ulong_AS3_All(Scaleform_HashNode* self, Scaleform_HashNode* other)
{
    self->First = other->First;
    Ref** src = &other->Second;
    Ref** dst = &self->Second;
    if (src != dst) {
        Ref* s = *src;
        if (s != nullptr) {
            s->RefCount = (s->RefCount + 1) & 0x8fbfffff;
        }
        Ref* d = *dst;
        if (d != nullptr) {
            if ((reinterpret_cast<uintptr_t>(d) & 1) != 0) {
                *dst = reinterpret_cast<Ref*>(reinterpret_cast<uintptr_t>(d) - 1);
            } else {
                uint32_t f = d->RefCount;
                if ((f & 0x3fffff) != 0) {
                    d->RefCount = f - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(d);
                }
            }
        }
        *dst = *src;
    }
    return self;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_ulong_AS3_All

// @f4 0x14206fd30  Scaleform/kernel/sf_hash.h:1149
namespace ns_Scaleform_HashNode_operator_assign_ulong_GFx_AS3_SPtr_InstanceTraits_Function_FixedSizeHash_NodeRef {
class Function;
struct Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Function { Function* pObject; };   // the members used here
struct Scaleform_HashNode { unsigned long First; char pad04[0x4]; Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Function Second; };   // the members used here
struct NodeRef { const unsigned long* pFirst; const Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Function* pSecond; };   // the members used here
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);

void Scaleform_HashNode_operator_assign_ulong_GFx_AS3_SPtr_InstanceTraits_Function_FixedSizeHash_NodeRef(Scaleform_HashNode* self,NodeRef* src)
{
  uint64_t value3;
  uint64_t *destination1 = (uint64_t *)(&self->Second);

  self->First = *(uint32_t *)src->pFirst;
  const Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Function* value2 = src->pSecond;
  if (reinterpret_cast<const uint64_t*>(value2) != destination1) {
    value3 = reinterpret_cast<uint64_t>(value2->pObject);
    if (value3 != 0) {
      *(uint32_t *)(value3 + 0x20) = *(int *)(value3 + 0x20) + 1U & 0x8fbfffff;
    }
    value3 = *destination1;
    if (value3 != 0) {
      if ((value3 & 1) != 0) {
        *destination1 = value3 - 1;
        *destination1 = reinterpret_cast<uint64_t>(value2->pObject);
        return;
      }
      if ((*(uint32_t *)(value3 + 0x20) & 0x3fffff) != 0) {
        --*(uint32_t *)(value3 + 0x20);
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(reinterpret_cast<void*>(value3));
      }
    }
    *destination1 = reinterpret_cast<uint64_t>(value2->pObject);
  }
}
}   // namespace ns_Scaleform_HashNode_operator_assign_ulong_GFx_AS3_SPtr_InstanceTraits_Function_FixedSizeHash_NodeRef

// @f4 0x14206fdf0
namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDefImpl_AS3_All {
extern "C" void Scaleform_GFx_Resource_AddRef(void* p);
extern "C" void Scaleform_GFx_Resource_Release(void* p);

struct Scaleform_HashNode {
    void* First;
    void* Second_pMovieDef;
    uint32_t Second_UseCnt;
    uint32_t unk14;
};

extern "C" Scaleform_HashNode* Scaleform_HashNode_operator_assign_GFx_MovieDefImpl_AS3_All(Scaleform_HashNode* self, Scaleform_HashNode* src)
{
    self->First = src->First;
    if (src->Second_pMovieDef != nullptr) {
        Scaleform_GFx_Resource_AddRef(src->Second_pMovieDef);
    }
    if (self->Second_pMovieDef != nullptr) {
        Scaleform_GFx_Resource_Release(self->Second_pMovieDef);
    }
    self->Second_pMovieDef = src->Second_pMovieDef;
    self->Second_UseCnt = src->Second_UseCnt;
    return self;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDefImpl_AS3_All

// @f4 0x14206fe40  Scaleform/kernel/sf_hash.h:1149
namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDefImpl_AS3_MovieRoot_LoadedMovieDefInfo_IdentityHash_NodeRef {
struct LoadedMovieDefInfo { layout::Ptr_MovieDefImpl pMovieDef; unsigned int UseCnt; };   // the members used here
struct NodeRef { layout::MovieDefImpl** pFirst; const LoadedMovieDefInfo* pSecond; };   // the members used here

extern "C" void Scaleform_GFx_Resource_AddRef(void* p);
extern "C" void Scaleform_GFx_Resource_Release(void* p);

struct Scaleform_HashNode {
    void* First;
    void* Second_pMovieDef;
    uint32_t Second_UseCnt;
};

extern "C" void Scaleform_HashNode_operator_assign_GFx_MovieDefImpl_AS3_MovieRoot_LoadedMovieDefInfo_IdentityHash_NodeRef(Scaleform_HashNode* self, NodeRef* src)
{
    void** p = reinterpret_cast<void**>(src->pFirst);
    self->First = *p;
    const LoadedMovieDefInfo* q = src->pSecond;
    void* r = q->pMovieDef.pObject;
    if (r != nullptr) {
        Scaleform_GFx_Resource_AddRef(r);
    }
    void* s = self->Second_pMovieDef;
    if (s != nullptr) {
        Scaleform_GFx_Resource_Release(s);
    }
    self->Second_pMovieDef = q->pMovieDef.pObject;
    self->Second_UseCnt = q->UseCnt;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDefImpl_AS3_MovieRoot_LoadedMovieDefInfo_IdentityHash_NodeRef

// @f4 0x14206fe90
namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_Object_AS3_All {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void Scaleform_GFx_AS3_Value_Assign_AS3_All(void* dst, void* src);

struct Scaleform_HashNode {
    uint32_t First_Flags;
    uint32_t pad04;
    void* First_Name;
    uint8_t unk10[0x10];
};

extern "C" Scaleform_HashNode* Scaleform_HashNode_operator_assign_GFx_AS3_Object_AS3_All(Scaleform_HashNode* self, Scaleform_HashNode* src)
{
    self->First_Flags = src->First_Flags;
    void* p = src->First_Name;
    *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(p) + 0x18) += 1;
    void* q = self->First_Name;
    if (--*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(q) + 0x18) == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(q);
    }
    self->First_Name = p;
    Scaleform_GFx_AS3_Value_Assign_AS3_All(&self->unk10, &src->unk10);
    return self;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_Object_AS3_All

// @f4 0x14206fef0  Scaleform/kernel/sf_hash.h:1149
namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_Object_DynAttrsKey_Value_HashFunctor_NodeRef {
struct Scaleform_GFx_ASStringNode {
    uint32_t field00;
    uint32_t field04;
    uint64_t pManager;
    uint64_t field10;
    uint32_t RefCount;
};

struct Scaleform_GFx_AS3_Object_DynAttrsKey {
    uint32_t Flags;
    Scaleform_GFx_ASStringNode* Name;
};

struct VariantValue {
    uint64_t word0;
    uint64_t Bonus;
    uint64_t word10;
    uint64_t word18;
};

struct Scaleform_HashNode_NodeRef {
    Scaleform_GFx_AS3_Object_DynAttrsKey* pFirst;
    VariantValue* pSecond;
};

struct ReferenceTarget {
    uint32_t value;
    Scaleform_GFx_ASStringNode* object;
    VariantValue variant;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform_GFx_ASStringNode* object);
void Scaleform_GFx_AS3_Value_Assign_AS3_All(VariantValue* target, const VariantValue* source);

void Scaleform_HashNode_operator_assign_GFx_AS3_Object_DynAttrsKey_Value_HashFunctor_NodeRef(ReferenceTarget* self, const Scaleform_HashNode_NodeRef* src)
{
    Scaleform_GFx_AS3_Object_DynAttrsKey* reference = src->pFirst;
    self->value = reference->Flags;

    Scaleform_GFx_ASStringNode* next = reference->Name;
    ++next->RefCount;

    Scaleform_GFx_ASStringNode* previous = self->object;
    if (--previous->RefCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);
    }
    self->object = next;

    Scaleform_GFx_AS3_Value_Assign_AS3_All(&self->variant, src->pSecond);
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_Object_DynAttrsKey_Value_HashFunctor_NodeRef

// @f4 0x14206ff50
namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_AbcMultinameHash_AS3_All {
// A reference-counted target: its count shares a word with flag bits at +0x20.
// src: reasoned name (same smart pointer as the solved 0x1420718f0)
struct Target {
    uint8_t  pad000[0x20];
    uint32_t refAndFlags;   // +0x20
};

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);

// An owning pointer with a tagged low bit.  src: reasoned name
struct Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace {
    void* pObject;   // +0x00

    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace& operator=(const Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace& rhs)
    {
        if (&rhs != this)
        {
            Target* incoming = (Target*)rhs.pObject;
            if (incoming != NULL)
                incoming->refAndFlags = (incoming->refAndFlags + 1) & 0x8fbfffff;

            void* old = pObject;
            if (old != NULL)
            {
                if (((uintptr_t)old & 1) != 0)
                {
                    pObject = (void*)((uintptr_t)old - 1);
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

            pObject = rhs.pObject;
        }
        return *this;
    }
};

// The assigned object: two raw fields and the smart pointer at +0x10.
// src: reasoned name
struct Scaleform_HashNode {
    void*    First_NsInd;   // +0x00
    void*    First_NextMnInd;   // +0x08
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace Second;   // +0x10
};

// Copies the two fields and assigns the smart pointer.  src: reasoned name
Scaleform_HashNode* Scaleform_HashNode_operator_assign_GFx_AS3_AbcMultinameHash_AS3_All(Scaleform_HashNode* self, const Scaleform_HashNode* rhs)
{
    self->First_NsInd = rhs->First_NsInd;
    self->First_NextMnInd = rhs->First_NextMnInd;
    self->Second = rhs->Second;
    return self;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_AbcMultinameHash_AS3_All

// @f4 0x14206ffe0  Scaleform/kernel/sf_hash.h:1149
namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_AbcMultinameHash_AS3_All_2 {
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
struct Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace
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
struct Scaleform_HashNode
{
    MultinameKey First;
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace Second;

    struct NodeRef
    {
        const MultinameKey* pFirst;
        const Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace* pSecond;
    };
};

// Scaleform::GFx::AS3::RefCountBaseGC<328>::ReleaseInternal. // src: PDB 1.10.155
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GASRefCountBase* self);

// src: PDB 1.10.155
void Scaleform_HashNode_operator_assign_GFx_AS3_AbcMultinameHash_AS3_All_2(Scaleform_HashNode* this_, const Scaleform_HashNode::NodeRef* src)
{
    this_->First = *src->pFirst;
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace* second = &this_->Second;
    const Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace* srcSecond = src->pSecond;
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
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_AbcMultinameHash_AS3_All_2

// @f4 0x142070070
namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_MultinameHash_AS3_All {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 Second;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 Second;
};

void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_ClassTraits();

Object* Scaleform_HashNode_operator_assign_GFx_AS3_MultinameHash_AS3_All(Object* apThis, Arg1* apArg1)
{
	Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_ClassTraits();
	apThis->Second = apArg1->Second;
	return apThis;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_MultinameHash_AS3_All

// @f4 0x1420700a0  Scaleform/kernel/sf_hash.h:1149
namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_MultinameHash_AS3_All_2 {
struct Scaleform_HashNode_NodeRef;
struct Type1_8;
struct Object;

struct Scaleform_HashNode_NodeRef
{
	unsigned __int64 pFirst;
	Type1_8* pSecond;
};

struct Type1_8
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 Second;
};

void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_ClassTraits(Object*, unsigned __int64);

void Scaleform_HashNode_operator_assign_GFx_AS3_MultinameHash_AS3_All_2(Object* apThis, Scaleform_HashNode_NodeRef* src)
{
	Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_ClassTraits(apThis, src->pFirst);
	Type1_8* v0 = src->pSecond;
	apThis->Second = src->pSecond->u0;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_MultinameHash_AS3_All_2

// @f4 0x1420700d0
namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_MultinameHash_bool_AS3_All {
struct Arg1;
struct Scaleform_HashNode;

struct Arg1
{
	char pad00[0x10];
	unsigned char Second;
};

struct Scaleform_HashNode
{
	char pad00[0x10];
	unsigned char Second;
};

void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_bool();

Scaleform_HashNode* Scaleform_HashNode_operator_assign_GFx_AS3_MultinameHash_bool_AS3_All(Scaleform_HashNode* apThis, Arg1* apArg1)
{
	Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_bool();
	apThis->Second = apArg1->Second;
	return apThis;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_MultinameHash_bool_AS3_All

// @f4 0x142070100  Scaleform/kernel/sf_hash.h:1149
namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_MultinameHash_bool_2_Key_HashFunctor_NodeRef {
struct Scaleform_HashNode_NodeRef;
struct Type1_8;
struct Scaleform_HashNode;

struct Scaleform_HashNode_NodeRef
{
	unsigned __int64 pFirst;
	Type1_8* pSecond;
};

struct Type1_8
{
	unsigned char u0;
};

struct Scaleform_HashNode
{
	char pad00[0x10];
	unsigned char Second;
};

void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_bool(Scaleform_HashNode*, unsigned __int64);

void Scaleform_HashNode_operator_assign_GFx_AS3_MultinameHash_bool_2_Key_HashFunctor_NodeRef(Scaleform_HashNode* apThis, Scaleform_HashNode_NodeRef* src)
{
	Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_bool(apThis, src->pFirst);
	Type1_8* v0 = src->pSecond;
	apThis->Second = src->pSecond->u0;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_MultinameHash_bool_2_Key_HashFunctor_NodeRef

// @f4 0x142070130
namespace ns_Scaleform_HashNode_operator_assign_Ptr_AS3_All {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);

struct Scaleform_GFx_ASStringNode {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t RefCount;
};

struct Scaleform_HashNode {
    Scaleform_GFx_ASStringNode* First;
    uint32_t Second;
};

extern "C" Scaleform_HashNode* Scaleform_HashNode_operator_assign_Ptr_AS3_All(Scaleform_HashNode* self, Scaleform_HashNode* other)
{
    Scaleform_GFx_ASStringNode* incoming = other->First;
    if (incoming != nullptr) {
        ++incoming->RefCount;
    }
    Scaleform_GFx_ASStringNode* current = self->First;
    if (current != nullptr) {
        if (--current->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(current);
        }
    }
    self->First = other->First;
    self->Second = other->Second;
    return self;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_Ptr_AS3_All

// @f4 0x142070180  Scaleform/kernel/sf_hash.h:1149
namespace ns_Scaleform_HashNode_operator_assign_Ptr_GFx_ASStringNode_ulong_AS3_ASStringNodePtrHashFunc_NodeRef {

// Scaleform::Ptr<Scaleform::GFx::ASStringNode>
struct Scaleform_Ptr_Scaleform_GFx_ASStringNode  // src: PDB 1.10.155
{
    ASStringNode* pObject; // 0x00
};

// Scaleform::HashNode<...>::NodeRef
struct NodeRef  // src: PDB 1.10.155
{
    const Scaleform_Ptr_Scaleform_GFx_ASStringNode* pFirst;  // 0x00
    const unsigned long* pSecond; // 0x08
};

// Scaleform::HashNode<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,unsigned long,Scaleform::GFx::AS3::ASStringNodePtrHashFunc>
struct Scaleform_HashNode  // src: PDB 1.10.155
{
    Scaleform_Ptr_Scaleform_GFx_ASStringNode First;    // 0x00
    unsigned long Second;   // 0x08
};

// Releases a string node when its reference count reaches zero.
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* aNode);

// Scaleform::HashNode<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,unsigned long,Scaleform::GFx::AS3::ASStringNodePtrHashFunc>::operator=  // src: PDB 1.10.155
void Scaleform_HashNode_operator_assign_Ptr_GFx_ASStringNode_ulong_AS3_ASStringNodePtrHashFunc_NodeRef(Scaleform_HashNode* aNode, const NodeRef* src)
{
    const Scaleform_Ptr_Scaleform_GFx_ASStringNode* pFirst = src->pFirst;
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
    aNode->Second = *src->pSecond;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_Ptr_GFx_ASStringNode_ulong_AS3_ASStringNodePtrHashFunc_NodeRef

// @f4 0x1420701e0
namespace ns_Scaleform_HashNode_operator_assign_GFx_ASString_AS3_All {
// A reference-counted object; the count lives at offset 0x18.
struct Scaleform_GFx_ASStringNode {
    char padding[0x18];
    int32_t RefCount;
};

// A 16-byte handle holding the object pointer and an auxiliary pointer.
struct Scaleform_HashNode {
    Scaleform_GFx_ASStringNode* First;
    void* Second;
};

// Releases a reference-counted object when its count reaches zero.
void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform_GFx_ASStringNode* object);

// Assigns one handle from another, transferring a reference.
Scaleform_HashNode* Scaleform_HashNode_operator_assign_GFx_ASString_AS3_All(Scaleform_HashNode* thisHandle, const Scaleform_HashNode* source) {
    Scaleform_GFx_ASStringNode* newObject = source->First;
    ++newObject->RefCount;

    Scaleform_GFx_ASStringNode* oldObject = thisHandle->First;
    if (--oldObject->RefCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(oldObject);
    }

    thisHandle->First = newObject;
    thisHandle->Second = source->Second;
    return thisHandle;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_ASString_AS3_All

// @f4 0x142070230  Scaleform/kernel/sf_hash.h:1149
namespace ns_Scaleform_HashNode_operator_assign_GFx_ASString_MovieImpl_StickyVarNode_ASStringHashFunctor_NodeRef {
// A reference-counted object; the count lives at +0x18.  src: reasoned name
struct Scaleform_GFx_ASStringNode
{
    uint8_t  pad000[0x18];
    uint32_t RefCount;   // +0x18
};

// The source operand pair: each member points at a wrapper holding the value.
// src: reasoned name
struct Scaleform_HashNode_NodeRef
{
    Scaleform_GFx_ASStringNode** pFirst;    // +0x00
    void**      pSecond;   // +0x08
};

// The destination object.  src: reasoned name
struct Scaleform_HashNode
{
    Scaleform_GFx_ASStringNode* First;    // +0x00
    void*      Second;   // +0x08
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform_GFx_ASStringNode* object);

// Copies the two operand references, releasing the old first reference.
// src: reasoned name
void Scaleform_HashNode_operator_assign_GFx_ASString_MovieImpl_StickyVarNode_ASStringHashFunctor_NodeRef(Scaleform_HashNode* self, const Scaleform_HashNode_NodeRef* src)
{
    Scaleform_GFx_ASStringNode* first = *src->pFirst;
    ++first->RefCount;

    Scaleform_GFx_ASStringNode* old = self->First;
    if (--old->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(old);

    self->First = first;
    self->Second = *src->pSecond;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_ASString_MovieImpl_StickyVarNode_ASStringHashFunctor_NodeRef

// @f4 0x142070280
namespace ns_Scaleform_HashNode_operator_assign_ASString_AS3_Value_ASStringHashFunctor {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void Scaleform_GFx_AS3_Value_Assign_AS3_All(void* a, void* b);

struct Scaleform_HashNode {
    void* First;
    uint8_t unk08[0x10];
};

extern "C" Scaleform_HashNode* Scaleform_HashNode_operator_assign_ASString_AS3_Value_ASStringHashFunctor(Scaleform_HashNode* self, Scaleform_HashNode* other)
{
    void* rdi = other->First;
    ++*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(rdi) + 0x18);
    void* rcx = self->First;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(rcx) + 0x18) == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(rcx);
    }
    self->First = rdi;
    Scaleform_GFx_AS3_Value_Assign_AS3_All(&self->unk08[0], &other->unk08[0]);
    return self;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_ASString_AS3_Value_ASStringHashFunctor

// @f4 0x1420702d0  Scaleform/kernel/sf_hash.h:1149
namespace ns_Scaleform_HashNode_operator_assign_ASString_Value_ASStringHashFunctor_NodeRef {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void Scaleform_GFx_AS3_Value_Assign_AS3_All(void* self, void* ptr);

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint64_t pData;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};
}
}

struct Handle {
    Scaleform::GFx::ASStringNode* ptr;
    void* unk08;
};

extern "C" void Scaleform_HashNode_operator_assign_ASString_Value_ASStringHashFunctor_NodeRef(Handle* self, Handle* src)
{
    Scaleform::GFx::ASStringNode* obj = *reinterpret_cast<Scaleform::GFx::ASStringNode**>(src->ptr);
    ++obj->refCount;
    Scaleform::GFx::ASStringNode* old = self->ptr;
    if (--old->refCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(old);
    }
    self->ptr = obj;
    void* p = src->unk08;
    Scaleform_GFx_AS3_Value_Assign_AS3_All(&self->unk08, p);
}
}   // namespace ns_Scaleform_HashNode_operator_assign_ASString_Value_ASStringHashFunctor_NodeRef

// @f4 0x142070320
namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_Abc_AS3_All {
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
    uint32_t RefCount;
};

struct Scaleform_HashNode {
    uint32_t First;
    Ref* Second;
};

extern "C" Scaleform_HashNode* Scaleform_HashNode_operator_assign_GFx_AS3_Abc_AS3_All(Scaleform_HashNode* self, Scaleform_HashNode* other)
{
    self->First = other->First;
    Ref** src = &other->Second;
    Ref** dst = &self->Second;
    if (src != dst) {
        Ref* s = *src;
        if (s != nullptr) {
            s->RefCount = (s->RefCount + 1) & 0x8fbfffff;
        }
        Ref* d = *dst;
        if (d != nullptr) {
            if ((reinterpret_cast<uintptr_t>(d) & 1) != 0) {
                *dst = reinterpret_cast<Ref*>(reinterpret_cast<uintptr_t>(d) - 1);
            } else {
                uint32_t f = d->RefCount;
                if ((f & 0x3fffff) != 0) {
                    d->RefCount = f - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(d);
                }
            }
        }
        *dst = *src;
    }
    return self;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_Abc_AS3_All

// @f4 0x1420703a0  Scaleform/kernel/sf_hash.h:1149
namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_Abc_AS3_All_2 {
struct Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits { layout::InstanceTraits_Traits* pObject; };   // the members used here
struct Scaleform_HashNode { layout::Abc_MbiInd First; char pad04[0x4]; Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits Second; };   // the members used here
struct NodeRef { const layout::Abc_MbiInd* pFirst; const Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits* pSecond; };   // the members used here
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);

void Scaleform_HashNode_operator_assign_GFx_AS3_Abc_AS3_All_2(Scaleform_HashNode* self,NodeRef* src)
{
  uint64_t value3;
  uint64_t *destination1 = (uint64_t *)(&self->Second);

  self->First.Ind = src->pFirst->Ind;
  const Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits* value2 = src->pSecond;
  if (reinterpret_cast<const uint64_t*>(value2) != destination1) {
    value3 = reinterpret_cast<uint64_t>(value2->pObject);
    if (value3 != 0) {
      *(uint32_t *)(value3 + 0x20) = *(int *)(value3 + 0x20) + 1U & 0x8fbfffff;
    }
    value3 = *destination1;
    if (value3 != 0) {
      if ((value3 & 1) != 0) {
        *destination1 = value3 - 1;
        *destination1 = reinterpret_cast<uint64_t>(value2->pObject);
        return;
      }
      if ((*(uint32_t *)(value3 + 0x20) & 0x3fffff) != 0) {
        --*(uint32_t *)(value3 + 0x20);

        // Pass the old traits object, not the address of the hash slot.
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(reinterpret_cast<void*>(value3));
      }
    }
    *destination1 = reinterpret_cast<uint64_t>(value2->pObject);
  }
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_AS3_Abc_AS3_All_2

// @f4 0x142070580  Scaleform/kernel/SF_RefCount.h:447
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_operator_assign_AS3_All(ObjectSlot* destination, ObjectSlot* source)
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

// @f4 0x1420705c0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_operator_assign_AS3_All_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328 {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328* Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_operator_assign_AS3_All_2(Object* other);
};

// Takes a reference to the new object and drops the old one.
Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328* Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328::Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_operator_assign_AS3_All_2(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (pObject)
        Scaleform_RefCountImpl_Release(pObject);
    pObject = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_operator_assign_AS3_All_2

// @f4 0x142070600  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASStringNode_operator_assign_AS3_All {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);

struct RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t RefCount;
};

extern "C" RefCounted** Scaleform_Ptr_Scaleform_GFx_ASStringNode_operator_assign(RefCounted** self, RefCounted** src)
{
    RefCounted* incoming = *src;
    if (incoming != nullptr) {
        ++incoming->RefCount;
    }
    RefCounted* current = *self;
    if (current != nullptr) {
        if (--current->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(current);
        }
    }
    *self = *src;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASStringNode_operator_assign_AS3_All

// @f4 0x142070650  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASStringNode_operator_assign_AS3_All_2 {
// src: reasoned name from the reference count and release path.
struct Scaleform_GFx_ASStringNode {
    uintptr_t pData;
    uintptr_t pManager;
    uintptr_t opaqueWord2;
    uint32_t RefCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform_GFx_ASStringNode* target);

// src: reasoned name from the stored pointer and its ownership behavior.
struct IntrusiveRefPtr {
    Scaleform_GFx_ASStringNode* target;

    IntrusiveRefPtr& Assign(Scaleform_GFx_ASStringNode* replacement);
};

// src: reasoned name from replacing the stored reference.
IntrusiveRefPtr& IntrusiveRefPtr::Assign(Scaleform_GFx_ASStringNode* psrc)
{
    if (psrc) {
        ++psrc->RefCount;
    }

    Scaleform_GFx_ASStringNode* previous = target;
    if (previous && --previous->RefCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);
    }

    target = psrc;
    return *this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASStringNode_operator_assign_AS3_All_2

// @f4 0x1420706a0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexFill_operator_assign_AS3_All {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_Render_ComplexFill {
    Object* pObject;

    Scaleform_Ptr_Scaleform_Render_ComplexFill* Scaleform_Ptr_Scaleform_Render_ComplexFill_operator_assign_AS3_All(Object* other);
};

// Releases the current object and takes the new one.
Scaleform_Ptr_Scaleform_Render_ComplexFill* Scaleform_Ptr_Scaleform_Render_ComplexFill::Scaleform_Ptr_Scaleform_Render_ComplexFill_operator_assign_AS3_All(Object* src)
{
    if (pObject)
        Scaleform_RefCountImpl_Release(pObject);
    pObject = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexFill_operator_assign_AS3_All

// @f4 0x1420706e0  Scaleform/kernel/SF_RefCount.h:447
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_ComplexFill_operator_assign_AS3_All_2(ObjectSlot* destination, ObjectSlot* source)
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

// @f4 0x142070720  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign {
struct Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign_Object;

struct Scaleform_Ptr_Scaleform_Render_DashArray {
    Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign_Object* pObject;
};

void Scaleform_RefCountImpl_AddRef(Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign_Object* object);
void Scaleform_RefCountImpl_Release(Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign_Object* object);

// Smart pointer assignment: takes a reference on the other's object, releases the current one and copies the pointer.
Scaleform_Ptr_Scaleform_Render_DashArray* Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign(Scaleform_Ptr_Scaleform_Render_DashArray* pointer, const Scaleform_Ptr_Scaleform_Render_DashArray* src)
{
    if (src->pObject) {
        Scaleform_RefCountImpl_AddRef(src->pObject);
    }
    if (pointer->pObject) {
        Scaleform_RefCountImpl_Release(pointer->pObject);
    }
    pointer->pObject = src->pObject;
    return pointer;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DashArray_operator_assign

// @f4 0x142070760  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_ImageDesc_operator_assign_AS3_All {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_Render_Text_ImageDesc {
    Object* pObject;

    Scaleform_Ptr_Scaleform_Render_Text_ImageDesc* Scaleform_Ptr_Scaleform_Render_Text_ImageDesc_operator_assign_AS3_All(Object* other);
};

// Releases the current object and takes the new one.
Scaleform_Ptr_Scaleform_Render_Text_ImageDesc* Scaleform_Ptr_Scaleform_Render_Text_ImageDesc::Scaleform_Ptr_Scaleform_Render_Text_ImageDesc_operator_assign_AS3_All(Object* src)
{
    if (pObject)
        Scaleform_RefCountNTSImpl_Release(pObject);
    pObject = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_ImageDesc_operator_assign_AS3_All

// @f4 0x1420707a0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_Allocator_operator_assign {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_Render_Text_Allocator {
    Object* pObject;

    Scaleform_Ptr_Scaleform_Render_Text_Allocator* Scaleform_Ptr_Scaleform_Render_Text_Allocator_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
Scaleform_Ptr_Scaleform_Render_Text_Allocator* Scaleform_Ptr_Scaleform_Render_Text_Allocator::Scaleform_Ptr_Scaleform_Render_Text_Allocator_operator_assign(Object* src)
{
    if (pObject)
        Scaleform_RefCountNTSImpl_Release(pObject);
    pObject = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_Allocator_operator_assign

// @f4 0x1420707e0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObjContainer_operator_assign {

struct Scaleform_Ptr_Scaleform_GFx_DisplayObjContainer
{
    RefCounted* pObject;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Scaleform_Ptr_Scaleform_GFx_DisplayObjContainer* Scaleform_Ptr_Scaleform_GFx_DisplayObjContainer_operator_assign(Scaleform_Ptr_Scaleform_GFx_DisplayObjContainer* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->pObject;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->pObject = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObjContainer_operator_assign

// @f4 0x142070830  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_AS3_All {
struct Scaleform_RefCountNTSImpl
{
    uint64_t unk00;
    uint32_t RefCount; // 0x08
};

void Scaleform_RefCountNTSImpl_Release(Scaleform_RefCountNTSImpl* object); // releases a reference

// A counted pointer.
struct Ptr
{
    Ptr& Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_AS3_All(const Ptr& other);

    Scaleform_RefCountNTSImpl* object;
};

// Assignment: takes a reference to the other object and releases the current one.
Ptr& Ptr::Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_AS3_All(const Ptr& src)
{
    if (src.object)
    {
        ++src.object->RefCount;
    }
    if (object)
    {
        Scaleform_RefCountNTSImpl_Release(object);
    }
    object = src.object;
    return *this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_AS3_All

// @f4 0x142070870  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_AS3_All_2 {

struct Scaleform_Ptr_Scaleform_GFx_DisplayObject
{
    RefCounted* pObject;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Scaleform_Ptr_Scaleform_GFx_DisplayObject* Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_AS3_All_2(Scaleform_Ptr_Scaleform_GFx_DisplayObject* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->pObject;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->pObject = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_AS3_All_2

// @f4 0x1420708c0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObjectBase_operator_assign {

struct Scaleform_Ptr_Scaleform_GFx_DisplayObjectBase
{
    RefCounted* pObject;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Scaleform_Ptr_Scaleform_GFx_DisplayObjectBase* Scaleform_Ptr_Scaleform_GFx_DisplayObjectBase_operator_assign(Scaleform_Ptr_Scaleform_GFx_DisplayObjectBase* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->pObject;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->pObject = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObjectBase_operator_assign

// @f4 0x142070910  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawingContext_operator_assign_AS3_All {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_DrawingContext {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_DrawingContext* Scaleform_Ptr_Scaleform_GFx_DrawingContext_operator_assign_AS3_All(Object* other);
};

// Releases the current object and takes the new one.
Scaleform_Ptr_Scaleform_GFx_DrawingContext* Scaleform_Ptr_Scaleform_GFx_DrawingContext::Scaleform_Ptr_Scaleform_GFx_DrawingContext_operator_assign_AS3_All(Object* src)
{
    if (pObject)
        Scaleform_RefCountNTSImpl_Release(pObject);
    pObject = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawingContext_operator_assign_AS3_All

// @f4 0x142070950  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_File_operator_assign_AS3_All {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_File {
    Object* pObject;

    Scaleform_Ptr_Scaleform_File* Scaleform_Ptr_Scaleform_File_operator_assign_AS3_All(Object* other);
};

// Releases the current object and takes the new one.
Scaleform_Ptr_Scaleform_File* Scaleform_Ptr_Scaleform_File::Scaleform_Ptr_Scaleform_File_operator_assign_AS3_All(Object* src)
{
    if (pObject)
        Scaleform_RefCountImpl_Release(pObject);
    pObject = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_File_operator_assign_AS3_All

// @f4 0x142070990  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_FunctionHandler_operator_assign {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_FunctionHandler {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_FunctionHandler* Scaleform_Ptr_Scaleform_GFx_FunctionHandler_operator_assign(Object* other);
};

// Takes a reference to the new object and drops the old one.
Scaleform_Ptr_Scaleform_GFx_FunctionHandler* Scaleform_Ptr_Scaleform_GFx_FunctionHandler::Scaleform_Ptr_Scaleform_GFx_FunctionHandler_operator_assign(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (pObject)
        Scaleform_RefCountImpl_Release(pObject);
    pObject = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FunctionHandler_operator_assign

// @f4 0x1420709d0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_Image_operator_assign_AS3_All {
struct RefCountVImpl {
    virtual void Unk00();
    virtual void AddRef();
    virtual void Release();
};

struct Scaleform_Ptr_Scaleform_Render_Image {
    RefCountVImpl* pObject;
};

extern "C" Scaleform_Ptr_Scaleform_Render_Image* Scaleform_Ptr_Scaleform_Render_Image_operator_assign_AS3_All(Scaleform_Ptr_Scaleform_Render_Image* self, RefCountVImpl* src)
{
    RefCountVImpl* old = self->pObject;
    if (old != nullptr) {
        old->Release();
    }
    self->pObject = src;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Image_operator_assign_AS3_All

// @f4 0x142070a10  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_Image_operator_assign_AS3_All_2 {
struct Scaleform_Ptr_Scaleform_Render_Image {
    void* pObject;
};

extern "C" Scaleform_Ptr_Scaleform_Render_Image* Scaleform_Ptr_Scaleform_Render_Image_operator_assign_AS3_All_2(Scaleform_Ptr_Scaleform_Render_Image* self, Scaleform_Ptr_Scaleform_Render_Image* src)
{
    void* p = src->pObject;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vt[1])(p);
    }
    void* q = self->pObject;
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        reinterpret_cast<void(*)(void*)>(vt[2])(q);
    }
    self->pObject = src->pObject;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Image_operator_assign_AS3_All_2

// @f4 0x142070a50  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_Image_operator_assign_AS3_All_3 {
struct RefCountVImpl
{
    virtual void unknown000();
    virtual void AddRef();
    virtual void Release();
};

struct Scaleform_Ptr_Scaleform_Render_Image
{
    RefCountVImpl* pObject;
};

Scaleform_Ptr_Scaleform_Render_Image* Scaleform_Ptr_Scaleform_Render_Image_operator_assign_AS3_All_3(Scaleform_Ptr_Scaleform_Render_Image* slot, RefCountVImpl* psrc)
{
    if (psrc)
        psrc->AddRef();
    RefCountVImpl* previous = slot->pObject;
    if (previous)
        previous->Release();
    slot->pObject = psrc;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Image_operator_assign_AS3_All_3

// @f4 0x142070a90  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageResource_operator_assign_AS3_All {
struct Object;
void Scaleform_GFx_Resource_AddRef(Object* object);
void Scaleform_GFx_Resource_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_ImageResource {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_ImageResource* Scaleform_Ptr_Scaleform_GFx_ImageResource_operator_assign_AS3_All(Object* other);
};

// Takes a reference to the new object and drops the old one.
Scaleform_Ptr_Scaleform_GFx_ImageResource* Scaleform_Ptr_Scaleform_GFx_ImageResource::Scaleform_Ptr_Scaleform_GFx_ImageResource_operator_assign_AS3_All(Object* psrc)
{
    if (psrc)
        Scaleform_GFx_Resource_AddRef(psrc);
    if (pObject)
        Scaleform_GFx_Resource_Release(pObject);
    pObject = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageResource_operator_assign_AS3_All

// @f4 0x142070ad0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_InteractiveObject {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_InteractiveObject* Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All(Object* other);
};

// Releases the current object and takes the new one.
Scaleform_Ptr_Scaleform_GFx_InteractiveObject* Scaleform_Ptr_Scaleform_GFx_InteractiveObject::Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All(Object* src)
{
    if (pObject)
        Scaleform_RefCountNTSImpl_Release(pObject);
    pObject = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All

// @f4 0x142070b10  Scaleform/kernel/SF_RefCount.h:447
extern "C" void Scaleform_RefCountNTSImpl_Release(void* self);


extern "C" RefCounted* Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All_2(RefCounted** self, RefCounted** other)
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

// @f4 0x142070b50  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All_3 {

struct Scaleform_Ptr_Scaleform_GFx_InteractiveObject
{
    RefCounted* pObject;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Scaleform_Ptr_Scaleform_GFx_InteractiveObject* Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All_3(Scaleform_Ptr_Scaleform_GFx_InteractiveObject* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->pObject;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->pObject = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All_3

// @f4 0x142070ba0  Scaleform/kernel/SF_RefCount.h:447
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Log_operator_assign_AS3_All(ObjectSlot* destination, ObjectSlot* source)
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

// @f4 0x142070be0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_AS3_All {
struct Object;
void Scaleform_GFx_Resource_Release(Object* object);

// An owning pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_MovieDefImpl {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_MovieDefImpl* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_AS3_All(Object* other);
};

// Releases the current object and takes the new one.
Scaleform_Ptr_Scaleform_GFx_MovieDefImpl* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl::Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_AS3_All(Object* src)
{
    if (pObject)
        Scaleform_GFx_Resource_Release(pObject);
    pObject = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_AS3_All

// @f4 0x142070c20  Scaleform/kernel/SF_RefCount.h:447
void Scaleform_GFx_Resource_AddRef(void* object);
void Scaleform_GFx_Resource_Release(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_AS3_All_2(ObjectSlot* destination, ObjectSlot* source)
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

// @f4 0x142070c60  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_AS3_All_3 {
struct Object;
void Scaleform_GFx_Resource_AddRef(Object* object);
void Scaleform_GFx_Resource_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_MovieDefImpl {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_MovieDefImpl* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_AS3_All_3(Object* other);
};

// Takes a reference to the new object and drops the old one.
Scaleform_Ptr_Scaleform_GFx_MovieDefImpl* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl::Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_AS3_All_3(Object* psrc)
{
    if (psrc)
        Scaleform_GFx_Resource_AddRef(psrc);
    if (pObject)
        Scaleform_GFx_Resource_Release(pObject);
    pObject = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_operator_assign_AS3_All_3

// @f4 0x142070ca0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_MoviePreloadTask_operator_assign {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_MoviePreloadTask {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_MoviePreloadTask* Scaleform_Ptr_Scaleform_GFx_MoviePreloadTask_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
Scaleform_Ptr_Scaleform_GFx_MoviePreloadTask* Scaleform_Ptr_Scaleform_GFx_MoviePreloadTask::Scaleform_Ptr_Scaleform_GFx_MoviePreloadTask_operator_assign(Object* src)
{
    if (pObject)
        Scaleform_RefCountImpl_Release(pObject);
    pObject = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MoviePreloadTask_operator_assign

// @f4 0x142070ce0  Scaleform/kernel/SF_RefCount.h:447
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_operator_assign_AS3_All(ObjectSlot* destination, ObjectSlot* source)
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

// @f4 0x142070d20  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_operator_assign_AS3_All_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC* Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_operator_assign_AS3_All_2(Object* other);
};

// Takes a reference to the new object and drops the old one.
Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC* Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC::Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_operator_assign_AS3_All_2(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (pObject)
        Scaleform_RefCountImpl_Release(pObject);
    pObject = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_operator_assign_AS3_All_2

// @f4 0x142070d60  Scaleform/kernel/SF_RefCount.h:447
void Scaleform_GFx_Resource_AddRef(void* object);
void Scaleform_GFx_Resource_Release(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_Resource_operator_assign_AS3_All(ObjectSlot* destination, ObjectSlot* source)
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

// @f4 0x142070da0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_operator_assign_AS3_All {
struct MeshProvider_RCImpl
{
    virtual void Dummy0();
    virtual void AddRef();
    virtual void Release();
};

struct Obj
{
    char pad[0x10];
    MeshProvider_RCImpl intf;
};

struct Ptr
{
    Obj* pObject;

    Ptr* Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_operator_assign_AS3_All(Ptr* other);
};

Ptr* Ptr::Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_operator_assign_AS3_All(Ptr* src)
{
    if (src->pObject)
        src->pObject->intf.AddRef();
    if (pObject)
        pObject->intf.Release();
    pObject = src->pObject;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_operator_assign_AS3_All

// @f4 0x142070df0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_operator_assign_AS3_All_2 {
// The managed object's vtable sits at +0x10; slot 1 adds a reference and
// slot 2 releases one. The holder keeps a single pointer at offset 0.
struct RefCountedPrimary {
    virtual void primary() {}
    unsigned long long refCount;
};

struct MeshProvider_RCImpl {
    virtual void query() = 0;
    virtual void addRef() = 0;
    virtual void Release() = 0;
};

struct RefCountedObject : RefCountedPrimary, MeshProvider_RCImpl {};

struct RefCountedHandle {
    RefCountedObject* object;
};

// Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_operator_assign_AS3_All_2: reference-counted pointer assignment.
RefCountedHandle& Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_operator_assign_AS3_All_2(RefCountedHandle* self, RefCountedObject* psrc) {
    if (psrc)
        psrc->addRef();
    if (self->object)
        self->object->Release();
    self->object = psrc;
    return *self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_operator_assign_AS3_All_2

// @f4 0x142070e40  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_Sprite_operator_assign_AS3_All {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_Sprite {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_Sprite* Scaleform_Ptr_Scaleform_GFx_Sprite_operator_assign_AS3_All(Object* other);
};

// Releases the current object and takes the new one.
Scaleform_Ptr_Scaleform_GFx_Sprite* Scaleform_Ptr_Scaleform_GFx_Sprite::Scaleform_Ptr_Scaleform_GFx_Sprite_operator_assign_AS3_All(Object* src)
{
    if (pObject)
        Scaleform_RefCountNTSImpl_Release(pObject);
    pObject = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Sprite_operator_assign_AS3_All

// @f4 0x142070e80  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_Sprite_operator_assign_AS3_All_2 {

struct Scaleform_Ptr_Scaleform_GFx_Sprite
{
    RefCounted* pObject;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Scaleform_Ptr_Scaleform_GFx_Sprite* Scaleform_Ptr_Scaleform_GFx_Sprite_operator_assign_AS3_All_2(Scaleform_Ptr_Scaleform_GFx_Sprite* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->pObject;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->pObject = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Sprite_operator_assign_AS3_All_2

// @f4 0x142070ed0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_Stage_operator_assign_AS3_All {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_AS3_Stage {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_AS3_Stage* Scaleform_Ptr_Scaleform_GFx_AS3_Stage_operator_assign_AS3_All(Object* other);
};

// Releases the current object and takes the new one.
Scaleform_Ptr_Scaleform_GFx_AS3_Stage* Scaleform_Ptr_Scaleform_GFx_AS3_Stage::Scaleform_Ptr_Scaleform_GFx_AS3_Stage_operator_assign_AS3_All(Object* src)
{
    if (pObject)
        Scaleform_RefCountNTSImpl_Release(pObject);
    pObject = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_Stage_operator_assign_AS3_All

// @f4 0x142070f10  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_Stage_operator_assign_AS3_All_2 {

struct Scaleform_Ptr_Scaleform_GFx_AS3_Stage
{
    RefCounted* pObject;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Scaleform_Ptr_Scaleform_GFx_AS3_Stage* Scaleform_Ptr_Scaleform_GFx_AS3_Stage_operator_assign_AS3_All_2(Scaleform_Ptr_Scaleform_GFx_AS3_Stage* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->pObject;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->pObject = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_Stage_operator_assign_AS3_All_2

// @f4 0x142070f60  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_TreeContainer_operator_assign_AS3_All {
extern "C" void Scaleform_Render_ContextImpl_Entry_destroyHelper(void* self);

struct RefCounted {
    uint64_t unk00;
    uint64_t refCount;
};

struct Scaleform_Ptr_Scaleform_Render_TreeContainer {
    RefCounted* pObject;
};

extern "C" Scaleform_Ptr_Scaleform_Render_TreeContainer* Scaleform_Ptr_Scaleform_Render_TreeContainer_operator_assign_AS3_All(Scaleform_Ptr_Scaleform_Render_TreeContainer* self, Scaleform_Ptr_Scaleform_Render_TreeContainer* src)
{
    RefCounted* incoming = src->pObject;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted* current = self->pObject;
    if (current != nullptr) {
        if (--current->refCount == 0) {
            Scaleform_Render_ContextImpl_Entry_destroyHelper(current);
        }
    }
    self->pObject = src->pObject;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TreeContainer_operator_assign_AS3_All

// @f4 0x142070fb0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All {
namespace Scaleform {
namespace Render {
struct TreeNode {
    uint8_t base[8];
    int64_t refCount;
};
}
}

struct Scaleform_Ptr_Scaleform_Render_TreeNode {
    Scaleform::Render::TreeNode* pObject;
};

void Scaleform_Render_ContextImpl_Entry_destroyHelper(Scaleform::Render::TreeNode* object);

// Assigns a new object to the pointer, releasing the previous one and freeing it when its count reaches zero.
Scaleform_Ptr_Scaleform_Render_TreeNode* Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All(Scaleform_Ptr_Scaleform_Render_TreeNode* pointer, Scaleform::Render::TreeNode* src)
{
    Scaleform::Render::TreeNode* previous = pointer->pObject;
    if (previous && --previous->refCount == 0) {
        Scaleform_Render_ContextImpl_Entry_destroyHelper(previous);
    }
    pointer->pObject = src;
    return pointer;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All

// @f4 0x142071000  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All_2 {
extern "C" void Scaleform_Render_ContextImpl_Entry_destroyHelper(void* self);

struct RefCounted {
    uint64_t unk00;
    uint64_t refCount;
};

struct Scaleform_Ptr_Scaleform_Render_TreeNode {
    RefCounted* pObject;
};

extern "C" Scaleform_Ptr_Scaleform_Render_TreeNode* Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All_2(Scaleform_Ptr_Scaleform_Render_TreeNode* self, Scaleform_Ptr_Scaleform_Render_TreeNode* src)
{
    RefCounted* incoming = src->pObject;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted* current = self->pObject;
    if (current != nullptr) {
        if (--current->refCount == 0) {
            Scaleform_Render_ContextImpl_Entry_destroyHelper(current);
        }
    }
    self->pObject = src->pObject;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All_2

// @f4 0x142071050  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All_3 {
namespace Scaleform {
namespace Render {
struct TreeNode
{
    uint8_t unknown000[8];
    int64_t refCount;
};
}
}

struct Scaleform_Ptr_Scaleform_Render_TreeNode
{
    Scaleform::Render::TreeNode* pObject;
};

void Scaleform_Render_ContextImpl_Entry_destroyHelper(Scaleform::Render::TreeNode* object);

Scaleform_Ptr_Scaleform_Render_TreeNode* Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All_3(Scaleform_Ptr_Scaleform_Render_TreeNode* holder, Scaleform::Render::TreeNode* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    Scaleform::Render::TreeNode* previous = holder->pObject;
    if (previous != NULL && --previous->refCount == 0)
    {
        Scaleform_Render_ContextImpl_Entry_destroyHelper(previous);
        holder->pObject = psrc;
        return holder;
    }

    holder->pObject = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_AS3_All_3

// @f4 0x1420710a0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_WeakPtrProxy_operator_assign_AS3_All {
struct MemoryHeap {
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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Scaleform_WeakPtrProxy {
    int32_t RefCount;
};

struct Scaleform_Ptr_Scaleform_WeakPtrProxy {
    Scaleform_WeakPtrProxy* pObject;
    Scaleform_Ptr_Scaleform_WeakPtrProxy* Scaleform_Ptr_Scaleform_WeakPtrProxy_operator_assign(Scaleform_WeakPtrProxy* newPtr);
};

Scaleform_Ptr_Scaleform_WeakPtrProxy* Scaleform_Ptr_Scaleform_WeakPtrProxy::Scaleform_Ptr_Scaleform_WeakPtrProxy_operator_assign(Scaleform_WeakPtrProxy* src) {
    Scaleform_WeakPtrProxy* old = pObject;
    if (old && --old->RefCount == 0) {
        Scaleform_Memory_pGlobalHeap->Free(old);
    }
    pObject = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_WeakPtrProxy_operator_assign_AS3_All

// @f4 0x142071120  Scaleform/gfx/as3/abc/as3_abc_type.h:193
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Instances_fl_Namespace_AS3_All {
struct RefCounted
{
    uint8_t unknown000[0x20];
    uint32_t RefCount;
};

struct Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace
{
    RefCounted* pObject;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted* ref);

Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace* Scaleform_GFx_AS3_SPtr_operator_assign_Instances_fl_Namespace_AS3_All(Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace* object, Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace* other)
{
    if (other == object)
        return object;

    RefCounted* added = other->pObject;
    if (added != NULL)
        added->RefCount = (added->RefCount + 1) & 0x8fbfffff;

    RefCounted* removed = object->pObject;
    if (removed != NULL)
    {
        if (((uintptr_t)removed & 1) != 0)
        {
            object->pObject = (RefCounted*)((uintptr_t)removed - 1);
        }
        else if ((removed->RefCount & 0x3fffff) != 0)
        {
            removed->RefCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(removed);
        }
    }

    object->pObject = other->pObject;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Instances_fl_Namespace_AS3_All

// @f4 0x1420711a0  Scaleform/gfx/as3/abc/as3_abc_type.h:193
// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_ClassTraits(CountedHandle* destination, const CountedHandle* source) {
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

// @f4 0x142071220  Scaleform/gfx/as3/abc/as3_abc_type.h:201
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_fl_Array_Pickable {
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

SPtr<Instances::fl::Array>* Scaleform_GFx_AS3_SPtr_operator_assign_Array(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_fl_Array_Pickable

// @f4 0x1420712a0  Scaleform/gfx/as3/abc/as3_abc_type.h:201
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

// @f4 0x142071300  Scaleform/gfx/as3/abc/as3_abc_type.h:197
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_DisplayObject_operator_assign {
struct Scaleform_GFx_AS3_SPtr_Scaleform_GFx_DisplayObject { layout::DisplayObject* pObject; };   // the members used here

void Scaleform_RefCountNTSImpl_Release(void *value);

void *Scaleform_GFx_AS3_SPtr_Scaleform_GFx_DisplayObject_operator_assign(Scaleform_GFx_AS3_SPtr_Scaleform_GFx_DisplayObject* object, layout::DisplayObject* input) {
  if (input == object->pObject) {
    return object;
  }
  if (input) {
    ++input->RefCount;
  }
  void *old = object->pObject;
  if (old) {
    uintptr_t address = reinterpret_cast<uintptr_t>(old);
    if (address & 1) {
      object->pObject = reinterpret_cast<layout::DisplayObject*>(reinterpret_cast<void *>(address - 1));
    } else {
      Scaleform_RefCountNTSImpl_Release(old);
    }
  }
  object->pObject = input;
  return object;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_DisplayObject_operator_assign

// @f4 0x142071360  Scaleform/gfx/as3/abc/as3_abc_type.h:193
// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_DisplayObject(CountedHandle* destination, const CountedHandle* source) {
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

// @f4 0x1420713e0  Scaleform/gfx/as3/abc/as3_abc_type.h:193
// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_Function(CountedHandle* destination, const CountedHandle* source) {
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

// @f4 0x142071450  Scaleform/gfx/as3/abc/as3_abc_type.h:193
// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_operator_assign_AS3_All(CountedHandle* destination, const CountedHandle* source) {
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

// @f4 0x1420714d0  Scaleform/gfx/as3/abc/as3_abc_type.h:201
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_operator_assign_Pickable {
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

SPtr<Instances::fl::Array>* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_operator_assign_Pickable(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_operator_assign_Pickable

// @f4 0x142071530  Scaleform/gfx/as3/abc/as3_abc_type.h:193
// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_GlobalObjectScript(CountedHandle* destination, const CountedHandle* source) {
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

// @f4 0x1420715b0  Scaleform/gfx/as3/abc/as3_abc_type.h:193
// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_Instances_fl_Namespace_AS3_All_2(CountedHandle* destination, const CountedHandle* source) {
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

// @f4 0x142071630  Scaleform/gfx/as3/abc/as3_abc_type.h:201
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

// @f4 0x1420716a0  Scaleform/gfx/as3/abc/as3_abc_type.h:201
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

// @f4 0x142071720  Scaleform/gfx/as3/abc/as3_abc_type.h:193
// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_InstanceTraits(CountedHandle* destination, const CountedHandle* source) {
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

// @f4 0x142071790  Scaleform/gfx/as3/abc/as3_abc_type.h:201
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_InstanceTraits_Traits_Pickable {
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

SPtr<Instances::fl::Array>* Scaleform_GFx_AS3_SPtr_operator_assign_InstanceTraits_Traits_Pickable(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_InstanceTraits_Traits_Pickable

// @f4 0x142071810  Scaleform/gfx/as3/abc/as3_abc_type.h:193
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

// @f4 0x142071890  Scaleform/gfx/as3/abc/as3_abc_type.h:201
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_fl_XML_Pickable {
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

SPtr<Instances::fl::Array>* Scaleform_GFx_AS3_SPtr_operator_assign_XML_Pickable(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_fl_XML_Pickable

// @f4 0x1420718f0  Scaleform/gfx/as3/abc/as3_abc_type.h:201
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

// @f4 0x142071950  Scaleform/kernel/SF_RefCount.h:692
namespace ns_Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_operator_assign {
struct MemoryHeap {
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

struct Scaleform_WeakPtrProxy {
    int32_t RefCount;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
Scaleform_WeakPtrProxy* Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(const char* text);

struct Scaleform_WeakPtr_Scaleform_GFx_DisplayObject {
    Scaleform_WeakPtrProxy* pProxy;
    void Assign(const char* text);
};

void Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_operator_assign(Scaleform_WeakPtr_Scaleform_GFx_DisplayObject* self, const char* ptr) {
    if (ptr) {
        Scaleform_WeakPtrProxy* fresh = Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(ptr);
        Scaleform_WeakPtrProxy* old = self->pProxy;
        if (old && --old->RefCount == 0) Scaleform_Memory_pGlobalHeap->Free(old);
        self->pProxy = fresh;
    } else {
        Scaleform_WeakPtrProxy* old = self->pProxy;
        if (old && --old->RefCount == 0) Scaleform_Memory_pGlobalHeap->Free(old);
        self->pProxy = 0;
    }
}
}   // namespace ns_Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_operator_assign

// @f4 0x1420719c0  Scaleform/kernel/SF_RefCount.h:692
namespace ns_Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All {
// Shared string data with a plain (single-threaded) reference count.
struct Scaleform_WeakPtrProxy
{
    int RefCount;
};

// Heap that owns shared strings; slot 12 frees one.
class MemoryHeap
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
    virtual void Free(Scaleform_WeakPtrProxy* string);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

Scaleform_WeakPtrProxy* Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(const char* text);

// Releases one reference, freeing the data on the last.
inline void ReleaseString(Scaleform_WeakPtrProxy* string)
{
    if (string && --string->RefCount == 0)
        Scaleform_Memory_pGlobalHeap->Free(string);
}

// Reference to shared string data.
struct Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject
{
    Scaleform_WeakPtrProxy* pProxy;

    void Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All(const char* text);
};

// Points the reference at the shared copy of text, or clears it when text is null.
void Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject::Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All(const char* ptr)
{
    if (ptr)
    {
        Scaleform_WeakPtrProxy* newData = Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(ptr);
        ReleaseString(pProxy);
        pProxy = newData;
    }
    else
    {
        ReleaseString(pProxy);
        pProxy = 0;
    }
}
}   // namespace ns_Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_operator_assign_AS3_All

// @f4 0x142071a30  Scaleform/gfx/GFx_ASString.h:453
namespace ns_Scaleform_GFx_ASString_operator_assign_AS3_All {
// Releases the reference-counted object.  src: reasoned name
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* aObject);

// The reference-counted object.  src: reasoned name
namespace Scaleform {
namespace GFx {
struct ASStringNode
{
    char pad000[0x18];
    int RefCount;  // 0x18
};
}
}

// Replaces the slot's reference with the source's.
// src: reasoned name
void Scaleform_GFx_ASString_operator_assign_AS3_All(Scaleform::GFx::ASStringNode** slot, Scaleform::GFx::ASStringNode** src)
{
    Scaleform::GFx::ASStringNode* obj = *src;
    obj->RefCount++;
    Scaleform::GFx::ASStringNode* old = *slot;
    if (--old->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(old);
    *slot = obj;
}
}   // namespace ns_Scaleform_GFx_ASString_operator_assign_AS3_All

// @f4 0x142071a70  Scaleform/gfx/as3/as3_movieroot.h:1057
namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_operator_assign {

struct Inner {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t RefCount;
};

struct Scaleform_GFx_AS3_MovieRoot_ActionEntry {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t Type;
    uint32_t unk0c;
    RefCounted* pCharacter;
    Inner* pAS3Obj;
    uint32_t mEventId_Id;
    uint32_t mEventId_WcharCode;
    uint32_t mEventId_KeyCode;
    uint8_t unk2c;
    uint8_t unk2d;
    uint8_t unk2e;
    uint8_t unk2f;
    uint8_t mEventId_RollOverCnt;
    uint8_t unk31;
    uint8_t mEventId_KeysState;
    uint8_t mEventId_MouseWheelDelta;
    uint8_t unk34[0x24];
    uint64_t CFunction;
    RefCounted* pNLoadInitCL;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Inner*);
void Scaleform_RefCountImpl_AddRef(RefCounted*);
void Scaleform_RefCountImpl_Release(RefCounted*);

Scaleform_GFx_AS3_MovieRoot_ActionEntry* Scaleform_GFx_AS3_MovieRoot_ActionEntry_operator_assign(Scaleform_GFx_AS3_MovieRoot_ActionEntry* dest, Scaleform_GFx_AS3_MovieRoot_ActionEntry* src)
{
    dest->Type = src->Type;

    RefCounted* srcRef = src->pCharacter;
    if (srcRef != 0)
        ++srcRef->refCount;

    RefCounted* oldRef = dest->pCharacter;
    if (oldRef != 0)
        Scaleform_RefCountNTSImpl_Release(oldRef);

    dest->pCharacter = src->pCharacter;

    Inner** srcInner = &src->pAS3Obj;
    Inner** destInner = &dest->pAS3Obj;
    if (srcInner != destInner)
    {
        Inner* srcObj = *srcInner;
        if (srcObj != 0)
        {
            uint32_t flags = srcObj->RefCount;
            ++flags;
            flags &= 0x8fbfffff;
            srcObj->RefCount = flags;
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
                uint32_t flags = oldInner->RefCount;
                if ((flags & 0x3fffff) != 0)
                {
                    --flags;
                    oldInner->RefCount = flags;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(oldInner);
                }
            }
        }
        *destInner = *srcInner;
    }

    dest->mEventId_Id = src->mEventId_Id;
    dest->mEventId_WcharCode = src->mEventId_WcharCode;
    dest->mEventId_KeyCode = src->mEventId_KeyCode;
    dest->unk2c = src->unk2c;
    dest->mEventId_RollOverCnt = src->mEventId_RollOverCnt;
    dest->unk31 = src->unk31;
    dest->mEventId_KeysState = src->mEventId_KeysState;
    dest->mEventId_MouseWheelDelta = src->mEventId_MouseWheelDelta;
    dest->CFunction = src->CFunction;

    RefCounted* srcRef2 = src->pNLoadInitCL;
    if (srcRef2 != 0)
        Scaleform_RefCountImpl_AddRef(srcRef2);

    RefCounted* oldRef2 = dest->pNLoadInitCL;
    if (oldRef2 != 0)
        Scaleform_RefCountImpl_Release(oldRef2);

    dest->pNLoadInitCL = src->pNLoadInitCL;
    return dest;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_operator_assign

// @f4 0x142071b80  Scaleform/gfx/as3/as3_vm.cpp:1483
uint64_t Scaleform_GFx_AS3_SPtr_operator_assign_Instances_fl_Namespace_AS3_All_2(uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_Value_Assign_AS3_All(uint64_t, uint64_t);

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
    Scaleform_GFx_AS3_SPtr_operator_assign_Instances_fl_Namespace_AS3_All_2((arg1 + 0x58), (arg2 + 0x58));
    const uint64_t value25 = *reinterpret_cast<const uint64_t*>(arg2 + 0x60);
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = value25;
    Scaleform_GFx_AS3_Value_Assign_AS3_All(arg1 + 0x68, arg2 + 0x68);
    return arg1;
}

// @f4 0x142071c30
namespace ns_Scaleform_GFx_AS3_Object_DynAttrsKey_operator_assign {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);

struct Scaleform_GFx_AS3_Object_DynAttrsKey {
    uint32_t Flags;
    uint32_t unk04;
    void* Name;
};

extern "C" Scaleform_GFx_AS3_Object_DynAttrsKey* Scaleform_GFx_AS3_Object_DynAttrsKey_operator_assign(Scaleform_GFx_AS3_Object_DynAttrsKey* self, Scaleform_GFx_AS3_Object_DynAttrsKey* other)
{
    self->Flags = other->Flags;
    void* ref = other->Name;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(ref) + 0x18) += 1;
    void* old = self->Name;
    if (--*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(old) + 0x18) == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(old);
    }
    self->Name = ref;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Object_DynAttrsKey_operator_assign

// @f4 0x142071cd0
namespace ns_Scaleform_Render_FillStyleType_operator_assign {
extern "C" void Scaleform_RefCountImpl_AddRef(void* ptr);
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);

struct Scaleform_Render_FillStyleType {
    uint32_t Color;
    uint32_t unk04;
    void* pFill;
};

extern "C" Scaleform_Render_FillStyleType* Scaleform_Render_FillStyleType_operator_assign(Scaleform_Render_FillStyleType* self, Scaleform_Render_FillStyleType* other)
{
    self->Color = other->Color;
    if (other->pFill != nullptr) {
        Scaleform_RefCountImpl_AddRef(other->pFill);
    }
    if (self->pFill != nullptr) {
        Scaleform_RefCountImpl_Release(self->pFill);
    }
    self->pFill = other->pFill;
    return self;
}
}   // namespace ns_Scaleform_Render_FillStyleType_operator_assign

// @f4 0x142071d30
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_ClassTraits {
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

struct Scaleform_GFx_AS3_MultinameHash_Key {
    Ref* Name;
    Ref* pNs;
};

extern "C" Scaleform_GFx_AS3_MultinameHash_Key* Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_ClassTraits(Scaleform_GFx_AS3_MultinameHash_Key* self, Scaleform_GFx_AS3_MultinameHash_Key* src)
{
    Ref* incoming = src->Name;
    ++incoming->unk18;
    Ref* current = self->Name;
    if (--current->unk18 == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(current);
    }
    self->Name = incoming;
    Ref** dst = &self->pNs;
    Ref** srcSlot = &src->pNs;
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
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_ClassTraits

// @f4 0x142071dc0
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_bool {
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

struct Scaleform_GFx_AS3_MultinameHash_bool_2_Key {
    Ref* Name;
    Ref* pNs;
};

extern "C" Scaleform_GFx_AS3_MultinameHash_bool_2_Key* Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_bool(Scaleform_GFx_AS3_MultinameHash_bool_2_Key* self, Scaleform_GFx_AS3_MultinameHash_bool_2_Key* src)
{
    Ref* incoming = src->Name;
    ++incoming->unk18;
    Ref* current = self->Name;
    if (--current->unk18 == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(current);
    }
    self->Name = incoming;
    Ref** dst = &self->pNs;
    Ref** srcSlot = &src->pNs;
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
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_bool

// @f4 0x142071e50
namespace ns_Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_operator_assign {
extern "C" void Scaleform_GFx_Resource_AddRef(void* ptr);
extern "C" void Scaleform_GFx_Resource_Release(void* ptr);

struct Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo {
    void* pMovieDef;
    uint32_t UseCnt;
    uint32_t unk0c;
};

extern "C" Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo* Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_operator_assign(Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo* self, Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo* other)
{
    void* p1 = other->pMovieDef;
    if (p1 != nullptr) {
        Scaleform_GFx_Resource_AddRef(p1);
    }
    void* p2 = self->pMovieDef;
    if (p2 != nullptr) {
        Scaleform_GFx_Resource_Release(p2);
    }
    self->pMovieDef = other->pMovieDef;
    self->UseCnt = other->UseCnt;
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
struct NodeData { char pad00[0x90]; layout::Ptr_ShapeMeshProvider pMeshProvider; float MorphRatio; };   // the members used here

uint64_t Scaleform_Render_TreeNode_NodeData_operator_assign();

NodeData* Scaleform_Render_TreeShape_NodeData_operator_assign(NodeData* arg1, NodeData* arg2)
{
    Scaleform_Render_TreeNode_NodeData_operator_assign();
    layout::Render_ShapeMeshProvider* value211 = arg2->pMeshProvider.pObject;
    if (value211 != 0) {
        reinterpret_cast<Scaleform::Render::MeshProvider*>(reinterpret_cast<uint64_t>(value211) + 16)->AddRef();
    }
    layout::Render_ShapeMeshProvider* value441 = arg1->pMeshProvider.pObject;
    if (value441 != 0) {
        reinterpret_cast<Scaleform::Render::MeshProvider*>(reinterpret_cast<uint64_t>(value441) + 16)->Release();
    }
    layout::Render_ShapeMeshProvider* value671 = arg2->pMeshProvider.pObject;
    arg1->pMeshProvider.pObject = value671;
    const uint32_t value811 = *reinterpret_cast<uint32_t*>(&arg2->MorphRatio);
    *reinterpret_cast<uint32_t*>(&arg1->MorphRatio) = value811;
    return arg1;
}
}   // namespace ns_Scaleform_Render_TreeShape_NodeData_operator_assign

// @f4 0x142072030
namespace ns_Scaleform_GFx_AS3_PropRef_operator_assign {
struct Arg1;
struct Scaleform_GFx_AS3_PropRef;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 SlotIndex;
	Member10_Arg1 k10;
};

struct Scaleform_GFx_AS3_PropRef
{
	unsigned __int64 u0;
	unsigned __int64 SlotIndex;
	Member10_Object k10;
};

void Scaleform_GFx_AS3_Value_Assign_AS3_All(void*, void*);

Scaleform_GFx_AS3_PropRef* Scaleform_GFx_AS3_PropRef_operator_assign(Scaleform_GFx_AS3_PropRef* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u0 = apArg1->u0;
	apThis->u0 = apArg1->u0;
	apThis->SlotIndex = apArg1->SlotIndex;
	Scaleform_GFx_AS3_Value_Assign_AS3_All(&apThis->k10, &apArg1->k10);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_PropRef_operator_assign

// @f4 0x142072070  Scaleform/gfx/GFx_ResourceHandle.h:207
namespace ns_Scaleform_GFx_ResourceBindData_operator_assign {
extern "C" void Scaleform_GFx_Resource_AddRef(void* ptr);
extern "C" void Scaleform_GFx_Resource_Release(void* ptr);

struct Scaleform_GFx_ResourceBindData {
    void* pResource;
    void* pBinding;
};

extern "C" Scaleform_GFx_ResourceBindData* Scaleform_GFx_ResourceBindData_operator_assign(Scaleform_GFx_ResourceBindData* self, Scaleform_GFx_ResourceBindData* src)
{
    void* p = src->pResource;
    if (p != nullptr) {
        Scaleform_GFx_Resource_AddRef(p);
    }
    void* q = self->pResource;
    if (q != nullptr) {
        Scaleform_GFx_Resource_Release(q);
    }
    self->pResource = src->pResource;
    self->pBinding = src->pBinding;
    return self;
}
}   // namespace ns_Scaleform_GFx_ResourceBindData_operator_assign

// @f4 0x1420720d0  Scaleform/gfx/as3/as3_slot.cpp:137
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
struct Scaleform_Render_StrokeStyleType;


struct Scaleform_Render_StrokeStyleType
{
	float Width;
	float Units;
	unsigned int Flags;
	float Miter;
	unsigned int Color;
	char pad14[0x4];
	unsigned __int64 pFill;
	unsigned __int64 pDashes;
};

void Scaleform_RefCountImpl_AddRef(unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);

Scaleform_Render_StrokeStyleType* Scaleform_Render_StrokeStyleType_operator_assign(Scaleform_Render_StrokeStyleType* apThis, Scaleform_Render_StrokeStyleType* apArg1)
{
	apThis->Width = apArg1->Width;
	apThis->Units = apArg1->Units;
	apThis->Flags = apArg1->Flags;
	apThis->Miter = apArg1->Miter;
	apThis->Color = apArg1->Color;
	unsigned __int64 u182 = apArg1->pFill;
	if (u182)
	{
	Scaleform_RefCountImpl_AddRef(u182);
	}
	unsigned __int64 u183 = apThis->pFill;
	if (u183)
	{
	Scaleform_RefCountImpl_Release(u183);
	}
	apThis->pFill = apArg1->pFill;
	unsigned __int64 u202 = apArg1->pDashes;
	if (u202)
	{
	Scaleform_RefCountImpl_AddRef(u202);
	}
	unsigned __int64 u203 = apThis->pDashes;
	if (u203)
	{
	Scaleform_RefCountImpl_Release(u203);
	}
	apThis->pDashes = apArg1->pDashes;
	return apThis;
}
}   // namespace ns_Scaleform_Render_StrokeStyleType_operator_assign

// @f4 0x142072240  Scaleform/gfx/as3/as3_value.h:641
void Scaleform_GFx_AS3_Value_Assign_AS3_All(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_All(void* apThis)
{
	Scaleform_GFx_AS3_Value_Assign_AS3_All(apThis);
	return apThis;
}

// @f4 0x142072260  Scaleform/gfx/as3/as3_value.h:647
void Scaleform_GFx_AS3_Value_Assign_ASString(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_ASString(void* apThis)
{
	Scaleform_GFx_AS3_Value_Assign_ASString(apThis);
	return apThis;
}

// @f4 0x142072280  Scaleform/gfx/as3/as3_value.h:648
void Scaleform_GFx_AS3_Value_Assign_ASStringNode(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_ASStringNode(void* apThis)
{
	Scaleform_GFx_AS3_Value_Assign_ASStringNode(apThis);
	return apThis;
}

// @f4 0x1420722a0  Scaleform/gfx/as3/as3_value.h:650
void Scaleform_GFx_AS3_Value_Assign_Class(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_Class(void* apThis)
{
	Scaleform_GFx_AS3_Value_Assign_Class(apThis);
	return apThis;
}

// @f4 0x1420722c0  Scaleform/gfx/as3/as3_value.h:651
void Scaleform_GFx_AS3_Value_Assign_Instances(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_Function(void* apThis)
{
	Scaleform_GFx_AS3_Value_Assign_Instances(apThis);
	return apThis;
}

// @f4 0x1420722e0  Scaleform/gfx/as3/as3_value.h:649
void Scaleform_GFx_AS3_Value_Assign_Object();

void *Scaleform_GFx_AS3_Value_operator_assign_Object(void *object) {
  Scaleform_GFx_AS3_Value_Assign_Object();
  return object;
}

// @f4 0x142072300  Scaleform/gfx/as3/as3_aotc2.h:63
namespace ns_Scaleform_operator_shl_ASString {
struct Scaleform_GFx_ASString;
struct Scaleform_GFx_ASStringNode;

struct Scaleform_GFx_ASString
{
	Scaleform_GFx_ASStringNode* pNode;
};

struct Scaleform_GFx_ASStringNode
{
	unsigned __int64 pData;
	char pad08[0x18];
	unsigned int Size;
};

void Scaleform_StringBuffer_AppendString_char(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 Scaleform_operator_shl_GFx(unsigned __int64 sb, Scaleform_GFx_ASString* v)
{
	Scaleform_StringBuffer_AppendString_char(sb, v->pNode->pData, v->pNode->Size);
	return sb;
}
}   // namespace ns_Scaleform_operator_shl_ASString

// @f4 0x142072330  Scaleform/gfx/as3/as3_aotc2.h:56
extern "C" void Scaleform_StringBuffer_AppendString_char(void* self, void* ptr, uint64_t value);

extern "C" void* Scaleform_operator_shl_String(void* self, uint64_t* handle)
{
    uint64_t raw = *handle;
    uint64_t base = raw & 0xFFFFFFFFFFFFFFFCULL;
    uint8_t* obj = reinterpret_cast<uint8_t*>(base + 0xC);
    uint64_t value = *reinterpret_cast<uint64_t*>(obj - 0xC) & 0x7FFFFFFFFFFFFFFFULL;
    Scaleform_StringBuffer_AppendString_char(self, obj, value);
    return self;
}

// @f4 0x142072870  Scaleform/gfx/as3/as3_aotc2.h:49
void Scaleform_StringBuffer_AppendString_char(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 Scaleform_operator_shl_char(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Scaleform_StringBuffer_AppendString_char(auiArg0, auiArg1, auiArg2 | 0xffffffffffffffff);
	return auiArg0;
}

// @f4 0x142072a30  Scaleform/kernel/SF_RefCount.h:713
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
struct LocalWeakPtrProxy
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
struct LocalWeakPtr
{
    bool operator==(Object* p);

    LocalWeakPtrProxy* pProxy;
};

bool LocalWeakPtr::operator==(Object* p)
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

// @f4 0x142072cb0  Scaleform/kernel/SF_String.h:788
int strncmp_2(const char* a, const char* b, size_t count);

// src: PC_PDB_2019 0x142072cb0
bool Scaleform_StringDataPtr_operator_eq(const StringView& a, const StringView& b)
{
    return b.length == a.length &&
           (b.data == a.data ||
            (a.data && b.data && strncmp_2(a.data, b.data, a.length) == 0));
}

// @f4 0x142073a70  Scaleform/gfx/as3/as3_object.h:318
namespace ns_Scaleform_GFx_AS3_PropRef_operator_cast_bool {
// The flag word and the low tag byte share their first bytes.
union Flags {
    uint64_t m_uAll;    // +0x00
    uint8_t m_ucLow;    // +0x00
};

// The object holding the flags and the validity mask.  src: reasoned name
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct PropRef {
    Flags m_kFlags;            // +0x00
    uint8_t m_pad08[8];
    uint8_t m_ucField10;       // +0x10
};
}
}
}

// Tells whether the flags describe a valid state.  src: reasoned name
//
// The early-false layout comes from returning true inside the nested checks
// and false at the end; the shared-byte union keeps the byte test, the qword
// test, and the shifted bit test in the game's order.
bool Scaleform_GFx_AS3_PropRef_operator_cast_bool(Scaleform::GFx::AS3::PropRef* self)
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

// @f4 0x142073aa0  Scaleform/kernel/SF_String.h:547
namespace ns_Scaleform_StringBuffer_operator_cast_char {

struct Scaleform_StringBuffer {
    const char* pData;  // 00
};

// src: reasoned; the held text, or the shared empty string when it is null. Name unknown.
const char* Scaleform_StringBuffer_operator_cast_char(const Scaleform_StringBuffer* holder)
{
    const char* text = holder->pData;
    return text ? text : "";
}
}   // namespace ns_Scaleform_StringBuffer_operator_cast_char

// @f4 0x142073ac0  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:372
void Scaleform_GFx_AS3_Abc_StringView_ToStringDataPtr(void*, void*);

void* Scaleform_GFx_AS3_Abc_StringView_operator_Scaleform_StringDataPtr(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_Abc_StringView_ToStringDataPtr(apArg1, apArg2);
    return apArg2;
}

// @f4 0x142074b40  Scaleform/gfx/as3/abc/as3_abc_type.h:96
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};

void Scaleform_String_ctor_char_SF_String(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 Scaleform_operator_add_char_String(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2)
{
	Scaleform_String_ctor_char_SF_String(auiArg0, auiArg1, (apArg2->u0 & 0xfffffffffffffffc) + 0xc, 0);
	return auiArg0;
}

// @f4 0x142074b70  Scaleform/gfx/as3/abc/as3_abc_type.h:103
namespace ns_Scaleform_operator_add_char_GFx {
struct Scaleform_GFx_ASString;
struct Scaleform_GFx_ASStringNode;
struct Object3;
struct MemoryHeap;
struct Object5;

struct Scaleform_GFx_ASString
{
    Scaleform_GFx_ASStringNode* pNode; // +0x0
};

struct Scaleform_GFx_ASStringNode
{
    void* pData; // +0x0
    uint8_t pad8[0x18];
    int Size; // +0x20
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void* Free(void*);
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void* Scaleform_String_ctor_char_SF_String_2(void*, void*);
void* Scaleform_String_ctor_uint64(void*, void*, int);
void* Scaleform_String_operator_add_SF_String(void*, void*, void*);

void* Scaleform_operator_add_char_GFx(void* apArg1, void* l, Scaleform_GFx_ASString* apArg3)
{
    void* tmp;
    void* tmp2;
    auto t1 = apArg3->pNode->pData;
    void* result = Scaleform_String_ctor_uint64(&tmp, t1, apArg3->pNode->Size);
    void* result2 = Scaleform_String_ctor_char_SF_String_2(&tmp2, l);
    Scaleform_String_operator_add_SF_String(result2, apArg1, result);
    Object3* sub = (Object3*)(((unsigned __int64)tmp2) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(sub);
    }
    Object5* sub2 = (Object5*)(0xfffffffffffffffc & ((unsigned __int64)tmp));
    if (0 == _InterlockedDecrement((long*)&sub2->m8))
    {
        Scaleform_Memory_pGlobalHeap->Free(sub2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_operator_add_char_GFx

// @f4 0x142074d60  Scaleform/kernel/sf_hash.h:94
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

// @f4 0x142074d90  Scaleform/kernel/sf_hash.h:94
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

// @f4 0x142074dc0  Scaleform/kernel/sf_hash.h:66
__int64 Scaleform_IdentityHash_int_operator_call(const void* context, const int* value)
{
    return *value;
}

// @f4 0x142074dd0  Scaleform/kernel/sf_hash.h:66
__int64 Scaleform_IdentityHash_Scaleform_GFx_MovieDefImpl_operator_call(const void* context, const __int64* value)
{
    return *value;
}

// @f4 0x142074de0  Scaleform/gfx/GFx_ASString.h:946
namespace ns_Scaleform_GFx_ASStringHashFunctor_operator_call {
struct Node
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int RefCount;
    unsigned int HashFlags;
};
struct Scaleform_GFx_ASString
{
    Node* pNode;
};
unsigned int Scaleform_GFx_ASStringHashFunctor_operator_call(const void* context, const Scaleform_GFx_ASString* str)
{
    return str->pNode->HashFlags;
}
}   // namespace ns_Scaleform_GFx_ASStringHashFunctor_operator_call

// @f4 0x142074df0  Scaleform/gfx/as3/as3_slot.h:336
namespace ns_Scaleform_GFx_AS3_ASStringNodeHashFunc_operator_call {
struct Scaleform_GFx_ASStringNode
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int RefCount;
    int HashFlags;
};
int Scaleform_GFx_AS3_ASStringNodeHashFunc_operator_call(const void* context, const Scaleform_GFx_ASStringNode* data)
{
    return data->HashFlags;
}
}   // namespace ns_Scaleform_GFx_AS3_ASStringNodeHashFunc_operator_call

// @f4 0x142074e00  Scaleform/gfx/as3/as3_traits.h:37
namespace ns_Scaleform_GFx_AS3_ASStringNodePtrHashFunc_operator_call {
struct Node
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int RefCount;
    unsigned int HashFlags;
};
struct Scaleform_Ptr_Scaleform_GFx_ASStringNode
{
    Node* pObject;
};
unsigned int Scaleform_GFx_AS3_ASStringNodePtrHashFunc_operator_call(const void* context, const Scaleform_Ptr_Scaleform_GFx_ASStringNode* data)
{
    return data->pObject->HashFlags;
}
}   // namespace ns_Scaleform_GFx_AS3_ASStringNodePtrHashFunc_operator_call

// @f4 0x142074e10  Scaleform/gfx/as3/as3_object.h:560
// An object whose low 24 bits of the word at +0x1c are an index or id.
struct PackedId
{
	void* pData;
	void* pManager;
	void* unk10;
	unsigned int RefCount;
	unsigned int HashFlags;  // 1c
};

// An object holding a pointer to such an object at +8.
struct PackedIdRef
{
	void* unk00;
	PackedId* Name;  // 08
};

// Returns the low 24 bits of the target's packed word; the first argument is not read.
unsigned int Scaleform_GFx_AS3_Object_DynAttrsKey_HashFunctor_operator_call(void* a_unused, const PackedIdRef& a_ref)
{
	return a_ref.Name->HashFlags & 0xFFFFFF;
}

// @f4 0x142074e20  Scaleform/gfx/as3/as3_vm.h:195
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_HashFunctor_operator_call_ClassTraits {
struct Scaleform_GFx_ASStringNode {
    uint64_t pData;       // 0x00
    uint64_t pManager;       // 0x08
    uint64_t unk10;       // 0x10
    uint32_t RefCount;       // 0x18
    uint32_t HashFlags;   // 0x1c
};

struct Scaleform_GFx_AS3_Instances_fl_Namespace {
    uint64_t unk00;       // 0x00
    uint64_t unk08;       // 0x08
    uint64_t unk10;       // 0x10
    uint64_t unk18;       // 0x18
    uint64_t unk20;       // 0x20
    int64_t field0x28;    // 0x28
    uint64_t VMRef;       // 0x30
    Scaleform_GFx_ASStringNode* Uri;    // 0x38
};

struct Outer {
    uint64_t pData;       // 0x00
    uint64_t pManager;       // 0x08
    uint64_t unk10;       // 0x10
    uint32_t RefCount;       // 0x18
    uint32_t HashFlags;   // 0x1c
};

struct Scaleform_GFx_AS3_MultinameHash_Key {
    Outer* Name;        // 0x00
    Scaleform_GFx_AS3_Instances_fl_Namespace* pNs;        // 0x08
};

struct SomeClass {
    long long Scaleform_GFx_AS3_MultinameHash_Key_HashFunctor_operator_call_ClassTraits(Scaleform_GFx_AS3_MultinameHash_Key* arg2);
};

long long SomeClass::Scaleform_GFx_AS3_MultinameHash_Key_HashFunctor_operator_call_ClassTraits(Scaleform_GFx_AS3_MultinameHash_Key* key) {
    int64_t rax = key->pNs->field0x28;
    rax = (rax << 60) >> 60;
    rax = (uint32_t)rax;
    int64_t rcx = (key->pNs->Uri->HashFlags & 0xffffffu) << 2;
    rax ^= rcx;
    int64_t rdx = key->Name->HashFlags & 0xffffffu;
    rax ^= rdx;
    return rax;
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_HashFunctor_operator_call_ClassTraits

// @f4 0x142074e60  Scaleform/gfx/as3/as3_vm.h:195
struct RefNode {
    uint8_t unknown000[0x1c];
    uint32_t unknown01c : 24;
};

struct MainNode {
    uint8_t unknown000[0x28];
    int64_t unknown028 : 4;
    uint8_t unknown030[0x8];
    RefNode* Uri;
};

struct NodePair {
    RefNode* Name;
    MainNode* pNs;
};

uint64_t Scaleform_GFx_AS3_MultinameHash_Key_HashFunctor_operator_call_bool(void* context, const NodePair* pair)
{
    const MainNode* mainNode = pair->pNs;
    uint64_t hash = (uint64_t)(uint32_t)mainNode->unknown028 ^
                    (uint64_t)(mainNode->Uri->unknown01c << 2);
    hash ^= (uint64_t)pair->Name->unknown01c;
    return hash;
}

// @f4 0x142074ea0  Scaleform/gfx/as3/as3_value.cpp:1307
// Scaleform::GFx::AS3::Value::HashFunctor::operator()  // src: PDB 1.10.155

struct HashedObject {
    unsigned char reserved[0x1c];
    uint32_t hashFlags;
};

struct HashedString {
    unsigned char chars[48];
};

struct HashedValue {
    uint32_t Flags;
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
    const int kind = static_cast<int>(v.Flags & 0x1f);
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

// @f4 0x142075150  Scaleform/render/Render_Matrix2x4.h:304
void Scaleform_Render_Matrix2x4_float_Prepend();

void Scaleform_Render_Matrix2x4_float_operator_mul_assign(void)
{
    Scaleform_Render_Matrix2x4_float_Prepend();
}

// @f4 0x142075160  Scaleform/gfx/GFx_ASString.h:459
void Scaleform_GFx_ASString_Append();

void Scaleform_GFx_ASString_operator_add_assign_AS3_All(void)
{
    Scaleform_GFx_ASString_Append();
}

// @f4 0x142075170  Scaleform/gfx/GFx_ASString.h:458
// Reasoned: appends a C string (its length from strlen).
struct Scaleform_GFx_ASString_operator_add_assign_char_String
{
    void Scaleform_GFx_ASString_Append_char(const char* text, uint64_t length);
    void Scaleform_GFx_ASString_operator_add_assign_char(const char* text);
};

void Scaleform_GFx_ASString_operator_add_assign_char_String::Scaleform_GFx_ASString_operator_add_assign_char(const char* text)
{
    Scaleform_GFx_ASString_Append_char(text, strlen(text));
}

// @f4 0x142075190  Scaleform/gfx/as3/as3_index.h:86
void Scaleform_GFx_AS3_AbsoluteIndex_operator_add_assign(layout::AS3_AbsoluteIndex* destination, unsigned __int64 value)
{
    destination->Index += value;
}

// @f4 0x1420751a0  Scaleform/kernel/SF_String.h:592
uint64_t Scaleform_StringBuffer_AppendString_char(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_StringBuffer_operator_add_assign(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(((value1 & 0xfffffffffffffffcULL) + 12) - 0xc);
    return Scaleform_StringBuffer_AppendString_char(arg1, ((value1 & 0xfffffffffffffffcULL) + 12), (value2 & 0x7fffffffffffffffULL), arg4);
}

// @f4 0x1420751d0  Scaleform/kernel/SF_String.h:593
extern void Scaleform_StringBuffer_AppendString_char(void* buffer, const char* text, unsigned __int64 length);

// src: reasoned - appends a null-terminated string using the helper's length sentinel.
void AppendNullTerminatedText(void* buffer, const char* text)
{
    Scaleform_StringBuffer_AppendString_char(buffer, text, ~0ULL);
}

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
namespace ns_Scaleform_GFx_AS3_AvmButton_vector_deleting_dtor_AS3_All {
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
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_vector_deleting_dtor_AS3_All

// @f4 0x142075200
namespace ns_Scaleform_GFx_AS3_AvmButton_vector_deleting_dtor_AS3_All_2 {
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
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_vector_deleting_dtor_AS3_All_2

// @f4 0x14207520c
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_vector_deleting_dtor_AS3_All {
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
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_vector_deleting_dtor_AS3_All

// @f4 0x142075218
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_vector_deleting_dtor_AS3_All_2 {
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
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_vector_deleting_dtor_AS3_All_2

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
namespace ns_Scaleform_GFx_AS3_AvmMovieClip_vector_deleting_dtor_AS3_All {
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
}   // namespace ns_Scaleform_GFx_AS3_AvmMovieClip_vector_deleting_dtor_AS3_All

// @f4 0x14207526c
namespace ns_Scaleform_GFx_AS3_AvmMovieClip_vector_deleting_dtor_AS3_All_2 {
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
}   // namespace ns_Scaleform_GFx_AS3_AvmMovieClip_vector_deleting_dtor_AS3_All_2

// @f4 0x142075278
namespace ns_Scaleform_GFx_AS3_AvmMovieClip_vector_deleting_dtor_AS3_All_3 {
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
}   // namespace ns_Scaleform_GFx_AS3_AvmMovieClip_vector_deleting_dtor_AS3_All_3

// @f4 0x142075284
namespace ns_Scaleform_GFx_AS3_AvmSprite_vector_deleting_dtor_AS3_All {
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
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_vector_deleting_dtor_AS3_All

// @f4 0x142075290
namespace ns_Scaleform_GFx_AS3_AvmSprite_vector_deleting_dtor_AS3_All_2 {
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
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_vector_deleting_dtor_AS3_All_2

// @f4 0x14207529c
namespace ns_Scaleform_GFx_AS3_AvmSprite_vector_deleting_dtor_AS3_All_3 {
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
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_vector_deleting_dtor_AS3_All_3

// @f4 0x1420752a8
namespace ns_Scaleform_GFx_AS3_AvmStage_vector_deleting_dtor_AS3_All {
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
}   // namespace ns_Scaleform_GFx_AS3_AvmStage_vector_deleting_dtor_AS3_All

// @f4 0x1420752b4
namespace ns_Scaleform_GFx_AS3_AvmStage_vector_deleting_dtor_AS3_All_2 {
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
}   // namespace ns_Scaleform_GFx_AS3_AvmStage_vector_deleting_dtor_AS3_All_2

// @f4 0x1420752c0
namespace ns_Scaleform_GFx_AS3_AvmTextField_vector_deleting_dtor_AS3_All {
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
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_vector_deleting_dtor_AS3_All

// @f4 0x1420752cc
namespace ns_Scaleform_GFx_AS3_AvmTextField_vector_deleting_dtor_AS3_All_2 {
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
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_vector_deleting_dtor_AS3_All_2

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
namespace ns_Scaleform_GFx_AS3_MovieRoot_vector_deleting_dtor_AS3_All {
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
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_vector_deleting_dtor_AS3_All

// @f4 0x1420752f0
namespace ns_Scaleform_GFx_AS3_MovieRoot_vector_deleting_dtor_AS3_All_2 {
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
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_vector_deleting_dtor_AS3_All_2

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
struct Scaleform_GFx_ASStringNodeHolder {
    void* pNode;
};

void Scaleform_GFx_ASStringNodeHolder_default_ctor_closure(Scaleform_GFx_ASStringNodeHolder* self) { self->pNode = 0; }
}   // namespace ns_Scaleform_GFx_ASStringNodeHolder_default_ctor_closure

// @f4 0x142075330
namespace ns_Scaleform_GFx_ASStringHash_Scaleform_GFx_AS3_Value_scalar_deleting_dtor {
extern "C" void Scaleform_HashSetBase_dtor_ASString_ASStringHashFunctor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // Original: Scaleform::GFx::ASStringHash<Scaleform::GFx::AS3::Value>::scalar deleting destructor. src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_GFx_ASStringHash_Scaleform_GFx_AS3_Value_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::Scaleform_GFx_ASStringHash_Scaleform_GFx_AS3_Value_scalar_deleting_dtor(unsigned int flag)
{
    Scaleform_HashSetBase_dtor_ASString_ASStringHashFunctor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_GFx_ASStringHash_Scaleform_GFx_AS3_Value_scalar_deleting_dtor

// @f4 0x142075370
namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_Accelerometer {
namespace Scaleform { class MemoryHeap; }
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

typedef void (*FUN_VTABLE_FUNC)(void*, void*);

struct Scaleform_ArrayLH
{
    void* Data_Data;
};

extern "C" Scaleform_ArrayLH* Scaleform_ArrayLH_scalar_deleting_dtor_Accelerometer(Scaleform_ArrayLH* self, uint32_t flags)
{
    void* mgr = Scaleform_Memory_pGlobalHeap;
    FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(
        reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr))[0xc]);
    func(mgr, self->Data_Data);

    if ((flags & 1) != 0) {
        void* mgr2 = Scaleform_Memory_pGlobalHeap;
        FUN_VTABLE_FUNC func2 = reinterpret_cast<FUN_VTABLE_FUNC>(
            reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr2))[0xc]);
        func2(mgr2, self);
    }

    return self;
}
}   // namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_Accelerometer

// @f4 0x1420753c0
namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_fl_external {
namespace Scaleform { class MemoryHeap; }
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

typedef void (*FUN_VTABLE_FUNC)(void*, void*);

struct Scaleform_ArrayLH
{
    void* Data_Data;
};

extern "C" Scaleform_ArrayLH* Scaleform_ArrayLH_scalar_deleting_dtor_fl_external(Scaleform_ArrayLH* self, uint32_t flags)
{
    void* mgr = Scaleform_Memory_pGlobalHeap;
    FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(
        reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr))[0xc]);
    func(mgr, self->Data_Data);

    if ((flags & 1) != 0) {
        void* mgr2 = Scaleform_Memory_pGlobalHeap;
        FUN_VTABLE_FUNC func2 = reinterpret_cast<FUN_VTABLE_FUNC>(
            reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr2))[0xc]);
        func2(mgr2, self);
    }

    return self;
}
}   // namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_fl_external

// @f4 0x142075410
namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_Geolocation {
namespace Scaleform { class MemoryHeap; }
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

typedef void (*FUN_VTABLE_FUNC)(void*, void*);

struct Scaleform_ArrayLH
{
    void* Data_Data;
};

extern "C" Scaleform_ArrayLH* Scaleform_ArrayLH_scalar_deleting_dtor_Geolocation(Scaleform_ArrayLH* self, uint32_t flags)
{
    void* mgr = Scaleform_Memory_pGlobalHeap;
    FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(
        reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr))[0xc]);
    func(mgr, self->Data_Data);

    if ((flags & 1) != 0) {
        void* mgr2 = Scaleform_Memory_pGlobalHeap;
        FUN_VTABLE_FUNC func2 = reinterpret_cast<FUN_VTABLE_FUNC>(
            reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr2))[0xc]);
        func2(mgr2, self);
    }

    return self;
}
}   // namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_Geolocation

// @f4 0x142075460
namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_WeakPtr {
extern "C" void Scaleform_ArrayDataBase_dtor_DisplayObject(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // Original: Scaleform::ArrayLH<Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>,2,Scaleform::ArrayDefaultPolicy>::scalar deletin.... src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_ArrayLH_scalar_deleting_dtor_WeakPtr(unsigned int flag);
};

void *ObjectStub::Scaleform_ArrayLH_scalar_deleting_dtor_WeakPtr(unsigned int flag)
{
    Scaleform_ArrayDataBase_dtor_DisplayObject(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_WeakPtr

// @f4 0x1420754a0
namespace ns_Scaleform_ArrayPOD_scalar_deleting_dtor {
namespace Scaleform { class MemoryHeap; }
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Scaleform_ArrayPOD_unsigned_char_2 {
    void* Data_Data;
};

extern "C" Scaleform_ArrayPOD_unsigned_char_2* Scaleform_ArrayPOD_scalar_deleting_dtor(Scaleform_ArrayPOD_unsigned_char_2* self, uint32_t flags)
{
    void* p = self->Data_Data;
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
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_scalar_deleting_dtor_TreeShape {
// State bag held by the render context data. // src: PDB 1.10.155
struct StateData {
	size_t ArraySize;
};

// Render context data mix-in whose scalar deleting destructor this is. // src: PDB 1.10.155
// Name: ContextData_ImplMixin<TreeShape::NodeData,TreeNode::NodeData>::`scalar deleting destructor'. // src: PDB 1.10.155
struct ContextDataImpl {
	char reserved[0x40];
	StateData States;
};

extern "C" void Scaleform_Render_StateData_destroyBag_NotEmpty(StateData* states);
extern "C" void Scaleform_Render_ContextImpl_EntryData_dtor(ContextDataImpl* self);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

ContextDataImpl* Scaleform_Render_ContextImpl_ContextData_ImplMixin_scalar_deleting_dtor_TreeShape(ContextDataImpl* self, int flags)
{
	StateData* states = &self->States;
	if (states->ArraySize != 0)
		Scaleform_Render_StateData_destroyBag_NotEmpty(states);
	Scaleform_Render_ContextImpl_EntryData_dtor(self);
	if ((flags & 1) != 0)
		operator_delete_BGSAIWorldLocation(self);
	return self;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_scalar_deleting_dtor_TreeShape

// @f4 0x142075540
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_int {
void FreeDefaultAlignedAllocation(void* p);
void Scaleform_ArrayDataBase_dtor_DisplayObject(void* object);

class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Realloc();
    virtual void Free(void* object);     // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class Holder
{
public:
    ~Holder()
    {
        void* p = Second_pObject;
        if (p)
        {
            if (Second_Owner)
            {
                Second_Owner = false;
                Scaleform_ArrayDataBase_dtor_DisplayObject(p);
                Scaleform_Memory_pGlobalHeap->Free(p);
            }
            Second_pObject = 0;
        }
        Second_Owner = false;
    }

    static void operator delete(void* memory) throw()
    {
        FreeDefaultAlignedAllocation(memory);
    }

    void* Scaleform_HashNode_scalar_deleting_dtor_int(uint32_t flags);

    void* unknown00;    // 0x00
    void* Second_pObject;       // 0x08
    bool Second_Owner;        // 0x10
};

void* Holder::Scaleform_HashNode_scalar_deleting_dtor_int(uint32_t flags)
{
    this->Holder::~Holder();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_int
