// Scaleform_GFx_AS3_ThunkFunc.h: the thunks of ActionScript 3 methods with no or one argument, one definition for all of them
// (in the original: Scaleform/gfx/as3/as3_marshalling.h). A thunk calls the C++ method behind a script method: it gets the object out of
// the script value, holds the result while the method runs, and stores it unless the method raised a script exception.
// Class, member and parameter type names are those of the original type records (1.10.155); of each class only the members used here are
// written, a gap names what it covers. The bodies compile to the game's own copies. A thunk of the game is then one line:
//   template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl::RegExp, 4, long>::Func(...);
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace GFx {

namespace NumberUtil { double NaN(); }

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
    void* pLower;   // a union in the original
    unsigned int RefCount;
};
class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
    void SetNull() { AssignNode(reinterpret_cast<ASStringNode*>(reinterpret_cast<char*>(pNode->pManager) + 0x68)); }   // the manager's NullStringNode

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;
class Object;

// the script classes whose methods have thunks; they are only named here. The game keeps a pointer to one of their methods together with an
// adjustment of the object pointer. That is the form for a class with several bases, so the classes are declared with that keyword; the
// original type records show single bases only, so the original reached this form in another way (not known, for example a compiler option).
class __multiple_inheritance Class;
namespace Classes { namespace fl {
    class __multiple_inheritance Date;
    class __multiple_inheritance Domain;
    class __multiple_inheritance Error;
    class __multiple_inheritance Math;
    class __multiple_inheritance XML;
}}
namespace Classes { namespace fl_display { class __multiple_inheritance LoaderInfo; class __multiple_inheritance Stage; }}
namespace Classes { namespace fl_external {
    class __multiple_inheritance ExtensionContext;
    class __multiple_inheritance ExternalInterface;
}}
namespace Classes { namespace fl_gfx {
    class __multiple_inheritance DisplayObjectEx;
    class __multiple_inheritance Extensions;
    class __multiple_inheritance FocusManager;
    class __multiple_inheritance GamePad;
    class __multiple_inheritance IMEEx;
    class __multiple_inheritance InteractiveObjectEx;
    class __multiple_inheritance SystemEx;
    class __multiple_inheritance TextFieldEx;
}}
namespace Classes { namespace fl_sensors { class __multiple_inheritance Accelerometer; }}
namespace Classes { namespace fl_system {
    class __multiple_inheritance ApplicationDomain;
    class __multiple_inheritance Capabilities;
    class __multiple_inheritance IME;
    class __multiple_inheritance SecurityDomain;
    class __multiple_inheritance System;
}}
namespace Classes { namespace fl_text { class __multiple_inheritance Font; }}
namespace Classes { namespace fl_ui {
    class __multiple_inheritance Keyboard;
    class __multiple_inheritance Mouse;
    class __multiple_inheritance Multitouch;
}}
namespace Classes { namespace fl_utils { class __multiple_inheritance ByteArray; }}
namespace Instances { class __multiple_inheritance FunctionBase; }
namespace Instances { namespace fl {
    class __multiple_inheritance Array;
    class __multiple_inheritance Date;
    class __multiple_inheritance Domain;
    class __multiple_inheritance Error;
    class __multiple_inheritance GlobalObjectCPP;
    class __multiple_inheritance Object;
    class __multiple_inheritance QName;
    class __multiple_inheritance RegExp;
    class __multiple_inheritance XML;
    class __multiple_inheritance XMLList;
}}
namespace Instances { namespace fl_accessibility { class __multiple_inheritance AccessibilityProperties; }}
namespace Instances { namespace fl_display {
    class __multiple_inheritance Bitmap;
    class __multiple_inheritance BitmapData;
    class __multiple_inheritance DisplayObject;
    class __multiple_inheritance DisplayObjectContainer;
    class __multiple_inheritance FrameLabel;
    class __multiple_inheritance Graphics;
    class __multiple_inheritance GraphicsPath;
    class __multiple_inheritance InteractiveObject;
    class __multiple_inheritance Loader;
    class __multiple_inheritance LoaderInfo;
    class __multiple_inheritance MovieClip;
    class __multiple_inheritance Scene;
    class __multiple_inheritance Shape;
    class __multiple_inheritance SimpleButton;
    class __multiple_inheritance Sprite;
    class __multiple_inheritance Stage;
}}
namespace Instances { namespace fl_events {
    class __multiple_inheritance AccelerometerEvent;
    class __multiple_inheritance AppLifecycleEvent;
    class __multiple_inheritance ErrorEvent;
    class __multiple_inheritance Event;
    class __multiple_inheritance EventDispatcher;
    class __multiple_inheritance FocusEvent;
    class __multiple_inheritance GeolocationEvent;
    class __multiple_inheritance GestureEvent;
    class __multiple_inheritance IMEEvent;
    class __multiple_inheritance IOErrorEvent;
    class __multiple_inheritance KeyboardEvent;
    class __multiple_inheritance MouseEvent;
    class __multiple_inheritance NetStatusEvent;
    class __multiple_inheritance PressAndTapGestureEvent;
    class __multiple_inheritance ProgressEvent;
    class __multiple_inheritance StageOrientationEvent;
    class __multiple_inheritance StatusEvent;
    class __multiple_inheritance TextEvent;
    class __multiple_inheritance TimerEvent;
    class __multiple_inheritance TouchEvent;
    class __multiple_inheritance TransformGestureEvent;
}}
namespace Instances { namespace fl_external { class __multiple_inheritance ExtensionContext; }}
namespace Instances { namespace fl_filters {
    class __multiple_inheritance BevelFilter;
    class __multiple_inheritance BitmapFilter;
    class __multiple_inheritance BlurFilter;
    class __multiple_inheritance ColorMatrixFilter;
    class __multiple_inheritance DisplacementMapFilter;
    class __multiple_inheritance DropShadowFilter;
    class __multiple_inheritance GlowFilter;
}}
namespace Instances { namespace fl_geom {
    class __multiple_inheritance ColorTransform;
    class __multiple_inheritance Matrix;
    class __multiple_inheritance Matrix3D;
    class __multiple_inheritance PerspectiveProjection;
    class __multiple_inheritance Point;
    class __multiple_inheritance Rectangle;
    class __multiple_inheritance Transform;
    class __multiple_inheritance Vector3D;
}}
namespace Instances { namespace fl_gfx {
    class __multiple_inheritance GamePadAnalogEvent;
    class __multiple_inheritance IMECandidateListStyle;
}}
namespace Instances { namespace fl_media {
    class __multiple_inheritance ID3Info;
    class __multiple_inheritance Sound;
    class __multiple_inheritance SoundChannel;
    class __multiple_inheritance SoundTransform;
}}
namespace Instances { namespace fl_net {
    class __multiple_inheritance NetConnection;
    class __multiple_inheritance SharedObject;
    class __multiple_inheritance Socket;
    class __multiple_inheritance URLLoader;
    class __multiple_inheritance URLRequest;
    class __multiple_inheritance URLVariables;
}}
namespace Instances { namespace fl_sensors { class __multiple_inheritance Accelerometer; }}
namespace Instances { namespace fl_system {
    class __multiple_inheritance ApplicationDomain;
    class __multiple_inheritance SecurityDomain;
}}
namespace Instances { namespace fl_text {
    class __multiple_inheritance Font;
    class __multiple_inheritance StaticText;
    class __multiple_inheritance StyleSheet;
    class __multiple_inheritance TextField;
    class __multiple_inheritance TextFormat;
    class __multiple_inheritance TextLineMetrics;
    class __multiple_inheritance TextSnapshot;
}}
namespace Instances { namespace fl_ui {
    class __multiple_inheritance ContextMenu;
    class __multiple_inheritance ContextMenuBuiltInItems;
}}
namespace Instances { namespace fl_utils {
    class __multiple_inheritance ByteArray;
    class __multiple_inheritance Proxy;
    class __multiple_inheritance Timer;
}}
namespace Instances { namespace fl_vec {
    class __multiple_inheritance Vector_String;
    class __multiple_inheritance Vector_double;
    class __multiple_inheritance Vector_int;
    class __multiple_inheritance Vector_object;
    class __multiple_inheritance Vector_uint;
}}

