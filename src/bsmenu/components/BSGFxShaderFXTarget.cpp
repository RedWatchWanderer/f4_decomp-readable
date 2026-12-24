// Functions of bsmenu/components/BSGFxShaderFXTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1420f16d0
namespace ns_BSGFxShaderFXTarget_dtor {
struct ApplyColorUpdateEvent;

template <class T>
class BSTEventSource;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
};

template <class T>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<T>* apSink);
};

struct ApplyColorUpdateEventSource {
    void* unk00;
    void* unk08;
    BSTEventSource<ApplyColorUpdateEvent> source;
};

extern ApplyColorUpdateEventSource* BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent;

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject() throw();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
};

extern void BSTArrayBase_dtor(BSTArrayBase* apBase);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

struct ShaderFXObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ~ShaderFXObjectArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};


class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual ~BSGFxShaderFXTarget() throw();

    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    ShaderFXObjectArray shaderFXObjects;
};

// src: PC_PDB_2019 0x1420f16d0
BSGFxShaderFXTarget::~BSGFxShaderFXTarget() throw()
{
    if (BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent)
        BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent->source.UnregisterSink(this);

}
}   // namespace ns_BSGFxShaderFXTarget_dtor

// @f4 0x1420f1bf0
namespace ns_BSGFxShaderFXTarget_AppendShaderFXInfos {
template <class T> class BSTArray;
struct UIShaderFXInfo;
class BSGFxShaderFXTarget;

void BSGFxShaderFXTarget_GetColorQuads(BSGFxShaderFXTarget* target, BSTArray<UIShaderFXInfo>* colorFX);
void BSGFxShaderFXTarget_GetBackgroundQuads(BSGFxShaderFXTarget* target, BSTArray<UIShaderFXInfo>* backgroundFX);

// A Scaleform display object that takes shader effects.  src: modding community (F4SE BSGFxShaderFXTarget)
class BSGFxShaderFXTarget {
public:
    void AppendShaderFXInfos(BSTArray<UIShaderFXInfo>* colorFX, BSTArray<UIShaderFXInfo>* backgroundFX);
};

// Adds this object's color effects and its background effects to the two lists.  src: modding community (F4SE 0.6.23)
void BSGFxShaderFXTarget::AppendShaderFXInfos(BSTArray<UIShaderFXInfo>* colorFX, BSTArray<UIShaderFXInfo>* backgroundFX)
{
    BSGFxShaderFXTarget_GetColorQuads(this, colorFX);
    BSGFxShaderFXTarget_GetBackgroundQuads(this, backgroundFX);
}
}   // namespace ns_BSGFxShaderFXTarget_AppendShaderFXInfos

// @f4 0x1420f1c20
namespace ns_BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes {
extern const float real_3f800000;
extern const float real_3f000000;

struct Pair
{
    float x, y;
    void Set(float t, float one) { x = t; y = one - t; }
};

struct Obj;
void BSGFxShaderFXTarget_ApplyBackgroundColorFromType(Obj* self) throw();

struct Obj
{
    char pad00[0x58];
    Pair p1;  // 0x58
    Pair p2;  // 0x60
    char pad68[0x24];
    uint32_t flags;     // 0x8c
    char pad90[0x1c];
    int mode;           // 0xac

    void BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(int mode, float f);
};

void Obj::BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(int m, float f)
{
    mode = m;
    BSGFxShaderFXTarget_ApplyBackgroundColorFromType(this);
    float one = real_3f800000;
    float t = (one - f) * real_3f000000;
    p1.Set(t, one);
    p2.Set(t, one);
    flags |= 1;
}
}   // namespace ns_BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes

// @f4 0x1420f1c90
namespace ns_BSGFxShaderFXTarget_EnableShadedBackground_NiColor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    float m58; // +0x58
    float m5c; // +0x5c
    float m60; // +0x60
    float m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    uint8_t pad78[0x14];
    int m8c; // +0x8c
    uint8_t pad90[0x1c];
    int mac; // +0xac
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
};


int BSGFxShaderFXTarget_EnableShadedBackground_NiColor(Object* apArg1, Object2* apArg2, float apArg3)
{
    apArg1->mac = 4;
    apArg1->m68 = apArg2->m0;
    apArg1->m6c = apArg2->m4;
    int value = apArg2->m8;
    apArg1->m74 = 0;
    apArg1->m70 = value;
    (&apArg1->m58)[0] = (1.0f - apArg3) * 0.5f;
    apArg1->m5c = 1.0f - ((1.0f - apArg3) * 0.5f);
    apArg1->m60 = (1.0f - apArg3) * 0.5f;
    (&apArg1->m64)[0] = 1.0f - ((1.0f - apArg3) * 0.5f);
    apArg1->m8c |= 1;
    return value;
}
}   // namespace ns_BSGFxShaderFXTarget_EnableShadedBackground_NiColor

// @f4 0x1420f1cf0
namespace ns_BSGFxShaderFXTarget_EnableVerticalGradient {
// Reasoned: sets flag 4 (0x8c); outside state 4 (0xac) also runs BSGFxShaderFXTarget_ApplyBackgroundColorFromType.
struct BSGFxShaderFXTarget_EnableVerticalGradient_Object
{
    void BSGFxShaderFXTarget_ApplyBackgroundColorFromType();
    void BSGFxShaderFXTarget_EnableVerticalGradient();

