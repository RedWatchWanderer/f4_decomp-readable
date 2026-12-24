// Functions of game/interface/UI3DSceneManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1412b6330
namespace ns_UI3DSceneManager_CreateUICamera {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
class ShadowSceneNode;

extern float fDefaultFOV_uValue_str;
extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS_2) {
    etMemContextS_2 = category;
  }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

class NiMemObject {
public:
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
  }
};

class NiRefObject : public NiMemObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *rhs) {
    if (ptr != rhs) {
      T *old = ptr;
      if (rhs)
        _InterlockedIncrement(&rhs->refCount);
      ptr = rhs;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  T *operator->() const { return ptr; }
};

class NiCamera : public NiRefObject {
public:
  NiCamera();
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 16, true);
  }
  char cameraData[0x17c - 0x10];
  float m_fMinNearPlaneDist, m_fMaxFarNearRatio;
  struct Rect {
    float left, right, top, bottom;
    Rect(float l, float r, float t, float b)
        : left(l), right(r), top(t), bottom(b) {}
  } kPort;
  float m_fLODAdjust;
  char tail[8];
};

enum BATCHRENDERER_CREATION_MODE { BCM_DEFAULT = 0x63 };
class BSShaderAccumulator : public NiRefObject {
public:
  BSShaderAccumulator(BATCHRENDERER_CREATION_MODE aeMode);
  char renderData[0x558 - 0x10];
  ShadowSceneNode *pActiveShadowSceneNode;
  unsigned eRenderMode;
  char renderState[0x590 - 0x564];
};

class BSCullingProcess : public NiMemObject {
public:
  BSCullingProcess(class NiVisibleArray *);
  char cullingState[0x18];
  NiCamera *pCamera;
  char planes[0x1a0 - 0x20];
};
class NiNode : public NiMemObject {
public:
  static void *operator new(size_t n) throw() {
    return NiCamera::operator new(n);
  }
  NiNode(unsigned);
  char objects[0x140];
};
class ShadowSceneNode : public NiMemObject {
public:
  static void *operator new(size_t n) throw() {
    return NiCamera::operator new(n);
  }
  ShadowSceneNode(unsigned, unsigned);
  struct Methods {
    void *nodeMethods[58];
    void (*AttachChild)(ShadowSceneNode *, NiNode *, bool);
  };
  Methods *methods;
  char nodeData[0x224 - 8];
  unsigned char cSceneGraphIndex;
  char lighting[0x330 - 0x225];
};
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};
class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned Flags;
  unsigned RenderObjects;
  unsigned FadeNodeDepth;
  NiUpdateData()
      : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
class UI3DSceneManager {
public:
  void *scene;
  BSCullingProcess *p3dInterfaceCullingProcess;
  NiPointer<BSShaderAccumulator> sp3dInterfaceAccum;
  NiPointer<NiCamera> spUICamera;
  BSSpinLock ScenegraphLock;
  ShadowSceneNode *pShadowNode;
  NiNode *pSchemeParentNodesA[8];
  void SetCameraFOV(float);
  void CreateUICamera();
};
extern bool NiCamera_LookAtWorldPoint(NiCamera *, const NiPoint3 &, const NiPoint3 &);
extern void NiAVObject_Update(NiCamera *, NiUpdateData &);
extern void BSCullingProcess_SetAccumulator(BSCullingProcess *, BSShaderAccumulator *);
extern void BSShaderManager_SetShadowSceneNode(int, ShadowSceneNode *);
// src: PC_PDB_2019 0x1412b6330
void UI3DSceneManager::CreateUICamera() {
  MemoryContext context(0x42);
  spUICamera = new NiCamera;
  spUICamera->kPort = NiCamera::Rect(0, 1, 1, 0);
  SetCameraFOV(fDefaultFOV_uValue_str);

  NiCamera_LookAtWorldPoint(spUICamera.ptr, NiPoint3(0, -1, 0), NiPoint3(0, 0, 1));
  NiCamera *camera = spUICamera.ptr;
  camera->m_fMinNearPlaneDist = 1;
  NiUpdateData UpdateData2;
  NiAVObject_Update(camera, UpdateData2);
  spUICamera->m_fLODAdjust = 0;
  p3dInterfaceCullingProcess = new BSCullingProcess(0);
  sp3dInterfaceAccum = new BSShaderAccumulator(BCM_DEFAULT);
  BSCullingProcess_SetAccumulator(p3dInterfaceCullingProcess, sp3dInterfaceAccum.ptr);
  p3dInterfaceCullingProcess->pCamera = spUICamera.ptr;
  sp3dInterfaceAccum->eRenderMode = 0x18;
  ShadowSceneNode *shadow = new ShadowSceneNode(8, 8);
  pShadowNode = shadow;
  shadow->cSceneGraphIndex = 1;
  BSShaderManager_SetShadowSceneNode(1, shadow);
  sp3dInterfaceAccum->pActiveShadowSceneNode = pShadowNode;
  for (unsigned i = 0; i < 8; ++i) {
    NiNode *node = new NiNode(0);
    pShadowNode->methods->AttachChild(pShadowNode, node, true);
    pSchemeParentNodesA[i] = node;
  }
}
}   // namespace ns_UI3DSceneManager_CreateUICamera

