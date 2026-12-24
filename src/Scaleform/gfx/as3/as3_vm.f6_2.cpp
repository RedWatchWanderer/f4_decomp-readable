// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <string.h>
#include <stdlib.h>

// @f4 0x1420bf030
namespace ns_Scaleform_GFx_AS3_AvmTextField_ProceedImageSubstitution {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_AvmTextField.cpp, AvmTextField::ProceedImageSubstitution (line 305)
// src: Scaleform GFx 4.3.28, AS3_Value.h/.cpp (Value, CheckResult), AS3_Object.h/.cpp (Multiname),
//      Abc/AS3_Abc_Type.h (SPtr), AS3_GC.h (RefCountBaseGC), GFx_ASString.h, Kernel/SF_RefCount.h,
//      Render/Text/Text_Core.h (ImageDesc), Text_DocView.h (ImageSubstitutor), GFx_ImageCreator.h
// src: PC_PDB_2019 0x1420bf030

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned long UInt32;
typedef long SInt32;
typedef unsigned char UByte;
typedef unsigned char UInt8;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void vf11();
    virtual void Free(void* p);
    virtual void vf13();
    virtual void vf14();
    virtual MemoryHeap* GetAllocHeap(const void* p);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct MemAddressStub;
typedef MemAddressStub* MemAddressPtr;

class Memory
{
public:
    static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    static void* Alloc(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static MemoryHeap* GetHeapByAddress(const void* p) { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(p); }
};

inline UPInt SFstrlen(const char* str)
{
    return strlen(str);
}

namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static void Prefetch(const void * p, int offset)
    {
        return _mm_prefetch( (const char*)p + offset, _MM_HINT_T1 );
    }

    template<class T>
    static void PrefetchObj( const T * obj )
    {
        static const int cacheLineSize = 32;
        switch((sizeof(T)-1)/cacheLineSize)
        {
            default:
            case 7: Prefetch(obj, 7*cacheLineSize);
            case 6: Prefetch(obj, 6*cacheLineSize);
            case 5: Prefetch(obj, 5*cacheLineSize);
            case 4: Prefetch(obj, 4*cacheLineSize);
            case 3: Prefetch(obj, 3*cacheLineSize);
            case 2: Prefetch(obj, 2*cacheLineSize);
            case 1: Prefetch(obj, 1*cacheLineSize);
            case 0: Prefetch(obj, 0*cacheLineSize);
        }
    }
};

} // SSE

typedef SSE::InstructionSet IS;

} // SIMD

template<int Stat>
class NewOverrideBase
{
public:
    void* operator new(UPInt sz) { void* p = Memory::Alloc(sz); return p; }
    void operator delete(void* p) { Memory::Free(p); }
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
    int RefCount;
};

class RefCountNTSImplCore
{
protected:
    mutable int RefCount;

public:
    RefCountNTSImplCore() : RefCount(1) { }
    virtual ~RefCountNTSImplCore();
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const { RefCount++; }
    void Release() const;
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    RefCountBaseStatImpl() { }

    void* operator new(UPInt sz, MemAddressPtr adr);
    void operator delete(void* p);
    void operator delete(void* p, MemAddressPtr);
};

template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
public:
    enum { StatType = Stat };
    RefCountBaseNTS() : RefCountBaseStatImpl<RefCountNTSImpl, Stat>() { }
};

template<class C>
class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C& robj) : pObject(&robj) {}
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() { if (pObject) pObject->Release(); }
    const Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    const Ptr<C>& operator=(C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator=(C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

    UPInt Capacity;
};

template<class T, int SID> struct AllocatorLH {};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}

    T*          Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    ArrayData()
        : BaseType() { }
};

template<class ArrayData>
class ArrayBase
{
public:
    ArrayBase()
        : Data() {}

protected:
    ArrayData   Data;
};

template<class T, int SID=2, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >       BaseType;

    ArrayLH() : BaseType() {}
};

class LogMessageId
{
    int Id;
public:
    LogMessageId(int id = 0) : Id(id) {}
    LogMessageId(const LogMessageId& other) : Id(other.Id) {}
};
void LogDebugMessage(LogMessageId id, const char* fmt, ...);
enum { Log_Warning = 0x21000 };

class StringBuffer
{
    char* pData;
    UPInt Size;
    UPInt BufferSize;
    UPInt GrowSize;
    mutable bool LengthIsSize;
    MemoryHeap* pHeap;

public:
    StringBuffer(MemoryHeap* pheap = Memory::GetGlobalHeap());
    ~StringBuffer();
    const char* ToCStr() const { return (pData) ? pData : ""; }
};

namespace UTF8Util {
    UPInt DecodeString(wchar_t* pbuff, const char* putf8str, SPInt bytesLen = -1);
}

namespace Render {

template <typename T> T TwipsToPixels(T x) { return T((x) / T(20.)); }
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
template <> inline double TwipsToPixels(double x) { return x * 0.05;  }

struct ImageRect
{
    int x1, y1, x2, y2;
    unsigned Width() const { return x2 - x1; }
    unsigned Height() const { return y2 - y1; }
};

template<typename T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];

    inline Matrix2x4();
    void SetIdentity();
    Matrix2x4& AppendScaling(T sx, T sy);
    inline Matrix2x4& AppendTranslation(T sx, T sy);
};

template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}

template<typename T>
inline Matrix2x4<T>& Matrix2x4<T>::AppendTranslation(T dx, T dy)
{
    M[0][3] += dx;
    M[1][3] += dy;
    return *this;
}

template<typename T>
void Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}

typedef Matrix2x4<float> Matrix2F;

class ImageBase
{
public:
    enum ImageType { Type_ImageBase, Type_Image };
    virtual ~ImageBase();
    virtual void AddRef();
    virtual void Release();
    virtual ImageType GetImageType() const;
    virtual void Reserved4();
    virtual void Reserved5();
    virtual ImageRect GetRect() const;
};

class Image : public ImageBase {};
class ImageSource : public Image {};

namespace Text {

struct ImageDesc : public RefCountBaseNTS<ImageDesc, 74>
{
    typedef Matrix2F MatrixType;

    Ptr<Image> pImage;
    float BaseLineX, BaseLineY;
    float ScreenWidth, ScreenHeight;
    MatrixType Matrix;

    ImageDesc() : BaseLineX(0), BaseLineY(0), ScreenWidth(0), ScreenHeight(0) {}
};

class DocView
{
public:
    struct ImageSubstitutor : public NewOverrideBase<74>
    {
        struct Element
        {
            wchar_t SubString[20];
            Ptr<ImageDesc> pImageDesc;
            UByte SubStringLen;
        };
        ArrayLH<Element> Elements;

        void AddImageDesc(const Element& elem);
    };

    ImageSubstitutor* CreateImageSubstitutor()
    {
        if (!pImageSubstitutor)
            pImageSubstitutor = new ImageSubstitutor;
        return pImageSubstitutor;
    }
    void SetCompleteReformatReq() { RTFlags |= RTFlags_CompleteReformatReq; }

    enum
    {
        RTFlags_ReformatReq = 0x1,
        RTFlags_CompleteReformatReq = 0x2
    };

    char pad0[0x30];
    ImageSubstitutor* pImageSubstitutor;
    char pad1[0x14b - 0x38];
    UInt8 RTFlags;
};

} // namespace Text
} // namespace Render

namespace GFx {

class ASStringManager;

struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;

    ASStringManager* GetManager() const { return pManager; }

    void    AddRef()
    {
        RefCount++;
    }
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
    bool    IsNull() const;
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other): pNode(other.pNode) {}

    ASStringNode*  pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode *pnode)
    : ASStringNodeHolder(pnode)
    {
    }
    ASConstString(const ASConstString& other)
    : ASStringNodeHolder(other)
    {
    }

public:
    const char* ToCStr() const          { return pNode->pData; }
    unsigned    GetSize() const         { return pNode->Size; }
    bool        IsEmpty() const         { return pNode->Size == 0; }
    bool        IsNull() const;
    ASStringNode*       GetNode() const    { return pNode; }
    ASStringManager*    GetManager() const { return pNode->GetManager(); }
    unsigned        GetLength() const;
    ASStringNode*   SubstringNode(int start, int end) const;
    char operator [] (unsigned index) const
    {
        return pNode->pData[index];
    }
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode *pnode)
    : ASConstString(pnode)
    {
        pNode->AddRef();
    }

    ASString(const ASString& src)
    : ASConstString(src)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
    ASString    Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
};

class ASStringManager
{
public:
    char pad[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;

    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

    ASString   CreateConstString(const char *pstr)
    {
        return ASString(CreateConstStringNode(pstr, SFstrlen(pstr), 0));
    }
    ASStringNode*  CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
};

inline
bool ASStringNode::IsNull() const
{
    return this == pManager->GetNullStringNode();
}

inline
bool ASConstString::IsNull() const
{
    return pNode == GetManager()->GetNullStringNode();
}

class ASStringBuiltinManager
{
    ASStringNodeHolder  Builtins[65];
    ASStringManager*    pStringManager;
public:
    ASString        CreateConstString(const char *pstr) const       { return pStringManager->CreateConstString(pstr); }
    ASString        CreateEmptyString() const                       { return ASString(pStringManager->GetEmptyStringNode()); }
};

class Resource
{
public:
    virtual ~Resource();
    virtual void Reserved1();
    virtual unsigned GetResourceType() const;
    void AddRef();
    void Release();
    int RefCount;
    void* pLib;
};

class ImageResource : public Resource
{
public:
    Render::ImageBase* pImage;
    Render::ImageBase* GetImage() const { return pImage; }
};

class Log;
class FileOpener;
class ImageFileHandlerRegistry;
class Movie;

class ImageCreateInfo
{
public:
    enum CreateType
    {
        Create_Protocol,
        Create_FileImage,
        Create_ExportImage,
        Create_SourceImage
    };
    CreateType      Type;
    MemoryHeap*     pHeap;
    unsigned        Use;
    unsigned        RUse;
    Log*            pLog;
    FileOpener*     pFileOpener;
    ImageFileHandlerRegistry* pIFHRegistry;
    Movie*          pMovie;

    ImageCreateInfo(CreateType type, MemoryHeap* heap = 0, unsigned imageUse = 1,
                    unsigned resourceUse = 1)
    : Type(type), pHeap(heap), Use(imageUse), RUse(resourceUse),
      pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0)
    {
    }
};

class String;

class ImageCreator : public RefCountVImpl
{
public:
    virtual Render::Image* LoadProtocolImage(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* LoadImageFile(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* LoadExportedImage(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* CreateImage(const ImageCreateInfo& info, Render::ImageSource* source);
};

class StateBag
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void SetState(int state, RefCountVImpl* pstate);
    virtual RefCountVImpl* GetStateAddRef(int state) const;

    inline Ptr<ImageCreator> GetImageCreator() const;
};

inline Ptr<ImageCreator> StateBag::GetImageCreator() const
{
    return *(ImageCreator*)GetStateAddRef(14);
}

class MovieDef : public Resource, public StateBag
{
};

class MovieDefImpl : public MovieDef
{
};

template<class Derived>
class LogBase
{
public:
    virtual ~LogBase();
    void LogScriptWarning(const char* pfmt, ...) const;
};

class DisplayObjectBaseRoot
{
public:
    virtual ~DisplayObjectBaseRoot();
    virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5();
    virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25();
    virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf30();
    virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39(); virtual void vf40();
    virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44(); virtual void vf45();
    virtual void vf46(); virtual void vf47(); virtual void vf48(); virtual void vf49(); virtual void vf50();
    virtual void vf51(); virtual void vf52(); virtual void vf53(); virtual void vf54(); virtual void vf55();
    virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59(); virtual void vf60();
    virtual void vf61(); virtual void vf62(); virtual void vf63(); virtual void vf64(); virtual void vf65();
    virtual MovieDefImpl* GetResourceMovieDef() const;
    int RefCount;
    void* pWeakProxy;
};

class DisplayObjectBase : public DisplayObjectBaseRoot, public LogBase<DisplayObjectBase>
{
};

class DisplayObject : public DisplayObjectBase
{
public:
    ASString GetName() const;
};

class TextField : public DisplayObject
{
public:
    Render::Text::DocView::ImageSubstitutor* CreateImageSubstitutor() { return pDocument->CreateImageSubstitutor(); }
    void ForceCompleteReformat() { pDocument->SetCompleteReformatReq(); }
    void AddIdImageDescAssoc(const char* idStr, Render::Text::ImageDesc* pdesc);
    void SetDirtyFlag();

    char pad[0xe0 - 0x20];
    Render::Text::DocView* pDocument;
};

namespace AS3 {

typedef ASStringBuiltinManager StringManager;

class WeakProxy
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            Memory::Free(this);
    }
    int RefCount;
};

class Object;
class Class;
class ThunkInfo;
class Traits;
class VM;
class VMAppDomain;
class Multiname;
namespace Instances { class Function; class ThunkFunction; namespace fl { class Namespace; } }
namespace InstanceTraits { class Traits; }
namespace ClassTraits { class Traits; }

class CheckResult
{
public:
    CheckResult(bool r)
        : Result(r)
    {
    }
    CheckResult(const CheckResult& other)
        : Result(other.Result)
    {
    }
    ~CheckResult()
    {
    }

public:
    operator bool() const
    {
        return Result;
    }
    void DoNotCheck() const
    {
    }

    CheckResult& operator =(bool v)
    {
        Result = v;
        return *this;
    }

private:
    CheckResult& operator =(const CheckResult& other);

private:
    bool Result;
};

template <int Stat>
class RefCountBaseGC
{
    enum
    {
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0
    };

    void Increment() const
    {
        ++RefCount;
    }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }

public:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
    inline void Release() const;

private:
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    unsigned Decrement() const
    {
        return ((--RefCount) & Mask_RefCount);
    }
    void ReleaseInternal() const;

protected:
    virtual ~RefCountBaseGC();

    void*    pRCC;
    void*    pNext;
    void*    pPrev;

    mutable UInt32 RefCount;
};

template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;

    Decrement();
    ReleaseInternal();
}

class GASRefCountBase : public RefCountBaseGC<328>
{
};

template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;

public:
    SPtr(ObjType* v = 0)
        : pObject(v)
    {
        AddRef();
    }
    SPtr(const SPtr<ObjType>& other)
        : pObject(other.pObject)
    {
        AddRef();
    }
    ~SPtr();

public:
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
    SelfType& SetPtr(ObjType* p);

    ObjType* operator->() const
    {
        return pObject;
    }
    ObjType& operator*() const
    {
        return *pObject;
    }
    ObjType*  GetPtr() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }

private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }

private:
    mutable ObjType* pObject;
};

enum BuiltinTraitsType
{
    Traits_QName = 12
};

class Traits
{
public:
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsInstanceTraits() const { return (~IsClass & 1) != 0; }

    char pad0[0x70];
    UInt8 b0 : 1;
    UInt8 b1 : 1;
    UInt8 b2 : 1;
    UInt8 b3 : 1;
    UInt8 b4 : 1;
    UInt8 IsClass : 1;
    char pad1[4];
    BuiltinTraitsType TraitsType;
};

class Object : public GASRefCountBase
{
public:
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual CheckResult GetProperty(const Multiname& prop_name, class Value& value);

    Traits& GetTraits() const { return *pTraits; }

    Traits* pTraits;
};

namespace Instances { namespace fl {

class Namespace : public GASRefCountBase
{
};

class QName : public Object
{
public:
    const ASString& GetLocalName() const { return LocalName; }

    char pad[0x10];
    ASString LocalName;
    SPtr<Namespace> Ns;
};

} // namespace fl

namespace fl_display {

class BitmapData : public Object
{
public:
    ImageResource* GetImageResource();
};

} // namespace fl_display
} // namespace Instances