    uint8_t  unk00[0x8c];
    uint32_t flags; // 0x8c
    uint8_t  unk90[0x1c];
    int32_t  state; // 0xac
};

void BSGFxShaderFXTarget_EnableVerticalGradient_Object::BSGFxShaderFXTarget_EnableVerticalGradient()
{
    flags |= 4;
    if (state != 4)
        BSGFxShaderFXTarget_ApplyBackgroundColorFromType();
}
}   // namespace ns_BSGFxShaderFXTarget_EnableVerticalGradient

// @f4 0x1420f1d10
namespace ns_BSGFxShaderFXTarget_SetBackgroundEnabled {
uint64_t BSGFxShaderFXTarget_ApplyBackgroundColorFromType();

void BSGFxShaderFXTarget_SetBackgroundEnabled(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x8c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8c) | 1);
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0xac);
        if (!(value2 == 4)) {
            BSGFxShaderFXTarget_ApplyBackgroundColorFromType();
            return;
        }
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8c) & 0xfffffffeu);
    return;
}
}   // namespace ns_BSGFxShaderFXTarget_SetBackgroundEnabled

// @f4 0x1420f1d40
namespace ns_BSGFxShaderFXTarget_SetToHUDColor {
// A position or direction.
struct Vector3
{
    float x;
    float y;
    float z;
};

extern const float real_3f800000;

struct MotionController;

void BSGFxShaderFXTarget_GetColorMultipliersFromType(MotionController* controller, Vector3* target);
void BSGFxShaderFXTarget_EnableColorMultipliers(MotionController* controller, const Vector3* target, float blend);

// Motion state holder.
struct MotionController
{
    uint8_t unk00[0xa8];
    uint32_t mode;  // 0xa8

    void BSGFxShaderFXTarget_SetToHUDColor(bool active);
};

// Switches between the active (5) and idle (2) modes, then re-applies the current target.
void MotionController::BSGFxShaderFXTarget_SetToHUDColor(bool active)
{
    mode = active ? 5 : 2;
    Vector3 target;
    BSGFxShaderFXTarget_GetColorMultipliersFromType(this, &target);
    BSGFxShaderFXTarget_EnableColorMultipliers(this, &target, real_3f800000);
}
}   // namespace ns_BSGFxShaderFXTarget_SetToHUDColor

// @f4 0x1420f1d90
namespace ns_BSGFxShaderFXTarget_CreateAndSetFiltersToHUD {
struct Object;
struct Localm28;

struct Object
{
	char pad00[0xa8];
	unsigned int ua8;
};

struct Localm28
{
	char pad00[0x10];
};

void BSGFxShaderFXTarget_GetColorMultipliersFromType(Object*, void*);
void BSGFxShaderFXTarget_EnableColorMultipliers(Object*, void*, float);

void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(Object* apThis, unsigned int auiArg1, float afArg2)
{
	Localm28 kLocalm28;
	apThis->ua8 = (unsigned int)auiArg1;
	BSGFxShaderFXTarget_GetColorMultipliersFromType(apThis, &kLocalm28);
	BSGFxShaderFXTarget_EnableColorMultipliers(apThis, &kLocalm28, afArg2);
}
}   // namespace ns_BSGFxShaderFXTarget_CreateAndSetFiltersToHUD

// @f4 0x1420f1de0
namespace ns_BSGFxShaderFXTarget_CreateAndSetFiltersToColor_NiColor {
struct Object
{
	char pad00[0xa8];
	unsigned int ua8;
};
void BSGFxShaderFXTarget_EnableColorMultipliers(Object* apThis);

void BSGFxShaderFXTarget_CreateAndSetFiltersToColor_NiColor(Object* apThis)
{
	apThis->ua8 = 7;
	BSGFxShaderFXTarget_EnableColorMultipliers(apThis);
}
}   // namespace ns_BSGFxShaderFXTarget_CreateAndSetFiltersToColor_NiColor

// @f4 0x1420f1e00
namespace ns_BSGFxShaderFXTarget_CreateAndSetFiltersToColor_uint {
extern float real_3b808081;

struct Color4f {
    float r;
    float g;
    float b;
    float a;
};

void BSGFxShaderFXTarget_EnableColorMultipliers(void* target, Color4f* color, float alpha);

struct ColorTarget {
    uint8_t unk00[0xa8];
    int mode;
};

void BSGFxShaderFXTarget_CreateAndSetFiltersToColor_uint(ColorTarget* target, uint8_t r, uint8_t g, uint8_t b, float alpha)
{
    float scale = real_3b808081;
    Color4f color;
    color.r = (float)r * scale;
    target->mode = 7;
    color.g = (float)g * scale;
    color.b = (float)b * scale;
    BSGFxShaderFXTarget_EnableColorMultipliers(target, &color, alpha);
}
}   // namespace ns_BSGFxShaderFXTarget_CreateAndSetFiltersToColor_uint

// @f4 0x1420f1e70
namespace ns_BSGFxShaderFXTarget_SetUseAlphaForDropshadow {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt8CMask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[35] |= 0x8;
    } else {
        fields[35] &= ~0x8;
    }
}
}   // namespace ns_BSGFxShaderFXTarget_SetUseAlphaForDropshadow

