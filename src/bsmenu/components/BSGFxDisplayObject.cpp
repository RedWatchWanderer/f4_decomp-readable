// Functions of bsmenu/components/BSGFxDisplayObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <string.h>

// @f4 0x14210cf40
namespace ns_BSGFxDisplayObject_DisplayObjectInit_ctor_void {
class BSFixedStringCS { public: BSFixedStringCS(); const char* data; };

struct Matrix3x4F
{
	union { float M[3][4]; uint64_t Q[6]; };
	Matrix3x4F() { memset(M[0], 0, 16); memset(M[1], 0, 16); memset(M[2], 0, 16); M[0][0] = 1.0f; M[1][1] = 1.0f; M[2][2] = 1.0f; }
};
struct Matrix4F
{
	union { float M[4][4]; uint64_t Q[8]; };
	Matrix4F() { memset(M[0], 0, 16); memset(M[1], 0, 16); memset(M[2], 0, 16); memset(M[3], 0, 16); M[0][0] = 1.0f; M[1][1] = 1.0f; M[2][2] = 1.0f; M[3][3] = 1.0f; }
};

class BSGFxDisplayObject
{
public:
	struct DisplayObjectInit
	{
		DisplayObjectInit();
		uint8_t unk00[0x60];
		Matrix3x4F matrix3D;    // 60
		Matrix4F projection;    // 90
		uint32_t unkD0;
		uint16_t flags;         // D4
		uint8_t unkD6[0xe0 - 0xd6];
		BSFixedStringCS name;   // E0
		BSFixedStringCS path;   // E8
		int32_t index;          // F0
		uint64_t unkF8;
		uint64_t unk100;
		struct Ptr { Ptr() : p(0) {} void* p; } unk108;
	};
};

// src: PC_PDB_2019 0x14210cf40
BSGFxDisplayObject::DisplayObjectInit::DisplayObjectInit() : flags(0), index(-1), unkF8(0), unk100(0)
{
}
}   // namespace ns_BSGFxDisplayObject_DisplayObjectInit_ctor_void

// @f4 0x14210d040
namespace ns_BSGFxDisplayObject_DisplayObjectInit_ctor_char {
namespace Scaleform
{
namespace Render
{
template <class T>
struct __declspec(align(16)) Matrix3x4
{
    T m[3][4];
};

template <class T>
struct __declspec(align(16)) Matrix4x4
{
    T m[4][4];
};

enum EdgeAAMode
{
    EdgeAA_Default = 0
};
}

struct ArrayDefaultPolicy
{
};

template <class T, int Size, class Policy>
struct ArrayCPP
{
    void* Data;
    unsigned __int64 Count;
    unsigned __int64 Capacity;

    ArrayCPP() : Data(nullptr), Count(0), Capacity(0)
    {
    }
};

namespace GFx
{
struct MemberValue;

class MemberValueSet : public Scaleform::ArrayCPP<MemberValue, 2, Scaleform::ArrayDefaultPolicy>
{
};

class Value
{
public:
    struct DisplayInfo
    {
        double X;
        double Y;
        double Rotation;
        double XScale;
        double YScale;
        double Alpha;
        double Z;
        double XRotation;
        double YRotation;
        double ZScale;
        double FOV;
        Scaleform::Render::Matrix3x4<float> ViewMatrix3D;
        Scaleform::Render::Matrix4x4<float> ProjectionMatrix3D;
        Scaleform::Render::EdgeAAMode EdgeAAMode;
        unsigned short VarsSet;
        bool Visible;

        void SetVarSet(unsigned short aFlags)
        {
            VarsSet |= aFlags;
        }

        DisplayInfo()
        {
            memset(&ViewMatrix3D, 0, sizeof(ViewMatrix3D));
            ViewMatrix3D.m[0][0] = 1.0f;
            ViewMatrix3D.m[1][1] = 1.0f;
            ViewMatrix3D.m[2][2] = 1.0f;
            memset(&ProjectionMatrix3D, 0, sizeof(ProjectionMatrix3D));
            ProjectionMatrix3D.m[0][0] = 1.0f;
            ProjectionMatrix3D.m[1][1] = 1.0f;
            ProjectionMatrix3D.m[2][2] = 1.0f;
            ProjectionMatrix3D.m[3][3] = 1.0f;
            VarsSet = 0;
        }
    };
};
}
}

struct BSStringPool
{
    struct Entry;
};

class BSFixedStringCS
{
public:
    BSFixedStringCS();
    BSFixedStringCS(const char* apString);

private:
    BSStringPool::Entry* pData;
};

class BSGFxDisplayObject
{
public:
    class DisplayObjectInit
    {
    public:
        Scaleform::GFx::Value::DisplayInfo initDisplayInfo;
        BSFixedStringCS symbolName;
        BSFixedStringCS instanceName;
        int depth;
        Scaleform::GFx::MemberValueSet initArgs;

