// Functions of bsshader/shaders/BSDFCompositeShaderEnvmapAccumulator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/TwoPointers.h"
#include "Setting.h"

// @f4 0x14289c7e0  bsshader/shaders/BSDFCompositeShaderEnvmapAccumulator.cpp:70
namespace ns_BSDFCompositeShaderEnvmapAccumulator_Kill {
extern unsigned __int64 BSDFCompositeShaderEnvmapAccumulator_pTextureArray;
extern unsigned __int64 BSDFCompositeShaderEnvmapAccumulator_sliceInfo;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned __int64 BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo;
extern unsigned __int64 BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd;
extern char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DecRef_Texture(void*, unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);

void BSDFCompositeShaderEnvmapAccumulator_Kill()
{
	if (BSDFCompositeShaderEnvmapAccumulator_pTextureArray)
	{
	BSGraphics_Renderer_DecRef_Texture(BSGraphics_gRenderer, BSDFCompositeShaderEnvmapAccumulator_pTextureArray);
	BSDFCompositeShaderEnvmapAccumulator_pTextureArray = 0;
	}
	unsigned __int64 oldSliceInfo = BSDFCompositeShaderEnvmapAccumulator_sliceInfo;
	if (oldSliceInfo)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)oldSliceInfo, false);
	BSDFCompositeShaderEnvmapAccumulator_sliceInfo = 0;
	}
	unsigned __int64 oldClaimedSliceInfo = BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo;
	if (oldClaimedSliceInfo)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)oldClaimedSliceInfo, false);
	BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo = 0;
	}
	unsigned __int64 v3 = BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd;
	if (v3)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v3, false);
	BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd = 0;
	}
}
}   // namespace ns_BSDFCompositeShaderEnvmapAccumulator_Kill

// @f4 0x14289c8e0  bsshader/shaders/BSDFCompositeShaderEnvmapAccumulator.cpp:100
namespace ns_BSDFCompositeShaderEnvmapAccumulator_FindIndexForTexture {
// src: PC_PDB_2019 0x14289c8e0 (BSShader/Shaders/BSDFCompositeShaderEnvmapAccumulator.cpp)
// BSDFCompositeShaderEnvmapAccumulator::FindIndexForTexture: finds the envmap slot holding the texture, or claims a
// free slot, or else the least recently used one (each slot is claimed through its interlocked use counter).
// Returns 0xff when no slot could be claimed.

namespace BSGraphics
{
    class Texture;
}

// One envmap slot.  Reasoned names.
struct EnvmapSlot
{
    BSGraphics::Texture* pTexture;   // 00
    unsigned int uiUnk08;            // 08
    unsigned int uiLastUsedFrame;    // 0c
};

extern unsigned int BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame_uValue_str;   // the number of envmap slots
extern EnvmapSlot* BSDFCompositeShaderEnvmapAccumulator_sliceInfo;    // the envmap slots
extern long* BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo;          // one claim counter per slot

class Texture
{
public:
    static unsigned int FindIndexForTexture(BSGraphics::Texture* apTexture);
};

unsigned int Texture::FindIndexForTexture(BSGraphics::Texture* apTexture)
{
    unsigned int maxNumberOfCubemapsPerFrameC = BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame_uValue_str;
    unsigned int bestAge = 0xffffffff;
    bool bfound = false;
    unsigned int bestIndex = 0xff;

    for (unsigned int i = 0; i < maxNumberOfCubemapsPerFrameC && !bfound; ++i) {
        BSGraphics::Texture* pTexture = BSDFCompositeShaderEnvmapAccumulator_sliceInfo[i].pTexture;
        if (apTexture == pTexture) {
            bfound = true;
            bestIndex = i;
        } else if (pTexture == 0) {
            if (_InterlockedIncrement(&BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo[i]) == 1) {
                bfound = true;
                bestIndex = i;
            }
        } else if (BSDFCompositeShaderEnvmapAccumulator_sliceInfo[i].uiLastUsedFrame < bestAge) {
            if (_InterlockedIncrement(&BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo[i]) == 1) {
                if (bestIndex < maxNumberOfCubemapsPerFrameC)
                    _InterlockedExchange(&BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo[bestIndex], 0);
                bestAge = BSDFCompositeShaderEnvmapAccumulator_sliceInfo[i].uiLastUsedFrame;
                bestIndex = i;
            }
        }
    }

    return bestIndex;
}
}   // namespace ns_BSDFCompositeShaderEnvmapAccumulator_FindIndexForTexture

// @f4 0x14289c9f0  bsshader/shaders/BSDFCompositeShaderEnvmapAccumulator.cpp:160
namespace ns_BSDFCompositeShaderEnvmapAccumulator_AssignUsedTexture {
namespace BSGraphics
{
    class Texture
    {
    public:
        void* pSRView;
        void* pTexture2D;
        void* pUAView;
        void* pStreamData;
        void* pRequestEventToWait;
        uint16_t field28;
        uint16_t field2a;
        uint8_t field2c;
        uint8_t field2d;
        uint8_t field2e;
        uint8_t field2f;
        uint8_t pad30[8];
        uint32_t uiRefCount;
        uint32_t uiCreationFrame;
        uint8_t uiMinLOD;
        uint8_t uiDegradeLevel;
        uint8_t usDesiredDegradeLevel;
        uint8_t usFlags;
    };