// @f4 0x1420f1fd0
namespace ns_BSGFxShaderFXTarget_ProcessEvent {
class NiColor
{
public:
    NiColor() {}
    float r, g, b;
};

class BSTEventSource;
struct ShaderFXEvent;

class FXTargetBase
{
public:
    virtual ~FXTargetBase();
    char pad8[0x48];
};

class ShaderFXEventSink
{
public:
    virtual ~ShaderFXEventSink();
    virtual int ProcessEvent(const ShaderFXEvent& __formal, BSTEventSource* apSource);
};

class BSGFxShaderFXTarget : public FXTargetBase, public ShaderFXEventSink
{
public:
    virtual int ProcessEvent(const ShaderFXEvent& __formal, BSTEventSource* apSource);
    NiColor BSGFxShaderFXTarget_GetColorMultipliersFromType();
private:
    void EnableColorMultipliers(const NiColor& arColor, float afStrength);
    void ApplyBackgroundColorFromType();
public:
    char pad58[0x88 - 0x58];
    float fColorStrength;
    uint32_t uiFlags;
    char pad90[0xa8 - 0x90];
    uint32_t eColorType;
    uint32_t eBackgroundType;

    bool IsColorEnabled() const { return (uiFlags >> 1) & 1; }
};

// src: PC_PDB_2019 0x1420f1fd0
int BSGFxShaderFXTarget::ProcessEvent(const ShaderFXEvent&, BSTEventSource*)
{
    if (IsColorEnabled() && eColorType != 7)
        EnableColorMultipliers(BSGFxShaderFXTarget_GetColorMultipliersFromType(), fColorStrength);
    if ((uiFlags & 1) && eBackgroundType != 4)
        ApplyBackgroundColorFromType();
    return 0;
}
}   // namespace ns_BSGFxShaderFXTarget_ProcessEvent

// @f4 0x1420f2040
namespace ns_BSGFxShaderFXTarget_GetFlashObjectShadedBackgroundSettings {
extern "C" bool BSGFxObject_HasMember(void* self, const char* name);
extern "C" bool BSGFxObject_GetMemberBool(void* self, const char* name);
extern "C" void BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(void* self, int a, float b);
extern "C" float real_3f800000;

struct Cls {
    uint8_t unk00[8];
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void BSGFxShaderFXTarget_GetFlashObjectShadedBackgroundSettings(Cls* self)
{
    if ((self->unk10 & 0x8f) == 0xa) {
        if (BSGFxObject_HasMember(&self->unk08, "bUseShadedBackground")) {
            if (BSGFxObject_GetMemberBool(&self->unk08, "bUseShadedBackground")) {
                BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(self, 1, real_3f800000);
            }
        }
    }
}
}   // namespace ns_BSGFxShaderFXTarget_GetFlashObjectShadedBackgroundSettings

// @f4 0x1420f20d0
namespace ns_BSGFxShaderFXTarget_GetColorBoundRects {
// src: PC_PDB_2019 0x1420f20d0
template <class T> class NiRect
{
public:
    T m_left, m_right, m_top, m_bottom;
};

struct BSTObjectArenaScrapAlloc {};

template <class T, class Allocator, unsigned int N> class BSTObjectArena : public Allocator
{
public:
    template <class A0, class A1> void Emplace(A0 aA0, A1 aA1)
    {
        new (Reserve()) T(aA0, aA1);
    }
private:
    void* Reserve();
public:
    char pad00[0x40];
};

template <class T> class LocalBSTArray
{
public:
    unsigned int size() const { return uiSize; }
    bool empty() const { return uiSize == 0; }
    T* begin() const { return uiSize == 0 ? 0 : pData; }
    T* end() const { return uiSize == 0 ? 0 : pData + uiSize; }
    T* pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;
};

class BSGFxDisplayObject
{
protected:
    float GetBlendedAlpha() const;
    char pad00[0x50];
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject
{
public:
    struct ShaderFXBounds
    {
        ShaderFXBounds(const NiRect<float>& arRect, float afAlpha) : kRect(arRect), fAlpha(afAlpha) {}
        NiRect<float> kRect;
        float fAlpha;
    };
    bool ShouldProvideQuads() const;
private:
    NiRect<float> GetScreenSpaceBounds() const;
    void GetColorBoundRects(BSTObjectArena<ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>& arOutArena) const;
    char pad50[0x40];
    LocalBSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA; // +0x90
};

void BSGFxShaderFXTarget::GetColorBoundRects(BSTObjectArena<ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>& arOutArena) const
{
    if (ShouldProvideQuads())
    {
        if (!ShaderFXObjectsA.empty())
        {
            for (auto pChild : ShaderFXObjectsA)
                pChild->GetColorBoundRects(arOutArena);
        }
        else
        {
            arOutArena.Emplace(GetScreenSpaceBounds(), GetBlendedAlpha());
        }
    }
}
}   // namespace ns_BSGFxShaderFXTarget_GetColorBoundRects

// @f4 0x1420f2720
namespace ns_BSGFxShaderFXTarget_GetBackgroundQuads {
// src: PC_PDB_2019 (NiRect<float>, 16 bytes)
template <class T>
class NiRect
{
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

// src: PC_PDB_2019 (NiColorA, 16 bytes)
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

// src: PC_PDB_2019 (struct UIShaderColors, 0x38 bytes); member names reasoned
struct UIShaderColors
{
    NiColorA kColor;            // 0x00
    NiColorA kBackgroundColor;  // 0x10
    NiColorA kColorAdd;         // 0x20
    float fBrightness;          // 0x30
    unsigned int uiFlags;       // 0x34 (bit 0: the target draws a background)
};

// src: PC_PDB_2019 (struct UIShaderFXInfo, 0x50 bytes, 16-byte aligned like its array's allocator)
struct __declspec(align(16)) UIShaderFXInfo
{
    UIShaderFXInfo(NiRect<float> aRect, UIShaderColors aColors) : kRenderQuad(aRect), kShaderColors(aColors) {}

