// Functions of game/interface/Interface3DRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "NiPoint3.h"

// @f4 0x140ae57c0
namespace ns_Interface3D_Renderer_InitSDM {
// Reference-counted base of the renderer's objects.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        long lNewCount = _InterlockedDecrement(&m_uiRefCount);
        if (lNewCount == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

class NiTexture : public NiRefObject {};

// Smart pointer that holds a reference on its object.
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(const NiPointer& arPointer) {
        T* pObject = arPointer.m_pObject;
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    T* m_pObject;
};

class BSShaderManager {
public:
    static void GetTexture(const char* apName, bool abDemand, NiPointer<NiTexture>& arTexture, bool abSRGB,
                           bool abCompressed, bool abFlag);
};

namespace Interface3D {
class Renderer {
public:
    static void InitSDM();
};
}

// The thread's current memory context.
enum MEM_CONTEXT { MC_INTERFACE3D = 0x42 };
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;
// The Pip-Boy screen effect texture.
extern NiPointer<NiTexture> BSShaderManager_St_spPipboyFXTexture_m_pObject;

// Switches the thread's memory context for a scope.
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(const MEM_CONTEXT& aeContext) : ePrevious(etMemContextS_2) { etMemContextS_2 = aeContext; }
    ~ScopedMemoryContext() { etMemContextS_2 = ePrevious; }
    MEM_CONTEXT ePrevious;
};

// Loads the Pip-Boy screen effect texture.
// src: PC_PDB_2019 0x140ae57c0
void Interface3D::Renderer::InitSDM() {
    ScopedMemoryContext context(MC_INTERFACE3D);
    NiPointer<NiTexture> sppipboyFXTexture;
    BSShaderManager::GetTexture("Textures\\AnimObjects\\PipBoy\\PipboyFX.dds", true, sppipboyFXTexture, false, false,
                                false);
    BSShaderManager_St_spPipboyFXTexture_m_pObject = sppipboyFXTexture;
}
}   // namespace ns_Interface3D_Renderer_InitSDM

// @f4 0x140ae5ca0
namespace ns_Interface3D_Renderer_GetByName {
extern __declspec(thread) unsigned int etMemContextS_2;

class MemoryContext {
public:
    explicit MemoryContext(unsigned int context) : previous(etMemContextS_2) {
        etMemContextS_2 = context;
    }
    ~MemoryContext() { etMemContextS_2 = previous; }

private:
    unsigned int previous;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return data == other.data; }

private:
    const char* data;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

class ReadLock {
public:
    explicit ReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~ReadLock() { lock.UnlockRead(); }

private:
    BSReadWriteLock& lock;
};

namespace Interface3D {

class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& name);

private:
    struct FindByName {
        Renderer*& result;
        BSFixedString name;

        void operator()(Renderer* renderer) const {
            if (renderer->name == name)
                result = renderer;
        }
    };
    unsigned char renderState[0x208];
    BSFixedString name;
};
}

struct RendererArray : BSTArrayHeapAllocator, BSTArrayBase {
    Interface3D::Renderer* operator[](unsigned int index) const {
        return static_cast<Interface3D::Renderer**>(data)[index];
    }
};

extern BSReadWriteLock Interface3D_RenderersRWLock;
extern RendererArray Interface3D_Renderers;

// src: PC_PDB_2019 0x140ae5ca0
Interface3D::Renderer* Interface3D::Renderer::GetByName(const BSFixedString& name) {
    MemoryContext context(0x42);
    Renderer* result = nullptr;
    const FindByName find = {result, name};
    {
        const ReadLock guard(Interface3D_RenderersRWLock);
        for (unsigned int index = 0; index < Interface3D_Renderers.size; ++index)
            find(Interface3D_Renderers[index]);
    }
    return result;
}
}   // namespace ns_Interface3D_Renderer_GetByName

// @f4 0x140ae6520
namespace ns_Interface3D_Renderer_Offscreen_AddLight {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct Unknown_Point {
    Unknown_Point() {}
    Unknown_Point(float newX, float newY, float newZ) : x(newX), y(newY), z(newZ) {}

    float x;
    float y;
    float z;
};

// A reference-counted object whose count sits at 0x08.
class Unknown_Object {
public:
    virtual void Unk00();
    virtual void DeleteThis();

    int32_t refCount;
};

// The object queued here; 0x190 bytes, built by its constructor at 0x141ba87c0.
class Unknown141ba87c0 : public Unknown_Object {
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    Unknown_Point unk60;
    int32_t unk6c;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    int32_t unk128;
    Unknown_Point unk12c;
    Unknown_Point unk138;
    float unk144;
};

Unknown141ba87c0* NiPointLight_ctor(void* memory);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    Unknown_Ref() : object(nullptr) {}
    Unknown_Ref& operator=(Unknown_Object* newObject)
    {
        if (object != newObject) {
            if (newObject) {
                _InterlockedIncrement(reinterpret_cast<long*>(&newObject->refCount));
            }
            if (object && !_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount))) {
                object->DeleteThis();
            }
            object = newObject;
        }
        return *this;
    }
    Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    ~Unknown_Ref()
    {
        if (object && !_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount))) {
            object->DeleteThis();
        }
    }

    Unknown_Object* object;
};

// The request handed to the queue at 0x1e0.
struct Unknown_Request {
    explicit Unknown_Request(int32_t newKind) { kind = newKind; }
    ~Unknown_Request()
    {
        if (unk20 && !_InterlockedDecrement(reinterpret_cast<long*>(&unk20->refCount))) {
            unk20->DeleteThis();
        }
    }

    void SetObject(Unknown_Object* object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
        unk20 = object;
    }

    int32_t kind;
    int32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    Unknown_Ref unk18;
    Unknown_Object* unk20;
};

class Unknown140aebc70 {
public:
    uint64_t unk00;
};

void BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_Add(Unknown140aebc70* queue, Unknown_Request* request) throw();

// The owner; the class is not identified yet.
class Unknown140ae6520 {
public:
    virtual void Unk00();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint16_t unk58;
    bool unk5a;
    char unk5b;
    int32_t unk5c;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;

    Unknown140aebc70 unk1e0;

    void Interface3D_Renderer_Offscreen_AddLight(const Unknown_Point& position, const Unknown_Point& unkB, const Unknown_Point& unkC, float unkD);
};

// Builds a new item from the arguments and queues it as a kind 2 request.
void Unknown140ae6520::Interface3D_Renderer_Offscreen_AddLight(const Unknown_Point& position, const Unknown_Point& unkB, const Unknown_Point& unkC, float unkD)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x190, 0x10, true);
    Unknown141ba87c0* item = memory ? NiPointLight_ctor(memory) : nullptr;
    Unknown_Request request(2);
    item->unk60 = Unknown_Point(position.x, position.y, position.z);
    item->unk12c = unkB;
    item->unk138 = unkC;
    item->unk144 = unkD;
    request.SetObject(item);
    BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_Add(&unk1e0, &request);
    unk5a = true;
}
}   // namespace ns_Interface3D_Renderer_Offscreen_AddLight

// @f4 0x140ae6d60
namespace ns_Interface3D_Renderer_Debug_HighlightFirstObjectInOffscreen3D {
extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class NiNode;

// src: PC_PDB_2019 (NiAVObject, reduced: the type queries this function uses)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void* IsSwitchNode();
    virtual const void* IsSwitchNode() const;
    virtual void* IsFadeNode();
    virtual void* IsGeometry();
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> >, reduced)
struct NiAVObjectArray
{
    void* __vftable;            // 00
    NiAVObject** _data;         // 08
};

// src: PC_PDB_2019 (NiNode, reduced)
class NiNode : public NiAVObject
{
public:
    char unk08[0x120 - 0x08];
    NiAVObjectArray children;   // 120
};

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (VatsEffectTarget, reduced)
class VatsEffectTarget
{
public:
    VatsEffectTarget(NiAVObject* apObject);
    ~VatsEffectTarget();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    long iRefCount;             // 00
    char unk04[0xa8 - 0x04];
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T>, reduced)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->iRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
            delete pOld;
    }

    T* pObject;
};

// src: PC_PDB_2019 (VatsEffectControl)
class VatsEffectControl
{
public:
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget>& aspTarget);
};

namespace Interface3D
{
    // src: PC_PDB_2019 (Interface3D::Renderer, reduced)
    class Renderer
    {
    public:
        void Debug_HighlightFirstObjectInOffscreen3D();

        char unk00[0x88];
        NiPointer<NiAVObject> spOffscreenElement;   // 88
    };
}

