// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include <string.h>
#include <new>

// @f4 0x142051760
namespace ns_Scaleform_AsString_unsigned_long {
extern uint8_t string_2439;

void Scaleform_String_ctor_void(void* arg1, void* arg2);
void Scaleform_MsgFormat_ctor(void* context, void* source);
void Scaleform_MsgFormat_Parse(void* context, uint8_t* name);
void Scaleform_MsgFormat_FormatD1_unsigned_long(void* context, void* arg2);
void Scaleform_MsgFormat_FinishFormatD(void* context);
void Scaleform_MsgFormat_dtor(void* context);

struct Source
{
    uint32_t field0;
    uint32_t unk04;
    void* ptr;
    uint64_t unk10;
    uint64_t unk18;
};

struct Context
{
    uint8_t unk00[0x400];
};

void* Scaleform_AsString_unsigned_long(void* arg1, void* arg2)
{
    Scaleform_String_ctor_void(arg1, arg2);

    Source source;
    source.field0 = 0;
    source.ptr = arg1;

    Context context;
    Scaleform_MsgFormat_ctor(&context, &source);
    Scaleform_MsgFormat_Parse(&context, &string_2439);
    Scaleform_MsgFormat_FormatD1_unsigned_long(&context, arg2);
    Scaleform_MsgFormat_FinishFormatD(&context);
    Scaleform_MsgFormat_dtor(&context);

    return arg1;
}
}   // namespace ns_Scaleform_AsString_unsigned_long

// @f4 0x142052150
namespace ns_Scaleform_Format_long {
struct MsgFormat
{
    char m_pad[0x10];
    unsigned __int64 m_result;
    char m_rest[0x3df];
};

extern "C" void Scaleform_MsgFormat_ctor(void* self, const void* sink);
extern "C" void Scaleform_MsgFormat_Parse(void* self, const char* format);
extern "C" void Scaleform_MsgFormat_FormatD1_long(void* self, const long* value);
extern "C" void Scaleform_MsgFormat_FinishFormatD(void* self);
extern "C" void Scaleform_MsgFormat_dtor(void* self);

// src: PC_PDB_2019 0x142052150
unsigned __int64 Scaleform_Format_long(const void* sink, const char* format, const long& value)
{
    MsgFormat msg;
    Scaleform_MsgFormat_ctor(&msg, sink);
    Scaleform_MsgFormat_Parse(&msg, format);
    Scaleform_MsgFormat_FormatD1_long(&msg, &value);
    Scaleform_MsgFormat_FinishFormatD(&msg);
    unsigned __int64 result = msg.m_result;
    Scaleform_MsgFormat_dtor(&msg);
    return result;
}
}   // namespace ns_Scaleform_Format_long

// @f4 0x1420521e0
namespace ns_Scaleform_Format_unsigned_long {
namespace Scaleform
{
namespace MsgFormat
{
class Sink
{
public:
    uint8_t data[0x18];
};

class MsgFormat
{
public:
    uint8_t data[0x400];
};
}

uint64_t Format(MsgFormat::Sink const& result, const char* fmt, const unsigned long& v1);
}

void Scaleform_MsgFormat_ctor(Scaleform::MsgFormat::MsgFormat* parsedFormat, Scaleform::MsgFormat::Sink const& result);
void Scaleform_MsgFormat_Parse(Scaleform::MsgFormat::MsgFormat* parsedFormat, const char* fmt);
void Scaleform_MsgFormat_FormatD1_unsigned_long(Scaleform::MsgFormat::MsgFormat* parsedFormat, const unsigned long& v1);
void Scaleform_MsgFormat_FinishFormatD(Scaleform::MsgFormat::MsgFormat* parsedFormat);
void Scaleform_MsgFormat_dtor(Scaleform::MsgFormat::MsgFormat* parsedFormat);

// src: PC_PDB_2019 0x1420521e0
uint64_t Scaleform::Format(MsgFormat::Sink const& result, const char* fmt, const unsigned long& v1)
{
    MsgFormat::MsgFormat parsed_format;
    Scaleform_MsgFormat_ctor(&parsed_format, result);
    Scaleform_MsgFormat_Parse(&parsed_format, fmt);
    Scaleform_MsgFormat_FormatD1_unsigned_long(&parsed_format, v1);
    Scaleform_MsgFormat_FinishFormatD(&parsed_format);
    uint64_t value = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(&parsed_format) + 0x10);
    Scaleform_MsgFormat_dtor(&parsed_format);
    return value;
}
}   // namespace ns_Scaleform_Format_unsigned_long

// @f4 0x142052270
namespace ns_Scaleform_Format_double {
namespace Scaleform {

class MsgFormat {
public:
    class Sink {
    public:
        int Kind;
        char* pBuffer;
        uint64_t BufferSize;
    };

    MsgFormat(const Sink& sink) throw();
    virtual ~MsgFormat() throw();
    void Parse(const char* fmt) throw();
    template <class T> void FormatD1(const T& v) throw();
    void FinishFormatD() throw();

    uint64_t GetResultLength() const { return ResultLength; }

private:
    char data0[8];
    uint64_t ResultLength;      // 0x10
    char data[0x3e8];
};

// src: PC_PDB_2019 0x142052270
template <class T1>
uint64_t Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1)
{
    MsgFormat parsed_format(result);
    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FinishFormatD();
    return parsed_format.GetResultLength();
}

template uint64_t Format<double>(const MsgFormat::Sink& result, const char* fmt, const double& v1);

}
}   // namespace ns_Scaleform_Format_double

// @f4 0x1420726c0
namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_u_int {
namespace Scaleform {

struct StringBuffer {
    uint8_t data[0x20];
};

struct LongFormatter {
    uint8_t data[0x60];
};

struct FormatResult {
    const char* text;
    uint64_t length;
};

extern const char Scaleform_String_InitStruct_vftable[];

void Scaleform_LongFormatter_ctor_u_int(LongFormatter* fmt, uint32_t value);
void Scaleform_LongFormatter_Convert(LongFormatter* fmt);
void Scaleform_LongFormatter_GetResult(LongFormatter* fmt, FormatResult* result);
void Scaleform_StringBuffer_AppendString_char_int64(StringBuffer* sb, const char* text, uint64_t length);
void Scaleform_Formatter_dtor(LongFormatter* fmt);

StringBuffer& operator<<(StringBuffer& sb, uint32_t v);

}

// src: PC_PDB_2019 0x1420726c0
Scaleform::StringBuffer& Scaleform::operator<<(Scaleform::StringBuffer& sb, uint32_t v)
{
    LongFormatter fmt;
    FormatResult r;

    Scaleform_LongFormatter_ctor_u_int(&fmt, v);
    Scaleform_LongFormatter_Convert(&fmt);
    Scaleform_LongFormatter_GetResult(&fmt, &r);
    Scaleform_StringBuffer_AppendString_char_int64(&sb, r.text, r.length);
    *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(&fmt) + 0x18) = Scaleform_String_InitStruct_vftable;
    Scaleform_Formatter_dtor(&fmt);

    return sb;
}
}   // namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_u_int

// @f4 0x142072750
namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_long {
struct Fmt
{
    char buf[0x18];
    void* vt;
    char buf2[0x40];
};

struct R
{
    void* p;
    void* e;
};

extern unsigned char Scaleform_String_InitStruct_vftable[];
void Scaleform_StringBuffer_AppendString_char_int64(void*, void*, void*);
void Scaleform_LongFormatter_ctor_long(void*);
void Scaleform_Formatter_dtor(void*);
void Scaleform_LongFormatter_Convert(void*);
void Scaleform_LongFormatter_GetResult(void*, void*);

void* Scaleform_operator_shl_Scaleform_StringBuffer_long(void* sb)
{
    Fmt fmt;
    R r;
    Scaleform_LongFormatter_ctor_long(&fmt);
    Scaleform_LongFormatter_Convert(&fmt);
    Scaleform_LongFormatter_GetResult(&fmt, &r);
    Scaleform_StringBuffer_AppendString_char_int64(sb, r.p, r.e);
    fmt.vt = Scaleform_String_InitStruct_vftable;
    Scaleform_Formatter_dtor(&fmt);
    return sb;
}
}   // namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_long

// @f4 0x1420727e0
namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_u_long {
extern const void* Scaleform_String_InitStruct_vftable[];

extern "C" void Scaleform_LongFormatter_ctor_u_long(void* formatter, unsigned long value);
extern "C" void Scaleform_LongFormatter_Convert(void* formatter);
extern "C" void Scaleform_LongFormatter_GetResult(void* formatter, void* result);
extern "C" void Scaleform_StringBuffer_AppendString_char_int64(void* sb, const char* text, long long length);
extern "C" void Scaleform_Formatter_dtor(void* formatter);

namespace Scaleform
{

class StringBuffer
{
};

struct StringResult
{
    const char* text;
    long long length;
};

struct LongFormatter
{
    unsigned char data[0x60];
};

// src: PC_PDB_2019 0x1420727e0
StringBuffer& operator<<(StringBuffer& sb, unsigned long v)
{
    StringResult r;
    LongFormatter fmt;
    Scaleform_LongFormatter_ctor_u_long(&fmt, v);
    Scaleform_LongFormatter_Convert(&fmt);
    Scaleform_LongFormatter_GetResult(&fmt, &r);
    Scaleform_StringBuffer_AppendString_char_int64(&sb, r.text, r.length);
    *reinterpret_cast<const void**>(reinterpret_cast<uint8_t*>(&fmt) + 0x18) = Scaleform_String_InitStruct_vftable;
    Scaleform_Formatter_dtor(&fmt);
    return sb;
}

}
}   // namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_u_long