// @f4 0x1412b6710
namespace ns_UI3DSceneManager_AttachChild_NiAVObject_INTERFACE_LIGHT_SCHEME {
class NiAVObject;

enum INTERFACE_LIGHT_SCHEME {};

class NiNode {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // +0x1d0
};

class UI3DSceneManager {
public:
    void AttachChild(NiAVObject* apNewChild, INTERFACE_LIGHT_SCHEME aeLightScheme);

    uint8_t unk00[0x20];
    BSSpinLock lock;                  // +0x20
    uint64_t unk28;
    NiNode* sceneRoots[8];            // +0x30, one per light scheme
};

// src: PC_PDB_2019 0x1412b6710
// Attaches the child under the root of light schemes 1-7, under the manager's lock.
void UI3DSceneManager::AttachChild(NiAVObject* apNewChild, INTERFACE_LIGHT_SCHEME aeLightScheme)
{
    BSAutoLock<BSSpinLock> guard(lock);
    if (static_cast<uint32_t>(aeLightScheme - 1) <= 6) {
        sceneRoots[aeLightScheme]->AttachChild(apNewChild, true);
    }
}
}   // namespace ns_UI3DSceneManager_AttachChild_NiAVObject_INTERFACE_LIGHT_SCHEME

// @f4 0x1412b7170
namespace ns_UI3DSceneManager_SetVatsEffectCamera {
// src: PC_PDB_2019 0x1412b7170

// The reference-counted head of every engine object: its virtual table, the
// destroy slot the counts reach through it, and the count itself.
class NiRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis();

	void IncRefCount()
	{
		_InterlockedIncrement(&m_uiRefCount);
	}

	void DecRefCount()
	{
		if (_InterlockedDecrement(&m_uiRefCount) == 0)
			DeleteThis();
	}

	volatile long m_uiRefCount;   // +0x8
};

class NiCamera : public NiRefObject
{
};

class BSShaderAccumulator;

// A counted pointer: holding one adds a reference, dropping it removes one.
template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}

	NiPointer(const NiPointer& aCopy)
	{
		T* pObject = aCopy.m_pObject;
		if (pObject)
			pObject->IncRefCount();
		m_pObject = pObject;
	}

	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}

	operator T*() const
	{
		return m_pObject;
	}

	T* m_pObject;
};

class VatsEffectControl
{
public:
	static void SetCustomCamera(NiCamera* apCamera);
};

// The singleton base: the static buffer the manager is allocated in.
class BSTSingletonSDMBase
{
public:
	void* m_pStaticBuffer;   // +0x0
};

