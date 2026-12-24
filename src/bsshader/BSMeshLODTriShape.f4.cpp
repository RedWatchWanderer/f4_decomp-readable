// Functions of bsshader/BSMeshLODTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1428bcdf0
namespace ns_BSMeshLODTriShape_CreateClone {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


extern __declspec(thread) unsigned int etMemContextS_2;
class NiCloningProcess;
class MemoryContext {
public:
    explicit MemoryContext(unsigned int current) : previous(etMemContextS_2) { etMemContextS_2 = current; }
    ~MemoryContext() { etMemContextS_2 = previous; }
private:
    unsigned int previous;
};

template<class Storage> struct NiTFlags {
    Storage bits;
    void Set(Storage mask) { bits |= mask; }
};
struct NiTransform {
    __declspec(align(16)) float rotation[3][4];
    float translation[3];
    float scale;
};
struct NiBound { float center[3], radius; };
class NiObjectNET : public NiObject {
public:
    const char* name;
    class NiTimeController* controllers;
    class NiExtraDataContainer* extra;
};
class NiAVObject : public NiObjectNET {
public:
    class NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    class NiCollisionObject* collisionObject;
    NiTFlags<uint64_t> flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType, meshLODFadingLevel, currentMeshLODLevel, previousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    class NiProperty* properties[2];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char type;
    bool registered;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape();
    void CopyMembers(BSTriShape* clone, NiCloningProcess& process);
    unsigned int TriangleCount;
    unsigned short VertexCount;

};

static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSMeshLODTriShape : public BSTriShape {
public:
    BSMeshLODTriShape() {
        type = 5;
        flags.Set(0x1000);
        for (unsigned int i = 0; i < 3; ++i)
            uiNumPrimitivesA[i] = 0;
    }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    virtual ~BSMeshLODTriShape();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton()->Allocate(size, 16, true); }
    unsigned int uiNumPrimitivesA[3];
};

// src: PC_PDB_2019 0x1428bcdf0
NiObject* BSMeshLODTriShape::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(0x3B);
    BSMeshLODTriShape* clone = new BSMeshLODTriShape();
    CopyMembers(clone, kCloning);
    for (unsigned int i = 0; i < 3; ++i)
        clone->uiNumPrimitivesA[i] = uiNumPrimitivesA[i];
    return clone;
}
}   // namespace ns_BSMeshLODTriShape_CreateClone

// @f4 0x1428bd300
namespace ns_BSMeshLODTriShape_OnVisible {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

class NiCullingProcess;

struct ShaderPropertyData
{
    char pad000[0x11d];
    uint8_t mode;       // 0x11d
    uint8_t lodFlags;   // 0x11e
};

struct ShaderProperty
{
    char pad000[0x48];
    ShaderPropertyData* data;     // 0x48
};

class BSGeometry
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void OnVisible(NiCullingProcess& kCuller);
    char pad008[0x138 - 8];
    ShaderProperty* shaderProperty;   // 0x138 placeholder
};

struct ScopedContext
{
    uint32_t saved;
    ScopedContext(uint32_t v) throw() { saved = etMemContextS_2; etMemContextS_2 = v; }
    ~ScopedContext() throw() { etMemContextS_2 = saved; }
};

class BSMeshLODTriShape : public BSGeometry
{
public:
    virtual void OnVisible(NiCullingProcess& kCuller);
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLodMode) const;
    char pad140[0x170 - 0x140];
    unsigned int uiNumPrimitivesA[3];
};

// src: PC_PDB_2019 0x1428bd300
void BSMeshLODTriShape::OnVisible(NiCullingProcess& kCuller)
{
    ScopedContext scope(0x3f);
    ShaderPropertyData* data = shaderProperty->data;
    unsigned int lod = data->lodFlags;
    bool b = data->mode != 2;
    bool a = GetNumPrimitivesAtLodMode(lod) != 0;
    if (b)
        b = GetNumPrimitivesAtLodMode(lod | 0x80) != 0;
    if (a || b)
        BSGeometry::OnVisible(kCuller);
}
}   // namespace ns_BSMeshLODTriShape_OnVisible