class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure
    };

    typedef double Number;

    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value)
    {
        other.AddRef();
    }

    Value() : Flags(kUndefined)
    {
    }

    inline Value(const ASString& v);

    ~Value()
    {
        Release();
    }

    inline void AssignUnsafe(const Value& other);
    inline void Assign(const ASString& v);
    Value& operator =(const ASString& v) { Assign(v); return *this; }

    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }

    static bool IsString(const KindType k) { return k == kString; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }

    ASString AsString() const
    {
        return ASString(value);
    }
    Object* GetObject() const
    {
        return value.VS._1.VObj;
    }
    ASStringNode* GetStringNode() const
    {
        return value;
    }

    CheckResult Convert2NumberInline(Number& result) const;
    CheckResult Convert2Number(Number& result) const
    {
        return Convert2NumberInline(result);
    }
    CheckResult Convert2String(ASString& result) const;
    CheckResult Convert2String(StringBuffer& result) const;
    inline CheckResult ToStringValue(StringManager& sm);

private:
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

    void SetWeakRef(bool v = true)
    {
        Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask);
    }
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }

    void AddRefString() const
    {
        value.VS._1.VStr->AddRef();
    }
    inline void AddRefObject() const;
    inline void AddRefClosure() const;
    inline void AddRefInternal() const;
    inline void ReleaseInternal();

    inline void AddRefWeakRef() const;
    inline void ReleaseWeakRef();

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

private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}

        WeakProxy* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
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
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }

    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }

    public:
        double  VNumber;
        VStruct VS;
    };

private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};

inline
void Value::AddRefObject() const
{
    if (value.VS._1.VObj)
        value.VS._1.VObj->AddRef();
}

inline
void Value::AddRefClosure() const
{
    if (value.VS._2.VObj)
        value.VS._2.VObj->AddRef();
}

inline void Value::AddRefInternal() const
{
    KindType k = GetKind();
    switch(k)
    {
    case kString:
        AddRefString();
        break;
    case kClass:
    case kFunction:
    case kThunkFunction:
    case kObject:
    case kNamespace:
        AddRefObject();
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        AddRefClosure();
        break;
    default:
        break;
    }
}

inline void Value::ReleaseInternal()
{
    const Value::KindType kind = GetKind();
    switch(kind)
    {
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        {
            Instances::fl::Namespace* ns = value.VS._1.VNs;

            if ((UPInt)ns & 1)
                value.VS._1.VNs = (Instances::fl::Namespace*)((UPInt)ns - 1);
            else if (ns)
                ns->Release();
        }

        break;
    case kClass:
    case kFunction:
    case kThunkFunction:
    case kObject:
        {
            Object* obj = value.VS._1.VObj;

            if ((UPInt)obj & 1)
                value.VS._1.VObj = (Object*)((UPInt)obj - 1);
            else if (obj)
                obj->Release();
        }

        break;
    case kThunkClosure:
    case kVTableIndClosure:
        {
            Object* obj = value.VS._2.VObj;

            if ((UPInt)obj & 1)
                value.VS._2.VObj = (Object*)((UPInt)obj - 1);
            else if (obj)
                obj->Release();
        }

        break;
    default:
        break;
    }
}

inline void Value::AddRefWeakRef() const
{
    Bonus.pWeakProxy->AddRef();
}

inline void Value::ReleaseWeakRef()
{
    Bonus.pWeakProxy->Release();

    Bonus.pWeakProxy = 0;
    value.VS._1.VObj = 0;
    value.VS._2.VObj = 0;

    SetWeakRef(false);
    SetKind(kUndefined);
}

inline Value::Value(const ASString& v)
: Flags(kString)
, value(v.GetNode())
{
    if (v.IsNull())
    {
        value = (ASStringNode*)0;
        SetKind(kObject);
    }
    else
        AddRefString();
}

inline void Value::AssignUnsafe(const Value& other)
{
    if (&other != this)
    {
        SIMD::IS::PrefetchObj(&other);
        memcpy(this, &other, sizeof(Value));
        AddRef();
    }
}

inline void Value::Assign(const ASString& v)
{
    Release();
    if (v.IsNull())
    {
        value = (ASStringNode*)0;
        SetKind(kObject);
    }
    else
    {
        SetKind(kString);
        value = v.GetNode();
        AddRefString();
    }
}

inline CheckResult Value::ToStringValue(StringManager& sm)
{
    CheckResult rc = true;
    ASString r = sm.CreateEmptyString();

    if (Convert2String(r))
        *this = r;
    else
        rc = false;

    return rc;
}

inline bool IsQNameObject(const Value& v)
{
    bool result = false;

    if (v.IsObject() && v.GetObject())
    {
        Traits& tr = v.GetObject()->GetTraits();

        if (tr.GetTraitsType() == Traits_QName && tr.IsInstanceTraits())
            result = true;
    }

    return result;
}

namespace Abc
{
    enum MultinameKindBits { MN_NS_Qualified = 0x00, MN_NS_Runtime = 0x01, MN_NS_Multi = 0x02, MN_NS_Mask = 0x03, MN_NameLate = 0x04, MN_Attr = 0x08 };
    enum MultinameKind
    {
        MN_QName = MN_NS_Qualified
    };
}

class Multiname
{
public:
    inline Multiname(Instances::fl::Namespace& ns, const Value& name);
    ~Multiname();

    Abc::MultinameKind GetKind() const
    {
        return Kind;
    }
    void SetAttr(bool flag = true)
    {
        Kind = static_cast<Abc::MultinameKind>((Kind & ~Abc::MN_Attr) | (-static_cast<int>(flag) & Abc::MN_Attr));
    }

protected:
    inline void SetRTNameUnsafe(const Value& nameVal);

private:
    inline void SetFromQName(const Value& nameVal);
    inline void PostProcessName(const bool fromQName);

    void setKind(Abc::MultinameKind kind)
    {
        Kind = kind;
    }

private:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

inline Multiname::Multiname(Instances::fl::Namespace& ns, const Value& name)
: Kind(Abc::MN_QName)
, Obj(&ns)
{
    SetRTNameUnsafe(name);
}

inline void Multiname::PostProcessName(const bool fromQName)
{
    if (Name.IsString() && !fromQName)
    {
        const ASString name = Name.AsString();

        if (!name.IsEmpty() && name[0] == '@')
        {
            SetAttr();
            Name = name.Substring(1, name.GetSize());
        }
    }
}

inline void Multiname::SetFromQName(const Value& nameVal)
{
    Instances::fl::QName* qn = static_cast<Instances::fl::QName*>(nameVal.GetObject());

    Name = qn->GetLocalName();
    PostProcessName(true);

    Obj = qn->Ns;

    setKind((Abc::MultinameKind)(GetKind() & ~Abc::MN_NameLate & ~Abc::MN_NS_Multi));
}

inline void Multiname::SetRTNameUnsafe(const Value& nameVal)
{
    if (IsQNameObject(nameVal))
        SetFromQName(nameVal);
    else
    {
        Name.AssignUnsafe(nameVal);
        PostProcessName(false);
    }
}

class VM
{
public:
    char pad0[0x10];
    StringManager& StringManagerRef;
    char pad1[0x1a0 - 0x18];
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;

    StringManager& GetStringManager() const
    {
        return StringManagerRef;
    }
    Instances::fl::Namespace& GetPublicNamespace() const
    {
        return *PublicNamespace;
    }
    VMAppDomain& GetCurrentAppDomain() const
    {
        return *CurrentDomain;
    }
    bool IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain);
};

class AvmTextField
{
public:
    char pad[0x18];
    DisplayObject* pDispObj;

    TextField* GetTextField() const
    {
        return static_cast<TextField*>(pDispObj);
    }
    ASString GetName() const { return pDispObj->GetName(); }
    void SetDirtyFlag() { GetTextField()->SetDirtyFlag(); }

    void ProceedImageSubstitution(VM& vm, int idx, const Value& ve);
};

void AvmTextField::ProceedImageSubstitution(VM& vm, int idx, const Value& ve)
{
    using namespace Render;

    if (ve.IsObject())
    {
        TextField* ptextField = GetTextField();
        Object* peobj = static_cast<Object*>(ve.GetObject());
        Value val;
        Text::DocView::ImageSubstitutor* pimgSubst = ptextField->CreateImageSubstitutor();
        if (!pimgSubst)
            return;
        Text::DocView::ImageSubstitutor::Element isElem;

        AS3::Multiname mn(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("subString"));
        if (peobj->GetProperty(mn, val))
        {
            val.ToStringValue(vm.GetStringManager()).DoNotCheck();
            ASString str = ASString(val.GetStringNode());
            UPInt wstrLen = str.GetLength();

            if (wstrLen > 15)
            {
                ptextField->LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - length of subString should not exceed 15 characters",
                    GetName().ToCStr(), idx);
                return;
            }
            UTF8Util::DecodeString(isElem.SubString, str.ToCStr(), str.GetSize() + 1);
            isElem.SubStringLen = (UByte)wstrLen;
        }
        else
        {
            ptextField->LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - subString should be specified",
                GetName().ToCStr(), idx);
            return;
        }
        float screenWidth = 0, screenHeight = 0;
        float origWidth = 0, origHeight = 0;
        float baseLineX = 0, baseLineY = 0;
        const char* idStr = 0;
        Ptr<Render::Image> img;

        AS3::Multiname mn1(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("image"));
        if (peobj->GetProperty(mn1, val))
        {
            if (vm.IsOfType(val, "flash.display.BitmapData", vm.GetCurrentAppDomain()))
            {
                Instances::fl_display::BitmapData* pbmpData = static_cast<Instances::fl_display::BitmapData*>(val.GetObject());
                ImageResource* pimgRes = pbmpData->GetImageResource();
                Ptr<MovieDefImpl> md = pDispObj->GetResourceMovieDef();
                if (pimgRes->GetImage()->GetImageType() != Render::ImageBase::Type_ImageBase)
                    img = static_cast<Render::Image*>(pimgRes->GetImage());
                else
                {
                    if (!md->GetImageCreator())
                        LogDebugMessage(Log_Warning, "ImageCreator is null in ProceedImageSubstitution");
                    else
                    {
                        ImageCreateInfo cinfo(ImageCreateInfo::Create_SourceImage, Memory::GetHeapByAddress(this));
                        img = *md->GetImageCreator()->CreateImage(cinfo, static_cast<Render::ImageSource*>(pimgRes->GetImage()));
                    }
                }
                if (img)
                {
                    Render::ImageRect dimr = img->GetRect();
                    origWidth  = (float)dimr.Width();
                    origHeight = (float)dimr.Height();
                    screenWidth  = PixelsToTwips(origWidth);
                    screenHeight = PixelsToTwips(origHeight);
                    if (origWidth == 0 || origHeight == 0)
                    {
                        ptextField->LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - image has one zero dimension",
                            GetName().ToCStr(), idx);
                        return;
                    }
                }
            }
        }
        if (!img)
        {
            ptextField->LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - 'image' is not specified or not a BitmapData",
                GetName().ToCStr(), idx);
            return;
        }
        AS3::Multiname mn2(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("width"));
        if (peobj->GetProperty(mn2, val))
        {
            Value::Number v;
            val.Convert2Number(v).DoNotCheck();
            screenWidth = (float)PixelsToTwips(v);
        }
        AS3::Multiname mn3(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("height"));
        if (peobj->GetProperty(mn3, val))
        {
            Value::Number v;
            val.Convert2Number(v).DoNotCheck();
            screenHeight = (float)PixelsToTwips(v);
        }
        AS3::Multiname mn4(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("baseLineX"));
        if (peobj->GetProperty(mn4, val))
        {
            Value::Number v;
            val.Convert2Number(v).DoNotCheck();
            baseLineX = (float)PixelsToTwips(v);
        }
        AS3::Multiname mn5(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("baseLineY"));
        if (peobj->GetProperty(mn5, val))
        {
            Value::Number v;
            val.Convert2Number(v).DoNotCheck();
            baseLineY = (float)PixelsToTwips(v);
        }
        else
        {
            baseLineY = origHeight - PixelsToTwips(1.0f);
        }
        AS3::Multiname mn6(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("id"));
        StringBuffer sb;
        if (peobj->GetProperty(mn6, val))
        {
            val.Convert2String(sb).DoNotCheck();
            idStr = sb.ToCStr();
        }

        isElem.pImageDesc = *new((MemAddressPtr)ptextField) Text::ImageDesc;
        isElem.pImageDesc->pImage       = img;
        isElem.pImageDesc->BaseLineX    = TwipsToPixels(baseLineX);
        isElem.pImageDesc->BaseLineY    = TwipsToPixels(baseLineY);
        isElem.pImageDesc->ScreenWidth  = screenWidth;
        isElem.pImageDesc->ScreenHeight = screenHeight;
        if (idStr)
            ptextField->AddIdImageDescAssoc(idStr, isElem.pImageDesc);
        isElem.pImageDesc->Matrix.AppendTranslation(-isElem.pImageDesc->BaseLineX, -isElem.pImageDesc->BaseLineY);
        isElem.pImageDesc->Matrix.AppendScaling(isElem.pImageDesc->ScreenWidth/origWidth,
            isElem.pImageDesc->ScreenHeight/origHeight);

        pimgSubst->AddImageDesc(isElem);
        ptextField->ForceCompleteReformat();
        SetDirtyFlag();
    }
}

}}} // Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_ProceedImageSubstitution

// @f4 0x1420d68a0
namespace ns_Scaleform_GFx_AS3_Tracer_SubstituteOpCode {
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (struct, member StatId, the constructor)
struct AllocInfo
{
    AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

    unsigned int StatId;
};

// src: PDB 1.10.155 (class and its slots up to AllocAutoHeap)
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
    virtual void* Alloc(size_t, const AllocInfo*) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
    virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*) = 0;
    virtual void* AllocAutoHeap(const void*, size_t, size_t, const AllocInfo*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Free, Realloc, AllocAutoHeap)
class Memory
{
public:
    static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    static void* Realloc(void* memory, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(memory, newSize); }

    static void* AllocAutoHeap(const void* addr, size_t size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(addr, size, &info);
    }

    static void* AllocInHeap(MemoryHeap* pheap, size_t size, const AllocInfo& info) { return pheap->Alloc(size, &info); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (struct, member Capacity, the size policy functions)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

    size_t GetMinCapacity() const { return 0; }
    size_t GetGranularity() const { return 4; }
    bool NeverShrinking() const { return 0; }

    size_t GetCapacity() const { return Capacity; }
    void SetCapacity(size_t capacity) { Capacity = capacity; }

private:
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the dynamic-heap allocator base: Alloc takes the heap itself, Free and Realloc go to the global heap)
template <int Tag>
class AllocatorBaseDH
{
public:
    enum { StatId = Tag };

    static void* Alloc(const void* pheap, size_t size, const char*, unsigned)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheap, size, AllocInfo(StatId, 0, 0));
    }

    static void* Realloc(void* p, size_t newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }

    static void Free(void* p) { Memory::Free(p); }
};

// src: PDB 1.10.155 (class template, construction and destruction of movable objects)
template <class ElemT>
class ConstructorMov
{
public:
    static void Construct(void* p) { ::new (p) ElemT; }

    static void Construct(void* p, const ElemT& source) { ::new (p) ElemT(source); }

    static void ConstructArray(void* p, size_t count)
    {
        for (size_t i = 0; i < count; ++i)
            Construct(static_cast<ElemT*>(p) + i);
    }

    static void Destruct(ElemT* p) { p->~ElemT(); }

    static void DestructArray(ElemT* p, size_t count)
    {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~ElemT();
    }

    static bool IsMovable() { return true; }
};

// src: PDB 1.10.155 (class template, construction of plain data: a value is stored by assignment)
template <class ElemT>
class ConstructorPOD
{
public:
    static void Construct(void*) {}
    static void Construct(void* p, const ElemT& source) { *static_cast<ElemT*>(p) = source; }
    static void ConstructArray(void*, size_t) {}
    static void Destruct(ElemT*) {}
    static void DestructArray(ElemT*, size_t) {}
    static bool IsMovable() { return true; }
};

// src: PDB 1.10.155 (struct templates, the allocators over those bases)
template <class ElemT, int Tag>
struct AllocatorDH : AllocatorBaseDH<Tag>, ConstructorMov<ElemT>
{
};