// src: PC_PDB_2019 0x140ae6d60 (Game/Interface/Interface3DRenderer.cpp)
// Walks down the first children of the offscreen element and highlights the first geometry found with a VATS effect.
void Interface3D::Renderer::Debug_HighlightFirstObjectInOffscreen3D()
{
    NiAVObject* pObject = spOffscreenElement;
    while (pObject) {
        if (!pObject->IsNode()) {
            if (pObject->IsGeometry()) {
                BSTSmartPointer<VatsEffectTarget> sptarget(new VatsEffectTarget(pObject));
                VatsEffectControl::AddTarget(sptarget);
            }
            return;
        }
        pObject = pObject->IsNode()->children._data[0];
    }
}
}   // namespace ns_Interface3D_Renderer_Debug_HighlightFirstObjectInOffscreen3D

// @f4 0x140ae7310
namespace ns_Interface3D_Renderer_SetUpDisplayAndMask {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    uint32_t QLength() const;
    const char* QString() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    void* pData;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;
    void* m_spControllers;
    void* m_pkExtra;
};

class NiProperty : public NiObjectNET {
};

class BSShaderProperty : public NiProperty {
public:
    void SetFlag(uint32_t auiFlag, bool abSet);
};

class NiNode;

class NiTransform {
public:
    float m_Rotate[3][4];
    float m_Translate[3];
    float m_fScale;
};

class NiBound {
public:
    float m_kCenter[3];
    float m_fRadius;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiBound m_kWorldBound;
    void* m_spCollisionObject;
    uint64_t m_uFlags;
    void* unk110;
    void* unk118;
};

class BSGeometry : public NiAVObject {
public:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
};

namespace Interface3D {
class Renderer {
public:
    void SetUpDisplayAndMask(BSGeometry* apGeometry);

private:
    void SetupDisplay(BSGeometry* apGeometry);

public:
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    float fMenuDiffuseIntensity;
    float fMenuEmitIntensity;
    float fMenuDiffuseIntensityWA;
    float fMenuEmitIntensityWA;
    BSFixedString strName;
    BSFixedString strScreenGeomName;
    BSFixedString strScreenMaterialName;
    BSFixedString strMaskedGeomName;
    BSFixedString strMaskedMaterialName;
};
}

static __forceinline const BSFixedString& GetMaterialName(BSGeometry* apGeometry)
{
    NiProperty* pProperty = apGeometry->spProperties[1];
    if (pProperty)
        return pProperty->GetName();
    // Q14: the function-local static "empty" written out by hand, because the shared symbol map has no names for it
    // or its guard yet
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

static __forceinline bool StartsWith(const char* apString, const char* apPrefix, const BSFixedString& arPrefix)
{
    return !strncmp(apString, apPrefix, arPrefix.QLength());
}

// src: PC_PDB_2019 0x140ae7310
void Interface3D::Renderer::SetUpDisplayAndMask(BSGeometry* apGeometry)
{
    const BSFixedString& rGeomName = apGeometry->GetName();
    const BSFixedString& rMaterialName = GetMaterialName(apGeometry);
    bool bHasGeomName = rGeomName.QLength() != 0;
    bool bHasMaterialName = rMaterialName.QLength() != 0;
    if (bHasGeomName || bHasMaterialName) {
        bool bMasked = false;
        if (strMaskedGeomName.QLength() || strMaskedMaterialName.QLength()) {
            bMasked = true;
            if (strMaskedGeomName.QLength())
                bMasked &= bHasGeomName && StartsWith(rGeomName.QString(), strMaskedGeomName.QString(), strMaskedGeomName);
            if (bMasked && strMaskedMaterialName.QLength())
                bMasked &= bHasMaterialName && rMaterialName == strMaskedMaterialName;
        }
        if (bMasked) {
            static_cast<BSShaderProperty*>(static_cast<NiProperty*>(apGeometry->spProperties[1]))->SetFlag(11, true);
        } else {
            bool bScreen = false;
            if (strScreenGeomName.QLength() || strScreenMaterialName.QLength()) {
                bScreen = true;
                if (strScreenGeomName.QLength())
                    bScreen &= bHasGeomName && StartsWith(rGeomName.QString(), strScreenGeomName.QString(), strScreenGeomName);
                if (bScreen && strScreenMaterialName.QLength())
                    bScreen &= bHasMaterialName && rMaterialName == strScreenMaterialName;
            }
            if (bScreen)
                SetupDisplay(apGeometry);
        }
    }
}
}   // namespace ns_Interface3D_Renderer_SetUpDisplayAndMask

// @f4 0x140ae75a0
namespace ns_Interface3D_Renderer_ctor {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString &);
    BSFixedString(const char *);
    ~BSFixedString();
    const char *data;
};
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};
template<class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    T *operator->() const { return ptr; }
    void operator=(T *value) {
        T *old = ptr;
        if (old != value) {
            if (value) _InterlockedIncrement(&value->refCount);
            ptr = value;
            if (old && !_InterlockedDecrement(&old->refCount)) old->DeleteThis();
        }
    }
};
struct NiColorA {
    float r,g,b,a;
    NiColorA(float red, float green, float blue, float alpha) : r(red),g(green),b(blue),a(alpha) {}
};
class NiObjectNET : public NiRefObject {
public:
    void SetName(BSFixedString &&amName);
    void SetName(const char *name) { SetName(BSFixedString(name)); }
};
class NiAVObject : public NiObjectNET {};
class NiCamera : public NiAVObject {};
class NiDirectionalLight;
enum BATCHRENDERER_CREATION_MODE { InterfaceMode = 99 };
class BSShaderAccumulator : public NiRefObject {
public:
    char batching[0x590-sizeof(NiRefObject)];
    BSShaderAccumulator(BATCHRENDERER_CREATION_MODE);
};
class ShadowSceneNode;
extern void BSShaderManager_SetShadowSceneNode(int aiIndex, ShadowSceneNode *apSSN);
class ShadowSceneNode : public NiAVObject {
public:
    char sceneData[0x224-sizeof(NiAVObject)];
    unsigned char index;
    char renderFlags[3];
    bool interfaceNode;
    char remainder[0x330-0x229];
    ShadowSceneNode(unsigned, unsigned);
    void SetIndex(unsigned char i) { index = i; BSShaderManager_SetShadowSceneNode(i, this); }
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
class BSTAlignedHeapArrayAllocatorBase {
    void *data;
    unsigned capacity;
public:
    BSTAlignedHeapArrayAllocatorBase();
};
struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    HeapArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
struct FXArray {
    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
    FXArray() { BSTArrayBase_ctor(&base); }
};
struct BSReadWriteLock {
    unsigned writerThread;
    volatile unsigned state;
    BSReadWriteLock();
};
struct OldScreenEffectControl {
    float settings[28];
    OldScreenEffectControl();
};
class MemoryManager {
public:
    void *Allocate(size_t size, unsigned alignment, bool aligned);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
static inline void *Allocate(size_t size, unsigned alignment) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, alignment, alignment != 0);
}
extern __declspec(thread) unsigned etMemContextS_2;
extern unsigned BSGraphics_gRenderTargetManager_pRenderTargetDataA_60_uiWidth, BSGraphics_gRenderTargetManager_pRenderTargetDataA_60_uiHeight, BSGraphics_gRenderTargetManager, BSGraphics_gRenderTargetManager_pRenderTargetDataA_0_uiHeight;
extern float fDefaultFOV_uValue_str, fUICameraFarDistance_uValue_str, fUICameraNearDistance_uValue_str, fLongRangeUICameraFarDistance_uValue_str, fLongRangeUICameraNearDistance_uValue_str;
namespace Interface3D {
class Renderer {
    FXArray ColorFXInfosA;
    FXArray BackgroundFXInfosA;
    BSReadWriteLock CachedQuadsLock;
    NiColorA ClearColor;
    float OpacityAlpha;
    bool bEnabled;
    bool _Offscreen3DEnabled;
    bool bHideScreenWhenDisabled;
    bool bUsePremultAlpha;
    bool bClearRenderTarget;
    bool bClearDepthStencilMainScreen;
    bool bClearDepthStencilOffscreen;
    bool bPostAA;
    bool bUseFullPremultAlpha;
    bool AlwaysRenderWhenEnabled;
    bool bDefRenderMainScreen;
    bool EnableAO;
    bool UseLongRangeCamera;
    bool NeedsLightSetup;
    bool NeedsLightSetupOffscreen;
    int bgmode;
    int postfx;
    int highlightfx;
    int omsize;
    int screenmode;
    int eMenuBlend;
    int eDepth;
    NiPointer<NiAVObject> spWorldAttachedElementRoot;
    NiPointer<NiAVObject> spScreenAttachedElementRoot;
    NiPointer<NiAVObject> spOffscreenElement;
    HeapArray spDisplayGeometryA;
    NiAVObject *pElementRequiringFullVieport;
    NiAVObject *pHighlightedElement;
    bool bHighlightOffscreen;
    OldScreenEffectControl pipfx;
    OldScreenEffectControl vatsfx;
    NiPointer<BSShaderAccumulator> spAccum;
    NiPointer<NiCamera> spCamera_PipboyAspect;
    NiPointer<NiCamera> spCamera_NativeAspect;
    NiPointer<NiCamera> spCamera_NativeAspect_LongRange;
    int iCustomRenderTarget;
    int iCustomSwapTarget;
    HeapArray MainLightsA;
    HeapArray OffscreenLightsA;
    float fMenuDiffuseIntensity;
    float fMenuEmitIntensity;
    float fMenuDiffuseIntensityWA;
    float fMenuEmitIntensityWA;
    BSFixedString strName;
    BSFixedString strScreenGeomName;
    BSFixedString strScreenMaterialName;
    BSFixedString strMaskedGeomName;
    BSFixedString strMaskedMaterialName;
    NiDirectionalLight *pDirectionalLight;
    NiPointer<ShadowSceneNode> spScreenSSN;
    NiPointer<ShadowSceneNode> spOffscreenSSN;


