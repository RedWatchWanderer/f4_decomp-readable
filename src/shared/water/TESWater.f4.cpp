// Functions of shared/water/TESWater in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x1407dc130
namespace ns_TESWaterDisplacement_ctor {
extern long NiRefObject_ms_uiObjects;

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    NiPointer& operator=(T* rhs)
    {
        T* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    T* object;
};

class DisplacementSource
{
public:
    virtual ~DisplacementSource();

    long refCount;  // 08
};

template <class T>
class SourcePointer
{
public:
    SourcePointer() : object(0) {}

    SourcePointer& operator=(T* rhs)
    {
        T* old = object;
        if (rhs != old)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* object;
};

struct NiPoint2
{
    NiPoint2(const NiPoint2& other) : x(other.x), y(other.y) {}

    float x;
    float y;
};

struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x;
    float y;
    float z;
};

struct WaterCamera
{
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
    NiPoint2 position;  // D0
};

extern WaterCamera* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_32;

NiRefObject* TESWaterSystem_CreateDisplacementGeometry(void* manager, NiPoint3* position);

// src: RTTI (TESWaterDisplacement vtable)
class TESWaterDisplacement : public NiRefObject
{
public:
    TESWaterDisplacement(float magnitude, void* owner, DisplacementSource* source);
    virtual ~TESWaterDisplacement();

    SourcePointer<DisplacementSource> source;  // 10
    void* owner;                               // 18
    float magnitude;                           // 20
    uint32_t unk24;                            // 24
    bool active;                               // 28
    NiPointer<NiRefObject> object;             // 30
};

TESWaterDisplacement::TESWaterDisplacement(float magnitude, void* owner, DisplacementSource* source)
    : owner(owner), magnitude(magnitude), active(false)
{
    this->source = source;
    NiPoint3 position(0.0f, 0.0f, 0.0f);
    if (pPlayer_2)
    {
        NiPoint2 cameraPosition = pPlayer_2->position;
        position.x = cameraPosition.x;
        position.y = cameraPosition.y;
        position.z = this->magnitude;
    }
    object = TESWaterSystem_CreateDisplacementGeometry(BSTSingletonSDMBase_pinstanceS_32, &position);
}
}   // namespace ns_TESWaterDisplacement_ctor

// @f4 0x1407dc430
namespace ns_TESWaterNormals_ctor {
// The base of every reference-counted scene object.  src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
    // The count of live objects (ms_uiObjects).  src: modding community (Gamebryo)
    static long NiRefObject_ms_uiObjects;
};
// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
    NiPointer& operator=(T* object)
    {
        T* old = pObject;
        if (old != object) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            pObject = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& other) { return *this = other.pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

// A reference count kept in the object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    long refCount;
};
// A counted pointer to an object with its own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    BSTSmartPointer& operator=(T* object)
    {
        T* old = pointer;
        if (object != old) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            pointer = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
    T* operator->() const { return pointer; }
    T* pointer;
};

// src: PC_PDB_2019 (class name)
class NiTexture : public NiRefObject {
};