        DisplayObjectInit(const char* apSymbolName);
    };
};

// src: PC_PDB_2019 0x14210d040
BSGFxDisplayObject::DisplayObjectInit::DisplayObjectInit(const char* apSymbolName)
    : symbolName(apSymbolName), depth(-1)
{
    initDisplayInfo.SetVarSet(0x60);
    initDisplayInfo.Alpha = 100.0;
    bool* pVisible = &initDisplayInfo.Visible;
    *pVisible = false;
    initDisplayInfo.SetVarSet(0x05);
    initDisplayInfo.Rotation = 0.0;
    initDisplayInfo.X = 0.0;
    initDisplayInfo.SetVarSet(0x02);
    initDisplayInfo.Y = 0.0;
}
}   // namespace ns_BSGFxDisplayObject_DisplayObjectInit_ctor_char

// @f4 0x14210d180
namespace ns_BSGFxDisplayObject_ctor_void {
struct Member8
{
	char data[0x38];
};

struct Object
{
	void** pVtable;
	Member8 k8;
	unsigned __int64 u40;
	unsigned __int64 u48;
};
void BSGFxObject_ctor_void(void* apThis);
extern void* BSGFxDisplayObject_vftable[];

Object* BSGFxDisplayObject_ctor_void(Object* apThis)
{
	BSGFxObject_ctor_void(&apThis->k8);
	apThis->pVtable = BSGFxDisplayObject_vftable;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace ns_BSGFxDisplayObject_ctor_void

// @f4 0x14210d1c0
namespace ns_BSGFxDisplayObject_ctor_Scaleform_GFx_Value {
// BSGFxDisplayObject constructor: installs its vtable and caches the "height" and
// "width" properties of the embedded object.  src: RTTI (??_7BSGFxDisplayObject@@6B@)
// and the property-name strings in the executable.
extern char BSGFxDisplayObject_vftable;

extern "C" void BSGFxObject_ctor_Scaleform_GFx_Value(void* object);
extern "C" float BSGFxObject_GetMemberFloat(void* object, const char* property);

struct BSGFxDisplayObject {
    void* vtable;      // +0x00
    char object[0x38]; // +0x08
    void* unk40;       // +0x40
    float width;       // +0x48
    float height;      // +0x4c

    BSGFxDisplayObject();
};

BSGFxDisplayObject::BSGFxDisplayObject()
{
    BSGFxObject_ctor_Scaleform_GFx_Value(this->object);
    this->vtable = &BSGFxDisplayObject_vftable;
    this->unk40 = nullptr;
    float height = BSGFxObject_GetMemberFloat(this->object, "height");
    float width = BSGFxObject_GetMemberFloat(this->object, "width");
    this->height = height;
    this->width = width;
}
}   // namespace ns_BSGFxDisplayObject_ctor_Scaleform_GFx_Value

// @f4 0x14210d240
namespace ns_BSGFxDisplayObject_ctor_Scaleform_GFx_Value_char {
extern "C" void BSGFxObject_ctor_Scaleform_GFx_Value_char(void* self);
extern "C" float BSGFxObject_GetMemberFloat(void* self, const char* name);
extern "C" void* BSGFxDisplayObject_vftable;

struct BSGFxDisplayObject {
    void* vtable;
    uint64_t unk08[7];
    uint64_t unk40;
    float width;
    float height;
};

extern "C" BSGFxDisplayObject* BSGFxDisplayObject_ctor_Scaleform_GFx_Value_char(BSGFxDisplayObject* self)
{
    BSGFxObject_ctor_Scaleform_GFx_Value_char(&self->unk08[0]);
    self->vtable = &BSGFxDisplayObject_vftable;
    self->unk40 = 0;
    float height = BSGFxObject_GetMemberFloat(&self->unk08[0], "height");
    float width = BSGFxObject_GetMemberFloat(&self->unk08[0], "width");
    self->height = height;
    self->width = width;
    return self;
}
}   // namespace ns_BSGFxDisplayObject_ctor_Scaleform_GFx_Value_char

// @f4 0x14210d2c0
namespace ns_BSGFxDisplayObject_ctor_Scaleform_GFx_Movie_char {
extern "C" void BSGFxObject_ctor_Scaleform_GFx_Movie_char(void* self);
extern "C" float BSGFxObject_GetMemberFloat(void* self, const char* name);
extern "C" void* BSGFxDisplayObject_vftable;

struct BSGFxDisplayObject {
    void* vtable;
    uint64_t unk08[7];
    uint64_t unk40;
    float width;
    float height;
};

extern "C" BSGFxDisplayObject* BSGFxDisplayObject_ctor_Scaleform_GFx_Movie_char(BSGFxDisplayObject* self)
{
    BSGFxObject_ctor_Scaleform_GFx_Movie_char(&self->unk08[0]);
    self->vtable = &BSGFxDisplayObject_vftable;
    self->unk40 = 0;
    float height = BSGFxObject_GetMemberFloat(&self->unk08[0], "height");
    float width = BSGFxObject_GetMemberFloat(&self->unk08[0], "width");
    self->height = height;
    self->width = width;
    return self;
}
}   // namespace ns_BSGFxDisplayObject_ctor_Scaleform_GFx_Movie_char

// @f4 0x14210d340
namespace ns_BSGFxDisplayObject_ctor_BSGFxDisplayObject_BSGFxDisplayObject_DisplayObjectInit {
extern const void* const BSGFxDisplayObject_vftable[];
extern const char string_369[];
extern const char string_368[];

struct BSGFxDisplayObject
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
    float width;
    float height;
};

struct ValueHolder
{
    void* unk00;
    uint32_t flags;
    uint32_t unk0c;
    void* unk10;
};

void* BSGFxDisplayObject_CreateChildDisplayObject(void* out, void* source);
void BSGFxObject_ctor_Scaleform_GFx_Value(void* target, void* value);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* a, void* b, void* c);
float BSGFxObject_GetMemberFloat(void* target, const char* name);

BSGFxDisplayObject* BSGFxDisplayObject_ctor_BSGFxDisplayObject_BSGFxDisplayObject_DisplayObjectInit(BSGFxDisplayObject* object, void* source)
{
    ValueHolder holder;
    void* src = source;
    if (src != 0)
        src = (char*)src + 8;

    void* value = BSGFxDisplayObject_CreateChildDisplayObject(&holder, src);
    BSGFxObject_ctor_Scaleform_GFx_Value(&object->unk08, value);

    uint32_t flags = holder.flags;
    if ((uint8_t)((flags >> 6) & 1))
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(holder.unk00, &holder, holder.unk10);

    object->vtable = BSGFxDisplayObject_vftable;
    object->unk40 = source;

    float height = BSGFxObject_GetMemberFloat(&object->unk08, string_369);
    float width = BSGFxObject_GetMemberFloat(&object->unk08, string_368);

    object->height = height;
    object->width = width;
    return object;
}
}   // namespace ns_BSGFxDisplayObject_ctor_BSGFxDisplayObject_BSGFxDisplayObject_DisplayObjectInit

