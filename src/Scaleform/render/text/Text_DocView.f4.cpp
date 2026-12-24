// Functions of Scaleform/render/text/Text_DocView in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stddef.h>

// @f4 0x1422817b0
namespace ns_Scaleform_HashSetBase_add_Text_DocView {
extern void Scaleform_RefCountImpl_AddRef(void* p);
extern void Scaleform_RefCountImpl_Release(void* p);

struct Ptr {
    void* pObject;
    __forceinline Ptr() {}
    __forceinline Ptr(const Ptr& o) {
        if (o.pObject) { Scaleform_RefCountImpl_AddRef(o.pObject); }
        pObject = o.pObject;
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) { Scaleform_RefCountImpl_AddRef(o.pObject); }
        if (pObject) { Scaleform_RefCountImpl_Release(pObject); }
        pObject = o.pObject;
        return *this;
    }
};

struct NodeRef {
    const void* const* pFirst;
    const Ptr* pSecond;
};

struct HashNode {
    const void* First;
    Ptr Second;
    __forceinline HashNode(const HashNode& o) : First(o.First), Second(o.Second) {}
    __forceinline HashNode(const NodeRef& o) : First(*o.pFirst), Second(*o.pSecond) {}
    __forceinline HashNode& operator=(const HashNode& o) {
        First = o.First;
        Second = o.Second;
        return *this;
    }
    __forceinline HashNode& operator=(const NodeRef& o) {
        First = *o.pFirst;
        Second = *o.pSecond;
        return *this;
    }
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;