class CheckResult
{
public:
    bool Result;
};

// of the string managers only the way to the empty string is written
class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(reinterpret_cast<ASStringNode*>(pStringManager + 0x40)); }

private:
    void* Builtins[0x41];
    char* pStringManager;
};

// the reference count of script objects
template<int Stat> class RefCountBaseGC
{
public:
    void AddRef()
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release()
    {
        if ((RefCount & 0x3fffff) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    char BeforeRefCount[0x20];
    unsigned int RefCount;
};

// a counted pointer to a script object; a set lowest bit marks a pointer that holds no count
template<class C> class SPtr
{
public:
    SPtr() : pObject(0) {}
    template<class C2> SPtr(const SPtr<C2>& other) : pObject(reinterpret_cast<C*>(other.pObject))
    {
        if (pObject)
            reinterpret_cast<RefCountBaseGC<328>*>(pObject)->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if (reinterpret_cast<size_t>(pObject) & 1)
                pObject = reinterpret_cast<C*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                reinterpret_cast<RefCountBaseGC<328>*>(pObject)->Release();
        }
    }

    C* pObject;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return StringManagerRef; }

private:
    void* vfptr;
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    char AfterStringManagerRef[0x90];   // from GC to ScopeStack
    bool HandleException;
};

// a script value: the low five bits of Flags are its kind
class Value
{
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kThunk, kMethodInd, kVTableInd, kInstanceTraits, kClassTraits, kString, kNamespace, kObject, kClass, kFunction, kThunkFunction };

    Value() : Flags(kUndefined), Bonus(0) {}
    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) { other.AddRef(); }
    ~Value()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
    static const Value& GetUndefined();

    Object* GetObjectA() const { return value.VS._1.VObj; }

    // these store into a value that holds no counted reference
    void AssignUnsafe(bool v) { SetKind(kBoolean); value = VU(v); }
    void AssignUnsafe(long v) { SetKind(kInt); value = VU(v); }
    void AssignUnsafe(unsigned long v) { SetKind(kUInt); value = VU(v); }
    void AssignUnsafe(double v) { SetKind(kNumber); value = VU(v); }
    void AssignUnsafe(const ASString& v);
    void AssignUnsafe(Object* v);
    template<class C> void AssignUnsafe(const SPtr<C>& v)
    {
        SPtr<Object> pobject(v);
        AssignUnsafe(pobject.pObject);
    }

    bool IsNull() const
    {
        const unsigned long kind = Flags & 0x1f;
        return ((kind >= kObject && kind <= kThunkFunction) || kind == kString) && value.VS._1.VObj == 0;
    }

    CheckResult Convert2Number(double& result) const;
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;
    CheckResult Convert2String(ASString& result) const;
    bool Convert2Boolean() const;