// @f4 0x142072890
namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_int64 {
extern const void* Scaleform_String_InitStruct_vftable;
extern "C" void Scaleform_LongFormatter_ctor_int64(void* formatter, __int64 value);
extern "C" void Scaleform_LongFormatter_Convert(void* formatter);
extern "C" void Scaleform_LongFormatter_GetResult(void* formatter, void* result);
extern "C" void Scaleform_StringBuffer_AppendString_char_int64(void* sb, const char* data, __int64 length);
extern "C" void Scaleform_Formatter_dtor(void* formatter);

namespace Scaleform
{

class MemoryHeap;

class StringBuffer
{
 public:
    char* pData;
    unsigned __int64 Size;
    unsigned __int64 BufferSize;
    unsigned __int64 GrowSize;
    bool LengthIsSize;
    unsigned char pad29[7];
    MemoryHeap* pHeap;
};

class Formatter
{
 public:
    unsigned char data[0x28];
};

class LongFormatter : public Formatter
{
 public:
    unsigned char data2[0x38];
};

struct StringResult
{
    const char* data;
    __int64 length;
};

// src: PC_PDB_2019 0x142072890
StringBuffer& operator<<(StringBuffer& sb, __int64 v)
{
    LongFormatter r;
    Scaleform_LongFormatter_ctor_int64(&r, v);
    Scaleform_LongFormatter_Convert(&r);
    StringResult fmt;
    Scaleform_LongFormatter_GetResult(&r, &fmt);
    Scaleform_StringBuffer_AppendString_char_int64(&sb, fmt.data, fmt.length);
    *reinterpret_cast<const void**>(reinterpret_cast<uint8_t*>(&r) + 0x18) = &Scaleform_String_InitStruct_vftable;
    Scaleform_Formatter_dtor(&r);
    return sb;
}

}
}   // namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_int64

// @f4 0x142072920
namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_u_int64 {
namespace Scaleform {

class StringBuffer {
public:
    void AppendString(const char* text, long long length);
};

class Formatter {
public:
    virtual ~Formatter();
};

class LongFormatter : public Formatter {
public:
    LongFormatter(unsigned long long value);
    void Convert();
};

StringBuffer& operator<<(StringBuffer& sb, unsigned long long v);

}

extern "C" void Scaleform_LongFormatter_ctor_u_int64(void* formatter, unsigned long long value);
extern "C" void Scaleform_LongFormatter_Convert(void* formatter);
extern "C" void Scaleform_LongFormatter_GetResult(void* formatter, void* result);
extern "C" void Scaleform_StringBuffer_AppendString_char_int64(void* sb, const char* text, long long length);
extern "C" void Scaleform_Formatter_dtor(void* formatter);
extern const void* Scaleform_String_InitStruct_vftable;

// src: PC_PDB_2019 0x142072920
Scaleform::StringBuffer& Scaleform::operator<<(Scaleform::StringBuffer& sb, unsigned long long v)
{
    struct Result {
        const char* text;
        long long length;
    } r;
    char fmt[0x60];
    Scaleform_LongFormatter_ctor_u_int64(fmt, v);
    Scaleform_LongFormatter_Convert(fmt);
    Scaleform_LongFormatter_GetResult(fmt, &r);
    Scaleform_StringBuffer_AppendString_char_int64(&sb, r.text, r.length);
    *reinterpret_cast<const void**>(fmt + 0x18) = &Scaleform_String_InitStruct_vftable;
    Scaleform_Formatter_dtor(fmt);
    return sb;
}
}   // namespace ns_Scaleform_operator_shl_Scaleform_StringBuffer_u_int64

// @f4 0x14207afc0
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_AddChild {
namespace Scaleform {

namespace Render {

class TreeNode;

// src: PC_PDB_2019 (Render::Rect<double>, the scroll rectangle; copied member by member)
template <class T>
class Rect
{
public:
    void SetRect(const Rect<T>& r)
    {
        x1 = r.x1;
        y1 = r.y1;
        x2 = r.x2;
        y2 = r.y2;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

}  // namespace Render

// src: PC_PDB_2019 (Ptr<C>: one pointer)
template <class C>
class Ptr
{
public:
    C* pObject;
};

// src: PC_PDB_2019 (RefCountBaseWeakSupport<C,Stat>: vtable, count, weak proxy; 0x18 bytes)
class RefCountWeakSupportImpl
{
public:
    virtual ~RefCountWeakSupportImpl();

    int RefCount;
    void* pWeakProxy;
};

template <class C, int Stat>
class RefCountBaseWeakSupport : public RefCountWeakSupportImpl
{
};

namespace GFx {

class ASMovieRootBase;
class InteractiveObject;
class DisplayObject;
class AvmDisplayObjBase;

// src: PC_PDB_2019 (LogBase<C>: vtable only)
template <class C>
class LogBase
{
public:
    virtual ~LogBase();
};

// src: PC_PDB_2019 (GFx::ResourceId, 4 bytes)
class ResourceId
{
public:
    unsigned Id;
};

// src: PC_PDB_2019 (GFx::DisplayObjectBase, 0x70 bytes; mask names reasoned from this function)
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
    enum FlagMasks
    {
        Mask_Unloaded = 0x10,
        Mask_InteractiveObject = 0x80,
        Mask_ScriptableObject = 0x100,
        Mask_JustLoaded = 0x1000
    };

    static bool IsInteractiveObjectFlag(unsigned short flags) { return (flags & Mask_InteractiveObject) != 0; }
    bool IsScriptableObject() const { return (Flags & Mask_ScriptableObject) != 0; }
    DisplayObjectBase* GetParent() const { return pParentChar; }

    // The AVM half of the object lives AvmObjOffset * 4 bytes into it.
    AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<size_t>(this) + (static_cast<size_t>(AvmObjOffset) << 2));
    }

    inline DisplayObject* CharToScriptableObject();
    inline InteractiveObject* CharToInteractiveObject_Unsafe();

    ASMovieRootBase* pASRoot;                  // 0x20
    ResourceId Id;                             // 0x28
    int Depth;                                 // 0x2c
    unsigned CreateFrame;                      // 0x30
    union
    {
        InteractiveObject* pParent;            // 0x38
        DisplayObjectBase* pParentChar;
    };
    float LastHitTestX;                        // 0x40
    float LastHitTestY;                        // 0x44
    Ptr<Render::TreeNode> pRenNode;            // 0x48
    void* pGeomData;                           // 0x50
    void* pPerspectiveData;                    // 0x58
    void* pIndXFormData;                       // 0x60
    unsigned short ClipDepth;                  // 0x68
    unsigned short Flags;                      // 0x6a
    unsigned char BlendMode;                   // 0x6c
    unsigned char AvmObjOffset;                // 0x6d
};

// src: PC_PDB_2019 (GFx::DisplayObject; the scroll rectangle pointer at 0x80, name reasoned)
class DisplayObject : public DisplayObjectBase
{
public:
    const Render::Rect<double>* GetScrollRect() const { return pScrollRect; }
    void SetScrollRect(const Render::Rect<double>* prect);

    void* pUnknown70;                          // 0x70
    void* pUnknown78;                          // 0x78
    Render::Rect<double>* pScrollRect;         // 0x80
};

// src: PC_PDB_2019 (GFx::InteractiveObject)
class InteractiveObject : public DisplayObject
{
public:
    bool IsInPlayList() const;
};

inline DisplayObject* DisplayObjectBase::CharToScriptableObject()
{
    return IsScriptableObject() ? static_cast<DisplayObject*>(this) : 0;
}

inline InteractiveObject* DisplayObjectBase::CharToInteractiveObject_Unsafe()
{
    return static_cast<InteractiveObject*>(this);
}

// src: PC_PDB_2019 (GFx::DisplayList: the entry count at +8, the change flags at +0x2a)
class DisplayList
{
public:
    unsigned long long GetCount() const { return Count; }
    void SetFlags(unsigned char flags) { Flags |= flags; }
    void AddEntryAtIndex(DisplayObjectBase* powner, unsigned long long index, DisplayObjectBase* ch);

    void* pEntries;                            // 0x00
    unsigned long long Count;                  // 0x08
    char Unknown10[0x2a - 0x10];
    unsigned char Flags;                       // 0x2a
};

// src: PC_PDB_2019 (GFx::DisplayObjContainer: the display list at 0xd8)
class DisplayObjContainer : public InteractiveObject
{
public:
    DisplayList& GetDisplayList() { return mDisplayList; }

    char Unknown88[0xd8 - 0x88];
    DisplayList mDisplayList;                  // 0xd8
};

class AvmInteractiveObjBase;
class AvmDisplayObjContainerBase;

// src: PC_PDB_2019 (GFx::AvmDisplayObjBase vtable: slot 1 ToAvmInteractiveObjBase, slot 5 ToAvmDispContainerBase,
// slot 19 takes a bool, name reasoned)
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    virtual void* ToAvmSpriteBase();
    virtual void* ToAvmButtonBase();
    virtual void* ToAvmTextFieldBase();
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void OnAdded(bool byTimeline);
};

class AvmInteractiveObjBase
{
public:
    virtual ~AvmInteractiveObjBase();
};

class AvmDisplayObjContainerBase
{
public:
    virtual ~AvmDisplayObjContainerBase();
};

// The application domain copy is gated by this global flag (meaning unknown).
extern bool Scaleform_GFx_AS3_VMAppDomain_Enabled;

namespace AS3 {

// src: PC_PDB_2019 (AS3::AvmDisplayObj, 0x38 bytes: the display object at 0x18, a pointer at 0x28 shared with children)
class AvmDisplayObj : public AvmDisplayObjBase
{
public:
    DisplayObjContainer* GetDisplayObjContainer() const { return static_cast<DisplayObjContainer*>(pDispObj); }

    void* pUnknown08;                          // 0x08
    void* pUnknown10;                          // 0x10
    DisplayObject* pDispObj;                   // 0x18
    void* pUnknown20;                          // 0x20
    void* pAppDomain;                          // 0x28 name reasoned
    void* pUnknown30;                          // 0x30
};

// src: PC_PDB_2019 (AS3::AvmInteractiveObj, 0x48 bytes: AvmInteractiveObjBase at 0x38)
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
    void MoveBranchInPlayList();

    void* pUnknown40;                          // 0x40
};

// src: PC_PDB_2019 (AS3::AvmDisplayObjContainer, 0x50 bytes: AvmDisplayObjContainerBase at 0x48)
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
public:
    void AddChild(DisplayObjectBase* ch);
    DisplayObjectBase* RemoveChild(DisplayObjectBase* ch);
    bool SetChildIndex(DisplayObjectBase* ch, unsigned index);
};

inline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjectBase* po)
{
    return static_cast<AvmDisplayObjContainer*>(po->GetAvmObjImpl()->ToAvmDispContainerBase());
}

inline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
{
    return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
}

inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
{
    return po ? static_cast<AvmDisplayObj*>(po->GetAvmObjImpl()) : 0;
}

