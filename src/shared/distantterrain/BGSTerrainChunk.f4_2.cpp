// Functions of shared/distantterrain/BGSTerrainChunk in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x1407b90e0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BGSTerrainChunk_ctor {
#define NIPOINT3_SPECIAL_MEMBERS

extern __declspec(thread) int32_t etMemContextS_2;
extern uint32_t BGSTerrainChunk_iChunkCount;

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    void* pData;
};

extern uint32_t S19_BGSTerrainChunk;
extern BSFixedString chunkname_BGSTerrainChunk;
extern BSFixedString landname_BGSTerrainChunk;
extern BSFixedString watername_BGSTerrainChunk;
void atexit_BGSTerrainChunk_BGSTerrainChunk_chunkname();
void atexit_BGSTerrainChunk_BGSTerrainChunk_landname();
void atexit_BGSTerrainChunk_BGSTerrainChunk_watername();

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiNode;
class BSGeometry;
class BSMultiBoundNode;

class NiObject : public NiRefObject {
public:
    virtual const void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual NiNode* IsNiNode();
    virtual NiNode* IsSwitchNode();
    virtual NiNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;
    void* m_spControllers;
    void* m_pkExtra;
};

class NiTransform {
public:
    float m_Rotate[3][4];
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiAVObject : public NiObjectNET {
public:
    void SetLocalTranslate(const NiPoint3& arTranslate) { m_kLocal.m_Translate.x = arTranslate.x; m_kLocal.m_Translate.y = arTranslate.y; m_kLocal.m_Translate.z = arTranslate.z; }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    float m_kWorldBound[4];
    void* m_spCollisionObject;
    uint64_t m_uFlags;
    void* unk110;
    void* unk118;
};

class BSGeometry : public NiAVObject {
};

class NiNode : public NiAVObject {
public:
    uint32_t GetArrayCount() const { return m_usSize; }
    NiAVObject* GetAt(uint32_t auiIndex) const { return m_pBase[auiIndex]; }

    void* m_kChildrenVtbl;
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize2;
    uint16_t m_usSize;
    uint16_t m_usGrowBy;
    void* unk138;
};

class BSMultiBoundNode : public NiNode {
public:
    void SetCullingMode(uint32_t auiMode) { uiCullingMode = auiMode; }

    void* spMultiBound;
    uint32_t uiCullingMode;
};

class NiStream {
public:
    NiObject* GetObjectAt(uint32_t auiIndex) const { return m_kTopObjects[auiIndex]; }

    virtual ~NiStream();
    void* unk008[107];
    NiObject** m_kTopObjects;
};

class BSStream : public NiStream {
};

class BGSTerrainNode;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS_2;
        etMemContextS_2 = aiContext;
    }
    ~MemoryContextScope() { etMemContextS_2 = iPrevious; }

    int32_t iPrevious;
};

class BGSTerrainChunk {
public:
    BGSTerrainChunk(BGSTerrainNode* apNode, BSStream& arLoadedStream, int aiCellX, int aiCellY);

    BGSTerrainNode* pNode;
    NiPointer<BSGeometry> spLandMesh;
    NiPointer<BSMultiBoundNode> spWaterNode;
    NiPointer<BSMultiBoundNode> spNode;
    bool bDoneLoading;
    bool bAttached;
    bool bWaterAttached;
    bool bPrepared;
};

// src: PC_PDB_2019 0x1407b90e0
BGSTerrainChunk::BGSTerrainChunk(BGSTerrainNode* apNode, BSStream& arLoadedStream, int aiCellX, int aiCellY)
    : pNode(apNode), bDoneLoading(false), bAttached(false), bWaterAttached(false), bPrepared(false)
{
    ++BGSTerrainChunk_iChunkCount;
    MemoryContextScope scope(0x52);
    NiObject* pObject = arLoadedStream.GetObjectAt(0);
    // Q14: the three function-local statics (chunkname, landname, watername) written out by hand, because the shared
    // symbol map has no names for them or their guard yet
    if (!(S19_BGSTerrainChunk & 1)) {
        S19_BGSTerrainChunk |= 1;
        new (&chunkname_BGSTerrainChunk) BSFixedString("chunk");
        atexit(atexit_BGSTerrainChunk_BGSTerrainChunk_chunkname);
    }
    if (!(S19_BGSTerrainChunk & 2)) {
        S19_BGSTerrainChunk |= 2;
        new (&landname_BGSTerrainChunk) BSFixedString("land");
        atexit(atexit_BGSTerrainChunk_BGSTerrainChunk_landname);
    }
    if (!(S19_BGSTerrainChunk & 4)) {
        S19_BGSTerrainChunk |= 4;
        new (&watername_BGSTerrainChunk) BSFixedString("water");
        atexit(atexit_BGSTerrainChunk_BGSTerrainChunk_watername);
    }
    if (pObject->IsNiNode()) {
        spNode = static_cast<BSMultiBoundNode*>(arLoadedStream.GetObjectAt(0));
        spNode->SetLocalTranslate(NiPoint3(static_cast<float>(aiCellX << 12), static_cast<float>(aiCellY << 12), 0.0f));
        spNode->SetCullingMode(1);
        if (spNode->GetName() == chunkname_BGSTerrainChunk) {
            for (uint32_t i = 0; i < spNode->GetArrayCount(); ++i) {
                BSGeometry* pGeometry = spNode->GetAt(i)->IsGeometry();
                BSMultiBoundNode* pMultiBound = spNode->GetAt(i)->IsMultiBoundNode();
                const BSFixedString& name = pGeometry ? pGeometry->GetName() : pMultiBound->GetName();
                if (name == landname_BGSTerrainChunk)
                    spLandMesh = pGeometry;
                else if (name == watername_BGSTerrainChunk)
                    spWaterNode = pMultiBound;
            }
        }
    }
}
}   // namespace ns_BGSTerrainChunk_ctor
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