    NiRect<float> kRenderQuad;      // 0x00
    UIShaderColors kShaderColors;   // 0x10
};

// src: PC_PDB_2019 (class names; the functor's vtable is bound in the shared symbol map)
template <int N>
struct BSTAlignedHeapArrayAllocator
{
    struct AllocatorFunctor;

    // the shared kit's name for BSTAlignedHeapArrayAllocator<16>::Allocator
    class BSTAlignedHeapArrayAllocator_Allocator
    {
    public:
        typedef AllocatorFunctor functor_type;

        void* pBuffer;
        unsigned int iAllocSize;
    };

    struct AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator_Allocator* apAllocator) : pAllocator(apAllocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator_Allocator* pAllocator;
    };
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class A1, class A2>
    uint32_t Add(A1 aArg1, A2 aArg2)
    {
        typename Allocator::functor_type kFunctor(this);
        const uint32_t uiIndex = AddUninitialized(kFunctor, this->iAllocSize, sizeof(T));
        if (uiIndex != static_cast<uint32_t>(-1))
            ::new (static_cast<T*>(this->pBuffer) + uiIndex) T(aArg1, aArg2);
        return uiIndex;
    }
};

// src: PC_PDB_2019 (class BSGFxDisplayObject, 0x50 bytes); only what is used here is declared
class BSGFxDisplayObject
{
protected:
    float GetAlphaNormalized() const;

    char pad00[0x50];
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject
{
public:
    bool ShouldProvideQuads() const;

private:
    NiRect<float> GetScreenSpaceBounds() const;
    void GetBackgroundQuads(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>& arBackgroundFXInfosA) const;

    void* pApplyColorUpdateSink;                                  // 0x50 (BSTEventSink<ApplyColorUpdateEvent>)
    UIShaderColors ShaderFX;                                      // 0x58
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;  // 0x90
    unsigned int eHUDColorType;                                   // 0xA8
    unsigned int eBackgroundColorType;                            // 0xAC
};

// src: PC_PDB_2019 0x1420f2720
void BSGFxShaderFXTarget::GetBackgroundQuads(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>& arBackgroundFXInfosA) const
{
    if (!ShouldProvideQuads())
        return;
    if (ShaderFX.uiFlags & 1)
    {
        UIShaderColors copyShaderFX = ShaderFX;
        copyShaderFX.kBackgroundColor.a = GetAlphaNormalized();
        arBackgroundFXInfosA.Add(GetScreenSpaceBounds(), copyShaderFX);
    }
    else
    {
        for (BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator>::const_iterator kIter = ShaderFXObjectsA.begin(), kEnd = ShaderFXObjectsA.end(); kIter != kEnd; ++kIter)
            (*kIter)->GetBackgroundQuads(arBackgroundFXInfosA);
    }
}
}   // namespace ns_BSGFxShaderFXTarget_GetBackgroundQuads

// @f4 0x1420f2be0
namespace ns_BSGFxShaderFXTarget_ApplyBackgroundColorFromType {
extern "C" float BSGFxShaderFXTarget_GameColors_PlayerSetBackgroundColor_r;
extern "C" float BSGFxShaderFXTarget_GameColors_PlayerSetBackgroundColor_g;
extern "C" float BSGFxShaderFXTarget_GameColors_PlayerSetBackgroundColor_b;
extern "C" float BSGFxShaderFXTarget_GameColors_PowerArmorBackgroundColor_r;
extern "C" float BSGFxShaderFXTarget_GameColors_PowerArmorBackgroundColor_g;
extern "C" float BSGFxShaderFXTarget_GameColors_PowerArmorBackgroundColor_b;
extern "C" float BSGFxShaderFXTarget_GameColors_GameplayHUDBackgroundColor_r;
extern "C" float BSGFxShaderFXTarget_GameColors_GameplayHUDBackgroundColor_g;
extern "C" float BSGFxShaderFXTarget_GameColors_GameplayHUDBackgroundColor_b;

struct Target {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38,
             unk40, unk48, unk50, unk58, unk60;
    float f68;
    float f6c;
    float f70;
    uint32_t f74;
    uint64_t unk78, unk80, unk88, unk90, unk98, unka0;
    uint32_t unka8;
    uint32_t uac;
};

void BSGFxShaderFXTarget_ApplyBackgroundColorFromType(Target* p) {
    int v = (int)p->uac;
    if (!v) return;
    --v;
    switch (v) {
    case 0:
        p->f68 = BSGFxShaderFXTarget_GameColors_GameplayHUDBackgroundColor_r;
        p->f6c = BSGFxShaderFXTarget_GameColors_GameplayHUDBackgroundColor_g;
        p->f70 = BSGFxShaderFXTarget_GameColors_GameplayHUDBackgroundColor_b;
        p->f74 = 0;
        break;
    case 1:
        p->f68 = BSGFxShaderFXTarget_GameColors_PlayerSetBackgroundColor_r;
        p->f6c = BSGFxShaderFXTarget_GameColors_PlayerSetBackgroundColor_g;
        p->f70 = BSGFxShaderFXTarget_GameColors_PlayerSetBackgroundColor_b;
        p->f74 = 0;
        break;
    case 2:
        p->f68 = BSGFxShaderFXTarget_GameColors_PowerArmorBackgroundColor_r;
        p->f6c = BSGFxShaderFXTarget_GameColors_PowerArmorBackgroundColor_g;
        p->f70 = BSGFxShaderFXTarget_GameColors_PowerArmorBackgroundColor_b;
        p->f74 = v - 2;
        break;
    }
}
}   // namespace ns_BSGFxShaderFXTarget_ApplyBackgroundColorFromType

// @f4 0x1420f2c90
namespace ns_BSGFxShaderFXTarget_GetColorMultipliersFromType {
#pragma pack(push, 4)
typedef struct {
    union { struct { unsigned int x; unsigned int y; }; unsigned long long xy; };
    unsigned int z;
} Result;
#pragma pack(pop)
struct Obj { char pad[0xa8]; int kind; };
extern "C" {
extern const unsigned int NiColor_WHITE, NiColor_WHITE_g, NiColor_WHITE_b;
extern const Result BSGFxShaderFXTarget_GameColors;
extern const unsigned int BSGFxShaderFXTarget_GameColors_GameplayHUDColor_b, BSGFxShaderFXTarget_GameColors_PlayerSetColor_r, BSGFxShaderFXTarget_GameColors_PlayerSetColor_g, BSGFxShaderFXTarget_GameColors_PlayerSetColor_b;
extern const Result BSGFxShaderFXTarget_GameColors_PowerArmorHUDColor_r;
extern const unsigned int BSGFxShaderFXTarget_GameColors_PowerArmorHUDColor_b, BSGFxShaderFXTarget_GameColors_HUDWarningColor_r, BSGFxShaderFXTarget_GameColors_HUDWarningColor_g, BSGFxShaderFXTarget_GameColors_HUDWarningColor_b;
extern const Result BSGFxShaderFXTarget_GameColors_HUDAltWarningColor_r;
extern const unsigned int BSGFxShaderFXTarget_GameColors_HUDAltWarningColor_b;
}
// src: reasoned from switch table and field layout.
Result* BSGFxShaderFXTarget_GetColorMultipliersFromType(Obj* self, Result* out)
{
    out->x = 0; out->y = 0; out->z = 0;
    switch ((int)self->kind) {
    case 0: out->x = out->x; break;
    case 1: out->x=NiColor_WHITE; out->y=NiColor_WHITE_g; out->z=NiColor_WHITE_b; break;
    case 2: out->xy=BSGFxShaderFXTarget_GameColors.xy; out->z=BSGFxShaderFXTarget_GameColors_GameplayHUDColor_b; break;
    case 3: out->x=BSGFxShaderFXTarget_GameColors_PlayerSetColor_r; out->y=BSGFxShaderFXTarget_GameColors_PlayerSetColor_g; out->z=BSGFxShaderFXTarget_GameColors_PlayerSetColor_b; break;
    case 4: out->xy=BSGFxShaderFXTarget_GameColors_PowerArmorHUDColor_r.xy; out->z=BSGFxShaderFXTarget_GameColors_PowerArmorHUDColor_b; break;
    case 5: out->x=BSGFxShaderFXTarget_GameColors_HUDWarningColor_r; out->y=BSGFxShaderFXTarget_GameColors_HUDWarningColor_g; out->z=BSGFxShaderFXTarget_GameColors_HUDWarningColor_b; break;
    case 6: out->xy=BSGFxShaderFXTarget_GameColors_HUDAltWarningColor_r.xy; out->z=BSGFxShaderFXTarget_GameColors_HUDAltWarningColor_b; break;
    case 7: out->x = out->x; break;
    default: break;
    }
    return out;
}
}   // namespace ns_BSGFxShaderFXTarget_GetColorMultipliersFromType

// @f4 0x1420f2d90
namespace ns_ShaderFXUtils_TransformQuad {
// src: modding community (NiRect<float>)
struct NiRectF
{
    NiRectF(float l, float r, float t, float b) : left(l), right(r), top(t), bottom(b) {}

