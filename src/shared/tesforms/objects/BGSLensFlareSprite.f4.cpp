// Functions of shared/tesforms/objects/BGSLensFlareSprite in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1402f06b0
namespace ns_BSLensFlareSpriteRenderData_ctor {
// src: PC_PDB_2019 0x1402f06b0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern long NiRefObject_ms_uiObjects;

class NiRefObject
{
public:
    NiRefObject() : unk08(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct BSLensFlareSpriteData
{
    BSLensFlareSpriteData() : unk00((uint32_t)0x3f800000), unk04((uint32_t)0x3f800000), unk08((uint32_t)0x3f800000), unk0C((uint32_t)0x3dcccccd), unk10((uint32_t)0x3dcccccd), unk14((uint32_t)0x3f800000), unk18(0), unk1C((uint32_t)0x3f800000), unk20((uint32_t)0x1) {}

    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    uint32_t unk18;   // 18
    uint32_t unk1C;   // 1C
    uint32_t unk20;   // 20
    uint8_t pad24[0x4];
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    uint8_t data[0x8];
};

struct BSResource_RHandleType_BSResource_Entry_NiPointe_7fd5
{
    BSResource_RHandleType_BSResource_Entry_NiPointe_7fd5() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct NiPointer_NiTexture
{
    NiPointer_NiTexture() : unk00(0) {}

    uint64_t unk00;   // 00
};

class BSLensFlareSpriteRenderData : public NiRefObject
{
public:
    BSLensFlareSpriteRenderData();

    BSLensFlareSpriteData Data;   // 10 BSLensFlareSpriteData
    BSFixedString TextureName;   // 38
    BSResource_RHandleType_BSResource_Entry_NiPointe_7fd5 hTexture;   // 40 BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits> >
    NiPointer_NiTexture spLoadedTexture;   // 48 NiPointer<NiTexture>
};

BSLensFlareSpriteRenderData::BSLensFlareSpriteRenderData()
    : Data(), TextureName(), hTexture(), spLoadedTexture()
{
}
}   // namespace ns_BSLensFlareSpriteRenderData_ctor
