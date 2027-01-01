#include "NiPoint2.h"
#include "NiRefObject.h"
#include "NiPointer_NiTexture.h"

class NiTexture : public NiRefObject {};

static inline void setTexture(NiPointer<NiTexture>& texture, NiTexture* replacement)
{
    NiTexture* old = texture.m_pObject;
    if (old != replacement) {
        if (replacement)
            replacement->IncRefCount();
        texture.m_pObject = replacement;
        if (old)
            old->DecRefCount();
    }
}

struct NiColorA {
    float r, g, b, a;
    NiColorA(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}

    NiColorA operator*(float scale) const {
        NiColorA result = *this;
        result.r *= scale;
        result.g *= scale;
        result.b *= scale;
        result.a *= scale;
        return result;
    }
};

static unsigned char red(unsigned color) {
    return static_cast<unsigned char>(color);
}

static unsigned char green(unsigned color) {
    return static_cast<unsigned char>(static_cast<unsigned short>(color) >> 8);
}

static unsigned char blue(unsigned color) {
    return static_cast<unsigned char>(color >> 16);
}

struct TESEffectShader {
    unsigned char formAndTextures[0x50];
    int sourceBlend, blendOperation, depthCompare;
    unsigned Data_uiFillColor1;
    float fillFadeIn, fillHold, fillFadeOut, fillPersistentRatio;
    float fillPulseAmplitude, fillPulseFrequency, textureSpeedU, textureSpeedV;
    float edgeFalloff;
    unsigned Data_uiEdgeColor;
    float edgeFadeIn, edgeHold, edgeFadeOut, edgePersistentRatio;
    float edgePulseAmplitude, edgePulseFrequency, fillAlpha, edgeAlpha;
    int destinationBlend;
    unsigned char particleSettings[8];
    float alphaTest;
    unsigned char animationSettings[0x30];
    unsigned Data_uiFlags;
    float scaleU, scaleV;

    bool flag(unsigned bit) const { return ((Data_uiFlags >> bit) & 1) != 0; }
};

struct NiAVObject {
    unsigned char effectData[0xbc];
    float m_kWorldBound_m_fRadius;
};

struct BSEffectShaderData {
    unsigned uiRefCount;
    void* pNodeFilterFunction;
    NiPointer<NiTexture> fillTexture, spPaletteTexture, spBlockOutTexture;
    unsigned eTextureClampMode;
    NiColorA fill, RimColor;
    float fBaseFillScale, fillLevel, fBaseRimAlpha;
    NiPoint2 offset;
    float fUScale, fVScale;
    float fEdgeExponent, fBoundDiameter;
    unsigned eSrcBlend, eDestBlend, eZTestFunc;
    unsigned char ucAlphaTestRef;
    bool bGrayscaleToColor, bGrayscaleToAlpha, bIgnoreTextureAlpha, bBaseTextureProjectedUVs, bIgnoreBaseGeomTexAlpha, bLighting, bAlpha;
};

extern NiTexture* BSGraphics_gState_pDefaultTexEffectMap_m_pObject;
extern NiTexture* BSGraphics_gState_pDefaultTextureBlack_m_pObject;
extern unsigned BlendModeTranslate[], ZTestTranslate[];

void TESEffectShader_ResetEffectShaderData(const TESEffectShader& form, BSEffectShaderData& arData, NiAVObject* apObject,
                   NiTexture* apTex, NiTexture* apBlockOutTex, NiTexture* apPaletteTex)
{
    unsigned ufillColor = form.Data_uiFillColor1;
    unsigned uedgeColor = form.Data_uiEdgeColor;
    if (apTex)
        setTexture(arData.fillTexture, apTex);
    else
        setTexture(arData.fillTexture, BSGraphics_gState_pDefaultTexEffectMap_m_pObject);
    if ((form.flag(1) || form.flag(2)) && !apPaletteTex)
        apPaletteTex = BSGraphics_gState_pDefaultTextureBlack_m_pObject;
    if (apPaletteTex)
        setTexture(arData.spPaletteTexture, apPaletteTex);
    if (apBlockOutTex)
        setTexture(arData.spBlockOutTexture, apBlockOutTex);

    const float channelScale = 1.0f / 255.0f;
    arData.fill = NiColorA(red(ufillColor), green(ufillColor), blue(ufillColor), 0.0f) * channelScale;
    arData.RimColor = NiColorA(red(uedgeColor), green(uedgeColor), blue(uedgeColor), 0.0f) * channelScale;
    arData.fillLevel = form.fillFadeIn == 0.0f && form.fillHold == 0.0f ? form.fillAlpha : 0.0f;
    arData.fBaseRimAlpha = form.edgeFadeIn == 0.0f && form.edgeHold == 0.0f ? form.edgeAlpha : 0.0f;
    arData.offset.x = 0.0f;
    arData.offset.y = 0.0f;
    arData.fUScale = form.scaleU;
    arData.fVScale = form.scaleV;
    arData.fEdgeExponent = form.edgeFalloff;
    if (apObject)
        arData.fBoundDiameter = apObject->m_kWorldBound_m_fRadius * 2.0f;
    arData.eSrcBlend = BlendModeTranslate[form.sourceBlend];
    arData.eDestBlend = BlendModeTranslate[form.destinationBlend];
    arData.eZTestFunc = ZTestTranslate[form.depthCompare];
    arData.ucAlphaTestRef = static_cast<unsigned char>(form.alphaTest);
    arData.bGrayscaleToColor = form.flag(1);
    arData.bGrayscaleToAlpha = form.flag(2);
    arData.bIgnoreTextureAlpha = form.flag(6);
    arData.bBaseTextureProjectedUVs = form.flag(7);
    arData.bIgnoreBaseGeomTexAlpha = form.flag(8);
    arData.bLighting = form.flag(9);
    arData.bAlpha = form.flag(11);
    if (form.flag(4))
        arData.RimColor = NiColorA(red(uedgeColor) - 255.0f, green(uedgeColor) - 255.0f, blue(uedgeColor) - 255.0f, 0.0f) * channelScale;
    else
        arData.RimColor = NiColorA(red(uedgeColor), green(uedgeColor), blue(uedgeColor), 0.0f) * channelScale;
}