    class Renderer
    {
    public:
        void IncRef(Texture* apTexture);
        static bool CheckCompatibleWithArray(Texture const* apTexture, Texture const* apOther);
    };
}

struct BSDFCompositeShaderEnvmapAccumulator_BSCubeMapSliceInfo
{
    BSGraphics::Texture* pTexture;
    uint32_t uiCreationFrame;
    uint32_t uiLastUsed;
};

extern BSGraphics::Texture* BSDFCompositeShaderEnvmapAccumulator_pTextureArray;
extern BSDFCompositeShaderEnvmapAccumulator_BSCubeMapSliceInfo* BSDFCompositeShaderEnvmapAccumulator_sliceInfo;
extern uint32_t* BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd;
extern uint32_t BSDFCompositeShaderEnvmapAccumulator_firstTextureAddedCount;
extern uint32_t BSDFCompositeShaderEnvmapAccumulator_currentTextureIdxValue;
extern uint32_t BSShaderManager_St_uiFrameCount;
extern BSGraphics::Renderer BSGraphics_gRenderer;

extern "C" unsigned int BSDFCompositeShaderEnvmapAccumulator_FindIndexForTexture(BSGraphics::Texture* apTexture);

class Texture
{
public:
    static unsigned int AssignUsedTexture(BSGraphics::Texture* apTexture);
};

// src: PC_PDB_2019 0x14289c9f0
unsigned int Texture::AssignUsedTexture(BSGraphics::Texture* apTexture)
{
    unsigned int result = 0xff;
    if (apTexture != 0)
    {
        BSGraphics::Texture* current = BSDFCompositeShaderEnvmapAccumulator_pTextureArray;
        unsigned int guard = 1;
        bool bIsCompatible;

        if (current != 0)
        {
            bIsCompatible = apTexture->field28 == current->field28 &&
                      apTexture->field2a == current->field2a &&
                      apTexture->field2d == current->field2d &&
                      apTexture->field2e == current->field2e &&
                      apTexture->field2c >= current->field2c;
        }
        else
        {
            unsigned int previous = static_cast<unsigned int>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&BSDFCompositeShaderEnvmapAccumulator_firstTextureAddedCount), static_cast<long>(guard))) + 1;
            if (previous > guard)
            {
                uint32_t index = BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd[0];
                BSDFCompositeShaderEnvmapAccumulator_BSCubeMapSliceInfo* candidateEntry = &BSDFCompositeShaderEnvmapAccumulator_sliceInfo[index];
                BSGraphics::Texture* curTexture = candidateEntry->pTexture;
                if (curTexture != 0)
                    bIsCompatible = BSGraphics::Renderer::CheckCompatibleWithArray(apTexture, curTexture);
                else
                    bIsCompatible = apTexture->field2a == 0x80;
            }
            else
            {
                bIsCompatible = apTexture->field2a == 0x80;
            }
        }

        BSDFCompositeShaderEnvmapAccumulator_firstTextureAddedCount = guard;

        if (bIsCompatible)
        {
            unsigned int index = BSDFCompositeShaderEnvmapAccumulator_FindIndexForTexture(apTexture);
            result = index;
            if (index != 0xff)
            {
                BSDFCompositeShaderEnvmapAccumulator_BSCubeMapSliceInfo* cur = &BSDFCompositeShaderEnvmapAccumulator_sliceInfo[index];
                cur->uiLastUsed = BSShaderManager_St_uiFrameCount;
                if (cur->pTexture != apTexture || cur->uiCreationFrame != apTexture->uiRefCount)
                {
                    BSGraphics_gRenderer.IncRef(apTexture);
                    cur->pTexture = apTexture;
                    cur->uiCreationFrame = apTexture->uiRefCount;
                    unsigned int slot = static_cast<unsigned int>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&BSDFCompositeShaderEnvmapAccumulator_currentTextureIdxValue), static_cast<long>(guard)));
                    BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd[slot] = index;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSDFCompositeShaderEnvmapAccumulator_AssignUsedTexture

// @f4 0x14289cb60  bsshader/shaders/BSDFCompositeShaderEnvmapAccumulator.cpp:219
namespace ns_BSDFCompositeShaderEnvmapAccumulator_CopyPendingTexturesToArray {
namespace BSGraphics
{
    class Texture;