template <class ElemT, int Tag>
struct AllocatorDH_POD : AllocatorBaseDH<Tag>, ConstructorPOD<ElemT>
{
};

// src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy; Reserve and ResizeNoConstruct)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ValueType;
    typedef AllocT AllocatorType;
    typedef PolicyT SizePolicyType;

    ArrayDataBase() : Data(0), Size(0), Policy() {}

    ~ArrayDataBase()
    {
        AllocT::DestructArray(Data, Size);
        AllocT::Free(Data);
    }

    size_t GetCapacity() const { return Policy.GetCapacity(); }

    void Reserve(const void* pheapAddr, size_t newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                AllocT::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            size_t gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (AllocT::IsMovable())
                {
                    Data = (ElemT*)AllocT::Realloc(Data, sizeof(ElemT) * newCapacity, "", 0);
                }
                else
                {
                    ElemT* newData = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
                    size_t i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        AllocT::Construct(&newData[i], Data[i]);
                        AllocT::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        AllocT::Destruct(&Data[i]);
                    }
                    AllocT::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;

        if (newSize < oldSize)
        {
            AllocT::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    ElemT* Data;
    size_t Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, the array data with a heap pointer)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataDH : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

    ArrayDataDH(MemoryHeap* heap) : BaseType(), pHeap(heap) {}

    void PushBack(const ElemT& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        AllocT::Construct(this->Data + this->Size - 1, val);
    }

    void Resize(size_t newSize)
    {
        size_t oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PopBack(size_t count = 1) { Resize(this->Size - count); }

    const MemoryHeap* pHeap;
};

// src: PDB 1.10.155 (class template, the resizable array over its data)
template <class ArrayDataT>
class ArrayBase
{
public:
    typedef typename ArrayDataT::ValueType ValueType;

    ArrayBase() : Data() {}
    ArrayBase(MemoryHeap* heap) : Data(heap) {}

    size_t GetSize() const { return Data.Size; }

    void Clear() { Data.Resize(0); }

    void Resize(size_t newSize) { Data.Resize(newSize); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ValueType& Back() { return Data.Data[Data.Size - 1]; }
    const ValueType& Back() const { return Data.Data[Data.Size - 1]; }

    ValueType Pop()
    {
        ValueType t = Back();
        PopBack();
        return t;
    }

    void PopBack(size_t count = 1) { Data.PopBack(count); }

    ValueType& operator[](size_t index) { return Data.Data[index]; }
    const ValueType& operator[](size_t index) const { return Data.Data[index]; }

    ArrayDataT Data;
};

template <class ElemT, int Tag, class PolicyT>
class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
{
public:
    ArrayDH(MemoryHeap* heap) : ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >(heap) {}
};

template <class ElemT, int Tag, class PolicyT>
class ArrayDH_POD : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH_POD<ElemT, Tag>, PolicyT> >
{
public:
    ArrayDH_POD(MemoryHeap* heap) : ArrayBase<ArrayDataDH<ElemT, AllocatorDH_POD<ElemT, Tag>, PolicyT> >(heap) {}
};

template <int Tag>
class AllocatorBaseLH
{
public:
    enum { StatId = Tag };

    static void* Alloc(const void* pheapAddr, size_t size, const char*, unsigned)
    {
        return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(StatId, 0, 0));
    }

    static void* Realloc(void* p, size_t newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }

    static void Free(void* p) { Memory::Free(p); }
};

// src: PDB 1.10.155 (struct template, the general array data: the heap is the array's own address)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

    void Resize(size_t newSize)
    {
        size_t oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const ElemT& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        AllocT::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ElemT, int Tag>
struct AllocatorLH : AllocatorBaseLH<Tag>, ConstructorMov<ElemT>
{
};

template <class ElemT, int Tag>
struct AllocatorLH_POD : AllocatorBaseLH<Tag>, ConstructorPOD<ElemT>
{
};

// src: PDB 1.10.155 (class template, the array of movable objects in the global heap)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
{
};

template <class ElemT, int Tag, class PolicyT>
class ArrayLH_POD : public ArrayBase<ArrayData<ElemT, AllocatorLH_POD<ElemT, Tag>, PolicyT> >
{
};

// src: PDB 1.10.155 (class template, members pData and BitsCount, Set, Clear and IsSet)
template <class AllocT>
class FixedBitSetBase
{
public:
    void Set(unsigned bitIndex) { pData[bitIndex >> 3] |= (1 << (bitIndex & 7)); }

    void Set(unsigned bitIndex, bool st) { (st) ? Set(bitIndex) : Clear(bitIndex); }

    void Clear(unsigned bitIndex) { pData[bitIndex >> 3] &= ~(1 << (bitIndex & 7)); }

    bool IsSet(unsigned bitIndex) const { return (pData[bitIndex >> 3] & (1 << (bitIndex & 7))) != 0; }

protected:
    unsigned char* pData;
    unsigned BitsCount;
};

// src: PDB 1.10.155 (class template, base)
template <int Tag>
class FixedBitSetDH : public FixedBitSetBase<AllocatorDH<unsigned char, Tag> >
{
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignments, GetPtr)
template <class T>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(T* p)
    {
        if (p)
            p->AddRef();
        pObject = p;
    }
    Ptr(const Ptr<T>& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    const Ptr<T>& operator=(T* p)
    {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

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

// src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode, the string creators;
// CreateConstStringNode stays out of line)
class ASString;

class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

    ASString CreateEmptyString();
    ASString CreateConstString(const char* str);
    ASStringNode* CreateConstStringNode(const char* str, size_t length, unsigned long flags);

private:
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
    bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
};

// src: PDB 1.10.155 (class, base, the constructor from a node, the destructor)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

// src: PDB 1.10.155 (the string manager's creators over the built-in string manager's string manager)
inline ASString ASStringManager::CreateEmptyString() { return ASString(&EmptyStringNode); }

inline ASString ASStringManager::CreateConstString(const char* str)
{
    return ASString(CreateConstStringNode(str, strlen(str), 0));
}

namespace AS3
{
template <int Id>
class RefCountCollector;

struct TypeInfo;
extern const TypeInfo Scaleform_GFx_AS3_fl_VerifyErrorTI;   // the verify error's type info (src: PDB 1.10.155)

class Class;
class Object;
class Traits;
class SlotInfo;
class VM;
class VMAppDomain;
class VMFile;
struct ThunkInfo;
class CheckResult;

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits;
}

// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
// Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
// count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
// the PDB lacks the enumerators); the collector links before it are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
    enum States
    {
        State_InUse = 0,
        State_InCycle = 1,
        State_Garbage = 2,
        State_Root = 3,
        State_Removed = 4,
        State_TempInUse = 5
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

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Namespace : public GASRefCountBase
{
public:
    unsigned char unknown028[0x40];
};
}
}

// src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
class WeakProxy : public NewOverrideBase<328>
{
public:
    void AddRef() const { ++RefCount; }

    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }

    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
// GetPtr, AddRef, Release): a pointer with its low bit set holds no reference
template <class T>
class SPtr
{
public:
    SPtr(T* p = 0) : pObject(p) { AddRef(); }
    ~SPtr() { Release(); }

    SPtr& SetPtr(T* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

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

// src: PDB 1.10.155 (class, base)
class Object : public GASRefCountBase
{
public:
    Traits& GetTraits() const { return *pTraits.GetPtr(); }

    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
// enumerators, TraceNullType, GetKind, SetTraceNullType, SetWith, the reference helpers, AddRef,
// AddRefInternal, Release, ReleaseInternal)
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

    enum TraceNullType
    {
        NotNull = 0,
        Null = 1,
        NullOrNot = 2
    };

    Value() : Flags(0), Bonus() {}

    // the library declares the copy constructor, the tracer constructors, AddRef and Release
    // force-inlined (SF_INLINE)
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }

    __forceinline Value(InstanceTraits::Traits& tr, TraceNullType isNull)
        : Flags(kInstanceTraits)
        , value(tr)
    {
        SetTraceNullType(isNull);
        SetWith(false);
    }

    __forceinline Value(ClassTraits::Traits& tr, TraceNullType isNull)
        : Flags(kClassTraits)
        , value(tr)
    {
        SetTraceNullType(isNull);
        SetWith(false);
    }

    // a vtable index closure's kind carries the index and the traits it belongs to
    Value(long v, const Traits& tr, KindType k)
        : Flags(k)
        , value(v, tr)
    {
    }

    // a number of the machine's integer kind
    __forceinline explicit Value(long v)
        : Flags(kInt)
        , value(v)
    {
    }

    ~Value() { Release(); }

    Value& operator=(const Value& other)
    {
        Assign(other);
        return *this;
    }

    // a copy of another value over this one
    void Assign(const Value& other);

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsString() const { return GetKind() == kString; }
    bool IsArtificialClass() const { return (Flags & 0x400) != 0; }
    const Class& AsClass() const;

    static const Value& GetUndefined();
    CheckResult Convert2NumberInline(double& result) const;
    void SetNumber(double v);

    const Traits& GetTraits() const { return *value.VS._2.pTraits; }

    InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.ITr; }
    ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.CTr; }

    static bool IsString(const KindType k) { return k == kString; }
    static bool IsTraits(const KindType k) { return k == kInstanceTraits || k == kClassTraits; }
    bool IsTraits() const { return IsTraits(GetKind()); }
    static bool IsInt(const KindType k) { return k > kBoolean && k < kNumber; }
    bool IsInt() const { return IsInt(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }

    // a null object or string value
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }

    Object* GetObject() const { return value.VS._1.VObj; }
    ASStringNode* GetStringNode() const { return value.VS._1.VStr; }

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
    union V1U
    {
        long VInt;
        ASStringNode* VStr;
        Object* VObj;
        const ThunkInfo* VThunk;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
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
        VU(long v) { VS._1.VInt = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(long v, const Traits& tr)
        {
            VS._1.VInt = v;
            VS._2.pTraits = &tr;
        }

        double VNumber;
        VStruct VS;
    };

    // the weak-reference bit is 0x200, the with bit 0x100, the null-type field the two bits from bit 5
    // (literals, the PDB lacks the enumerators)
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
    void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }
    void SetTraceNullType(TraceNullType v) { Flags = (Flags & ~0x60u) | (static_cast<unsigned long>(v) << 5); }
    void SetWith(bool v) { Flags = (Flags & ~0x100u) | (-static_cast<long>(v) & 0x100); }

    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const
    {
        if (value.VS._1.VObj)
            value.VS._1.VObj->AddRef();
    }

    void AddRefClosure() const
    {
        if (value.VS._2.VObj)
            value.VS._2.VObj->AddRef();
    }

    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            AddRefString();
            break;
        case kNamespace:
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            AddRefObject();
            break;
        case kThunkClosure:
        case kVTableIndClosure:
            AddRefClosure();
            break;
        default:
            break;
        }
    }

    void ReleaseInternal();

    void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
    void ReleaseWeakRef()
    {
        Bonus.pWeakProxy->Release();

        Bonus.pWeakProxy = 0;
        value.VS._1.VObj = 0;
        value.VS._2.VObj = 0;

        SetWeakRef(false);
        SetKind(kUndefined);
    }

    __forceinline void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    __forceinline void Release()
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

}
}

namespace GFx
{
namespace AS3
{

class Tracer;
class Class;
class VMAbcFile;

// src: PDB 1.10.155 (class, the index of a slot over the whole traits chain; Get is the stored index)
class AbsoluteIndex
{
public:
    AbsoluteIndex(__int64 ind) : Index(ind) {}

    unsigned long Get() const { return static_cast<unsigned long>(Index); }
    bool IsValid() const { return Index >= 0; }

private:
    __int64 Index;
};

// src: PDB 1.10.155 (class, member Index, the constructor from an absolute index, Get)
class GlobalSlotIndex
{
public:
    explicit GlobalSlotIndex(AbsoluteIndex ind) : Index(ind.Get() + 1) {}

    unsigned long Get() const { return Index; }

private:
    unsigned long Index;
};

// src: PDB 1.10.155 (class, the traits slot table, a gap)
class Slots
{
    unsigned char unknown000[0x30];
};

// src: PDB 1.10.155 (class, base, the parent class and the prototype)
class Class : public Object
{
public:
    const ClassTraits::Traits& GetClassTraits() const;

private:
    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

// src: PDB 1.10.155 (class, the virtual table of a traits: GetValue)
class VTable : public NewOverrideBase<331>
{
public:
    const Value& GetRaw(AbsoluteIndex ind) const { return VTMethods[ind.Get()]; }
    Value GetValue(AbsoluteIndex ind) const;

private:
    Traits* pTraits;
    ArrayLH<Value, 331, ArrayDefaultPolicy> VTMethods;
};

// src: PDB 1.10.155 (enumeration, the builtin kinds of traits; the enumerators the tracer tests)
enum BuiltinTraitsType
{
    Traits_Unknown = 0,
    Traits_Vector_object = 11
};

// src: PDB 1.10.155 (class, bases, the members through TraitsType and the accessors the tracer uses)
class Traits : public GASRefCountBase, public Slots
{
public:
    virtual bool IsGlobal() const;

    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsClassTraits() const { return (Flags & 0x20) != 0; }
    bool IsInstanceTraits() const { return (Flags & 0x20) == 0; }
    bool IsInterface() const { return (Flags & 4) != 0; }