// src: PC_PDB_2019 0x14207afc0
void AvmDisplayObjContainer::AddChild(DisplayObjectBase* ch)
{
    DisplayList& dl = GetDisplayObjContainer()->GetDisplayList();
    unsigned long long index = dl.GetCount();
    if (ch->GetParent())
    {
        if (ch->GetParent() == GetDisplayObjContainer())
        {
            SetChildIndex(ch, static_cast<unsigned>(index - 1));
            return;
        }
        ToAvmDisplayObjContainer(ch->GetParent())->RemoveChild(ch);
    }

    // Q14: the 64-bit count is passed truncated to 32 bits (the game loads it whole and passes r8d).
    dl.AddEntryAtIndex(GetDisplayObjContainer(), static_cast<unsigned>(index), ch);
    dl.SetFlags(3);
    ch->pParentChar = GetDisplayObjContainer();

    // Q14: the flags go through a local (read before the depth store, stored, then tested from the local);
    // written on the member the clear becomes a read-modify-write and the test re-reads it.
    unsigned flags = ch->Flags;
    ch->Depth = -1;
    // Q14: the mask is narrowed to 16 bits (and eax, 0xefef rather than 0xffffefef).
    flags &= static_cast<unsigned short>(~(DisplayObjectBase::Mask_Unloaded | DisplayObjectBase::Mask_JustLoaded));
    ch->Flags = static_cast<unsigned short>(flags);
    if (DisplayObjectBase::IsInteractiveObjectFlag(flags))
    {
        InteractiveObject* pio = ch->CharToInteractiveObject_Unsafe();
        if (pio->IsInPlayList())
            ToAvmInteractiveObj(pio)->MoveBranchInPlayList();
    }

    DisplayObject* pdispObj = ch->CharToScriptableObject();
    AvmDisplayObj* pavmObj = ToAvmDisplayObj(pdispObj);
    if (Scaleform_GFx_AS3_VMAppDomain_Enabled)
        pavmObj->pAppDomain = pAppDomain;
    pavmObj->OnAdded(false);

    const Render::Rect<double>* pscrollRect = pdispObj->GetScrollRect();
    if (pscrollRect)
    {
        Render::Rect<double> r;
        r.SetRect(*pscrollRect);
        pdispObj->SetScrollRect(&r);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_AddChild

// @f4 0x14207b1e0
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_AddChildAt {
// src: PC_PDB_2019 0x14207b1e0 (function name, parameter names, the local r)
// src: PDB 1.10.155 (class, struct, member, method and enumerator names, layouts and template arguments of the stand-in types;
// the gaps and the unnamed virtual slots are named by offset)
namespace Scaleform
{
// src: PDB 1.10.155 (class template, base)
template <int Tag>
class NewOverrideBase
{
};

// src: PDB 1.10.155 (class, the count of the objects that are not shared between threads)
class RefCountNTSImplCore
{
protected:
    mutable int RefCount;

public:
    virtual ~RefCountNTSImplCore();
};

// src: PDB 1.10.155 (class, base, AddRef inline, Release out of line)
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const { RefCount++; }
    void Release() const;
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, base, member pWeakProxy)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy* pWeakProxy;

public:
    virtual ~RefCountWeakSupportImpl();
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};

// src: PDB 1.10.155 (struct, the array policy: the capacity member)
struct ArrayDefaultPolicy
{
private:
    size_t Capacity;
};

// src: PDB 1.10.155 (struct template, the local-heap allocator of movable objects)
template <class ElemT, int Tag>
struct AllocatorLH
{
};

// src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ValueType;

    ElemT* Data;
    size_t Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, the general array data)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
{
};

// src: PDB 1.10.155 (class template, the resizable array over its data, GetSize)
template <class ArrayDataT>
class ArrayBase
{
public:
    size_t GetSize() const { return Data.Size; }

    ArrayDataT Data;
};

// src: PDB 1.10.155 (class template, the local-heap array)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
{
};

namespace Render
{
// src: PDB 1.10.155 (class template, the four corner members)
template <class T>
class RectData
{
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

// src: PDB 1.10.155 (class template, base, the copy constructor and the SetRect it goes through)
template <class T>
class Rect : public RectData<T>
{
public:
    Rect(const Rect<T>& source) { SetRect(source); }

    void SetRect(const Rect<T>& source) { SetRect(source.x1, source.y1, source.x2, source.y2); }
    void SetRect(T left, T top, T right, T bottom)
    {
        this->x1 = left;
        this->y1 = top;
        this->x2 = right;
        this->y2 = bottom;
    }
};
}

namespace GFx
{
class DisplayObject;
class DisplayObjContainer;
class InteractiveObject;
class MovieDefRootNode;
class AvmDisplayObjBase;

class ASMovieRootBase;
class DisplayObjectBase;

// src: PDB 1.10.155 (class template, slot 0 and the verbose-errors slot)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
};

// src: PDB 1.10.155 (class, bases, the members and the 82 virtual slots; the flag masks this code tests, the accessors
// and cast helpers it calls); the unnamed slots are named by offset
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
protected:
    enum FlagMasks
    {
        Mask_Unloaded = 0x10,
        Mask_InteractiveObject = 0x80,
        Mask_ScriptableObject = 0x100,
        Mask_Unloading = 0x1000
    };

public:
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknown038();
    virtual void unknownVirtual040();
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
    virtual void unknown138();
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
    virtual void SetAcceptAnimMoves(bool);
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
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();

    AvmDisplayObjBase* GetAvmObjImpl();

    InteractiveObject* GetParent() const { return pParent; }
    void SetParent(InteractiveObject* parent) { pParent = parent; }
    void SetDepth(int newDepth) { Depth = newDepth; }

    void SetUnloaded(bool on = true)
    {
        if (!on)
            SetUnloading(false);
        (on) ? (Flags |= Mask_Unloaded) : (Flags &= (~Mask_Unloaded));
    }
    void SetUnloading(bool on = true) { (on) ? (Flags |= Mask_Unloading) : (Flags &= (~Mask_Unloading)); }

    bool IsInteractiveObject() const { return (Flags & Mask_InteractiveObject) != 0; }
    InteractiveObject* CharToInteractiveObject_Unsafe();
    bool IsScriptableObject() const { return (Flags & Mask_ScriptableObject) != 0; }
    DisplayObject* CharToScriptableObject();
    DisplayObjContainer* CharToDisplayObjContainer_Unsafe();

protected:
    ASMovieRootBase* pASRoot;
    unsigned char unknown028[4];
    int Depth;
    unsigned int CreateFrame;
    unsigned char unknown034[4];
    InteractiveObject* pParent;
    unsigned char unknown040[0x28];
    unsigned short ClipDepth;
    mutable unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
    unsigned char unknown06e[2];
};

// src: PDB 1.10.155 (class, base, members pScrollRect and Flags, the slots after the base's, the scroll rectangle
// accessors); the members before them are gaps
class DisplayObject : public DisplayObjectBase
{
public:
    virtual void SetAcceptAnimMoves(bool);
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();

    void SetScrollRect(const Render::Rect<double>*);

    const Render::Rect<double>* GetScrollRect() const { return pScrollRect ? &pScrollRect->Rectangle : 0; }

protected:
    // src: PDB 1.10.155 (struct, base, member Rectangle); the members after it are one gap
    struct ScrollRectInfo : public NewOverrideBase<322>
    {
        Render::Rect<double> Rectangle;
        unsigned char unknown020[0x50];
    };

    unsigned char unknown070[0x10];
    ScrollRectInfo* pScrollRect;
    unsigned short Flags;
};

// src: PDB 1.10.155 (class, base, the play-list test)
class InteractiveObject : public DisplayObject
{
public:
    bool IsInPlayList() const;

protected:
    unsigned char unknown090[0x48];
};

// src: PDB 1.10.155 (CharToInteractiveObject_Unsafe); defined after the classes
InteractiveObject* DisplayObjectBase::CharToInteractiveObject_Unsafe()
{
    return static_cast<InteractiveObject*>(this);
}

// src: PDB 1.10.155 (CharToScriptableObject); defined after the classes
DisplayObject* DisplayObjectBase::CharToScriptableObject()
{
    return IsScriptableObject() ? static_cast<DisplayObject*>(this) : 0;
}

// src: PDB 1.10.155 (class, the display list of a container: the entry array, the depth map, the cached child, the
// modification id and the flags)
class DisplayList : public NewOverrideBase<322>
{
public:
    struct DepthToIndexContainer;

    // src: PDB 1.10.155 (class, one display list entry: 16 bytes)
    class DisplayEntry
    {
    public:
        DisplayObjectBase* pCharacter;
        unsigned int TreeIndex;
        unsigned int MaskTreeIndex;
    };

    size_t GetCount() const { return DisplayObjectArray.GetSize(); }

    void AddEntryAtIndex(DisplayObjectBase*, unsigned __int64, DisplayObjectBase*);

private:
    ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
    DepthToIndexContainer* DepthToIndexMap;
    DisplayObject* pCachedChar;
    unsigned short ModId;
    mutable unsigned char Flags;
};

// src: PDB 1.10.155 (class, base, members mDisplayList and pRootNode, GetDisplayList)
class DisplayObjContainer : public InteractiveObject
{
public:
    DisplayList& GetDisplayList() { return mDisplayList; }
    unsigned int GetNumChildren() const { return (unsigned)mDisplayList.GetCount(); }

private:
    DisplayList mDisplayList;
    MovieDefRootNode* pRootNode;
};


class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmButtonBase;
class AvmTextFieldBase;
class AvmDisplayObjContainerBase;
class EventId;
class String;

// src: PDB 1.10.155 (CharToDisplayObjContainer_Unsafe); defined after the classes
DisplayObjContainer* DisplayObjectBase::CharToDisplayObjContainer_Unsafe()
{
    return static_cast<DisplayObjContainer*>(this);
}

// src: PDB 1.10.155 (class, vfptr and the first twelve slots)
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

// src: PDB 1.10.155 (GetAvmObjImpl); defined after the classes: the object sits a count of four-byte units
// after the display object
AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
{
    return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
}

// src: PDB 1.10.155 (class, base, slot 0; the slots after the first twelve are not written)
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
    virtual ~AvmInteractiveObjBase();
};

// src: PDB 1.10.155 (class, base, slot 0; the slots after the first twelve are not written)
class AvmDisplayObjContainerBase : public AvmInteractiveObjBase
{
public:
    virtual ~AvmDisplayObjContainerBase();
};

namespace AS3
{
// The static member Enabled of the application domain class has no name in the shared map: its address is read through
// this placeholder, inside IsEnabled.
extern bool Scaleform_GFx_AS3_VMAppDomain_Enabled;

// src: PDB 1.10.155 (class, the static IsEnabled); the members are one gap
class VMAppDomain
{
public:
    static bool IsEnabled() { return Scaleform_GFx_AS3_VMAppDomain_Enabled; }

