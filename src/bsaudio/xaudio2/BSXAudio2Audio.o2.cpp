// Functions of bsaudio/xaudio2/BSXAudio2Audio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <windows.h>
#include <math.h>
#include <xapobase.h>
#include <string.h>

// @f4 0x141af3040
namespace ns_BSXAudio2Graph_ApplyReverbType {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64(void);

struct Provider {
    virtual int Get00();
    virtual int Get08();
    virtual float Get10();
    virtual float Get18();
    virtual int Get20();
    virtual float Get28();
    virtual int Get30();
    virtual float Get38();
    virtual float Get40();
    virtual float Get48();
    virtual float Get50();
};

struct Channel {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    float level;
    int32_t valueA;
    int32_t valueB;
    uint32_t zero;
    float valueC;
    float valueD;
    int32_t valueE;
    float valueF;
    int32_t valueG;
    float valueH;
    float valueJ;
    float valueI;
    float valueK;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t startTick;
    uint64_t endTick;
};

struct ChannelSet {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Channel channels[2];

    void BSXAudio2Graph_ApplyReverbType(uint8_t index, Provider* source, uint64_t duration);
};

void ChannelSet::BSXAudio2Graph_ApplyReverbType(uint8_t index, Provider* source, uint64_t duration)
{
    if (!source)
        return;
    if (index >= 2)
        return;
    Channel* c = &channels[index];
    uint64_t now = GetTickCount64();
    c->level = 100.0f;
    c->startTick = now;
    c->zero = 0;
    c->endTick = now + duration;
    c->valueA = source->Get00();
    c->valueB = source->Get08();
    c->valueC = source->Get10();
    c->valueD = source->Get18();
    c->valueE = source->Get20();
    c->valueF = source->Get28();
    c->valueG = source->Get30();
    c->valueH = source->Get38();
    c->valueI = source->Get48();
    c->valueJ = source->Get40();
    c->valueK = source->Get50();
}
}   // namespace ns_BSXAudio2Graph_ApplyReverbType

// @f4 0x141af3400
namespace ns_CXAPOBase_CalcInputFrames {
// src: RTTI — MonitorAPO lives in an anonymous namespace in the game's type info.
namespace {

class MonitorAPO {
public:
    virtual int CXAPOBase_CalcInputFrames(int value);
};

}

// Hands back the value it was given.
int MonitorAPO::CXAPOBase_CalcInputFrames(int value)
{
    return value;
}
}   // namespace ns_CXAPOBase_CalcInputFrames

// @f4 0x141af3410
namespace ns_CXAPOBase_CalcOutputFrames {
// Returns the second argument unchanged.
int CXAPOBase_CalcOutputFrames(int, int value) { return value; }
}   // namespace ns_CXAPOBase_CalcOutputFrames

// @f4 0x141af3420
namespace ns_BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_Clear

// @f4 0x141af3450
namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Clear {
// BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
};

struct SmallArray {
    void BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 88
};

void SmallArray::BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Clear

