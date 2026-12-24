// Functions of bsshader/shaders/BSSkyShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14287c1b0
namespace ns_BSSkyShaderProperty_PostLinkObject {
class NiStream;

// The memory context this thread files its allocations under.  src: PC_PDB_2019 (enum name)
enum MEM_CONTEXT
{
    MC_UNK_5A = 0x5A
};

// Files the thread's allocations under one memory context for the life of the scope.  src: PC_PDB_2019 (class name)
class AutoMemContext
{
public:
    // src: PC_PDB_2019 0x1400078e0
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

    uint32_t previous;
};
class NiTexture;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class BSFixedString {
public:
    const char* QString() const;
    uint32_t QLength() const;

    void* pData;
};

class NiObjectNET {
public:
    virtual void PostLinkObject(NiStream& stream);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

class NiProperty : public NiObjectNET {
};

class NiShadeProperty : public NiProperty {
};

class BSShaderProperty : public NiShadeProperty {
public:
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

class BSShaderManager {
public:
    static void GetTexture(const char* name, bool demand, NiPointer<NiTexture>& texture, bool normalMap, bool srgb, bool mipmaps);
};

class BSSkyShaderProperty : public BSShaderProperty {
public:
    virtual void PostLinkObject(NiStream& stream);

    uint64_t unk70;
    uint64_t unk78;
    NiPointer<NiTexture> spBaseTexture;   // +0x80
    uint64_t unk88;
    uint64_t unk90;
    BSFixedString BaseTextureName;        // +0x98
    uint64_t unkA0;
    uint32_t eSkyObjectType;              // +0xA8
};

// src: PC_PDB_2019 0x14287c1b0
void BSSkyShaderProperty::PostLinkObject(NiStream& stream)
{
    AutoMemContext context(MC_UNK_5A, false, 0, 0);
    NiObjectNET::PostLinkObject(stream);
    if (BaseTextureName.QLength() != 0 && eSkyObjectType != 3) {
        BSShaderManager::GetTexture(BaseTextureName.QString(), true, spBaseTexture, false, true, false);
    }
}
}   // namespace ns_BSSkyShaderProperty_PostLinkObject
