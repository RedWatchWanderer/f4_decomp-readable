// Functions of gamebryo/corelibs/nimain/NiSkinData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "NewOverloads.h"
#include "NiObject.h"
#include <string.h>

// @f4 0x141bcc810  gamebryo/corelibs/nimain/NiSkinData.cpp:255
struct NiBinaryStream {
    struct Methods {
        void* unknown[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    };

    const Methods* methods;
    size_t m_uiAbsoluteCurrentPos;

    template<class T>
    void Read(T& value) {
        m_uiAbsoluteCurrentPos += methods->read(this, &value, sizeof(value));
    }
};

struct NiStream {
    uint8_t streamHeader[0xc];
    char streamName[260];
    uint8_t headerState[0xf4];
    uint32_t m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    uint8_t objectState[0x8c];
    NiBinaryStream* m_pkIstr;
    uint8_t loadState[0x148];
    uint32_t m_uiLastError;
};

struct NiAllocator {
};


void NiObject_LoadBinary(NiObject*, NiStream&);
void NiTransform_LoadBinary(NiTransform*, NiStream&);
void NiBound_LoadBinary(NiBound*, NiStream&);
void NiStream_SetLastError(NiStream*, uint32_t);
int FormatTextBuffer(char* out, size_t length, const char* format, ...);
extern void (*NiMessageBox_ms_pfnMessageBox)(const char* message, const char* caption, bool);

struct BoneVertexWeight : NiAllocator {
    uint16_t m_usVert;
    float m_fWeight;
    BoneVertexWeight() : m_usVert(0), m_fWeight(0.0f) {}
};
struct BoneData;
void NiSkinData_BoneData_ctor(BoneData*);
struct BoneData : NiAllocator {
    NiTransform m_kSkinToBone;
    NiBound m_kBound;
    BoneVertexWeight* m_pkBoneVertData;
    uint16_t m_usVerts;
    BoneData() { NiSkinData_BoneData_ctor(this); }
};
struct NiSkinData : NiObject {
    NiTransform m_kRootParentToSkin;
    BoneData* m_pkBoneData;
    uint32_t m_uiBones;
    void LoadBinary(NiStream& kStream);
};

static_assert(sizeof(BoneData) == 0x60, "bone record stride");
static_assert(offsetof(NiStream, m_uiNifFileUserDefinedVersion) == 0x204, "user version offset");
static_assert(offsetof(NiStream, m_pkIstr) == 0x398, "input offset");
static_assert(offsetof(NiStream, m_uiLastError) == 0x4e8, "stream error offset");

// src: NiSkinData RTTI and stream virtual slot. The legacy diagnostics reference
// a named mesh exception and two constant format strings in the image.
void NiSkinData::LoadBinary(NiStream& kStream)
{
    NiObject_LoadBinary(this, kStream);
    NiTransform_LoadBinary(&m_kRootParentToSkin, kStream);
    kStream.m_pkIstr->Read(m_uiBones);
    m_pkBoneData = new BoneData[m_uiBones];
    unsigned char bBoneVertData;
    kStream.m_pkIstr->Read(bBoneVertData);

    if (kStream.m_uiNifFileUserDefinedVersion < 11 && !kStream.m_uiLastError && m_uiBones &&
        _stricmp(kStream.m_acFileName, "Meshes\\Creatures\\Rat\\mange.NIF") != 0) {
        NiStream_SetLastError(&kStream, 3);
        char error[512];
        if (*kStream.streamName)
            FormatTextBuffer(error, sizeof(error), "%s: %s contains old skin info and needs to be re-exported.", kStream.streamName, kStream.m_acFileName);
        else
            FormatTextBuffer(error, sizeof(error), "%s contains old skin info and needs to be re-exported.", kStream.m_acFileName);
        if (NiMessageBox_ms_pfnMessageBox)
            NiMessageBox_ms_pfnMessageBox(error, "Old Version", false);
    }

    for (uint32_t i = 0; i < m_uiBones; ++i) {
        BoneData& pkBoneData = m_pkBoneData[i];
        NiTransform_LoadBinary(&pkBoneData.m_kSkinToBone, kStream);
        NiBound_LoadBinary(&pkBoneData.m_kBound, kStream);
        kStream.m_pkIstr->Read(pkBoneData.m_usVerts);
        if (bBoneVertData) {
            pkBoneData.m_pkBoneVertData = new BoneVertexWeight[pkBoneData.m_usVerts];
            for (uint32_t v = 0; v < pkBoneData.m_usVerts; ++v) {
                BoneVertexWeight& pkBoneVertData = pkBoneData.m_pkBoneVertData[v];
                kStream.m_pkIstr->Read(pkBoneVertData.m_usVert);
                kStream.m_pkIstr->Read(pkBoneVertData.m_fWeight);
            }
        } else {
            pkBoneData.m_pkBoneVertData = 0;
        }
    }
}
