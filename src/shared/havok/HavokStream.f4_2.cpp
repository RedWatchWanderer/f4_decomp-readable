// Functions of shared/havok/HavokStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"

// @f4 0x140633270
namespace ns_HavokSystem_Init {
extern __declspec(thread) uint32_t etMemContextS_2;

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
  ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }
  uint32_t saved;
};

class HavokError : public hkReferencedObject {
public:
  HavokError();
  char fields[0x20];
};

class HavokStreambufFactory : public hkReferencedObject {
public:
  __forceinline HavokStreambufFactory() {}
  virtual ~HavokStreambufFactory();
};

class RagdollFurnitureModifier {
public:
  virtual ~RagdollFurnitureModifier();
  void *operator new(size_t, void *p) { return p; }
};

class BGSMaterialType {
public:
  static bool GetIsStairs(unsigned int auiMaterial);
};

class bhkWorld {
public:
  static void GarbageCollectHavokMemory();
};

namespace bhkUtilFunctions {
void SetCallbackIsStairs(bool (*apfFunction)(unsigned int));
}

void InitializeHavokSystem();

extern hkReferencedObject *hkSingleton_hkError_s_instance;
extern hkReferencedObject *hkSingleton_hkFileSystem_s_instance;
extern RagdollFurnitureModifier BSTSingletonSDMOpStaticBuffer_RagdollFurnitureModifier_QBuffer_cBuffer;
extern RagdollFurnitureModifier *BSTSingletonSDMBase_pinstanceS_66;

namespace HavokSystem {
void Init();
}

// src: PC_PDB_2019 0x140633270
void HavokSystem::Init() {
  ScopedMemoryContext context(0x32);
  InitializeHavokSystem();
  HavokError *error = new HavokError;
  if (hkSingleton_hkError_s_instance)
    hkSingleton_hkError_s_instance->removeReference();
  hkSingleton_hkError_s_instance = error;
  HavokStreambufFactory *factory = new HavokStreambufFactory;
  if (hkSingleton_hkFileSystem_s_instance)
    hkSingleton_hkFileSystem_s_instance->removeReference();
  hkSingleton_hkFileSystem_s_instance = factory;
  bhkUtilFunctions::SetCallbackIsStairs(BGSMaterialType::GetIsStairs);
  if (!BSTSingletonSDMBase_pinstanceS_66) {
    new (&BSTSingletonSDMOpStaticBuffer_RagdollFurnitureModifier_QBuffer_cBuffer) RagdollFurnitureModifier;
    BSTSingletonSDMBase_pinstanceS_66 = &BSTSingletonSDMOpStaticBuffer_RagdollFurnitureModifier_QBuffer_cBuffer;
  }
  bhkWorld::GarbageCollectHavokMemory();
}
}   // namespace ns_HavokSystem_Init

// @f4 0x140633bd0
namespace ns_HavokError_ctor {
class ErrorReference {
public:
    virtual ~ErrorReference();
    uint32_t sizeAndRefCount;
    ErrorReference() : sizeAndRefCount(0xffff0001u) {}
};

struct SourceLocation;
struct IgnoredLocationList {
    SourceLocation* entries;
    int32_t size;
    uint32_t capacityAndFlags;
    IgnoredLocationList() : entries(0), size(0), capacityAndFlags(0x80000000u) {}
};

struct DiagnosticMap {
    void* entries;
    uint32_t count;
    int32_t hashMask;
    DiagnosticMap() : entries(0), count(0), hashMask(-1) {}
};

struct MapAllocator;
extern MapAllocator hkContainerHeapAllocator_s_alloc;
extern void* BSTSingletonSDMBase_pinstanceS_89;
void hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(DiagnosticMap*, MapAllocator*, intptr_t id, uintptr_t disabled);
class HavokError;
void HavokError_disableReport(HavokError*, const char* filename, int line);

class HavokError : public ErrorReference {
public:
    virtual ~HavokError();
    HavokError();

private:
    IgnoredLocationList ignoredLocations;
    DiagnosticMap disabledIds;
    void Disable(int32_t id)
    {
        hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(&disabledIds, &hkContainerHeapAllocator_s_alloc, id, 1);
    }
};

// src: HavokError RTTI, diagnostic IDs and source locations registered by the game.
HavokError::HavokError()
{
    if (BSTSingletonSDMBase_pinstanceS_89) {
        Disable(0xa781b89f);
        Disable(0x490ad614);
    }
    Disable(0xad906071);
    Disable(0x2ff8c16f);
    Disable(0x71c72fe7);
    Disable(0x34bd3b6e);
    Disable(0xd891b23b);
    Disable(0x6173b782);
    Disable(0x7c81b452);
    Disable(0x3aa3eb74);
    Disable(0xf0dccfce);
    Disable(0xa83f81d5);
    Disable(0x5f87c60d);
    Disable(0x5f87c60e);
    Disable(0x5f87c60f);
    Disable(0x78d05102);

    HavokError_disableReport(this, "hkVisualDebugger.cpp", 38);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 86);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 93);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 106);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 110);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 115);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 126);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 133);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 191);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 246);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 277);
    HavokError_disableReport(this, "hkaSkeletonMapperUtils.cpp", 561);
}
}   // namespace ns_HavokError_ctor