// The manager that draws the interface: the culling process it owns, the
// accumulator it renders through and the camera that accumulator looks from.
class UI3DSceneManager : public BSTSingletonSDMBase
{
public:
	void SetVatsEffectCamera(bool abReset);

	void*                             m_p3dInterfaceCullingProcess;   // +0x8
	NiPointer<BSShaderAccumulator>    m_sp3dInterfaceAccum;          // +0x10
	NiPointer<NiCamera>               m_spUICamera;                  // +0x18
};

void UI3DSceneManager::SetVatsEffectCamera(bool abReset)
{
	VatsEffectControl::SetCustomCamera(abReset ? NiPointer<NiCamera>() : m_spUICamera);
}
}   // namespace ns_UI3DSceneManager_SetVatsEffectCamera

// @f4 0x142ad0290
namespace ns_init_fBackgroundScreenLight3Z {
// src: PC_PDB_2019 0x142ad0290: fBackgroundScreenLight3Z. One definition, two functions: its dynamic initializer 0x142ad0290 and its atexit
// destructor 0x142bf5f80.
SettingT<INISettingCollection> fBackgroundScreenLight3Z("fBackgroundScreenLight3Z:Interface", -96.0f);
}   // namespace ns_init_fBackgroundScreenLight3Z

// @f4 0x142bf5bc0
namespace ns_atexit_fBackgroundScreenLight2DiffuseColorB {
// src: PC_PDB_2019 0x142acfc00: fBackgroundScreenLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acfc00 and its atexit
// destructor 0x142bf5bc0.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorB("fBackgroundScreenLight2DiffuseColorB:Interface", 0.8f);
}   // namespace ns_atexit_fBackgroundScreenLight2DiffuseColorB

// @f4 0x142bf5c00
namespace ns_atexit_fBackgroundScreenLight2DiffuseColorG {
// src: PC_PDB_2019 0x142acfc70: fBackgroundScreenLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acfc70 and its atexit
// destructor 0x142bf5c00.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorG("fBackgroundScreenLight2DiffuseColorG:Interface", 0.81f);
}   // namespace ns_atexit_fBackgroundScreenLight2DiffuseColorG

// @f4 0x142bf5c40
namespace ns_atexit_fBackgroundScreenLight2DiffuseColorR {
// src: PC_PDB_2019 0x142acfce0: fBackgroundScreenLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acfce0 and its atexit
// destructor 0x142bf5c40.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorR("fBackgroundScreenLight2DiffuseColorR:Interface", 0.7f);
}   // namespace ns_atexit_fBackgroundScreenLight2DiffuseColorR

// @f4 0x142bf5c80
namespace ns_atexit_fBackgroundScreenLight2DimmerValue {
// src: PC_PDB_2019 0x142acfd50: fBackgroundScreenLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142acfd50 and its atexit
// destructor 0x142bf5c80.
SettingT<INISettingCollection> fBackgroundScreenLight2DimmerValue("fBackgroundScreenLight2DimmerValue:Interface", 3.0f);
}   // namespace ns_atexit_fBackgroundScreenLight2DimmerValue

// @f4 0x142bf5cc0
namespace ns_atexit_fBackgroundScreenLight2Radius {
// src: PC_PDB_2019 0x142acfdc0: fBackgroundScreenLight2Radius. One definition, two functions: its dynamic initializer 0x142acfdc0 and its atexit
// destructor 0x142bf5cc0.
SettingT<INISettingCollection> fBackgroundScreenLight2Radius("fBackgroundScreenLight2Radius:Interface", 1024.0f);
}   // namespace ns_atexit_fBackgroundScreenLight2Radius

// @f4 0x142bf5d00
namespace ns_atexit_fBackgroundScreenLight2X {
// src: PC_PDB_2019 0x142acfe30: fBackgroundScreenLight2X. One definition, two functions: its dynamic initializer 0x142acfe30 and its atexit
// destructor 0x142bf5d00.
SettingT<INISettingCollection> fBackgroundScreenLight2X("fBackgroundScreenLight2X:Interface", 160.0f);
}   // namespace ns_atexit_fBackgroundScreenLight2X

// @f4 0x142bf5d40
namespace ns_atexit_fBackgroundScreenLight2Y {
// src: PC_PDB_2019 0x142acfea0: fBackgroundScreenLight2Y. One definition, two functions: its dynamic initializer 0x142acfea0 and its atexit
// destructor 0x142bf5d40.
SettingT<INISettingCollection> fBackgroundScreenLight2Y("fBackgroundScreenLight2Y:Interface", 96.0f);
}   // namespace ns_atexit_fBackgroundScreenLight2Y

// @f4 0x142bf5d80
namespace ns_atexit_fBackgroundScreenLight2Z {
// src: PC_PDB_2019 0x142acff10: fBackgroundScreenLight2Z. One definition, two functions: its dynamic initializer 0x142acff10 and its atexit
// destructor 0x142bf5d80.
SettingT<INISettingCollection> fBackgroundScreenLight2Z("fBackgroundScreenLight2Z:Interface", 160.0f);
}   // namespace ns_atexit_fBackgroundScreenLight2Z

// @f4 0x142bf5dc0
namespace ns_atexit_fBackgroundScreenLight3DiffuseColorB {
// src: PC_PDB_2019 0x142acff80: fBackgroundScreenLight3DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acff80 and its atexit
// destructor 0x142bf5dc0.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorB("fBackgroundScreenLight3DiffuseColorB:Interface", 1.0f);
}   // namespace ns_atexit_fBackgroundScreenLight3DiffuseColorB

// @f4 0x142bf5e00
namespace ns_atexit_fBackgroundScreenLight3DiffuseColorG {
// src: PC_PDB_2019 0x142acfff0: fBackgroundScreenLight3DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acfff0 and its atexit
// destructor 0x142bf5e00.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorG("fBackgroundScreenLight3DiffuseColorG:Interface", 1.0f);
}   // namespace ns_atexit_fBackgroundScreenLight3DiffuseColorG

// @f4 0x142bf5e40
namespace ns_atexit_fBackgroundScreenLight3DiffuseColorR {
// src: PC_PDB_2019 0x142ad0060: fBackgroundScreenLight3DiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0060 and its atexit
// destructor 0x142bf5e40.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorR("fBackgroundScreenLight3DiffuseColorR:Interface", 1.0f);
}   // namespace ns_atexit_fBackgroundScreenLight3DiffuseColorR

// @f4 0x142bf5e80
namespace ns_atexit_fBackgroundScreenLight3DimmerValue {
// src: PC_PDB_2019 0x142ad00d0: fBackgroundScreenLight3DimmerValue. One definition, two functions: its dynamic initializer 0x142ad00d0 and its atexit
// destructor 0x142bf5e80.
SettingT<INISettingCollection> fBackgroundScreenLight3DimmerValue("fBackgroundScreenLight3DimmerValue:Interface", 0.1f);
}   // namespace ns_atexit_fBackgroundScreenLight3DimmerValue

// @f4 0x142bf5ec0
namespace ns_atexit_fBackgroundScreenLight3Radius {
// src: PC_PDB_2019 0x142ad0140: fBackgroundScreenLight3Radius. One definition, two functions: its dynamic initializer 0x142ad0140 and its atexit
// destructor 0x142bf5ec0.
SettingT<INISettingCollection> fBackgroundScreenLight3Radius("fBackgroundScreenLight3Radius:Interface", 1024.0f);
}   // namespace ns_atexit_fBackgroundScreenLight3Radius

// @f4 0x142bf5f00
namespace ns_atexit_fBackgroundScreenLight3X {
// src: PC_PDB_2019 0x142ad01b0: fBackgroundScreenLight3X. One definition, two functions: its dynamic initializer 0x142ad01b0 and its atexit
// destructor 0x142bf5f00.
SettingT<INISettingCollection> fBackgroundScreenLight3X("fBackgroundScreenLight3X:Interface", 128.0f);
}   // namespace ns_atexit_fBackgroundScreenLight3X

// @f4 0x142bf5f40
namespace ns_atexit_fBackgroundScreenLight3Y {
// src: PC_PDB_2019 0x142ad0220: fBackgroundScreenLight3Y. One definition, two functions: its dynamic initializer 0x142ad0220 and its atexit
// destructor 0x142bf5f40.
SettingT<INISettingCollection> fBackgroundScreenLight3Y("fBackgroundScreenLight3Y:Interface", -160.0f);
}   // namespace ns_atexit_fBackgroundScreenLight3Y

// @f4 0x142bf5f80
namespace ns_atexit_fBackgroundScreenLight3Z {
// src: PC_PDB_2019 0x142ad0290: fBackgroundScreenLight3Z. One definition, two functions: its dynamic initializer 0x142ad0290 and its atexit
// destructor 0x142bf5f80.
SettingT<INISettingCollection> fBackgroundScreenLight3Z("fBackgroundScreenLight3Z:Interface", -96.0f);
}   // namespace ns_atexit_fBackgroundScreenLight3Z

// @f4 0x142bf5fc0
namespace ns_atexit_fBackgroundScreenLightDiffuseColorB {
// src: PC_PDB_2019 0x142ad0300: fBackgroundScreenLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0300 and its atexit
// destructor 0x142bf5fc0.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorB("fBackgroundScreenLightDiffuseColorB:Interface", 0.82f);
}   // namespace ns_atexit_fBackgroundScreenLightDiffuseColorB

// @f4 0x142bf6000
namespace ns_atexit_fBackgroundScreenLightDiffuseColorG {
// src: PC_PDB_2019 0x142ad0370: fBackgroundScreenLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0370 and its atexit
// destructor 0x142bf6000.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorG("fBackgroundScreenLightDiffuseColorG:Interface", 0.96f);
}   // namespace ns_atexit_fBackgroundScreenLightDiffuseColorG

// @f4 0x142bf6040
namespace ns_atexit_fBackgroundScreenLightDiffuseColorR {
// src: PC_PDB_2019 0x142ad03e0: fBackgroundScreenLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad03e0 and its atexit
// destructor 0x142bf6040.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorR("fBackgroundScreenLightDiffuseColorR:Interface", 0.96f);
}   // namespace ns_atexit_fBackgroundScreenLightDiffuseColorR

// @f4 0x142bf6080
namespace ns_atexit_fBackgroundScreenLightDimmerValue {
// src: PC_PDB_2019 0x142ad0450: fBackgroundScreenLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad0450 and its atexit
// destructor 0x142bf6080.
SettingT<INISettingCollection> fBackgroundScreenLightDimmerValue("fBackgroundScreenLightDimmerValue:Interface", 1.6f);
}   // namespace ns_atexit_fBackgroundScreenLightDimmerValue

// @f4 0x142bf60c0
namespace ns_atexit_fBackgroundScreenLightRadius {
// src: PC_PDB_2019 0x142ad04c0: fBackgroundScreenLightRadius. One definition, two functions: its dynamic initializer 0x142ad04c0 and its atexit
// destructor 0x142bf60c0.
SettingT<INISettingCollection> fBackgroundScreenLightRadius("fBackgroundScreenLightRadius:Interface", 1500.0f);
}   // namespace ns_atexit_fBackgroundScreenLightRadius

// @f4 0x142bf6100
namespace ns_atexit_fBackgroundScreenLightX {
// src: PC_PDB_2019 0x142ad0530: fBackgroundScreenLightX. One definition, two functions: its dynamic initializer 0x142ad0530 and its atexit
// destructor 0x142bf6100.
SettingT<INISettingCollection> fBackgroundScreenLightX("fBackgroundScreenLightX:Interface", -160.0f);
}   // namespace ns_atexit_fBackgroundScreenLightX

// @f4 0x142bf6140
namespace ns_atexit_fBackgroundScreenLightY {
// src: PC_PDB_2019 0x142ad05a0: fBackgroundScreenLightY. One definition, two functions: its dynamic initializer 0x142ad05a0 and its atexit
// destructor 0x142bf6140.
SettingT<INISettingCollection> fBackgroundScreenLightY("fBackgroundScreenLightY:Interface", -160.0f);
}   // namespace ns_atexit_fBackgroundScreenLightY

// @f4 0x142bf6180
namespace ns_atexit_fBackgroundScreenLightZ {
// src: PC_PDB_2019 0x142ad0610: fBackgroundScreenLightZ. One definition, two functions: its dynamic initializer 0x142ad0610 and its atexit
// destructor 0x142bf6180.
SettingT<INISettingCollection> fBackgroundScreenLightZ("fBackgroundScreenLightZ:Interface", 128.0f);
}   // namespace ns_atexit_fBackgroundScreenLightZ

// @f4 0x142bf61c0
namespace ns_atexit_fLockpickLightDiffuseColorB {
// src: PC_PDB_2019 0x142ad0680: fLockpickLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0680 and its atexit
// destructor 0x142bf61c0.
SettingT<INISettingCollection> fLockpickLightDiffuseColorB("fLockpickLightDiffuseColorB:Interface", 0.83f);
}   // namespace ns_atexit_fLockpickLightDiffuseColorB

// @f4 0x142bf6200
namespace ns_atexit_fLockpickLightDiffuseColorG {
// src: PC_PDB_2019 0x142ad06f0: fLockpickLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad06f0 and its atexit
// destructor 0x142bf6200.
SettingT<INISettingCollection> fLockpickLightDiffuseColorG("fLockpickLightDiffuseColorG:Interface", 0.95f);
}   // namespace ns_atexit_fLockpickLightDiffuseColorG

// @f4 0x142bf6240
namespace ns_atexit_fLockpickLightDiffuseColorR {
// src: PC_PDB_2019 0x142ad0760: fLockpickLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0760 and its atexit
// destructor 0x142bf6240.
SettingT<INISettingCollection> fLockpickLightDiffuseColorR("fLockpickLightDiffuseColorR:Interface", 0.98f);
}   // namespace ns_atexit_fLockpickLightDiffuseColorR

// @f4 0x142bf6280
namespace ns_atexit_fLockpickLightDimmerValue {
// src: PC_PDB_2019 0x142ad07d0: fLockpickLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad07d0 and its atexit
// destructor 0x142bf6280.
SettingT<INISettingCollection> fLockpickLightDimmerValue("fLockpickLightDimmerValue:Interface", 1.75f);
}   // namespace ns_atexit_fLockpickLightDimmerValue

// @f4 0x142bf62c0
namespace ns_atexit_fLockpickLightRadius {
// src: PC_PDB_2019 0x142ad0840: fLockpickLightRadius. One definition, two functions: its dynamic initializer 0x142ad0840 and its atexit
// destructor 0x142bf62c0.
SettingT<INISettingCollection> fLockpickLightRadius("fLockpickLightRadius:Interface", 400.0f);
}   // namespace ns_atexit_fLockpickLightRadius

// @f4 0x142bf6300
namespace ns_atexit_fLockpickLightX {
// src: PC_PDB_2019 0x142ad08b0: fLockpickLightX. One definition, two functions: its dynamic initializer 0x142ad08b0 and its atexit
// destructor 0x142bf6300.
SettingT<INISettingCollection> fLockpickLightX("fLockpickLightX:Interface", 100.0f);
}   // namespace ns_atexit_fLockpickLightX

// @f4 0x142bf6340
namespace ns_atexit_fLockpickLightY {
// src: PC_PDB_2019 0x142ad0920: fLockpickLightY. One definition, two functions: its dynamic initializer 0x142ad0920 and its atexit
// destructor 0x142bf6340.
SettingT<INISettingCollection> fLockpickLightY("fLockpickLightY:Interface", 1000.0f);
}   // namespace ns_atexit_fLockpickLightY

// @f4 0x142bf6380
namespace ns_atexit_fLockpickLightZ {
// src: PC_PDB_2019 0x142ad0990: fLockpickLightZ. One definition, two functions: its dynamic initializer 0x142ad0990 and its atexit
// destructor 0x142bf6380.
SettingT<INISettingCollection> fLockpickLightZ("fLockpickLightZ:Interface", 100.0f);
}   // namespace ns_atexit_fLockpickLightZ

// @f4 0x142bf63c0
namespace ns_atexit_fUIRaceSexLight2DiffuseColorB {
// src: PC_PDB_2019 0x142ad0a00: fUIRaceSexLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0a00 and its atexit
// destructor 0x142bf63c0.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorB("fUIRaceSexLight2DiffuseColorB:Interface", 0.83f);
}   // namespace ns_atexit_fUIRaceSexLight2DiffuseColorB

// @f4 0x142bf6400
namespace ns_atexit_fUIRaceSexLight2DiffuseColorG {
// src: PC_PDB_2019 0x142ad0a70: fUIRaceSexLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0a70 and its atexit
// destructor 0x142bf6400.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorG("fUIRaceSexLight2DiffuseColorG:Interface", 0.95f);
}   // namespace ns_atexit_fUIRaceSexLight2DiffuseColorG

// @f4 0x142bf6440
namespace ns_atexit_fUIRaceSexLight2DiffuseColorR {
// src: PC_PDB_2019 0x142ad0ae0: fUIRaceSexLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0ae0 and its atexit
// destructor 0x142bf6440.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorR("fUIRaceSexLight2DiffuseColorR:Interface", 0.98f);
}   // namespace ns_atexit_fUIRaceSexLight2DiffuseColorR

// @f4 0x142bf6480
namespace ns_atexit_fUIRaceSexLight2DimmerValue {
// src: PC_PDB_2019 0x142ad0b50: fUIRaceSexLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142ad0b50 and its atexit
// destructor 0x142bf6480.
SettingT<INISettingCollection> fUIRaceSexLight2DimmerValue("fUIRaceSexLight2DimmerValue:Interface", 1.75f);
}   // namespace ns_atexit_fUIRaceSexLight2DimmerValue

// @f4 0x142bf64c0
namespace ns_atexit_fUIRaceSexLight2Radius {
// src: PC_PDB_2019 0x142ad0bc0: fUIRaceSexLight2Radius. One definition, two functions: its dynamic initializer 0x142ad0bc0 and its atexit
// destructor 0x142bf64c0.
SettingT<INISettingCollection> fUIRaceSexLight2Radius("fUIRaceSexLight2Radius:Interface", 1400.0f);
}   // namespace ns_atexit_fUIRaceSexLight2Radius

// @f4 0x142bf6500
namespace ns_atexit_fUIRaceSexLight2X {
// src: PC_PDB_2019 0x142ad0c30: fUIRaceSexLight2X. One definition, two functions: its dynamic initializer 0x142ad0c30 and its atexit
// destructor 0x142bf6500.
SettingT<INISettingCollection> fUIRaceSexLight2X("fUIRaceSexLight2X:Interface", 0.5f);
}   // namespace ns_atexit_fUIRaceSexLight2X

// @f4 0x142bf6540
namespace ns_atexit_fUIRaceSexLight2Y {
// src: PC_PDB_2019 0x142ad0ca0: fUIRaceSexLight2Y. One definition, two functions: its dynamic initializer 0x142ad0ca0 and its atexit
// destructor 0x142bf6540.
SettingT<INISettingCollection> fUIRaceSexLight2Y("fUIRaceSexLight2Y:Interface", 150.0f);
}   // namespace ns_atexit_fUIRaceSexLight2Y