    VTable& GetVT() const;
    VMAppDomain& GetAppDomain() const;
    const Traits* GetParent() const { return pParent.GetPtr(); }

private:
    unsigned char unknown058[0x18];
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    unsigned char unknown07c[0x14];
    SPtr<const Traits> pParent;
    unsigned char unknown098[0x30];
};

namespace InstanceTraits
{
// src: PDB 1.10.155 (class, base)
class Traits : public AS3::Traits
{
private:
    SPtr<Instances::fl::Namespace> Ns;
};

// src: PDB 1.10.155 (classes, base; the class info and the implemented interfaces are a gap)
class CTraits : public Traits
{
private:
    unsigned char unknown0d0[0x20];
};

class Thunk : public CTraits
{
};

class ThunkFunction : public CTraits
{
};

class MethodInd : public CTraits
{
};

class VTableInd : public CTraits
{
};
}

namespace ClassTraits
{
// src: PDB 1.10.155 (class, base, member ITraits, GetInstanceTraits)
class Traits : public AS3::Traits
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.GetPtr(); }

private:
    SPtr<InstanceTraits::Traits> ITraits;
};

// src: PDB 1.10.155 (class, base)
class ClassClass : public Traits
{
};

// src: PDB 1.10.155 (class, base, members ThunkTraits, ThunkFunctionTraits and VTableTraits, the getters)
class Function : public Traits
{
public:
    InstanceTraits::Thunk& GetThunkTraits() const { return *ThunkTraits.GetPtr(); }
    InstanceTraits::ThunkFunction& GetThunkFunctionTraits() const { return *ThunkFunctionTraits.GetPtr(); }
    InstanceTraits::VTableInd& GetVTableTraits() const { return *VTableTraits.GetPtr(); }

private:
    SPtr<InstanceTraits::Thunk> ThunkTraits;
    SPtr<InstanceTraits::ThunkFunction> ThunkFunctionTraits;
    SPtr<InstanceTraits::MethodInd> MethodIndTraits;
    SPtr<InstanceTraits::VTableInd> VTableTraits;
};

// src: PDB 1.10.155 (the traits classes the machine holds)
namespace fl
{
class Object : public Traits
{
};

class Namespace : public Object
{
};

class Boolean : public Object
{
};

class Number : public Object
{
};

class int_ : public Object
{
};

class uint : public Object
{
};

class String : public Object
{
};
}

namespace fl_vec
{
class Vector_int : public fl::Object
{
};

class Vector_uint : public fl::Object
{
};

class Vector_double : public fl::Object
{
};

class Vector_String : public fl::Object
{
};

// src: PDB 1.10.155 (class, base, member EnclosedClassTraits, GetEnclosedClassTraits)
class Vector_object : public fl::Object
{
public:
    const Traits& GetEnclosedClassTraits() const { return *EnclosedClassTraits.GetPtr(); }

private:
    SPtr<const Traits> EnclosedClassTraits;
};
}
}

inline const Class& Value::AsClass() const { return *static_cast<const Class*>(value.VS._1.VObj); }

inline const ClassTraits::Traits& Class::GetClassTraits() const
{
    return *static_cast<const ClassTraits::Traits*>(pTraits.GetPtr());
}

namespace Abc
{
// src: PDB 1.10.155 (enumeration, the multiname kind and its bits)
enum MultinameKind
{
    MN_QName = 0,
    MN_RTQName = 1,
    MN_Invalid = 0x20
};

enum MultinameKindBits
{
    MN_NS_Mask = 3,
    MN_NS_Qualified = 0,
    MN_NS_Runtime = 1,
    MN_NS_Multi = 2,
    MN_NameLate = 4,
    MN_Attr = 8
};

class Multiname;

// src: PDB 1.10.155 (class, the OpCode enumeration and the enumerators the tracer's property reads use)
class Code
{
public:
    enum OpCode
    {
        op_nop = 2,
        op_getsuper = 4,
        op_setsuper = 5,
        op_kill = 8,
        op_pushnull = 0x20,
        op_pushundefined = 0x21,
        op_pop = 0x29,
        op_swap = 0x2b,
        op_construct = 0x42,
        op_callmethod = 0x43,
        op_callsuper = 0x45,
        op_callproperty = 0x46,
        op_constructprop = 0x4a,
        op_callproplex = 0x4c,
        op_callsupervoid = 0x4e,
        op_callpropvoid = 0x4f,
        op_findpropstrict = 0x5d,
        op_findproperty = 0x5e,
        op_getlex = 0x60,
        op_setproperty = 0x61,
        op_getlocal = 0x62,
        op_getglobalscope = 0x64,
        op_getproperty = 0x66,
        op_initproperty = 0x68,
        op_getslot = 0x6c,
        op_setslot = 0x6d,
        op_getglobalslot = 0x6e,
        op_setglobalslot = 0x6f,
        op_convert_s = 0x70,
        op_convert_i = 0x73,
        op_convert_u = 0x74,
        op_convert_d = 0x75,
        op_convert_b = 0x76,
        op_add_ti = 0x79,
        op_add_td = 0x7c,
        op_coerce = 0x80,
        op_coerce_a = 0x82,
        op_coerce_s = 0x85,
        op_astypelate = 0x87,
        op_add_d = 0x9b,
        op_add = 0xa0,
        op_getabsslot = 0xb6,
        op_callsupermethod = 0xb9,
        op_callgetter = 0xba,
        op_callsupergetter = 0xbb,
        op_callobject = 0xce,
        op_getlocal0 = 0xd0,
        op_getlocal1 = 0xd1,
        op_getlocal2 = 0xd2,
        op_getlocal3 = 0xd3
    };
};
}

// src: PDB 1.10.155 (class, members Kind, Obj and Name, the copy constructor, the kind tests)
class Multiname
{
public:
    Multiname(const Multiname& other);
    Multiname(VMFile& file, const Abc::Multiname& mn);

    Abc::MultinameKind GetKind() const { return Kind; }
    Abc::MultinameKindBits getNamespaceBits() const { return static_cast<Abc::MultinameKindBits>(Kind & Abc::MN_NS_Mask); }
    bool IsNameLate() const { return (GetKind() & Abc::MN_NameLate) != 0; }
    bool IsAttr() const { return (GetKind() & Abc::MN_Attr) != 0; }

    bool IsQName() const
    {
        const Abc::MultinameKindBits bits = getNamespaceBits();

        return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
    }

    bool IsRunTime() const { return getNamespaceBits() == Abc::MN_NS_Runtime || IsNameLate(); }
    bool IsAnyNamespace() const { return IsQName() && Obj.GetPtr() == 0; }
    const Value& GetName() const { return Name; }

private:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

namespace Abc
{
// src: PDB 1.10.155 (typedef TCodeOffset)
typedef unsigned __int64 TCodeOffset;

// src: PDB 1.10.155 (function templates Read8 and ReadU30 over the code's element type)
template <typename T>
int Read8(const T* data, TCodeOffset& cp);
template <typename T>
int ReadU30(const T* data, TCodeOffset& cp);

template <>
inline int Read8<unsigned char>(const unsigned char* data, TCodeOffset& cp)
{
    return data[cp++];
}

template <>
int ReadU30<unsigned char>(const unsigned char* data, TCodeOffset& cp);

// src: PDB 1.10.155 (class, members Ind, NextIndex, NameIndex and Kind)
class Multiname
{
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;
};

// src: PDB 1.10.155 (class, member const_multiname at 0x88, GetMultiname)
class ConstPool
{
public:
    const Multiname& GetMultiname(unsigned __int64 ind) const { return const_multiname[ind]; }

private:
    unsigned char unknown000[0x88];
    ArrayLH<Multiname, 339, ArrayDefaultPolicy> const_multiname;
    unsigned char unknown0a0[0x18];
};

// src: PDB 1.10.155 (class, member Const_Pool at 0x28, GetConstPool)
class File
{
public:
    const ConstPool& GetConstPool() const { return Const_Pool; }

private:
    unsigned char unknown000[0x28];
    ConstPool Const_Pool;
    unsigned char unknown0e0[0x90];
};

// src: PDB 1.10.155 (struct, member kind, GetType, the Type enumerators)
struct TraitInfo
{
    enum Type
    {
        tSlot = 0,
        tMethod = 1,
        tGetter = 2,
        tSetter = 3,
        tClass = 4,
        tFunction = 5,
        tConst = 6
    };

    Type GetType() const { return static_cast<Type>(kind & 0xf); }

    unsigned char kind;
    unsigned char unknown001[0x2f];
};
}

// src: PDB 1.10.155 (class, the bind types of a slot, the bit field of the first word, IsCode, IsMethod, the
// indexes of the value)
class SlotInfo
{
public:
    enum BindingType
    {
        BT_Unknown = 0,
        BT_ValueArray = 1,
        BT_Value = 2,
        BT_ObjectAS = 3,
        BT_ObjectCpp = 4,
        BT_Boolean = 5,
        BT_Int = 6,
        BT_UInt = 7,
        BT_Number = 8,
        BT_String = 9,
        BT_ConstChar = 10,
        BT_Code = 11,
        BT_Get = 12,
        BT_Set = 13,
        BT_GetSet = 14
    };

    BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
    bool IsCode() const { return GetBindingType() > BT_ConstChar; }
    bool IsMethod() const { return GetBindingType() == BT_Code; }

    bool IsGetter() const
    {
        const BindingType bt = GetBindingType();
        return bt == BT_Get || bt == BT_GetSet;
    }
    long GetValueInd() const { return ValueInd; }
    AbsoluteIndex GetAValueInd() const { return AbsoluteIndex(ValueInd); }

    // classes live in a global object as value arrays, or are declared as class traits
    bool IsClass() const { return BindType == BT_ValueArray || (TI && TI->GetType() == Abc::TraitInfo::tClass); }
    bool IsClassType() const;
    const ClassTraits::Traits* GetDataType(VM& vm) const;

private:
    long ReadOnly : 2;
    long DontEnum : 2;
    long DontDelete : 2;
    long Internal : 2;
    long CppBinding : 2;
    long BindType : 5;
    long ValueInd : 17;
    long Padding01;
    unsigned char unknown008[0x18];
    const Abc::TraitInfo* TI;
};

// src: PDB 1.10.155 (class, members pFile and the gaps)
class CallFrame
{
public:
    VMAbcFile& GetFile() const { return *pFile; }
    const Traits& GetOriginationTraits() const { return *OriginationTraits; }

private:
    unsigned char unknown000[0x28];
    VMAbcFile* pFile;
    unsigned char unknown030[0x10];
    const Traits* OriginationTraits;
    unsigned char unknown048[0x40];
};

namespace TR
{
class State;
}

// src: PDB 1.10.155 (class, member VMRef, GetVM)
class VMFile : public GASRefCountBase
{
public:
    VMAppDomain& GetAppDomain() const { return *AppDomain.GetPtr(); }
    VM& GetVM() const { return VMRef; }

private:
    VM& VMRef;
    SPtr<VMAppDomain> AppDomain;
    unsigned char unknown038[0x60];
};

class VMAbcFile : public VMFile
{
public:
    const Abc::File& GetAbcFile() const { return *File.GetPtr(); }
    const Abc::ConstPool& GetConstPool() const { return File->GetConstPool(); }

private:
    Ptr<Abc::File> File;
};

// src: PDB 1.10.155 (class, the nested Error and the machine's traits: the SPtr members the tracer reads
// through, the accessors of the instance traits of each)
class VM
{
    friend class TR::State;
    friend class Tracer;

public:
    enum ErrorID
    {
        eClassNotFoundError = 1014
    };

    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);

    private:
        VM::ErrorID ID;
        ASString Message;
    };

