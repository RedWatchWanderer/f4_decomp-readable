// Functions of game/misc/TextureManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x140d6c000
namespace ns_BSTSingletonSDMBase_KillSDM_TextureManager {
// `anonymous_namespace'::ArchiveCacheEvent: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_ArchiveCacheEvent {
public:
    virtual ~Anonymous_namespace_ArchiveCacheEvent();
};

extern Anonymous_namespace_ArchiveCacheEvent* BSTSingletonSDMBase_pinstanceS_293;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::ArchiveCacheEvent,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::ArchiveCacheEvent>>>
struct Anonymous_namespace_ArchiveCacheEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_ArchiveCacheEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_293) {
        BSTSingletonSDMBase_pinstanceS_293->~Anonymous_namespace_ArchiveCacheEvent();
        BSTSingletonSDMBase_pinstanceS_293 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_TextureManager

// @f4 0x140d6c030
namespace ns_BSTArray_MoveItems_TextureManager {
struct BSTEventSinkBSResource_CacheEvent;  // BSTEventSink<BSResource::CacheEvent>

// BSTArray<BSTEventSink<BSResource::CacheEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_CacheEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSResource_CacheEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSResource_CacheEvent*));
}
}   // namespace ns_BSTArray_MoveItems_TextureManager

// @f4 0x140d6c070
namespace ns_ArchiveCacheEvent_ProcessEvent {
enum BSEventNotifyControl
{
	kContinue = 0,
	kStop = 1
};

namespace BSResource
{
	struct CacheEvent
	{
		unsigned int eType;
		unsigned int unk04;
		BSFixedString* pName;
		float fProgress;
	};
}

template <class T> class BSTEventSource;

extern unsigned char TextureUpdateStage_bRestrictedS;
extern unsigned char TextureUpdateStage_bEnabledS;
extern unsigned int anonymous_namespace_ArchiveCacheEvent_ProcessEvent_local_static_guard;
extern BSFixedString anonymous_namespace_ArchiveCacheEvent_ProcessEvent_textures;
void atexit_anonymous_namespace_ArchiveCacheEvent_ProcessEvent_textures();
void BSFixedString_ctor_char(BSFixedString* apString, const char* apText);
int atexit(void (*)());

class ArchiveCacheEvent
{
public:
	virtual BSEventNotifyControl ProcessEvent(const BSResource::CacheEvent& arEvt, BSTEventSource<BSResource::CacheEvent>* apSource);
};

// src: PC_PDB_2019 0x140d6c070
BSEventNotifyControl ArchiveCacheEvent::ProcessEvent(const BSResource::CacheEvent& arEvt, BSTEventSource<BSResource::CacheEvent>* apSource)
{
	BSEventNotifyControl result = kContinue;
	switch (arEvt.eType) {
	case 1:
		if (100.0f > arEvt.fProgress)
			return result;
		if (!(anonymous_namespace_ArchiveCacheEvent_ProcessEvent_local_static_guard & 1)) {
			anonymous_namespace_ArchiveCacheEvent_ProcessEvent_local_static_guard |= 1;
			BSFixedString_ctor_char(&anonymous_namespace_ArchiveCacheEvent_ProcessEvent_textures, "DATA\\SKYRIM - TEXTURES.BSA");
			atexit(atexit_anonymous_namespace_ArchiveCacheEvent_ProcessEvent_textures);
		}
		{
			unsigned char found = TextureUpdateStage_bEnabledS;
			if (arEvt.pName->pData == anonymous_namespace_ArchiveCacheEvent_ProcessEvent_textures.pData)
				found = 1;
			TextureUpdateStage_bEnabledS = found;
		}
		return result;
	case 4:
		TextureUpdateStage_bRestrictedS = (unsigned char)result;
		return result;
	default:
		return result;
	}
}
}   // namespace ns_ArchiveCacheEvent_ProcessEvent

// @f4 0x140d6c100
namespace ns_CellDetachWatcher_ProcessEvent {
// src: RTTI (CellDetachWatcher, anonymous namespace). Virtual slot 1, the event handler: for event kind 3 about a
// reference that still has a parent cell (TESObjectCELL_Get3D), queues the reference's form id in one of two lists
// (DetachedCellIDA_2, 0x18 bytes each) chosen by bit 43 of the cell's flags (+0x108). Always continues (returns 0).

struct TESObjectCELL
{
    bool IsBit43Set() const { return (cellFlags >> 43) & 1; }

