// Functions of game/ai/ViewCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <cstdint>
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1409de020
namespace ns_ViewCasterBase_GetGrabObjectData {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Sub20 {
    uint32_t d0;
    uint8_t unk04[0xc];
    uint64_t q10;
    uint64_t q18;
};

struct OutData {
    NiPoint3 pt;
    uint32_t d0c;
    uint64_t q10;
    uint64_t q18;
};

struct Obj09de020 {
    uint8_t unk00[0x50];
    NiPoint3 pt50;
    bool has5c;
    uint8_t unk5d[3];
    BSReadWriteLock lock60;
};

extern NiPoint3 NiPoint3_ZERO_2;
extern Sub20* ViewCasterBase_GetViewCasterDataRef(Obj09de020* self);

// src: PC_PDB_2019 0x1409de020
void fn_1409de020(Obj09de020* self, OutData* out) {
    ScopedReadLock guard(&self->lock60);
    Sub20* p = ViewCasterBase_GetViewCasterDataRef(self);
    const NiPoint3& src = self->has5c ? self->pt50 : NiPoint3_ZERO_2;
    out->pt.x = src.x;
    out->pt.y = src.y;
    out->pt.z = src.z;
    out->d0c = p->d0;
    out->q10 = p->q10;
    out->q18 = p->q18;
}
}   // namespace ns_ViewCasterBase_GetGrabObjectData

// @f4 0x1409de0b0
namespace ns_ViewCasterBase_SetViewCasterData {
class NiPoint3 { public: float x,y,z;
 NiPoint3(const NiPoint3& v):x(v.x),y(v.y),z(v.z) {}
 NiPoint3& operator=(const NiPoint3& v) { x=v.x; y=v.y; z=v.z; return *this; }
};
template<class T> class BSTOptional {
public:
 union { unsigned char AlignedBuffer[sizeof(T)]; float alignment; };
 bool hasValue;
 BSTOptional& operator=(const T& value) {
     if (hasValue) *reinterpret_cast<T*>(AlignedBuffer) = value;
     else { new (AlignedBuffer) T(value); hasValue = true; }
     return *this;
 }
};
struct ViewCasterData {
 unsigned int hActivatePickRef,hMagnetismRef,hTelekinesisPickRef,hDialoguePickRef;
 void* pAVObject;
 void* pShapeCastAVObject;
 unsigned int uiCollisionGroup;
};
enum ACTOR_LIFE_STATE { LIFE_STATE_ALIVE = 0 };
struct ViewCasterUpdateData {
 ViewCasterData CurrentVCData;
 bool PlayerShouldActivate;
 BSTOptional<ACTOR_LIFE_STATE> eActorLifeState;
 ViewCasterUpdateData(const ViewCasterData&);
};
class ViewCasterUpdateEvent;
template<class Event> class BSTValueEventSource {
 unsigned char eventState[80];
public:
 bool SetValueIfDifferent(const ViewCasterUpdateData&);
};
class BSReadWriteLock {
 unsigned int uiWriterThread,uiLock;
public:
 void LockForWrite();
 void UnlockWrite();
};
template<class T> struct WriteLockPolicy {
 static void Lock(T& lock) { lock.LockForWrite(); }
 static void Unlock(T& lock) { lock.UnlockWrite(); }
};
class ViewCasterBase {
 BSTValueEventSource<ViewCasterUpdateEvent> ViewCasterEvent;
 BSTOptional<NiPoint3> PickContactPoint;
 BSReadWriteLock ViewCasterLock;
protected:
 void SetViewCasterData(const ViewCasterData&, const NiPoint3&);
};
// src: PC_PDB_2019 0x1409de0b0
void ViewCasterBase::SetViewCasterData(const ViewCasterData& data,const NiPoint3& point) {
 BSAutoLock<BSReadWriteLock,WriteLockPolicy> lock(ViewCasterLock);
 ViewCasterEvent.SetValueIfDifferent(ViewCasterUpdateData(data));
 PickContactPoint = point;
}
}   // namespace ns_ViewCasterBase_SetViewCasterData

// @f4 0x1409de1f0
namespace ns_ViewCaster_ctor {
class hknpSphereShape : public hkReferencedObject
{
public:
    static hknpSphereShape* createSphereShape(const hkVector4f&, float);
};

extern const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern const float fActivatePickRadius_G_uValue_str; // 16.0f
extern const float fBS2HkScaleSC_ViewCaster;
class ViewCaster;
extern ViewCaster* BSTSingletonSDMBase_pinstanceS_58;

class BSReadWriteLock
{
public:
    BSReadWriteLock();
    uint32_t uiWriterThread;
    volatile uint32_t uiLockState;
};

template<class T> struct BSTOptional
{
    BSTOptional() : hasValue(false) {}
    T value;
    bool hasValue;
};

struct ViewCasterData
{
    uint32_t uiUnknown00; // meaning unknown
    uint32_t uiUnknown04; // meaning unknown
    uint32_t uiUnknown08; // meaning unknown
    uint32_t uiUnknown0C; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint32_t uiUnknown20; // meaning unknown
};

struct ViewCasterUpdateData : ViewCasterData
{
    bool bUnknown28; // meaning unknown
    BSTOptional<uint32_t> uiUnknown2C; // meaning unknown
};

class ViewCasterUpdateEvent { public: typedef ViewCasterUpdateData Value; };
template<class T> class BSTValueEventSource
{
public:
    BSTValueEventSource();
    virtual ~BSTValueEventSource();
    BSTOptional<typename T::Value> value;
    BSSpinLock lock;
};

class ViewCasterBase
{
    BSTValueEventSource<ViewCasterUpdateEvent> events;
    BSTOptional<NiPoint3> position;
    BSReadWriteLock lock;
public:
    ViewCasterBase() {}
};

template<class T> struct BSTSingletonSDMOpStaticBuffer {};
template<class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template<class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template<class T, template<class> class Policy>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Policy<T> > >
{
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_58 = static_cast<T*>(this); }
};


class ViewCaster : public ViewCasterBase, public BSTSingletonSDM<ViewCaster, BSTSingletonSDMOpStaticBuffer>
{
public:
    ViewCaster();
    hkRefPtr<hknpSphereShape> spCastShape;
};

// Scope name inferred from the saved allocation context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }
private:
    uint32_t previous;
};

// src: PC_PDB_2019 0x1409de1f0
ViewCaster::ViewCaster()
{
    MemoryContextScope context(0x37);
    spCastShape.setAndDontIncrementRefCount(hknpSphereShape::createSphereShape(g_vectorfConstants_2_m128_f32_0, fBS2HkScaleSC_ViewCaster * fActivatePickRadius_G_uValue_str));
}
}   // namespace ns_ViewCaster_ctor

// @f4 0x1409de300
namespace ns_ViewCaster_dtor {
struct Ref { virtual void Delete(unsigned);virtual void slot1();virtual void slot2();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};

extern __declspec(thread) unsigned etMemContextS_2;struct Tag{unsigned old;Tag(unsigned n):old(etMemContextS_2){etMemContextS_2=n;}~Tag(){etMemContextS_2=old;}};
struct EventSource{void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink(void*);};struct Manager{unsigned long long unk00,unk08;EventSource source;};extern Manager* BSTSingletonSDMBase_pinstanceS_117;extern void* BSTSingletonSDMBase_pinstanceS_58;extern void* BSTValueEventSource_ViewCasterUpdateEvent_vftable[];extern void* BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent_vftable[];
struct Object{void** vtable;unsigned long long unk08,unk10,unk18,unk20,unk28,unk30;bool pending;unsigned char unk39;unsigned short unk3a;unsigned unk3c;bool active;unsigned char unk41;unsigned short unk42;unsigned unk44;unsigned long long unk48,unk50;unsigned unk58;bool registered;unsigned char unk5d;unsigned short unk5e;unsigned long long unk60,unk68;Ref* shape;void BSTValueEventSource_ViewCasterUpdateEvent_ClearValue();void ViewCaster_dtor();};
// src: PC_PDB_2019 0x1409de300
void Object::ViewCaster_dtor(){{Tag tag(0x32);if(shape)shape->Drop();shape=0;}if(shape)shape->Drop();shape=0;BSTSingletonSDMBase_pinstanceS_58=0;if(registered)registered=false;vtable=BSTValueEventSource_ViewCasterUpdateEvent_vftable;if(BSTSingletonSDMBase_pinstanceS_117)BSTSingletonSDMBase_pinstanceS_117->source.BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink(this);BSTValueEventSource_ViewCasterUpdateEvent_ClearValue();if(active){if(pending)pending=false;active=false;}vtable=BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent_vftable;}
}   // namespace ns_ViewCaster_dtor