// @f4 0x14210d400
namespace ns_BSGFxDisplayObject_RemoveChild {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool Invoke(void*, Value*, const char*, const Value*, size_t, bool) throw();
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value*, void*) throw();
    };

    Value() throw() : interface(0), type(0) {}

    ~Value() throw()
    {
        if (IsManaged()) {
            interface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, data.object);
            interface = 0;
        }
        type = 0;
    }

    bool IsManaged() const throw() { return (type >> 6) & 1; }
    bool IsDisplayObject() const throw() { return (type & 0x8f) == 10; }

    void Invoke(const char* method, Value* result, const Value* args, size_t count) throw()
    {
        interface->Invoke(data.object, result, method, args, count, IsDisplayObject());
    }

    ObjectInterface* interface;
    unsigned type;
    union {
        void* object;
        int number;
    } data;
    void* extra;
};
}
}

struct Child
{
    char pad0[8];
    char inner[1];
};

void Scaleform_GFx_Value_operator_assign(Scaleform::GFx::Value* value, const void* source) throw();

struct Display
{
    char pad0[8];
    Scaleform::GFx::Value root;

    void BSGFxDisplayObject_RemoveChild(Child* child);
};

void Display::BSGFxDisplayObject_RemoveChild(Child* child)
{
    Scaleform::GFx::Value result;
    Scaleform::GFx::Value arg;
    Scaleform_GFx_Value_operator_assign(&arg, child->inner);
    root.Invoke("removeChild", &result, &arg, 1);
}
}   // namespace ns_BSGFxDisplayObject_RemoveChild