private:
    bool IsRefCounted() const { return static_cast<int>(Flags & 0x1f) > kClassTraits; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseInternal();
    void ReleaseWeakRef();
    void SetKind(KindType k) { Flags = (Flags & ~0x1ful) | k; }

    union V1U
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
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
        VU(bool v) { VS._1.VBool = v; }
        VU(long v) { VS._1.VInt = v; }
        VU(unsigned long v) { VS._1.VUInt = v; }
        VU(double v) { VNumber = v; }

        double VNumber;
        VStruct VS;
    };

    unsigned long Flags;
    void* Bonus;   // union Extra
    VU value;
};

// the value that a result or an argument has before it is set
template<class T> struct DefaultValue { static T Get(VM&) { return T(); } };
template<> struct DefaultValue<double> { static double Get(VM&) { return NumberUtil::NaN(); } };
template<> struct DefaultValue<ASString> { static ASString Get(VM& vm) { return vm.GetStringManager().CreateEmptyString(); } };
template<> struct DefaultValue<Value> { static Value Get(VM&) { return Value::GetUndefined(); } };

// the result of a script method: stored into Result when the method is done
template<class R> class UnboxArgV0
{
public:
    UnboxArgV0(VM& vm, Value& result) : Vm(vm), Result(result), r(DefaultValue<R>::Get(Vm)) {}
    ~UnboxArgV0()
    {
        if (!Vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& Vm;
    Value& Result;
    R r;
};
// a result that is a script value itself needs no copy
template<> class UnboxArgV0<Value>
{
public:
    UnboxArgV0(VM& vm, Value& result) : Vm(vm), r(result) {}

    VM& Vm;
    Value& r;
};
template<> class UnboxArgV0<const Value>
{
public:
    UnboxArgV0(VM& vm, Value& result) : Vm(vm), r(result) {}

    VM& Vm;
    const Value& r;
};

// how an argument arrives in C++
inline void UnboxValue(const Value& v, double& arg) { v.Convert2Number(arg); }
inline void UnboxValue(const Value& v, long& arg) { v.Convert2Int32(arg); }
inline void UnboxValue(const Value& v, unsigned long& arg) { v.Convert2UInt32(arg); }
inline void UnboxValue(const Value& v, bool& arg) { arg = v.Convert2Boolean(); }
inline void UnboxValue(const Value& v, ASString& arg)
{
    if (v.IsNull())
        arg.SetNull();
    else
        v.Convert2String(arg);
}

// the type records of the script classes that occur as arguments
struct TypeInfo;
namespace Impl { void CoerceInternal(VM& vm, const TypeInfo& target_type, Value& result, const Value& value); }
namespace fl { extern const TypeInfo ClassTI, ArrayTI; }
namespace fl_accessibility { extern const TypeInfo AccessibilityPropertiesTI; }
namespace fl_display { extern const TypeInfo BitmapDataTI, DisplayObjectTI, InteractiveObjectTI, SpriteTI; }
namespace fl_events { extern const TypeInfo EventTI; }
namespace fl_geom { extern const TypeInfo ColorTransformTI, MatrixTI, Matrix3DTI, PerspectiveProjectionTI, PointTI, RectangleTI, TransformTI, Vector3DTI; }
namespace fl_gfx { extern const TypeInfo IMECandidateListStyleTI; }
namespace fl_media { extern const TypeInfo SoundTransformTI; }
namespace fl_net { extern const TypeInfo URLRequestTI; }
namespace fl_text { extern const TypeInfo StyleSheetTI, TextFieldTI, TextFormatTI; }
namespace fl_ui { extern const TypeInfo ContextMenuBuiltInItemsTI; }
namespace fl_utils { extern const TypeInfo ByteArrayTI; }
namespace fl_vec { extern const TypeInfo Vector_doubleTI, Vector_objectTI; }
template<class C> struct ScriptType;
template<> struct ScriptType<Class> { static const TypeInfo& Get() { return fl::ClassTI; } };
template<> struct ScriptType<Instances::fl::Array> { static const TypeInfo& Get() { return fl::ArrayTI; } };
template<> struct ScriptType<Instances::fl_accessibility::AccessibilityProperties> { static const TypeInfo& Get() { return fl_accessibility::AccessibilityPropertiesTI; } };
template<> struct ScriptType<Instances::fl_display::BitmapData> { static const TypeInfo& Get() { return fl_display::BitmapDataTI; } };
template<> struct ScriptType<Instances::fl_display::DisplayObject> { static const TypeInfo& Get() { return fl_display::DisplayObjectTI; } };
template<> struct ScriptType<Instances::fl_display::InteractiveObject> { static const TypeInfo& Get() { return fl_display::InteractiveObjectTI; } };
template<> struct ScriptType<Instances::fl_display::Sprite> { static const TypeInfo& Get() { return fl_display::SpriteTI; } };
template<> struct ScriptType<Instances::fl_events::Event> { static const TypeInfo& Get() { return fl_events::EventTI; } };
template<> struct ScriptType<Instances::fl_geom::ColorTransform> { static const TypeInfo& Get() { return fl_geom::ColorTransformTI; } };
template<> struct ScriptType<Instances::fl_geom::Matrix> { static const TypeInfo& Get() { return fl_geom::MatrixTI; } };
template<> struct ScriptType<Instances::fl_geom::Matrix3D> { static const TypeInfo& Get() { return fl_geom::Matrix3DTI; } };
template<> struct ScriptType<Instances::fl_geom::PerspectiveProjection> { static const TypeInfo& Get() { return fl_geom::PerspectiveProjectionTI; } };
template<> struct ScriptType<Instances::fl_geom::Point> { static const TypeInfo& Get() { return fl_geom::PointTI; } };
template<> struct ScriptType<Instances::fl_geom::Rectangle> { static const TypeInfo& Get() { return fl_geom::RectangleTI; } };
template<> struct ScriptType<Instances::fl_geom::Transform> { static const TypeInfo& Get() { return fl_geom::TransformTI; } };
template<> struct ScriptType<Instances::fl_geom::Vector3D> { static const TypeInfo& Get() { return fl_geom::Vector3DTI; } };
template<> struct ScriptType<Instances::fl_gfx::IMECandidateListStyle> { static const TypeInfo& Get() { return fl_gfx::IMECandidateListStyleTI; } };
template<> struct ScriptType<Instances::fl_media::SoundTransform> { static const TypeInfo& Get() { return fl_media::SoundTransformTI; } };
template<> struct ScriptType<Instances::fl_net::URLRequest> { static const TypeInfo& Get() { return fl_net::URLRequestTI; } };
template<> struct ScriptType<Instances::fl_text::StyleSheet> { static const TypeInfo& Get() { return fl_text::StyleSheetTI; } };
template<> struct ScriptType<Instances::fl_text::TextField> { static const TypeInfo& Get() { return fl_text::TextFieldTI; } };
template<> struct ScriptType<Instances::fl_text::TextFormat> { static const TypeInfo& Get() { return fl_text::TextFormatTI; } };
template<> struct ScriptType<Instances::fl_ui::ContextMenuBuiltInItems> { static const TypeInfo& Get() { return fl_ui::ContextMenuBuiltInItemsTI; } };
template<> struct ScriptType<Instances::fl_utils::ByteArray> { static const TypeInfo& Get() { return fl_utils::ByteArrayTI; } };
template<> struct ScriptType<Instances::fl_vec::Vector_double> { static const TypeInfo& Get() { return fl_vec::Vector_doubleTI; } };
template<> struct ScriptType<Instances::fl_vec::Vector_object> { static const TypeInfo& Get() { return fl_vec::Vector_objectTI; } };

template<class T> struct ArgumentStorage { typedef T Type; };
template<class T> struct ArgumentStorage<const T&> { typedef T Type; };

// the default of an argument that the script left out
template<class A0> struct DefArgs1
{
    typedef typename ArgumentStorage<A0>::Type Type0;
    DefArgs1(const Type0& a0) : _0(a0) {}

    Type0 _0;
};

// the result and the argument of a script method
template<class R, class A0> class UnboxArgV1 : public UnboxArgV0<R>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<A0>& da) : UnboxArgV0<R>(vm, result), a0(da._0)
    {
        if (argc > 0)
            UnboxValue(argv[0], a0);
    }

    typename ArgumentStorage<A0>::Type a0;
};