    float left;   // 0x00
    float right;  // 0x04
    float top;    // 0x08
    float bottom; // 0x0C
};

// Offsets the rectangle (x by dx, y by dy) and scales the result (x by sx, y by sy).
NiRectF ShaderFXUtils_TransformQuad(const NiRectF& rect, float dx, float dy, float sx, float sy)
{
    return NiRectF((dx + rect.left) * sx, (dx + rect.right) * sx, (dy + rect.top) * sy, (dy + rect.bottom) * sy);
}
}   // namespace ns_ShaderFXUtils_TransformQuad

// @f4 0x1420f2de0
namespace ns_BSTObjectArena_Add_BSGFxShaderFXTarget {
// The 0x14-byte entry appended to the arena.  src: reasoned name
struct Quad
{
    uint32_t m_auData[4];
};

struct ArenaEntry
{
    Quad m_kData;    // 0x00
    float m_fValue;  // 0x10
};

// The arena the entries are allocated from.  src: reasoned name
struct Arena
{
    uint8_t m_auUnk000[0x38];
    int32_t m_iCount;      // 0x38
};

// Allocates one entry slot and advances the arena cursor.  src: reasoned name
extern "C" ArenaEntry* BSTObjectArena_Reserve_BSGFxShaderFXTarget(Arena* pArena);

// Appends one entry and returns its index.  src: reasoned name
int32_t BSTObjectArena_Add_BSGFxShaderFXTarget(Arena* pArena, const ArenaEntry* pEntry, float fValue)
{
    ArenaEntry* pNew = BSTObjectArena_Reserve_BSGFxShaderFXTarget(pArena);
    if (pNew != NULL)
    {
        pNew->m_kData = pEntry->m_kData;
        pNew->m_fValue = fValue;
    }
    return pArena->m_iCount - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSGFxShaderFXTarget

// @f4 0x1420f2e40
namespace ns_BSTArray_Add_UIShaderFXInfo {
template <class T>
class NiRect {
public:
    T m_left;     // 00
    T m_right;    // 04
    T m_top;      // 08
    T m_bottom;   // 0c
};

class NiColorA {
public:
    float r, g, b, a;
};

struct UIShaderColors {
    NiRect<float> BackgroundQuad;   // 00
    NiColorA BackgroundColor;       // 10
    NiColorA ColorMultipliers;      // 20
    float ColorBrightness;          // 30
    int EnabledStates;              // 34
};

struct UIShaderFXInfo {
    UIShaderFXInfo(const NiRect<float>& aRect, const UIShaderColors& aColors) : RenderedRect(aRect), ShaderColors(aColors) {}
    NiRect<float> RenderedRect;     // 00
    UIShaderColors ShaderColors;    // 10
    uint64_t unk48;                 // 48
};

template <int ALIGN>
class BSTAlignedHeapArrayAllocator {
public:
    class Allocator {
    public:
        void* pBuffer;        // 00
        uint32_t uiBufferSize;   // 08
    };
    class AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
    public:
        AllocatorFunctor(Allocator* apAllocator) : pAllocator(apAllocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();
        Allocator* pAllocator;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class P0, class P1>
    uint32_t Add(P0 aP0, P1 aP1);
    template <class P0, class P1>
    static void ConstructItem(T* apItem, P0 aP0, P1 aP1) { new (apItem) T(aP0, aP1); }
};

// src: PC_PDB_2019 0x1420f2e40
template <>
template <>
uint32_t BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add<NiRect<float>, UIShaderColors>(NiRect<float> aP0, UIShaderColors aP1) {
    uint32_t uiCapacity = uiBufferSize;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor kFunctor(this);
    uint32_t uiIndex = AddUninitialized(kFunctor, uiCapacity, sizeof(UIShaderFXInfo));
    if (uiIndex != 0xffffffff)
        ConstructItem(&static_cast<UIShaderFXInfo*>(pBuffer)[uiIndex], aP0, aP1);
    return uiIndex;
}
}   // namespace ns_BSTArray_Add_UIShaderFXInfo

// @f4 0x1420f2fd0
namespace ns_Find_ApplyColorUpdateEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ApplyColorUpdateEvent(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ApplyColorUpdateEvent_ArrayEqualFunctor

// @f4 0x1420f3020
namespace ns_Find_BSTEventSink_ApplyColorUpdateEvent {
struct BSTEventSinkApplyColorUpdateEvent;  // BSTEventSink<ApplyColorUpdateEvent>

// BSTArray<BSTEventSink<ApplyColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkApplyColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkApplyColorUpdateEventPtrArray& array, BSTEventSinkApplyColorUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkApplyColorUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ApplyColorUpdateEvent

// @f4 0x1420f3070
namespace ns_BSTSingletonSDM_InitSDM_ApplyColorUpdateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_ApplyColorUpdateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent;
void* BSTGlobalEvent_EventSource_ApplyColorUpdateEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_ApplyColorUpdateEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent = BSTGlobalEvent_EventSource_ApplyColorUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_ApplyColorUpdateEvent, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_ApplyColorUpdateEvent

// @f4 0x1420f30a0
namespace ns_BSTSingletonSDMBase_InitSDM_ApplyColorUpdateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_ApplyColorUpdateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent;
void* BSTGlobalEvent_EventSource_ApplyColorUpdateEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_ApplyColorUpdateEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent = BSTGlobalEvent_EventSource_ApplyColorUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_ApplyColorUpdateEvent, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ApplyColorUpdateEvent

// @f4 0x1420f30d0
namespace ns_IsInArray_ApplyColorUpdateEvent_ArrayEqualFunctor {
// Private type for IsInArray_ApplyColorUpdateEvent_ArrayEqualFunctor (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_ApplyColorUpdateEvent_ArrayEqualFunctor(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_ApplyColorUpdateEvent_ArrayEqualFunctor

// @f4 0x1420f3130
namespace ns_IsInArray_BSTEventSink_ApplyColorUpdateEvent {
// A BSTArray of pointers.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool IsInArray_BSTEventSink_ApplyColorUpdateEvent(void* const& item) const;
};

// Returns whether the array holds the given pointer.
bool PointerArray::IsInArray_BSTEventSink_ApplyColorUpdateEvent(void* const& item) const
{
    int index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i)
    {
        if (static_cast<void**>(data)[i] == item)
        {
            index = static_cast<int>(i);
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_ApplyColorUpdateEvent

// @f4 0x1420f3190
namespace ns_BSTGlobalEvent_Notify_ApplyColorUpdateEvent {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_ApplyColorUpdateEvent;
Owner* BSTGlobalEvent_EventSource_ApplyColorUpdateEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_ApplyColorUpdateEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_ApplyColorUpdateEvent(Item* item)
{
    if (!BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent)
        BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent = BSTGlobalEvent_EventSource_ApplyColorUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ApplyColorUpdateEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_ApplyColorUpdateEvent_Notify(&BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent->part, item);
}
}   // namespace ns_BSTGlobalEvent_Notify_ApplyColorUpdateEvent

// @f4 0x1420f3250
namespace ns_BSTArray_BSTEventSink_ApplyColorUpdateEvent_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_ApplyColorUpdateEvent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_ApplyColorUpdateEvent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSTEventSink_ApplyColorUpdateEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1420f32a0
namespace ns_BSTEventSource_ApplyColorUpdateEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1420F32A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1420F32A0();
};

// Starts unlocked with empty lists.
LockedLists1420F32A0::LockedLists1420F32A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ApplyColorUpdateEvent_ctor

// @f4 0x1420f3310
namespace ns_BSTObjectArena_ctor_BSGFxShaderFXTarget {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSGFxShaderFXTarget(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSGFxShaderFXTarget

// @f4 0x1420f3590
namespace ns_BSTArray_BSTEventSink_ApplyColorUpdateEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkApplyColorUpdateEvent;  // BSTEventSink<ApplyColorUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ApplyColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkApplyColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ApplyColorUpdateEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkApplyColorUpdateEventPtrArray::BSTArray_BSTEventSink_ApplyColorUpdateEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ApplyColorUpdateEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1420f3600
namespace ns_BSTEventSource_ApplyColorUpdateEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ApplyColorUpdateEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_ApplyColorUpdateEvent_dtor

// @f4 0x1420f36a0
namespace ns_BSTObjectArena_dtor_BSGFxShaderFXTarget {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    uint32_t data[5];
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Drains remaining 20-byte items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BSGFxShaderFXTarget

// @f4 0x1420f37f0
namespace ns_BSTGlobalEvent_EventSource_ApplyColorUpdateEvent_dtor {
struct RegisteredObject { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_ApplyColorUpdateEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent;

void BSTGlobalEvent_EventSource_ApplyColorUpdateEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_ApplyColorUpdateEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ApplyColorUpdateEvent_dtor

// @f4 0x1420f38e0
namespace ns_BSTEventSink_ApplyColorUpdateEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct ApplyColorUpdateEvent;

// src: RTTI (BSTEventSink<ApplyColorUpdateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_ApplyColorUpdateEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<ApplyColorUpdateEvent>::BSTEventSink_ApplyColorUpdateEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_ApplyColorUpdateEvent_scalar_deleting_dtor

// @f4 0x1420f3930
namespace ns_BSTGlobalEvent_EventSource_ApplyColorUpdateEvent_scalar_deleting_dtor {
// Deleting destructor of the global apply-color-update event source: tears down the source's sink lists, clears the
// singleton pointer and frees the object when asked to.  src: RTTI (vtable names)

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

extern void* BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent;  // the singleton instance

template <class T>
struct BSTSingletonSDM
{
	BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent = static_cast<T*>(this); }
	~BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent = 0; }

	bool unk00;  // 00
};

template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}
};

// The event source's lock and sink lists; BSTEventSource_ApplyColorUpdateEvent_dtor releases them.
struct EventSourceData
{
	EventSourceData() {}
	~EventSourceData() { BSTEventSource_ApplyColorUpdateEvent_dtor(); }

	void BSTEventSource_ApplyColorUpdateEvent_dtor() throw();

	uint64_t lock;      // 00
	uint64_t unk08;     // 08
};

struct ApplyColorUpdateEvent;

class BSTGlobalEvent
{
public:
	struct KillSDMEvent;

	template <class T>
	class EventSource;
};

template <class T>
class BSTGlobalEvent::EventSource : public BSTSingletonSDM<EventSource<T> >, public BSTEventSink<KillSDMEvent>
{
public:
	EventSource() {}

	static void operator delete(void* a_memory)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(a_memory, false);
	}

	EventSourceData source;  // 10
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>::EventSource();
}   // namespace ns_BSTGlobalEvent_EventSource_ApplyColorUpdateEvent_scalar_deleting_dtor

// @f4 0x1420f39a0
namespace ns_BSGFxShaderFXTarget_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSGFxShaderFXTarget_dtor(void*, int);

void* BSGFxShaderFXTarget_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSGFxShaderFXTarget_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSGFxShaderFXTarget_scalar_deleting_dtor

// @f4 0x1420f3a00
namespace ns_BSTArray_BSTEventSink_ApplyColorUpdateEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkApplyColorUpdateEvent;  // BSTEventSink<ApplyColorUpdateEvent>

// BSTArray<BSTEventSink<ApplyColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkApplyColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkApplyColorUpdateEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkApplyColorUpdateEventPtrArray::Add(BSTEventSinkApplyColorUpdateEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkApplyColorUpdateEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkApplyColorUpdateEvent**>(data)[index]) BSTEventSinkApplyColorUpdateEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ApplyColorUpdateEvent_BSTArrayHeapAllocator_Add

// @f4 0x1420f3a60
namespace ns_BSTArray_AddUninitialized_ApplyColorUpdateEvent {
struct BSTEventSinkApplyColorUpdateEvent;  // BSTEventSink<ApplyColorUpdateEvent>

// BSTArray<BSTEventSink<ApplyColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkApplyColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkApplyColorUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkApplyColorUpdateEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_ApplyColorUpdateEvent

// @f4 0x1420f3aa0
namespace ns_BSTObjectArena_Begin_BSGFxShaderFXTarget {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary280(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x280) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x280);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BSGFxShaderFXTarget

// @f4 0x1420f3b10
namespace ns_BSTArray_BSTEventSink_ApplyColorUpdateEvent_BSTArrayHeapAllocator_Clear {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct Array
{
    ArrayStorage storage;
    uint32_t count;
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);

void BSTArray_BSTEventSink_ApplyColorUpdateEvent_BSTArrayHeapAllocator_Clear(Array* array, bool releaseStorage)
{
    if (array->storage.entries)
    {
        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate(&array->storage);
        array->count = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ApplyColorUpdateEvent_BSTArrayHeapAllocator_Clear

// @f4 0x1420f3b40
namespace ns_BSTObjectArena_Clear_BSGFxShaderFXTarget {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[20];
    };

    struct Page {
        Elem items[32];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void Clear(bool freePages);
};

void BSTObjectArena::Clear(bool freePages) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 32) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (freePages) {
                BSTObjectArenaScrapAlloc_Deallocate(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (freePages) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSGFxShaderFXTarget

// @f4 0x1420f3ca0
namespace ns_BSTObjectArena_ClearFront_BSGFxShaderFXTarget {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BSGFxShaderFXTarget::ShaderFXBounds (20 bytes, read from the page size).  src: reasoned
struct BSGFxShaderFXTarget_ShaderFXBoundsItem {
    uint8_t bytes[0x14];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSGFxShaderFXTarget_ShaderFXBoundsItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BSGFxShaderFXTarget_ShaderFXBoundsItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSGFxShaderFXTarget

// @f4 0x1420f3db0
namespace ns_BSTSingletonSDM_KillSDM_ApplyColorUpdateEvent {
// BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceApplyColorUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceApplyColorUpdateEvent();
};

extern BSTGlobalEvent_EventSourceApplyColorUpdateEvent* BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceApplyColorUpdateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceApplyColorUpdateEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent_global) {
        BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent_global->~BSTGlobalEvent_EventSourceApplyColorUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_ApplyColorUpdateEvent

// @f4 0x1420f3de0
namespace ns_BSTSingletonSDMBase_KillSDM_ApplyColorUpdateEvent {
// BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceApplyColorUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceApplyColorUpdateEvent();
};

extern BSTGlobalEvent_EventSourceApplyColorUpdateEvent* BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceApplyColorUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceApplyColorUpdateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent_global) {
        BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent_global->~BSTGlobalEvent_EventSourceApplyColorUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ApplyColorUpdateEvent

// @f4 0x1420f3e10
namespace ns_BSTArray_MoveItems_ApplyColorUpdateEvent {
struct BSTEventSinkApplyColorUpdateEvent;  // BSTEventSink<ApplyColorUpdateEvent>

// BSTArray<BSTEventSink<ApplyColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkApplyColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkApplyColorUpdateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkApplyColorUpdateEvent*));
}
}   // namespace ns_BSTArray_MoveItems_ApplyColorUpdateEvent

// @f4 0x1420f3e40
namespace ns_BSTEventSource_ApplyColorUpdateEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ApplyColorUpdateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ApplyColorUpdateEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ApplyColorUpdateEvent_Notify

// @f4 0x1420f4160
namespace ns_BSTGlobalEvent_EventSource_ApplyColorUpdateEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct ApplyColorUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent >* BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ApplyColorUpdateEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ApplyColorUpdateEvent_ProcessEvent

// @f4 0x1420f4210
namespace ns_BSTEventSource_ApplyColorUpdateEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_ApplyColorUpdateEvent_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_ApplyColorUpdateEvent_RegisterSink

// @f4 0x1420f43c0
namespace ns_BSTArray_RemoveFast_ApplyColorUpdateEvent {
void BSTArray_RemoveFast_ApplyColorUpdateEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_ApplyColorUpdateEvent

// @f4 0x1420f4420
namespace ns_BSTObjectArena_RemoveHeadPage_BSGFxShaderFXTarget {
struct Block {
    uint64_t raw[0x280 / 8];
    Block* next;
};

struct BlockQueue {
    uint64_t unk00;
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    uint64_t unk28;
    Block* cur;

    void BSTObjectArenaScrapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_RemoveHeadPage_BSGFxShaderFXTarget(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue::BSTObjectArena_RemoveHeadPage_BSGFxShaderFXTarget(bool freeBlock) {
    Block* blk = head;
    Block* next = blk->next;
    if (blk == tail) {
        tailPtr = &head;
        unk28 = 0;
        cur = 0;
        tail = 0;
    } else {
        cur = next;
    }
    if (freeBlock) {
        BSTObjectArenaScrapAlloc_Deallocate(blk);
        head = next;
        return;
    }
    blk->next = freeList;
    freeList = head;
    head = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSGFxShaderFXTarget

// @f4 0x1420f44a0
namespace ns_BSTObjectArena_Reserve_BSGFxShaderFXTarget {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x280];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_BSGFxShaderFXTarget(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x280) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x288);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x14;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BSGFxShaderFXTarget

// @f4 0x1420f4550
namespace ns_BSTEventSource_ApplyColorUpdateEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_ApplyColorUpdateEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_ApplyColorUpdateEvent_UnregisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_ApplyColorUpdateEvent(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_ApplyColorUpdateEvent_UnregisterSink

// @f4 0x1420f4720
namespace ns_BSTObjectArena_begin_BSGFxShaderFXTarget {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary280(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x280) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x280);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_begin_BSGFxShaderFXTarget

// @f4 0x142b15270
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BSGFxShaderFXTarget {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BSGFxShaderFXTarget