    __forceinline Entry(const Entry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template<class K>
    __forceinline Entry(const K& k, intptr_t next) : NextInChain(next), Value(k) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase {
    TableType* pTable;

    __forceinline Entry& E(uintptr_t index) {
        return *(((Entry*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, const HashNode& key, uintptr_t hashValue);
};

extern void Scaleform_HashSetBase_CheckExpand_Text_DocView(HashSetBase* self, void* pmemAddr);

// src: PC_PDB_2019 0x1422817b0
void HashSetBase::add(void* pmemAddr, const HashNode& key, uintptr_t hashValue) {
    Scaleform_HashSetBase_CheckExpand_Text_DocView(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) Entry(key, -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry* blankEntry = &E((uintptr_t)blankIndex);
        if ((((uintptr_t)naturalEntry->Value.First) & pTable->SizeMask) == (uintptr_t)index) {
            new (blankEntry) Entry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)(((uintptr_t)naturalEntry->Value.First) & pTable->SizeMask);
            for (;;) {
                Entry* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_add_Text_DocView

// @f4 0x142281960
namespace ns_Scaleform_HashSetBase_add_Text_DocView_2 {
extern void Scaleform_RefCountImpl_AddRef(void* p);
extern void Scaleform_RefCountImpl_Release(void* p);

struct Ptr {
    void* pObject;
    __forceinline Ptr() {}
    __forceinline Ptr(const Ptr& o) {
        if (o.pObject) { Scaleform_RefCountImpl_AddRef(o.pObject); }
        pObject = o.pObject;
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) { Scaleform_RefCountImpl_AddRef(o.pObject); }
        if (pObject) { Scaleform_RefCountImpl_Release(pObject); }
        pObject = o.pObject;
        return *this;
    }
};

struct NodeRef {
    const void* const* pFirst;
    const Ptr* pSecond;
};

struct HashNode {
    const void* First;
    Ptr Second;
    __forceinline HashNode(const HashNode& o) : First(o.First), Second(o.Second) {}
    __forceinline HashNode(const NodeRef& o) : First(*o.pFirst), Second(*o.pSecond) {}
    __forceinline HashNode& operator=(const HashNode& o) {
        First = o.First;
        Second = o.Second;
        return *this;
    }
    __forceinline HashNode& operator=(const NodeRef& o) {
        First = *o.pFirst;
        Second = *o.pSecond;
        return *this;
    }
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;

    __forceinline Entry(const Entry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template<class K>
    __forceinline Entry(const K& k, intptr_t next) : NextInChain(next), Value(k) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase {
    TableType* pTable;

    __forceinline Entry& E(uintptr_t index) {
        return *(((Entry*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, const NodeRef& key, uintptr_t hashValue);
};

extern void Scaleform_HashSetBase_setRawCapacity_Text_DocView(HashSetBase* self, void* pmemAddr, uintptr_t newSize);

// src: PC_PDB_2019 0x142281960
void HashSetBase::add(void* pmemAddr, const NodeRef& key, uintptr_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_Text_DocView(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_Text_DocView(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) Entry(key, -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry* blankEntry = &E((uintptr_t)blankIndex);
        if ((((uintptr_t)naturalEntry->Value.First) & pTable->SizeMask) == (uintptr_t)index) {
            new (blankEntry) Entry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)(((uintptr_t)naturalEntry->Value.First) & pTable->SizeMask);
            for (;;) {
                Entry* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_add_Text_DocView_2

// @f4 0x142281f10
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_Text_DocView_ctor {
#define SF_NOVTABLE __declspec(novtable)

// Render::Text::DocView vftable
extern const void* const Scaleform_Render_Text_DocView_vftable[];
// Render::Text::TextFilter vftable
extern const void* const Scaleform_Render_Text_TextFilter_vftable[];
// Render::Text::DocView::DocumentText vftable
extern const void* const Scaleform_Render_Text_DocView_DocumentText_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned char UByte;
    typedef unsigned short UInt16;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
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
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo& info);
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
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
        explicit RefCountImpl(const void* const* vt) : RefCountImplCore(vt) {}
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    class SF_NOVTABLE RefCountNTSImplCore
    {
    public:
        RefCountNTSImplCore() : RefCount(1) {}
        explicit RefCountNTSImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountNTSImplCore();

        int RefCount;
    };

    class SF_NOVTABLE RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        RefCountNTSImpl() {}
        explicit RefCountNTSImpl(const void* const* vt) : RefCountNTSImplCore(vt) {}
        void Release() const;
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountImpl, StatType>(vt) {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatType>
    {
    public:
        RefCountBaseNTS() {}
        explicit RefCountBaseNTS(const void* const* vt) : RefCountBaseStatImpl<RefCountNTSImpl, StatType>(vt) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }

        C* pObject;
    };

    class Log : public RefCountVImpl
    {
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point(T x0, T y0) : x(x0), y(y0) {}

            T x, y;
        };

        template <class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            T Width, Height;
        };

        template <class T>
        class __declspec(align(16)) RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
            void SetRect(T l, T t, const Size<T>& sz) { this->x1 = l; this->y1 = t; this->x2 = l + sz.Width; this->y2 = t + sz.Height; }
        };

        class Color
        {
        public:
            struct Rgb32
            {
                UByte Blue, Green, Red, Alpha;
            };

            Color() {}
            void SetRGBA(UByte r, UByte g, UByte b, UByte a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        struct BlurFilterParams
        {
            BlurFilterParams() : Mode(0), Passes(1), BlurX(100.0f), BlurY(100.0f), Offset(0.0f, 0.0f), Strength(1.0f)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned Mode;
            unsigned Passes;
            float BlurX, BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        namespace Text
        {
            class Allocator;
            class FontManagerBase : public RefCountVImpl
            {
            };
            class EditorKitBase;

            struct SF_NOVTABLE TextFilter : public RefCountBaseNTS<TextFilter, 74>
            {
                __forceinline TextFilter() : RefCountBaseNTS<TextFilter, 74>(Scaleform_Render_Text_TextFilter_vftable)
                {
                    SetDefaultShadow();
                }

                void SetDefaultShadow();

                float BlurX, BlurY, BlurStrength;
                BlurFilterParams ShadowParams;
                unsigned ShadowFlags;
                float ShadowAngle, ShadowDistance;
                UByte ShadowAlpha;
            };

            class __declspec(align(16)) LineBuffer
            {
            public:
                LineBuffer();

                char Data[96];
            };

            template <class T>
            class CachedPrimValue
            {
            public:
                CachedPrimValue() : FormatCounter(0) {}

                T Value;
                UInt16 FormatCounter;
            };

            class SF_NOVTABLE StyledText : public RefCountBaseNTS<StyledText, 74>
            {
            public:
                StyledText(Allocator* pallocator);

                char Data[56];
            };

            class SF_NOVTABLE DocView : public RefCountBase<DocView, 74>
            {
            public:
                class SF_NOVTABLE DocumentText : public StyledText
                {
                public:
                    DocumentText(DocView* pdocument, Allocator* pallocator) : StyledText(pallocator), pDocument(pdocument)
                    {
                        *reinterpret_cast<const void* const**>(this) = Scaleform_Render_Text_DocView_DocumentText_vftable;
                    }

                    static void* operator new(UPInt size, const void* paddr) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(paddr, size, AllocInfo(74)); }
                    static void operator delete(void* p, const void* paddr);

                    DocView* pDocument;
                };
                class DocumentListener;
                struct HighlightDescLoc;
                class ImageSubstitutor;

                DocView(Allocator* pallocator, FontManagerBase* pfontMgr, Log* plog);

                Ptr<DocumentText> pDocument;
                Ptr<FontManagerBase> pFontManager;
                Ptr<DocumentListener> pDocumentListener;
                HighlightDescLoc* pHighlight;
                ImageSubstitutor* pImageSubstitutor;
                UPInt BeginSelection;
                UPInt EndSelection;
                LineBuffer mLineBuffer;
                Rect<float> ViewRect;
                unsigned TextWidth;
                unsigned TextHeight;
                unsigned MaxLength;
                CachedPrimValue<unsigned> MaxVScroll;
                Ptr<EditorKitBase> pEditorKit;
                TextFilter Filter;
                Ptr<Log> pLog;
                unsigned long BorderColor;
                unsigned long BackgroundColor;
                UInt16 FormatCounter;
                UInt16 FontScaleFactor;
                float Outline;
                UByte Flags;
                UByte AlignProps;
                UByte FlagsEx;
                UByte RTFlags;
            };

            // src: PC_PDB_2019 0x142281f10
            DocView::DocView(Allocator* pallocator, FontManagerBase* pfontMgr, Log* plog)
                : RefCountBase<DocView, 74>(Scaleform_Render_Text_DocView_vftable), pFontManager(pfontMgr), pHighlight(0), pLog(plog), BorderColor(0), BackgroundColor(0)
            {
                pDocument = *new (this) DocumentText(this, pallocator);
                AlignProps &= 0xC0;
                FlagsEx = 0;
                RTFlags = 0;
                Flags = 0;
                FormatCounter = 1;
                FontScaleFactor = 20;
                Outline = 0;
                BeginSelection = EndSelection = ~UPInt(0);
                ViewRect.SetRect(0, 0, Size<float>(0, 0));
                RTFlags &= ~4;
                Flags |= 0x80;
                pImageSubstitutor = 0;
                MaxLength = 0;
                Filter.SetDefaultShadow();
                TextWidth = 0;
                TextHeight = 0;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_DocView_ctor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142283580
namespace ns_Scaleform_Render_Text_GFxLineCursor_operator_mul {
// src: PC_PDB_2019 0x142283580 (function name)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual slot at +0x60 is the heap's free; every slot is named by its vtable offset)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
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
        virtual void* unknown058(void* p, size_t newSize) = 0;
        virtual void unknown060(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (struct template NewOverrideBase: the class operator delete frees through the global heap)
    template <int StatId>
    struct NewOverrideBase
    {
        static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->unknown060(p); }
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; the assignment from a reference takes no new reference)
    // The library declares its Ptr members forced inline (its inline macro); the assignment is written with the plain MSVC keyword here.
    template <class T>
    class Ptr
    {
    public:
        __forceinline Ptr& operator=(const T& src)
        {
            if (pObject)
                pObject->Release();
            pObject = const_cast<T*>(&src);
            return *this;
        }

        operator T*() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            class TextFormat;

            // src: PDB 1.10.155 (class Allocator: AllocateTextFormat stays in the library)
            class Allocator
            {
            public:
                TextFormat* AllocateTextFormat(const TextFormat& srcfmt);
            };

            // src: PDB 1.10.155 (class TextFormat: size 0x50; the allocator and the reference count lead, the rest is a gap named by offset)
            class TextFormat : public NewOverrideBase<74>
            {
            public:
                ~TextFormat();
                TextFormat Merge(const TextFormat& fmt) const;

                void Release() { if (--RefCount == 0) delete this; }

                Allocator* pAllocator;
                unsigned RefCount;
                size_t unknown010;
                size_t unknown018;
                size_t unknown020;
                size_t unknown028;
                size_t unknown030;
                size_t unknown038;
                size_t unknown040;
                size_t unknown048;
            };

            // src: PDB 1.10.155 (class CompositionStringBase: the slots used here carry the library's names, the destructor leads)
            class CompositionStringBase
            {
            public:
                virtual ~CompositionStringBase();
                virtual size_t GetPosition() const = 0;
                virtual size_t GetLength() const = 0;
                virtual const wchar_t* GetText() const = 0;
                virtual TextFormat* GetTextFormat(size_t pos) = 0;
                virtual Allocator* GetAllocator() const = 0;

                unsigned RefCount;
            };

            class Paragraph
            {
            public:
                // src: PDB 1.10.155 (struct CharacterInfo: size 0x18; the copy assignment stays in the library)
                struct CharacterInfo
                {
                    CharacterInfo& operator=(const CharacterInfo& src);

                    Ptr<TextFormat> pFormat;
                    size_t Index;
                    wchar_t Character;
                };

                // src: PDB 1.10.155 (class CharactersIterator: size 0x40, only the dereference is used)
                class CharactersIterator
                {
                public:
                    CharacterInfo& operator*();
                    CharacterInfo* operator->() { return &(**this); }

                    unsigned char unknown000[0x40];
                };

                size_t GetStartIndex() const { return StartIndex; }

                unsigned char unknown000[0x38];
                size_t StartIndex;
            };

            // src: PDB 1.10.155 (class RightToLeftIterator: size 0x48, only the dereference is used)
            class RightToLeftIterator
            {
            public:
                Paragraph::CharacterInfo& operator*();

                unsigned char unknown000[0x48];
            };

            // src: PDB 1.10.155 (class DocView: only the flag byte at +0x148)
            class DocView
            {
            public:
                enum DocFlags
                {
                    Flags_PasswordMode = 0x10
                };

                bool IsPasswordMode() const { return (Flags & Flags_PasswordMode) != 0; }

                unsigned char unknown000[0x148];
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (class GFxLineCursor: size 0x160, the members used here; the gaps are named by offset)
            class GFxLineCursor
            {
            public:
                bool IsRightToLeft() const { return RightToLeft; }

                const Paragraph::CharacterInfo& operator*();

                unsigned char unknown000[0x28];
                Ptr<CompositionStringBase> pComposStr;      // +0x28
                unsigned char unknown030[0x10];
                size_t ComposStrCurPos;                     // +0x40
                DocView* pDocView;                          // +0x48
                const Paragraph* pParagraph;                // +0x50
                unsigned char unknown058[0x18];
                Paragraph::CharactersIterator CharIter;     // +0x70
                Paragraph::CharacterInfo CharInfoHolder;    // +0xb0
                unsigned char unknown0c8[0x40];
                RightToLeftIterator RLCharIter;             // +0x108
                bool RightToLeft;                           // +0x150
            };

            const Paragraph::CharacterInfo& GFxLineCursor::operator*()
            {
                CharInfoHolder.Index = CharIter->Index;
                if (pComposStr && pComposStr->GetLength() > 0)
                {
                    size_t curTextPos = CharInfoHolder.Index + pParagraph->GetStartIndex();
                    if (curTextPos >= pComposStr->GetPosition())
                    {
                        if (curTextPos == pComposStr->GetPosition() && ComposStrCurPos < pComposStr->GetLength())
                        {
                            CharInfoHolder.Index = CharIter->Index + ComposStrCurPos;
                            CharInfoHolder.Character = pComposStr->GetText()[ComposStrCurPos];
                            CharInfoHolder.pFormat = *pComposStr->GetAllocator()->AllocateTextFormat(
                                CharIter->pFormat->Merge(*pComposStr->GetTextFormat(ComposStrCurPos)));
                            return CharInfoHolder;
                        }
                        else
                        {
                            CharInfoHolder.Index = CharIter->Index + pComposStr->GetLength();
                        }
                    }
                }

                if (!IsRightToLeft())
                {
                    CharInfoHolder = *CharIter;
                    if (pDocView->IsPasswordMode() && CharInfoHolder.Character != '\0')
                        CharInfoHolder.Character = '*';
                }
                else
                {
                    CharInfoHolder = *RLCharIter;
                    if (pDocView->IsPasswordMode() && CharInfoHolder.Character != '\0')
                        CharInfoHolder.Character = '*';
                }

                return CharInfoHolder;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_GFxLineCursor_operator_mul

// @f4 0x142284400
namespace ns_Scaleform_Render_Text_ParagraphFormatter_CheckWordWrap {
// src: PC_PDB_2019 0x142284400 (function name)
// src: PDB 1.10.155 (class, struct and member names of the stand-in types; layouts)
// Written after the Scaleform GFx 4.3 source (ParagraphFormatter::CheckWordWrap), in our own words.
namespace Scaleform
{
    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (class: only the flags byte the formatter reads)
            class DocView
            {
            public:
                // src: PDB 1.10.155 (enum, the document flags)
                enum
                {
                    Flags_WordWrap = 0x8
                };

                bool IsWordWrap() const { return (Flags & Flags_WordWrap) != 0; }

                unsigned char unknownField000[0x148];
                unsigned char Flags;                            // +0x148
            };

            // src: PDB 1.10.155 (class: the paragraph's start index)
            class Paragraph
            {
            public:
                // src: PDB 1.10.155 (struct)
                struct TextBuffer
                {
                    wchar_t* pText;
                    unsigned __int64 Size;
                    unsigned __int64 Allocated;
                };

                // src: PDB 1.10.155 (struct)
                struct CharacterInfo
                {
                    void* pFormat;                              // +0x0
                    unsigned __int64 Index;                     // +0x8
                    wchar_t Character;                          // +0x10
                };

                unsigned __int64 GetStartIndex() const { return StartIndex; }

                unsigned char unknownField000[0x38];
                unsigned __int64 StartIndex;                    // +0x38
            };

            // src: PDB 1.10.155 (class, the glyph and line records of a text line)
            class LineBuffer
            {
            public:
                // src: PDB 1.10.155 (class: one glyph record, eight bytes)
                class GlyphEntry
                {
                public:
                    // src: PDB 1.10.155 (enum, the record's flag bits)
                    enum
                    {
                        Flags_WordWrapSeparator = 0x0008
                    };

                    void SetWordWrapSeparator() { Flags |= Flags_WordWrapSeparator; }

                    unsigned short Index;
                    unsigned short Advance;
                    unsigned short LenAndFontSize;
                    unsigned short Flags;
                };

                class FormatDataEntry;

                // src: PDB 1.10.155 (class: the cursor that writes glyphs into a line)
                class GlyphInserter
                {
                public:
                    GlyphInserter() {}

                    GlyphInserter(const GlyphInserter& src)
                        : pGlyphs(src.pGlyphs), pNextFormatData(src.pNextFormatData), GlyphIndex(src.GlyphIndex),
                          GlyphsCount(src.GlyphsCount), FormatDataIndex(src.FormatDataIndex)
                    {
                    }

                    void ResetTo(const GlyphInserter& src);

                    GlyphEntry* pGlyphs;                        // +0x0
                    FormatDataEntry* pNextFormatData;           // +0x8
                    unsigned GlyphIndex;                        // +0x10
                    unsigned GlyphsCount;                       // +0x14
                    unsigned FormatDataIndex;                   // +0x18
                };

                // src: PDB 1.10.155 (class: a line record, in the short or the long form)
                class Line
                {
                public:
                    // src: PDB 1.10.155 (enum, the memory-size word's form flag)
                    enum
                    {
                        Shift_Data8 = 31
                    };

                    // src: PDB 1.10.155 (enum, the packed text position)
                    enum
                    {
                        Mask_TextPos = 0xFFFFFFu
                    };

                    bool IsData8() const { return ((MemSize >> Shift_Data8) & 1) != 0; }

                    void SetTextPos(unsigned pos)
                    {
                        if (IsData8())
                            TextPosAndLength = (TextPosAndLength & ~Mask_TextPos) | (pos & Mask_TextPos);
                        else
                            TextPosAndLength = pos;
                    }

                    unsigned long MemSize;                      // +0x0
                    unsigned long ParagraphId;                  // +0x4
                    unsigned long TextPosAndLength;             // +0x8 (the short form's packed field; the long form's text position)
                };
            };

            // src: PDB 1.10.155 (class: the cursor over the characters of a paragraph while it is laid out)
            class GFxLineCursor
            {
            public:
                GFxLineCursor();
                GFxLineCursor& operator=(const GFxLineCursor& src);
                ~GFxLineCursor();
                const Paragraph::CharacterInfo& operator*();

                bool IsFinished() const
                {
                    return !RightToLeft ? (!pCharText || CharTextIndex >= pCharText->Size) : (RLIndex < 0);
                }

                void Reset()
                {
                    pPrevGrec = 0;
                    MaxFontAscent = MaxFontDescent = MaxFontLeading = 0;
                    LastAdvance = 0;
                    LastKerning = LineHasNewLine = false;
                    LineWidthWithoutTrailingSpaces = 0;
                    LineLength = 0;
                    NumOfSpaces = NumOfTrailingSpaces = 0;
                    NumChars = 0;
                    LastCharCode = 0;
                }

                LineBuffer::GlyphEntry* pPrevGrec;              // +0x0
                void* pLastFont;                                // +0x8
                unsigned LastCharCode;                          // +0x10
                unsigned LastGlyphIndex;                        // +0x14
                float LastAdvance;                              // +0x18
                int LastGlyphWidth;                             // +0x1c
                int FirstGlyphWidth;                            // +0x20
                unsigned long LastColor;                        // +0x24
                void* pComposStr;                               // +0x28
                unsigned __int64 ComposStrPosition;             // +0x30
                unsigned __int64 ComposStrLength;               // +0x38
                unsigned __int64 ComposStrCurPos;               // +0x40
                DocView* pDocView;                              // +0x48
                const Paragraph* pParagraph;                    // +0x50
                int LineWidth;                                  // +0x58
                int LineWidthWithoutTrailingSpaces;             // +0x5c
                unsigned LineLength;                            // +0x60
                float MaxFontAscent;                            // +0x64
                float MaxFontDescent;                           // +0x68
                float MaxFontLeading;                           // +0x6c
                Paragraph::CharacterInfo CharIterHolder;        // +0x70 (the character iterator's placeholder)
                const void* pCharRangesA;                       // +0x88
                void* pCharRangesB;                             // +0x90
                unsigned __int64 unknownField098;
                const Paragraph::TextBuffer* pCharText;         // +0xa0
                unsigned __int64 CharTextIndex;                 // +0xa8
                Paragraph::CharacterInfo CharInfoHolder;        // +0xb0
                int Indent;                                     // +0xc8
                int LeftMargin;                                 // +0xcc
                int RightMargin;                                // +0xd0
                LineBuffer::GlyphInserter GlyphIns;             // +0xd8
                unsigned NumOfSpaces;                           // +0xf8
                unsigned NumOfTrailingSpaces;                   // +0xfc
                float FontScaleFactor;                          // +0x100
                const Paragraph* pRLParagraph;                  // +0x108 (the right-to-left iterator)
                const wchar_t* RLParaText;                      // +0x110
                const unsigned* RLIndexMap;                     // +0x118
                const bool* RLMirroredBits;                     // +0x120
                unsigned RLParaLen;                             // +0x128
                int RLIndex;                                    // +0x12c
                unsigned RLVIndex;                              // +0x130
                Paragraph::CharacterInfo RLPlaceHolder;         // +0x138
                bool RightToLeft;                               // +0x150
                bool LastKerning;                               // +0x151
                bool LineHasNewLine;                            // +0x152
                unsigned __int64 NumChars;                      // +0x158
            };
            class ParagraphFormatter
            {
            public:
                bool CheckWordWrap();
                bool HandleCustomWordWrap();
                void FinalizeLine();

                DocView* pDocView;                              // +0x0
                const Paragraph* pParagraph;                    // +0x8
                void* pParaFormat;                              // +0x10
                LineBuffer::Line* pTempLine;                    // +0x18
                GFxLineCursor LineCursor;                       // +0x20
                unsigned char unknownField180[0x470 - 0x180];
                GFxLineCursor WordWrapPoint;                    // +0x470
                float TextRectWidth;                            // +0x5d0
                unsigned TabStopsNum;                           // +0x5d4
                unsigned TabStopsIndex;                         // +0x5d8
                unsigned DeltaText;                             // +0x5dc
                int Pass;                                       // +0x5e0
                bool HyphenationRequested;                      // +0x5e4
                unsigned RequestedWordWrapPos;                  // +0x5e8
                unsigned char unknownField5ec[0x844 - 0x5ec];
                int AdjLineWidth;                               // +0x844
                int NewLineWidth;                               // +0x848
                float FontSize;                                 // +0x84c
                bool isSpace;                                   // +0x850
            };

            bool ParagraphFormatter::CheckWordWrap()
            {
                if ((Pass == 1 && (pDocView->IsWordWrap() && !isSpace
                                   && NewLineWidth + AdjLineWidth + LineCursor.LeftMargin + LineCursor.Indent
                                          > TextRectWidth - LineCursor.RightMargin))
                    || (Pass == 2 && LineCursor.NumChars == RequestedWordWrapPos))
                {
                    if (HandleCustomWordWrap())
                        return true;

                    NewLineWidth = 0;

                    unsigned __int64 newTextPos;
                    bool wordWrap = false;

                    if (!WordWrapPoint.IsFinished())
                    {
                        LineBuffer::GlyphInserter ins = WordWrapPoint.GlyphIns;
                        LineCursor.GlyphIns.ResetTo(ins);

                        LineCursor = WordWrapPoint;
                        isSpace = false;
                        wordWrap = true;
                        DeltaText = 0;
                    }
                    WordWrapPoint = GFxLineCursor();
                    newTextPos = pParagraph->GetStartIndex() + (*LineCursor).Index;

                    if (LineCursor.pPrevGrec)
                        LineCursor.pPrevGrec->SetWordWrapSeparator();
                    LineCursor.LastAdvance = 0;
                    LineCursor.LastGlyphWidth = 0;
                    LineCursor.pPrevGrec = 0;

                    FinalizeLine();

                    LineCursor.Reset();
                    TabStopsIndex = 0;

                    pTempLine->SetTextPos((unsigned)newTextPos);

                    if (wordWrap)
                    {
                        LineCursor.LineWidth = 0;
                        return true;
                    }
                }
                return false;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormatter_CheckWordWrap

// @f4 0x142284ab0
namespace ns_Scaleform_Render_Text_DocView_CreateHighlighterManager {
namespace Scaleform
{
struct AllocInfo
{
    unsigned int StatId;
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}
};

class MemoryHeap
{
public:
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
    virtual void vf12();
    virtual void vf13();
    virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const AllocInfo& info);
};

namespace Render {
namespace Text {
class __declspec(align(8)) Highlighter {
public:
    Highlighter();
    uint8_t pad00[0x30];
    bool Valid;
    char HasUnderline;
};

class DocView {
public:
    struct HighlightDescLoc {
        Highlighter HighlightManager;
        float HScrollOffset;
        float VScrollOffset;
        uint16_t FormatCounter;

        HighlightDescLoc() {
            HScrollOffset = -1.0f;
            FormatCounter = 0;
            VScrollOffset = -1.0f;
        }
    };
    uint8_t pad00[0x28];
    HighlightDescLoc* pHighlight;
    Highlighter* CreateHighlighterManager();
};
}
}
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x142284ab0
Scaleform::Render::Text::Highlighter* Scaleform::Render::Text::DocView::CreateHighlighterManager()
{
    if (!pHighlight) {
        AllocInfo info(0x4a);
        void* mem = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(HighlightDescLoc), info);
        pHighlight = mem ? new (mem) HighlightDescLoc() : 0;
    }
    // HighlightManager is the first member of this standard-layout descriptor.
    return reinterpret_cast<Highlighter*>(pHighlight);
}
}   // namespace ns_Scaleform_Render_Text_DocView_CreateHighlighterManager

// @f4 0x142284df0
namespace ns_Scaleform_Render_Text_DocView_EditCommand {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142284df0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* GetPtr() const               { return pObject; }
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef ArrayBase<ArrayData>                SelfType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    class Iterator
    {
        SelfType*       pArray;
        SPInt           CurIndex;
    public:
        ValueType& operator*() const    { ((void)0); return  (*pArray)[CurIndex]; }
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    };
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template <class T>
class RangeData : public Range
{
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
template <typename T> inline const T Clamp(const T v, const T minVal, const T maxVal)
    { return Max<T>(minVal, Min<T>(v, maxVal)); }
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
protected:
    friend class FontManagerBase;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    enum AlignType
    {
        Align_Left      = 0,
        Align_Right     = 1,
        Align_Justify   = 2,
        Align_Center    = 3
    };
private:
    class Allocator* pAllocator;
    mutable unsigned RefCount;
protected:
    unsigned*  pTabStops;
    UInt16 BlockIndent;
    SInt16 Indent;
    SInt16 Leading;
    UInt16 LeftMargin;
    UInt16 RightMargin;
    enum
    {
        PresentMask_Alignment     = 0x01,
        PresentMask_BlockIndent   = 0x02,
        PresentMask_Indent        = 0x04,
        PresentMask_Leading       = 0x08,
        PresentMask_LeftMargin    = 0x10,
        PresentMask_RightMargin   = 0x20,
        PresentMask_TabStops      = 0x40,
        PresentMask_Bullet        = 0x80,
        PresentMask_Display       = 0x100,
        Mask_Align      = 0x600,
        Shift_Align     = 9,
        Mask_Display    = 0x1800,
        Shift_Display   = 11,
        Mask_Bullet     = 0x8000
    };
    UInt16 PresentMask;
public:
    ParagraphFormat(const ParagraphFormat& src, Allocator* allocator = 0) :
        pAllocator(allocator),
        RefCount(1), pTabStops(0),
        BlockIndent(src.BlockIndent), Indent(src.Indent), Leading(src.Leading),
        LeftMargin(src.LeftMargin), RightMargin(src.RightMargin),
        PresentMask(src.PresentMask)
    {
        CopyTabStops(src.pTabStops);
    }
    ~ParagraphFormat();
    void SetBullet(bool bullet = true)
    {
        if (bullet)
            PresentMask |= Mask_Bullet;
        else
            PresentMask &= ~Mask_Bullet;
        PresentMask |= PresentMask_Bullet;
    }
    bool IsBulletSet() const           { return (PresentMask & PresentMask_Bullet) != 0; }
    bool IsBullet() const              { return IsBulletSet() && (PresentMask & Mask_Bullet) != 0; }
    void SetBlockIndent(unsigned value)    { ((void)0); BlockIndent = (UInt16)value; PresentMask |= PresentMask_BlockIndent; }
    unsigned GetBlockIndent() const        { return BlockIndent; }
    void SetIndent(int value)     { ((void)0); Indent = (SInt16)value; PresentMask |= PresentMask_Indent; }
    int  GetIndent() const        { return Indent; }
protected:
    void CopyTabStops(const unsigned* psrcTabStops);
};
template <typename T>
struct CachedPrimValue
{
    mutable T       Value;
    mutable UInt16  FormatCounter;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    };
public:
    void SetFormat(Allocator* pallocator, const ParagraphFormat& fmt);
    const ParagraphFormat* GetFormat() const { return pFormat.GetPtr(); }
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
    friend class DocView;
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        operator Paragraph*()                { return pPara; }
    };
    struct HTMLImageTagInfo : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;
public:
    UPInt GetLength() const;
    enum NewLinePolicy
    {
        NLP_CompressCRLF,
        NLP_ReplaceCRLF,
        NLP_IgnoreCRLF
    };
    UPInt InsertString(const wchar_t* pstr, UPInt pos, UPInt length = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF),
        NewLinePolicy newLinePolicy = NLP_ReplaceCRLF);
    UPInt InsertStyledText(const StyledText& text, UPInt pos, UPInt length = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
    void Remove(UPInt startPos, UPInt length);
public:
    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0);
protected:
    Allocator* GetAllocator() const;
};
}}}
namespace Scaleform { namespace Render {
struct BlurFilterParams
{
    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];
};
}}
namespace Scaleform { namespace Render { namespace Text {
struct TextFilter : public RefCountBaseNTS<TextFilter, StatRender_Text_Mem>
{
    float            BlurX, BlurY;
    float            BlurStrength;
    BlurFilterParams ShadowParams;
    unsigned         ShadowFlags;
    float            ShadowAngle, ShadowDistance;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    unsigned    HScrollOffset;
};
class LineBuffer
{
public:
    class Line
    {
    };
public:
    ArrayLH<Line*>          Lines;
    LineBufferGeometry      Geom;
    class TextLineAllocator
    {
    public:
    } LineAllocator;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class EditorKitBase : public RefCountBase<EditorKitBase, StatRender_Text_Mem>
{
};
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    enum CommandType
    {
        Cmd_InsertChar,
        Cmd_InsertPlainText,
        Cmd_InsertStyledText,
        Cmd_DeleteChar,
        Cmd_DeleteText,
        Cmd_ReplaceTextByChar,
        Cmd_ReplaceTextByPlainText,
        Cmd_ReplaceTextByStyledText,
        Cmd_BackspaceChar
    };
    struct InsertCharCommand
    {
        UPInt   PosAt;
        wchar_t CharCode;
    };
    struct InsertPlainTextCommand
    {
        UPInt           PosAt;
        const wchar_t*  pStr;
        UPInt           Length;
    };
    struct InsertStyledTextCommand
    {
        UPInt               PosAt;
        const StyledText*   pText;
    };
    struct DeleteCharCommand
    {
        UPInt   PosAt;
    };
    struct DeleteTextCommand
    {
        UPInt   BeginPos;
        UPInt   EndPos;
    };
    struct ReplaceTextByCharCommand
    {
        UPInt   BeginPos;
        UPInt   EndPos;
        wchar_t CharCode;
    };
    struct ReplaceTextByPlainTextCommand
    {
        UPInt           BeginPos;
        UPInt           EndPos;
        const wchar_t*  pStr;
        UPInt           Length;
    };
    struct ReplaceTextByStyledTextCommand
    {
        UPInt               BeginPos;
        UPInt               EndPos;
        const StyledText*   pText;
    };
    class DocumentListener : public RefCountBaseNTS<DocumentListener, StatRender_Text_Mem>
    {
    };
    struct ImageSubstitutor : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
public:
    enum ViewNotificationMasks
    {
        ViewNotify_SignificantMask          = 0x100,
        ViewNotify_FormatChange             = 0x1,
        ViewNotify_TextChange               = 0x2,
        ViewNotify_ScrollingParamsChange    = 0x4,
        ViewNotify_SignificantFormatChange  = ViewNotify_SignificantMask | ViewNotify_FormatChange,
        ViewNotify_SignificantTextChange    = ViewNotify_SignificantMask | ViewNotify_TextChange,
    };
    UPInt   GetLength() const { return pDocument->GetLength(); }
    void  RemoveText(UPInt startPos, UPInt endPos)
    {
        UPInt len = (endPos >= startPos) ? endPos - startPos : 0;
        pDocument->Remove(startPos, len);
    }
    UPInt EditCommand(CommandType cmdId, const void* command);
    virtual void OnDocumentChanged(unsigned notifyMask);
    bool IsMultiline() const{ return (Flags & Flags_Multiline) != 0; }
    UPInt GetMaxLength() const       { return MaxLength; }
    bool  HasMaxLength() const       { return MaxLength != 0; }
public:
    class DocumentText : public StyledText
    {
    };
protected:
    Ptr<DocumentText>       pDocument;
    Ptr<FontManagerBase>    pFontManager;
    Ptr<DocumentListener>   pDocumentListener;
    struct HighlightDescLoc : public NewOverrideBase<StatRender_Text_Mem>
    {
    } *pHighlight;
    ImageSubstitutor*       pImageSubstitutor;
    UPInt                   BeginSelection, EndSelection;
    Text::LineBuffer        mLineBuffer;
    RectF                   ViewRect;
    unsigned                TextWidth;
    unsigned                TextHeight;
    unsigned                MaxLength;
    CachedPrimValue<unsigned> MaxVScroll;
    Ptr<EditorKitBase>      pEditorKit;
    TextFilter              Filter;
    Ptr<Log>                pLog;
    UInt32                  BorderColor, BackgroundColor;
    UInt16                  FormatCounter;
    float                   Outline;
    enum
    {
        Flags_AutoSizeX     = 0x1,
        Flags_AutoSizeY     = 0x2,
        Flags_Multiline     = 0x4,
        Flags_WordWrap      = 0x8,
        Flags_PasswordMode  = 0x10,
        Flags_UseDeviceFont = 0x20,
        Flags_AAReadability = 0x40,
        Flags_AutoFit       = 0x80
    };
    UInt8                   Flags;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
UPInt DocView::EditCommand(DocView::CommandType cmdId, const void* command)
{
    UPInt res = 0;
    switch(cmdId)
    {
    case Cmd_InsertChar:
        {
            const InsertCharCommand& cmd = *reinterpret_cast<const InsertCharCommand*>(command);
            if (!HasMaxLength() || GetLength() + 1 <= GetMaxLength())
            {
                res = pDocument->InsertString(&cmd.CharCode, cmd.PosAt, 1);
                OnDocumentChanged(ViewNotify_TextChange);
            }
            break;
        }
    case Cmd_InsertPlainText:
        {
            const InsertPlainTextCommand& cmd = *reinterpret_cast<const InsertPlainTextCommand*>(command);
            UPInt len    = cmd.Length;
            UPInt curLen = GetLength();
            if (HasMaxLength() && curLen + len > GetMaxLength())
                len = GetMaxLength() - curLen;
            res = pDocument->InsertString(cmd.pStr, cmd.PosAt, len,
                (!IsMultiline()) ? StyledText::NLP_IgnoreCRLF : StyledText::NLP_CompressCRLF);
            OnDocumentChanged(ViewNotify_TextChange);
            break;
        }
    case Cmd_InsertStyledText:
        {
            const InsertStyledTextCommand& cmd = *reinterpret_cast<const InsertStyledTextCommand*>(command);
            UPInt len = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF);
            if (HasMaxLength())
            {
                UPInt curDstLen = GetLength();
                UPInt curSrcLen = cmd.pText->GetLength();
                if (curDstLen + curSrcLen > GetMaxLength())
                    len = GetMaxLength() - curDstLen;
            }
            res = pDocument->InsertStyledText(*cmd.pText, cmd.PosAt, len);
            OnDocumentChanged(ViewNotify_TextChange);
            break;
        }
    case Cmd_ReplaceTextByChar:
        {
            const ReplaceTextByCharCommand& cmd = *reinterpret_cast<const ReplaceTextByCharCommand*>(command);
            UPInt stPos, endPos;
            if (cmd.BeginPos > cmd.EndPos)
            {
                stPos = cmd.EndPos;
                endPos= cmd.BeginPos;
            }
            else
            {
                stPos = cmd.BeginPos;
                endPos= cmd.EndPos;
            }
            UPInt len = 1;
            if (HasMaxLength())
            {
                UPInt curDstLen = GetLength();
                UPInt ep = Alg::Clamp(endPos, UPInt(0), curDstLen),
                      sp = Alg::Clamp(stPos, UPInt(0), curDstLen);
                curDstLen -= (ep - sp);
                if (curDstLen + 1 > GetMaxLength())
                    len = 0;
            }
            if (len > 0)
            {
                res = pDocument->InsertString(&cmd.CharCode, stPos, 1, (
                    !IsMultiline()) ? StyledText::NLP_IgnoreCRLF : StyledText::NLP_CompressCRLF);
                RemoveText(stPos + 1, endPos + 1);
                OnDocumentChanged(ViewNotify_TextChange);
            }
            break;
        }
    case Cmd_ReplaceTextByPlainText:
        {
            const ReplaceTextByPlainTextCommand& cmd = *reinterpret_cast<const ReplaceTextByPlainTextCommand*>(command);
            UPInt stPos, endPos;
            if (cmd.BeginPos > cmd.EndPos)
            {
                stPos = cmd.EndPos;
                endPos= cmd.BeginPos;
            }
            else
            {
                stPos = cmd.BeginPos;
                endPos= cmd.EndPos;
            }
            UPInt len = cmd.Length;
            if (HasMaxLength())
            {
                UPInt curDstLen = GetLength();
                UPInt ep = Alg::Clamp(endPos, UPInt(0), curDstLen),
                      sp = Alg::Clamp(stPos, UPInt(0), curDstLen);
                curDstLen -= (ep - sp);
                if (curDstLen + cmd.Length > GetMaxLength())
                    len = GetMaxLength() - curDstLen;
            }
            res = pDocument->InsertString(cmd.pStr, stPos, len,
                (!IsMultiline()) ? StyledText::NLP_IgnoreCRLF : StyledText::NLP_CompressCRLF);
            RemoveText(stPos + res, endPos + res);
            OnDocumentChanged(ViewNotify_TextChange);
            break;
        }
    case Cmd_ReplaceTextByStyledText:
        {
            const ReplaceTextByStyledTextCommand& cmd = *reinterpret_cast<const ReplaceTextByStyledTextCommand*>(command);
            UPInt stPos, endPos;
            if (cmd.BeginPos > cmd.EndPos)
            {
                stPos = cmd.EndPos;
                endPos= cmd.BeginPos;
            }
            else
            {
                stPos = cmd.BeginPos;
                endPos= cmd.EndPos;
            }
            UPInt len = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF);
            if (HasMaxLength())
            {
                UPInt curDstLen = GetLength();
                UPInt ep = Alg::Clamp(endPos, UPInt(0), curDstLen),
                      sp = Alg::Clamp(stPos, UPInt(0), curDstLen);
                curDstLen -= (ep - sp);
                if (curDstLen + cmd.pText->GetLength() > GetMaxLength())
                    len = GetMaxLength() - curDstLen;
            }
            res = pDocument->InsertStyledText(*cmd.pText, stPos, len);
            RemoveText(stPos + res, endPos + res);
            OnDocumentChanged(ViewNotify_TextChange);
            break;
        }
    case Cmd_BackspaceChar:
        {
            res = 1;
            bool doNotify = false;
            const DeleteCharCommand& cmd = *reinterpret_cast<const DeleteCharCommand*>(command);
            UPInt indexInPara = 0;
            StyledText::ParagraphsIterator paraIter =
                pDocument->GetParagraphByIndex(cmd.PosAt, &indexInPara);
            if (!paraIter.IsFinished() && indexInPara == 0)
            {
                Paragraph* ppara = *paraIter;
                const ParagraphFormat* pparaFmt = ppara->GetFormat();
                if (pparaFmt)
                {
                    if (pparaFmt->IsBullet())
                    {
                        ParagraphFormat newFmt = *pparaFmt;
                        newFmt.SetBullet(false);
                        ppara->SetFormat(pDocument->GetAllocator(), newFmt);
                        doNotify = true;
                        res = 0;
                    }
                    else if (pparaFmt->GetIndent() != 0 || pparaFmt->GetBlockIndent() != 0)
                    {
                        ParagraphFormat newFmt = *pparaFmt;
                        newFmt.SetIndent(0);
                        newFmt.SetBlockIndent(0);
                        ppara->SetFormat(pDocument->GetAllocator(), newFmt);
                        doNotify = true;
                        res = 0;
                    }
                }
            }
            if (res == 1 && cmd.PosAt > 0)
            {
                RemoveText(cmd.PosAt - 1, cmd.PosAt);
            }
            else
                res = 0;
            if (doNotify)
                OnDocumentChanged(ViewNotify_TextChange);
            break;
        }
    case Cmd_DeleteChar:
        {
            const DeleteCharCommand& cmd = *reinterpret_cast<const DeleteCharCommand*>(command);
            RemoveText(cmd.PosAt, cmd.PosAt + 1);
            res = 1;
            OnDocumentChanged(ViewNotify_TextChange);
            break;
        }
    case Cmd_DeleteText:
        {
            const DeleteTextCommand& cmd = *reinterpret_cast<const DeleteTextCommand*>(command);
            UPInt stPos, endPos;
            if (cmd.BeginPos > cmd.EndPos)
            {
                stPos = cmd.EndPos;
                endPos= cmd.BeginPos;
            }
            else
            {
                stPos = cmd.BeginPos;
                endPos= cmd.EndPos;
            }
            RemoveText(stPos, endPos);
            res = endPos - stPos;
            OnDocumentChanged(ViewNotify_TextChange);
            break;
        }
    default: break;
    }
    return res;
}
}}}
}   // namespace ns_Scaleform_Render_Text_DocView_EditCommand

// @f4 0x1422888d0
namespace ns_Scaleform_Render_Text_DocView_GetCharBoundaries {
namespace Scaleform {
class RefCountNTSImpl {
public:
  void Release() const;
};
class RefCountVImpl {
public:
  void Release();
};
template <class T> struct Ptr {
  T *pObject;
  Ptr() : pObject(0) {}
  ~Ptr() {
    if (pObject)
      pObject->Release();
  }
};
namespace Render {
template <class T> class Rect {
public:
  T x1, y1, x2, y2;
  void SetRect(T x, T y, T w, T h) {
    x1 = x;
    y1 = y;
    x2 = x + w;
    y2 = y + h;
  }
  void Offset(T x, T y) {
    x1 += x;
    x2 += x;
    y1 += y;
    y2 += y;
  }
};
namespace Text {
class StyledText {
public:
  size_t GetLength() const;
};
struct HighlightDesc {
  size_t StartPos, Length;
  __int64 Offset;
  size_t AdjStartPos, GlyphNum;
  unsigned Id;
  struct Info {
    unsigned BackgroundColor, TextColor, UnderlineColor;
    unsigned char Flags;
  } info;
  HighlightDesc()
      : StartPos(-1), Length(0), Offset(-1), AdjStartPos(0), GlyphNum(0),
        Id(0) {
    info.BackgroundColor = info.TextColor = info.UnderlineColor = 0;
    info.Flags = 0;
  }
};
struct HighlighterPosIterator {
  void *pManager;
  size_t CurAdjStartPos, NumGlyphs;
  HighlightDesc CurDesc;
  HighlighterPosIterator() {
    NumGlyphs = 0;
    CurAdjStartPos = 0;
  }
};
class LineBuffer {
public:
  class GlyphEntry {
  public:
    unsigned short Index, Advance, LenAndFontSize, Flags;
    int advance() const {
      return (static_cast<unsigned char>(Flags >> 6) & 1) ? -int(Advance)
                                                          : int(Advance);
    }
  };
  union FormatDataEntry;
  struct LineData32 {
    unsigned GlyphsCount, TextPos;
    int OffsetX, OffsetY, Width, Height;
    char paragraph[14];
    unsigned char glyphs[1];
  };
  struct LineData8 {
    unsigned ParagraphId, TextPosAndLength;
    int OffsetX, OffsetY;
    unsigned short Width, Height, ParagraphModId, BaseLineOffset;
    unsigned char GlyphsCount, Leading, glyphs[1];
  };
  class Line {
  public:
    unsigned long MemSize;
    union {
      LineData32 Data32;
      LineData8 Data8;
    };
    FormatDataEntry *GetFormatData() const;
    bool small() const { return static_cast<unsigned char>(MemSize >> 31) & 1; }
    unsigned textPos() const {
      if (small()) {
        unsigned p = Data8.TextPosAndLength & 0xffffff;
        return p == 0xffffff ? ~0u : p;
      }
      return Data32.TextPos;
    }
    int offsetY() const { return small() ? Data8.OffsetY : Data32.OffsetY; }
  };
  class GlyphIterator {
  public:
    GlyphEntry *pGlyphs, *pEndGlyphs;
    FormatDataEntry *pNextFormatData;
    HighlighterPosIterator HighlighterIter;
    unsigned ColorV, OrigColor, UnderlineColor, SelectionColor;
    Ptr<RefCountVImpl> pFontHandle;
    Ptr<RefCountNTSImpl> pImage;
    unsigned UnderlineStyle, Delta;

  private:
    void UpdateDesc();

  public:
    void operator++();
    GlyphIterator()
        : ColorV(0), OrigColor(0), UnderlineColor(0), SelectionColor(0),
          UnderlineStyle(0), Delta(0) {}
    void init(GlyphEntry *glyphs, unsigned count, FormatDataEntry *data) {
      pGlyphs = glyphs;
      pEndGlyphs = glyphs + count;
      pNextFormatData = data;
      UpdateDesc();
    }
  };
  Line **lines;
  size_t size;
  class Iterator {
  public:
    LineBuffer *pLineBuffer;
    void *pHighlight;
    unsigned CurrentPos;
    float YOffset;
    bool StaticText;
  };
  Iterator FindLineByTextPos(size_t);
};
class DocView {
  char reference[16];
  StyledText *pDocument;
  char selection[56];
  LineBuffer mLineBuffer;
  char viewData[235];
  unsigned char RTFlags;

public:
  void Format();
  bool GetCharBoundaries(Rect<float> *, size_t);
};
// src: PC_PDB_2019 0x1422888d0
bool DocView::GetCharBoundaries(Rect<float> *pCharRect, size_t indexOfChar) {
  if (!pCharRect || indexOfChar >= pDocument->GetLength())
    return false;
  if (RTFlags & 3) {
    Format();
    RTFlags &= ~3;
  }
  LineBuffer::Iterator it = mLineBuffer.FindLineByTextPos(indexOfChar);
  bool found = false;
  if (it.pLineBuffer && it.CurrentPos < it.pLineBuffer->size &&
      int(it.CurrentPos) >= 0) {
    LineBuffer::Line *line = it.pLineBuffer->lines[it.CurrentPos];
    indexOfChar -= line->textPos();
    unsigned count =
        line->small() ? line->Data8.GlyphsCount : line->Data32.GlyphsCount;
    LineBuffer::GlyphEntry *glyphs = reinterpret_cast<LineBuffer::GlyphEntry *>(
        line->small() ? line->Data8.glyphs : line->Data32.glyphs);
    LineBuffer::FormatDataEntry *data = line->GetFormatData();
    LineBuffer::GlyphIterator git;
    git.init(glyphs, count, data);
    int x = 0;
    for (unsigned i = 0; git.pGlyphs ? git.pGlyphs < git.pEndGlyphs : false;
         ++git, ++i) {
      if (i == indexOfChar) {
        if (!(static_cast<unsigned char>(git.pGlyphs->Flags >> 8) & 1)) {
          found = true;
          pCharRect->SetRect(0, 0, 0, 0);
          pCharRect->x2 += float(git.pGlyphs->advance());
          pCharRect->y1 = 40.0f;
          pCharRect->y2 =
              float(line->small() ? line->Data8.Height : line->Data32.Height);
          pCharRect->Offset(float(x) + 40.0f, float(line->offsetY()));
        }
        break;
      }
      x += git.pGlyphs->advance();
    }
  }
  return found;
}
} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_DocView_GetCharBoundaries

// @f4 0x142288bb0
namespace ns_Scaleform_Render_Text_DocView_GetCharIndexAtPoint {
namespace Scaleform {
class RefCountNTSImpl {
public:
  void Release() const;
};
class RefCountVImpl {
public:
  void Release();
};
template <class T> struct Ptr {
  T *pObject;
  Ptr() : pObject(0) {}
  ~Ptr() {
    if (pObject)
      pObject->Release();
  }
};
namespace Render {
template <class T> class Rect {
public:
  T x1, y1, x2, y2;
  void SetRect(T x, T y, T w, T h) {
    x1 = x;
    y1 = y;
    x2 = x + w;
    y2 = y + h;
  }
  void Offset(T x, T y) {
    x1 += x;
    x2 += x;
    y1 += y;
    y2 += y;
  }
};
namespace Text {
class StyledText {
public:
  size_t GetLength() const;
};
struct HighlightDesc {
  size_t StartPos, Length;
  __int64 Offset;
  size_t AdjStartPos, GlyphNum;
  unsigned Id;
  struct Info {
    unsigned BackgroundColor, TextColor, UnderlineColor;
    unsigned char Flags;
  } info;
  HighlightDesc()
      : StartPos(-1), Length(0), Offset(-1), AdjStartPos(0), GlyphNum(0),
        Id(0) {
    info.BackgroundColor = info.TextColor = info.UnderlineColor = 0;
    info.Flags = 0;
  }
};
struct HighlighterPosIterator {
  void *pManager;
  size_t CurAdjStartPos, NumGlyphs;
  HighlightDesc CurDesc;
  HighlighterPosIterator() {
    NumGlyphs = 0;
    CurAdjStartPos = 0;
  }
};
class LineBuffer {
public:
  class GlyphEntry {
  public:
    unsigned short Index, Advance, LenAndFontSize, Flags;
    int advance() const {
      return (static_cast<unsigned char>(Flags >> 6) & 1) ? -int(Advance)
                                                          : int(Advance);
    }
  };
  union FormatDataEntry;
  struct LineData32 {
    unsigned GlyphsCount, TextPos;
    int OffsetX, OffsetY, Width, Height;
    char paragraph[14];
    unsigned char glyphs[1];
  };
  struct LineData8 {
    unsigned ParagraphId, TextPosAndLength;
    int OffsetX, OffsetY;
    unsigned short Width, Height, ParagraphModId, BaseLineOffset;
    unsigned char GlyphsCount, Leading, glyphs[1];
  };
  class Line {
  public:
    unsigned long MemSize;
    union {
      LineData32 Data32;
      LineData8 Data8;
    };
    FormatDataEntry *GetFormatData() const;
    bool small() const { return static_cast<unsigned char>(MemSize >> 31) & 1; }
    unsigned textPos() const {
      if (small()) {
        unsigned p = Data8.TextPosAndLength & 0xffffff;
        return p == 0xffffff ? ~0u : p;
      }
      return Data32.TextPos;
    }
    int offsetY() const { return small() ? Data8.OffsetY : Data32.OffsetY; }
  };
  class GlyphIterator {
  public:
    GlyphEntry *pGlyphs, *pEndGlyphs;
    FormatDataEntry *pNextFormatData;
    HighlighterPosIterator HighlighterIter;
    unsigned ColorV, OrigColor, UnderlineColor, SelectionColor;
    Ptr<RefCountVImpl> pFontHandle;
    Ptr<RefCountNTSImpl> pImage;
    unsigned UnderlineStyle, Delta;

  private:
    void UpdateDesc();

  public:
    void operator++();
    GlyphIterator()
        : ColorV(0), OrigColor(0), UnderlineColor(0), SelectionColor(0),
          UnderlineStyle(0), Delta(0) {}
    void init(GlyphEntry *glyphs, unsigned count, FormatDataEntry *data) {
      pGlyphs = glyphs;
      pEndGlyphs = glyphs + count;
      pNextFormatData = data;
      UpdateDesc();
    }
  };
  Line **lines;
  size_t size;
  class Iterator {
  public:
    LineBuffer *pLineBuffer;
    void *pHighlight;
    unsigned CurrentPos;
    float YOffset;
    bool StaticText;
  };
  Iterator FindLineAtYOffset(float);
  unsigned GetVScrollOffsetInFixp() const;
  char geometry[32];
  Rect<float> VisibleRect;
  char scrollState[32];
};
class DocView {
  char reference[16];
  StyledText *pDocument;
  char selection[56];
  LineBuffer mLineBuffer;
  Rect<float> ViewRect;
  char viewData[139];
  unsigned char RTFlags;

public:
  void Format();
  size_t GetCharIndexAtPoint(float x, float y);
};

// src: PC_PDB_2019 0x142288bb0
size_t DocView::GetCharIndexAtPoint(float x, float y) {
  if (RTFlags & 3) {
    Format();
    RTFlags &= ~3;
  }
  x -= mLineBuffer.VisibleRect.x1 - ViewRect.x1;
  y -= mLineBuffer.VisibleRect.y1 - ViewRect.y1;
  LineBuffer::Iterator it =
      mLineBuffer.FindLineAtYOffset(y + mLineBuffer.GetVScrollOffsetInFixp());
  if (it.pLineBuffer && it.CurrentPos < it.pLineBuffer->size &&
      int(it.CurrentPos) >= 0) {
    LineBuffer::Line *line = it.pLineBuffer->lines[it.CurrentPos];
    float left =
        float(line->small() ? line->Data8.OffsetX : line->Data32.OffsetX);
    if (x >= left && x <= left + float(line->small() ? int(line->Data8.Width)
                                                     : line->Data32.Width)) {
      int advance = 0;
      x -= left;
      unsigned count =
          line->small() ? line->Data8.GlyphsCount : line->Data32.GlyphsCount;
      LineBuffer::GlyphEntry *glyphs =
          reinterpret_cast<LineBuffer::GlyphEntry *>(
              line->small() ? line->Data8.glyphs : line->Data32.glyphs);
      LineBuffer::FormatDataEntry *data = line->GetFormatData();
      LineBuffer::GlyphIterator git;
      git.init(glyphs, count, data);
      unsigned index = 0;
      while (git.pGlyphs ? git.pGlyphs < git.pEndGlyphs : false) {
        advance += git.pGlyphs->advance();
        if (float(advance) > x)
          break;
        index += git.pGlyphs->LenAndFontSize >> 12;
        ++git;
      }
      return index + line->textPos();
    }
  }
  return size_t(-1);
}
} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_DocView_GetCharIndexAtPoint

// @f4 0x142288fd0
namespace ns_Scaleform_Render_Text_DocView_GetCursorPosInLineByOffset {
namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void Release();
private:
    long RefCount;
};

class RefCountNTSImpl {
public:
    void Release() const;
};

template<class T, int Stat> class RefCountBase : public RefCountVImpl {};
template<class T> struct Ptr {
    T* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
};

namespace Render {
// Layout guess: the 16-byte alignment places Geom.HScrollOffset at its real offset.
template<class T> struct __declspec(align(16)) Rect {
    T x1, y1, x2, y2;
};
namespace Text {
class Highlighter;
class FontManagerBase;
class FontHandle : public RefCountVImpl {};
struct ImageDesc : RefCountNTSImpl {};

struct HighlightDesc {
    uint64_t StartPos, Length, Offset, AdjStartPos, GlyphNum;
    unsigned Id, BackgroundColor, TextColor, UnderlineColor;
    unsigned char Flags;
    HighlightDesc() : StartPos(-1), Length(0), Offset(-1), AdjStartPos(0),
        GlyphNum(0), Id(0), BackgroundColor(0), TextColor(0), UnderlineColor(0), Flags(0) {}
};

class HighlighterPosIterator {
    const Highlighter* pHighlighter;
    uint64_t CurPos, EndPos;
    HighlightDesc CurDesc;
public:
    HighlighterPosIterator() {
        EndPos = 0;
        CurPos = 0;
    }
};

class LineBuffer {
public:
    class GlyphEntry {
    public:
        unsigned short GlyphIndex, Advance, FontSizeAndLength, Flags;
        bool HasNegativeAdvance() const { return ((Flags >> 6) & 1) != 0; }
        bool IsNewLine() const { return ((Flags >> 8) & 1) != 0; }
        int GetAdvance() const {
            return HasNegativeAdvance() ? -int(Advance) : int(Advance);
        }
    };
    union FormatDataEntry;
    class GlyphIterator {
        void UpdateDesc();
    public:
        const GlyphEntry* pGlyph;
        const GlyphEntry* pEnd;
        FormatDataEntry* pFormat;
        HighlighterPosIterator Highlight;
        unsigned Color, OriginalColor, UnderlineColor, BackgroundColor;
        Ptr<FontHandle> pFont;
        Ptr<ImageDesc> pImage;
        unsigned UnderlineStyle, Delta;

        GlyphIterator(void* glyphs, unsigned count, FormatDataEntry* format)
            : Color(0), OriginalColor(0), UnderlineColor(0), BackgroundColor(0),
              UnderlineStyle(0), Delta(0) {
            pGlyph = static_cast<GlyphEntry*>(glyphs);
            pEnd = pGlyph + count;
            pFormat = format;
            UpdateDesc();
        }
        bool IsFinished() const { return !pGlyph || pGlyph >= pEnd; }
        void operator++();
    };

    // Line header member names are inferred from their accessors.
    // Both line formats end in a variable-length run of glyph entries.
    struct LineData8 {
        unsigned ParagraphId, TextPosAndLength;
        int OffsetX, OffsetY;
        unsigned short Width, Height, ParagraphModId, BaseLineOffset;
        unsigned char NumGlyphs;
        signed char Leading;
        GlyphEntry Glyphs[1];
    };
    struct LineData32 {
        unsigned NumGlyphs, TextPos;
        int OffsetX, OffsetY, Width, Height;
        unsigned ParagraphId, TextLength;
        unsigned short ParagraphModId;
        unsigned short BaseLineOffset;
        short Leading;
        GlyphEntry Glyphs[1];
    };
    class Line {
    public:
        unsigned MemSize;
        union { LineData8 Data8; LineData32 Data32; };
        bool IsData8() const { return ((MemSize >> 31) & 1) != 0; }
        FormatDataEntry* GetFormatData() const;
        unsigned GetNumGlyphs() const { return IsData8() ? Data8.NumGlyphs : Data32.NumGlyphs; }
        GlyphIterator Begin() const {
            unsigned count = GetNumGlyphs();
            const GlyphEntry* glyphs = IsData8() ? Data8.Glyphs : Data32.Glyphs;
            return GlyphIterator(const_cast<GlyphEntry*>(glyphs), count, GetFormatData());
        }
        unsigned GetTextPos() const {
            if (!IsData8()) return Data32.TextPos;
            unsigned pos = Data8.TextPosAndLength & 0xffffff;
            return pos == 0xffffff ? ~0u : pos;
        }
    };
    Line** Lines;
    size_t Size, Capacity;
    struct {
        unsigned FirstVisibleLine;
        Rect<float> VisibleRect;
        unsigned HScrollOffset;
    } Geom;
};

class DocView : public RefCountBase<DocView,74> {
    class DocumentText;
    class DocumentListener;
    class HighlightDescLoc;
    class ImageSubstitutor;
    Ptr<DocumentText> pDocument;
    Ptr<FontManagerBase> pFontManager;
    Ptr<DocumentListener> pDocumentListener;
    HighlightDescLoc* pHighlight;
    ImageSubstitutor* pImageSubstitutor;
    uint64_t BeginSelection, EndSelection;
    LineBuffer mLineBuffer;
protected:
    unsigned __int64 GetCursorPosInLineByOffset(unsigned lineIndex, float relativeOffsetX);
};

// src: PC_PDB_2019 0x142288fd0
unsigned __int64 DocView::GetCursorPosInLineByOffset(unsigned lineIndex, float relativeOffsetX) {
    if (lineIndex >= unsigned(mLineBuffer.Size))
        return ~uint64_t(0);
    const LineBuffer::Line* line = mLineBuffer.Lines[lineIndex];
    relativeOffsetX -= float(line->IsData8() ? line->Data8.OffsetX : line->Data32.OffsetX);
    relativeOffsetX += float(mLineBuffer.Geom.HScrollOffset);

    int x = 0;
    LineBuffer::GlyphIterator git = line->Begin();
    unsigned pos = 0;
    for (; !git.IsFinished(); ++git) {
        const LineBuffer::GlyphEntry& glyph = *git.pGlyph;
        unsigned advance = glyph.GetAdvance();
        if (float(x + advance) > relativeOffsetX) {
            if (relativeOffsetX - float(x) > float(advance / 2))
                pos += glyph.FontSizeAndLength >> 12;
            break;
        }
        x += advance;
        if (!glyph.IsNewLine())
            pos += glyph.FontSizeAndLength >> 12;
    }
    return line->GetTextPos() + pos;
}
}}}
}   // namespace ns_Scaleform_Render_Text_DocView_GetCursorPosInLineByOffset

// @f4 0x142289260
#pragma push_macro("GFX_TEXT_GUTTER")
namespace ns_Scaleform_Render_Text_DocView_GetExactCharBoundaries {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, DocView::GetExactCharBoundaries
// src: PC_PDB_2019 0x142289260

namespace Scaleform { namespace Render { namespace Text {

typedef unsigned __int64 UPInt;
#define GFX_TEXT_GUTTER 40.0f

template <typename T> T PixelsToFixp(T x) { return T((x) * T(20.)); }

struct RectF
{
    float x1, y1, x2, y2;
    float Width() const { return x2 - x1; }
    void  SetWidth(float w) { x2 = x1 + w; }
    RectF& Offset(float x, float y) { x1 += x; x2 += x; y1 += y; y2 += y; return *this; }
};

class Font
{
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual RectF& GetGlyphBounds(unsigned glyphIndex, RectF* prect) const;
    static bool IsMissingGlyph(unsigned glyphIndex) { return (glyphIndex & 0xFFFF) == 0xFFFF; }
    float GetDescent() const { return Descent; }
    float GetAscent()  const { return Ascent;  }
private:
    char  pad[8];
    float Ascent;
    float Descent;
};

class FontHandle
{
public:
    Font* GetFont() const { return pFont; }
    void  Scaleform_RefCountImpl_Release() const;
private:
    char  pad[48];
    Font* pFont;
};

struct ImageDesc
{
    char  pad[24];
    float BaseLineX, BaseLineY;
    float ScreenWidth, ScreenHeight;
    void  Scaleform_RefCountNTSImpl_Release() const;
    float GetScreenWidth()  const { return ScreenWidth; }
    float GetScreenHeight() const { return ScreenHeight; }
    float GetBaseLineX() const { return BaseLineX; }
    float GetBaseLineY() const { return BaseLineY; }
};

class Highlighter;

struct HighlightInfo
{
    unsigned BackgroundColor;
    unsigned TextColor;
    unsigned UnderlineColor;
    unsigned char Flags;
    HighlightInfo() { Reset(); }
    void Reset() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }
};

struct HighlightDesc
{
    UPInt         StartPos;
    UPInt         Length;
    __int64       Offset;
    UPInt         AdjStartPos;
    UPInt         GlyphNum;
    unsigned      Id;
    HighlightInfo Info;
    HighlightDesc() : StartPos((UPInt)-1), Length(0), Offset(-1), AdjStartPos(0), GlyphNum(0), Id(0) {}
};

class HighlighterPosIterator
{
    const Highlighter*  pManager;
    UPInt               CurAdjStartPos;
    UPInt               NumGlyphs;
    HighlightDesc       CurDesc;
public:
    HighlighterPosIterator() { CurAdjStartPos = NumGlyphs = 0; }
};

class GlyphEntry
{
    unsigned short Index;
    unsigned short Advance;
    unsigned short LenAndFontSize;
    unsigned short Flags;
public:
    unsigned GetIndex() const { return (Index < 65535) ? Index : ~0u; }
    float GetFontSize() const
    {
        unsigned fsz = LenAndFontSize & 0xFFF;
        if (!(Flags & 0x0010))
            return float(fsz);
        return float(fsz)/16.f;
    }
    bool HasFmtImage() const    { return (Flags & 0x0800) != 0; }
    bool IsNewLineChar() const  { return (Flags & 0x0100) != 0; }
    bool IsNegAdvance() const { return (Flags & 0x0040) != 0; }
    int  GetAdvance() const { return (!IsNegAdvance()) ? Advance : -(int)(Advance); }
};

union FormatDataEntry
{
    FontHandle* pFont;
    ImageDesc*  pImage;
    unsigned    ColorV;
};

class GlyphIterator
{
    GlyphEntry*             pGlyphs;
    GlyphEntry*             pEndGlyphs;
    FormatDataEntry*        pNextFormatData;
    HighlighterPosIterator  HighlighterIter;
    unsigned                ColorV, OrigColor, UnderlineColor, SelectionColor;
    FontHandle*             pFontHandle;
    ImageDesc*              pImage;
    unsigned                UnderlineStyle;
    unsigned                Delta;
public:
    void UpdateDesc();
    void Scaleform_Render_Text_LineBuffer_GlyphIterator_operator_inc();
    GlyphIterator(void* pglyphs, unsigned glyphsCount, FormatDataEntry* pfmtData) :
        ColorV(0), OrigColor(0), UnderlineColor(0), SelectionColor(0), pFontHandle(0), pImage(0), UnderlineStyle(0),
        Delta(0)
    {
        pGlyphs         = reinterpret_cast<GlyphEntry*>(pglyphs);
        pEndGlyphs      = pGlyphs + glyphsCount;
        pNextFormatData = pfmtData;
        UpdateDesc();
    }
    ~GlyphIterator()
    {
        if (pImage) pImage->Scaleform_RefCountNTSImpl_Release();
        if (pFontHandle) pFontHandle->Scaleform_RefCountImpl_Release();
    }
    bool         IsFinished() const { return !pGlyphs || pGlyphs >= pEndGlyphs; }
    Font*        GetFont()  const { return (pFontHandle) ? pFontHandle->GetFont() : 0; }
    GlyphEntry&  GetGlyph() const { return *pGlyphs; }
    ImageDesc*   GetImage() const { return pImage; }
    void         operator++() { Scaleform_Render_Text_LineBuffer_GlyphIterator_operator_inc(); }
};

struct LineData32
{
    unsigned          GlyphsCount;
    unsigned          TextPos;
    int               OffsetX, OffsetY;
    unsigned          Width, Height;
    unsigned          ParagraphId;
    unsigned          TextLength;
    unsigned short    ParagraphModId;
    unsigned short    BaseLineOffset;
    short             Leading;
    unsigned GetTextPos() const { return TextPos; }
    unsigned GetNumGlyphs() const { return GlyphsCount; }
    GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((unsigned char*)this) + 38); }
    float GetBaseLineOffset() const { return float(BaseLineOffset); }
    int  GetOffsetY() const { return OffsetY; }
};

struct LineData8
{
    unsigned        ParagraphId;
    unsigned        TextPosAndLength;
    int             OffsetX, OffsetY;
    unsigned short  Width, Height;
    unsigned short  ParagraphModId;
    unsigned short  BaseLineOffset;
    unsigned char   GlyphsCount;
    signed char     Leading;
    unsigned GetTextPos() const
    {
        unsigned v = TextPosAndLength & 0xFFFFFFu;
        return (v == 0xFFFFFFu) ? ~0u : v;
    }
    unsigned GetNumGlyphs() const { return GlyphsCount; }
    GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((unsigned char*)this) + 26); }
    float GetBaseLineOffset() const { return float(BaseLineOffset); }
    int  GetOffsetY() const { return OffsetY; }
};

class Line
{
    unsigned MemSize;
    union
    {
        LineData32  Data32;
        LineData8   Data8;
    };
public:
    inline bool IsData8() const  { return (MemSize & 0x80000000u) != 0; }
    unsigned GetTextPos() const      { return (IsData8()) ? Data8.GetTextPos() : Data32.GetTextPos(); }
    unsigned GetNumGlyphs() const      { return (IsData8()) ? Data8.GetNumGlyphs() : Data32.GetNumGlyphs(); }
    GlyphEntry* GetGlyphs() const { return (IsData8()) ? Data8.GetGlyphs() : Data32.GetGlyphs(); }
    FormatDataEntry* GetFormatData() const;
    float GetBaseLineOffset() const         { return (IsData8()) ? Data8.GetBaseLineOffset() : Data32.GetBaseLineOffset(); }
    int  GetOffsetY() const { return (IsData8()) ? Data8.GetOffsetY() : Data32.GetOffsetY(); }
    GlyphIterator Begin() const { return GlyphIterator(GetGlyphs(), GetNumGlyphs(), GetFormatData()); }
};

class LineBuffer;

class LineBufferIterator
{
    friend class LineBuffer;
    LineBuffer*         pLineBuffer;
    const Highlighter*  pHighlight;
    unsigned            CurrentPos;
    float               YOffset;
    bool                StaticText;
public:
    inline bool IsFinished() const;
    inline Line& operator*() const;
};

class LineBuffer
{
public:
    LineBufferIterator FindLineByTextPos(UPInt pos);
    Line** Lines;
    UPInt  LinesSize;
};

inline bool LineBufferIterator::IsFinished() const
{
    return !pLineBuffer || CurrentPos >= pLineBuffer->LinesSize || (int)CurrentPos < 0;
}
inline Line& LineBufferIterator::operator*() const
{
    return *pLineBuffer->Lines[CurrentPos];
}

class StyledText
{
public:
    UPInt GetLength() const;
};

class DocView
{
public:
    bool GetExactCharBoundaries(RectF* pCharRect, UPInt indexOfChar);
    void Format();
private:
    char        pad0[16];
    StyledText* pDocument;
    char        pad1[56];
    LineBuffer  mLineBuffer;
    char        pad2[331 - 80 - sizeof(LineBuffer)];
    unsigned char RTFlags;
};

bool DocView::GetExactCharBoundaries(RectF* pCharRect, UPInt indexOfChar)
{
    UPInt len = pDocument->GetLength();
    if (!pCharRect || indexOfChar > len) return false;
    if (RTFlags & 3)
    {
        Format();
        RTFlags &= ~3;
    }

    LineBufferIterator it = mLineBuffer.FindLineByTextPos(indexOfChar);
    bool rv = false;
    if (!it.IsFinished())
    {
        Line& line = *it;
        UPInt indexInLine = indexOfChar - line.GetTextPos();
        GlyphIterator git = line.Begin();
        int advance = 0;
        for(unsigned i = 0; !git.IsFinished(); ++git, ++i)
        {
            const GlyphEntry& glyph = git.GetGlyph();
            if (i == indexInLine)
            {
                if (!glyph.HasFmtImage())
                {
                    rv = true;
                    Font* pfont = git.GetFont();
                    float scale = PixelsToFixp(glyph.GetFontSize()) / 1024.0f;

                    if (pfont->IsMissingGlyph(glyph.GetIndex()))
                    {
                        pCharRect->x1 = 0;
                        pCharRect->x2 = float(glyph.GetAdvance());
                    }
                    else
                        pfont->GetGlyphBounds(glyph.GetIndex(), pCharRect);
                    if (glyph.IsNewLineChar())
                        pCharRect->SetWidth(pCharRect->Width()/3);

                    float textHeight = (pfont->GetAscent() + pfont->GetDescent()) * scale;
                    pCharRect->x1   *= scale;
                    pCharRect->x2   *= scale;
                    pCharRect->y1   = line.GetBaseLineOffset() - pfont->GetAscent() * scale + GFX_TEXT_GUTTER;
                    pCharRect->y2   = pCharRect->y1 + textHeight;
                    pCharRect->Offset(float(advance) + GFX_TEXT_GUTTER, float(line.GetOffsetY()));
                }
                else
                {
                    rv = true;
                    ImageDesc* pimg = git.GetImage();
                    pCharRect->x1 = -pimg->GetBaseLineX();
                    pCharRect->y1  = -pimg->GetBaseLineY();
                    pCharRect->x2  = pCharRect->x1 + pimg->GetScreenWidth();
                    pCharRect->y2 = pCharRect->y1  + pimg->GetScreenHeight();
                    pCharRect->Offset(float(advance) + GFX_TEXT_GUTTER, line.GetOffsetY() + GFX_TEXT_GUTTER);
                }
                break;
            }
            advance += glyph.GetAdvance();
        }
    }
    return rv;
}

}}}
}   // namespace ns_Scaleform_Render_Text_DocView_GetExactCharBoundaries
#pragma pop_macro("GFX_TEXT_GUTTER")
