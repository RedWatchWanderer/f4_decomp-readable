// Functions of Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/CheckResult.h"
#include "shared/ThunkInfo.h"
#include "shared/Scaleform_GFx_AS3_ThunkFunc.h"

// @f4 0x1424007c0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc1<Instances::fl_external::ExtensionContext, 1, const Value, const Value&>; }}}

// @f4 0x142400940  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_external_ExtensionContext_0 {
namespace Scaleform
{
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
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        // stand-in: only the empty (0x40) and null (0x68) string nodes are reached here
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
        void* unk00;
        void* unk08;
        void* StringSet;
        void* pHeap;
        void* pFreeStringNodes;
        void* pStringNodePages;
        void* pFreeTextBuffers;
        void* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
            ASStringManager* GetManager() const { return pNode->pManager; }
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }
            void SetNull() { AssignNode(&GetManager()->NullStringNode); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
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
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                CheckResult Convert2String(ASString& result) const;
                void* GetObject() const { return value.VS.p1; }

                unsigned long Flags;
                void* Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            enum BuiltinType
            {
                AS3BuiltinTypeCount = 65
            };

            // the AS3 builtin strings, then the string manager they came from
            class StringManager
            {
            public:
                ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }

                ASString Builtins[AS3BuiltinTypeCount];
                ASStringManager* pStringManager;
            };

            // stand-in: only the string manager (0x10) and the exception flag (0xa8) are reached here
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00;
                void* unk08;
                StringManager& StringManagerRef;

                void* GC;
                void* UI;
                void* unk28;
                void* MHeap;
                void* XMLSupport_;
                void* OpStack_pCurrent;
                void* OpStack_pStack;
                void* OpStack_pCurrentPage;
                void* OpStack_pReserved;
                void* unk60;
                void* RegisterFile_pRF;
                void* unk70;
                void* RegisterFile_pCurrentPage;
                void* RegisterFile_pReserved;
                void* ScopeStack_Data_Data;
                void* ScopeStack_Data_Size;
                void* ScopeStack_Data_Policy;
                void* ScopeStack_Data_pHeap;
                bool HandleException;
            };

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                ASString _0;
                ASString _1;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result), r() {}
                ~UnboxArgV0();

                VM& vm;
                Value& Result;
                R r;
            };

            template <>
            struct UnboxArgV0<const Value>
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}

                VM& vm;
                Value& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }
                ~UnboxArgV1();

                ASString _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                ASString _1;
            };

            // the AS3 argument unboxing (out of line)
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                T* pObject;
            };

            struct ThunkInfo;

            namespace Instances
            {
                namespace fl_events
                {
                    // stand-in for the dispatcher base
                    class EventDispatcher
                    {
                    public:
                        void* unk00;
                    };
                }

                namespace fl_external
                {
                    class ExtensionContext;
                }
            }

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };

            namespace Classes
            {
                namespace fl_external
                {
                    // stand-in for the second base
                    class ExtensionContextBase2
                    {
                    public:
                        void* unk00;
                    };

                    class ExtensionContext : public Class, public ExtensionContextBase2
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1>
            struct ThunkFunc2
            {
                typedef void (T::*TMethod)(R&, A0, A1);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };

        }
    }
}

// ExtensionContext class method 0 (bound by the thunk table)
extern "C" const Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext, 0, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>, const Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&>::TMethod Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExtensionContext_0;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc2<Classes::fl_external::ExtensionContext, 0, SPtr<Instances::fl_external::ExtensionContext>, const ASString&, const ASString&>::TMethod& ThunkFunc2<Classes::fl_external::ExtensionContext, 0, SPtr<Instances::fl_external::ExtensionContext>, const ASString&, const ASString&>::GetMethod()
            {
                return Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExtensionContext_0;
            }

            // src: PC_PDB_2019 0x142400940
            template <typename T, int N, typename R, typename A0, typename A1>
            void ThunkFunc2<T, N, R, A0, A1>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                T* obj = static_cast<T*>(_this.GetObject());
                StringManager& sm = vm.GetStringManager();
                DefArgs2<A0, A1> def_ags(sm.CreateEmptyString(), sm.CreateEmptyString());
                UnboxArgV2<R, A0, A1> args(vm, result, argc, argv, def_ags);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.r, args._0, args._1);
            }

            template void ThunkFunc2<Classes::fl_external::ExtensionContext, 0, SPtr<Instances::fl_external::ExtensionContext>, const ASString&, const ASString&>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_external_ExtensionContext_0