// The base of the shader materials.  src: PC_PDB_2019 (class name)
class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
    virtual ~BSShaderMaterial();
    // The rest of the base material.  src: reasoned
    char unk10[0x28];
};
// The material of a water surface.  src: PC_PDB_2019 (class name, field names)
class BSWaterShaderMaterial : public BSShaderMaterial {
public:
    NiPointer<NiTexture> spStaticReflectionMap;
    NiPointer<NiTexture> spNormalMap01;
    NiPointer<NiTexture> spNormalMap02;
    NiPointer<NiTexture> spNormalMap03;
    // The colours and parameters up to the reflection plane (NiColorA kShallowColor to kNormalsAmplitude).  src: reasoned
    char kShallowColor[0xf0];
    // The reflection plane (an NiPlane).  src: reasoned
    float kReflectPlane[4];
    int uwTexOffsetX;
    int uwTexOffsetY;
    bool bUpdateConstants;
    bool bUseDefaultReflectionTexture;
    bool bUseSSR;
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// The texture loader.  src: PC_PDB_2019 (namespace name)
namespace BSTextureDB {
    // src: PC_PDB_2019 (struct name)
    struct DBTraits;
}
// The engine's resource loaders.  src: PC_PDB_2019 (namespace name)
namespace BSResource {
    // src: PC_PDB_2019 (enum name)
    enum ErrorCode { RC_OK = 0 };
    // src: PC_PDB_2019 (class name)
    template <class Traits>
    class EntryDB;
    // src: PC_PDB_2019 (struct name)
    template <class Traits, class DB>
    struct EntryDBTraits {
        // src: PC_PDB_2019 (struct name)
        struct CArgs;
    };
    // src: PC_PDB_2019 (class name)
    template <class T, class Args>
    class Entry;
    // A handle to a resource that may still be loading.  src: PC_PDB_2019 (class name); layout src: reasoned
    template <class E, class DB>
    class RHandleType {
    public:
        RHandleType() : pEntry(0) {}
        E* pEntry;
    };
}
namespace BSTextureDB {
    // src: PC_PDB_2019 (type names)
    typedef BSResource::EntryDB<DBTraits> DBType;
    typedef BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<DBTraits, DBType>::CArgs>, DBType> HandleType;
    // src: PC_PDB_2019 (bound name); parameter names src: reasoned
    BSResource::ErrorCode Request(const char* name, HandleType& handle, bool a3, bool a4, unsigned int a5, unsigned int a6,
                                  bool a7, bool a8, bool a9);
}

// src: PC_PDB_2019 (class name)
class TESWaterForm;
// TESWaterForm::GetNoiseTextureName  // src: PC_PDB_2019
const char* TESWaterForm_GetNoiseTextureName(TESWaterForm* form, unsigned int index);

// Whether the water noise textures are used.  src: reasoned
extern bool TESWaterSystem_bUsePerWorldSpaceWaterNoise_uValue_str;

// The noise textures of a water form.  src: PC_PDB_2019 (class name, field names)
class TESWaterNormals : public NiRefObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESWaterNormals(TESWaterForm* apType, BSWaterShaderMaterial* apMaterial);
    unsigned char ucFlags;
    TESWaterForm* pWaterType;
    float fNoiseScale;
    BSTSmartPointer<BSWaterShaderMaterial> spWaterMaterial;
    BSTextureDB::HandleType hNormalMap01;
    BSTextureDB::HandleType hNormalMap02;
    BSTextureDB::HandleType hNormalMap03;
};

TESWaterNormals::TESWaterNormals(TESWaterForm* apType, BSWaterShaderMaterial* apMaterial)
{
    MemoryContextScope context(0x22);
    ucFlags = 0;
    pWaterType = apType;
    fNoiseScale = 0.0f;
    spWaterMaterial = apMaterial;
    if (TESWaterSystem_bUsePerWorldSpaceWaterNoise_uValue_str) {
        BSTextureDB::Request(TESWaterForm_GetNoiseTextureName(apType, 0), hNormalMap01, false, false, 0, 0, false, false, true);
        BSTextureDB::Request(TESWaterForm_GetNoiseTextureName(apType, 1), hNormalMap02, false, false, 0, 0, false, false, true);
        BSTextureDB::Request(TESWaterForm_GetNoiseTextureName(apType, 2), hNormalMap03, false, false, 0, 0, false, false, true);
    }
}
}   // namespace ns_TESWaterNormals_ctor

// @f4 0x1407df1d0
namespace ns_TESWaterSystem_RemoveWater {
class TESWaterObject; class TESWaterReflections; class TESWaterNormals; class TESWaterDisplacement;
class TESWaterForm; class TESObjectCELL; class TESWorldSpace; class BSFixedString;
class NiAVObject; class NiNode; class BSMultiBoundAABB;
class NiPoint2 {public:float x,y;};
class NiPlane {public:NiPoint3 m_kNormal;float m_fConstant;};

class NiRefObject
{
public:
 virtual ~NiRefObject();
 virtual void DeleteThis();
 void IncRefCount(){_InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));}
 void DecRefCount(){const unsigned int newRefCount=_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));if(newRefCount==0)DeleteThis();}
 unsigned int m_uiRefCount;
};
template<class T>class NiPointer
{
public:
 NiPointer():m_pObject(0){}
 NiPointer(T* object):m_pObject(object){if(object)object->IncRefCount();}
 NiPointer(const NiPointer& other):m_pObject(other.m_pObject){if(m_pObject)m_pObject->IncRefCount();}
 template<class U>NiPointer(const NiPointer<U>& other):m_pObject(other.m_pObject){if(m_pObject)m_pObject->IncRefCount();}
 ~NiPointer(){T* object=m_pObject;if(object)object->DecRefCount();}
 void reset(){T* old=m_pObject;if(old){m_pObject=0;old->DecRefCount();}}
 T* m_pObject;
};

template<class T,class Allocator=BSTArrayHeapAllocator>class BSTArray:public Allocator,public BSTArrayBase
{
public:
 T& operator[](unsigned int index){return static_cast<T*>(this->data)[index];}
 const T& operator[](unsigned int index)const{return static_cast<const T*>(this->data)[index];}
 void DestructItems(unsigned int index,unsigned int count)
 {
  for(unsigned int i=0;i<count;++i)(*this)[index+i].~T();
 }
 void RemoveFast(unsigned int index,unsigned int count)
 {
  unsigned int numToMove=count;
  const unsigned int remaining=this->size-index-count;
  if(remaining<numToMove)numToMove=remaining;
  this->DestructItems(index,count);
  this->MoveItems(this->data,index,this->size-numToMove,numToMove,sizeof(T));
  this->size-=count;
 }
};
template<>void BSTArray<NiPointer<TESWaterDisplacement>,BSTArrayHeapAllocator>::RemoveFast(unsigned int,unsigned int);

class NiObject:public NiRefObject {};
class NiObjectNET:public NiObject {};
class NiAVObject:public NiObjectNET
{
public:
 virtual void ReservedSceneVirtual02();
 virtual void ReservedSceneVirtual03();
 virtual void ReservedSceneVirtual04();
 virtual void ReservedSceneVirtual05();
 virtual void ReservedSceneVirtual06();
 virtual void ReservedSceneVirtual07();
 virtual void ReservedSceneVirtual08();
 virtual void ReservedSceneVirtual09();
 virtual void ReservedSceneVirtual10();
 virtual void ReservedSceneVirtual11();
 virtual void ReservedSceneVirtual12();
 virtual void ReservedSceneVirtual13();
 virtual void ReservedSceneVirtual14();
 virtual void ReservedSceneVirtual15();
 virtual void ReservedSceneVirtual16();
 virtual void ReservedSceneVirtual17();
 virtual void ReservedSceneVirtual18();
 virtual void ReservedSceneVirtual19();
 virtual void ReservedSceneVirtual20();
 virtual void ReservedSceneVirtual21();
 virtual void ReservedSceneVirtual22();
 virtual void ReservedSceneVirtual23();
 virtual void ReservedSceneVirtual24();
 virtual void ReservedSceneVirtual25();
 virtual void ReservedSceneVirtual26();
 virtual void ReservedSceneVirtual27();
 virtual void ReservedSceneVirtual28();
 virtual void ReservedSceneVirtual29();
 virtual void ReservedSceneVirtual30();
 virtual void ReservedSceneVirtual31();
 virtual void ReservedSceneVirtual32();
 virtual void ReservedSceneVirtual33();
 virtual void ReservedSceneVirtual34();
 virtual void ReservedSceneVirtual35();
 virtual void ReservedSceneVirtual36();
 virtual void ReservedSceneVirtual37();
 virtual void ReservedSceneVirtual38();
 virtual void ReservedSceneVirtual39();
 virtual void ReservedSceneVirtual40();
 virtual void ReservedSceneVirtual41();
 virtual void ReservedSceneVirtual42();
 virtual void ReservedSceneVirtual43();
 virtual void ReservedSceneVirtual44();
 virtual void SetAppCulled(bool);
};
class NiNode:public NiAVObject
{
public:
 virtual void ReservedNodeVirtual46();
 virtual void ReservedNodeVirtual47();
 virtual void ReservedNodeVirtual48();
 virtual void ReservedNodeVirtual49();
 virtual void ReservedNodeVirtual50();
 virtual void ReservedNodeVirtual51();
 virtual void ReservedNodeVirtual52();
 virtual void ReservedNodeVirtual53();
 virtual void ReservedNodeVirtual54();
 virtual void ReservedNodeVirtual55();
 virtual void ReservedNodeVirtual56();
 virtual void ReservedNodeVirtual57();
 virtual void ReservedNodeVirtual58();
 virtual void ReservedNodeVirtual59();
 virtual void ReservedNodeVirtual60();
 virtual void DetachChild(NiAVObject*);
};
class TESWaterReflections:public NiRefObject {};
class TESWaterNormals:public NiRefObject {};
class TESWaterDisplacement:public NiRefObject
{
public:
 void* spWaterMaterial;
 TESWaterForm* pWaterType;
 float fHeight;
 unsigned int uiStencilBit;
 unsigned char ucFlags;
 NiPointer<NiAVObject> spDisplacementGeometry;
};
class TESWaterObject:public NiRefObject
{
public:
 NiPlane kWaterPlane;
 NiPointer<NiAVObject> spWaterObject,spWaterRipplesObject;
 TESWaterForm* pWaterType;
 NiPointer<TESWaterReflections> spWaterReflections;
 NiPointer<TESWaterNormals> spWaterNormals;
 NiPointer<TESWaterDisplacement> spWaterDisplacement;
 BSTArray<NiPointer<BSMultiBoundAABB> > MultiBoundShapeA;
 unsigned char ucFlags;
};
class NiObjectGarbage
{
public:static bool Add(const NiPointer<NiRefObject>&);
};

template<class T>class BSTSingletonSDMOpStaticBuffer;
template<class T,template<class>class Op>class BSTSingletonSDM
{
public:unsigned char unk00;
};
class TESWaterSystem:public BSTSingletonSDM<TESWaterSystem,BSTSingletonSDMOpStaticBuffer>
{
public:
 BSFixedString* pTag;
 int iAccumulationCount,iGlobalGetWaterGeometryCount;
 BSTArray<NiPointer<TESWaterObject> > WaterObjects;
 BSTArray<NiPointer<TESWaterReflections> > WaterReflections;
 BSTArray<NiPointer<TESWaterNormals> > WaterNormals;
 BSTArray<NiPointer<TESWaterDisplacement> > WaterDisplacements;
 float fBlendTimer;
 NiPoint2 fLastDisplaceOffset;
 NiPointer<NiNode> spWaterRoot;
 TESWaterForm* pCurrentWaterType;
 unsigned int uiNumExteriorReflectionsAllowed,uiNumInteriorReflectionsAllowed;
 TESWorldSpace* pCustomWorldSpace;
 bool bWaterEnabled;
 int iLODWaterObjects;
 bool bUnderWater,bPartiallyUnderWater,bWaterVisible;
 unsigned int iLastFrameCounter;
 float fCameraWaterHeight;
 bool bForceWaterUpdate,bDisplayWaterSoundPlacement,bForceWaterSettings,bWaterRipplesEnabled,bClearDisplacementSimulation;
 int iMaxActorDisplacement,iActiveWaterGroups;
 float fTimeSinceLastRipplePlaced;
 unsigned __int64 unk0d0,unk0d8,unk0e0,unk0e8;
 unsigned __int64 unk0f0,unk0f8,unk100;
 bool bSkipNextUpdate;
 TESObjectCELL* pLastWaterCell;
 BSSpinLock WaterLock;
 NiPointer<NiAVObject> spDefaultDisplacementWaterObject;
 bool RemoveWater(NiAVObject* apWaterObj);
};
extern bool TESWaterSystem_bUseWater_uValue_str;