// @f4 0x141af34b0
namespace ns_BSTScatterTableKernel_ConstructEntry_BSXAudio2Audio {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_BSFixedString(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BSXAudio2Audio(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_BSFixedString(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSXAudio2Audio

// @f4 0x141af3500
namespace ns_BSTDerivedCreator_BSXAudio2Audio_BSAudio_Create {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSXAudio2Audio_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSAudio_ctor(Result1*);

Result1* BSTDerivedCreator_BSXAudio2Audio_BSAudio_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false));
	if (r1)
	{
	BSAudio_ctor(r1);
	r1->pVtable = BSXAudio2Audio_vftable;
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_BSXAudio2Audio_BSAudio_Create

// @f4 0x141af3570
namespace ns_BSXAudio2Graph_CreateMonitorSubmix {
struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual int32_t unknown048(uint64_t first, uint64_t second, uint64_t third, uint32_t fourth, uint32_t fifth, uint64_t sixth, uint64_t seventh);
};

struct Source
{
    uint8_t unknown000[8];
    Handler* handler;
};

bool BSXAudio2Graph_CreateMonitorSubmix(Source* source, uint64_t first, uint64_t second, uint64_t third, uint64_t value)
{
    Handler* target = source->handler;
    return target->unknown048(first, second, third, 0, 0xffffffff, 0, value) >= 0;
}
}   // namespace ns_BSXAudio2Graph_CreateMonitorSubmix

// @f4 0x141af35b0
#pragma push_macro("BSAudio_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BSXAudio2Audio_BSAudio_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSAudio_DESTRUCTOR_DECLARED
#define BSAudio_DESTRUCTOR_DECLARED
class BSAudio {
public:
    virtual ~BSAudio();
};
#endif

void BSTDerivedCreator_BSXAudio2Audio_BSAudio_Destroy(void*, BSAudio* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BSXAudio2Audio_BSAudio_Destroy
#pragma pop_macro("BSAudio_DESTRUCTOR_DECLARED")

// @f4 0x141af35d0
namespace ns_BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_DestructItems

// @f4 0x141af35e0
namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_DestructItems()
{
}
}   // namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_DestructItems

// @f4 0x141af3840
namespace ns_BSXAudio2Graph_GetDeviceInfo {
extern const char string_2[];
extern const char string_1899[];
extern const char string_1900[];

void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* output, const char* text, uint32_t flags);
void BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(void* output, const char* text);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct DeviceData
{
    char name[0x200];
    union {
        uint32_t flags;
        uint8_t flagBits;
    };
    uint8_t unk204[2];
    uint16_t unk206;
    uint32_t unk208;
    uint8_t unk20c[6];
    uint16_t unk212;
    uint8_t unk214[4];
    uint32_t unk218;
    uint8_t unk21c[0x10];
};

struct DeviceInfo
{
    uint16_t unk00;
    uint8_t unk02[0x1fe];
    DeviceData data;
};

struct DeviceList
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18(uint32_t* count) = 0;
    virtual void unk20(uint32_t index, DeviceInfo* info) = 0;
};

struct Context
{
    void* unk00;
    DeviceList* devices;
};

void BSXAudio2Graph_GetDeviceInfo(Context* context, void* output)
{
    BSStringT_char_1_DynamicMemoryManagementPol_Set(output, string_2, 0);

    DeviceInfo info;
    char buffer[0x400];
    int selected = -1;
    uint32_t count = 0;
    context->devices->unk18(&count);

    for (uint32_t index = 0; index < count; ++index)
    {
        info.unk00 = 0;
        memset(info.unk02, 0, sizeof(info.unk02));
        memset(&info.data, 0, sizeof(info.data));

        context->devices->unk20(index, &info);

        if (selected == -1 && (info.data.flagBits & 8))
            selected = (int)index;

        FormatTextBuffer(buffer, 0x400, string_1899, index, info.data.name,
                         info.data.unk206, info.data.unk218, info.data.unk208,
                         info.data.unk212, info.data.flags);
        BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(output, buffer);
    }

    if (selected == -1)
        selected = 0;

    FormatTextBuffer(buffer, 0x400, string_1900, selected);
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(output, buffer);
}
}   // namespace ns_BSXAudio2Graph_GetDeviceInfo

// @f4 0x141af39e0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSXAudio2Audio {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorBSAudioEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorBSAudioEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<BSAudio>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorBSAudioEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorBSAudioEntry* GetNewEntry(BSFixedStringIBSTCreatorBSAudioEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorBSAudioEntry* BSFixedStringIBSTCreatorBSAudioEntryKernel::GetNewEntry(BSFixedStringIBSTCreatorBSAudioEntry* entries)
{
    BSFixedStringIBSTCreatorBSAudioEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSXAudio2Audio

// @f4 0x141af3b20
namespace ns_CXAPOBase_Initialize {
class BSCXAPOWrapper;

int CXAPOBase_Initialize(const BSCXAPOWrapper*)
{
    return 0;
}
}   // namespace ns_CXAPOBase_Initialize

// @f4 0x141af3b30
namespace ns_BSTScatterTableKernel_InitializeTable_BSXAudio2Audio {
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BSXAudio2Audio(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSXAudio2Audio

// @f4 0x141af3b50
namespace ns_MonitorAPO_LockForProcess {
// src: PC_PDB_2019 0x141af3b50  (`anonymous namespace'::MonitorAPO::LockForProcess)
long MonitorAPO_LockForProcess(CXAPOBase* pThis, unsigned int auiInputParamCount,
                   const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apInputParams,
                   unsigned int auiOutputParamCount,
                   const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apOutputParams)
{
    if (auiInputParamCount && apInputParams)
    {
        float ratio = 1.0f;
        const WAVEFORMATEX* pFormat = apInputParams[0].pFormat;
        *(unsigned int*)((char*)pThis + 0x30) = pFormat->nChannels;
        ratio /= (float)apInputParams[0].pFormat->nSamplesPerSec * *(float*)((char*)pThis + 0x3c);
        float r = powf(0.5f, ratio);
        *(float*)((char*)pThis + 0x38) = powf(r, (float)apInputParams[0].MaxFrameCount);
    }
    else
    {
        *(unsigned int*)((char*)pThis + 0x30) = 0;
        *(unsigned int*)((char*)pThis + 0x38) = 0;
    }
    // Qualified member call suppresses virtual dispatch -> direct tail call to
    // the decorated CXAPOBase::LockForProcess symbol, as in the original.
    return pThis->CXAPOBase::LockForProcess(auiInputParamCount, apInputParams, auiOutputParamCount, apOutputParams);
}
}   // namespace ns_MonitorAPO_LockForProcess

// @f4 0x141af3c00
namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_MoveItems {
// Stand-in for the container this move request runs on.  src: layout from the call site —
// a flag dword, an 8-byte item-buffer slot, and the BSTArrayBase part at +0x88.
struct ItemContainer {
    unsigned int flags;        // bit 31 set: use the buffer slot's address as-is
    unsigned int pad04;
    void* items;               // inline buffer start; read as a block pointer when bit 31 is clear
    unsigned char pad10[0x78];
    BSTArrayBase base;         // +0x88: the part that receives the MoveItems call
};

// Forwards a move request to the container's base part: the item buffer (its address, or the
// block pointer stored in the slot when flag bit 31 is clear) plus a fixed 16-byte item size.
void BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_MoveItems(ItemContainer* container, unsigned int destIndex, unsigned int srcIndex, unsigned int count)
{
    void* items;
    if ((container->flags & 0x80000000u) != 0) {
        items = &container->items;
    } else {
        items = container->items;
    }
    container->base.MoveItems(items, destIndex, srcIndex, count, 0x10);
}
}   // namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_MoveItems

// @f4 0x141af3c40
namespace ns_BSXAudio2Graph_OnCriticalError {
// Does nothing (an empty override or callback).
void BSXAudio2Graph_OnCriticalError()
{
}
}   // namespace ns_BSXAudio2Graph_OnCriticalError

// @f4 0x141af3c50
namespace ns_BSXAudio2Graph_OnProcessingPassEnd {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

struct I3DL2Reverb {
  float wetDryMix;
  int room, roomHF;
  float roomRolloffFactor, decayTime, decayHFRatio;
  int reflections;
  float reflectionsDelay;
  int reverb;
  float reverbDelay, diffusion, density, hfReference;
};
struct NativeReverb {
  float wetDryMix;
  unsigned reflectionsDelay;
  unsigned char reverbDelay, rearDelay, positionLeft, positionRight;
  unsigned char positionMatrixLeft, positionMatrixRight, earlyDiffusion,
      lateDiffusion;
  unsigned char lowEQGain, lowEQCutoff, highEQGain, highEQCutoff;
  float roomFilterFrequency, roomFilterMain, roomFilterHF;
  float reflectionsGain, reverbGain, decayTime, density, roomSize;
};
extern void ReverbConvertI3DL2ToNative_BSXAudio2Audio(const I3DL2Reverb *, NativeReverb *);
struct AudioVoice;
struct VoiceMethods {
  void *voiceMethods[6];
  long (*setEffectParameters)(AudioVoice *, unsigned, const void *, unsigned,
                              unsigned);
};
struct AudioVoice {
  VoiceMethods *methods;
};
template <class T> static inline T mix(T start, T end, float t) {
  float a = float(start);
  float b = float(end);
  return static_cast<T>(a + (b - a) * t);
}
struct ReverbTransition {
  I3DL2Reverb start, target;
  void *effect;
  AudioVoice *voice;
  unsigned __int64 startTime, endTime;
};
struct BSXAudio2Graph {
  char graphState[0x18];
  ReverbTransition reverbs[2];
  void UpdateReverb();
};
// src: BSXAudio2Graph virtual slot and its two reverb transitions
void BSXAudio2Graph::UpdateReverb() {
  for (ReverbTransition &reverb : reverbs) {
    if (!reverb.voice || reverb.endTime <= 0)
      continue;
    unsigned __int64 now = GetTickCount64();
    I3DL2Reverb blend;
    NativeReverb native;
    if (now < reverb.endTime) {
      float t = float(now - reverb.startTime) /
                float(reverb.endTime - reverb.startTime);

      blend.wetDryMix = 100.0f;
      blend.room = mix(reverb.start.room, reverb.target.room, t);
      blend.roomHF = mix(reverb.start.roomHF, reverb.target.roomHF, t);
      blend.roomRolloffFactor = 0.0f;
      blend.decayTime = mix(reverb.start.decayTime, reverb.target.decayTime, t);
      blend.decayHFRatio =
          mix(reverb.start.decayHFRatio, reverb.target.decayHFRatio, t);
      blend.reflections =
          mix(reverb.start.reflections, reverb.target.reflections, t);
      blend.reflectionsDelay =
          mix(reverb.start.reflectionsDelay, reverb.target.reflectionsDelay, t);
      blend.reverb = mix(reverb.start.reverb, reverb.target.reverb, t);
      blend.reverbDelay =
          mix(reverb.start.reverbDelay, reverb.target.reverbDelay, t);
      blend.diffusion = mix(reverb.start.diffusion, reverb.target.diffusion, t);
      blend.density = mix(reverb.start.density, reverb.target.density, t);
      blend.hfReference =
          mix(reverb.start.hfReference, reverb.target.hfReference, t);
      ReverbConvertI3DL2ToNative_BSXAudio2Audio(&blend, &native);
    } else {
      reverb.startTime = reverb.endTime = 0;
      memcpy_s(&reverb.start, sizeof(reverb.start), &reverb.target,
               sizeof(reverb.target));
      ReverbConvertI3DL2ToNative_BSXAudio2Audio(&reverb.start, &native);
    }

    reverb.voice->methods->setEffectParameters(reverb.voice, 0, &native,
                                               sizeof(native), 0);
  }
}
}   // namespace ns_BSXAudio2Graph_OnProcessingPassEnd

// @f4 0x141af3ec0
namespace ns_BSXAudio2Graph_OnProcessingPassStart {
// Does nothing (an empty override or callback).
void BSXAudio2Graph_OnProcessingPassStart()
{
}
}   // namespace ns_BSXAudio2Graph_OnProcessingPassStart