    class Renderer
    {
    public:
        void IncRef(Texture* texture);
        void DecRef(Texture* texture);
        Texture* CreateTextureArrayEmpty(Texture* texture, unsigned int count);
        void AddTextureToArray(Texture* texture, Texture* array, unsigned int slot);
    };
}

// Each pending entry occupies one sixteen-byte slot in the accumulator's table.
struct EnvmapSlot
{
    BSGraphics::Texture* texture;
    unsigned int sourceId;
    unsigned int stamp;
};

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern unsigned int BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame_uValue_str;
extern unsigned int BSDFCompositeShaderEnvmapAccumulator_currentTextureIdxValue;
extern BSGraphics::Texture* BSDFCompositeShaderEnvmapAccumulator_pTextureArray;
extern unsigned int* BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd;
extern EnvmapSlot* BSDFCompositeShaderEnvmapAccumulator_sliceInfo;
extern volatile long* BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo;

namespace BSDFCompositeShaderEnvmapAccumulator
{
    void CopyPendingTexturesToArray()  // src: PC_PDB_2019 0x14289cb60
    {
        const unsigned int maxNumberOfCubemapsPerFrameC = BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame_uValue_str;
        const unsigned int nbTexturesToAdd = BSDFCompositeShaderEnvmapAccumulator_currentTextureIdxValue;

        if (nbTexturesToAdd)
        {
            if (!BSDFCompositeShaderEnvmapAccumulator_pTextureArray)
            {
                BSGraphics::Texture* firstTexture = BSDFCompositeShaderEnvmapAccumulator_sliceInfo[BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd[0]].texture;
                BSDFCompositeShaderEnvmapAccumulator_pTextureArray = BSGraphics_gRenderer.CreateTextureArrayEmpty(firstTexture, maxNumberOfCubemapsPerFrameC);
                BSGraphics_gRenderer.IncRef(BSDFCompositeShaderEnvmapAccumulator_pTextureArray);
            }

            for (unsigned int i = 0; i < nbTexturesToAdd; ++i)
            {
                const unsigned int index = BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd[i];
                BSGraphics::Texture* curTexture = BSDFCompositeShaderEnvmapAccumulator_sliceInfo[index].texture;
                BSGraphics_gRenderer.AddTextureToArray(curTexture, BSDFCompositeShaderEnvmapAccumulator_pTextureArray, index * 6);
                BSGraphics_gRenderer.DecRef(curTexture);
            }

            BSDFCompositeShaderEnvmapAccumulator_currentTextureIdxValue = 0;
        }

        for (unsigned int i = 0; i < maxNumberOfCubemapsPerFrameC; ++i)
            _InterlockedExchange(&BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo[i], 0);
    }
}
}   // namespace ns_BSDFCompositeShaderEnvmapAccumulator_CopyPendingTexturesToArray

// @f4 0x14289cc80  bsshader/shaders/BSDFCompositeShaderEnvmapAccumulator.cpp:258
namespace BSGraphics { class Texture; }
extern BSGraphics::Texture* BSDFCompositeShaderEnvmapAccumulator_pTextureArray;

void* BSDFCompositeShaderEnvmapAccumulator_GetTextureArray()
{
    return BSDFCompositeShaderEnvmapAccumulator_pTextureArray;
}

// @f4 0x14289cc90  bsshader/shaders/BSDFCompositeShaderEnvmapAccumulator.cpp:35
TwoPointers* BSDFCompositeShaderEnvmapAccumulator_BSCubeMapSliceInfo_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}

// @f4 0x14289cca0
struct Obj {
    int Value;
};

void BSTAtomicValue_unsigned_int_default_ctor_closure(Obj* self) { self->Value = 0; }

// @f4 0x14289ccb0  bsgraphics/win32/BSGraphicsRenderer.inl:617
namespace BSGraphics {
struct Texture {
    uint8_t unk00[0x28];
    uint16_t Header_uiHeight;
    uint16_t field2a;
    uint8_t field2c;
    uint8_t field2d;
    uint8_t field2e;
};
}

bool BSGraphics_Renderer_CheckCompatibleWithArray(const BSGraphics::Texture* apSrcTexture, const BSGraphics::Texture* apArray)
{
    if (apSrcTexture->Header_uiHeight != apArray->Header_uiHeight || apSrcTexture->field2a != apArray->field2a) return false;
    if (apSrcTexture->field2d != apArray->field2d)
        return false;
    if (apSrcTexture->field2e != apArray->field2e || apSrcTexture->field2c < apArray->field2c) return false;
    return true;
}

// @f4 0x142b4f5c0  bsshader/shaders/BSDFCompositeShaderEnvmapAccumulator.cpp:25


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame;   // INISetting "iMaxNumberOfCubemapsPerFrame:Display"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxNumberOfCubemapsPerFrame:Display": registers it with the INISettingCollection.
// src: STRING "iMaxNumberOfCubemapsPerFrame:Display" (the key of the setting at BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame)
void InitINISetting_iMaxNumberOfCubemapsPerFrame_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame);
}

// @f4 0x142c0b670
namespace ns_atexit_BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iMaxNumberOfCubemapsPerFrame:Display" (the key of the setting at BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame)
void DestroyINISetting_iMaxNumberOfCubemapsPerFrame_Display()
{
	BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame));
	Setting_dtor(&BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame);
}
}   // namespace ns_atexit_BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame
