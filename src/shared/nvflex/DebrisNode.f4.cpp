// Functions of shared/nvflex/DebrisNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"

// @f4 0x140265bd0
namespace ns_NVFlex_DebrisNode_ctor_void {
struct Object;
struct Type;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct Object
{
	void** pVtable;
	char pad08[0x138];
	Type* p140;
};

struct Type
{
	char pad00[0x8];
	volatile long u8;
};

extern Type* BSTSingletonSDMBase_pinstanceS_56;
extern char string_110[];
extern void* NVFlex_DebrisNode_vftable[];
void BSNiNode_ctor_void();
void NiObjectNET_SetName_NiObjectNET_2(Object*, const BSFixedString&);

Object* NVFlex_DebrisNode_ctor(Object* apThis)
{
	BSNiNode_ctor_void();
	apThis->pVtable = NVFlex_DebrisNode_vftable;
	Type* v0 = (Type*)BSTSingletonSDMBase_pinstanceS_56;
	apThis->p140 = v0;
	if (v0)
	{
	_InterlockedIncrement(&v0->u8);
	}
	NiObjectNET_SetName_NiObjectNET_2(apThis, BSFixedString((const char*)string_110));
	return apThis;
}
}   // namespace ns_NVFlex_DebrisNode_ctor_void

// @f4 0x140265cb0
namespace ns_NVFlex_DebrisNode_dtor {
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiNode;
class NiAVObject;


template<class T> class NiPointer {
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* m_pObject;
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};
class NiMatrix3 { public: float m_pEntry[3][4]; };
class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};
class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};
template<class T> class NiTArray {
public:
    virtual ~NiTArray();
    const T& GetAt(unsigned int i) const { return m_pBase[i]; }
    unsigned short GetSize() const { return m_usSize; }
    bool TryGet(unsigned int i, NiAVObject*& apOut) const {
        if (i >= m_usSize)
            return false;
        apOut = m_pBase[i].m_pObject;
        return true;
    }
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};
class NiNode : public NiAVObject {
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};
class BSNiNode : public NiNode {
public:
    virtual ~BSNiNode();
};
namespace NVFlex {
class DebrisInstanceManager : public NiObject {
public:
    void RemoveDebrisInstance(NiAVObject* apObject);
};
class DebrisNode : public BSNiNode {
public:
    virtual ~DebrisNode();
    NiPointer<DebrisInstanceManager> m_instanceManager;
};
}

// src: PDB 1.10.155
NVFlex::DebrisNode::~DebrisNode()
{
    NiAVObject* pChild = 0;
    for (unsigned int i = 0; m_kChildren.TryGet(i, pChild); ++i) {
        if (pChild)
            m_instanceManager.m_pObject->RemoveDebrisInstance(pChild);
    }
}
}   // namespace ns_NVFlex_DebrisNode_dtor
