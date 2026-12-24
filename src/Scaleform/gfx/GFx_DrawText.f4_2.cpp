// Functions of Scaleform/gfx/GFx_DrawText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1422eaee0
namespace ns_Scaleform_GFx_DrawTextManager_CheckFontStatesChange {
namespace Scaleform {
namespace GFx {
class State {
public:
    void Scaleform_RefCountImpl_Release() const;
};
class Translator : public State {};
class FontLib : public State {};
class FontProvider : public State {};
class FontMap : public State {};

template<class T> class StateRef {
    T* pState;
public:
    explicit StateRef(State* acquired) : pState(static_cast<T*>(acquired)) {}
    ~StateRef()
    {
        if (pState)
            pState->Scaleform_RefCountImpl_Release(); // Release the reference acquired by GetStateAddRef.
    }
    T* GetPtr() const { return pState; }
};

class StateBag {
public:
    enum StateType {
        State_Translator = 1,
        State_FontLib = 0x14,
        State_FontProvider = 0x16,
        State_FontMap = 0x17
    };

    virtual ~StateBag();
    virtual StateBag* GetStateBagImpl() const;
    virtual void SetState(StateType type, State* state);
    virtual State* GetStateAddRef(StateType type) const;
};

class FontManagerStates {
public:
    unsigned char CheckStateChange(FontLib*, FontMap*, FontProvider*, Translator*);
};

struct DrawTextManagerImpl {
    unsigned char managerState[0x28];
    FontManagerStates* pFontManagerStates;
};

class DrawTextManagerRefCount {
    unsigned char referenceState[8];
public:
    virtual ~DrawTextManagerRefCount();
};

class DrawTextManager : public DrawTextManagerRefCount, public StateBag {
    DrawTextManagerImpl* pImpl;

protected:
    void CheckFontStatesChange();
};

// src: PC_PDB_2019 0x1422eaee0
void DrawTextManager::CheckFontStatesChange()
{
    const StateRef<Translator> translator(GetStateAddRef(State_Translator));
    const StateRef<FontProvider> provider(GetStateAddRef(State_FontProvider));
    const StateRef<FontMap> map(GetStateAddRef(State_FontMap));
    const StateRef<FontLib> library(GetStateAddRef(State_FontLib));
    pImpl->pFontManagerStates->CheckStateChange(library.GetPtr(), map.GetPtr(), provider.GetPtr(), translator.GetPtr());
}
}
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_CheckFontStatesChange

// @f4 0x1422ed3d0
namespace ns_Scaleform_GFx_DrawTextManager_SetTextParams {
namespace Scaleform {

typedef uint8_t UInt8;
typedef uint16_t UInt16;
typedef int16_t SInt16;
typedef uint32_t UInt32;
typedef size_t UPInt;

static const UPInt SF_MAX_UPINT = ~UPInt(0);

class MemoryHeap;

class String {
public:
    void* pData;
};

class StringDH {
public:
    void* pData;
    MemoryHeap* pHeap;
};

namespace Render {

struct Color {
    UInt32 Raw;
};

namespace Text {

class Allocator;

class TextFormat {
public:
    enum {
        PresentMask_Color = 1,
        PresentMask_FontSize = 8
    };

    TextFormat(MemoryHeap* pheap);
    ~TextFormat();
    TextFormat& operator=(const TextFormat& src);

    void SetBold(bool bold);
    void SetItalic(bool italic);
    void SetUnderline(bool underline);
    void SetFontName(const String& fontName);

    void SetColor(Color c) {
        ColorV = c.Raw;
        PresentMask |= PresentMask_Color;
    }
    void SetFontSize(float fontSize) {
        FontSize = (fontSize < 3276.8f) ? UInt16(fontSize * 20) : UInt16(65535);
        PresentMask |= PresentMask_FontSize;
    }

    Allocator* pAllocator;
    unsigned RefCount;
    StringDH FontList;
    StringDH Url;
    void* pImageDesc;
    void* pFontHandle;
    UInt32 ColorV;
    SInt16 LetterSpacing;
    UInt16 FontSize;
    UInt8 FormatFlags;
    UInt16 PresentMask;
};

class ParagraphFormat {
public:
    enum AlignType {
        Align_Left = 0,
        Align_Right = 1,
        Align_Justify = 2,
        Align_Center = 3
    };
    enum {
        PresentMask_Alignment = 1,
        Mask_Align = 0x600,
        Shift_Align = 9
    };

    ParagraphFormat()
        : pAllocator(0), RefCount(1), pTabStops(0), BlockIndent(0), Indent(0), Leading(0), LeftMargin(0),
          RightMargin(0), PresentMask(0) {}
    ~ParagraphFormat();
    ParagraphFormat& operator=(const ParagraphFormat& src);

    void SetAlignment(AlignType align) {
        PresentMask = UInt16((PresentMask & ~Mask_Align) | ((align << Shift_Align) & Mask_Align));
        PresentMask |= PresentMask_Alignment;
    }