    unsigned char unknown000[0x58];
};

namespace Instances
{
namespace fl_events
{
class Event;
}
}

// src: PDB 1.10.155 (class, bases, the members pDispObj, pClassName, AppDomain and Flags, the slots OnRemoved,
// PropagateEvent and OnAdded, GetDispObj, OnDetachFromTimeline); the members before pDispObj are one gap and the unnamed
// slots are named by offset
class AvmDisplayObj : public NewOverrideBase<323>, public AvmDisplayObjBase
{
public:
    virtual void unknown060();
    virtual void OnRemoved(bool);
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void PropagateEvent(const Instances::fl_events::Event&, bool);
    virtual void OnAdded(bool byTimeline);

    GFx::DisplayObject* GetDispObj() const { return pDispObj; }

    void SetAppDomain(VMAppDomain& appDomain);

protected:
    unsigned char unknown008[0x10];
    GFx::DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;
};

// src: PC_PDB_2019 0x1420d89e0 (function name; kept copy); defined after the class
AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
{
    if (!po)
        return 0;
    return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
}

// src: PDB 1.10.155 (class, bases, the members MouseOverCnt and Flags, MoveBranchInPlayList)
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
    InteractiveObject* GetIntObj() const { return static_cast<InteractiveObject*>(pDispObj); }

    void MoveBranchInPlayList();

protected:
    unsigned char MouseOverCnt;
    unsigned char Flags;
};

// src: PDB 1.10.155 (ToAvmInteractiveObj, kept copy 0x1420d8a30); defined after the class
AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
{
    if (!po)
        return 0;
    return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
}

// src: PDB 1.10.155 (class, bases, the container accessors, the methods this code calls)
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
public:
    const DisplayObjContainer* GetDisplayObjContainer() const { return static_cast<const DisplayObjContainer*>(GetDispObj()); }
    DisplayObjContainer* GetDisplayObjContainer() { return static_cast<DisplayObjContainer*>(GetDispObj()); }
    DisplayList& GetDisplayList() { return GetDisplayObjContainer()->GetDisplayList(); }
    unsigned int GetNumChildren() const { return GetDisplayObjContainer()->GetNumChildren(); }

    bool SetChildIndex(DisplayObjectBase*, unsigned int);
    DisplayObjectBase* RemoveChild(DisplayObjectBase*);
    void AddChildAt(DisplayObjectBase* ch, unsigned int index);
};

// src: PDB 1.10.155 (ToAvmDisplayObjContainer, kept copy 0x1420d8a00); defined after the class
AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* po)
{
    if (!po)
        return 0;
    return static_cast<AvmDisplayObjContainer*>(po->GetAvmObjImpl()->ToAvmDispContainerBase());
}

// src: PC_PDB_2019 0x14207b1e0 (function name, parameter names, the local r)
// Written after the Scaleform GFx 4.2 source
void AvmDisplayObjContainer::AddChildAt(DisplayObjectBase* ch, unsigned int index)
{
    if (index > GetNumChildren())
        index = GetNumChildren();
    DisplayList& children = GetDisplayList();

    // a child that already has a parent is taken from it first
    if (ch->GetParent())
    {
        // the same parent: the child only moves
        if (ch->GetParent() == GetDisplayObjContainer())
        {
            SetChildIndex(ch, index);
            return;
        }
        ToAvmDisplayObjContainer(ch->GetParent()->CharToDisplayObjContainer_Unsafe())->RemoveChild(ch);
    }
    children.AddEntryAtIndex(GetDispObj(), index, ch);
    ch->SetParent(GetIntObj());
    ch->SetDepth(-1);
    ch->SetUnloaded(false);
    if (ch->IsInteractiveObject())
    {
        InteractiveObject* interactive = ch->CharToInteractiveObject_Unsafe();
        if (interactive->IsInPlayList())
            ToAvmInteractiveObj(interactive)->MoveBranchInPlayList();
    }
    DisplayObject* scriptable = ch->CharToScriptableObject();
    AvmDisplayObj* added = ToAvmDisplayObj(scriptable);
    added->SetAppDomain(*AppDomain);
    added->OnAdded(false);

    // the scroll rectangle, if it was set, is applied again
    const Render::Rect<double>* scrollRect = scriptable->GetScrollRect();
    if (scrollRect)
    {
        Render::Rect<double> r = *scrollRect;
        scriptable->SetScrollRect(&r);
    }
}

