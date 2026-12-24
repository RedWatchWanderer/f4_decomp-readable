// Functions of Scaleform/gfx/GFx_FontResource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <Windows.h>
#include <string.h>

// @f4 0x142306190
namespace ns_Scaleform_HashNode_ctor_GFx_FontResource {
uint64_t Scaleform_GFx_Resource_AddRef(uint64_t);

uint64_t Scaleform_HashNode_ctor_GFx_FontResource(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value5;
    if (value3 != 0) {
        return arg1;
    }
    if (value5 == 0) {
        return arg1;
    }
    Scaleform_GFx_Resource_AddRef(value5);
    return arg1;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_FontResource

// @f4 0x1423061d0
namespace ns_Scaleform_HashNode_ctor_GFx_FontResource_2 {
uint64_t Scaleform_GFx_Resource_AddRef(uint64_t, uint32_t, uint32_t);

uint64_t Scaleform_HashNode_ctor_GFx_FontResource_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1);
    *reinterpret_cast<uint32_t*>(arg1) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value7;
    if (value5 != 0) {
        return arg1;
    }
    if (value7 == 0) {
        return arg1;
    }
    Scaleform_GFx_Resource_AddRef(value7, value5, value2);
    return arg1;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_FontResource_2

// @f4 0x1423062c0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_FontResource {
uint64_t Scaleform_GFx_Resource_AddRef(uint64_t);

uint64_t Scaleform_HashsetCachedNodeEntry_ctor_GFx_FontResource(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg3;
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value6;
    if (value4 != 0) {
        return arg1;
    }
    if (value6 == 0) {
        return arg1;
    }
    Scaleform_GFx_Resource_AddRef(value6);
    return arg1;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_FontResource

// @f4 0x142306300
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_FontResource_2 {
uint64_t Scaleform_GFx_Resource_AddRef(uint64_t, uint32_t, uint32_t);

uint64_t Scaleform_HashsetCachedNodeEntry_ctor_GFx_FontResource_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg3;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value6;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value8;
    if (value6 != 0) {
        return arg1;
    }
    if (value8 == 0) {
        return arg1;
    }
    Scaleform_GFx_Resource_AddRef(value8, value6, value3);
    return arg1;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_FontResource_2

// @f4 0x142306340
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_FontResource_3 {
uint64_t Scaleform_GFx_Resource_AddRef(uint64_t);

uint64_t Scaleform_HashsetCachedNodeEntry_ctor_GFx_FontResource_3(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value7;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value9;
    if (value7 != 0) {
        return arg1;
    }
    if (value9 == 0) {
        return arg1;
    }
    Scaleform_GFx_Resource_AddRef(value9);
    return arg1;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_FontResource_3

// @f4 0x142306420
namespace ns_Scaleform_Ptr_Scaleform_GFx_ShapeDataBase_ctor_Scaleform_Ptr_Scaleform_GFx_ShapeDataBase {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_ShapeDataBase_ctor_Scaleform_Ptr_Scaleform_GFx_ShapeDataBase(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ShapeDataBase_ctor_Scaleform_Ptr_Scaleform_GFx_ShapeDataBase

// @f4 0x142306540
namespace ns_Scaleform_GFx_ResourcePtr_Scaleform_GFx_ImageResource_ctor_Scaleform_GFx_ResourcePtr_Scaleform_GFx_ImageResource {
uint64_t Scaleform_GFx_Resource_AddRef(uint64_t);

uint64_t Scaleform_GFx_ResourcePtr_Scaleform_GFx_ImageResource_ctor_Scaleform_GFx_ResourcePtr_Scaleform_GFx_ImageResource(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    if (value1 != 0) {
        return arg1;
    }
    if (value3 == 0) {
        return arg1;
    }
    Scaleform_GFx_Resource_AddRef(value3);
    return arg1;
}
}   // namespace ns_Scaleform_GFx_ResourcePtr_Scaleform_GFx_ImageResource_ctor_Scaleform_GFx_ResourcePtr_Scaleform_GFx_ImageResource

// @f4 0x142306570
namespace ns_Scaleform_GFx_ResourcePtr_Scaleform_GFx_ImageResource_ctor_Scaleform_GFx_ImageResource {
uint64_t Scaleform_GFx_Resource_AddRef(uint64_t);

uint64_t Scaleform_GFx_ResourcePtr_Scaleform_GFx_ImageResource_ctor_Scaleform_GFx_ImageResource(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    if (arg2 == 0) {
        return arg1;
    }
    Scaleform_GFx_Resource_AddRef(arg2);
    return arg1;
}
}   // namespace ns_Scaleform_GFx_ResourcePtr_Scaleform_GFx_ImageResource_ctor_Scaleform_GFx_ImageResource

// @f4 0x1423067d0
namespace ns_Scaleform_GFx_FontData_ctor_void {
extern void* Scaleform_Render_Font_vftable;
extern void* Scaleform_GFx_FontData_vftable;

namespace Scaleform {

// src: PC_PDB_2019 Scaleform::RefCountImplCore
class RefCountImplCore {
public:
    RefCountImplCore() { WriteNoFence(&RefCount, 1); }
    virtual ~RefCountImplCore() {}

    long RefCount;
};

namespace Render {

// src: PC_PDB_2019 Scaleform::Render::Font
class Font {
public:
    Font() : Ascent(0), Descent(0), Leading(0), Flags(0), LowerCaseTop(0), UpperCaseTop(0)
    {
        *reinterpret_cast<void**>(this) = &Scaleform_Render_Font_vftable;
        ReadPointerNoFence(&hRef.pManager);
        WritePointerNoFence(&hRef.pManager, 0);
        ReadPointerNoFence(&hRef.pManager);
        hRef.pData = 0;
    }

    RefCountImplCore RefCountBase;
    float Ascent;
    float Descent;
    float Leading;
    unsigned Flags;
    short LowerCaseTop;
    short UpperCaseTop;
    struct {
        void* pManager;
        void* pData;
    } hRef;
};

}

// src: symbol map
template <class T>
class Ptr {
public:
    Ptr() : pObject(0) {}

    T* pObject;
};

// src: symbol map
template <class T>
class ArrayLH {
public:
    ArrayLH() : Data(0), Size(0), Capacity(0) {}

    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

// src: symbol map
template <class T>
class HashLH {
public:
    HashLH() : pTable(0) {}

    T* pTable;
};

namespace GFx {

// Installs the table of the finished font data object before its own members are built.
class FontDataTable : public Render::Font {
public:
    FontDataTable() { *reinterpret_cast<void**>(this) = &Scaleform_GFx_FontData_vftable; }
};

// src: PC_PDB_2019 Scaleform::GFx::FontData
class FontData : public FontDataTable {
public:
    FontData();

    char* Name;
    Ptr<void> pTGData;
    ArrayLH<void*> Glyphs;
    HashLH<void> CodeTable;
    ArrayLH<int> AdvanceTable;
    HashLH<float> KerningPairs;
};

// src: PC_PDB_2019 0x1423067d0
FontData::FontData() : Name(0)
{
}

}
}
}   // namespace ns_Scaleform_GFx_FontData_ctor_void

// @f4 0x142306850
namespace ns_Scaleform_GFx_FontDataBound_ctor {
// src: PC_PDB_2019 0x142306850
// Scaleform::GFx::FontDataBound::FontDataBound(Render::Font* pfont, ResourceBinding* pbinding)
// (Scaleform/GFx/GFx_FontResource.cpp): a font bound to a resource binding; it copies the font's metrics,
// keeps the font, and makes its own copy of the font's texture glyph data whose textures it binds.

extern const void* const Scaleform_Render_Font_vftable[];   // Scaleform::Render::Font vtable
extern const void* const Scaleform_GFx_FontDataBound_vftable[];   // Scaleform::GFx::FontDataBound vtable
extern const void* const Scaleform_GFx_TextureGlyphBinder_vftable[];   // Scaleform::GFx::TextureGlyphBinder vtable

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // src: Scaleform SDK (AllocInfo)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap; the overloaded virtuals sit in reverse order in the vtable)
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
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info);
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

    // src: Scaleform SDK (Memory)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
        }
    };

    // src: Scaleform SDK (MemAddressPtr: the address whose heap SF_HEAP_AUTO_NEW allocates from)
    struct MemAddressStub;
    typedef MemAddressStub* MemAddressPtr;

    // src: Scaleform SDK (NewOverrideBase<Stat>, reduced to its auto-heap operator new)
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void* operator new(size_t size, MemAddressPtr addr) { return Memory::AllocAutoHeap(addr, size, AllocInfo(Stat)); }
        void operator delete(void* p, MemAddressPtr addr);
    };

    // src: Scaleform SDK (AtomicPtr: a volatile pointer)
    template <class T>
    class AtomicPtr
    {
    public:
        AtomicPtr() { Store_Release(0); }

        // Reads the previous value, stores the new one, then reads it back.
        void Store_Release(T* val)
        {
            T* old = Value;
            Value = val;
        }

        T* volatile Value;
    };

    // src: Scaleform SDK (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    // src: PC_PDB_2019 (RefCountVImpl: thread-safe count)
    class __declspec(novtable) RefCountVImpl : public RefCountImplCore
    {
    public:
        // The vtable of the class being built is in place before its members are set.
        RefCountVImpl(const void* const* pvtable) { *reinterpret_cast<const void* const**>(this) = pvtable; }

        void AddRef();
        void Release();
    };

    // src: PC_PDB_2019 (RefCountNTSImpl: count without thread safety)
    class RefCountNTSImpl : public RefCountImplCore
    {
    public:
        void AddRef() const;
        void Release() const;
    };

    // src: Scaleform SDK (Ptr<C>)
    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        // Takes over a new object's reference.
        Ptr<C>& operator=(C& obj)
        {
            if (pObject)
                pObject->Release();
            pObject = &obj;
            return *this;
        }

        C* operator->() const { return pObject; }

        C* pObject;
    };

namespace Render
{
    class FontCacheHandle;

    // src: Scaleform SDK (FontCacheHandleRef)
    class FontCacheHandleRef
    {
    public:
        FontCacheHandleRef() : pCache(0) {}

        AtomicPtr<FontCacheHandle> pFontHandle;   // 00
        void* pCache;                              // 08
    };
}

namespace GFx
{
    class TextureGlyphData;
}

namespace Render
{
    // src: PC_PDB_2019 (Render::TextureGlyph, 64 bytes; its contents are not used here)
    class TextureGlyph
    {
    public:
        UPInt Data[8];
    };
}

namespace Render
{
    // src: PC_PDB_2019 (Render::Font, reduced)
    class __declspec(novtable) Font : public RefCountVImpl, public NewOverrideBase<75>
    {
    public:
        // Copies the metrics of a font; the derived class passes its own vtable.
        Font(const Font& font, const void* const* pvtable)
            : RefCountVImpl(Scaleform_Render_Font_vftable), Ascent(font.Ascent), Descent(font.Descent), Leading(font.Leading), Flags(font.Flags),
              LowerCaseTop(font.LowerCaseTop), UpperCaseTop(font.UpperCaseTop)
        {
            *reinterpret_cast<const void* const**>(this) = pvtable;
        }

        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual GFx::TextureGlyphData* GetTextureGlyphData() const;

        float Ascent;                 // 10
        float Descent;                // 14
        float Leading;                // 18
        unsigned Flags;               // 1c
        short LowerCaseTop;           // 20
        short UpperCaseTop;           // 22
        FontCacheHandleRef hRef;      // 28
    };
}

namespace GFx
{
    class ResourceBinding;


    // src: PC_PDB_2019 (TextureGlyphData, reduced)
    class TextureGlyphData : public RefCountNTSImpl, public NewOverrideBase<0x105>
    {
    public:
        // src: Scaleform SDK (TextureGlyphVisitor)
        class __declspec(novtable) TextureGlyphVisitor
        {
        public:
            virtual ~TextureGlyphVisitor() {}
            virtual void Visit(unsigned index, Render::TextureGlyph* pglyph) = 0;
        };

        TextureGlyphData(const TextureGlyphData& data);

        void VisitTextureGlyphs(TextureGlyphVisitor* pvisitor)
        {
            UPInt count = TextureGlyphCount;
            for (UPInt i = 0; i < count; i++)
                pvisitor->Visit((unsigned)i, &pTextureGlyphs[i]);
        }

        UPInt Unk10;                      // 10
        UPInt Unk18;                      // 18
        Render::TextureGlyph* pTextureGlyphs;   // 20
        UPInt TextureGlyphCount;                // 28
        UPInt TextureGlyphCapacity;             // 30
        void* pImageHash;                       // 38
        void* pPackTextureConfig;               // 40
    };

    // src: PC_PDB_2019 (FontDataBound)
    class __declspec(novtable) FontDataBound : public Render::Font
    {
    public:
        FontDataBound(Render::Font* pfont, ResourceBinding* pbinding) throw();

        Ptr<Render::Font> pFont;            // 38
        Ptr<TextureGlyphData> pTGData;      // 40
    };

    // src: PC_PDB_2019 (TextureGlyphBinder: binds the image resources of each texture glyph)
    class __declspec(novtable) TextureGlyphBinder : public TextureGlyphData::TextureGlyphVisitor
    {
    public:
        TextureGlyphBinder(ResourceBinding* pbinding) : pBinding(pbinding)
        {
            *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_TextureGlyphBinder_vftable;
        }
        virtual void Visit(unsigned index, Render::TextureGlyph* pglyph);

        ResourceBinding* pBinding;   // 08
    };

    FontDataBound::FontDataBound(Render::Font* pfont, ResourceBinding* pbinding) throw()
        : Render::Font(*pfont, Scaleform_GFx_FontDataBound_vftable), pFont(pfont)
    {
        TextureGlyphData* ptgd = pfont->GetTextureGlyphData();
        pTGData = *new ((MemAddressPtr)this) TextureGlyphData(*ptgd);

        TextureGlyphBinder binder(pbinding);
        pTGData->VisitTextureGlyphs(&binder);
    }
}
}
}   // namespace ns_Scaleform_GFx_FontDataBound_ctor

// @f4 0x142306990
namespace ns_Scaleform_GFx_FontDataCompactedGfx_ctor {
struct FontDataCompactedGfx
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* volatile m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    uint8_t pad5c[0x4];
    void* volatile m60; // +0x60
    uint8_t pad68[0x10];
    void* m78; // +0x78
    void* m80; // +0x80
    void* m88; // +0x88
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_Render_Font_vftable[];
extern unsigned char Scaleform_GFx_CompactedFont_vftable_2[];
extern unsigned char Scaleform_GFx_FontDataCompactedGfx_vftable[];

FontDataCompactedGfx* Scaleform_GFx_FontDataCompactedGfx_ctor(FontDataCompactedGfx* apThis)
{
    apThis->m0 = Scaleform_RefCountImplCore_vftable;
    void* fontData = Scaleform_GFx_CompactedFont_vftable_2;
    (&apThis->m8)[0] = 1;
    apThis->m10 = 0;
    apThis->m18 = 0;
    apThis->m20 = 0;
    apThis->m0 = Scaleform_Render_Font_vftable;
    apThis->m28;
    apThis->m28 = 0;
    apThis->m28;
    apThis->m30 = 0;
    apThis->m0 = Scaleform_GFx_FontDataCompactedGfx_vftable;
    (&apThis->m38)[0] = 0;
    (&apThis->m40)[0] = 0;
    (&apThis->m48)[0] = 0;
    apThis->m58 = 1;
    apThis->m50 = fontData;
    (&apThis->m60)[0] = &apThis->m38;
    apThis->m78 = 0;
    apThis->m80 = 0;
    apThis->m88 = 0;
    return apThis;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedGfx_ctor

// @f4 0x142306a10
namespace ns_Scaleform_GFx_FontDataCompactedSwf_ctor {
typedef unsigned __int64 Scaleform_UPInt;

// strcpy_s (the game calls it through this unnamed CRT thunk)
extern "C" int strcpy_s_2(char* dest, Scaleform_UPInt size, const char* src);

// Scaleform::Render::Font vftable
extern const void* const Scaleform_Render_Font_vftable[];
// Scaleform::GFx::FontDataCompactedSwf vftable
extern const void* const Scaleform_GFx_FontDataCompactedSwf_vftable[];
// Scaleform::GFx::CompactedFont<ArrayPagedLH_POD<UByte,12,256,261> > vftable
extern const void* const Scaleform_GFx_CompactedFont_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    class RefCountNTSImplCore
    {
    public:
        RefCountNTSImplCore() : RefCount(1) {}
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        RefCountNTSImpl() {}
    };

    template <class C, int StatType>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatType>
    {
    public:
        RefCountBaseNTS() {}
    };

    template <class T, int PageSh, int PtrPoolInc, int SID>
    class ArrayPagedLH_POD
    {
    public:
        ArrayPagedLH_POD() : Size(0), NumPages(0), MaxPages(0), Pages(0) {}
        // stand-in: an empty copy, so the FontDataCompactedSwf ctor can store its vftable before Container
        ArrayPagedLH_POD(const ArrayPagedLH_POD&) : Size(0), NumPages(0), MaxPages(0), Pages(0) {}

        void* unk00;
        UPInt Size;
        UPInt NumPages;
        UPInt MaxPages;
        T** Pages;
    };

    template <class T, int SID>
    class ArrayUnsafePOD
    {
    public:
        ArrayUnsafePOD() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class K, class V>
    class HashLH
    {
    public:
        HashLH() : pTable(0) {}

        void* pTable;
    };

    namespace Render
    {
        class FontCacheHandle;

        template <class T>
        class AtomicValueBase
        {
        public:
            AtomicValueBase() {}
            volatile T Value;
        };

        template <class T>
        class AtomicPtrE : public AtomicValueBase<T*>
        {
        public:
            AtomicPtrE() { this->Value = 0; }
        };

        class FontCacheHandleRef
        {
        public:
            FontCacheHandleRef() : pFont(0) {}

            AtomicPtrE<FontCacheHandle> pFontHandle;
            void* pFont;
        };

        // The game's Render::Font vftable (Scaleform_Render_Font_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) Font : public RefCountBase<Font, 75>
        {
        public:
            Font(unsigned fontFlags = 0)
                : Ascent(0), Descent(0), Leading(0), Flags(fontFlags), LowerCaseTop(0), UpperCaseTop((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_Font_vftable, (short)0))
            {
            }

            float Ascent;
            float Descent;
            float Leading;
            unsigned int Flags;
            short LowerCaseTop;
            short UpperCaseTop;
            FontCacheHandleRef hRef;
        };
    }

    namespace GFx
    {
        template <class ContainerType>
        class PathDataDecoder
        {
        public:
            PathDataDecoder(const ContainerType& data) : Data(&data) {}

            const ContainerType* Data;
        };

        // The game's CompactedFont vftable (Scaleform_GFx_CompactedFont_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        template <class ContainerType>
        class __declspec(novtable) CompactedFont : public RefCountBaseNTS<CompactedFont<ContainerType>, 261>
        {
        public:
            CompactedFont(const ContainerType& fontData) : Decoder((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_CompactedFont_vftable, fontData)) {}

            const PathDataDecoder<ContainerType> Decoder;
            unsigned NumGlyphs;
            unsigned GlyphInfoTablePos;
            unsigned KerningTableSize;
            unsigned KerningTablePos;
            ArrayUnsafePOD<char, 2> Name;
            unsigned Flags;
            unsigned NominalSize;
            float Ascent;
            float Descent;
            float Leading;
        };

        // The game's FontDataCompactedSwf vftable (Scaleform_GFx_FontDataCompactedSwf_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) FontDataCompactedSwf : public Render::Font
        {
        public:
            typedef ArrayPagedLH_POD<unsigned char, 12, 256, 261> ContainerType;

            FontDataCompactedSwf();

            ContainerType Container;
            CompactedFont<ContainerType> CompactedFontValue;
            unsigned NumGlyphs;
        };

        // src: PC_PDB_2019 0x142306a10
        FontDataCompactedSwf::FontDataCompactedSwf()
            : Container((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_FontDataCompactedSwf_vftable, ContainerType())), CompactedFontValue(Container), NumGlyphs(0)
        {
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedSwf_ctor

// @f4 0x142306aa0
namespace ns_Scaleform_GFx_FontResource_ctor_Scaleform_Render_Font_Scaleform_GFx_ResourceKey {
// Scaleform::GFx::Resource vftable
extern const void* const Scaleform_GFx_Resource_vftable[];
// Scaleform::GFx::FontResource vftable
extern const void* const Scaleform_GFx_FontResource_vftable[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        AtomicValueBase(T v) : Value(v) {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
        AtomicInt& operator=(T v)
        {
            this->Value = v;
            return *this;
        }
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    namespace Render
    {
        class Font : public RefCountVImpl
        {
        };
    }

    namespace GFx
    {
        class ResourceLib;

        class ResourceKey
        {
        public:
            ResourceKey();
            ResourceKey& operator=(const ResourceKey& src);

            void* pKeyInterface;
            void* hKeyData;
        };

        // Stand-in without virtuals: the game's Resource vftable (Scaleform_GFx_Resource_vftable) has no
        // symbol-map name, so the ctor stores it by hand.
        class Resource
        {
        public:
            enum ResourceUse
            {
                Use_None = 0
            };

            Resource() : vfptr(Scaleform_GFx_Resource_vftable)
            {
                RefCount.Value = 1;
                pLib = 0;
            }

            const void* const* vfptr;
            AtomicInt<int> RefCount;
            ResourceLib* pLib;
        };

        class ResourceBinding;

        class FontResource : public Resource
        {
        public:
            FontResource(Render::Font* pfont, const ResourceKey& key);

            Ptr<Render::Font> pFont;
            ResourceBinding* pBinding;
            ResourceKey FontKey;
            short LowerCaseTop;
            short UpperCaseTop;
        };

        // src: PC_PDB_2019 0x142306aa0
        FontResource::FontResource(Render::Font* pfont, const ResourceKey& key) : pFont((vfptr = Scaleform_GFx_FontResource_vftable, (Render::Font*)0)), pBinding(0)
        {
            pFont = pfont;
            FontKey = key;
            LowerCaseTop = 0;
            UpperCaseTop = 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontResource_ctor_Scaleform_Render_Font_Scaleform_GFx_ResourceKey

// @f4 0x142306b50
namespace ns_Scaleform_GFx_FontResource_ctor_Scaleform_Render_Font_Scaleform_GFx_ResourceBinding {
// Scaleform::GFx::Resource vftable
extern const void* const Scaleform_GFx_Resource_vftable[];
// Scaleform::GFx::FontResource vftable
extern const void* const Scaleform_GFx_FontResource_vftable[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        AtomicValueBase(T v) : Value(v) {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
        AtomicInt& operator=(T v)
        {
            this->Value = v;
            return *this;
        }
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    namespace Render
    {
        class Font : public RefCountVImpl
        {
        };
    }

    namespace GFx
    {
        class ResourceLib;

        class ResourceKey
        {
        public:
            ResourceKey();
            ResourceKey& operator=(const ResourceKey& src);

            void* pKeyInterface;
            void* hKeyData;
        };

        // Stand-in without virtuals: the game's Resource vftable (Scaleform_GFx_Resource_vftable) has no
        // symbol-map name, so the ctor stores it by hand.
        class Resource
        {
        public:
            enum ResourceUse
            {
                Use_None = 0
            };

            Resource() : vfptr(Scaleform_GFx_Resource_vftable)
            {
                RefCount.Value = 1;
                pLib = 0;
            }

            const void* const* vfptr;
            AtomicInt<int> RefCount;
            ResourceLib* pLib;
        };

        class ResourceBinding;

        class FontResource : public Resource
        {
        public:
            FontResource(Render::Font* pfont, ResourceBinding* pbinding);

            Ptr<Render::Font> pFont;
            ResourceBinding* pBinding;
            ResourceKey FontKey;
            short LowerCaseTop;
            short UpperCaseTop;
        };

        // src: PC_PDB_2019 0x142306b50
        FontResource::FontResource(Render::Font* pfont, ResourceBinding* pbinding) : pFont((vfptr = Scaleform_GFx_FontResource_vftable, (Render::Font*)0)), pBinding(pbinding)
        {
            pFont = pfont;

            LowerCaseTop = 0;
            UpperCaseTop = 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontResource_ctor_Scaleform_Render_Font_Scaleform_GFx_ResourceBinding

// @f4 0x142306fc0
namespace ns_Scaleform_ArrayBase_dtor_GFx_FontResource {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_GFx_FontResource