// src: PC_PDB_2019 0x1407df1d0
bool TESWaterSystem::RemoveWater(NiAVObject* apWaterObj)
{
 if(bWaterEnabled && TESWaterSystem_bUseWater_uValue_str)
 {
 BSAutoLock<BSSpinLock> guard(WaterLock);
 for(unsigned int index=0;index<WaterObjects.size;++index)
 {
  TESWaterObject* water=WaterObjects[index].m_pObject;
  if(water->spWaterObject.m_pObject!=apWaterObj)continue;
  if(!(water->ucFlags&4))
  {
   for(unsigned int i=0;i<WaterDisplacements.size;++i)
   {
    if(water->spWaterDisplacement.m_pObject==WaterDisplacements[i].m_pObject)
    {
     water->spWaterDisplacement.reset();
     if(WaterDisplacements[i].m_pObject->m_uiRefCount==1)
     {
      WaterDisplacements[i].m_pObject->spDisplacementGeometry.m_pObject->SetAppCulled(true);
      NiObjectGarbage::Add(WaterDisplacements[i].m_pObject);
      WaterDisplacements.RemoveFast(i,1);
     }
    }
   }
  }
  if(!(water->ucFlags&2))
  {
   for(unsigned int i=0;i<WaterReflections.size;++i)
   {
    if(water->spWaterReflections.m_pObject==WaterReflections[i].m_pObject)
    {
     water->spWaterReflections.reset();
     if(WaterReflections[i].m_pObject->m_uiRefCount==1)
     {
      NiObjectGarbage::Add(WaterReflections[i].m_pObject);
      WaterReflections.RemoveFast(i,1);
     }
     break;
    }
   }
  }
  for(unsigned int i=0;i<WaterNormals.size;++i)
  {
   if(water->spWaterNormals.m_pObject==WaterNormals[i].m_pObject)
   {
    water->spWaterNormals.reset();
    if(WaterNormals[i].m_pObject->m_uiRefCount==1)
    {
     NiObjectGarbage::Add(WaterNormals[i].m_pObject);
     WaterNormals.RemoveFast(i,1);
    }
    break;
   }
  }
  if(water->spWaterRipplesObject.m_pObject)spWaterRoot.m_pObject->DetachChild(water->spWaterRipplesObject.m_pObject);
  water->spWaterRipplesObject.reset();
  NiObjectGarbage::Add(WaterObjects[index].m_pObject);
  WaterObjects.RemoveFast(index,1);
  return true;
 }
 }
 return false;
}
static_assert(sizeof(BSTArray<NiPointer<TESWaterObject> >)==24,"Water array size");
static_assert(sizeof(TESWaterObject)==112,"Water object size");
static_assert(sizeof(TESWaterDisplacement)==56,"Displacement record size");
static_assert(sizeof(TESWaterSystem)==296,"Water system size");
static_assert(offsetof(TESWaterSystem,WaterLock)==280,"Water lock offset");
}   // namespace ns_TESWaterSystem_RemoveWater

// @f4 0x142a69560
namespace ns_init_sSurfaceTexture {
// src: PC_PDB_2019 0x142a69560: sSurfaceTexture. One definition, two functions: its dynamic initializer 0x142a69560 and its atexit
// destructor 0x142bc0080.
SettingT<INISettingCollection> sSurfaceTexture("sSurfaceTexture:Water", "water");
}   // namespace ns_init_sSurfaceTexture

// @f4 0x142bc0040
namespace ns_atexit_fRefractionWaterPlaneBias {
// src: PC_PDB_2019 0x142a694b0: fRefractionWaterPlaneBias. One definition, two functions: its dynamic initializer 0x142a694b0 and its atexit
// destructor 0x142bc0040.
SettingT<INISettingCollection> fRefractionWaterPlaneBias("fRefractionWaterPlaneBias:Water", 3.0f);
}   // namespace ns_atexit_fRefractionWaterPlaneBias

// @f4 0x142bc0080
namespace ns_atexit_sSurfaceTexture {
// src: PC_PDB_2019 0x142a69560: sSurfaceTexture. One definition, two functions: its dynamic initializer 0x142a69560 and its atexit
// destructor 0x142bc0080.
SettingT<INISettingCollection> sSurfaceTexture("sSurfaceTexture:Water", "water");
}   // namespace ns_atexit_sSurfaceTexture