    char unk000[0x108];
    uint64_t cellFlags;   // 108
};

struct TESObjectREFR
{
    TESObjectCELL* TESObjectCELL_Get3D();   // parent cell

    char unk00[0x14];
    uint32_t formID;   // 14
};

struct FormIDList
{
    void AddUnique_unsigned_int_BSTArrayHeapAllocator(const uint32_t& formID);

    char data[0x18];
};

extern FormIDList DetachedCellIDA_2[2];

struct CellDetachEvent
{
    TESObjectREFR* reference;   // 00
    uint32_t kind;                       // 08
};

class CellDetachWatcher140d6c100
{
public:
    virtual ~CellDetachWatcher140d6c100();
    virtual int ProcessEvent(const CellDetachEvent& event, void* source);   // slot 1
};

int CellDetachWatcher140d6c100::ProcessEvent(const CellDetachEvent& event, void* source)
{
    if (event.kind == 3 && event.reference->TESObjectCELL_Get3D()) {
        uint32_t formID = event.reference->formID;
        DetachedCellIDA_2[!event.reference->TESObjectCELL_Get3D()->IsBit43Set()].AddUnique_unsigned_int_BSTArrayHeapAllocator(formID);
    }
    return 0;
}
}   // namespace ns_CellDetachWatcher_ProcessEvent

// @f4 0x140d6c290
namespace ns_BSTEventSource_BSResource_CacheEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_BSResource_CacheEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSResource_CacheEvent_RegisterSink

// @f4 0x140d6c440
namespace ns_BSTArray_RemoveFast_TextureManager {
void BSTArray_RemoveFast_TextureManager(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_TextureManager

// @f4 0x140d6c4a0
namespace ns_TextureUpdateStage_ResetBatch {
extern "C" void* TextureUpdateStage_pCurTextureBatch;
extern "C" void BSTextureStreamer_ReleaseBatch(void* p);
extern "C" volatile uint32_t TextureUpdateStage_uiTextureBatchTag;
extern "C" uint32_t TextureUpdateStage_uiTextureBatchTagValue;
extern "C" volatile uint8_t TextureUpdateStage_bBatchSubmitted;

void TextureUpdateStage_ResetBatch()
{
    BSTextureStreamer_ReleaseBatch(TextureUpdateStage_pCurTextureBatch);
    TextureUpdateStage_uiTextureBatchTag = 0;
    TextureUpdateStage_uiTextureBatchTagValue = TextureUpdateStage_uiTextureBatchTag;
    TextureUpdateStage_bBatchSubmitted = 0;
}
}   // namespace ns_TextureUpdateStage_ResetBatch

// @f4 0x140d6c4e0
namespace ns_ProcessObjects_ResetFrame {
class ProcessObjects_ResetFrame_Player {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot00A();
    virtual void Slot00B();
    virtual void Slot00C();
    virtual void Slot00D();
    virtual void Slot00E();
    virtual void Slot00F();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot01A();
    virtual void Slot01B();
    virtual void Slot01C();
    virtual void Slot01D();
    virtual void Slot01E();
    virtual void Slot01F();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot02A();
    virtual void Slot02B();
    virtual void Slot02C();
    virtual void Slot02D();
    virtual void Slot02E();
    virtual void Slot02F();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot03A();
    virtual void Slot03B();
    virtual void Slot03C();
    virtual void Slot03D();
    virtual void Slot03E();
    virtual void Slot03F();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot04A();
    virtual void Slot04B();
    virtual void Slot04C();
    virtual void Slot04D();
    virtual void Slot04E();
    virtual void Slot04F();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot05A();
    virtual void Slot05B();
    virtual void Slot05C();
    virtual void Slot05D();
    virtual void Slot05E();
    virtual void Slot05F();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot06A();
    virtual void Slot06B();
    virtual void Slot06C();
    virtual void Slot06D();
    virtual void Slot06E();
    virtual void Slot06F();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot07A();
    virtual void Slot07B();
    virtual void Slot07C();
    virtual void Slot07D();
    virtual void Slot07E();
    virtual void Slot07F();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot08A();
    virtual void* GetHand(bool left);
};

struct ProcessObjects_ResetFrame_Object {
    char unknown0[0x10];
    void* first;
    void* second;
    uint32_t state;

    void ProcessObjects_ResetFrame();
};

extern ProcessObjects_ResetFrame_Player* pPlayer_2;

// Resets the state and caches both hand objects from the player.
void ProcessObjects_ResetFrame_Object::ProcessObjects_ResetFrame()
{
    state = 0;
    first = pPlayer_2->GetHand(false);
    second = pPlayer_2->GetHand(true);
}
}   // namespace ns_ProcessObjects_ResetFrame

// @f4 0x140d6c540
namespace ns_ProcessObjects1_Run {
extern void* Main_pObjectLOD;
void ProcessObjects_UpdateRec(void*, void*);

void ProcessObjects1_Run(void* apArg1)
{
    ProcessObjects_UpdateRec(apArg1, Main_pObjectLOD);
}
}   // namespace ns_ProcessObjects1_Run

// @f4 0x140d6c550
namespace ns_ProcessObjects2_Run {
uint64_t ProcessObjects_UpdateRec(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t BSShaderManager_St;

uint64_t ProcessObjects2_Run(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = BSShaderManager_St;
    if (!(value1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x132);
        if (!(value2 <= 8)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x128);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x40);
            return ProcessObjects_UpdateRec(arg1, value4, arg3, arg4);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_ProcessObjects2_Run

// @f4 0x140d6c580
namespace ns_ProcessObjects3_Run {
uint64_t ProcessObjects_UpdateRec(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t BSShaderManager_St;

uint64_t ProcessObjects3_Run(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = BSShaderManager_St;
    if (!(value1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x132);
        if (!(value2 <= 9)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x128);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x48);
            return ProcessObjects_UpdateRec(arg1, value4, arg3, arg4);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_ProcessObjects3_Run

// @f4 0x140d6cc50
namespace ns_ProcessObjectsDetached_Run {
namespace BSVisit {
enum BSVisitControl { Continue, Stop };
}
using BSVisit::BSVisitControl;

class MemoryLevelManager {
public:
    char header[0x10];
    bool bLowMemory;
};
template <class T> class BSTSingletonImplicit {
public:
    static T &QInstance() throw();
};

namespace BSGraphics {
class Texture {
public:
    char data[0x3d];
    unsigned char ucDegradeLevel;
};
}

class NiTexture {
public:
    virtual ~NiTexture() throw();
    unsigned int uiRefCount;
    const char *name;
    unsigned int uiFlags;
    NiTexture *prev;
    NiTexture *next;
    void *stream;
    BSGraphics::Texture *rendererTexture;
    signed char desiredDegradeLevel;

    enum { kQueued = 4, kVisited = 5, kWantDegrade = 6, kLocked = 10 };
    bool TestFlag(unsigned int auiBit) const throw() { return ((uiFlags >> auiBit) & 1) != 0; }
    void SetFlag(unsigned int auiBit) throw() { uiFlags |= 1u << auiBit; }
};

namespace BSTextureStreamer {
struct TextureModifyBatch;
bool TryAddToBatch(TextureModifyBatch &arBatch, NiTexture *apTexture, volatile unsigned int *apTag,
                   unsigned int &aruiTagValue, unsigned int aPriorityOffset) throw();
bool SubmitBatch(TextureModifyBatch &arBatch) throw();
}

extern bool TextureUpdateStage_bNoUpgradeS, TextureManagerDoDetachedDegrades, bDegradeDetachedTextures_uValue_str, bForcedUpdate_2, TextureUpdateStage_bRoundToggleS, TextureUpdateStage_bBatchSubmitted;
extern NiTexture *NiTexture_ms_pkHead;
extern BSTextureStreamer::TextureModifyBatch *TextureUpdateStage_pCurTextureBatch;
extern volatile unsigned int TextureUpdateStage_uiTextureBatchTag;
extern unsigned int TextureUpdateStage_uiTextureBatchTagValue;

class TextureUpdateStage {
public:
    virtual ~TextureUpdateStage();
    virtual BSVisitControl Run() = 0;
};
class ProcessObjects : public TextureUpdateStage {};
class ProcessObjectsDetached : public ProcessObjects {
private:
    virtual BSVisitControl Run();
};

// src: PC_PDB_2019 0x140d6cc50
BSVisitControl ProcessObjectsDetached::Run() {
    BSVisitControl eResult = BSVisit::Continue;
    bool bLowMemory = TextureUpdateStage_bNoUpgradeS || BSTSingletonImplicit<MemoryLevelManager>::QInstance().bLowMemory;
    if (TextureManagerDoDetachedDegrades && bDegradeDetachedTextures_uValue_str && (bLowMemory || bForcedUpdate_2)) {
        for (NiTexture *ptexture = NiTexture_ms_pkHead; ptexture; ptexture = ptexture->next) {
            BSGraphics::Texture *prenderer = ptexture->rendererTexture;
            if (prenderer && ptexture->TestFlag(NiTexture::kVisited) != TextureUpdateStage_bRoundToggleS &&
                ptexture->TestFlag(NiTexture::kWantDegrade) && !ptexture->TestFlag(NiTexture::kQueued) &&
                !ptexture->TestFlag(NiTexture::kLocked) && prenderer->ucDegradeLevel < 3) {
                if (!BSTextureStreamer::TryAddToBatch(*TextureUpdateStage_pCurTextureBatch, ptexture, &TextureUpdateStage_uiTextureBatchTag, TextureUpdateStage_uiTextureBatchTagValue, 3)) {
                    TextureUpdateStage_bBatchSubmitted |= BSTextureStreamer::SubmitBatch(*TextureUpdateStage_pCurTextureBatch);
                    eResult = BSVisit::Stop;
                    break;
                }
                if (bLowMemory)
                    ptexture->desiredDegradeLevel = 3;
                ptexture->SetFlag(NiTexture::kQueued);
            } else if (prenderer && ptexture->TestFlag(NiTexture::kVisited) != TextureUpdateStage_bRoundToggleS &&
                       !ptexture->TestFlag(NiTexture::kWantDegrade) && !ptexture->TestFlag(NiTexture::kQueued) &&
                       !ptexture->TestFlag(NiTexture::kLocked) && prenderer->ucDegradeLevel > 0) {
                if (!BSTextureStreamer::TryAddToBatch(*TextureUpdateStage_pCurTextureBatch, ptexture, &TextureUpdateStage_uiTextureBatchTag, TextureUpdateStage_uiTextureBatchTagValue, 0)) {
                    TextureUpdateStage_bBatchSubmitted |= BSTextureStreamer::SubmitBatch(*TextureUpdateStage_pCurTextureBatch);
                    eResult = BSVisit::Stop;
                    break;
                }
                ptexture->desiredDegradeLevel = 0;
                ptexture->SetFlag(NiTexture::kQueued);
            }
        }
    }
    return eResult;
}
}   // namespace ns_ProcessObjectsDetached_Run

// @f4 0x140d6cdf0
namespace ns_ProcessObjectsGrass_Run {
class NiAVObject;

// src: modding community (NiNode: the child array storage at +0x128 and its size at +0x132)
struct GrassRootNode {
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
    NiAVObject** children;  // 128
    uint16_t unk130;
    uint16_t childCount;    // 132
};

// src: reasoned layout. The scene holder whose +0x60 is the grass root node.
struct GrassSceneHolder {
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
    GrassRootNode* root;    // 60
};

// src: reasoned layout. The settings object whose +0x58 switches the grass pass mode.
struct GrassSettings {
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
    void* override;         // 58
};

extern GrassSettings* tes_2;
extern GrassSceneHolder* BSTSingletonSDMBase_pinstanceS_29;

// src: RTTI (.?AVProcessObjectsGrass@@); fields from this function
class ProcessObjectsGrass {
public:
    virtual ~ProcessObjectsGrass();

    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t mode;  // 20
};

void ProcessObjects_UpdateRec(ProcessObjectsGrass* process, NiAVObject* object);  // processes one object

// src: RTTI (slot 1 of ProcessObjectsGrass's vtable) and a reasoned name. Picks the pass mode, then processes every
// child of the grass root node.
uint32_t Run(ProcessObjectsGrass* process)
{
    process->mode = tes_2->override ? 3 : 0;
    GrassRootNode* root = BSTSingletonSDMBase_pinstanceS_29->root;
    for (uint32_t i = 0; i < root->childCount; ++i) {
        NiAVObject* child = root->children[i];
        if (child) {
            ProcessObjects_UpdateRec(process, child);
        }
    }
    return 0;
}
}   // namespace ns_ProcessObjectsGrass_Run

// @f4 0x140d6ce70
namespace ns_ProcessObjectsLOD_Run {
class NiAVObject;

namespace BSVisit {
    enum BSVisitControl {
        kContinue = 0,
        kStop = 1
    };
}

class ProcessObjects {
protected:
    BSVisit::BSVisitControl UpdateRec(NiAVObject* obj);
public:
    __forceinline BSVisit::BSVisitControl CallUpdateRec(NiAVObject* obj) {
        return UpdateRec(obj);
    }

    uint8_t pad00[0x20];
    int32_t mode;
};

extern "C" {
extern uint8_t BGSTerrainManager_bUpgradeLODTextures;
extern uint8_t BGSTerrainManager_bDegradeLODTextures;
extern NiAVObject* Main_pLandLOD;
}

extern "C" BSVisit::BSVisitControl ProcessObjectsLOD_Run(ProcessObjects* self) {
    self->mode = -1;
    BSVisit::BSVisitControl res = BSVisit::kContinue;
    if (BGSTerrainManager_bDegradeLODTextures) {
        self->mode = 2;
    }
    if (BGSTerrainManager_bUpgradeLODTextures) {
        self->mode = 0;
    }
    if (self->mode != -1) {
        res = self->CallUpdateRec(Main_pLandLOD);
        if (res == BSVisit::kContinue) {
            BGSTerrainManager_bUpgradeLODTextures = 0;
            BGSTerrainManager_bDegradeLODTextures = 0;
        }
    }
    return res;
}
}   // namespace ns_ProcessObjectsLOD_Run

// @f4 0x140d6ced0
namespace ns_ProcessObjectsLocal_Run {
class NiAVObject;

extern volatile unsigned int LocalTag;
extern unsigned int LocalTagValue;

namespace BSVisit {
enum BSVisitControl {
	kContinue = 0,
	kStop = 1
};
}

namespace BSTextureStreamer {
struct TextureModifyBatch {
	void* pData;
	uint64_t unk08;
	uint64_t unk10;
};
void BeginBatch(TextureModifyBatch& arBatch);
bool SubmitBatch(TextureModifyBatch& arBatch);
}

struct SpinWait {
	SpinWait() : uiCount(0) {}
	void Wait()
	{
		if (uiCount < 10000) {
			++uiCount;
			Sleep(0);
		} else
			Sleep(1);
	}
	unsigned int uiCount;
};

class ProcessObjectsLocal {
public:
	virtual BSVisit::BSVisitControl Run();
	BSVisit::BSVisitControl UpdateRec(NiAVObject* apObject);

	char unk08[0x18];
	unsigned int uiProcessed;
	unsigned int unk24;
	uint64_t unk28;
	NiAVObject* pRoot;
	BSTextureStreamer::TextureModifyBatch Batch;
	bool Undo;
	bool Wait;
};

// src: PC_PDB_2019 0x140d6ced0
BSVisit::BSVisitControl ProcessObjectsLocal::Run()
{
	if (pRoot) {
		uiProcessed = 0;
		LocalTag = 0;
		LocalTagValue = 0;
		BSTextureStreamer::BeginBatch(Batch);
		UpdateRec(pRoot);
		BSTextureStreamer::SubmitBatch(Batch);
		SpinWait kWait;
		while (Wait && LocalTag != LocalTagValue)
			kWait.Wait();
	}
	return BSVisit::kContinue;
}
}   // namespace ns_ProcessObjectsLocal_Run