// src: PC_PDB_2019 0x1420ce570 (function name, parameter name)
// @f4-second-body 0x1420ce570
void AvmDisplayObj::SetAppDomain(VMAppDomain& appDomain)
{
    if (VMAppDomain::IsEnabled())
    {
        AppDomain = &appDomain;
    }
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_AddChildAt

// @f4 0x1420a2240
namespace ns_Scaleform_GFx_AS3_AvmBitmap_GetBounds {
// src: PC_PDB_2019 0x1420a2240 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (PixelsToTwips)
        template <class T>
        inline T PixelsToTwips(T x)
        {
            return T(x * T(20.));
        }

        // src: PDB 1.10.155 (members, constructor)
        template <class T>
        class Point
        {
        public:
            Point(T px, T py) : x(px), y(py) {}

            T x;
            T y;
        };

        // src: PDB 1.10.155 (members, constructors)
        template <class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}
            Size(const Size& other) : Width(other.Width), Height(other.Height) {}

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (members)
        template <class T>
        class RectData
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, NoInitType, constructors, SetRect, Clear, Width, Height, GetSize)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Rect() { SetRect(0, 0, 0, 0); }
            Rect(NoInitType) {}
            Rect(const Rect& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }
            Rect(T left, T top, const Size<T>& size) { SetRect(left, top, size); }

            const Rect& operator=(const Rect& other)
            {
                SetRect(other.x1, other.y1, other.x2, other.y2);
                return *this;
            }

            void SetRect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
            void SetRect(T left, T top, const Size<T>& size) { SetRect(left, top, left + size.Width, top + size.Height); }
            void SetRect(const Point<T>& topLeft, const Size<T>& size) { SetRect(topLeft.x, topLeft.y, size); }

            void Clear() { SetRect(Point<T>(0, 0), Size<T>(0, 0)); }

            T Width() const { return this->x2 - this->x1; }
            T Height() const { return this->y2 - this->y1; }
            Size<T> GetSize() const { return Size<T>(Width(), Height()); }
        };

        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity, EncloseTransform)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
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

            void EncloseTransform(Rect<float>* pr, const Rect<float>& r) const;

            Rect<float> EncloseTransform(const Rect<float>& r) const
            {
                Rect<float> bounds(Rect<float>::NoInit);
                EncloseTransform(&bounds, r);
                return bounds;
            }
        };

        class Image;

        // src: PDB 1.10.155 (slots)
        class ImageBase
        {
        public:
            virtual ~ImageBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual Rect<unsigned long> GetRect() const;
            virtual void unknown038();
            virtual void unknown040();
            virtual Image* GetAsImage() = 0;
        };

        // src: PDB 1.10.155 (base, slots)
        class Image : public ImageBase
        {
        public:
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void GetMatrix(Matrix2x4<float>* m) const;
        };
    }

    // src: PDB 1.10.155 (member, operator->, conversion)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class MovieDefImpl;

        // src: PDB 1.10.155 (member, GetImage)
        class ImageResource
        {
        public:
            Render::ImageBase* GetImage() { return pImage; }

            uint8_t unknown000[0x18];
            Render::ImageBase* pImage;
        };

        // src: PDB 1.10.155 (slot 0, layout)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();

            uint8_t unknown008[0x88];
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (slot 0, layout)
            class AvmDisplayObj
            {
            public:
                virtual ~AvmDisplayObj();

                uint8_t unknown008[0x30];
            };

            // src: PDB 1.10.155 (bases, members, GetBounds)
            class AvmBitmap : public DisplayObject, public AvmDisplayObj
            {
            public:
                virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& transform) const;

                Ptr<MovieDefImpl> pDefImpl;
                Ptr<ImageResource> pImage;
            };

            Render::Rect<float> AvmBitmap::GetBounds(const Render::Matrix2x4<float>& transform) const
            {
                Render::Rect<float> r;
                r.Clear();
                if (pImage)
                {
                    // the image's rectangle is in pixels, the bounds in twips
                    Render::Rect<unsigned long> imgR = pImage->GetImage()->GetRect();
                    Render::Matrix2x4<float> m;
                    Render::Image* image = pImage->GetImage()->GetAsImage();
                    if (image)
                    {
                        image->GetMatrix(&m);
                        m.EncloseTransform(&r, Render::Rect<float>(float(Render::PixelsToTwips(imgR.x1)), float(Render::PixelsToTwips(imgR.y1)),
                                                                   float(Render::PixelsToTwips(imgR.x2)), float(Render::PixelsToTwips(imgR.y2))));
                    }
                    else
                    {
                        r = Render::Rect<float>(float(Render::PixelsToTwips(imgR.x1)), float(Render::PixelsToTwips(imgR.y1)),
                                                float(Render::PixelsToTwips(imgR.x2)), float(Render::PixelsToTwips(imgR.y2)));
                    }
                }
                // only the size counts: the rectangle is moved to the origin first
                return transform.EncloseTransform(Render::Rect<float>(0, 0, Render::Size<float>(r.GetSize())));
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmBitmap_GetBounds

// @f4 0x1420a2460
namespace ns_Scaleform_GFx_AS3_ShapeObject_GetBounds {
// Scaleform GFx shape object: only the members this function uses, at their real offsets.
namespace Scaleform {

template <class C>
class Ptr
{
public:
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace Render {

// 16-byte aligned: the game's EncloseTransform reads its source rect with aligned SSE loads.
template <class T>
class __declspec(align(16)) RectData
{
public:
    T x1;   // 00
    T y1;   // 04
    T x2;   // 08
    T y2;   // 0C
};

template <class T>
class Rect : public RectData<T>
{
public:
    Rect() {}
    Rect(T left, T top, T right, T bottom) { this->x1 = left; this->y1 = top; this->x2 = right; this->y2 = bottom; }

    void SetRect(const Rect& src) { this->x1 = src.x1; this->y1 = src.y1; this->x2 = src.x2; this->y2 = src.y2; }
    void SetRect(T left, T top, T right, T bottom) { this->x1 = left; this->y1 = top; this->x2 = right; this->y2 = bottom; }

    bool IsEmpty() const { return this->x1 >= this->x2 || this->y1 >= this->y2; }
};

template <class T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    void EncloseTransform(Rect<T>* pDest, const Rect<T>& src) const;
    Rect<T> EncloseTransform(const Rect<T>& src) const
    {
        Rect<T> result;
        EncloseTransform(&result, src);
        return result;
    }
};

}   // namespace Render

namespace GFx {

class DrawingContext
{
public:
    void ComputeBound(Render::Rect<float>* pRect) const;
};

class ShapeBaseCharacterDef
{
public:
    // Slots 0x00-0x30 are not used here.
    virtual ~ShapeBaseCharacterDef();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual Render::Rect<float> GetBoundsLocal(float morphRatio) const;    // 38
};

class DisplayObject
{
public:
    // Slots 0x00-0x80 are not used here.
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual float GetRatio() const;                                         // 88

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
};

namespace AS3 {

class AvmDisplayObj
{
public:
    virtual ~AvmDisplayObj();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
};

class ShapeObject : public DisplayObject, public AvmDisplayObj
{
public:
    virtual float GetRatio() const;
    virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& transform) const;

    Ptr<ShapeBaseCharacterDef> pDef;    // C8
    Ptr<DrawingContext> pDrawing;       // D0
};

// src: PC_PDB_2019 0x1420a2460
Render::Rect<float> ShapeObject::GetBounds(const Render::Matrix2x4<float>& transform) const
{
    DrawingContext* pDrawingContext = pDrawing.GetPtr();
    Render::Rect<float> bounds(0, 0, 0, 0);
    if (pDrawingContext)
    {
        Render::Rect<float> tempRect(0, 0, 0, 0);
        pDrawingContext->ComputeBound(&tempRect);
        if (!tempRect.IsEmpty())
        {
            Render::Rect<float> shapeBounds = transform.EncloseTransform(tempRect);
            if (bounds.IsEmpty())
            {
                bounds.SetRect(shapeBounds);
            }
            else
            {
                float left = bounds.x1 > shapeBounds.x1 ? shapeBounds.x1 : bounds.x1;
                float right = bounds.x2 > shapeBounds.x2 ? bounds.x2 : shapeBounds.x2;
                float top = bounds.y1 > shapeBounds.y1 ? shapeBounds.y1 : bounds.y1;
                float bottom = bounds.y2 > shapeBounds.y2 ? bounds.y2 : shapeBounds.y2;
                bounds.SetRect(left, top, right, bottom);
            }
        }
    }
    else
    {
        bounds.SetRect(transform.EncloseTransform(pDef->GetBoundsLocal(GetRatio())));
    }
    return bounds;
}

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ShapeObject_GetBounds

// @f4 0x1420a6190
namespace ns_Scaleform_GFx_InteractiveObject_GetFocusRect {
namespace Scaleform { namespace Render {

template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
class __declspec(align(16)) Matrix2x4
{
public:
    T M[2][4];
};

}

namespace GFx {

class DisplayObject
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60();
    virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& m) const;
};

class InteractiveObject : public DisplayObject
{
public:
    virtual Render::Rect<float> GetFocusRect() const;
};

// src: PC_PDB_2019 0x1420a6190
Render::Rect<float> InteractiveObject::GetFocusRect() const
{
    Render::Matrix2x4<float> m = { { { 1, 0, 0, 0 }, { 0, 1, 0, 0 } } };
    return GetBounds(m);
}

}}
}   // namespace ns_Scaleform_GFx_InteractiveObject_GetFocusRect

// @f4 0x1420ab750
namespace ns_Scaleform_GFx_AS3_ShapeObject_GetRectBounds {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*, float);
};

void* Scaleform_Render_Matrix2x4_float_EncloseTransform_Scaleform_Render_Rect_float_Scaleform_Render_Rect_float(void*, void*, void*);

void* Scaleform_GFx_AS3_ShapeObject_GetRectBounds(Object* apArg1, void* apArg2, void* apArg3)
{
    // /GS: the game's function checks a stack cookie at [rsp + 0x30]: a local array sits below it
    unsigned char tmp[16];
    void* result = apArg1->mc8->vf8(tmp, 0.0f);
    Scaleform_Render_Matrix2x4_float_EncloseTransform_Scaleform_Render_Rect_float_Scaleform_Render_Rect_float(apArg3, apArg2, result);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_ShapeObject_GetRectBounds

// @f4 0x1420adc50
namespace ns_Scaleform_GFx_AS3_AvmBitmap_GetTopMostMouseEntity {
// src: PC_PDB_2019 0x1420adc50 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    namespace Render
    {
        template <class T> class Point;
        template <class T> class Size;
        template <class T> class RectData;
        template <class T> class Rect;
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (helper PixelsToTwips)
        template <class T> T PixelsToTwips(T value);

        template <>
        inline float PixelsToTwips<float>(float value)
        {
            return value * 20;
        }

        // src: PDB 1.10.155 (members, default constructor)
        template <>
        class Point<float>
        {
        public:
            Point() {}

            float x;
            float y;
        };

        // src: PDB 1.10.155 (members, constructor)
        template <>
        class Size<float>
        {
        public:
            Size(float width, float height) : Width(width), Height(height) {}

            float Width;
            float Height;
        };

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, constructor, SetRect, Contains)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            Rect(float left, float top, const Size<float>& size) { SetRect(left, top, size); }
            Rect(const Rect& rect) { SetRect(rect); }

            void SetRect(float left, float top, float right, float bottom)
            {
                x1 = left;
                y1 = top;
                x2 = right;
                y2 = bottom;
            }
            void SetRect(const Rect& rect) { SetRect(rect.x1, rect.y1, rect.x2, rect.y2); }
            void SetRect(float left, float top, const Size<float>& size)
            {
                SetRect(left, top, left + size.Width, top + size.Height);
            }

            bool Contains(const Point<float>& pt) const
            {
                return pt.x <= x2 && pt.x >= x1 && pt.y <= y2 && pt.y >= y1;
            }
        };

        // src: PDB 1.10.155 (members)
        template <>
        class RectData<unsigned long>
        {
        public:
            unsigned long x1;
            unsigned long y1;
            unsigned long x2;
            unsigned long y2;
        };

        // src: PDB 1.10.155 (base, Width, Height)
        template <>
        class Rect<unsigned long> : public RectData<unsigned long>
        {
        public:
            unsigned long Width() const { return x2 - x1; }
            unsigned long Height() const { return y2 - y1; }
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity, EncloseTransform)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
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

            void EncloseTransform(Rect<float>* pr, const Rect<float>& r) const;
        };

        class Image;

        // src: PDB 1.10.155 (slots)
        class ImageBase
        {
        public:
            virtual ~ImageBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual Rect<unsigned long> GetRect() const;
            virtual void unknown038();
            virtual void unknown040();
            virtual Image* GetAsImage() = 0;
        };

        // src: PDB 1.10.155 (base, slots)
        class Image : public ImageBase
        {
        public:
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void GetMatrix(Matrix2x4<float>* mat) const;
        };
    }

    namespace GFx
    {
        class InteractiveObject;

        // src: PDB 1.10.155 (member, GetImage)
        class ImageResource
        {
        public:
            Render::ImageBase* GetImage() { return pImage; }

            uint8_t unknown000[0x18];
            Render::ImageBase* pImage;
        };
    }

    template <class T> class Ptr;

    // src: PDB 1.10.155 (member, operator->, conversion)
    template <>
    class Ptr<GFx::ImageResource>
    {
    public:
        GFx::ImageResource* operator->() const { return pObject; }
        operator GFx::ImageResource*() const { return pObject; }

        GFx::ImageResource* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (slots, member, TopMostResult, TopMostDescr, GetParent, TransformPointToLocal)
        class DisplayObjectBase
        {
        public:
            enum TopMostResult
            {
                TopMost_Found = 1,
                TopMost_FoundNothing = 2,
                TopMost_Continue = 3
            };

            struct TopMostDescr
            {
                InteractiveObject* pResult;
                uint8_t unknown008[0x20];
            };

            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknownVirtual040();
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
            virtual void unknown138();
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
            virtual bool GetVisible() const;
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual TopMostResult GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr);

            InteractiveObject* GetParent() const { return pParent; }

            void TransformPointToLocal(Render::Point<float>* p, const Render::Point<float>& pt, bool applyPersp = true,
                                       const Render::Matrix2x4<float>* mat = 0) const;

            uint8_t unknown008[0x30];
            InteractiveObject* pParent;
            uint8_t unknown040[0x50];
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (slot 0)
            class AvmDisplayObj
            {
            public:
                virtual ~AvmDisplayObj();

                uint8_t unknown008[0x38];
            };

            // src: PDB 1.10.155 (bases, member)
            class AvmBitmap : public DisplayObject, public AvmDisplayObj
            {
            public:
                virtual TopMostResult GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr);

                Ptr<ImageResource> pImage;
            };

            DisplayObjectBase::TopMostResult AvmBitmap::GetTopMostMouseEntity(const Render::Point<float>& pt,
                                                                            TopMostDescr* pdescr)
            {
                if (!GetVisible())
                {
                    return TopMost_FoundNothing;
                }

                if (pImage)
                {
                    Render::Point<float> p;
                    TransformPointToLocal(&p, pt);

                    Render::Rect<unsigned long> rect = pImage->GetImage()->GetRect();
                    Render::Rect<float> r(0, 0, Render::Size<float>(Render::PixelsToTwips(float(rect.Width())),
                                                                    Render::PixelsToTwips(float(rect.Height()))));
                    Render::Image* img = pImage->GetImage()->GetAsImage();
                    if (img)
                    {
                        Render::Matrix2x4<float> m;
                        img->GetMatrix(&m);
                        m.EncloseTransform(&r, Render::Rect<float>(r));
                    }
                    if (r.Contains(p))
                    {
                        pdescr->pResult = GetParent();
                        return TopMost_Found;
                    }
                }

                return TopMost_FoundNothing;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmBitmap_GetTopMostMouseEntity

// @f4 0x1420b0330
namespace ns_Scaleform_GFx_DisplayObjectBase_HasScale9Grid {
namespace Scaleform {
namespace Render {

template <class T>
class Rect
{
public:
    bool IsEmpty() const { return x1 >= x2 || y1 >= y2; }

    T x1, y1, x2, y2;
};

}

namespace GFx {

class DisplayObjectBase
{
public:
    Render::Rect<float> GetScale9Grid() const;
    bool HasScale9Grid() const;
};

// src: PC_PDB_2019 0x1420b0330
bool DisplayObjectBase::HasScale9Grid() const
{
    return !GetScale9Grid().IsEmpty();
}

}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_HasScale9Grid

// @f4 0x1420be430
namespace ns_Scaleform_GFx_AS3_AvmBitmap_PointTestLocal {
namespace Scaleform {
namespace Render {

template <class T>
class Point
{
public:
    T x;
    T y;
};

template <class T>
class Rect
{
public:
    T x1;
    T y1;
    T x2;
    T y2;

    void SetRect(T left, T top, T width, T height)
    {
        x1 = left;
        y1 = top;
        x2 = left + width;
        y2 = top + height;
    }

    unsigned Width() const { return x2 - x1; }
    unsigned Height() const { return y2 - y1; }

    bool Contains(const Point<T>& pt) const
    {
        return pt.x <= x2 && pt.x >= x1 && pt.y <= y2 && pt.y >= y1;
    }
};

typedef Rect<float> RectF;
typedef Rect<int> ImageRect;

class ImageBase
{
public:
    virtual ~ImageBase();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void GetRect(ImageRect* prect) const;
};

}

namespace GFx {

class ImageResource
{
public:
    void* pVTable;
    int RefCount;
    void* pLib;
    Render::ImageBase* pImage;
};

class DisplayObjectBase
{
public:
    virtual bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;
};

namespace AS3 {

class AvmBitmap : public DisplayObjectBase
{
public:
    virtual bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;

    uint8_t ucDisplayObjectData[0xC0];
    void* pDefImpl;
    ImageResource* pImage;
};

}
}
}

using namespace Scaleform;

inline float PixelsToTwips(float pixels) { return pixels * 20.0f; }

// src: PC_PDB_2019 0x1420be430
bool Scaleform::GFx::AS3::AvmBitmap::PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const
{
    if (pImage)
    {
        Render::ImageRect rect;
        pImage->pImage->GetRect(&rect);
        Render::RectF bounds;
        bounds.SetRect(0.0f, 0.0f, PixelsToTwips((float)rect.Width()), PixelsToTwips((float)rect.Height()));
        if (bounds.Contains(pt))
            return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmBitmap_PointTestLocal

// @f4 0x1420c0270
namespace ns_Scaleform_GFx_AS3_MovieRoot_ProcessLoadBinaryMT {
namespace Scaleform {

struct ArrayDefaultPolicy { uint64_t Capacity; };

template <class T, int N, class P>
class ArrayPOD;

size_t SFsprintf(char* dest, size_t destSize, const char* format, ...);

namespace GFx {

struct ASStringNode
{
    const char* pData;      // 0x00
};

class ASString
{
public:
    ASStringNode* pNode;
};

class LoadQueueEntry
{
public:
    virtual ~LoadQueueEntry();
    char pad08[0x28 - 8];
};

class LoadStates;

namespace AS3 {

namespace Instances { namespace fl_net {

class URLRequest
{
public:
    const ASString& GetUrl() const;
};

class URLLoader
{
public:
    void SetBinaryData(const ArrayPOD<unsigned char, 2, ArrayDefaultPolicy>& data);
    void ExecuteOpenEvent();
    void ExecuteProgressEvent(unsigned long loaded, unsigned long total);
    void ExecuteCompleteEvent();
    void ExecuteErrorEvent(const char* msg);
};

}}

class LoadQueueEntryMT : public LoadQueueEntry
{
public:
    char pad28[8];
    Instances::fl_net::URLLoader* pLoader;      // 0x30
    Instances::fl_net::URLRequest* pRequest;    // 0x38
};

class MovieRoot
{
public:
    virtual void ProcessLoadBinaryMT(LoadQueueEntry* pentry, LoadStates*, const ArrayPOD<unsigned char, 2, ArrayDefaultPolicy>& data, unsigned __int64 fileLen, bool succeeded);
};

// src: PC_PDB_2019 0x1420c0270
void MovieRoot::ProcessLoadBinaryMT(LoadQueueEntry* pentry, LoadStates*, const ArrayPOD<unsigned char, 2, ArrayDefaultPolicy>& data, unsigned __int64 fileLen, bool succeeded)
{
    LoadQueueEntryMT* entry = (LoadQueueEntryMT*)pentry;
    if (!succeeded)
    {
        char buf[1024];
        SFsprintf(buf, sizeof(buf), "Can't open %s", entry->pRequest->GetUrl().pNode->pData);
        entry->pLoader->ExecuteErrorEvent(buf);
    }
    else
    {
        entry->pLoader->SetBinaryData(data);
        entry->pLoader->ExecuteOpenEvent();
        entry->pLoader->ExecuteProgressEvent((unsigned long)fileLen, (unsigned long)fileLen);
        entry->pLoader->ExecuteCompleteEvent();
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ProcessLoadBinaryMT

// @f4 0x1420c0f80
namespace ns_Scaleform_GFx_AS3_MovieRoot_ProcessLoadVarsMT {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x30];
    void* m30;
    void* m38;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    unsigned __int64 m0;
    uint8_t pad8[0x4];
    unsigned char mc;
};

struct Object6
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object7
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
    virtual void vf12(Object6*);
};

extern Object7* Scaleform_Memory_pGlobalHeap;
extern char string_2433[];
void Scaleform_SFsprintf(void*, int, const char*, void*);
void Scaleform_String_ctor_void(void*);
void Scaleform_GFx_ASUtils_Unescape(void*, unsigned __int64, void*);
void Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteCompleteEvent(void*);
void Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteErrorEvent(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteOpenEvent(void*);
void Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteProgressEvent(void*, unsigned int, unsigned int);
Object2* Scaleform_GFx_AS3_Instances_fl_net_URLRequest_GetUrl(void*);
void Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingBinary(void*);
unsigned char Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingText(void*);
unsigned char Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingVariables(void*);
void Scaleform_GFx_AS3_Instances_fl_net_URLLoader_SetTextString(void*, unsigned __int64);
void Scaleform_GFx_AS3_Instances_fl_net_URLLoader_SetVariablesDataString(void*, unsigned __int64);

void Scaleform_GFx_AS3_MovieRoot_ProcessLoadVarsMT(void* apArg1, Object* apArg2, void* apArg3, Object4* apArg4, unsigned __int64 apArg5, unsigned char apArg6)
{

    void* tmp2;
    unsigned char tmp[1024];
    if (apArg6 == 0)
    {
        Object2* value2 = Scaleform_GFx_AS3_Instances_fl_net_URLRequest_GetUrl(apArg2->m38);
        Scaleform_SFsprintf(tmp, 0x400, string_2433, value2->m0->m0);
        Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteErrorEvent(apArg2->m30, tmp);
        goto end;
    }
    if ((Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingVariables(apArg2->m30)) != 0)
    {
        Scaleform_String_ctor_void(&tmp2);
        Object5* sub = (Object5*)(((unsigned __int64)apArg4->m0) & 0xfffffffffffffffc);
        Scaleform_GFx_ASUtils_Unescape(&sub->mc, sub->m0 & 0x7fffffffffffffff, &tmp2);
        Scaleform_GFx_AS3_Instances_fl_net_URLLoader_SetVariablesDataString(apArg2->m30, (((unsigned __int64)tmp2) & 0xfffffffffffffffc) + 0xc);
        Object6* sub2 = (Object6*)(((unsigned __int64)tmp2) & 0xfffffffffffffffc);
        if (_InterlockedDecrement((long*)&sub2->m8) != 0)
        {
            goto L_a8;
        }
        Scaleform_Memory_pGlobalHeap->vf12(sub2);
        L_a8: ;
    }
    else
    {
        if (Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingText(apArg2->m30) != 0)
        {
            Scaleform_GFx_AS3_Instances_fl_net_URLLoader_SetTextString(apArg2->m30, (((unsigned __int64)apArg4->m0) & 0xfffffffffffffffc) + 0xc);
        }
        else
        {
            Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingBinary(apArg2->m30);
        }
    }
    Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteOpenEvent(apArg2->m30);
    unsigned int value15 = (unsigned int)apArg5;
    Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteProgressEvent(apArg2->m30, value15, value15);
    Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteCompleteEvent(apArg2->m30);
    end: ;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ProcessLoadVarsMT

// @f4 0x1420cf910
namespace ns_Scaleform_GFx_Value_ObjectInterface_SetDisplayMatrix {
namespace Scaleform {
namespace Render {

template <typename T>
class Matrix2x4Data {
public:
    T M[2][4];
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() {
        this->M[0][0] = static_cast<T>(1);
        this->M[0][1] = static_cast<T>(0);
        this->M[0][2] = static_cast<T>(0);
        this->M[0][3] = static_cast<T>(0);
        this->M[1][0] = static_cast<T>(0);
        this->M[1][1] = static_cast<T>(1);
        this->M[1][2] = static_cast<T>(0);
        this->M[1][3] = static_cast<T>(0);
    }

    Matrix2x4(const Matrix2x4<T>& m) {
        this->M[0][0] = m.M[0][0];
        this->M[0][1] = m.M[0][1];
        this->M[0][2] = m.M[0][2];
        this->M[0][3] = m.M[0][3];
        this->M[1][0] = m.M[1][0];
        this->M[1][1] = m.M[1][1];
        this->M[1][2] = m.M[1][2];
        this->M[1][3] = m.M[1][3];
    }

    bool IsValid() const;
};

}

namespace GFx {

class MovieImpl;

class DisplayObjectBase {
public:
    struct GeomDataType {
        int X;
        int Y;
        double XScale;
        double YScale;
        double Rotation;
        Render::Matrix2x4<float> OrigMatrix;
        double Z;
        double ZScale;
        double XRotation;
        double YRotation;

        GeomDataType() {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0.0;
            XRotation = YRotation = 0.0;
            Z = 0.0;
            ZScale = 100.0;
        }
    };

    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void SetMatrix(const Render::Matrix2x4<float>& m);

    GeomDataType& GetGeomData(GeomDataType& geomData) const;
    void SetGeomData(const GeomDataType& geomData);
};

namespace AS3 {

struct Traits {
    uint8_t pad00[0x70];
    uint8_t Flags;
    uint8_t pad71[7];
    uint32_t TraitsType;

    bool IsInstanceTraits() const {
        return (Flags & 0x20) == 0;
    }
};

struct Object {
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];
    DisplayObjectBase* pDispObj;
};

}

class Value {
public:
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        MovieImpl* pMovieRoot;

        bool SetDisplayMatrix(void* pdata, const Render::Matrix2x4<float>& mat);
    };
};

// src: PC_PDB_2019 0x1420cf910
bool Value::ObjectInterface::SetDisplayMatrix(void* pdata, const Render::Matrix2x4<float>& mat) {
    AS3::Object* obj = static_cast<AS3::Object*>(pdata);
    AS3::Traits* tr = obj->pTraits;
    if (tr->TraitsType - 0x11 >= 0xC || !tr->IsInstanceTraits()) {
        return false;
    }
    DisplayObjectBase* pdispObj = obj->pDispObj;
    if (!mat.IsValid()) {
        return false;
    }

    Render::Matrix2x4<float> m(mat);
    m.M[0][3] *= 20.0f;
    m.M[1][3] *= 20.0f;
    pdispObj->SetMatrix(m);

    DisplayObjectBase::GeomDataType geomData;
    pdispObj->GetGeomData(geomData);
    geomData.X = static_cast<int>(mat.M[0][3]);
    geomData.Y = static_cast<int>(mat.M[1][3]);
    geomData.XScale = sqrt(static_cast<double>(mat.M[0][0]) * static_cast<double>(mat.M[0][0]) +
                           static_cast<double>(mat.M[1][0]) * static_cast<double>(mat.M[1][0])) * 100.0;
    geomData.YScale = sqrt(static_cast<double>(mat.M[0][1]) * static_cast<double>(mat.M[0][1]) +
                           static_cast<double>(mat.M[1][1]) * static_cast<double>(mat.M[1][1])) * 100.0;
    geomData.Rotation = atan2(static_cast<double>(mat.M[1][0]), static_cast<double>(mat.M[0][0])) * 180.0 / 3.14159265358979323846;
    pdispObj->SetGeomData(geomData);
    return true;
}

}
}
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_SetDisplayMatrix

// @f4 0x1420d0380
namespace ns_Scaleform_GFx_Value_ObjectInterface_SetMatrix3D {
// src: PC_PDB_2019 0x1420d0380 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, virtual slots, base
// classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (class)
    template <int Id>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (member, the conversion to a pointer)
    template <class Element>
    class Ptr
    {
    public:
        operator Element*() const { return pObject; }

    private:
        Element* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (function name and parameter): a pixel is 20 twips
        template <class Amount>
        Amount PixelsToTwips(Amount x)
        {
            return Amount(x * Amount(20.));
        }

        template <class Element>
        class Matrix2x4Data;

        // src: PDB 1.10.155 (member). The float form starts on a 16-byte boundary, as the library declares it for its
        // SIMD builds.
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity): a 2D transform, two rows
        template <class Element>
        class Matrix2x4 : public Matrix2x4Data<Element>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                this->M[0][0] = 1;
                this->M[0][1] = 0;
                this->M[0][2] = 0;
                this->M[0][3] = 0;
                this->M[1][0] = 0;
                this->M[1][1] = 1;
                this->M[1][2] = 0;
                this->M[1][3] = 0;
            }
        };

        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member), aligned as the library declares it
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, copy constructor, assignment, Set overloads, Tx / Ty / Tz, IsValid, GetZScale,
        // GetRotation, GetEulerAngles): a 3D transform, three rows; the translation is the last column
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            Matrix3x4(const Matrix3x4& other) { *this = other; }

            const Matrix3x4& operator=(const Matrix3x4& other)
            {
                Set(other);
                return *this;
            }

            void Set(const Element* values, int count) { memcpy(this->M, values, count * sizeof(Element)); }
            void Set(const Matrix3x4& other) { Set(&other.M[0][0], 12); }

            Element& Tx() { return this->M[0][3]; }
            Element& Ty() { return this->M[1][3]; }
            Element& Tz() { return this->M[2][3]; }
            const Element& Tz() const { return this->M[2][3]; }

            bool IsValid() const;

            // the length of the third column
            Element GetZScale() const
            {
                return sqrtf(this->M[0][2] * this->M[0][2] + this->M[1][2] * this->M[1][2] +
                             this->M[2][2] * this->M[2][2]);
            }

            // the rotation about each axis, in radians
            void GetRotation(Element* eX, Element* eY, Element* eZ) const { GetEulerAngles(eX, eY, eZ); }

        private:
            void GetEulerAngles(Element* eX, Element* eY, Element* eZ) const;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0 and 5 with their names, GeomDataType with its members and constructor,
        // GetGeomData, SetGeomData and their parameters); the slots this function does not call are named by their
        // vtable offsets
        class DisplayObjectBase
        {
        public:
            // the display object's position (in twips), scales (in percent) and rotations (in degrees)
            struct GeomDataType : public NewOverrideBase<322>
            {
                GeomDataType()
                {
                    X = Y = 0;
                    Rotation = 0;
                    XScale = YScale = 100;
                    Z = XRotation = YRotation = 0;
                    ZScale = 100;
                }

                int X;
                int Y;
                double XScale;
                double YScale;
                double Rotation;
                Render::Matrix2x4<float> OrigMatrix;
                double Z;
                double ZScale;
                double XRotation;
                double YRotation;
            };

            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void SetMatrix3D(const Render::Matrix3x4<float>& m);

            GeomDataType& GetGeomData(GeomDataType& geomData) const;
            void SetGeomData(const GeomDataType& gd);
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (enumeration, the enumerators used here)
            enum BuiltinTraitsType
            {
                Traits_DisplayObject_Begin = 0x11,
                Traits_DisplayObject_End = 0x1d
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

            private:
                uint8_t unknown008[0x18];
                unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, the conversion to a pointer)
            template <class T>
            class SPtr
            {
            public:
                operator T*() const { return pObject; }

            private:
                T* pObject;
            };

            // src: PDB 1.10.155 (base, members, GetTraitsType, IsInstanceTraits)
            class Traits : public GASRefCountBase
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }

                // traits of instances, not of a class object
                bool IsInstanceTraits() const { return (Flags & classTraitsFlag) == 0; }

            private:
                enum
                {
                    classTraitsFlag = 0x20
                };

                uint8_t unknown028[0x48];
                __int64 Flags;
                BuiltinTraitsType TraitsType;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetTraitsType)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                BuiltinTraitsType GetTraitsType() const { return GetTraits().GetTraitsType(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (function name and parameter): an instance of a display object class
            inline bool AreDisplayObjectTraits(Object* obj)
            {
                const BuiltinTraitsType kind = obj->GetTraitsType();
                return ((unsigned)(kind - Traits_DisplayObject_Begin) <
                            (unsigned)(Traits_DisplayObject_End - Traits_DisplayObject_Begin) &&
                        obj->GetTraits().IsInstanceTraits());
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base; size)
                    class Object : public AS3::Object
                    {
                    private:
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (base; size)
                    class EventDispatcher : public fl::Object
                    {
                    private:
                        uint8_t unknown040[0x18];
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, member)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    private:
                        uint8_t unknown058[0x8];

                    public:
                        Ptr<GFx::DisplayObject> pDispObj;
                    };
                }
            }
        }

        // src: PDB 1.10.155 (ObjectInterface, SetMatrix3D and its parameters)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                bool SetMatrix3D(void* pdata, const Render::Matrix3x4<float>& mat);
            };
        };

        // Gives the display object behind an ActionScript object the 3D matrix mat (its translation turned into
        // twips) and updates its depth, depth scale (in percent) and x / y rotations (in degrees) to match. False
        // for an object that is not a display object or a matrix with a value that is not finite.
        bool Value::ObjectInterface::SetMatrix3D(void* pdata, const Render::Matrix3x4<float>& mat)
        {
            AS3::Object* object = static_cast<AS3::Object*>(pdata);
            if (!AS3::AreDisplayObjectTraits(object))
            {
                return false;
            }
            DisplayObject* displayObject = static_cast<AS3::Instances::fl_display::DisplayObject*>(object)->pDispObj;

            if (!mat.IsValid())
            {
                return false;
            }

            Render::Matrix3x4<float> m = mat;
            m.Tx() = Render::PixelsToTwips(m.Tx());
            m.Ty() = Render::PixelsToTwips(m.Ty());
            m.Tz() = Render::PixelsToTwips(m.Tz());
            displayObject->SetMatrix3D(m);

            DisplayObjectBase::GeomDataType geomData;
            displayObject->GetGeomData(geomData);
            geomData.Z = mat.Tz();
            geomData.ZScale = mat.GetZScale() * (double)100.;

            float xr, yr;
            mat.GetRotation(&xr, &yr, 0);
            geomData.XRotation = double(xr) * 180.0 / 3.14159265358979323846;
            geomData.YRotation = double(yr) * 180.0 / 3.14159265358979323846;

            displayObject->SetGeomData(geomData);
            return true;
        }
    }
}
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_SetMatrix3D

// @f4 0x1420d5f50
namespace ns_Scaleform_Render_ShapeDataInterface_SkipPathData {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern uint64_t security_cookie;

void Scaleform_Render_ShapeDataInterface_SkipPathData(int64_t *argument1,uint64_t argument2)
{
  int value1;
  uint8_t buffer48 [32];
  uint8_t buffer28 [24];
  uint64_t frame10;

  frame10 = security_cookie ^ (uint64_t)buffer48;
  do {
    value1 = (int32_t)(((Callback3R)(*(uint64_t *)(*argument1 + 0x48)))((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(buffer28)));
  } while (value1 != 0);
  return;
}
}   // namespace ns_Scaleform_Render_ShapeDataInterface_SkipPathData

// @f4 0x1420dcdf0
namespace ns_Scaleform_GFx_AS3_TR_State_exec_applytype {
extern "C" {
void Scaleform_GFx_AS3_Tracer_PushNewOpCode_Scaleform_GFx_AS3_Abc_Code_OpCode_u_int64(void* tracer, unsigned int opcode, unsigned int argCount);
void Scaleform_GFx_AS3_TR_ReadArgs_ctor(void* args, void* vm, void* state, unsigned int argCount);
void Scaleform_ArrayBase_Pop_AS3_All(void* opStack, void* out);
void* Scaleform_GFx_AS3_VM_GetClassVector(void* vm);
void* Scaleform_GFx_AS3_Classes_fl_vec_Vector_Resolve2Vector(void* vectorClass, const void* pObject);
void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_23(void* data, void* pHeap, unsigned __int64 newSize);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void* value);
void Scaleform_GFx_AS3_TR_ReadArgs_dtor(void* args);
}
extern void* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char gap0[0x28];
    void* pData;
};

namespace AS3 {

class VM;
class Object;

class WeakProxy {
public:
    int RefCount;
};

class MemoryHeap;
struct MemoryHeapVtbl {
    void* Unknown[12];
    void(__fastcall* Free)(MemoryHeap* pthis, void* p);
};
class MemoryHeap {
public:
    MemoryHeapVtbl* pVtbl;
};

namespace ClassTraits {
class Traits;
}

class ArrayDefaultPolicy {
public:
    unsigned __int64 Capacity;
};

union ValueExtra {
    WeakProxy* pWeakProxy;
};

union ValueV1 {
    bool VBool;
    int VInt;
    unsigned int VUInt;
    Scaleform::GFx::ASStringNode* VStr;
    Object* VObj;
    ClassTraits::Traits* CTr;
};

union ValueV2 {
    Object* VObj;
    const ClassTraits::Traits* pTraits;
};

struct ValueVStruct {
    ValueV1 _1;
    ValueV2 _2;
};

union ValueVU {
    long double VNumber;
    ValueVStruct VS;
};

struct Value {
    int Flags;              // type in the low 5 bits, ref-counted bit 9  (src: PDB 1.10.155)
    ValueExtra Bonus;
    ValueVU value;

    Value() {}
    Value(const ClassTraits::Traits* ptraits) {
        Flags = 9;          // V_Object
        Bonus.pWeakProxy = nullptr;
        value.VS._1.CTr = (ClassTraits::Traits*)ptraits;
    }
    // Field-by-field copy, the way the value is pushed onto an array.
    void CopyFrom(const Value& v) {
        value.VS._1.CTr = v.value.VS._1.CTr;
        Flags = v.Flags;
        value.VS._2.pTraits = v.value.VS._2.pTraits;
        Bonus.pWeakProxy = v.Bonus.pWeakProxy;
    }
};

template <class T>
struct ArrayDataDH {
    T* Data;
    unsigned __int64 Size;
    ArrayDefaultPolicy Policy;
    void* pHeap;
};

template <class T>
struct ArrayDH {
    ArrayDataDH<T> Data;
    void PushBack(const T& v) {
        Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_23(&Data, Data.pHeap, Data.Size + 1);
        T* p = &Data.Data[Data.Size - 1];
        if (p != nullptr)
            p->CopyFrom(v);
    }
};

struct AbcFile {
    unsigned char gap0[0x28];
    VM* VMRef;
};

struct CallFrame {
    unsigned char gap0[0x28];
    AbcFile* pFile;
};

namespace TR {

class State;

class Tracer {
public:
    unsigned char gap0[0x20];
    CallFrame* CF;
};

struct StackReader {
    VM* VMRef;
    State* StateRef;
    int Num;
};

struct ReadArgs : StackReader {
    unsigned int ArgNum;
    ArrayDH<Value> CallArgs;
    Value FixedArr[8];
};

struct ReadArgsObject : ReadArgs {
    Value ArgObject;
};

class State {
public:
    Tracer* pTracer;
    unsigned __int64 BCP;
    unsigned __int64 OpcodeCP;
    ArrayDH<Value> Registers;
    ArrayDH<Value> OpStack;
    ArrayDH<Value> ScopeStack;
    unsigned char RegistersAlive[0x10];

    void exec_applytype(unsigned long arg_count);
};

} // namespace TR

class VM {
public:
    unsigned char gap0[0x1d8];
    const ClassTraits::Traits* TraitsObject;
    unsigned char gap1[0x1f8 - 0x1e0];
    const ClassTraits::Traits* TraitsNumber;
    const ClassTraits::Traits* TraitsInt;
    const ClassTraits::Traits* TraitsUint;
    const ClassTraits::Traits* TraitsString;
    unsigned char gap2[0x238 - 0x218];
    const ClassTraits::Traits* TraitsVector_int;
    const ClassTraits::Traits* TraitsVector_uint;
    const ClassTraits::Traits* TraitsVector_Number;
    const ClassTraits::Traits* TraitsVector_String;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420dcdf0
void Scaleform::GFx::AS3::TR::State::exec_applytype(unsigned long arg_count)
{
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_Scaleform_GFx_AS3_Abc_Code_OpCode_u_int64(pTracer, 0x53, arg_count);

    VM* vm = pTracer->CF->pFile->VMRef;

    ReadArgsObject args;
    Scaleform_GFx_AS3_TR_ReadArgs_ctor(&args, vm, this, arg_count);

    Scaleform_ArrayBase_Pop_AS3_All(&OpStack.Data, &args.ArgObject);
    ++args.Num;

    Value* pFixedArr = args.FixedArr;
    if (args.ArgNum <= args.CallArgs.Data.Size)
        pFixedArr = args.CallArgs.Data.Data;

    const ClassTraits::Traits* pObject = nullptr;
    switch (pFixedArr->Flags & 0x1F) {
    case 0:
        pObject = vm->TraitsObject;
        break;
    case 9:
        pObject = pFixedArr->value.VS._1.CTr;
        break;
    case 12:
        if (pFixedArr->value.VS._1.VStr == nullptr)
            pObject = vm->TraitsObject;
        break;
    case 13:
        pObject = (const ClassTraits::Traits*)pFixedArr->value.VS._1.VStr->pData;
        break;
    }

    const ClassTraits::Traits* pVectorTraits = vm->TraitsObject;
    if (pObject != nullptr) {
        if (pObject == vm->TraitsInt)
            pVectorTraits = vm->TraitsVector_int;
        else if (pObject == vm->TraitsUint)
            pVectorTraits = vm->TraitsVector_uint;
        else if (pObject == vm->TraitsNumber)
            pVectorTraits = vm->TraitsVector_Number;
        else if (pObject == vm->TraitsString)
            pVectorTraits = vm->TraitsVector_String;
        else {
            void* vectorClass = Scaleform_GFx_AS3_VM_GetClassVector(vm);
            pVectorTraits = (const ClassTraits::Traits*)Scaleform_GFx_AS3_Classes_fl_vec_Vector_Resolve2Vector(vectorClass, pObject);
        }
    }

    OpStack.PushBack(Value(pVectorTraits));

    unsigned int flags = args.ArgObject.Flags;
    if ((int)(flags & 0x1F) > 9) {
        unsigned char refCounted = (unsigned char)(flags >> 9);
        if (refCounted & 1) {
            WeakProxy* pProxy = args.ArgObject.Bonus.pWeakProxy;
            if (--pProxy->RefCount == 0) {
                MemoryHeap* heap = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
                heap->pVtbl->Free(heap, pProxy);
            }
            args.ArgObject.Bonus.pWeakProxy = nullptr;
            args.ArgObject.Flags = flags & 0xFFFFFDE0;
            args.ArgObject.value.VS._1.VObj = nullptr;
            args.ArgObject.value.VS._2.pTraits = nullptr;
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&args.ArgObject);
        }
    }
    Scaleform_GFx_AS3_TR_ReadArgs_dtor(&args);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_applytype

// @f4 0x1420e9ba0
namespace ns_Scaleform_GFx_AS3_TR_State_exec_newobject {
namespace Scaleform {

class MemoryHeap;

// src: Scaleform SDK (ArrayDefaultPolicy: the capacity)
struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
};

template <class T, int SID>
struct AllocatorDH
{
};

// src: Scaleform SDK (ArrayDataBase: Data, Size, Policy)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) throw();

    T* Data;                // 00
    unsigned __int64 Size;  // 08
    SizePolicy Policy;      // 10
};

// src: Scaleform SDK (ArrayDataDH: ArrayDataBase + pHeap)
template <class T, int SID, class SizePolicy>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, SID>, SizePolicy>
{
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        new (this->Data + this->Size - 1) T(val);
    }

    const void* pHeap;      // 18
};

namespace GFx { namespace AS3 {

class Traits;

namespace Abc { namespace Code {
    enum OpCode { op_newobject = 0x55 };
} }

// src: Scaleform SDK (AS3::Value: flags with the kind in the low 5 bits, bonus, two value slots)
class Value
{
public:
    enum KindType { kInstanceTraits = 8 };

    explicit Value(Traits& tr) : Flags(kInstanceTraits), pWeakProxy(0) { value.VTraits = &tr; }
    Value(const Value& other) : Flags(other.Flags), pWeakProxy(other.pWeakProxy), value(other.value) {}

    // src: Scaleform SDK (Value::V: the first slot holds the payload, the second its companion)
    struct V
    {
        Traits* VTraits;    // 00
        void* Extra;        // 08
    };

    unsigned Flags;         // 00
    void* pWeakProxy;       // 08
    V value;                // 10
};

// src: Scaleform SDK (ClassTraits::Traits: the instance traits pointer)
class ClassTraits
{
public:
    Traits& GetInstanceTraits() const { return *ITraits; }

    char Pad[0xC8];
    Traits* ITraits;        // C8
};

class VM
{
public:
    Traits& GetITraitsObject() const { return TraitsObject->GetInstanceTraits(); }

    char Pad[0x1D8];
    ClassTraits* TraitsObject;  // 1D8
};

class VMAbcFile
{
public:
    VM& GetVM() const { return *pVM; }

    char Pad[0x28];
    VM* pVM;                // 28
};

class CallFrame
{
public:
    VMAbcFile& GetFile() const { return *pFile; }

    char Pad[0x28];
    VMAbcFile* pFile;       // 28
};

namespace TR { class State; }

class Tracer
{
    friend class TR::State;
public:
    VM& GetVM() const { return CF->GetFile().GetVM(); }

private:
    void PushNewOpCode(Abc::Code::OpCode op, unsigned __int64 arg1) throw();

    char Pad[0x20];
    const CallFrame* CF;    // 20
};

namespace TR {

class ReadArgs
{
public:
    ReadArgs(VM& vm, State& s, unsigned long arg_count) throw();
    ~ReadArgs() throw();

    char Storage[0x140];
};

class State
{
public:
    void exec_newobject(unsigned long arg_count);

    Tracer& GetTracer() const { return *pTracer; }
    VM& GetVM() const { return pTracer->GetVM(); }
    void PushOp(const Value& v) { OpStack.PushBack(v); }

    Tracer* pTracer;                                    // 00
    unsigned __int64 BCP;                               // 08
    unsigned __int64 OpcodeCP;                          // 10
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;    // 18
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;      // 38
};

// src: PC_PDB_2019 0x1420e9ba0
void State::exec_newobject(unsigned long arg_count)
{
    GetTracer().PushNewOpCode(Abc::Code::op_newobject, arg_count);
    ReadArgs args(GetVM(), *this, arg_count * 2);
    PushOp(Value(GetVM().GetITraitsObject()));
}

}
}}
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_newobject
