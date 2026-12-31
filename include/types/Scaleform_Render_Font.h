// Scaleform::Render::Font: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace Render { class GlyphRaster; class GlyphShape; class ShapeDataInterface; struct TextureGlyph; }}

namespace Scaleform { namespace Render {
class Font
{
public:
    virtual ~Font();
    virtual const char *GetName() const;
    virtual int GetGlyphIndex(unsigned short);
    virtual float GetAdvance(unsigned int) const;
    virtual float GetKerningAdjustment(unsigned int, unsigned int) const;
    virtual float GetGlyphWidth(unsigned int) const;
    virtual float GetGlyphHeight(unsigned int) const;
    virtual void *GetGlyphBounds(unsigned int, void *) const;   // returns Scaleform::Render::Rect<float> &; Scaleform::Render::Rect<float> *
    virtual bool IsHintedVectorGlyph(unsigned int, unsigned int) const;
    virtual bool IsHintedRasterGlyph(unsigned int, unsigned int) const;
    virtual const Scaleform::Render::TextureGlyph *GetTextureGlyph(unsigned int) const;
    virtual void *GetTextureGlyphData() const;
    virtual void SetTextureGlyphData(void *);
    virtual float GetTextureGlyphHeight() const;
    virtual const Scaleform::Render::ShapeDataInterface *GetPermanentGlyphShape(unsigned int) const;
    virtual bool GetTemporaryGlyphShape(unsigned int, unsigned int, Scaleform::Render::GlyphShape *);
    virtual bool GetGlyphRaster(unsigned int, unsigned int, Scaleform::Render::GlyphRaster *);
    virtual int GetCharValue(unsigned int) const;
    virtual unsigned int GetGlyphShapeCount() const;
    virtual bool HasVectorOrRasterGlyphs() const;
    virtual void *GetCharRanges(void *) const;   // returns Scaleform::String
    virtual float GetNominalGlyphWidth() const;
    virtual float GetNominalGlyphHeight() const;
};
}}   // namespace Scaleform::Render