// @f4 0x14210d4d0
namespace ns_BSGFxDisplayObject_CreateChildDisplayObject {
// src: PC_PDB_2019 0x14210d4d0 (declaration types; members are read and written at byte offsets)

bool Scaleform_GFx_Value_ObjectInterface_AttachMovie(uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, int32_t, uint8_t*);
bool Scaleform_GFx_Value_ObjectInterface_SetDisplayInfo(uint8_t*, uint8_t*, uint8_t*);
uint8_t* BSFixedStringCS_QString(uint8_t*);

uint8_t* BSGFxDisplayObject_CreateChildDisplayObject(uint8_t* a0, uint8_t* a1, uint8_t* a2)
{
    uint16_t v0;
    uint8_t* r0;
    uint8_t* r1;
    uint16_t t2;
    uint64_t t3;
    uint64_t t4;
    bool r5;
    *(uint64_t*)(a0) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x8) = 0;
    r0 = BSFixedStringCS_QString((a2 + 0xe8));
    r1 = BSFixedStringCS_QString((a2 + 0xe0));
    Scaleform_GFx_Value_ObjectInterface_AttachMovie((uint8_t*)*(uint64_t*)(a1), (uint8_t*)*(uint64_t*)(a1 + 0x10), a0, r1, (uint8_t*)r0, (int32_t)*(uint32_t*)(a2 + 0xf0), (uint8_t*)(a2 + 0xf8));
    t2 = *(uint16_t*)(a2 + 0xd4);
    if (((uint16_t)0x0 != (uint16_t)((uint16_t)t2 & (uint16_t)0xfff))) {
        t3 = *(uint64_t*)(a0 + 0x10);
        t4 = *(uint64_t*)(a0);
        r5 = Scaleform_GFx_Value_ObjectInterface_SetDisplayInfo((uint8_t*)t4, (uint8_t*)t3, a2);
        v0 = (uint16_t)r5;
    } else {
        v0 = (uint16_t)((uint16_t)t2 & (uint16_t)0xfff);
    }
    return a0;
}
}   // namespace ns_BSGFxDisplayObject_CreateChildDisplayObject

// @f4 0x14210d590
namespace ns_BSGFxDisplayObject_dtor {
class GFxObjectInterface;
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(GFxObjectInterface*, void* value, void* object) throw();
void BSGFxDisplayObject_RemoveChild(void* owner, void* child) throw();
void BSTArray_dtor_HUDMessages_9(void* self) throw();

class GFxValue {
public:
    GFxValue() throw() {}
    ~GFxValue() throw()
    {
        if (IsManaged())
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(interface, this, object);
            interface = 0;
        }
        type = 0;
    }

private:
    bool IsManaged() const { return (type >> 6) & 1; }
    GFxObjectInterface* interface;
    uint32_t type;
    void* object;
};

struct Member
{
    ~Member() throw() { BSTArray_dtor_HUDMessages_9(this); }
    char data[0x18];
};

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();
    GFxValue value;                 // 0x08
    char pad20[8];
    Member member;        // 0x28
    void* owner;
};

BSGFxDisplayObject::~BSGFxDisplayObject()
{
    if (owner)
        BSGFxDisplayObject_RemoveChild(owner, this);
}
}   // namespace ns_BSGFxDisplayObject_dtor

// @f4 0x14210d600
namespace ns_BSGFxDisplayObject_GotoAndPlay {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned __int64 u18;
};

void Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_void_char_bool(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

void BSGFxDisplayObject_GotoAndPlay(Object* apThis, unsigned __int64 auiArg1)
{
	Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_void_char_bool(apThis->u8, apThis->u18, auiArg1, 0);
}
}   // namespace ns_BSGFxDisplayObject_GotoAndPlay