// an object argument is first converted to its script class
template<class R, class C> class UnboxArgV1<R, C*> : public UnboxArgV0<R>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<C*>& da) : UnboxArgV0<R>(vm, result), a0(da._0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, ScriptType<C>::Get(), v, argv[0]);
            a0 = reinterpret_cast<C*>(v.GetObjectA());
        }
    }

    C* a0;
};
// an argument that is a script value itself is not copied
template<class R> class UnboxArgV1<R, const Value&> : public UnboxArgV0<R>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<const Value&>& da) : UnboxArgV0<R>(vm, result), a0(argc > 0 ? argv[0] : da._0) {}

    const Value& a0;
};

template<class C, int N, class R> struct ThunkFunc0
{
    typedef void (C::*TMethod)(R&);
    static const TMethod Method;
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

template<class C, int N, class R> void ThunkFunc0<C, N, R>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned int, const Value*)
{
    C* pObject = reinterpret_cast<C*>(_this.GetObjectA());
    UnboxArgV0<R> args(vm, result);
    (pObject->*Method)(args.r);
}

template<class C, int N, class R, class A0> struct ThunkFunc1
{
    typedef void (C::*TMethod)(R&, A0);
    static const TMethod Method;
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

template<class C, int N, class R, class A0> void ThunkFunc1<C, N, R, A0>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    C* pObject = reinterpret_cast<C*>(_this.GetObjectA());
    DefArgs1<A0> da(DefaultValue<typename ArgumentStorage<A0>::Type>::Get(vm));
    UnboxArgV1<R, A0> args(vm, result, argc, argv, da);
    if (!vm.IsException())
        (pObject->*Method)(args.r, args.a0);
}

}}}   // namespace Scaleform::GFx::AS3