// @f4 0x142400a60  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc1<Classes::fl_external::ExtensionContext, 1, Scaleform::GFx::ASString, const Scaleform::GFx::ASString&>; }}}

// @f4 0x142400e50  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_external_ExternalInterface_4 {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct Value;
struct Scaleform_GFx_AS3_VM;
struct ASString;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* val, CheckResult* cr, ASString& out);
extern const Value& Scaleform_GFx_AS3_Value_GetUndefined();
extern void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* v);
extern void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* v);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* val);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* val);

struct ASStringManager;
struct ASStringNode {
    uint64_t pData;
    ASStringManager* pManager;
    uint64_t unk10;
    uint32_t RefCount;
};

struct ASStringManager {
    uint8_t unk00[0x40];
    ASStringNode emptyNode;
    uint8_t unk60[0x08];
    ASStringNode nullNode;
};

struct ASString {
    ASStringNode* pNode;

    __forceinline ASString(ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString(ASStringNode* n, int) : pNode(n) {
        ++pNode->RefCount;
    }
    __forceinline ASString(const ASString& o) : pNode(o.pNode) {
        ++pNode->RefCount;
    }
    __forceinline ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode* nn = &pNode->pManager->nullNode;
        ++nn->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct VU {
    union {
        bool vbool;
        int32_t vint;
        uint32_t vuint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };
    __forceinline VU() {}
};

struct Value {
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    VU value;
    __forceinline bool IsWeakRef() const { return (Flags & 0x200u) == 0x200u; }
    __forceinline Value(const Value& o)
        : Flags(o.Flags), Bonus(o.Bonus), value(o.value) {
        if ((int)(o.Flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                Scaleform_GFx_AS3_Value_AddRefWeakRef(&o);
            } else {
                Scaleform_GFx_AS3_Value_AddRefInternal(&o);
            }
        }
    }
    __forceinline ~Value() {
        if ((int)(Flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct Scaleform_GFx_AS3_StringManager {
    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};
struct Scaleform_GFx_AS3_VM {
    uint8_t unk00[0x10];
    Scaleform_GFx_AS3_StringManager* StringManagerRef;
    uint8_t unk18[0x90];
    bool HandleException;
};
struct Scaleform_GFx_AS3_DefArgs2 {
    ASString d1;
    Value d2;
    __forceinline Scaleform_GFx_AS3_DefArgs2(const ASString& p1, const Value& p2) : d1(p1), d2(p2) {}
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct ExternalInterface : BaseA, BaseB {};

typedef void (ExternalInterface::*MethodPtr)(Value&, const ASString&, const Value&);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExternalInterface_4;

struct UnboxBase {
    Scaleform_GFx_AS3_VM* vm;
    Value* result;
    __forceinline UnboxBase(Scaleform_GFx_AS3_VM& v, Value& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1 : UnboxBase {
    ASString a1;

    __forceinline UnboxArgV1(Scaleform_GFx_AS3_VM& v, Value& res, uint32_t argc, const Value* argv, const Scaleform_GFx_AS3_DefArgs2& defs)
        : UnboxBase(v, res), a1(defs.d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].Flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult cr;
                Scaleform_GFx_AS3_Value_Convert2String_ASString(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2 : UnboxArgV1 {
    const Value* a2;

    __forceinline UnboxArgV2(Scaleform_GFx_AS3_VM& v, Value& res, uint32_t argc, const Value* argv, const Scaleform_GFx_AS3_DefArgs2& defs)
        : UnboxArgV1(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};


struct ThunkInfo {
    static void Func(const ThunkInfo& ti, Scaleform_GFx_AS3_VM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x142400e50
void ThunkInfo::Func(const ThunkInfo& ti, Scaleform_GFx_AS3_VM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    ExternalInterface* obj = (ExternalInterface*)_this.value.vptr.p1;
    Scaleform_GFx_AS3_StringManager& sm = *vm.StringManagerRef;
    Scaleform_GFx_AS3_DefArgs2 def_ags(ASString(&sm.pStringManager->emptyNode, 0), Value(Scaleform_GFx_AS3_Value_GetUndefined()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags);
    if (!vm.HandleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExternalInterface_4)(*args.result, args.a1, *args.a2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_external_ExternalInterface_4

// @f4 0x142401de0  Scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.cpp:125
namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_call {
// src: PC_PDB_2019 0x142401de0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its virtual slots; the slots before Free are named by their offset)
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
        virtual void Free(void* ptr) = 0;
        // the compiler lays overloaded virtuals out in reverse declaration order: the three-argument form comes first so that it takes the later slot
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const void* info) = 0;
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, size_t align, const void* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, the allocation entry points)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* thisPtr, size_t size) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, 0); }
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (class template, member pObject, the conversion to the pointer and the arrow)
    template <class ObjT>
    class Ptr
    {
    public:
        ObjT* GetPtr() const { return pObject; }
        operator ObjT*() const { return pObject; }
        ObjT* operator->() const { return pObject; }

        ObjT* pObject;
    };

    namespace GFx
    {
        class ASStringManager;
        class Movie;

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

        // src: PDB 1.10.155 (class, base, GetNode, ToCStr, GetSize, IsEmpty)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class template, member Builtins, GetBuiltin); the table of built-in strings starts the object
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString GetBuiltin(Builtin b) const { return ASString(Builtins[b].pNode); }

            ASStringNodeHolder Builtins[Count];
        };

        // src: PDB 1.10.155 (class, the interface the movie calls back into for script calls; Callback is slot 1)
        class ExternalInterface
        {
        public:
            virtual ~ExternalInterface();
            virtual void Callback(Movie* pmovie, const char* methodName, const class Value* args, unsigned int argCount) = 0;
        };

        // src: PDB 1.10.155 (class, members up to the external interface handler (one gap), pExtIntfHandler)
        class Movie
        {
        public:
            virtual ~Movie();
        };

        class MovieImpl : public Movie
        {
        public:
            unsigned char unknown008[0x230];
            Ptr<ExternalInterface> pExtIntfHandler;
        };

        // src: PDB 1.10.155 (class, members pObjectInterface, Type and mValue and DataAux, the default constructor, the destructor)
        class Value
        {
        public:
            // src: PDB 1.10.155 (class, member pMovieRoot, ObjectRelease)
            class ObjectInterface
            {
            public:
                virtual ~ObjectInterface();
                void ObjectRelease(Value* val, void* pdata);

                MovieImpl* pMovieRoot;
            };

            enum ValueType
            {
                VT_Undefined = 0
            };

            union ValueUnion
            {
                void* pData;
                double NValue;
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
            ~Value()
            {
                // the managed flag is bit 6 of the type (a literal, the PDB lacks the enumerator)
                if (IsManagedValue())
                {
                    pObjectInterface->ObjectRelease(this, mValue.pData);
                    pObjectInterface = 0;
                }
                Type = VT_Undefined;
            }

            ObjectInterface* pObjectInterface;
            unsigned int Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;
        };

        namespace AS3
        {
            class Object;
            class Traits;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (enumeration, the first built-in string and the count)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0,
                AS3BuiltinConst_Count_ = 65
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, the output hook; Output is slot 1 and the message kinds are numbers)
            class FlashUI
            {
            public:
                enum OutputMessageType
                {
                    Output_Warning = 2
                };

                virtual ~FlashUI();
                virtual void Output(OutputMessageType type, const char* msg) = 0;
            };

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member pWeakProxy of the extra word)
            class WeakProxy;
            class CheckResult;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor, the destructor, the kind enumerators, GetKind, SetUndefined,
            // Convert2String, Assign, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef)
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
                    kThunkClosure = 0x10,
                    kVTableIndClosure = 0x11
                };

                Value() : Flags(0), Bonus() {}
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                void SetUndefined()
                {
                    Release();
                    Flags &= ~0x1fu;
                }

                CheckResult Convert2String(GFx::ASString& result) const;

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructor)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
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
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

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

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, the conversion to bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members StringManagerRef and UI, GetStringManager, GetUI); the members between are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                FlashUI& GetUI() const { return UI; }

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[8];
                FlashUI& UI;
                unsigned char unknown028[0x2a8];
            };

            // src: PDB 1.10.155 (class, base, member pMovieRoot); the members after the virtual table slots are gaps
            class MovieRoot;

            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

            private:
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (class, member pMovieImpl after the reference-counting head, GetMovieImpl)
            class ASMovieRootBase
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            private:
                unsigned char unknown000[0x10];
                MovieImpl* pMovieImpl;
            };

            // src: PDB 1.10.155 (class, base, member ExternalIntfRetVal, ASValue2GFxValue); the members before the value are one gap
            class MovieRoot : public ASMovieRootBase
            {
            public:
                void ASValue2GFxValue(const Value& value, GFx::Value* pdestVal) const;

                unsigned char unknown018[0x40];
                Value ExternalIntfRetVal;
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM, GetStringManager)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (class, base)
            class Class : public Object
            {
            private:
                unsigned char unknown030[0x20];
            };

            namespace Classes
            {
                namespace fl_external
                {
                    // src: PDB 1.10.155 (class, base, call)
                    class ExternalInterface : public Class
                    {
                    public:
                        void call(Value& result, unsigned argc, const Value* const argv);
                    };

                    // written after the Scaleform GFx 4.3 source: with a handler installed the first argument is the method name (an empty string
                    // when there are no arguments) and the rest are converted into player values (on the stack up to ten, else in a heap block),
                    // the handler's callback runs, its return value becomes the result and the converted values are released; with no handler
                    // a warning is written to the UI and the result is undefined
                    void ExternalInterface::call(Value& result, unsigned argc, const Value* const argv)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        MovieRoot* proot = vm.GetMovieRoot();
                        MovieImpl* pmovie = proot->GetMovieImpl();

                        if (pmovie->pExtIntfHandler)
                        {
                            unsigned nArgs = 0;
                            ASString methodName(GetStringManager().GetBuiltin(AS3Builtin_empty_));
                            if (argc >= 1)
                            {
                                if (!argv[0].Convert2String(methodName))
                                    return;

                                nArgs = argc - 1;
                            }

                            enum { NumValuesOnStack = 10 };
                            void* argArrayOnStack[NumValuesOnStack * ((sizeof(GFx::Value) + sizeof(void*) - 1) / sizeof(void*))];
                            GFx::Value* pargArray;
                            if (nArgs > NumValuesOnStack)
                                pargArray = static_cast<GFx::Value*>(Memory::AllocAutoHeap(this, sizeof(GFx::Value) * nArgs));
                            else
                                pargArray = reinterpret_cast<GFx::Value*>(argArrayOnStack);

                            for (unsigned i = 0, n = nArgs; i < n; ++i)
                            {
                                const Value& val = argv[i + 1];
                                GFx::Value* pdestVal = new(&pargArray[i]) GFx::Value;
                                proot->ASValue2GFxValue(val, pdestVal);
                            }

                            proot->ExternalIntfRetVal.SetUndefined();

                            pmovie->pExtIntfHandler->Callback(pmovie, methodName.IsEmpty() ? 0 : methodName.ToCStr(), pargArray, nArgs);

                            result = proot->ExternalIntfRetVal;

                            for (unsigned i = 0, n = nArgs; i < n; ++i)
                            {
                                pargArray[i].~Value();
                            }
                            if (nArgs > NumValuesOnStack)
                            {
                                Memory::Free(pargArray);
                            }
                        }
                        else
                        {
                            vm.GetUI().Output(FlashUI::Output_Warning, "Warning: ExternalInterface.call - handler is not installed.\n");
                            result.SetUndefined();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_call