    Allocator* pAllocator;
    unsigned RefCount;
    unsigned* pTabStops;
    UInt16 BlockIndent;
    SInt16 Indent;
    SInt16 Leading;
    UInt16 LeftMargin;
    UInt16 RightMargin;
    UInt16 PresentMask;
};

class StyledText {
public:
    void SetDefaultTextFormat(const TextFormat& defaultTextFmt);
    void SetDefaultParagraphFormat(const ParagraphFormat& defaultParagraphFmt);
};

class DocView {
public:
    enum ViewVAlignment {
        VAlign_None = 0,
        VAlign_Top = 1,
        VAlign_Bottom = 2,
        VAlign_Center = 3
    };
    enum {
        Flags_Multiline = 4,
        RTFlags_ReformatReq = 1
    };

    class DocumentText : public StyledText {
    };

    void SetTextFormat(const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = SF_MAX_UPINT);
    void SetParagraphFormat(const ParagraphFormat& fmt, UPInt startPos = 0, UPInt endPos = SF_MAX_UPINT);
    void SetWordWrap();

    void SetMultiline() { Flags |= Flags_Multiline; }
    void SetVAlignment(ViewVAlignment valign) {
        AlignProps = UInt8((AlignProps & ~0xC) | ((valign & 3) << 2));
        RTFlags |= RTFlags_ReformatReq;
    }
    StyledText* GetStyledText() const { return pDocument; }

    void* pVTable;
    UInt32 RefCount;
    DocumentText* pDocument;
    UInt8 Pad18[0x130];
    UInt8 Flags;
    UInt8 AlignProps;
    UInt8 FlagsEx;
    UInt8 RTFlags;
};

}
}

namespace GFx {

class DrawText {
public:
    enum Alignment {
        Align_Left,
        Align_Right,
        Align_Center,
        Align_Justify
    };
    enum VAlignment {
        VAlign_Top,
        VAlign_Center,
        VAlign_Bottom
    };
    enum FontStyle {
        Normal,
        Bold,
        Italic,
        BoldItalic
    };
};

class DrawTextManagerImpl;

class DrawTextManager {
public:
    struct TextParams {
        Render::Color TextColor;
        DrawText::Alignment HAlignment;
        DrawText::VAlignment VAlignment;
        DrawText::FontStyle FontStyle;
        float FontSize;
        String FontName;
        bool Underline;
        bool Multiline;
        bool WordWrap;
    };

protected:
    void SetTextParams(Render::Text::DocView* pdoc, const TextParams& txtParams, const Render::Text::TextFormat* tfmt,
                       const Render::Text::ParagraphFormat* pfmt);

    void* pVTable;
    UInt32 RefCount;
    void* pStateBag;
    DrawTextManagerImpl* pImpl;
    MemoryHeap* pHeap;
};

// src: PC_PDB_2019 0x1422ed3d0
void DrawTextManager::SetTextParams(Render::Text::DocView* pdoc, const TextParams& txtParams,
                                    const Render::Text::TextFormat* tfmt, const Render::Text::ParagraphFormat* pfmt)
{
    Render::Text::TextFormat textFmt(pHeap);
    Render::Text::ParagraphFormat paraFmt;
    if (tfmt)
        textFmt = *tfmt;
    if (pfmt)
        paraFmt = *pfmt;

    textFmt.SetColor(txtParams.TextColor);
    switch (txtParams.FontStyle) {
    case DrawText::Normal:
        textFmt.SetBold(false);
        textFmt.SetItalic(false);
        break;
    case DrawText::Bold:
        textFmt.SetBold(true);
        textFmt.SetItalic(false);
        break;
    case DrawText::Italic:
        textFmt.SetBold(false);
        textFmt.SetItalic(true);
        break;
    case DrawText::BoldItalic:
        textFmt.SetBold(true);
        textFmt.SetItalic(true);
        break;
    }
    textFmt.SetFontName(txtParams.FontName);
    textFmt.SetFontSize(txtParams.FontSize);
    textFmt.SetUnderline(txtParams.Underline);

    Render::Text::ParagraphFormat::AlignType align;
    switch (txtParams.HAlignment) {
    case DrawText::Align_Right:
        align = Render::Text::ParagraphFormat::Align_Right;
        break;
    case DrawText::Align_Center:
        align = Render::Text::ParagraphFormat::Align_Center;
        break;
    case DrawText::Align_Justify:
        align = Render::Text::ParagraphFormat::Align_Justify;
        break;
    default:
        align = Render::Text::ParagraphFormat::Align_Left;
    }
    paraFmt.SetAlignment(align);

    Render::Text::DocView::ViewVAlignment valign;
    switch (txtParams.VAlignment) {
    case DrawText::VAlign_Center:
        valign = Render::Text::DocView::VAlign_Center;
        break;
    case DrawText::VAlign_Bottom:
        valign = Render::Text::DocView::VAlign_Bottom;
        break;
    default:
        valign = Render::Text::DocView::VAlign_Top;
    }
    pdoc->SetVAlignment(valign);

    if (txtParams.Multiline) {
        pdoc->SetMultiline();
        if (txtParams.WordWrap)
            pdoc->SetWordWrap();
    }
    pdoc->SetTextFormat(textFmt);
    pdoc->SetParagraphFormat(paraFmt);
    pdoc->GetStyledText()->SetDefaultTextFormat(textFmt);
    pdoc->GetStyledText()->SetDefaultParagraphFormat(paraFmt);
}

}
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_SetTextParams