// @f4 0x14210d620
namespace ns_BSGFxDisplayObject_GotoAndStop {
void Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_void_char_bool(void* target, void* context, void* value, bool flag);

// Reasoned: forwards the value to the target at 0x08 with the context at 0x18 (flag set).
struct BSGFxDisplayObject_GotoAndStop_Owner
{
    void BSGFxDisplayObject_GotoAndStop(void* value);

    uint64_t unk00;
    void*    target;  // 0x08
    uint64_t unk10;
    void*    context; // 0x18
};

void BSGFxDisplayObject_GotoAndStop_Owner::BSGFxDisplayObject_GotoAndStop(void* value)
{
    Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_void_char_bool(target, context, value, true);
}
}   // namespace ns_BSGFxDisplayObject_GotoAndStop

// @f4 0x14210d640
namespace ns_BSGFxDisplayObject_GotoAndPlayI {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned __int64 u18;
};

void Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_void_u_int_bool(unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void BSGFxDisplayObject_GotoAndPlayI(Object* apThis, unsigned int auiArg1)
{
	Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_void_u_int_bool(apThis->u8, apThis->u18, (unsigned int)auiArg1, 0);
}
}   // namespace ns_BSGFxDisplayObject_GotoAndPlayI

// @f4 0x14210d660
namespace ns_BSGFxDisplayObject_GotoAndStopI {
void Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_void_u_int_bool(void* target, void* context, uint32_t value, bool flag);

// Reasoned: forwards the value to the target at 0x08 with the context at 0x18 (flag set).
struct BSGFxDisplayObject_GotoAndStopI_Owner
{
    void BSGFxDisplayObject_GotoAndStopI(uint32_t value);

    uint64_t unk00;
    void*    target;  // 0x08
    uint64_t unk10;
    void*    context; // 0x18
};

void BSGFxDisplayObject_GotoAndStopI_Owner::BSGFxDisplayObject_GotoAndStopI(uint32_t value)
{
    Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_void_u_int_bool(target, context, value, true);
}
}   // namespace ns_BSGFxDisplayObject_GotoAndStopI

// @f4 0x14210d680
namespace ns_BSGFxDisplayObject_SetText {
extern "C" const char string_27[];
extern "C" const char string_609[];

struct TextBuffer {
    void* data;
    uint32_t flags;
    uint32_t unk0C;
    void* owner;
};

struct TextSource {
    void* heap;
    uint32_t flags;
    uint32_t unk0C;
    void* context;
};

class TextSink {
public:
    bool BSGFxDisplayObject_SetText(const char* text);

    uint64_t unk00;
    TextSource source;
};

void* BSGFxObject_CreateManagedString(TextSource* source, TextBuffer* out, const char* text);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* heap, void* context, const char* tag, void* value, bool flag);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* data, TextBuffer* buffer, void* owner);
bool Scaleform_GFx_Value_ObjectInterface_SetText(void* heap, void* context, const char* tag, int flags);

bool TextSink::BSGFxDisplayObject_SetText(const char* text)
{
    if (text && *text) {
        TextSource* src = &source;
        TextBuffer buffer;
        void* converted = BSGFxObject_CreateManagedString(src, &buffer, text);
        bool result = Scaleform_GFx_Value_ObjectInterface_SetMember(src->heap, src->context, string_609, converted, (src->flags & 0x8f) == 0xa);
        if ((bool)((buffer.flags >> 6) & 1))
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(buffer.data, &buffer, buffer.owner);
        return result;
    }
    return Scaleform_GFx_Value_ObjectInterface_SetText(source.heap, source.context, string_27, 0);
}
}   // namespace ns_BSGFxDisplayObject_SetText

// @f4 0x14210d730
namespace ns_BSGFxDisplayObject_SetTextHTML {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object3
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);
unsigned char Scaleform_GFx_Value_ObjectInterface_SetMember(void*, void*, const char*, void*, unsigned char);
int Scaleform_GFx_Value_ObjectInterface_SetText(void*, void*, const char*, unsigned char);
void* BSGFxObject_CreateManagedString(void*, void*, Object*);

int BSGFxDisplayObject_SetTextHTML(Object2* apArg1, Object* apArg2)
{
    {
        StackObj30 tmp;
        if (apArg2 != 0 && apArg2->m0 != 0)
        {
            void* result = BSGFxObject_CreateManagedString(&apArg1->m8, &tmp, apArg2);
            Object3* sub = (Object3*)&apArg1->m8;
            unsigned char result2 = Scaleform_GFx_Value_ObjectInterface_SetMember(sub->m0, sub->m10, "htmlText", result, ((sub->m8 & 0x8f) == 0xa));
            if ((((uint8_t)(tmp.m8 >> 6) & 1)) != 0)
            {
                Scaleform_GFx_Value_ObjectInterface_ObjectRelease(tmp.m0, &tmp, tmp.m10);
            }
            return result2;
        }
    }
    return Scaleform_GFx_Value_ObjectInterface_SetText(apArg1->m8, apArg1->m18, " ", 1);
}
}   // namespace ns_BSGFxDisplayObject_SetTextHTML

// @f4 0x14210db50
namespace ns_BSGFxDisplayObject_GetDisplayObject {
struct Inner
{
    uint8_t unk00[0x60];
    void* value; // 0x60
};

struct Object
{
    void* BSGFxDisplayObject_GetDisplayObject() const;

    uint8_t unk00[0x18];
    Inner* inner; // 0x18
};

// Returns the inner object's value.
void* Object::BSGFxDisplayObject_GetDisplayObject() const
{
    return inner->value;
}
}   // namespace ns_BSGFxDisplayObject_GetDisplayObject

// @f4 0x14210db60
namespace ns_BSGFxDisplayObject_GetAlphaNormalized {
uint64_t Scaleform_GFx_DisplayObjectBase_GetCxform(uint64_t, uint64_t, uint64_t, uint64_t);

float BSGFxDisplayObject_GetAlphaNormalized(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x60);
    const uint64_t value3 = Scaleform_GFx_DisplayObjectBase_GetCxform(value2, arg2, arg3, arg4);
    const float value4 = *reinterpret_cast<const float*>(value3 + 0xc);
    return value4;
}
}   // namespace ns_BSGFxDisplayObject_GetAlphaNormalized

// @f4 0x14210db90
namespace ns_BSGFxDisplayObject_GetBlendedAlpha {
extern "C" float* Scaleform_GFx_DisplayObjectBase_GetCxform(void* self);
extern "C" float real_3f800000;

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Node* unk38;
};

struct Holder {
    uint64_t unk00[12];
    Node* unk60;
};

struct Root {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Holder* unk18;
};

extern "C" float BSGFxDisplayObject_GetBlendedAlpha(Root* self)
{
    float result = real_3f800000;
    Node* node = self->unk18->unk60;
    while (node != nullptr) {
        float* value = Scaleform_GFx_DisplayObjectBase_GetCxform(node);
        node = node->unk38;
        result *= value[3];
    }
    return result;
}
}   // namespace ns_BSGFxDisplayObject_GetBlendedAlpha

// @f4 0x14210dbe0
namespace ns_BSGFxDisplayObjectScopedUpdate_ctor {
namespace Scaleform
{
namespace Render
{
template <typename T>
class __declspec(align(16)) Matrix3x4
{
public:
    Matrix3x4() { SetIdentity(); }
    void SetIdentity()
    {
        memset(this, 0, sizeof(*this));
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }
    T M[3][4];
};

template <typename T>
class __declspec(align(16)) Matrix4x4
{
public:
    Matrix4x4() { SetIdentity(); }
    void SetIdentity()
    {
        memset(this, 0, sizeof(*this));
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
        M[3][3] = 1;
    }
    T M[4][4];
};

typedef Matrix3x4<float> Matrix3F;
typedef Matrix4x4<float> Matrix4F;
}

namespace GFx
{
class Value
{
public:
    class DisplayInfo
    {
    public:
        DisplayInfo() : VarsSet(0) {}

        double X;
        double Y;
        double Rotation;
        double XScale;
        double YScale;
        double Alpha;
        bool Visible;
        double Z;
        double XRotation;
        double YRotation;
        double ZScale;
        double FOV;
        Render::Matrix3F ViewMatrix3D;          // +0x60
        Render::Matrix4F ProjectionMatrix3D;    // +0x90
        int EdgeAA;                             // +0xd0
        unsigned short VarsSet;                 // +0xd4
    };

    class ObjectInterface
    {
    public:
        bool GetDisplayInfo(void* pData, DisplayInfo* pInfo) const;
    };

    bool GetDisplayInfo(DisplayInfo* pInfo) const { return pObjectInterface->GetDisplayInfo(mValue.pData, pInfo); }

    ObjectInterface* pObjectInterface;
    int Type;
    union
    {
        void* pData;
        double NValue;
    } mValue;
};
}
}

class BSGFxObject : public Scaleform::GFx::Value
{
};

class BSGFxDisplayObject : public BSGFxObject
{
public:
    virtual ~BSGFxDisplayObject();
};

class BSGFxDisplayObjectScopedUpdate
{
public:
    BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject& arDisplayObject);

    BSGFxDisplayObject& RefDisplayObject;
    Scaleform::GFx::Value::DisplayInfo BeginningDisplayInfo;   // +0x10
    Scaleform::GFx::Value::DisplayInfo DisplayInfoUpdate;      // +0xf0
};

// src: PC_PDB_2019 0x14210dbe0
BSGFxDisplayObjectScopedUpdate::BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject& arDisplayObject)
    : RefDisplayObject(arDisplayObject)
{
    RefDisplayObject.GetDisplayInfo(&BeginningDisplayInfo);
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_ctor

// @f4 0x14210dd70
namespace ns_BSGFxDisplayObjectScopedUpdate_dtor {
uint64_t Scaleform_GFx_Value_ObjectInterface_SetDisplayInfo(uint64_t, uint64_t, uint64_t);

void BSGFxDisplayObjectScopedUpdate_dtor(uint64_t arg1)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x1c4);
    if (static_cast<uint16_t>(0) == (static_cast<uint16_t>(static_cast<uint32_t>(value1)) & static_cast<uint16_t>(0xfff))) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x18);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    Scaleform_GFx_Value_ObjectInterface_SetDisplayInfo(value4, value3, (arg1 + 0xf0));
    return;
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_dtor

// @f4 0x14210de30
namespace ns_BSGFxDisplayObjectScopedUpdate_SetRotation {
// The 1e-4f tolerance.  src: literal
extern "C" float real_38d1b717;

// The magnitude of a float.  src: reasoned name
inline float Abs(float value)
{
    return value < 0.0f ? -value : value;
}

// The object whose cached value is updated.  src: reasoned name
struct CachedValueObject {
    uint8_t m_pad000[0x20];
    double m_dField20;    // +0x20
    uint8_t m_pad028[0xd8];
    double m_dField100;   // +0x100
    uint8_t m_pad108[0xbc];
    uint16_t m_uFlags1c4; // +0x1c4
};

// Updates the cached value when it changes by more than the tolerance.
// src: reasoned name
void BSGFxDisplayObjectScopedUpdate_SetRotation(CachedValueObject* self, float value)
{
    if (Abs(value - (float)self->m_dField20) > real_38d1b717) {
        self->m_uFlags1c4 |= 4;
        self->m_dField100 = value;
    }
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_SetRotation

// @f4 0x14210dfb0
namespace ns_BSGFxDisplayObjectScopedUpdate_SetVisible {
struct BSGFxDisplayObjectScopedUpdate_SetVisible_Target
{
    uint8_t unk00[0x1c4];
    uint16_t unk1c4;
    uint8_t unk1c6;
};

extern "C" void BSGFxDisplayObjectScopedUpdate_SetVisible(BSGFxDisplayObjectScopedUpdate_SetVisible_Target* self, uint8_t val)
{
    if (val != self->unk00[0xe6])
    {
        self->unk1c4 |= 0x40;
        self->unk1c6 = val;
    }
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_SetVisible

// @f4 0x14210dfd0
namespace ns_BSGFxDisplayObjectScopedUpdate_SetXRotation {
extern float real_38d1b717;

struct Object
{
    uint8_t unknown000[0x48];
    double value048;
    uint8_t unknown050[0xd8];
    double value128;
    uint8_t unknown130[0x94];
    uint16_t flags1c4;
};

void BSGFxDisplayObjectScopedUpdate_SetXRotation(Object* object, float secondValue)
{
    double firstValue = object->value048;
    float diff = secondValue - (float)firstValue;
    diff = diff < 0 ? -diff : diff;
    if (diff > real_38d1b717)
    {
        object->flags1c4 |= 0x100;
        object->value128 = secondValue;
    }
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_SetXRotation