    // the verify error record is a global type info
    void ThrowVerifyError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_VerifyErrorTI); }

    const ClassTraits::Function& GetClassTraitsFunction() const { return *TraitsFunction.GetPtr(); }

    const ClassTraits::ClassClass& GetClassTraitsClassClass() const { return *TraitsClassClass.GetPtr(); }
    const ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject.GetPtr(); }

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);

    InstanceTraits::Traits& GetITraitsObject() const { return TraitsObject->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsBoolean() const { return TraitsBoolean->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsNamespace() const { return TraitsNamespace->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsNull() const { return *TraitsNull.GetPtr(); }
    InstanceTraits::Traits& GetITraitsVoid() const { return *TraitsVoid.GetPtr(); }
    InstanceTraits::Traits& GetITraitsNumber() const { return TraitsNumber->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsSInt() const { return TraitsInt->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsUInt() const { return TraitsUint->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsString() const { return TraitsString->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsVectorSInt() const { return TraitsVector_int->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsVectorUInt() const { return TraitsVector_uint->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsVectorNumber() const { return TraitsVector_Number->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsVectorString() const { return TraitsVector_String->GetInstanceTraits(); }

private:
    InstanceTraits::Traits& GetFunctReturnType(const Value& func, VMAppDomain& domain);
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

    unsigned char unknown000[0x1d0];
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    unsigned char unknown218[0x20];
    SPtr<ClassTraits::fl_vec::Vector_int> TraitsVector_int;
    SPtr<ClassTraits::fl_vec::Vector_uint> TraitsVector_uint;
    SPtr<ClassTraits::fl_vec::Vector_double> TraitsVector_Number;
    SPtr<ClassTraits::fl_vec::Vector_String> TraitsVector_String;
    unsigned char unknown258[0x10];
    SPtr<InstanceTraits::Traits> TraitsNull;
    SPtr<InstanceTraits::Traits> TraitsVoid;
    unsigned char unknown278[0x58];
};

// src: PDB 1.10.155 (class, the result of a call whose failure the caller must see: the constructors, the
// destructor, the conversion to bool)
class CheckResult
{
public:
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result;
};

// src: PDB 1.10.155 (the function that finds a fixed slot of a traits by its multiname)
const SlotInfo* FindFixedSlot(VM& vm, const Traits& tr, const Multiname& mn, unsigned __int64& ind, Object* obj);
const ClassTraits::Traits* FindClassTraits(VM& vm, const Multiname& mn, VMAppDomain& appDomain);

// src: PC_PDB_2019 Scaleform_GFx_AS3_Traits_GetClass_AS3_All_2 (no map name; PDB 1.10.155: Traits::GetClass() const)
const Class& Scaleform_GFx_AS3_Traits_GetClass_AS3_All_2(const Traits* self);

namespace TR
{
// src: PDB 1.10.155 (struct, bases and members the reads use; StackReader, MnReader, ReadMn and ReadMnObject)
class State;

class StackReader
{
public:
    StackReader(VM& vm, State& s) : VMRef(vm), StateRef(s), Num(0) {}

    VM& GetVM() const { return VMRef; }
    State& GetState() const { return StateRef; }

protected:
    void HaveRead(int n) { Num += n; }
    int GetRead() const { return Num; }
    Value PopOpValue();
    void CheckObject(const Value&) const {}
    int Read(Multiname& obj) const;

private:
    VM& VMRef;
    State& StateRef;
    int Num;
};

class MnReader
{
public:
    MnReader(VMAbcFile& file) : File(file) {}

    VMAbcFile& GetFile() const { return File; }
    const Abc::Multiname& GetMultiname(unsigned __int64 ind) const { return GetFile().GetConstPool().GetMultiname(ind); }

private:
    VMAbcFile& File;
};

struct ReadValue : public StackReader
{
    ReadValue(VM& vm, State& s);
    const Value ArgValue;
};

struct ReadValueObject : public ReadValue
{
    ReadValueObject(VM& vm, State& s);
    Value ArgObject;
};

struct ReadMn : public StackReader, public MnReader
{
    ReadMn(VMAbcFile& file, State& s, unsigned long mn_index);
    Multiname ArgMN;
};

struct ReadMnObject : public ReadMn
{
    ReadMnObject(VMAbcFile& file, State& s, unsigned long mn_index);
    ~ReadMnObject();
    const Value ArgObject;
};

struct ReadValueMn : public ReadValue, public MnReader
{
    ReadValueMn(VMAbcFile& file, State& s, unsigned long mn_index);
    Multiname ArgMN;
};

struct ReadValueMnObject : public ReadValueMn
{
    ReadValueMnObject(VMAbcFile& file, State& s, unsigned long mn_index);
    ~ReadValueMnObject();
    const Value ArgObject;
};

struct ReadArgs : public StackReader
{
    ReadArgs(VM& vm, State& s, unsigned long arg_count);
    unsigned int GetCallArgsNum() const { return ArgNum; }

    const unsigned int ArgNum;
    ArrayDH<Value, 2, ArrayDefaultPolicy> CallArgs;
    Value FixedArr[8];
};

struct ReadArgsMn : public ReadArgs, public MnReader
{
    ReadArgsMn(VMAbcFile& file, State& s, unsigned long arg_count, unsigned long mn_index);
    Multiname ArgMN;
};

struct ReadArgsMnObject : public ReadArgsMn
{
    ReadArgsMnObject(VMAbcFile& file, State& s, unsigned long arg_count, unsigned long mn_index);
    ~ReadArgsMnObject();
    const Value ArgObject;
};

// src: PDB 1.10.155 (class, the operand stack, PushOp, and the two readers of types that only the tracer calls)
class State : public NewOverrideBase<2>
{
    friend class AS3::Tracer;

public:
    const Value& BackOpValue() const { return OpStack.Back(); }
    Value& BackOpValue() { return OpStack.Back(); }
    __forceinline Value PopOpValue() { return OpStack.Pop(); }
    void PushOp(const Value& v) { OpStack.PushBack(v); }
    __forceinline void PushOp(InstanceTraits::Traits& tr, Value::TraceNullType isNull) { OpStack.PushBack(Value(tr, isNull)); }
    __forceinline void PushOp(ClassTraits::Traits& tr, Value::TraceNullType isNull) { OpStack.PushBack(Value(tr, isNull)); }

    void SetRegister(AbsoluteIndex index, const Value& v);
    void ConvertOpTo(InstanceTraits::Traits& tr, Value::TraceNullType isNull);
    void SwapOp();
    void exec_getglobalscope(bool simulate);
    void exec_getslot(unsigned long slot_index, bool simulate);
    void exec_swap(bool simulate);
    void exec_setslot(unsigned long slot_index, bool simulate);

private:
    InstanceTraits::Traits& GetFunctType(const Value& v) const;
    CheckResult GetPropertyType(const Traits& tr, const SlotInfo& si, Value& type) const;

    Tracer& GetTracer() const { return *pTracer; }
    VMAbcFile& GetFile() const;
    VM& GetVM() const;
    Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const;

    Tracer* pTracer;
    unsigned char unknown008[0x10];
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    FixedBitSetDH<341> RegistersAlive;
};
}

// src: PDB 1.10.155 (struct, members MaxOpStackSize and OpCode)
struct MethodInfo
{
    unsigned __int64 MaxOpStackSize;
    ArrayLH_POD<unsigned __int64, 338, ArrayDefaultPolicy> OpCode;
    unsigned char unknown020[0x28];
};

// src: PDB 1.10.155 (class, base, members Done, CF and the gaps)
class FlashUI
{
public:
    enum OutputMessageType
    {
        Output_Message = 0,
        Output_Error = 1,
        Output_Warning = 2,
        Output_Action = 3
    };

    enum StateType
    {
        sError = 0,
        sBreakpoint = 1,
        sPreStep = 2,
        sStep = 3
    };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType, const char*) = 0;
    virtual bool OnOpCode(unsigned __int64) = 0;

private:
    StateType State;
    bool NeedToCheck;
};

class Tracer : private FlashUI
{
    friend class TR::State;

public:
    virtual ~Tracer();
    virtual void Output(OutputMessageType, const char*);
    virtual bool OnOpCode(unsigned __int64);

    Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const;

    const Traits* GetValueTraits(const Value& v, const bool super_tr = false) const;

    bool IsSIntType(const Value& v) const;
    bool IsUIntType(const Value& v) const;
    bool IsNumberType(const Value& v) const;
    bool IsBooleanType(const Value& v) const;
    bool IsStringType(const Value& v) const;
    bool IsNotObjectType(const Traits* tr) const;
    bool IsNotRefCountedType(const Traits* tr) const;
    bool IsPrimitiveType(const Traits* tr) const;
    bool ValueIsOfType(const Value& value, const ClassTraits::Traits& type) const;
    bool ValueIsOfType(const Value& value, const InstanceTraits::Traits& type) const;

private:
    VMAbcFile& GetFile() const { return CF.GetFile(); }
    VM& GetVM() const { return GetFile().GetVM(); }
    InstanceTraits::Traits& GetObjectType() const { return GetVM().GetITraitsObject(); }
    InstanceTraits::Traits& GetNamespaceType() const { return GetVM().GetITraitsNamespace(); }
    bool IsNamespaceType(const Traits* tr) const { return tr == &GetNamespaceType(); }
    InstanceTraits::Traits& GetBooleanType() const { return GetVM().GetITraitsBoolean(); }
    InstanceTraits::Traits& GetNumberType() const { return GetVM().GetITraitsNumber(); }
    InstanceTraits::Traits& GetSIntType() const { return GetVM().GetITraitsSInt(); }
    InstanceTraits::Traits& GetUIntType() const { return GetVM().GetITraitsUInt(); }
    bool IsNumberType(const Traits* tr) const { return tr == &GetNumberType(); }
    bool IsSIntType(const Traits* tr) const { return tr == &GetSIntType(); }
    bool IsUIntType(const Traits* tr) const { return tr == &GetUIntType(); }
    bool IsNumericType(const Traits* tr) const { return IsSIntType(tr) || IsUIntType(tr) || IsNumberType(tr); }
    InstanceTraits::Traits& GetStringType() const { return GetVM().GetITraitsString(); }
    InstanceTraits::Traits& GetNullType() const { return GetVM().GetITraitsNull(); }
    InstanceTraits::Traits& GetVoidType() const { return GetVM().GetITraitsVoid(); }

    bool IsNotNullableType(const InstanceTraits::Traits* tr) const { return IsNumericType(tr) || tr == &GetBooleanType(); }
    InstanceTraits::Traits& GetClassType() const { return GetVM().GetClassTraitsClassClass().GetInstanceTraits(); }
    const Traits& GetOriginationTraits() const { return CF.GetOriginationTraits(); }

    Abc::Code::OpCode GetNewTopOpCode(unsigned __int64 num = 0) const
    {
        if (NewOpcodePos.GetSize() > num)
            return static_cast<Abc::Code::OpCode>(MI.OpCode[NewOpcodePos[NewOpcodePos.GetSize() - 1 - num]]);

        return Abc::Code::op_nop;
    }
    Abc::Code::OpCode GetNextOrigOpCode(unsigned __int64 bcp) const { return static_cast<Abc::Code::OpCode>(pCode[bcp]); }

    void SkipOrigOpCode(unsigned __int64& opcode_cp, unsigned __int64 new_cp);
    bool SubstituteGetlocal(unsigned __int64& bcp, unsigned __int64 ccp, TR::State& st, int src_reg_num);
    bool EmitSetProperty(const Abc::Code::OpCode opcode, const TR::ReadValueMnObject& args, const int mn_index);
    bool EmitGetProperty(const Abc::Code::OpCode opcode, TR::State& st, const TR::ReadMnObject& args, const int mn_index);
    bool EmitFindProperty(TR::State& st, const int mn_index, bool get_prop, const Abc::Code::OpCode consumer);
    void EmitPopPrevResult(TR::State& st);
    Abc::Code::OpCode GetOrigValueConsumer(unsigned __int64) const;

    bool SubstituteOpCode(const Abc::Code::OpCode opcode, unsigned __int64& bcp, TR::State& st);

    void EmitGetAbsSlot(TR::State& st, const unsigned __int64 index)
    {
        PushNewOpCode(Abc::Code::op_getabsslot, GlobalSlotIndex(AbsoluteIndex(index)).Get());
    }

    void PushNewOpCode(Abc::Code::OpCode opcode);
    void PushNewOpCode(Abc::Code::OpCode opcode, unsigned __int64 arg1);
    void PushNewOpCode(Abc::Code::OpCode opcode, unsigned __int64 arg1, unsigned __int64 arg2);

    bool EmitCall(const Abc::Code::OpCode opcode, TR::State& st, const TR::ReadArgsMnObject& args, const unsigned long mn_index);

    unsigned char unknown010[0x10];
    const CallFrame& CF;
    MethodInfo& MI;
    unsigned __int64 CurrOffset;
    unsigned char unknown038[0x10];
    const unsigned char* pCode;
    unsigned char unknown050[0x18];
    ArrayDH_POD<unsigned __int64, 328, ArrayDefaultPolicy> OrigOpcodePos;
    ArrayDH_POD<unsigned __int64, 328, ArrayDefaultPolicy> NewOpcodePos;
    unsigned char unknown0a8[0x90];
};

inline VMAbcFile& TR::State::GetFile() const { return GetTracer().GetFile(); }
inline VM& TR::State::GetVM() const { return GetTracer().GetVM(); }

namespace TR
{
__forceinline Value StackReader::PopOpValue() { return StateRef.PopOpValue(); }

// The readers' construction, written inline where the unit defines them: each takes its values
// off the operand stack (a value first, then the object a name read needs), and a run-time
// multiname takes what it needs from the stack as well, counted in the reader.
// written after the Scaleform GFx 4.3 source
__forceinline ReadValue::ReadValue(VM& vm, State& s) : StackReader(vm, s), ArgValue(s.PopOpValue()) { HaveRead(1); }

__forceinline ReadValueObject::ReadValueObject(VM& vm, State& s) : ReadValue(vm, s), ArgObject(s.PopOpValue())
{
    HaveRead(1);
    CheckObject(ArgObject);
}

__forceinline ReadMn::ReadMn(VMAbcFile& file, State& s, unsigned long mn_index)
    : StackReader(file.GetVM(), s), MnReader(file), ArgMN(file, GetMultiname(mn_index))
{
    HaveRead(Read(ArgMN));
}

__forceinline ReadMnObject::ReadMnObject(VMAbcFile& file, State& s, unsigned long mn_index) : ReadMn(file, s, mn_index), ArgObject(s.PopOpValue())
{
    HaveRead(1);
    CheckObject(ArgObject);
}

__forceinline ReadValueMn::ReadValueMn(VMAbcFile& file, State& s, unsigned long mn_index)
    : ReadValue(file.GetVM(), s), MnReader(file), ArgMN(file, GetMultiname(mn_index))
{
    HaveRead(Read(ArgMN));
}

__forceinline ReadValueMnObject::ReadValueMnObject(VMAbcFile& file, State& s, unsigned long mn_index)
    : ReadValueMn(file, s, mn_index), ArgObject(s.PopOpValue())
{
    HaveRead(1);
    CheckObject(ArgObject);
}

__forceinline ReadArgsMn::ReadArgsMn(VMAbcFile& file, State& s, unsigned long arg_count, unsigned long mn_index)
    : ReadArgs(file.GetVM(), s, arg_count), MnReader(file), ArgMN(file, GetMultiname(mn_index))
{
    HaveRead(Read(ArgMN));
}

__forceinline ReadArgsMnObject::ReadArgsMnObject(VMAbcFile& file, State& s, unsigned long arg_count, unsigned long mn_index)
    : ReadArgsMn(file, s, arg_count, mn_index), ArgObject(s.PopOpValue())
{
    HaveRead(1);
    CheckObject(ArgObject);
}

// Simulating the two stack operations the global-scope rewrite stands for
__forceinline void State::exec_swap(bool simulate)
{
    if (!simulate)
        GetTracer().PushNewOpCode(Abc::Code::op_swap);

    SwapOp();
}

// Setting a slot, simulated: the value and its object leave the stack
__forceinline void State::exec_setslot(unsigned long slot_index, bool simulate)
{
    if (!simulate)
        GetTracer().PushNewOpCode(Abc::Code::op_setslot, slot_index);

    ReadValueObject args(GetVM(), *this);
}

}
//END readers

//BEGIN 1420ae730
// The traits a traced value stands for (or its parent's when the super traits are asked for); the class
// of classes counts as the plain object class
// src: PC_PDB_2019 0x1420ae730 (function name, parameter names)
// @f4-second-body 0x1420ae730
// written after the Scaleform GFx 4.3 source
const Traits* Tracer::GetValueTraits(const Value& v, const bool super_tr) const
{
    const Traits* traits = 0;

    if (super_tr)
        traits = &GetOriginationTraits();

    if (traits == 0)
    {
        switch (v.GetKind())
        {
        case Value::kUndefined:
            traits = &GetVoidType();
            break;
        case Value::kInstanceTraits:
            traits = &v.GetInstanceTraits();
            break;
        case Value::kClassTraits:
            traits = &v.GetClassTraits();
            break;
        default:
            traits = &GetVM().GetValueTraits(v);
        }

        if (traits && traits == &GetVM().GetClassTraitsClassClass())
            traits = &GetVM().GetClassTraitsObject();
    }

    if (super_tr && traits)
        traits = traits->GetParent();

    return traits;
}
//END 1420ae730

//BEGIN 1420d68a0
// Replacing one original opcode with typed ones the tracer knows the result type of: a coercion the
// stack top already satisfies is dropped and the top is retagged, a property read or call becomes an
// absolute slot operation when the slot is known, the global-scope pairs become global slot
// operations, a construct of a known class becomes a plain construct, and an addition is typed by
// its operands. Anything else keeps the original opcode and this returns false.
// src: PC_PDB_2019 0x1420d68a0 (function name, parameter names)
// written after the Scaleform GFx 4.3 source
bool Tracer::SubstituteOpCode(const Abc::Code::OpCode opcode, unsigned __int64& bcp, TR::State& st)
{
    switch (opcode)
    {
    case Abc::Code::op_kill:
        {
            const int index = Abc::ReadU30(pCode, bcp);

            st.SetRegister(AbsoluteIndex(index), Value::GetUndefined());
            st.RegistersAlive.Clear(index);
            SkipOrigOpCode(bcp, bcp);
        }
        return true;
    case Abc::Code::op_coerce_a:
        {
            Value& v = st.BackOpValue();

            if (IsSIntType(v) || IsUIntType(v))
            {
                PushNewOpCode(Abc::Code::op_convert_d);

                if (v.IsInt())
                {
                    double num;
                    const CheckResult rc = v.Convert2NumberInline(num);

                    if (rc)
                        v.SetNumber(num);
                }
                else
                    st.ConvertOpTo(GetNumberType(), Value::NotNull);
            }
            else
                SkipOrigOpCode(bcp, bcp);
        }
        return true;
    case Abc::Code::op_coerce_s:
        {
            const Value& v = st.BackOpValue();

            if (v.GetKind() == Value::kString)
                return true;

            if (v.IsNull() || IsStringType(v))
            {
                const Value::TraceNullType null = v.IsNull() ? Value::Null : Value::NullOrNot;

                st.ConvertOpTo(GetStringType(), null);
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_coerce:
        {
            unsigned __int64 ccp = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp);
            const Abc::Multiname& mn = GetFile().GetConstPool().GetMultiname(mn_index);
            const Value& value = st.BackOpValue();

            const ClassTraits::Traits* ctr = GetVM().Resolve2ClassTraits(GetFile(), mn);

            if (ctr == 0)
            {
                GetVM().ThrowVerifyError(VM::Error(VM::eClassNotFoundError, GetVM()));

                return true;
            }

            InstanceTraits::Traits& itr = ctr->GetInstanceTraits();

            if (value.IsUndefined() && &itr != &GetClassType() && !IsNotObjectType(&itr) &&
                GetNewTopOpCode() == Abc::Code::op_pushundefined)
            {
                PushNewOpCode(Abc::Code::op_pushnull);
                st.ConvertOpTo(itr, Value::Null);
                SkipOrigOpCode(bcp, ccp);

                return true;
            }

            if (value.IsNull() || ValueIsOfType(value, *ctr))
            {
                Value::TraceNullType null = CanBeNull(itr);

                if (value.IsNull())
                    null = Value::Null;

                st.ConvertOpTo(itr, null);
                SkipOrigOpCode(bcp, ccp);

                return true;
            }

            SkipOrigOpCode(bcp, ccp);
            PushNewOpCode(Abc::Code::op_coerce, mn_index);
            st.ConvertOpTo(itr, Value::NullOrNot);
        }
        return true;
    case Abc::Code::op_getglobalscope:
        {
            unsigned __int64 ccp = bcp;
            const Abc::Code::OpCode next_opcode = static_cast<Abc::Code::OpCode>(Abc::Read8(pCode, ccp));

            if (next_opcode == Abc::Code::op_getslot)
            {
                st.exec_getglobalscope(true);

                const unsigned long slot_index = Abc::ReadU30(pCode, ccp);

                PushNewOpCode(Abc::Code::op_getglobalslot, slot_index);
                st.exec_getslot(slot_index, true);
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
            else if (next_opcode == Abc::Code::op_swap)
            {
                OrigOpcodePos.PushBack(ccp);

                const Abc::Code::OpCode next_opcode2 = static_cast<Abc::Code::OpCode>(Abc::Read8(pCode, ccp));

                if (next_opcode2 == Abc::Code::op_setslot)
                {
                    const unsigned long slot_index = Abc::ReadU30(pCode, ccp);

                    PushNewOpCode(Abc::Code::op_setglobalslot, slot_index);
                    st.exec_getglobalscope(true);
                    st.exec_swap(true);
                    st.exec_setslot(slot_index, true);
                    SkipOrigOpCode(bcp, ccp);

                    return true;
                }

                OrigOpcodePos.PopBack();
            }
        }
        break;
    case Abc::Code::op_getlocal:
        {
            unsigned __int64 ccp = bcp;
            const int reg_num = Abc::ReadU30(pCode, ccp);

            return SubstituteGetlocal(bcp, ccp, st, reg_num);
        }
    case Abc::Code::op_getlocal0:
        return SubstituteGetlocal(bcp, bcp, st, 0);
    case Abc::Code::op_getlocal1:
        return SubstituteGetlocal(bcp, bcp, st, 1);
    case Abc::Code::op_getlocal2:
        return SubstituteGetlocal(bcp, bcp, st, 2);
    case Abc::Code::op_getlocal3:
        return SubstituteGetlocal(bcp, bcp, st, 3);
    case Abc::Code::op_initproperty:
    case Abc::Code::op_setproperty:
    case Abc::Code::op_setsuper:
        {
            unsigned __int64 ccp = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp);

            TR::ReadValueMnObject args(GetFile(), st, mn_index);

            if (EmitSetProperty(opcode, args, mn_index))
            {
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
        }
        break;
    case Abc::Code::op_getproperty:
    case Abc::Code::op_getsuper:
        {
            unsigned __int64 ccp = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp);

            TR::ReadMnObject args(GetFile(), st, mn_index);

            if (EmitGetProperty(opcode, st, args, mn_index))
            {
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
        }
        break;
    case Abc::Code::op_findpropstrict:
        {
            unsigned __int64 ccp0 = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp0);
            unsigned __int64 ccp = ccp0;
            const Abc::Code::OpCode next_opcode = static_cast<Abc::Code::OpCode>(Abc::Read8(pCode, ccp));
            const Abc::Code::OpCode consumer = GetOrigValueConsumer(ccp0);

            if (next_opcode == Abc::Code::op_getproperty)
            {
                Abc::ReadU30(pCode, ccp);

                if (EmitFindProperty(st, mn_index, true, consumer))
                {
                    SkipOrigOpCode(bcp, ccp);

                    return true;
                }
            }
            else if (EmitFindProperty(st, mn_index, false, consumer))
            {
                SkipOrigOpCode(bcp, ccp0);

                return true;
            }
        }
        break;
    case Abc::Code::op_findproperty:
        {
            unsigned __int64 ccp = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp);

            if (EmitFindProperty(st, mn_index, false, Abc::Code::op_nop))
            {
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
        }
        break;
    case Abc::Code::op_getlex:
        {
            unsigned __int64 ccp = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp);

            if (EmitFindProperty(st, mn_index, true, Abc::Code::op_nop))
            {
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
        }
        break;
    case Abc::Code::op_callproplex:
    case Abc::Code::op_callpropvoid:
    case Abc::Code::op_callproperty:
    case Abc::Code::op_callsuper:
    case Abc::Code::op_callsupervoid:
        {
            unsigned __int64 ccp = bcp;
            const unsigned long mn_index = Abc::ReadU30(pCode, ccp);
            const unsigned long arg_count = Abc::ReadU30(pCode, ccp);

            TR::ReadArgsMnObject args(GetFile(), st, arg_count, mn_index);

            if (EmitCall(opcode, st, args, mn_index))
            {
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
        }
        break;
    case Abc::Code::op_constructprop:
        {
            unsigned __int64 ccp = bcp;
            const unsigned long mn_index = Abc::ReadU30(pCode, ccp);
            const unsigned long arg_count = Abc::ReadU30(pCode, ccp);

            TR::ReadArgsMnObject args(GetFile(), st, arg_count, mn_index);

            if (!args.ArgMN.IsRunTime())
            {
                if (args.ArgObject.IsArtificialClass())
                {
                    switch (args.ArgObject.GetKind())
                    {
                    case Value::kClassTraits:
                        PushNewOpCode(Abc::Code::op_construct, arg_count);
                        st.PushOp(args.ArgObject.GetClassTraits().GetInstanceTraits(), Value::NotNull);
                        SkipOrigOpCode(bcp, ccp);

                        return true;
                    case Value::kClass:
                        PushNewOpCode(Abc::Code::op_construct, arg_count);
                        st.PushOp(args.ArgObject.AsClass().GetClassTraits().GetInstanceTraits(), Value::NotNull);
                        SkipOrigOpCode(bcp, ccp);

                        return true;
                    default:
                        break;
                    }
                }
                else if (arg_count == 0)
                {
                    VM& vm = GetVM();
                    const Traits* tr = GetValueTraits(args.ArgObject);
                    unsigned __int64 slot_ind;
                    const SlotInfo* si = FindFixedSlot(vm, *tr, args.ArgMN, slot_ind, 0);

                    if (si)
                    {
                        EmitGetAbsSlot(st, slot_ind);
                        PushNewOpCode(Abc::Code::op_construct, arg_count);

                        {
                            Value type;

                            if (!st.GetPropertyType(*tr, *si, type))
                                return false;

                            st.PushOp(type);
                        }

                        SkipOrigOpCode(bcp, ccp);

                        return true;
                    }
                }
            }

            PushNewOpCode(Abc::Code::op_constructprop, mn_index, arg_count);
            st.PushOp(GetObjectType(), Value::NotNull);
            SkipOrigOpCode(bcp, ccp);

            return true;
        }
    case Abc::Code::op_astypelate:
        {
            const Value class_ = st.PopOpValue();
            InstanceTraits::Traits* itr = 0;

            switch (class_.GetKind())
            {
            case Value::kInstanceTraits:
                itr = &class_.GetInstanceTraits();
                break;
            case Value::kClassTraits:
                itr = &class_.GetClassTraits().GetInstanceTraits();
                break;
            case Value::kClass:
                itr = &class_.AsClass().GetClassTraits().GetInstanceTraits();
                break;
            default:
                break;
            }

            if (itr != 0)
            {
                const Value& value = st.BackOpValue();

                if (value.IsNull() || ValueIsOfType(value, *itr))
                {
                    EmitPopPrevResult(st);
                    SkipOrigOpCode(bcp, bcp);
                    st.ConvertOpTo(*itr, Value::NullOrNot);

                    return true;
                }
                else if (IsNotRefCountedType(itr))
                    itr = &GetObjectType();

                st.ConvertOpTo(*itr, Value::NullOrNot);
            }

            PushNewOpCode(Abc::Code::op_astypelate);

            return true;
        }
    case Abc::Code::op_convert_i:
        {
            const Value& value = st.BackOpValue();

            if (IsSIntType(value))
            {
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_convert_u:
        {
            const Value& value = st.BackOpValue();

            if (IsUIntType(value))
            {
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_convert_d:
        {
            const Value& value = st.BackOpValue();

            if (IsNumberType(value))
            {
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_convert_b:
        {
            const Value& value = st.BackOpValue();

            if (IsBooleanType(value))
            {
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_convert_s:
        {
            const Value& value = st.BackOpValue();

            if (value.IsNull() || IsStringType(value))
            {
                st.ConvertOpTo(GetStringType(), Value::NullOrNot);
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_add:
        {
            const Value _2 = st.PopOpValue();
            const Value _1 = st.PopOpValue();

            const Traits* _1tr = GetValueTraits(_1);
            const Traits* _2tr = GetValueTraits(_2);

            if (_1tr == &GetStringType() || _2tr == &GetStringType())
            {
                PushNewOpCode(Abc::Code::op_add);
                st.PushOp(Value(GetStringType(), Value::NullOrNot));
            }
            else if (IsNumberType(_1) && IsNumberType(_2))
            {
                PushNewOpCode(Abc::Code::op_add_td);
                st.PushOp(Value(GetNumberType(), Value::NotNull));
            }
            else if (GetNextOrigOpCode(bcp) == Abc::Code::op_convert_d)
            {
                PushNewOpCode(Abc::Code::op_add_d);
                SkipOrigOpCode(bcp, bcp + 1);
                st.PushOp(Value(GetNumberType(), Value::NotNull));
            }
            else if (IsSIntType(_1) && IsSIntType(_2))
            {
                PushNewOpCode(Abc::Code::op_add_ti);
                st.PushOp(Value(GetSIntType(), Value::NotNull));
            }
            else
            {
                PushNewOpCode(Abc::Code::op_add);

                if (IsPrimitiveType(_1tr) && IsPrimitiveType(_2tr))
                    st.PushOp(Value(GetNumberType(), Value::NotNull));
                else
                    st.PushOp(Value(GetObjectType(), Value::NullOrNot));
            }

            return true;
        }
    default:
        break;
    }

    return false;
}
//END 1420d68a0

// src: PC_PDB_2019 0x1420b55a0 (function name)
// @f4-second-body 0x1420b55a0
bool Tracer::IsStringType(const Value& v) const
{
    return GetValueTraits(v) == &GetStringType();
}

// src: PC_PDB_2019 0x1420b4430 (function name)
// @f4-second-body 0x1420b4430
bool Tracer::IsNotObjectType(const Traits* tr) const
{
    return IsNumericType(tr) || tr == &GetBooleanType() || tr == &GetVoidType() || tr == &GetStringType();
}

// src: PC_PDB_2019 0x1420c6890 (function name)
// @f4-second-body 0x1420c6890
void Value::ReleaseInternal()
{
    switch (GetKind())
    {
    case kUndefined:
    case kBoolean:
    case kInt:
    case kUInt:
    case kNumber:
    case kThunk:
    case kMethodInd:
    case kVTableInd:
    case kInstanceTraits:
    case kClassTraits:
        break;
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VNs) & 1)
            value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(value.VS._1.VNs) - 1);
        else if (value.VS._1.VNs)
            value.VS._1.VNs->Release();
        break;
    case kObject:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VObj) & 1)
            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._1.VObj) - 1);
        else if (value.VS._1.VObj)
            value.VS._1.VObj->Release();
        break;
    case kClass:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VObj) & 1)
            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._1.VObj) - 1);
        else if (value.VS._1.VObj)
            value.VS._1.VObj->Release();
        break;
    case kFunction:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VObj) & 1)
            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._1.VObj) - 1);
        else if (value.VS._1.VObj)
            value.VS._1.VObj->Release();
        break;
    case kThunkFunction:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VObj) & 1)
            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._1.VObj) - 1);
        else if (value.VS._1.VObj)
            value.VS._1.VObj->Release();
        break;
    case kThunkClosure:
        if (reinterpret_cast<unsigned __int64>(value.VS._2.VObj) & 1)
            value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._2.VObj) - 1);
        else if (value.VS._2.VObj)
            value.VS._2.VObj->Release();
        break;
    case kVTableIndClosure:
        if (reinterpret_cast<unsigned __int64>(value.VS._2.VObj) & 1)
            value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._2.VObj) - 1);
        else if (value.VS._2.VObj)
            value.VS._2.VObj->Release();
        break;
    }
}