// @f4 0x142bf6580
namespace ns_atexit_fUIRaceSexLight2Z {
// src: PC_PDB_2019 0x142ad0d10: fUIRaceSexLight2Z. One definition, two functions: its dynamic initializer 0x142ad0d10 and its atexit
// destructor 0x142bf6580.
SettingT<INISettingCollection> fUIRaceSexLight2Z("fUIRaceSexLight2Z:Interface", 60.5f);
}   // namespace ns_atexit_fUIRaceSexLight2Z

// @f4 0x142bf65c0
namespace ns_atexit_fUIRaceSexLightDiffuseColorB {
// src: PC_PDB_2019 0x142ad0d80: fUIRaceSexLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0d80 and its atexit
// destructor 0x142bf65c0.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorB("fUIRaceSexLightDiffuseColorB:Interface", 0.83f);
}   // namespace ns_atexit_fUIRaceSexLightDiffuseColorB

// @f4 0x142bf6600
namespace ns_atexit_fUIRaceSexLightDiffuseColorG {
// src: PC_PDB_2019 0x142ad0df0: fUIRaceSexLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0df0 and its atexit
// destructor 0x142bf6600.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorG("fUIRaceSexLightDiffuseColorG:Interface", 0.95f);
}   // namespace ns_atexit_fUIRaceSexLightDiffuseColorG

// @f4 0x142bf6640
namespace ns_atexit_fUIRaceSexLightDiffuseColorR {
// src: PC_PDB_2019 0x142ad0e60: fUIRaceSexLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0e60 and its atexit
// destructor 0x142bf6640.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorR("fUIRaceSexLightDiffuseColorR:Interface", 0.98f);
}   // namespace ns_atexit_fUIRaceSexLightDiffuseColorR

// @f4 0x142bf6680
namespace ns_atexit_fUIRaceSexLightDimmerValue {
// src: PC_PDB_2019 0x142ad0ed0: fUIRaceSexLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad0ed0 and its atexit
// destructor 0x142bf6680.
SettingT<INISettingCollection> fUIRaceSexLightDimmerValue("fUIRaceSexLightDimmerValue:Interface", 0.65f);
}   // namespace ns_atexit_fUIRaceSexLightDimmerValue

// @f4 0x142bf66c0
namespace ns_atexit_fUIRaceSexLightRadius {
// src: PC_PDB_2019 0x142ad0f40: fUIRaceSexLightRadius. One definition, two functions: its dynamic initializer 0x142ad0f40 and its atexit
// destructor 0x142bf66c0.
SettingT<INISettingCollection> fUIRaceSexLightRadius("fUIRaceSexLightRadius:Interface", 1400.0f);
}   // namespace ns_atexit_fUIRaceSexLightRadius

// @f4 0x142bf6700
namespace ns_atexit_fUIRaceSexLightX {
// src: PC_PDB_2019 0x142ad0fb0: fUIRaceSexLightX. One definition, two functions: its dynamic initializer 0x142ad0fb0 and its atexit
// destructor 0x142bf6700.
SettingT<INISettingCollection> fUIRaceSexLightX("fUIRaceSexLightX:Interface", 0.5f);
}   // namespace ns_atexit_fUIRaceSexLightX

// @f4 0x142bf6740
namespace ns_atexit_fUIRaceSexLightY {
// src: PC_PDB_2019 0x142ad1020: fUIRaceSexLightY. One definition, two functions: its dynamic initializer 0x142ad1020 and its atexit
// destructor 0x142bf6740.
SettingT<INISettingCollection> fUIRaceSexLightY("fUIRaceSexLightY:Interface", 600.0f);
}   // namespace ns_atexit_fUIRaceSexLightY

// @f4 0x142bf6780
namespace ns_atexit_fUIRaceSexLightZ {
// src: PC_PDB_2019 0x142ad1090: fUIRaceSexLightZ. One definition, two functions: its dynamic initializer 0x142ad1090 and its atexit
// destructor 0x142bf6780.
SettingT<INISettingCollection> fUIRaceSexLightZ("fUIRaceSexLightZ:Interface", 60.5f);
}   // namespace ns_atexit_fUIRaceSexLightZ