    void Reset();
    NiCamera *SetupCamera(float afFOV, float afAspect, float aNear, float aFar);
    Renderer(const BSFixedString &astrName, float aFOV, bool aAlwaysRenderWhenEnabled);
};

// src: PC_PDB_2019 0x140ae75a0
Renderer::Renderer(const BSFixedString &astrName, float aFOV, bool aAlwaysRenderWhenEnabled)
    : CachedQuadsLock(BSReadWriteLock()), ClearColor(0,0,0,0), OpacityAlpha(1.0f), _Offscreen3DEnabled(true),
      AlwaysRenderWhenEnabled(aAlwaysRenderWhenEnabled), eDepth(0), strName(astrName), pDirectionalLight(0) {
    bEnabled = false;
    Reset();
    etMemContextS_2 = 66;
    void *memory = Allocate(sizeof(BSShaderAccumulator), 0);
    spAccum = memory ? new (memory) BSShaderAccumulator(InterfaceMode) : 0;
    float aspect = static_cast<float>(BSGraphics_gRenderTargetManager_pRenderTargetDataA_60_uiWidth) / BSGraphics_gRenderTargetManager_pRenderTargetDataA_60_uiHeight;
    float nativeAspect = static_cast<float>(BSGraphics_gRenderTargetManager) / BSGraphics_gRenderTargetManager_pRenderTargetDataA_0_uiHeight;
    spCamera_PipboyAspect = SetupCamera(aFOV > 0.0f ? aFOV : fDefaultFOV_uValue_str, aspect, fUICameraNearDistance_uValue_str, fUICameraFarDistance_uValue_str);
    spCamera_PipboyAspect->SetName("UI Camera (Pipboy)");
    spCamera_NativeAspect = SetupCamera(aFOV > 0.0f ? aFOV : fDefaultFOV_uValue_str, nativeAspect, fUICameraNearDistance_uValue_str, fUICameraFarDistance_uValue_str);
    spCamera_NativeAspect->SetName("UI Camera (Native)");
    spCamera_NativeAspect_LongRange = SetupCamera(aFOV > 0.0f ? aFOV : fDefaultFOV_uValue_str, nativeAspect, fLongRangeUICameraNearDistance_uValue_str, fLongRangeUICameraFarDistance_uValue_str);
    spCamera_NativeAspect_LongRange->SetName("UI Camera (Native/Far)");
    bHighlightOffscreen = false;
    memory = Allocate(sizeof(ShadowSceneNode), 16);
    spScreenSSN = memory ? new (memory) ShadowSceneNode(8,8) : 0;
    spScreenSSN->SetName("Interface3D Root");
    spScreenSSN->SetIndex(4);
    spScreenSSN->interfaceNode = true;
    memory = Allocate(sizeof(ShadowSceneNode), 16);
    spOffscreenSSN = memory ? new (memory) ShadowSceneNode(8,8) : 0;
    spOffscreenSSN->SetName("Interface3D Root Offscreen");
    spOffscreenSSN->SetIndex(4);
    spOffscreenSSN->interfaceNode = true;
}
}
}   // namespace ns_Interface3D_Renderer_ctor

// @f4 0x140ae8110
namespace ns_Interface3D_Renderer_RenderPrepassesAndMenus {
class ImageSpaceEffectParam;
class UI;
class NiCamera;
class ShadowSceneNode;
class ImageSpaceManager;
struct ImageSpaceBaseData;
struct RenderTargetManager;
struct GraphicsRenderer;

class NiAVObject {
public:
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual NiAVObject *IsFadeNode();
};

struct NiColorA {
    float r, g, b, a;
};

template <class T>
class NiPointer {
public:
    operator T *() const { return pObject; }
    T *operator->() const { return pObject; }
    T *pObject;
};

namespace Interface3D {
class Renderer;
}

struct MenuEffect {
    char pad000[0xb0];
    bool bDrawingMenus;
    char pad0b1[0x108 - 0xb1];
    Interface3D::Renderer *pRenderer;
};
struct ImageEffects {
    char pad000[0x218];
    MenuEffect *pMenuEffect;
};
class ImageSpaceManager {
public:
    char pad00[0x18];
    ImageEffects *pEffects;
    char pad20[0x68 - 0x20];
    const ImageSpaceBaseData *pOverrideBaseData;
};

struct RenderState {
    unsigned uiDirty;
    char pad004[0xd0 - 4];
    int iAlphaBlendMode;

    void SetMode(int aiMode) {
        if (iAlphaBlendMode != aiMode) {
            uiDirty |= 0x10;
            iAlphaBlendMode = aiMode;
        }
    }
};
struct RenderContext {
    char pad0000[0x1b70];
    RenderState state;
};

extern bool UI_CopyQuadsToCustomRenderer(UI *self, const BSFixedString &arCustomRenderName);
extern void BSGraphics_RenderTargetManager_AcquireRenderTarget(RenderTargetManager *self, int aRenderTarget);
extern void BSGraphics_RenderTargetManager_AcquireDepthStencil(RenderTargetManager *self, int aDepthTarget);
extern void BSGraphics_Renderer_SetClearColor(GraphicsRenderer *self, float r, float g, float b, float a);
extern void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(RenderTargetManager *self, int aIndex, int aRenderTarget, int aMode);
extern void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(RenderTargetManager *self);
extern void BSGraphics_Renderer_Flush(GraphicsRenderer *self);
extern void VatsEffectControl_RenderMask(NiCamera *apCamera);
extern bool UI_CustomRenderHasMenus(UI *self, const BSFixedString &arCustomRenderName);
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(RenderTargetManager *self, int aDepthStencilTarget, int aMode, int aSlice, bool abUseHTILE);
extern void ImageSpaceManager_RenderEffect_ImageSpaceManager_2(ImageSpaceManager *self, int aiEffect, int aiDestTarget, ImageSpaceEffectParam *apParam);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
extern void ImageSpaceManager_PushEOFData(ImageSpaceManager *self);
extern void ImageSpaceManager_SetOverrideBaseData(ImageSpaceManager *self, const ImageSpaceBaseData *apBaseData);
extern void ImageSpaceManager_ResetToBaseData(ImageSpaceManager *self);
extern void BSGraphics_Renderer_ClearDepthStencil(GraphicsRenderer *self, int aeClearFlags);
extern void ImageSpaceManager_RestoreEOFData(ImageSpaceManager *self);
extern void ImageSpaceManager_Gamma(int auiSrc, int auiDst, bool abResizeToFullResolution);
extern bool UI_ImageSpace_RenderMenus(UI *self, const BSFixedString &arCustomRenderName, bool abRenderMenu);
extern void ImageSpaceManager_RenderEffect_ImageSpaceManager(ImageSpaceManager *self, int aiEffect, int aiSourceTarget, int aiDestTarget, ImageSpaceEffectParam *apParam);
extern void BSGraphics_RenderTargetManager_ReleaseRenderTarget(RenderTargetManager *self, int aRenderTarget);
extern void BSGraphics_RenderTargetManager_ReleaseDepthStencil(RenderTargetManager *self, int aDepthTarget);

struct TraverseClosure {
    Interface3D::Renderer *pThis;
};
extern unsigned BSVisit_TraverseScenegraphGeometries_lambda_6c82a404(NiAVObject *apRoot, TraverseClosure &arVisitor);

extern UI *BSTSingletonSDMBase_pinstanceS_26;
extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern GraphicsRenderer BSGraphics_gRenderer;
extern bool VatsEffectControl_bAlwaysRenderMask;
extern int BSShaderManager_St_uiPipboyScreenTarget;
extern ImageSpaceManager *ImageSpaceManager_pInstance;
extern ImageSpaceBaseData ImageSpaceManager_kInitBaseData;
extern __declspec(thread) uint32_t etMemContextS_2;
extern __declspec(thread) RenderContext *BSGraphics_pCurContext;
extern RenderContext *BSGraphics_pDefaultContext;

inline RenderState &CurrentRenderState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() { etMemContextS_2 = saved; }
    uint32_t saved;
};

struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock() {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }
    BSReadWriteLock *pLock;
};

namespace Interface3D {
class Renderer {
public:
    char ColorFXInfosA[24];
    char BackgroundFXInfosA[24];
    BSReadWriteLock CachedQuadsLock;
    NiColorA ClearColor;
    float OpacityAlpha;
    bool bEnabled;
    bool _Offscreen3DEnabled;
    bool bHideScreenWhenDisabled;
    bool bUsePremultAlpha;
    bool bClearRenderTarget;
    bool bClearDepthStencilMainScreen;
    bool bClearDepthStencilOffscreen;
    bool bPostAA;
    bool bUseFullPremultAlpha;
    bool AlwaysRenderWhenEnabled;
    bool bDefRenderMainScreen;
    bool EnableAO;
    bool UseLongRangeCamera;
    bool NeedsLightSetup;
    bool NeedsLightSetupOffscreen;
    int bgmode;
    int postfx;
    int highlightfx;
    int omsize;
    int screenmode;
    int eMenuBlend;
    int eDepth;
    NiPointer<NiAVObject> spWorldAttachedElementRoot;
    NiPointer<NiAVObject> spScreenAttachedElementRoot;
    NiPointer<NiAVObject> spOffscreenElement;
    char spDisplayGeometryA[24];
    NiAVObject *pElementRequiringFullVieport;
    NiAVObject *pHighlightedElement;
    bool bHighlightOffscreen;
    char pipfx[112];
    char vatsfx[112];
    NiPointer<NiAVObject> spAccum;
    NiPointer<NiCamera> spCamera_PipboyAspect;
    NiPointer<NiCamera> spCamera_NativeAspect;
    NiPointer<NiCamera> spCamera_NativeAspect_LongRange;
    int iCustomRenderTarget;
    int iCustomSwapTarget;
    char MainLightsA[24];
    char OffscreenLightsA[24];
    float fMenuDiffuseIntensity;
    float fMenuEmitIntensity;
    float fMenuDiffuseIntensityWA;
    float fMenuEmitIntensityWA;
    BSFixedString strName;
    BSFixedString strScreenGeomName;
    BSFixedString strScreenMaterialName;
    BSFixedString strMaskedGeomName;
    BSFixedString strMaskedMaterialName;
    void *pDirectionalLight;
    NiPointer<ShadowSceneNode> spScreenSSN;
    NiPointer<ShadowSceneNode> spOffscreenSSN;

private:
    unsigned InitialOffscreenTarget();
    void DisableDisplays();
    void DrawModel(NiAVObject *apRoot, ShadowSceneNode *apSSN, NiCamera *apCamera, unsigned auiTarget, bool abUseForwardRenderer, bool bClearDepthStencil, bool aCameraJitter);
    void DrawPostFX();
    void RenderPrepassesAndMenus();
public:

    int GetDestTarget() const {
        int dest = iCustomRenderTarget;
        if (dest == -1) {
            switch (postfx) {
            case 2:
            case 3:
                dest = 63;
                break;
            default:
                switch (omsize) {
                case 0:
                    dest = 60;
                    break;
                case 1:
                    dest = 63;
                    break;
                case 2:
                    dest = 64;
                    break;
                }
                break;
            }
        }
        return dest;
    }

    NiCamera *GetCamera(unsigned auiTarget) const {
        if (auiTarget == 60 || auiTarget == 61)
            return spCamera_PipboyAspect;
        return UseLongRangeCamera ? spCamera_NativeAspect_LongRange : spCamera_NativeAspect;
    }

    bool IsPostFXDeferredStyle() const {
        switch (postfx) {
        case 4:
        case 5:
        case 6:
            return true;
        default:
            return false;
        }
    }
    static void SetClear(const NiColorA &c) {
        BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, c.r, c.g, c.b, c.a);
    }
    bool UsesDeferredRenderer() const {
        if (IsPostFXDeferredStyle() || postfx == 3)
            return true;
        return false;
    }
};
}

// src: PC_PDB_2019 0x140ae8110
void Interface3D::Renderer::RenderPrepassesAndMenus() {
    ScopedMemoryContext context(0x42);
    UI_CopyQuadsToCustomRenderer(BSTSingletonSDMBase_pinstanceS_26, strName);
    unsigned target = InitialOffscreenTarget();
    int dest = GetDestTarget();
    BSGraphics_RenderTargetManager_AcquireRenderTarget(&BSGraphics_gRenderTargetManager, target);
    if (target != dest)
        BSGraphics_RenderTargetManager_AcquireRenderTarget(&BSGraphics_gRenderTargetManager, dest);
    if (omsize == 0)
        BSGraphics_RenderTargetManager_AcquireDepthStencil(&BSGraphics_gRenderTargetManager, 3);

    bool bOffscreen;
    if (_Offscreen3DEnabled && (spOffscreenElement || (pHighlightedElement && bHighlightOffscreen)))
        bOffscreen = true;
    else
        bOffscreen = false;
    int menuTarget = omsize == 0 ? 60 : 52;
    int depth = omsize == 0 ? 3 : 1;

    if ((highlightfx == 1 && bHighlightOffscreen) || postfx == 4) {
        VatsEffectControl_bAlwaysRenderMask = true;
        BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, 0.0f);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 62, 0);
        BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
        BSGraphics_Renderer_Flush(&BSGraphics_gRenderer);
        VatsEffectControl_RenderMask(GetCamera(target));
        VatsEffectControl_bAlwaysRenderMask = false;
    }

    if (screenmode != 0) {
        NiAVObject *pRoot;
        if (screenmode == 1)
            pRoot = spWorldAttachedElementRoot;
        else
            pRoot = spScreenAttachedElementRoot;
        BSShaderManager_St_uiPipboyScreenTarget = dest;
        if (bOffscreen || UI_CustomRenderHasMenus(BSTSingletonSDMBase_pinstanceS_26, strName)) {
            TraverseClosure visitor = { this };
            BSVisit_TraverseScenegraphGeometries_lambda_6c82a404(pRoot, visitor);
        } else {
            DisableDisplays();
        }
    }

    switch (postfx) {
    case 2:
    case 3:
        if (spScreenAttachedElementRoot->IsFadeNode()) {
            MenuEffect *pEffect = ImageSpaceManager_pInstance->pEffects->pMenuEffect;
            BSAutoReadLock lock(CachedQuadsLock);
            pEffect->pRenderer = this;
            BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, depth, 3, 0, false);
            int renderTarget = bOffscreen ? menuTarget : target;
            BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, renderTarget, 3);
            pEffect->bDrawingMenus = true;
            ImageSpaceManager_RenderEffect_ImageSpaceManager_2(ImageSpaceManager_pInstance, 67, renderTarget, 0);
            pEffect->bDrawingMenus = false;
        } else {
            SetClear(ClearColor);
            BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, bOffscreen ? menuTarget : target, bClearRenderTarget ? 0 : 3);
            BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, depth, 3, 0, false);
        }
        break;
    default:
        SetClear(ClearColor);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, bOffscreen ? menuTarget : target, bClearRenderTarget ? 0 : 3);
        if (omsize == 2) {
            BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 0, 3, 0, false);
        } else {
            BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, depth, bClearDepthStencilOffscreen ? 0 : 3, 0, false);
            if (bClearDepthStencilOffscreen)
                BSGraphics_Renderer_ClearDepthStencil(&BSGraphics_gRenderer, 3);
        }
        break;
    }
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
    BSGraphics_Renderer_Flush(&BSGraphics_gRenderer);

    if (bOffscreen) {
        ImageSpaceManager *pManager = ImageSpaceManager_pInstance;
        ImageSpaceManager_PushEOFData(pManager);
        const ImageSpaceBaseData *pOldData = pManager->pOverrideBaseData;
        ImageSpaceManager_SetOverrideBaseData(pManager, &ImageSpaceManager_kInitBaseData);
        ImageSpaceManager_ResetToBaseData(pManager);
        CurrentRenderState().SetMode(2);
        DrawModel(spOffscreenElement, spOffscreenSSN, GetCamera(target), menuTarget, !UsesDeferredRenderer(), true, !bPostAA);
        CurrentRenderState().SetMode(1);
        ImageSpaceManager_SetOverrideBaseData(pManager, pOldData);
        ImageSpaceManager_ResetToBaseData(pManager);
        ImageSpaceManager_RestoreEOFData(pManager);
        if (postfx != 3 && postfx != 4)
            ImageSpaceManager_Gamma(menuTarget, target, false);
        else
            ImageSpaceManager_Gamma(menuTarget, 37, false);
    }

    bool bRendered = BSTSingletonSDMBase_pinstanceS_26 && UI_ImageSpace_RenderMenus(BSTSingletonSDMBase_pinstanceS_26, strName, true);
    if ((bOffscreen || bRendered) && postfx != 0)
        DrawPostFX();
    if (highlightfx == 1)
        ImageSpaceManager_RenderEffect_ImageSpaceManager(ImageSpaceManager_pInstance, 12, target, dest, 0);
    BSGraphics_RenderTargetManager_ReleaseRenderTarget(&BSGraphics_gRenderTargetManager, target);
    if (target != dest)
        BSGraphics_RenderTargetManager_ReleaseRenderTarget(&BSGraphics_gRenderTargetManager, dest);
    if (omsize == 0)
        BSGraphics_RenderTargetManager_ReleaseDepthStencil(&BSGraphics_gRenderTargetManager, 3);
}
}   // namespace ns_Interface3D_Renderer_RenderPrepassesAndMenus

// @f4 0x140ae8c10
namespace ns_Interface3D_Renderer_DrawPostFX {
struct BSReadWriteLock {
  unsigned owner, count;
};
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
class OldScreenEffectControl {
public:
  float uvOffsetX, uvOffsetY, burstAmount, brightness, vScanState, vScanRate;
  float pulseIntensity, pulseRate, flickerMinDelay, flickerMaxDelay,
      flickerMinDuration, flickerMaxDuration;
  float flickerFrequency, flickerBrightness, vScanDelayMin, vScanDelayMax;
  void SetPulse(float first, float second) {
    pulseIntensity = first;
    pulseRate = second;
  }
  void SetFlicker(float first, float second) {
    flickerFrequency = first;
    flickerBrightness = second;
  }
  void SetFlickerDelay(float first, float second) {
    flickerMinDelay = first;
    flickerMaxDelay = second;
  }
  void SetFlickerDuration(float first, float second) {
    flickerMinDuration = first;
    flickerMaxDuration = second;
  }
  void SetVerticalScanDelay(float first, float second) {
    vScanDelayMin = first;
    vScanDelayMax = second;
  }
  bool doScanlines;
};
extern void OldScreenEffectControl_Update(OldScreenEffectControl *);
namespace Interface3D {
class Renderer;
}
struct MenuEffect {
  char parameters[0x108];
  Interface3D::Renderer *renderer;
};
struct ImageEffects {
  char effectSlots[0x218];
  MenuEffect *menuEffect;
};
class ImageSpaceManager {
public:
  char state[0x18];
  ImageEffects *effects;
};
class ImageSpaceEffectParam;
extern ImageSpaceManager *ImageSpaceManager_pInstance;
extern void ImageSpaceManager_RenderEffect_ImageSpaceManager(ImageSpaceManager *, int, int, int,
                          ImageSpaceEffectParam *);
struct RenderTargetManager;
struct GraphicsRenderer;
extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern GraphicsRenderer BSGraphics_gRenderer;
extern void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(RenderTargetManager *, int, int, int, bool);
extern void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(RenderTargetManager *, int, int, int);
extern void BSGraphics_Renderer_SetClearColor(GraphicsRenderer *, float, float, float, float);
extern void BSGraphics_Renderer_ClearColor(GraphicsRenderer *);
extern void BSGraphics_Renderer_Flush(GraphicsRenderer *);
extern float ImageSpaceEffectPipboyScreen_fScanlineFrequency, ImageSpaceEffectPipboyScreen_fBurstAmount, ImageSpaceEffectPipboyScreen_fVScanState, ImageSpaceEffectPipboyScreen_fVHoldAmount,
    BSShaderManager_St_fPipboyScreenDiffuseIntensityWA, BSShaderManager_St_fPipboyScreenEmitIntensityWA, ImageSpaceEffectPipboyScreen_fBrightness;
extern float ImageSpaceEffectModMenu_fTime, appTimer_fRealTimeDelta;
extern bool ImageSpaceEffectModMenu_bHighlightAll, ImageSpaceEffectModMenu_bScanlines, ImageSpaceEffectModMenu_bPulse;
extern unsigned VatsEffectControl_Targets_iSize;
extern SettingT<INISettingCollection> bPipboyDisableFX;
extern SettingT<INISettingCollection> fPipboyFlickerBrightness;
extern SettingT<INISettingCollection> fPipboyFlickerDelayMax;
extern SettingT<INISettingCollection> fPipboyFlickerDelayMin;
extern SettingT<INISettingCollection> fPipboyFlickerDurationMax;
extern SettingT<INISettingCollection> fPipboyFlickerDurationMin;
extern SettingT<INISettingCollection> fPipboyFlickerFrequency;
extern SettingT<INISettingCollection> fPipboyPulseIntensity;
extern SettingT<INISettingCollection> fPipboyPulseRate;
extern SettingT<INISettingCollection> fPipboyScanlineFrequency;
extern SettingT<INISettingCollection> fPipboyVerticalScanDelayMax;
extern SettingT<INISettingCollection> fPipboyVerticalScanDelayMin;
extern SettingT<INISettingCollection> fPipboyVerticalScanRate;
struct ReadGuard {
  BSReadWriteLock *lock;
  explicit ReadGuard(BSReadWriteLock &value) : lock(&value) {
    BSReadWriteLock_LockForRead(lock);
  }
  ~ReadGuard() {
    if (lock)
      BSReadWriteLock_UnlockRead(lock);
  }
};
namespace Interface3D {
class Renderer {
public:
  char shaderArrays[48];
  BSReadWriteLock CachedQuadsLock;
  char displayOptions[0x28];
  unsigned postfx, highlightfx, omsize;
  char geometry[0xb0 - 0x6c];
  void *pHighlightedElement;
  bool bHighlightOffscreen;
  char highlightState[3];
  OldScreenEffectControl pipfx;
  char otherEffects[0x1c0 - 0xbc - sizeof(OldScreenEffectControl)];
  int iCustomRenderTarget, iCustomSwapTarget;
  char lighting[0x200 - 0x1c8];
  float fMenuDiffuseIntensityWA, fMenuEmitIntensityWA;
  void DrawPostFX();
};
// src: PC_PDB_2019 0x140ae8c10
void Renderer::DrawPostFX() {
  if (postfx == 1) {
    pipfx.SetPulse(fPipboyPulseIntensity.uValue.f, fPipboyPulseRate.uValue.f);
    pipfx.SetFlicker(fPipboyFlickerFrequency.uValue.f,
                     fPipboyFlickerBrightness.uValue.f);
    pipfx.SetFlickerDelay(fPipboyFlickerDelayMin.uValue.f,
                          fPipboyFlickerDelayMax.uValue.f);
    pipfx.SetFlickerDuration(fPipboyFlickerDurationMin.uValue.f,
                             fPipboyFlickerDurationMax.uValue.f);
    pipfx.SetVerticalScanDelay(fPipboyVerticalScanDelayMin.uValue.f,
                               fPipboyVerticalScanDelayMax.uValue.f);
    pipfx.vScanRate = fPipboyVerticalScanRate.uValue.f;
    OldScreenEffectControl_Update(&pipfx);
    ImageSpaceEffectPipboyScreen_fScanlineFrequency =
        pipfx.doScanlines ? fPipboyScanlineFrequency.uValue.f : 0.0f;
    ImageSpaceEffectPipboyScreen_fBurstAmount = pipfx.burstAmount;
    ImageSpaceEffectPipboyScreen_fVScanState = pipfx.vScanState;
    ImageSpaceEffectPipboyScreen_fVHoldAmount = pipfx.uvOffsetY;
    BSShaderManager_St_fPipboyScreenDiffuseIntensityWA = fMenuDiffuseIntensityWA;
    BSShaderManager_St_fPipboyScreenEmitIntensityWA = fMenuEmitIntensityWA;
    ImageSpaceEffectPipboyScreen_fBrightness = pipfx.brightness;
    int input, dest;
    dest = iCustomRenderTarget;
    if (dest == -1) {
      switch (postfx) {
      case 2:
      case 3:
        dest = 63;
        break;
      default: {
        switch (omsize) {
        case 0:
          dest = 60;
          break;
        case 1:
          dest = 63;
          break;
        case 2:
          dest = 64;
          break;
        }
      } break;
      }
    }
    int swap = iCustomSwapTarget;
    if (!postfx || (pHighlightedElement && bHighlightOffscreen)) {
      input = iCustomRenderTarget;
      if (input == -1) {
        switch (postfx) {
        case 2:
        case 3:
          input = 63;
          break;
        default: {
          switch (omsize) {
          case 0:
            input = 60;
            break;
          case 1:
            input = 63;
            break;
          case 2:
            input = 64;
            break;
          }
        } break;
        }
      }
    } else {
      input = swap;
      if (input == -1) {
        switch (postfx) {
        case 2:
        case 3:
          input = 63;
          break;
        default: {
          switch (omsize) {
          case 0:
            input = 61;
            break;
          case 1:
            input = 63;
            break;
          case 2:
            input = 64;
            break;
          }
        } break;
        }
      }
    }
    ImageSpaceManager_RenderEffect_ImageSpaceManager(ImageSpaceManager_pInstance, bPipboyDisableFX.uValue.b ? 72 : 66, input,
                  dest, 0);
  } else if (postfx - 2u <= 1u) {
    int menuTarget = omsize == 0 ? 60 : 52;
    MenuEffect *effect = ImageSpaceManager_pInstance->effects->menuEffect;
    ReadGuard guard(CachedQuadsLock);
    effect->renderer = this;
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 0, 3, 0, false);
    ImageSpaceManager_RenderEffect_ImageSpaceManager(ImageSpaceManager_pInstance, 67, 63, postfx == 3 ? menuTarget : 62, 0);
    if (postfx == 3)
      ImageSpaceManager_RenderEffect_ImageSpaceManager(ImageSpaceManager_pInstance, 68, 37,
                    iCustomRenderTarget == -1 ? 63 : iCustomRenderTarget, 0);
  } else if (postfx >= 4 && postfx <= 6) {
    ImageSpaceEffectModMenu_fTime += appTimer_fRealTimeDelta;
    unsigned mode = postfx;
    ImageSpaceEffectModMenu_bHighlightAll = mode == 5 || mode == 6;
    if (VatsEffectControl_Targets_iSize <= 0u) {
      BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0, 0, 0, 0);
      BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 15, 0);
      BSGraphics_Renderer_ClearColor(&BSGraphics_gRenderer);
      BSGraphics_Renderer_Flush(&BSGraphics_gRenderer);
    }
    if (postfx == 6) {
      ImageSpaceEffectModMenu_bScanlines = false;
      ImageSpaceEffectModMenu_bPulse = false;
    } else {
      ImageSpaceEffectModMenu_bScanlines = true;
      ImageSpaceEffectModMenu_bPulse = true;
    }
    int target;
    target = iCustomRenderTarget;
    if (target == -1) {
      switch (postfx) {
      case 2:
      case 3:
        target = 63;
        break;
      default: {
        switch (omsize) {
        case 0:
          target = 60;
          break;
        case 1:
          target = 63;
          break;
        case 2:
          target = 64;
          break;
        }
      } break;
      }
    }
    ImageSpaceManager_RenderEffect_ImageSpaceManager(ImageSpaceManager_pInstance, 68, 26, target, 0);
  }
}
} // namespace Interface3D
}   // namespace ns_Interface3D_Renderer_DrawPostFX

// @f4 0x140ae9020
namespace ns_Interface3D_Renderer_DrawModel {
class NiVisibleArray;
class NiAccumulator;
class NiDirectionalLight;
class BSGeometry;

class NiColor {
public:
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
    NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}
    float r, g, b;
};

class NiColorA {
public:
    float r, g, b, a;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved0A();
    virtual void Reserved0B();
    virtual void Reserved0C();
    virtual void Reserved0D();
    virtual void Reserved0E();
    virtual void Reserved0F();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved1A();
    virtual void Reserved1B();
    virtual void Reserved1C();
    virtual void Reserved1D();
    virtual void Reserved1E();
    virtual void Reserved1F();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void Reserved26();
    virtual void Reserved27();
    virtual void Reserved28();
    virtual void Reserved29();
    virtual void Reserved2A();
    virtual void Reserved2B();
    virtual void Reserved2C();
    virtual void Reserved2D();
    virtual void Reserved2E();
    virtual void Reserved2F();
    virtual void Reserved30();
    virtual void Reserved31();
    virtual void Reserved32();
    virtual void Reserved33();
    virtual void Reserved34();
    virtual void Reserved35();
    virtual void Reserved36();
    virtual void Reserved37();
    virtual void Reserved38();
    virtual void Reserved39();
    virtual void AttachChild(NiAVObject *apChild, bool abFirstAvail);
    virtual void Reserved3B();
    virtual void Reserved3C();
    virtual void DetachChild(NiAVObject *apChild);

    char pad08[0x98];
    NiPoint3 worldTranslate;
};

class NiCamera : public NiAVObject {
};

class ShadowSceneNode : public NiAVObject {
};

class NiUpdateData {
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), pParent(0), uiFlags(0) {}
    float fTime;
    void *pCamera;
    void *pParent;
    unsigned uiFlags;
};

class BSShaderAccumulator {
public:
    char pad000[0xb1];
    bool bRenderDecals;
    char pad0b2[0x558 - 0xb2];
    ShadowSceneNode *pActiveShadowSceneNode;
    unsigned eRenderMode;
    char pad564[0x570 - 0x564];
    NiPoint3 EyePosition;
};

class BSCullingProcess {
public:
    BSCullingProcess(NiVisibleArray *apVisibleSet);
    virtual ~BSCullingProcess();

    bool bUseVirtualAppend;
    NiVisibleArray *pVisibleSet;
    NiCamera *pCamera;
    char pad020[0x158 - 0x20];
    unsigned eCullMode;
    char pad15c[0x1a0 - 0x15c];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual bool IsActive();

    bool bIsActive;
};

class ImageSpaceEffectOption : public ImageSpaceEffect {
public:
    void SetOption(bool abValue) {
        bOption = abValue;
        bIsActive = bEnabled || bOption;
    }
    char pad010[0x120 - 0x10];
    bool bEnabled;
    bool bOption;
};

struct ImageSpaceEffects {
    char pad000[0x228];
    ImageSpaceEffect *pEffectA;
    ImageSpaceEffect *pEffectB;
    ImageSpaceEffectOption *pEffectC;
};

class ImageSpaceManager {
public:
    char pad00[0x18];
    ImageSpaceEffects *pEffects;
};

struct RenderPassState {
    void SetTarget(void *apTarget) {
        if (pTarget != apTarget) {
            uiDirty |= 0x40;
            pTarget = apTarget;
        }
    }
    char pad000[0x14];
    unsigned uiDirty;
    char pad018[0x410 - 0x18];
    void *pTarget;
};

struct RenderPassContext {
    char pad0000[0x1b70];
    RenderPassState state;
};

struct RenderTargetData {
    unsigned uiWidth;
    char pad04[0x1c];
};

struct RenderTargetManager {
    RenderTargetData RenderTargetDataA[100];
    char padc80[0xf88 - 0xc80];
    float fWidthRatio;
};

class BSDistantObjectInstanceRenderer {
public:
    char pad00[0x70];
    bool bEnabled;
};

struct GraphicsState;
struct GraphicsRenderer;

template <class T>
class NiPointer {
public:
    operator T *() const { return pObject; }
    T *operator->() const { return pObject; }
    T *pObject;
};

extern void BSShaderManager_SetShadowSceneNode(int aiIndex, ShadowSceneNode *apSSN);
extern void BSGraphics_State_CacheCameraData(GraphicsState *self, const NiCamera *apCamera, bool aAddJitter);
extern void BSGraphics_State_SetCameraData(GraphicsState *self, const NiCamera *apCamera, bool aAddJitter, float aDepthNear, float aDepthFar);
extern void BSCullingProcess_SetAccumulator(BSCullingProcess *self, NiAccumulator *apAccumulator);
extern void SettingHandlerMap_SettingUpdated(const Setting &arSetting);
extern void BSShaderManager_GetDirectionalAmbientColors(NiColor (*aOutColorsA)[2], bool abOriginalSettings);
extern void BSShaderManager_SetDirectionalAmbientColors(const NiColor (*aColorsA)[2], const NiColor &arSpecular, float afScale);
extern void ShadowSceneNode_ProcessQueuedLights(ShadowSceneNode *self, BSCullingProcess *apCullingProcess);
extern void NiAVObject_Update(NiAVObject *self, NiUpdateData &arData);
extern void ShadowSceneNode_SetSunLight(ShadowSceneNode *self, NiDirectionalLight *apLight);
extern void BSGraphics_Renderer_ResetZPrePass(GraphicsRenderer *self);
extern void BSShaderUtil_AccumulateScene(NiCamera *apCamera, NiAVObject *apScene, BSCullingProcess &aCuller, bool abFadeNodeOnVisible);
extern void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(RenderTargetManager *self, int aDepthStencilTarget, int aMode, int aSlice, bool abUseHTILE);
extern void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(RenderTargetManager *self, int aIndex, int aRenderTarget, int aMode);
extern void BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(RenderTargetManager *self);
extern void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(RenderTargetManager *self);
extern BSDistantObjectInstanceRenderer &BSDistantObjectInstanceRenderer_QInstance();
extern void BSGraphics_Renderer_Flush(GraphicsRenderer *self);
extern void BSShaderUtil_RenderSceneDeferred(NiCamera *apCamera, BSShaderAccumulator *apAccumulator, BSCullingProcess &aCuller, ShadowSceneNode *apSSN, int auiOutputTarget, int auiDepthBuffer, bool aRenderAlphaMask, bool aCameraJitter);
extern void BSShaderUtil_RenderScene(NiCamera *apCamera, BSShaderAccumulator *apAccumulator, bool abAddTemporalAAJitter);
extern void BSShaderAccumulator_ClearGroupPasses(BSShaderAccumulator *self, int aiGroup, bool abValue);
extern void BSShaderUtil_ClearRenderPasses(NiAVObject *apRoot);

extern GraphicsState BSGraphics_gState;
extern GraphicsRenderer BSGraphics_gRenderer;
extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern ImageSpaceManager *ImageSpaceManager_pInstance;
extern SettingT<INISettingCollection> NVHBAO_bEnable;
extern __declspec(thread) RenderPassContext *BSGraphics_pCurContext;
extern RenderPassContext *BSGraphics_pDefaultContext;
extern bool BSShaderManager_St_ForceEffectShaderPremultAlpha;
extern bool ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync;
extern __declspec(align(16)) NiColorA BSShaderManager_St_AmbientSpecular_r;
extern NiColor NiColor_BLACK;
extern float BSShaderManager_St_MenuScreenBlendParams_r;
extern bool BSShaderManager_St_bMenuScreenPremultAlpha;
extern NiCamera *BSShaderManager_spCamera;
extern unsigned char BSShaderManager_St_cSceneGraph;
extern float BSShaderManager_St_fMenuScreenAlpha;
extern bool BSShaderManager_St_bDeferredRGBEmit;
extern unsigned uPipboyTargetWidth_uValue_str;

inline RenderPassState &CurrentPassState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

namespace Interface3D {
class Renderer {
public:
    struct LightParams;

    char ColorFXInfosA[24];
    char BackgroundFXInfosA[24];
    char CachedQuadsLock[8];
    NiColorA ClearColor;
    float OpacityAlpha;
    bool bEnabled;
    bool _Offscreen3DEnabled;
    bool bHideScreenWhenDisabled;
    bool bUsePremultAlpha;
    bool bClearRenderTarget;
    bool bClearDepthStencilMainScreen;
    bool bClearDepthStencilOffscreen;
    bool bPostAA;
    bool bUseFullPremultAlpha;
    bool AlwaysRenderWhenEnabled;
    bool bDefRenderMainScreen;
    bool EnableAO;
    bool UseLongRangeCamera;
    bool NeedsLightSetup;
    bool NeedsLightSetupOffscreen;
    int bgmode;
    int postfx;
    int highlightfx;
    int omsize;
    int screenmode;
    int eMenuBlend;
    int eDepth;
    NiPointer<NiAVObject> spWorldAttachedElementRoot;
    NiPointer<NiAVObject> spScreenAttachedElementRoot;
    NiPointer<NiAVObject> spOffscreenElement;
    char spDisplayGeometryA[24];
    NiAVObject *pElementRequiringFullVieport;
    NiAVObject *pHighlightedElement;
    bool bHighlightOffscreen;
    char pipfx[112];
    char vatsfx[112];
    NiPointer<BSShaderAccumulator> spAccum;
    NiPointer<NiCamera> spCamera_PipboyAspect;
    NiPointer<NiCamera> spCamera_NativeAspect;
    NiPointer<NiCamera> spCamera_NativeAspect_LongRange;
    int iCustomRenderTarget;
    int iCustomSwapTarget;
    char MainLightsA[24];
    char OffscreenLightsA[24];
    float fMenuDiffuseIntensity;
    float fMenuEmitIntensity;
    float fMenuDiffuseIntensityWA;
    float fMenuEmitIntensityWA;
    const char *strName;
    const char *strScreenGeomName;
    const char *strScreenMaterialName;
    const char *strMaskedGeomName;
    const char *strMaskedMaterialName;
    NiDirectionalLight *pDirectionalLight;
    NiPointer<ShadowSceneNode> spScreenSSN;
    NiPointer<ShadowSceneNode> spOffscreenSSN;

    void DrawModel(NiAVObject *apRoot, ShadowSceneNode *apSSN, NiCamera *apCamera, unsigned auiTarget, bool abUseForwardRenderer, bool bClearDepthStencil, bool aCameraJitter);
};
}

extern void Interface3D_Renderer_UpdateLights(Interface3D::Renderer *self, void *LightList, ShadowSceneNode *apSSN, bool &arNeedsSetup);

// src: PC_PDB_2019 0x140ae9020
void Interface3D::Renderer::DrawModel(NiAVObject *apRoot, ShadowSceneNode *apSSN, NiCamera *apCamera, unsigned auiTarget, bool abUseForwardRenderer, bool bClearDepthStencil, bool aCameraJitter) {
    BSShaderManager_SetShadowSceneNode(4, apSSN);
    BSGraphics_State_CacheCameraData(&BSGraphics_gState, apCamera, aCameraJitter);
    BSGraphics_State_SetCameraData(&BSGraphics_gState, apCamera, aCameraJitter, 0.0f, 1.0f);

    BSCullingProcess culler(0);
    culler.eCullMode = 0;
    BSCullingProcess_SetAccumulator(&culler, reinterpret_cast<NiAccumulator *>(spAccum.pObject));
    culler.pCamera = apCamera;
    spAccum->pActiveShadowSceneNode = apSSN;
    spAccum->EyePosition = apCamera->worldTranslate;
    spAccum->eRenderMode = abUseForwardRenderer ? 0 : 0x18;
    spAccum->bRenderDecals = !abUseForwardRenderer;

    BSShaderManager_St_ForceEffectShaderPremultAlpha = bUseFullPremultAlpha ? true : BSShaderManager_St_ForceEffectShaderPremultAlpha;
    bool bOldState = ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync;
    ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync = false;

    bool bOldSetting = NVHBAO_bEnable.uValue.b;
    bool bOldEffectA = ImageSpaceManager_pInstance->pEffects->pEffectA->IsActive();
    bool bOldEffectB = ImageSpaceManager_pInstance->pEffects->pEffectB->IsActive();
    bool bOldOption = ImageSpaceManager_pInstance->pEffects->pEffectC->bOption;
    if (!EnableAO) {
        ImageSpaceManager_pInstance->pEffects->pEffectB->bIsActive = false;
        NVHBAO_bEnable.uValue.b = false;
        SettingHandlerMap_SettingUpdated(NVHBAO_bEnable);
        ImageSpaceManager_pInstance->pEffects->pEffectA->bIsActive = false;
        ImageSpaceManager_pInstance->pEffects->pEffectC->SetOption(false);
    }

    NiColor diramb[3][2];
    NiColor dirambold[3][2];
    NiColorA ambspecold = BSShaderManager_St_AmbientSpecular_r;
    BSShaderManager_GetDirectionalAmbientColors(dirambold, true);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 2; ++j)
            diramb[i][j] = NiColor_BLACK;
    }
    BSShaderManager_SetDirectionalAmbientColors(diramb, NiColor_BLACK, 0.0f);

    float fBlend = 0.0f;
    if (eMenuBlend != 0)
        fBlend = 1.0f;
    BSShaderManager_St_MenuScreenBlendParams_r = fBlend;
    BSShaderManager_St_bMenuScreenPremultAlpha = bUsePremultAlpha;
    BSShaderManager_St_fMenuScreenAlpha = OpacityAlpha;
    BSShaderManager_spCamera = apCamera;
    BSShaderManager_St_cSceneGraph = 4;

    apSSN->AttachChild(apCamera, true);
    apSSN->AttachChild(apRoot, true);
    if (apSSN == spScreenSSN)
        Interface3D_Renderer_UpdateLights(this, MainLightsA, spScreenSSN, NeedsLightSetup);
    if (apSSN == spOffscreenSSN)
        Interface3D_Renderer_UpdateLights(this, OffscreenLightsA, spOffscreenSSN, NeedsLightSetupOffscreen);
    ShadowSceneNode_ProcessQueuedLights(apSSN, &culler);

    NiUpdateData upd;
    NiAVObject_Update(apSSN, upd);
    if (pDirectionalLight)
        ShadowSceneNode_SetSunLight(apSSN, pDirectionalLight);
    if (!abUseForwardRenderer)
        BSGraphics_Renderer_ResetZPrePass(&BSGraphics_gRenderer);
    BSShaderUtil_AccumulateScene(apCamera, apSSN, culler, true);

    if (!abUseForwardRenderer) {
        BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, bClearDepthStencil ? 1 : 3, 0, false);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 0x1a, 0);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, 0x1b, 0);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 2, 0x1d, 0);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 3, 0x1e, 0);
        if (BSShaderManager_St_bDeferredRGBEmit)
            BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 4, 0x1f, 0);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 5, 0x20, 3);
        if (apRoot == pElementRequiringFullVieport)
            BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(&BSGraphics_gRenderTargetManager);
        else
            BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);

        bool bDistantEnabled = BSDistantObjectInstanceRenderer_QInstance().bEnabled;
        if (bDistantEnabled)
            BSDistantObjectInstanceRenderer_QInstance().bEnabled = false;
        BSGraphics_Renderer_Flush(&BSGraphics_gRenderer);
        CurrentPassState().SetTarget(0);
        BSShaderUtil_RenderSceneDeferred(apCamera, spAccum, culler, apSSN, auiTarget, 1, postfx == 3, aCameraJitter);
        if (bDistantEnabled)
            BSDistantObjectInstanceRenderer_QInstance().bEnabled = true;

        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, auiTarget, 3);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, 3);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 2, -1, 3);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 3, -1, 3);
        if (BSShaderManager_St_bDeferredRGBEmit)
            BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 4, -1, 3);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 5, -1, 0);
    } else {
        unsigned uiWidth = static_cast<unsigned>(static_cast<float>(BSGraphics_gRenderTargetManager.RenderTargetDataA[static_cast<int>(auiTarget)].uiWidth) * BSGraphics_gRenderTargetManager.fWidthRatio);
        BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, uiWidth == uPipboyTargetWidth_uValue_str ? 3 : 1, bClearDepthStencil ? 5 : 3, 0, false);
        if (apRoot == pElementRequiringFullVieport)
            BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(&BSGraphics_gRenderTargetManager);
        else
            BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
        BSShaderUtil_RenderScene(apCamera, spAccum, aCameraJitter);
    }
    if (omsize == 0)
        BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 3, 3, 0, false);

    apSSN->DetachChild(apCamera);
    apSSN->DetachChild(apRoot);
    if (pDirectionalLight)
        ShadowSceneNode_SetSunLight(apSSN, 0);
    BSShaderAccumulator_ClearGroupPasses(spAccum, 5, false);
    BSShaderUtil_ClearRenderPasses(apRoot);

    BSShaderManager_St_ForceEffectShaderPremultAlpha = false;
    BSShaderManager_SetDirectionalAmbientColors(dirambold, NiColor(ambspecold.r, ambspecold.g, ambspecold.b), ambspecold.a);
    if (!EnableAO) {
        ImageSpaceManager_pInstance->pEffects->pEffectB->bIsActive = bOldEffectB;
        NVHBAO_bEnable.uValue.b = bOldSetting;
        SettingHandlerMap_SettingUpdated(NVHBAO_bEnable);
        ImageSpaceManager_pInstance->pEffects->pEffectA->bIsActive = bOldEffectA;
        ImageSpaceManager_pInstance->pEffects->pEffectC->SetOption(bOldOption);
    }
    BSShaderManager_St_cSceneGraph = 0;
    ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync = bOldState;
}
}   // namespace ns_Interface3D_Renderer_DrawModel

// @f4 0x140ae99b0
namespace ns_Interface3D_Renderer_SetupDisplay {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class NiProperty;

// A material; its unique code is 0 until it has been registered.  src: PC_PDB_2019 BSShaderMaterial
class BSShaderMaterial {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t uiUniqueCode;
};

// The shader of a geometry.  src: PC_PDB_2019 BSShaderProperty
class BSShaderProperty {
public:
    void SetMaterial(BSShaderMaterial* apMaterial, bool abModifyFlags);
    void SetFlag(uint32_t auiFlag, bool abValue);
    void ClearRenderPasses();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSShaderMaterial* pMaterial;
};

// A renderable leaf of the scene graph.  src: PC_PDB_2019 BSGeometry
class BSGeometry {
public:
    virtual ~BSGeometry();
    virtual void DeleteThis();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168(bool abValue);

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t m_uiRefCount;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    NiProperty* spAlphaProperty;
    BSShaderProperty* spShaderProperty;
};

// A counted reference to a geometry.  src: PC_PDB_2019 NiPointer
class Unknown_Ptr {
public:
    Unknown_Ptr(BSGeometry* object) : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    Unknown_Ptr(const Unknown_Ptr& other) : m_pObject(other.m_pObject)
    {
        BSGeometry* held = other.m_pObject;
        if (held) {
            held->IncRefCount();
        }
        m_pObject = held;
    }
    ~Unknown_Ptr()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    bool operator==(const Unknown_Ptr& other) const { return m_pObject == other.m_pObject; }

    BSGeometry* m_pObject;
};

// A BSTArray of geometry references on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const Unknown_Ptr& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<Unknown_Ptr*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const Unknown_Ptr& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Ptr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (static_cast<Unknown_Ptr*>(data) + index) Unknown_Ptr(item);
        }
    }

    void AddUnique(const Unknown_Ptr& item)
    {
        if (GetItemIndex(item) == (uint32_t)-1) {
            Add(item);
        }
    }
};

namespace Interface3D {

// One 3D menu renderer.  src: PC_PDB_2019 Interface3D::Renderer
class Renderer {
private:
    void SetupDisplay(BSGeometry* apDisplay);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t omsize;
    uint32_t screenmode;
    uint64_t unk70;
    uint64_t spWorldAttachedElementRoot;
    uint64_t spScreenAttachedElementRoot;
    uint64_t spOffscreenElement;
    Unknown_Array spDisplayGeometryA;
};

// src: PC_PDB_2019 0x140ae99b0
// Adds the display geometry to the display list once, gives its shader a registered material, sets the shader flags
// for the offscreen menu size and rebuilds its render passes.
void Renderer::SetupDisplay(BSGeometry* apDisplay)
{
    spDisplayGeometryA.AddUnique(Unknown_Ptr(apDisplay));
    BSShaderProperty* pShader = apDisplay->spShaderProperty;
    if (!pShader->pMaterial->uiUniqueCode) {
        pShader->SetMaterial(pShader->pMaterial, true);
    }
    if (!omsize) {
        pShader->SetFlag(60, true);
        pShader->SetFlag(55, false);
    } else {
        pShader->SetFlag(60, false);
        pShader->SetFlag(55, true);
    }
    apDisplay->Unk168(false);
    pShader->ClearRenderPasses();
}

}
}   // namespace ns_Interface3D_Renderer_SetupDisplay

// @f4 0x140aeb7f0
namespace ns_BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_dtor {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class Interface3D
{
public:
    class Renderer
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct LightParams
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            NiPointer<NiRefObject> unk18;
            NiPointer<NiRefObject> unk20;
        };
    };
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x140aeb7f0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_dtor

// @f4 0x140aebf50
namespace ns_BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_Clear {
// The engine's reference-counted base: a vtable, then the count (layout inferred from how this function uses it).
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
		if (uiNewRefCount == 0) {
			DeleteThis();
		}
	}

	uint32_t m_uiRefCount;
};

// A smart pointer that drops its reference when it goes away (layout inferred from how this function uses it).
template <class T>
class NiPointer {
public:
	~NiPointer()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};

namespace Interface3D {
class Renderer {
public:
	// One light of the renderer: 40 bytes, two reference-counted objects in its last 16 (size and members inferred
	// from this function). The first 24 bytes are not used by this function and their fields are not known yet.
	struct LightParams {
		uint8_t header[0x18];
		NiPointer<NiRefObject> spFirst;
		NiPointer<NiRefObject> spSecond;
	};
};
}

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x140aebf50
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	void Clear(bool abFreeMemory);

	// Runs the destructor of aiCount elements, starting at aiStartIndex.
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* item = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++item) {
			item->~T();
		}
	}
};

// Destroys every element, frees the block when asked, and empties the array.
// src: PC_PDB_2019 0x140aebf50
template <>
void BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
	if (data) {
		DestructItems(0, size);
		if (abFreeMemory) {
			Deallocate();
		}
		size = 0;
	}
}
}   // namespace ns_BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_Clear

// @f4 0x142bcb5b0
namespace ns_atexit_fLongRangeUICameraFarDistance {
// src: PC_PDB_2019 0x142a82090: fLongRangeUICameraFarDistance. One definition, two functions: its dynamic initializer 0x142a82090 and its atexit
// destructor 0x142bcb5b0.
SettingT<INISettingCollection> fLongRangeUICameraFarDistance("fLongRangeUICameraFarDistance:Interface", 25000.0f);
}   // namespace ns_atexit_fLongRangeUICameraFarDistance

// @f4 0x142bcb5f0
namespace ns_atexit_fLongRangeUICameraNearDistance {
// src: PC_PDB_2019 0x142a82100: fLongRangeUICameraNearDistance. One definition, two functions: its dynamic initializer 0x142a82100 and its atexit
// destructor 0x142bcb5f0.
SettingT<INISettingCollection> fLongRangeUICameraNearDistance("fLongRangeUICameraNearDistance:Interface", 100.0f);
}   // namespace ns_atexit_fLongRangeUICameraNearDistance

// @f4 0x142bcb630
namespace ns_atexit_fUICameraFarDistance {
// src: PC_PDB_2019 0x142a82170: fUICameraFarDistance. One definition, two functions: its dynamic initializer 0x142a82170 and its atexit
// destructor 0x142bcb630.
SettingT<INISettingCollection> fUICameraFarDistance("fUICameraFarDistance:Interface", 15000.0f);
}   // namespace ns_atexit_fUICameraFarDistance

// @f4 0x142bcb670
namespace ns_atexit_fUICameraNearDistance {
// src: PC_PDB_2019 0x142a821e0: fUICameraNearDistance. One definition, two functions: its dynamic initializer 0x142a821e0 and its atexit
// destructor 0x142bcb670.
SettingT<INISettingCollection> fUICameraNearDistance("fUICameraNearDistance:Interface", 15.0f);
}   // namespace ns_atexit_fUICameraNearDistance