// src: PC_PDB_2019 0x1420ae7f0 (function name)
// @f4-second-body 0x1420ae7f0
Traits& VM::GetValueTraits(const Value& v) const
{
    switch (v.GetKind())
    {
    case Value::kBoolean:
        return GetITraitsBoolean();
    case Value::kInt:
        return GetITraitsSInt();
    case Value::kUInt:
        return GetITraitsUInt();
    case Value::kNumber:
        return GetITraitsNumber();
    case Value::kString:
        if (v.GetStringNode())
            return GetITraitsString();
        return GetITraitsObject();
    case Value::kNamespace:
        return GetITraitsNamespace();
    case Value::kObject:
    case Value::kClass:
    case Value::kFunction:
    case Value::kThunkFunction:
        if (v.IsNull())
            return GetITraitsObject();
        return v.GetObject()->GetTraits();
    case Value::kThunk:
    case Value::kThunkClosure:
        return GetClassTraitsFunction().GetThunkTraits();
    case Value::kVTableInd:
    case Value::kVTableIndClosure:
        return GetClassTraitsFunction().GetVTableTraits();
    case Value::kInstanceTraits:
        return v.GetInstanceTraits();
    case Value::kClassTraits:
        return v.GetClassTraits();
    default:
        return GetITraitsVoid();
    }
}

// src: PC_PDB_2019 0x1420aa6c0 (function name)
// @f4-second-body 0x1420aa6c0
CheckResult TR::State::GetPropertyType(const Traits& obj_traits, const SlotInfo& si, Value& type) const
{
    if (si.IsCode() && si.GetAValueInd().IsValid())
    {
        if (si.IsMethod())
        {
            InstanceTraits::Traits& tr = GetFunctType(obj_traits.GetVT().GetValue(si.GetAValueInd()));
            type = Value(tr, CanBeNull(tr));
            return true;
        }
        else
        {
            InstanceTraits::Traits& tr = GetVM().GetFunctReturnType(obj_traits.GetVT().GetRaw(si.GetAValueInd()), GetFile().GetAppDomain());
            type = Value(tr, CanBeNull(tr));
            return true;
        }
    }

    const ClassTraits::Traits* ctr = si.GetDataType(GetVM());
    if (ctr == 0)
    {
        GetVM().ThrowVerifyError(VM::Error(VM::eClassNotFoundError, GetVM()));
        return false;
    }

    if (si.IsClass() || si.IsClassType())
        type = Value(*const_cast<ClassTraits::Traits*>(ctr), Value::NotNull);
    else
    {
        InstanceTraits::Traits& tr = ctr->GetInstanceTraits();
        type = Value(tr, CanBeNull(tr));
    }

    return true;
}

// src: PC_PDB_2019 0x142080fd0 (function name)
// @f4-second-body 0x142080fd0
void Value::Assign(const Value& other)
{
    if (&other != this)
    {
        Release();
        _mm_prefetch(reinterpret_cast<const char*>(&other), _MM_HINT_T1);
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        AddRef();
    }
}

}
}

}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_SubstituteOpCode

// @f4 0x1420de180
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_GFx_AS3_VM_exec_callmethod {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const Scaleform_String_InitStruct_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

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
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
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
        typedef T ValueType;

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

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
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

            namespace InstanceTraits
            {
                class Traits;
            }

            struct ThunkInfo;
            class Traits;
            struct TypeInfo;
            class Value;

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }
                void PopBack();

                Value* pCurrent;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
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
                void exec_callmethod(UInt32 method_index, UInt32 arg_count);
                Traits& GetValueTraits(const Value& v) const;
                bool IsException() const { return HandleException; }
                void ExecuteUnsafe(const Value& func, const Value& _this, unsigned argc, const Value* argv);

            private:
                void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack);
                void ExecuteVTableIndUnsafe(UInt32 ind, const Traits& tr, Value& _this, unsigned argc, const Value* argv);

            public:
                bool CheckObject(const Value& v);
                void ThrowTypeError(const Error& e);

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                InstanceTraits::Traits& GetITraitsNumber() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[5];
                ValueStack OpStack;
                void* unk48[8];
                ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
                bool HandleException;
            };

            class Object;
            class Value;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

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
                    kNumber = 4,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                        other.AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                        Release();
                }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            Scaleform_Memory_pGlobalHeap->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus.pWeakProxy = 0;
                        value.VS.VObj1 = 0;
                        value.VS.VObj2 = 0;
                    }
                    else
                        ReleaseInternal();
                }

                Value() : Flags(kUndefined) { Bonus.pWeakProxy = 0; }
                enum PopPickType { PopPick };
                SF_INLINE Value(ValueStack& s, PopPickType) : Flags(s.Top0().Flags), Bonus(s.Top0().Bonus), value(s.Top0().value) { --s.pCurrent; }
                Value(InstanceTraits::Traits& tr) { Bonus.pWeakProxy = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                static const Value& GetUndefined();
                void AssignUnsafe(const Value& other);
                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++(Bonus.pWeakProxy)->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void ReleaseWeakRef()
                {
                    WeakProxy* p = Bonus.pWeakProxy;
                    if (--p->RefCount == 0)
                        Scaleform_Memory_pGlobalHeap->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS.VObj1 == NULL; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                void PickUnsafe(Value& other)
                {
                    _mm_prefetch((const char*)&other, _MM_HINT_T1);
                    memcpy(this, &other, sizeof(Value));
                    other.Flags = 0;
                }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                union BonusU
                {
                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_AS3_All;
extern unsigned int S9_AS3_All;
// an AS3 error class TypeInfo the symbol map leaves unnamed
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;
void __cdecl atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            SF_INLINE void ValueStack::PopBack()
            {
                pCurrent->~Value();
                --pCurrent;
            }

            SF_INLINE bool VM::CheckObject(const Value& v)
            {
                if (v.IsNullOrUndefined())
                {
                    ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                    return false;
                }
                return true;
            }

            inline void VM::ThrowTypeError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_TypeErrorTI); }

            struct StackReader
            {
                StackReader(VM& vm) : VMRef(vm), OpStack(vm.OpStack) {}

                VM& GetVM() const { return VMRef; }
                bool CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                    {
                        GetVM().ThrowTypeError(VM::Error(v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
                        return false;
                    }
                    return true;
                }

                VM& VMRef;
                ValueStack& OpStack;
            };

            struct ReadArgs : public StackReader
            {
                enum { eFixedArrSize = 8 };

                ReadArgs(VM& vm, UInt32 arg_count);
                ~ReadArgs();

                const Value* GetCallArgs() const { return ArgNum > eFixedArrSize ? CallArgs.Data.Data : FixedArr; }

                UInt32 ArgNum;
                Value FixedArr[eFixedArrSize];
                ArrayDH<Value, 2, ArrayDefaultPolicy> CallArgs;
            };

            struct ReadArgsObject : public ReadArgs
            {
                ReadArgsObject(VM& vm, UInt32 arg_count) : ReadArgs(vm, arg_count), ArgObject(OpStack, Value::PopPick)
                {
                    CheckObject(ArgObject);
                }

                Value ArgObject;
            };

            struct ReadArgsObjectValue : public ReadArgsObject
            {
                ReadArgsObjectValue(VM& vm, UInt32 arg_count) : ReadArgsObject(vm, arg_count), ArgValue(OpStack, Value::PopPick) {}

                Value ArgValue;
            };

            SF_INLINE void VM::ExecuteUnsafe(const Value& func, const Value& _this, unsigned argc, const Value* argv)
            {
                Value result(Value::GetUndefined());
                ExecuteInternalUnsafe(func, _this, result, argc, argv, true);
            }

            // src: PC_PDB_2019 0x1420de180
            void VM::exec_callmethod(UInt32 method_index, UInt32 arg_count)
            {
                ReadArgsObject args(*this, arg_count);
                if (IsException())
                    return;
                const Traits& tr = GetValueTraits(args.ArgObject);
                ExecuteVTableIndUnsafe(method_index, tr, args.ArgObject, arg_count, args.GetCallArgs());
            }

            inline const Value& Value::GetUndefined()
            {
                if (!(S9_AS3_All & 1))
                {
                    S9_AS3_All |= 1;
                    ::new (&v_AS3_All) Value();
                    atexit(atexit_Scaleform_GFx_AS3_Value_GetUndefined_v);
                }
                return v_AS3_All;
            }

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

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            // stand-in: only the Number class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x1f8];
                ClassTraits::Traits* TraitsNumber;
            };

            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_esc_xattr = 0x72
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:
                    void exec_1OpNumber();

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };


            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_callmethod
#pragma pop_macro("SF_INLINE")

// @f4 0x1420de360
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_GFx_AS3_VM_exec_callobject {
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

// an AS3 error class TypeInfo the symbol map leaves unnamed
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;

// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const Scaleform_String_InitStruct_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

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

    class MemoryHeap;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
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
            class Value;
            class VMFile;

            namespace ClassTraits
            {
                class Traits;
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    bool IsLate() const { return ((Kind >> 2) & 1) != 0; }
                    bool IsRunTime() const { return (Kind & 3) == 1 && !IsLate(); }

                    int NamespaceIndex;
                    int NamespaceSetIndex;
                    int NameIndex;
                    unsigned Kind;
                };
            }

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }

                Value* pCurrent;
            };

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
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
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
                void exec_callobject(UInt32 arg_count);
                bool IsException() const { return HandleException; }
                bool CheckObject(const Value& v);
                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_TypeErrorTI); }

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
                ValueStack OpStack;
                void* unk48[12];
                bool HandleException;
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
                    kNumber = 4,
                    kString = 10,
                    kObject = 12,
                    kThunkFunction = 15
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

                static const Value& GetUndefined();
                void Assign(const ASString& v);
                void Assign(const Value& other);
                void SetNull();
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void AddRefWeakRef() const;
                void AddRefInternal() const;

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VPtr == NULL; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Object* GetObject() const { return (Object*)value.VPtr; }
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

            // stand-in: only the Call slot is reached here
            class Object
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
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* argv);
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_AS3_All;
extern unsigned int S9_AS3_All;
void __cdecl atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(S9_AS3_All & 1))
                {
                    S9_AS3_All |= 1;
                    ::new (&v_AS3_All) Value();
                    atexit(atexit_Scaleform_GFx_AS3_Value_GetUndefined_v);
                }
                return v_AS3_All;
            }

            SF_INLINE bool VM::CheckObject(const Value& v)
            {
                if (v.IsNullOrUndefined())
                {
                    ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                    return false;
                }
                return true;
            }

            template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
            struct ArrayDH
            {
                T* Data;
                UPInt Size;
                SizePolicy Policy;
                MemoryHeap* pHeap;
            };

            struct StackReader
            {
                StackReader(VM& vm) : VMRef(vm), OpStack(vm.OpStack) {}

                VM& GetVM() const { return VMRef; }
                bool CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                    {
                        GetVM().ThrowTypeError(VM::Error(v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
                        return false;
                    }
                    return true;
                }

                VM& VMRef;
                ValueStack& OpStack;
            };

            struct ReadArgs : public StackReader
            {
                enum { eFixedArrSize = 8 };

                ReadArgs(VM& vm, UInt32 arg_count);
                ~ReadArgs();

                const Value* GetCallArgs() const { return ArgNum > eFixedArrSize ? CallArgs.Data : FixedArr; }

                UInt32 ArgNum;
                Value FixedArr[eFixedArrSize];
                ArrayDH<Value> CallArgs;
            };

            struct ReadArgsObject : public ReadArgs
            {
                ReadArgsObject(VM& vm, UInt32 arg_count) : ReadArgs(vm, arg_count), ArgObject(OpStack.Top0())
                {
                    CheckObject(ArgObject);
                }

                Value& ArgObject;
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

            // src: PC_PDB_2019 0x1420de360
            void VM::exec_callobject(UInt32 arg_count)
            {
                ReadArgsObject args(*this, arg_count);
                if (IsException())
                    return;
                args.ArgObject.GetObject()->Call(Value::GetUndefined(), args.ArgObject, arg_count, args.GetCallArgs());
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_callobject
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e1110
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_GFx_AS3_VM_exec_construct {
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

// an AS3 error class TypeInfo the symbol map leaves unnamed
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;

// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const Scaleform_String_InitStruct_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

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

    class MemoryHeap;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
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
            class Value;
            class VMFile;

            namespace ClassTraits
            {
                class Traits;
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    bool IsLate() const { return ((Kind >> 2) & 1) != 0; }
                    bool IsRunTime() const { return (Kind & 3) == 1 && !IsLate(); }

                    int NamespaceIndex;
                    int NamespaceSetIndex;
                    int NameIndex;
                    unsigned Kind;
                };
            }

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }

                Value* pCurrent;
            };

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
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
                    eCannotCallMethodAsConstructor = 1064,
                    eNotConstructorError = 1115,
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
                void exec_construct(UInt32 arg_count);
                bool IsException() const { return HandleException; }
                bool CheckObject(const Value& v);
                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_TypeErrorTI); }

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
                ValueStack OpStack;
                void* unk48[12];
                bool HandleException;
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
                    kNumber = 4,
                    kVTableInd = 7,
                    kString = 10,
                    kObject = 12,
                    kThunkFunction = 15,
                    kVTableIndClosure = 17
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

                static const Value& GetUndefined();
                void Assign(const ASString& v);
                void Assign(const Value& other);
                void SetNull();
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void AddRefWeakRef() const;
                void AddRefInternal() const;

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VPtr == NULL; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Object* GetObject() const { return (Object*)value.VPtr; }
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

            // stand-in: only the Call slot is reached here
            class Object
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
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* argv);
                virtual void vf50();
                virtual void vf58();
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall = false);
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_AS3_All;
extern unsigned int S9_AS3_All;
void __cdecl atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(S9_AS3_All & 1))
                {
                    S9_AS3_All |= 1;
                    ::new (&v_AS3_All) Value();
                    atexit(atexit_Scaleform_GFx_AS3_Value_GetUndefined_v);
                }
                return v_AS3_All;
            }

            SF_INLINE bool VM::CheckObject(const Value& v)
            {
                if (v.IsNullOrUndefined())
                {
                    ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                    return false;
                }
                return true;
            }

            template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
            struct ArrayDH
            {
                T* Data;
                UPInt Size;
                SizePolicy Policy;
                MemoryHeap* pHeap;
            };

            struct StackReader
            {
                StackReader(VM& vm) : VMRef(vm), OpStack(vm.OpStack) {}

                VM& GetVM() const { return VMRef; }
                bool CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                    {
                        GetVM().ThrowTypeError(VM::Error(v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
                        return false;
                    }
                    return true;
                }

                VM& VMRef;
                ValueStack& OpStack;
            };

            struct ReadArgs : public StackReader
            {
                enum { eFixedArrSize = 8 };

                ReadArgs(VM& vm, UInt32 arg_count);
                ~ReadArgs();

                const Value* GetCallArgs() const { return ArgNum > eFixedArrSize ? CallArgs.Data : FixedArr; }

                UInt32 ArgNum;
                Value FixedArr[eFixedArrSize];
                ArrayDH<Value> CallArgs;
            };

            struct ReadArgsObject : public ReadArgs
            {
                ReadArgsObject(VM& vm, UInt32 arg_count) : ReadArgs(vm, arg_count), ArgObject(OpStack.Top0())
                {
                    CheckObject(ArgObject);
                }

                Value& ArgObject;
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

            // src: PC_PDB_2019 0x1420e1110
            void VM::exec_construct(UInt32 arg_count)
            {
                ReadArgsObject args(*this, arg_count);
                if (IsException())
                    return;
                Value& _this = args.ArgObject;
                if (_this.IsNullOrUndefined())
                    ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, *this));
                else if (_this.GetKind() == Value::kVTableInd || _this.GetKind() == Value::kVTableIndClosure)
                    ThrowTypeError(VM::Error(VM::eCannotCallMethodAsConstructor, *this));
                else if (!_this.IsObject())
                    ThrowTypeError(VM::Error(VM::eNotConstructorError, *this));
                else
                    _this.GetObject()->Construct(_this, arg_count, args.GetCallArgs(), false);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_construct
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e12c0
namespace ns_Scaleform_GFx_AS3_VM_exec_constructprop {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp, VM::exec_constructprop
// src: PC_PDB_2019 0x1420e12c0

namespace Scaleform {

typedef unsigned long UInt32;
typedef size_t UPInt;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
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
    virtual void Free(void* p);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" int atexit(void (*)());

namespace Scaleform { namespace GFx { namespace AS3 { struct TypeInfo; } } }
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_ReferenceErrorTI;

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    UInt32 RefCount;
    UInt32 HashFlags;
    unsigned Size;

    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
    ASStringNode* pNode;
};

namespace AS3 {

class VM;
class VMFile;
class VMAppDomain;
class Value;
class Traits;
class Class;
class ThunkInfo;
class VTable;
class SlotInfo;
class PropRef;
class Object;

namespace Abc
{
    class Multiname
    {
        long Ind;
        long NextIndex;
        long NameIndex;
        long Kind;
    };
    enum MultinameKindBits { MN_NS_Qualified = 0, MN_NS_Runtime = 1, MN_NS_Multi = 2, MN_NS_Mask = 3 };
}

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
    bool Result;
};

class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();
    void AddRef() const
    {
        ++RefCount;
        RefCount = (RefCount & ~(7u << 28)) | 0;
        RefCount &= ~0x400000u;
    }
    void* pRCC;
    void* pPrev;
    void* pNext;
    mutable UInt32 RefCount;
};

class Object : public RefCountBaseGC
{
public:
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
    virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall = false);
};

class WeakProxy
{
public:
    void Release()
    {
        if (--RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }
    int RefCount;
};

class Value
{
public:
    enum KindType
    {
        kUndefined = 0, kBoolean, kInt, kUInt, kNumber,
        kThunk, kMethodInd, kVTableInd,
        kInstanceTraits, kClassTraits,
        kString, kNamespace,
        kObject, kClass, kFunction, kThunkFunction, kThunkClosure, kVTableIndClosure
    };
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    struct V1U
    {
        union
        {
            bool VBool;
            int VInt;
            ASStringNode* VStr;
            Object* VObj;
        };
    };
    struct VS_
    {
        V1U _1;
        Object* _2;
    };
    union VU
    {
        VU() {}
        VU(Object* v) { VS._1.VObj = v; }
        VS_ VS;
    };

    Value() : Flags(kUndefined) {}
    ~Value() { Release(); }

    static const Value& GetUndefined()
    {
        static Value v;
        return v;
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    Object* GetObject() const { return value.VS._1.VObj; }

    void AssignUnsafe(const Value& other);
    void AssignUnsafe(Object* v);

    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const
    {
        if (value.VS._1.VObj)
            value.VS._1.VObj->AddRef();
    }
    void AddRefClosure() const
    {
        if (value.VS._2)
            value.VS._2->AddRef();
    }
    void AddRefWeakRef() const { ++Bonus.pWeakProxy->RefCount; }
    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            AddRefString();
            break;
        case kNamespace: case kObject: case kClass: case kFunction: case kThunkFunction:
            AddRefObject();
            break;
        case kThunkClosure: case kVTableIndClosure:
            AddRefClosure();
            break;
        default:
            break;
        }
    }
    void ReleaseInternal();
    void ReleaseWeakRef()
    {
        Bonus.pWeakProxy->Release();
        Bonus.pWeakProxy = 0;
        value.VS._1.VObj = 0;
        value.VS._2 = 0;
        Flags = (Flags & ~kindMask) | kUndefined;
        Flags &= ~weakRefMask;
    }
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

    UInt32 Flags;
    Extra Bonus;
    VU value;
};

inline void Value::AssignUnsafe(const Value& other)
{
    if (&other != this)
    {
        _mm_prefetch((const char*)&other, _MM_HINT_T1);
        memcpy(this, &other, sizeof(Value));
        AddRef();
    }
}

inline void Value::AssignUnsafe(Object* v)
{
    Release();
    Flags = (Flags & ~kindMask) | kObject;
    value = v;
    AddRefObject();
}

class ValueArrayDH
{
public:
    const Value* GetDataPtr() const { return Data; }
    const Value* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ValueStack
{
public:
    Value& Top0() const { return *pCurrent; }
    void Release0() { --pCurrent; }
    Value* pCurrent;
};

class Multiname;

class StackReader
{
public:
    StackReader(VM& vm);
    VM& VMRef;
    ValueStack& OpStack;

    void CheckObject(const Value& v) const;
    VM& GetVM() const { return VMRef; }
    ValueStack& GetOpStack() { return OpStack; }
    Value& Back() { return GetOpStack().Top0(); }
protected:
    void Read(Multiname& obj);
};

class Multiname
{
public:
    Multiname(VMFile& file, const Abc::Multiname& mn);
    ~Multiname();
    bool IsQName() const
    {
        const int bits = Kind & Abc::MN_NS_Mask;
        return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
    }
    int Kind;
    RefCountBaseGC* Obj;
    Value Name;
};

struct ReadArgs : public StackReader
{
    ReadArgs(VM& vm, UInt32 arg_count);
    ~ReadArgs();
    const Value* GetCallArgs() const
    {
        if (ArgNum <= 8)
            return FixedArr;
        else
            return CallArgs.GetDataPtr();
    }
    const unsigned ArgNum;
    Value FixedArr[8];
    ValueArrayDH CallArgs;
};

struct ReadArgsMn : public ReadArgs
{
    inline ReadArgsMn(VMFile& file, UInt32 arg_count, const Abc::Multiname& mn);
    Multiname ArgMN;
};

struct ReadArgsMnObjectRef : public ReadArgsMn
{
    inline ReadArgsMnObjectRef(VMFile& file, UInt32 arg_count, const Abc::Multiname& mn);
    Value& ArgObject;
};

struct TypeInfo;
enum FindPropAttr { FindGet, FindSet, FindCall };
void FindObjProperty(PropRef& result, VM& vm, const Value& scope, const Multiname& mn, FindPropAttr attr = FindGet);

class SlotInfo
{
public:
    enum ValTarget { valGet, valExecute };
    CheckResult GetSlotValueUnsafe(VM& vm, Value& value, const Value& _this, const VTable* vt = 0, ValTarget vtt = valGet) const;
};

class PropRef
{
public:
    PropRef() : pSI(0), SlotIndex(0) {}
    operator bool() const { return IsFound(); }
    bool IsFound() const
    {
        return !(This.IsUndefined() || (IsAsValue() && GetAsValue() == 0) || (IsAsObject() && GetAsObject() == 0));
    }
    enum { SlotInfoFlagMask = 0, ValueFlagMask = 1U, ObjectFlagMask = 2U };
    bool IsAsValue() const { return ((UPInt)pValue & ValueFlagMask) != 0; }
    bool IsAsObject() const { return ((UPInt)pValue & ObjectFlagMask) != 0; }
    Value* GetAsValue() const { return reinterpret_cast<Value*>((UPInt)pValue & ~ValueFlagMask); }
    Object* GetAsObject() const { return reinterpret_cast<Object*>((UPInt)pValue & ~ObjectFlagMask); }
    CheckResult GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt = SlotInfo::valGet) const
    {
        bool result = true;
        switch ((UPInt)pValue & 3U)
        {
        case 0:
            result = pSI->GetSlotValueUnsafe(vm, value, This, 0, vtt);
            break;
        case 1:
            value.AssignUnsafe(*GetAsValue());
            break;
        case 2:
            value.AssignUnsafe(GetAsObject());
            break;
        default:
            break;
        }
        return result;
    }
    union
    {
        const SlotInfo* pSI;
        Value* pValue;
        Object* pObject;
    };
    UPInt SlotIndex;
    Value This;
};

