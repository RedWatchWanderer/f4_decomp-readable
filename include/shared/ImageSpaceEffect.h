#pragma once
#include "f4_common.h"
#include "shared/NiTArray.h"
#include "shared/NiTMallocInterface.h"

class ImageSpaceTexture;

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};