class InstanceTraits_Traits;
class Class
{
public:
    virtual ~Class();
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
    virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall = false);
};

namespace InstanceTraits
{
    class Traits
    {
    public:
        virtual ~Traits();
        virtual void vf1();
        virtual void vf2();
        virtual void vf3();
        virtual void vf4();
        virtual void vf5();
        virtual void vf6();
        virtual void vf7();
        virtual void vf8();
        virtual void vf9();
        virtual void InitOnDemand() const;
        Class& GetClass()
        {
            if (!pConstructor)
                InitOnDemand();
            return *pConstructor;
        }
        unsigned char pad8[0x80];
        Class* pConstructor;
    };
}

namespace ClassTraits
{
    class Traits
    {
    public:
        InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
        unsigned char pad[0xc8];
        InstanceTraits::Traits* ITraits;
    };
}

class VM
{
public:
    enum ErrorID
    {
        eConvertNullToObjectError = 0x3f1,
        eConvertUndefinedToObjectError = 0x3f2,
        eCannotCallMethodAsConstructor = 0x428,
        eUndefinedVarError = 0x429,
        ePropertyNotFoundError = 0x42d
    };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };

    virtual ~VM();
    bool IsException() const { return HandleException; }
    const ClassTraits::Traits* Resolve2ClassTraits(const Multiname& mn, VMAppDomain& appDomain);
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
    void ThrowTypeError(const Error& e);
    void ThrowReferenceError(const Error& e);
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);
    void Execute(const Value& func, const Value& _this, unsigned argc, const Value* argv, bool discard_result = false)
    {
        Value result = Value::GetUndefined();
        ExecuteInternalUnsafe(func, _this, result, argc, argv, !discard_result);
    }
    void exec_constructprop(VMFile& file, const Abc::Multiname& mn, UInt32 arg_count);

    unsigned char pad8[0xa0];
    bool HandleException;
};

class VMAppDomain;

class VMFile
{
public:
    VM& GetVM() const { return VMRef; }
    VMAppDomain& GetAppDomain() const { return *AppDomain; }
    unsigned char pad[0x28];
    VM& VMRef;
    VMAppDomain* AppDomain;
};

inline ReadArgsMn::ReadArgsMn(VMFile& file, UInt32 arg_count, const Abc::Multiname& mn)
    : ReadArgs(file.GetVM(), arg_count)
    , ArgMN(file, mn)
{
    Read(ArgMN);
}

inline ReadArgsMnObjectRef::ReadArgsMnObjectRef(VMFile& file, UInt32 arg_count, const Abc::Multiname& mn)
    : ReadArgsMn(file, arg_count, mn)
    , ArgObject(Back())
{
    CheckObject(ArgObject);
}

inline void StackReader::CheckObject(const Value& v) const
{
    if (v.IsNullOrUndefined())
        GetVM().ThrowTypeError(VM::Error(
            v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError,
            GetVM()));
}

inline void VM::ThrowTypeError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_TypeErrorTI); }
inline void VM::ThrowReferenceError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_ReferenceErrorTI); }

} } }

namespace Scaleform { namespace GFx { namespace AS3 {

void VM::exec_constructprop(VMFile& file, const Abc::Multiname& mn, UInt32 arg_count)
{
    ReadArgsMnObjectRef args(file, arg_count, mn);

    if (IsException())
        return;

    if (args.ArgMN.IsQName())
    {
        const ClassTraits::Traits* ctr = Resolve2ClassTraits(args.ArgMN, file.GetAppDomain());

        if (ctr)
        {
            InstanceTraits::Traits& itr = ctr->GetInstanceTraits();

            itr.GetClass().Construct(args.ArgObject, arg_count, args.GetCallArgs());
            return;
        }
    }

    PropRef prop;

    FindObjProperty(prop, *this, args.ArgObject, args.ArgMN);

    if (prop)
    {
        Value value;

        if (!prop.GetSlotValueUnsafe(*this, value))
            return;

        if (value.IsNullOrUndefined())
            return ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, *this));

        const Value::KindType kind = value.GetKind();
        if (kind == Value::kVTableInd || kind == Value::kVTableIndClosure)
            return ThrowTypeError(VM::Error(VM::eCannotCallMethodAsConstructor, *this));

        if (!Value::IsObject(kind))
            return ThrowReferenceError(VM::Error(VM::eUndefinedVarError, *this));

        value.GetObject()->Construct(args.ArgObject, arg_count, args.GetCallArgs());
    }
    else
    {
        return ThrowReferenceError(VM::Error(VM::ePropertyNotFoundError, *this));
    }
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_constructprop

// @f4 0x1420e1800
namespace ns_Scaleform_GFx_AS3_TR_State_exec_constructsuper {
namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: PC_PDB_2019 (class name).  Free is vtable slot 12.
class MemoryHeap {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void Free(void* p);  // 60
};

}  // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

template <class T>
struct ConstructorMov {
    static void Construct(void* p, const T& source);
    static void ConstructArray(void* p, UPInt count)
    {
        T* pdata = static_cast<T*>(p);
        for (UPInt i = 0; i < count; ++i, ++pdata)
            ::new (pdata) T();
    }
};

// src: Scaleform SDK (class shape): the dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;

    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(&this->Data[this->Size - 1], val);
    }

    T& Back() { return this->Data[this->Size - 1]; }

    __forceinline void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            ConstructorMov<T>::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    __forceinline void PopBack() { Resize(this->Size - 1); }

    const void* pHeap;  // 18
};

template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;

    ValueType Pop();

    ArrayData Data;
};

namespace GFx {
namespace AS3 {

    struct WeakProxy {
        int RefCount;
    };

    class Value {
    public:
        enum KindType { kThunkClosure = 9 };
        enum { kKindMask = 0x1f, kWeakRefBit = 9 };

        __forceinline ~Value() { Release(); }

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > kThunkClosure; }
        bool IsWeakRef() const { return ((Flags >> kWeakRefBit) & 1) != 0; }

        __forceinline void Release()
        {
            const unsigned int flags = Flags;
            if (IsRefCounted()) {
                if (IsWeakRef()) {
                    WeakProxy* pProxy = Bonus.pWeakProxy;
                    if (--pProxy->RefCount == 0)
                        Scaleform_Memory_pGlobalHeap->Free(pProxy);
                    Flags = flags & ~(kKindMask | (1u << kWeakRefBit));
                    Bonus.pWeakProxy = nullptr;
                    p0 = nullptr;
                    p1 = nullptr;
                } else {
                    ReleaseInternal();
                }
            }
        }

        void ReleaseInternal();  // Value::ReleaseInternal

        // src: Scaleform SDK (shape): drop the proxy reference, then the value is undefined.
        void ReleaseWeakRef()
        {
            if (--Bonus.pWeakProxy->RefCount == 0)
                Scaleform_Memory_pGlobalHeap->Free(Bonus.pWeakProxy);
            Flags &= ~(kKindMask | (1u << kWeakRefBit));
            Bonus.pWeakProxy = nullptr;
            p0 = nullptr;
            p1 = nullptr;
        }

        unsigned int Flags;  // 00
        union {
            WeakProxy* pWeakProxy;
        } Bonus;             // 08
        void* p0;            // 10
        void* p1;            // 18
    };

    namespace Instances {
        namespace fl {
            class Namespace;
        }
    }


    // src: PC_PDB_2019 (class and member names)
    class VM;

    class VMFile {
    public:
        char pad00[0x28];
        VM* pVM;  // 28
    };

    class CallFrame {
    public:
        char pad00[0x28];
        VMFile* pFile;  // 28
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_constructsuper = 0x49 };
        }
    }

    namespace TR {
        class State;
    }

    // src: PC_PDB_2019 (class and member names)
    class Tracer {
    private:
        friend class TR::State;
        void PushNewOpCode(Abc::Code::OpCode op, UPInt arg);

        VM& GetVM() const { return *pCallFrame->pFile->pVM; }

        char pad00[0x20];
        CallFrame* pCallFrame;  // 20
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_constructsuper(unsigned long arg_count);

            Value PopOpValue() { return reinterpret_cast<ArrayBase<ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> >&>(OpStack).Pop(); }

            Value& GetRegister(unsigned long ind) { return Registers[ind]; }

            void PushOp(const Value& v) { OpStack.PushBack(v); }

            Tracer* pTracer;                 // 00
            char pad08[0x18 - 0x08];
            Value* Registers;                // 18
            char pad20[0x38 - 0x20];
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> OpStack;     // 38
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> ScopeStack;  // 58
        };

        // src: PC_PDB_2019 (struct names).  The arguments an instruction reads off the stack.
        struct ReadArgs {
            ReadArgs(VM& vm, State& s, unsigned long arg_count);
            ~ReadArgs();

            VM& rVM;          // 00
            State& rState;    // 08
            unsigned ArgNum;  // 10
            char pad14[0x140 - 0x14];
        };

        struct ReadArgsObject : public ReadArgs {
            ReadArgsObject(VM& vm, State& s, unsigned long arg_count) : ReadArgs(vm, s, arg_count), ArgObject(s.PopOpValue()) { ++ArgNum; }

            Value ArgObject;  // 140
        };

    }  // namespace TR
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420e1800
void TR::State::exec_constructsuper(unsigned long arg_count)
{
    pTracer->PushNewOpCode(Abc::Code::op_constructsuper, arg_count);
    ReadArgsObject args(pTracer->GetVM(), *this, arg_count);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_constructsuper

// @f4 0x1420e1900
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_GFx_AS3_VM_exec_constructsuper {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const Scaleform_String_InitStruct_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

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
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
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
        typedef T ValueType;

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

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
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

            namespace InstanceTraits
            {
                class Traits;
            }

            struct ThunkInfo;
            class Value;

            // stand-in: only the parent link and the Super slot are reached here
            class Traits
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
                virtual void vf50();
                virtual void vf58();
                virtual void Super(const Traits& ot, Value& _this, unsigned argc, const Value* argv) const;

                const Traits* GetParent() const { return pParent; }

                char unk08[0x88];
                const Traits* pParent;
            };
            struct TypeInfo;
            class Value;

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }
                void PopBack();

                Value* pCurrent;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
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
                void exec_constructsuper(const Traits& ot, UInt32 arg_count);
                Traits& GetValueTraits(const Value& v) const;
                bool IsException() const { return HandleException; }
                void ExecuteUnsafe(const Value& func, const Value& _this, unsigned argc, const Value* argv);

            private:
                void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack);
                void ExecuteVTableIndUnsafe(UInt32 ind, const Traits& tr, Value& _this, unsigned argc, const Value* argv);

            public:
                bool CheckObject(const Value& v);
                void ThrowTypeError(const Error& e);

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                InstanceTraits::Traits& GetITraitsNumber() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[5];
                ValueStack OpStack;
                void* unk48[8];
                ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
                bool HandleException;
            };

            class Object;
            class Value;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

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
                    kNumber = 4,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                        other.AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                        Release();
                }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            Scaleform_Memory_pGlobalHeap->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus.pWeakProxy = 0;
                        value.VS.VObj1 = 0;
                        value.VS.VObj2 = 0;
                    }
                    else
                        ReleaseInternal();
                }

                Value() : Flags(kUndefined) { Bonus.pWeakProxy = 0; }
                enum PopPickType { PopPick };
                SF_INLINE Value(ValueStack& s, PopPickType) : Flags(s.Top0().Flags), Bonus(s.Top0().Bonus), value(s.Top0().value) { --s.pCurrent; }
                Value(InstanceTraits::Traits& tr) { Bonus.pWeakProxy = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                static const Value& GetUndefined();
                void AssignUnsafe(const Value& other);
                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++(Bonus.pWeakProxy)->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void ReleaseWeakRef()
                {
                    WeakProxy* p = Bonus.pWeakProxy;
                    if (--p->RefCount == 0)
                        Scaleform_Memory_pGlobalHeap->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS.VObj1 == NULL; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                void PickUnsafe(Value& other)
                {
                    _mm_prefetch((const char*)&other, _MM_HINT_T1);
                    memcpy(this, &other, sizeof(Value));
                    other.Flags = 0;
                }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                union BonusU
                {
                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_AS3_All;
extern unsigned int S9_AS3_All;
// an AS3 error class TypeInfo the symbol map leaves unnamed
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;
void __cdecl atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            SF_INLINE void ValueStack::PopBack()
            {
                pCurrent->~Value();
                --pCurrent;
            }

            SF_INLINE bool VM::CheckObject(const Value& v)
            {
                if (v.IsNullOrUndefined())
                {
                    ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                    return false;
                }
                return true;
            }

            inline void VM::ThrowTypeError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_TypeErrorTI); }

            struct StackReader
            {
                StackReader(VM& vm) : VMRef(vm), OpStack(vm.OpStack) {}

                VM& GetVM() const { return VMRef; }
                bool CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                    {
                        GetVM().ThrowTypeError(VM::Error(v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
                        return false;
                    }
                    return true;
                }

                VM& VMRef;
                ValueStack& OpStack;
            };

            struct ReadArgs : public StackReader
            {
                enum { eFixedArrSize = 8 };

                ReadArgs(VM& vm, UInt32 arg_count);
                ~ReadArgs();

                const Value* GetCallArgs() const { return ArgNum > eFixedArrSize ? CallArgs.Data.Data : FixedArr; }

                UInt32 ArgNum;
                Value FixedArr[eFixedArrSize];
                ArrayDH<Value, 2, ArrayDefaultPolicy> CallArgs;
            };

            struct ReadArgsObject : public ReadArgs
            {
                ReadArgsObject(VM& vm, UInt32 arg_count) : ReadArgs(vm, arg_count), ArgObject(OpStack, Value::PopPick)
                {
                    CheckObject(ArgObject);
                }

                Value ArgObject;
            };

            struct ReadArgsObjectValue : public ReadArgsObject
            {
                ReadArgsObjectValue(VM& vm, UInt32 arg_count) : ReadArgsObject(vm, arg_count), ArgValue(OpStack, Value::PopPick) {}

                Value ArgValue;
            };

            SF_INLINE void VM::ExecuteUnsafe(const Value& func, const Value& _this, unsigned argc, const Value* argv)
            {
                Value result(Value::GetUndefined());
                ExecuteInternalUnsafe(func, _this, result, argc, argv, true);
            }

            // src: PC_PDB_2019 0x1420e1900
            void VM::exec_constructsuper(const Traits& ot, UInt32 arg_count)
            {
                ReadArgsObject args(*this, arg_count);
                if (IsException())
                    return;
                const Traits* parent = ot.GetParent();
                if (parent)
                    parent->Super(ot, args.ArgObject, arg_count, args.GetCallArgs());
            }

            inline const Value& Value::GetUndefined()
            {
                if (!(S9_AS3_All & 1))
                {
                    S9_AS3_All |= 1;
                    ::new (&v_AS3_All) Value();
                    atexit(atexit_Scaleform_GFx_AS3_Value_GetUndefined_v);
                }
                return v_AS3_All;
            }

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

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            // stand-in: only the Number class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x1f8];
                ClassTraits::Traits* TraitsNumber;
            };

            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_esc_xattr = 0x72
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:
                    void exec_1OpNumber();

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };


            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_constructsuper
#pragma pop_macro("SF_INLINE")
