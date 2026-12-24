// Functions of bsmain/BSTextureArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "BSReadWriteLock.h"
#include "BSScrapArray.h"

// @f4 0x141ce6100
namespace ns_BSTextureArray_StaticTexture_ctor {
namespace BSStringPool { class Entry; }
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};
class NiObject : public NiRefObject {
protected:
    NiObject();
};
template<class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer();
    T* ptr;
};
namespace BSResource { class Stream; }
namespace BSGraphics { class Texture; }
class NiTexture : public NiObject {
public:
    virtual ~NiTexture();
protected:
    NiTexture()
        : flags(0x400), rendererTexture(0), desiredDegradeLevel(0),
          savedDegradeLevel(0), isDDX(true), isSRGB(true)
    {
        AddTextureToList();
    }
    void AddTextureToList();
    BSFixedString name;
    unsigned int flags;
    NiTexture* prev;
    NiTexture* next;
    BSTSmartPointer<BSResource::Stream> stream;
    BSGraphics::Texture* rendererTexture;
    signed char desiredDegradeLevel;
    signed char savedDegradeLevel;
    bool isDDX : 1;
    bool isSRGB : 1;
};
namespace BSTextureArray {
    class StaticTexture : public NiTexture {
    public:
        StaticTexture(unsigned int auiSliceCount, unsigned int auiMipCount, bool abSRGB);
        virtual ~StaticTexture();
        unsigned int uiSliceCount;
        unsigned int uiMipCount;
        unsigned int uiLoadCount;
        volatile unsigned int uiStreamLoadedCount;
        unsigned int uiLooseLoadedCount;
        unsigned int uiFailureCount;
    };
}
static_assert(sizeof(NiTexture) == 0x48, "NiTexture layout");
static_assert(sizeof(BSTextureArray::StaticTexture) == 0x60, "StaticTexture layout");

// src: PC_PDB_2019 0x141ce6100
BSTextureArray::StaticTexture::StaticTexture(unsigned int auiSliceCount, unsigned int auiMipCount, bool abSRGB)
    : uiSliceCount(auiSliceCount), uiMipCount(auiMipCount), uiLoadCount(0),
      uiStreamLoadedCount(0), uiLooseLoadedCount(0), uiFailureCount(0)
{
    isSRGB = abSRGB;
}
}   // namespace ns_BSTextureArray_StaticTexture_ctor

// @f4 0x141ce6240
namespace ns_BSTextureArray_StaticTexture_StartLoadSlices {
namespace BSResource {
struct ID {
  unsigned uiFile, uiExt, uiDir;
};
class Stream {
public:
  virtual ~Stream();
  unsigned uiTotalSize;
  long uiFlags;
  void Release() {
    long current = uiFlags, old, next;
    do {
      old = current;
      next = old - 0x1000;
      current = _InterlockedCompareExchange(&uiFlags, next, old);
    } while (current != old);
    if (!(next & 0xfffff000))
      delete this;
  }
};
enum ErrorCode { Success };
} // namespace BSResource
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    if (pObject)
      pObject->Release();
  }
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
    StreamPtr;
namespace BSResource {
ErrorCode GetStream(const ID &, StreamPtr &);
}
class BSResourceNiBinaryStream {
public:
  BSResourceNiBinaryStream(const StreamPtr &, bool, bool);
  virtual ~BSResourceNiBinaryStream();
  unsigned __int64 readOffset;
  StreamPtr spStream;
  void *pBuffer;
  unsigned __int64 uiStreamPos;
  BSResource::ErrorCode eLastError;
};
namespace BSGraphics {
struct TextureHeader {
  union {
    unsigned __int64 ui64;
    struct {
      unsigned short uiHeight, uiWidth;
      unsigned char uiMipCount, uiFormat, uiFlags, uiTilemode;
    };
  };
  TextureHeader() : ui64(0) {}
};
class Texture {
public:
  char resourceData[40];
  TextureHeader header;
};
class Renderer {
public:
  void SetTextureLoadLevel(unsigned);
  Texture *CreateTextureFromStream(BSResourceNiBinaryStream *, bool, bool,
                                   bool);
  Texture *CreateTextureArrayEmpty(Texture *, unsigned, unsigned);
  Texture *CreateTextureArrayEmpty(Texture *, unsigned);
  Texture *CreateTextureArrayEmpty(const TextureHeader &, unsigned, unsigned);
  Texture *CreateTextureArrayEmpty(const TextureHeader &, unsigned);
  void AddTextureToArray(Texture *, Texture *, unsigned);
  void DecRef(Texture *);
  bool ReadTextureDataToAraySlice(BSResourceNiBinaryStream *, Texture *,
                                  unsigned, TextureHeader *);
  static void SetSRGB(TextureHeader &, bool);
};
} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void BSFixedString_ctor_void(BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);
struct TextureName : BSFixedString {
  TextureName() { BSFixedString_ctor_void(this); }
  ~TextureName() { BSFixedString_dtor(this); }
};
class NiTexture {
public:
  virtual ~NiTexture();
  char objectData[8];
  BSFixedString m_kName;
  unsigned uiFlags;
  NiTexture *m_pkPrev, *m_pkNext;
  StreamPtr spStream;
  BSGraphics::Texture *pRendererTexture;
  unsigned char DesiredDegradeLevel, SavedDegradeLevel;
  bool m_bIsDDX : 1, m_bIsSRGB : 1;
};
namespace BSTextureStreamer {
struct TextureDescHeader {
  TextureDescHeader(unsigned short);
  ~TextureDescHeader();
  BSResource::ID ID;
  unsigned char ucDataFileIndex, ucChunkCount;
  unsigned short usChunkOffset;
};
struct ChunkDesc {
  ChunkDesc();
  ~ChunkDesc();
  unsigned __int64 uiDataFileOffset;
  unsigned uiSize, uiUncompressedSize;
  unsigned short usMipFirst, usMipLast;
  unsigned uiPadding;
};
template <class H> struct NativeDesc : TextureDescHeader {
  H header;
  ChunkDesc chunks[4];
  TextureName name;
  NativeDesc() : TextureDescHeader(0), header() {
    usChunkOffset = sizeof(TextureDescHeader) + sizeof(H);
  }
};
typedef NativeDesc<BSGraphics::TextureHeader> Desc;
bool GetDesc(const BSResource::ID &, Desc &);
bool RequestLoadForArraySlice(NiTexture *, const Desc &, unsigned, unsigned,
                              volatile unsigned *);
} // namespace BSTextureStreamer
namespace BSTextureArray {
class StaticTexture : public NiTexture {
public:
  struct LoadDesc {
    BSResource::ID ID;
    unsigned uiIndex, uiPriority;
    bool bSuccess;
  };
  unsigned uiSliceCount, uiMipCount, uiLoadCount;
  volatile unsigned uiStreamLoadedCount;
  unsigned uiLooseLoadedCount, uiFailureCount;

virtual unsigned StartLoadSlices(LoadDesc *apToLoadA, unsigned auiLoadCount);

};
} // namespace BSTextureArray
// src: PC_PDB_2019 0x141ce6240
unsigned BSTextureArray::StaticTexture::StartLoadSlices(LoadDesc *apToLoadA, unsigned auiLoadCount) {
  uiLoadCount = auiLoadCount;
  uiFailureCount = auiLoadCount;
  for (unsigned i = 0; i < auiLoadCount; ++i) {
    LoadDesc &arToLoad = apToLoadA[i];
    arToLoad.bSuccess = false;
    if (arToLoad.uiIndex >= uiSliceCount) continue;
    bool looseLoaded = false;
    {
      StreamPtr spstream;
      if (BSResource::GetStream(arToLoad.ID, spstream) == BSResource::Success) {
        BSResourceNiBinaryStream stream(spstream, true, false);
        if (stream.eLastError == BSResource::Success) {
          if (!pRendererTexture) {
            BSGraphics_gRenderer.SetTextureLoadLevel(0);
            BSGraphics::Texture *source = BSGraphics_gRenderer.CreateTextureFromStream(
                &stream, true, m_bIsSRGB, true);
            if (source) {
              BSGraphics::Texture *array =
                  uiMipCount != ~0u
                      ? BSGraphics_gRenderer.CreateTextureArrayEmpty(source, uiSliceCount,
                                                              uiMipCount)
                      : BSGraphics_gRenderer.CreateTextureArrayEmpty(source, uiSliceCount);
              if (array) {
                pRendererTexture = array;
                BSGraphics_gRenderer.AddTextureToArray(source, array, arToLoad.uiIndex);
                BSGraphics_gRenderer.DecRef(source);
                arToLoad.bSuccess = looseLoaded = true;
              }
            }
          } else if (BSGraphics_gRenderer.ReadTextureDataToAraySlice(
                         &stream, pRendererTexture, arToLoad.uiIndex, 0))
            arToLoad.bSuccess = looseLoaded = true;
        }
      }
      if (!arToLoad.bSuccess) {
        BSTextureStreamer::Desc desc;
        if (BSTextureStreamer::GetDesc(arToLoad.ID, desc)) {
          BSGraphics::Renderer::SetSRGB(desc.header, m_bIsSRGB);
          if (!pRendererTexture) {
            BSGraphics::Texture *array =
                uiMipCount != ~0u ? BSGraphics_gRenderer.CreateTextureArrayEmpty(
                                        desc.header, uiSliceCount, uiMipCount)
                                  : BSGraphics_gRenderer.CreateTextureArrayEmpty(
                                        desc.header, uiSliceCount);
            if (array)
              pRendererTexture = array;
          }
          if (pRendererTexture &&
              desc.header.uiHeight == pRendererTexture->header.uiHeight &&
              desc.header.uiWidth == pRendererTexture->header.uiWidth &&
              desc.header.uiFormat == pRendererTexture->header.uiFormat &&
              desc.header.uiFlags == pRendererTexture->header.uiFlags &&
              desc.header.uiMipCount >= pRendererTexture->header.uiMipCount &&
              BSTextureStreamer::RequestLoadForArraySlice(
                  this, desc, arToLoad.uiIndex, arToLoad.uiPriority,
                  &uiStreamLoadedCount))
            arToLoad.bSuccess = true;
        }
      }
    }
    if (!pRendererTexture) break;
    if (arToLoad.bSuccess) {
      --uiFailureCount;
      if (looseLoaded) ++uiLooseLoadedCount;
    }
  }
  return auiLoadCount - uiFailureCount;
}
}   // namespace ns_BSTextureArray_StaticTexture_StartLoadSlices

// @f4 0x141ce65f0
namespace ns_BSTextureArray_StaticTexture_LoadSliceFromDesc {
namespace BSResource {
struct ID {
  unsigned uiFile, uiExt, uiDir;
};
class Stream {
public:
  virtual ~Stream();
  unsigned uiTotalSize;
  long uiFlags;
  void Release() {
    long current = uiFlags, old, next;
    do {
      old = current;
      next = old - 0x1000;
      current = _InterlockedCompareExchange(&uiFlags, next, old);
    } while (current != old);
    if (!(next & 0xfffff000))
      delete this;
  }
};
enum ErrorCode { Success };
} // namespace BSResource
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    if (pObject)
      pObject->Release();
  }
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
    StreamPtr;
namespace BSResource {
ErrorCode GetStream(const ID &, StreamPtr &);
}
class BSResourceNiBinaryStream {
public:
  BSResourceNiBinaryStream(const StreamPtr &, bool, bool);
  virtual ~BSResourceNiBinaryStream();
  unsigned __int64 readOffset;
  StreamPtr spStream;
  void *pBuffer;
  unsigned __int64 uiStreamPos;
  BSResource::ErrorCode eLastError;
};
namespace BSGraphics {
struct TextureHeader {
  union {
    unsigned __int64 ui64;
    struct {
      unsigned short uiHeight, uiWidth;
      unsigned char uiMipCount, uiFormat, uiFlags, uiTilemode;
    };
  };
  TextureHeader() : ui64(0) {}
};
class Texture {
public:
  char resourceData[40];
  TextureHeader header;
};
class Renderer {
public:
  void SetTextureLoadLevel(unsigned);
  Texture *CreateTextureFromStream(BSResourceNiBinaryStream *, bool, bool,
                                   bool);
  Texture *CreateTextureArrayEmpty(Texture *, unsigned, unsigned);
  Texture *CreateTextureArrayEmpty(Texture *, unsigned);
  Texture *CreateTextureArrayEmpty(const TextureHeader &, unsigned, unsigned);
  Texture *CreateTextureArrayEmpty(const TextureHeader &, unsigned);
  void AddTextureToArray(Texture *, Texture *, unsigned);
  void DecRef(Texture *);
  bool ReadTextureDataToAraySlice(BSResourceNiBinaryStream *, Texture *,
                                  unsigned, TextureHeader *);
  static void SetSRGB(TextureHeader &, bool);
};
} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void BSFixedString_ctor_void(BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);
struct TextureName : BSFixedString {
  TextureName() { BSFixedString_ctor_void(this); }
  ~TextureName() { BSFixedString_dtor(this); }
};
class NiTexture {
public:
  char objectData[16];
  BSFixedString m_kName;
  unsigned uiFlags;
  NiTexture *m_pkPrev, *m_pkNext;
  StreamPtr spStream;
  BSGraphics::Texture *pRendererTexture;
  unsigned char DesiredDegradeLevel, SavedDegradeLevel;
  bool m_bIsDDX : 1, m_bIsSRGB : 1;
};
namespace BSTextureStreamer {
struct TextureDescHeader {
  TextureDescHeader(unsigned short);
  ~TextureDescHeader();
  BSResource::ID ID;
  unsigned char ucDataFileIndex, ucChunkCount;
  unsigned short usChunkOffset;
};
struct ChunkDesc {
  ChunkDesc();
  ~ChunkDesc();
  unsigned __int64 uiDataFileOffset;
  unsigned uiSize, uiUncompressedSize;
  unsigned short usMipFirst, usMipLast;
  unsigned uiPadding;
};
template <class H> struct NativeDesc : TextureDescHeader {
  H header;
  ChunkDesc chunks[4];
  TextureName name;
  NativeDesc() : TextureDescHeader(0), header() {
    usChunkOffset = sizeof(TextureDescHeader) + sizeof(H);
  }
};
typedef NativeDesc<BSGraphics::TextureHeader> Desc;
bool GetDesc(const BSResource::ID &, Desc &);
bool RequestLoadForArraySlice(NiTexture *, const Desc &, unsigned, unsigned,
                              volatile unsigned *);
} // namespace BSTextureStreamer
namespace BSTextureArray {
class StaticTexture : public NiTexture {
public:
  struct LoadDesc {
    BSResource::ID ID;
    unsigned uiIndex, uiPriority;
    bool bSuccess;
  };
  unsigned uiSliceCount, uiMipCount, uiLoadCount;
  volatile unsigned uiStreamLoadedCount;
  unsigned uiLooseLoadedCount, uiFailureCount;

protected:
  bool LoadSliceFromDesc(LoadDesc &arToLoad);
};
} // namespace BSTextureArray
// src: PC_PDB_2019 0x141ce65f0
bool BSTextureArray::StaticTexture::LoadSliceFromDesc(LoadDesc &arToLoad) {
  bool looseLoaded = false;
  StreamPtr spstream;
  if (BSResource::GetStream(arToLoad.ID, spstream) == BSResource::Success) {
    BSResourceNiBinaryStream stream(spstream, true, false);
    if (stream.eLastError == BSResource::Success) {
      if (!pRendererTexture) {
        BSGraphics_gRenderer.SetTextureLoadLevel(0);
        BSGraphics::Texture *source = BSGraphics_gRenderer.CreateTextureFromStream(
            &stream, true, m_bIsSRGB, true);
        if (source) {
          BSGraphics::Texture *array =
              uiMipCount != ~0u
                  ? BSGraphics_gRenderer.CreateTextureArrayEmpty(source, uiSliceCount,
                                                          uiMipCount)
                  : BSGraphics_gRenderer.CreateTextureArrayEmpty(source, uiSliceCount);
          if (array) {
            pRendererTexture = array;
            BSGraphics_gRenderer.AddTextureToArray(source, array, arToLoad.uiIndex);
            BSGraphics_gRenderer.DecRef(source);
            arToLoad.bSuccess = looseLoaded = true;
          }
        }
      } else if (BSGraphics_gRenderer.ReadTextureDataToAraySlice(
                     &stream, pRendererTexture, arToLoad.uiIndex, 0))
        arToLoad.bSuccess = looseLoaded = true;
    }
  }
  if (!arToLoad.bSuccess) {
    BSTextureStreamer::Desc desc;
    if (BSTextureStreamer::GetDesc(arToLoad.ID, desc)) {
      BSGraphics::Renderer::SetSRGB(desc.header, m_bIsSRGB);
      if (!pRendererTexture) {
        BSGraphics::Texture *array =
            uiMipCount != ~0u ? BSGraphics_gRenderer.CreateTextureArrayEmpty(
                                    desc.header, uiSliceCount, uiMipCount)
                              : BSGraphics_gRenderer.CreateTextureArrayEmpty(
                                    desc.header, uiSliceCount);
        if (array)
          pRendererTexture = array;
      }
      if (pRendererTexture &&
          desc.header.uiHeight == pRendererTexture->header.uiHeight &&
          desc.header.uiWidth == pRendererTexture->header.uiWidth &&
          desc.header.uiFormat == pRendererTexture->header.uiFormat &&
          desc.header.uiFlags == pRendererTexture->header.uiFlags &&
          desc.header.uiMipCount >= pRendererTexture->header.uiMipCount &&
          BSTextureStreamer::RequestLoadForArraySlice(
              this, desc, arToLoad.uiIndex, arToLoad.uiPriority,
              &uiStreamLoadedCount))
        arToLoad.bSuccess = true;
    }
  }
  return looseLoaded;
}
}   // namespace ns_BSTextureArray_StaticTexture_LoadSliceFromDesc

// @f4 0x141ce8fe0
namespace ns_BSTextureArray_MasterTexture_AddDataFromTexture_BSResource_ID {
void BSReadWriteLock_LockForWrite(void* object);
void BSReadWriteLock_UnlockWrite(void* object);
int BSTextureArray_MasterTexture_AddDataFromTexture_lambda_465e89f1(void* self, void* key, void* keyCopy);

struct ScopedLock
{
    ScopedLock(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~ScopedLock()
    {
        if (held != 0)
            BSReadWriteLock_UnlockWrite(held);
    }

    void* held;
};

struct KeyCopy
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* owner;
};

struct Owner
{
    char pad00[0x190];
    void* lock;
};

int BSTextureArray_MasterTexture_AddDataFromTexture_BSResource_ID(Owner* self, uint32_t* key)
{
    ScopedLock lock(&self->lock);

    KeyCopy keyCopy;
    keyCopy.unk00 = key[0];
    keyCopy.unk04 = key[1];
    keyCopy.unk08 = key[2];
    keyCopy.owner = self;

    return BSTextureArray_MasterTexture_AddDataFromTexture_lambda_465e89f1(self, key, &keyCopy);
}
}   // namespace ns_BSTextureArray_MasterTexture_AddDataFromTexture_BSResource_ID

// @f4 0x141ce92a0
namespace ns_BSTextureArray_MasterTextureDB_AddToPendingMappings {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock


struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class PtrArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;      // 0x10

    void Add(void* value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t newIndex = base.AddUninitialized(functor, capacity, sizeof(void*));
        if (newIndex != 0xffffffff)
        {
            void** slot = (void**)data + newIndex;
            if (slot)
                *slot = value;
        }
    }
};

struct Owner
{
    char pad00[0xf0];
    PtrArray list;    // 0xf0
    BSSpinLock lock;            // 0x108

    void BSTextureArray_MasterTextureDB_AddToPendingMappings(void* value);
};

void Owner::BSTextureArray_MasterTextureDB_AddToPendingMappings(void* value)
{
    BSAutoLock guard(&lock);
    list.Add(value);
}
}   // namespace ns_BSTextureArray_MasterTextureDB_AddToPendingMappings

// @f4 0x141ce9ef0
namespace ns_BSTextureArray_MasterTextureDB_Create {
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired) throw();

namespace BSBTreeFile {
template <class E, class K, int N> struct PGFSEDL {
    typedef E EntryType;
    typedef K KeyType;
};
template <class Pager, class Page, int N> class BPTree {
public:
    typedef typename Page::EntryType EntryType;
    typedef typename Page::KeyType KeyType;
    struct Cursor {
        char data[0x90];
    };
    bool CursorGoto(Cursor &arCursor, const KeyType &arKey) const throw();
    bool CursorGetAt(const Cursor &arCursor, EntryType &arEntry) const throw();
    bool CursorInsertAt(Cursor &arCursor, const EntryType &arEntry, EntryType &arPrevious, bool abKeyFound) throw();
    char data[0x20];
};
}

namespace BSTextureArray {
struct Info {
    unsigned uiData[4];
};
class PagerType {
public:
    void *pImpl;
};
class Texture {
public:
    virtual ~Texture();
    virtual void DeleteThis() throw();
    volatile long uiRefCount;
};
class MasterTexture : public Texture {
public:
    static void *operator new(size_t aSize) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), aSize, 0, false);
    }
    MasterTexture(const Info &arInfo, unsigned auiRequiredSlices) throw();
    char pad10[0x188 - 0x10];
    MasterTexture *pNext;
    char pad190[0x1a8 - 0x190];
};
}

template <class T> class NiPointer {
public:
    NiPointer(T *apObject) : m_pObject(apObject) {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->uiRefCount);
    }
    NiPointer(const NiPointer &arRhs) : m_pObject(arRhs.m_pObject) {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->uiRefCount);
        m_pObject = arRhs.m_pObject;
    }
    ~NiPointer() {
        if (m_pObject) {
            unsigned uiNewRefCount = _InterlockedDecrement(&m_pObject->uiRefCount);
            if (uiNewRefCount == 0)
                m_pObject->DeleteThis();
        }
    }
    T *m_pObject;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Push(const T &arItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        new (&static_cast<T *>(this->data)[uiIndex]) T(arItem);
    }
};

namespace BSTextureArray {
class MasterTextureDB {
public:
    struct Entry {
        Info Key;
        MasterTexture *pMaster;
    };
    typedef BSBTreeFile::BPTree<PagerType, BSBTreeFile::PGFSEDL<Entry, Info, 2048>, 7> TreeType;
    MasterTexture *Create(const Info &arInfo, unsigned auiRequiredSlices);

    char singleton[8];
    TreeType::Cursor Cursor;
    Entry LocalEntry;
    PagerType Pg;
    TreeType Tr;
    BSTArray<NiPointer<MasterTexture>, BSTArrayHeapAllocator> PermanentMasterA;
    char PendingMappingsA[0x18];
    BSSpinLock Lock;
    unsigned uiTotalTextures;
};
}

namespace BSTextureArray {
// src: PC_PDB_2019 0x141ce9ef0
MasterTexture *MasterTextureDB::Create(const Info &arInfo, unsigned auiRequiredSlices) {
    BSAutoLock<BSSpinLock> lock(Lock);
    MasterTexture *pMaster = new MasterTexture(arInfo, auiRequiredSlices);
    bool bFound = Tr.CursorGoto(Cursor, arInfo) && Tr.CursorGetAt(Cursor, LocalEntry);
    if (bFound)
        pMaster->pNext = LocalEntry.pMaster;
    LocalEntry.pMaster = pMaster;
    LocalEntry.Key = arInfo;
    Entry scratch;
    Tr.CursorInsertAt(Cursor, LocalEntry, scratch, bFound);
    ++uiTotalTextures;
    PermanentMasterA.Push(pMaster);
    return pMaster;
}
}
}   // namespace ns_BSTextureArray_MasterTextureDB_Create

// @f4 0x141cebb20
namespace ns_BSTextureArray_MasterTextureDB_DumpContents {
extern const char string_1953[];
extern int BSprintf_char(const char* fmt, ...);
extern bool BSBTreeFile_BPTree_CursorGoto_BSTextureArray(const void* tree, void* cursor, const void* info);
extern bool BSBTreeFile_BPTree_CursorNext_BSTextureArray(const void* tree, void* cursor, void* entry);

namespace BSTextureArray {

struct Info {
    uint32_t field0;
    uint32_t field4;
    uint32_t field8;
    uint32_t fieldC;

    Info() {
        fieldC = 0;
        field8 = 0;
        field4 = 0;
        field0 = 0;
    }
};

struct MasterTexture {
    uint8_t pad[0x19c];
    uint32_t count;
};

struct MasterTextureDB {
    struct Entry {
        Info info;
        MasterTexture* master;
    };

    uint64_t pad0;
    uint8_t Cursor[144];
    Entry LocalEntry;
    uint64_t Pg;
    uint8_t Tr[32];
    uint8_t PermanentMasterA[24];
    uint8_t PendingMappingsA[24];
    BSSpinLock Lock;
    uint32_t uiTotalTextures;

    // src: PC_PDB_2019 0x141cebb20
    void DumpContents();
};

void MasterTextureDB::DumpContents() {
    Info start;
    BSAutoLock<BSSpinLock> lock(Lock);
    BSBTreeFile_BPTree_CursorGoto_BSTextureArray(Tr, Cursor, &start);
    const Info& info = LocalEntry.info;
    while (BSBTreeFile_BPTree_CursorNext_BSTextureArray(Tr, Cursor, &LocalEntry)) {
        BSprintf_char(
            string_1953,
            info.field0,
            info.field4,
            info.field8,
            info.fieldC,
            LocalEntry.master->count);
    }
}

} // namespace BSTextureArray
}   // namespace ns_BSTextureArray_MasterTextureDB_DumpContents

// @f4 0x141cebdf0
namespace ns_BSTextureArray_MasterTextureDB_GetOrCreate {
class MemoryManager {
protected:
    static void UpdateInitState(char* state, uint32_t* count);
public:
    void* Allocate(size_t size, uint32_t align, bool zero);
    static void EnsureInit(char* state, uint32_t* count) {
        if (*count != 2) {
            UpdateInitState(state, count);
        }
    }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

namespace BSTextureArray {
struct Info {
    uint32_t a, b, c, d;
};

class MasterTexture {
public:
    MasterTexture(const Info& info);
    MasterTexture(const Info& info, uint32_t flags);
};

class PagerType;
class MasterTextureDB;
}

namespace BSBTreeFile {
template <typename E, typename K, uint32_t N>
struct PGFSEDL {
    typedef E EntryType;
};

template <typename P, typename S, uint32_t N>
class BPTree {
public:
    struct Cursor {
        uint64_t m00[18];
    };
    bool CursorGoto(Cursor& c, const BSTextureArray::Info& info) const;
    bool CursorGetAt(const Cursor& c, typename S::EntryType& out) const;
    bool CursorInsertAt(Cursor& c, const typename S::EntryType& in, typename S::EntryType& out, bool flag);
};
}

namespace BSTextureArray {
class MasterTextureDB {
public:
    struct Entry {
        Info info;
        MasterTexture* tex;
    };

    typedef BSBTreeFile::BPTree<PagerType, BSBTreeFile::PGFSEDL<Entry, Info, 2048>, 7> TreeType;

    uint64_t m00;
    TreeType::Cursor cursor;
    Entry entry;
    uint64_t mB0;
    TreeType tree;
    uint64_t mB9_pad[9];
    BSSpinLock lock;
    uint32_t count;

    MasterTexture* GetOrCreate(const Info& info, uint32_t flags);
};

MasterTexture* MasterTextureDB::GetOrCreate(const Info& info, uint32_t flags) {
    BSAutoLock<BSSpinLock> guard(lock);
    if (tree.CursorGoto(cursor, info) && tree.CursorGetAt(cursor, entry)) {
        return entry.tex;
    }
    MasterTexture* tex;
    if (flags != 0) {
        MemoryManager::EnsureInit((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* mem = MemoryManager_Instance_cbuffer.Allocate(0x1a8, 0, false);
        tex = mem ? new (mem) MasterTexture(info, flags) : 0;
    } else {
        MemoryManager::EnsureInit((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* mem = MemoryManager_Instance_cbuffer.Allocate(0x1a8, 0, false);
        tex = mem ? new (mem) MasterTexture(info) : 0;
    }
    Entry newEntry;
    newEntry.info = info;
    newEntry.tex = tex;
    tree.CursorInsertAt(cursor, newEntry, entry, false);
    ++count;
    return tex;
}
}
}   // namespace ns_BSTextureArray_MasterTextureDB_GetOrCreate

// @f4 0x141cec570
namespace ns_BSTextureArray_MasterTexture_GetVirtualTextureIndex {
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);
uint32_t BSTextureArray_MasterTexture_GetVirtualIndex(void* self, void* arg, uint8_t flag);

struct ScopedWriteLock
{
    ScopedWriteLock(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~ScopedWriteLock()
    {
        if (held != 0)
            BSReadWriteLock_UnlockWrite(held);
    }

    void* held;
};

struct Container
{
    char unk00[0x190];
    void* lock;
};

uint32_t BSTextureArray_MasterTexture_GetVirtualTextureIndex(Container* self, void* arg)
{
    ScopedWriteLock guard(&self->lock);
    return BSTextureArray_MasterTexture_GetVirtualIndex(self, arg, 1);
}
}   // namespace ns_BSTextureArray_MasterTexture_GetVirtualTextureIndex

// @f4 0x141cedb60
namespace ns_BSTextureArray_MasterTexture_ReleaseVirtualIndexes {
void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock);   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock);   // BSReadWriteLock::UnlockWrite

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { BSReadWriteLock_LockForWrite(pLock); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockWrite(pLock);
    }

    BSReadWriteLock* pLock;
};

namespace BSResource {
struct ID
{
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};
}

namespace BSTextureArray {

class MasterTexture
{
public:
    struct PhysicalEntry
    {
        PhysicalEntry* pLeft;
        PhysicalEntry* pRight;
        uint32_t uiPinCount;
        uint32_t uiVirtualIndex;
        volatile uint32_t uiReadComplete;
    };

    struct VirtualToPhysicalEntry
    {
        BSResource::ID ID;
        uint32_t uiRefCount;
        PhysicalEntry* pEntry;
        uint32_t uiPriority;
        uint32_t uiLastPrefetchFrame;
    };

    virtual void ReleaseVirtualIndexes(const uint32_t* apIndexArray, uint32_t auiCount);

private:
    void RecycleVirtual(uint32_t auiVirtualIndex);
    void DeallocateEntry(PhysicalEntry* apEntry);

    uint8_t pad008[0x128 - 0x8];
    VirtualToPhysicalEntry* pVirtualToPhysicalA;   // 0x128: VirtualToPhysicalA's buffer
    uint8_t pad130[0x180 - 0x130];
    PhysicalEntry* pLRU;                           // 0x180
    MasterTexture* pNext;                          // 0x188
    BSReadWriteLock Lock;                          // 0x190
};

// src: PC_PDB_2019 0x141cedb60
void MasterTexture::ReleaseVirtualIndexes(const uint32_t* apIndexArray, uint32_t auiCount)
{
    BSAutoWriteLock kLock(&Lock);
    for (uint32_t i = 0; i < auiCount; ++i)
    {
        const uint32_t uiIndex = apIndexArray[i];
        if (uiIndex == 0xffffffff)
            continue;

        PhysicalEntry* pEntry = pVirtualToPhysicalA[uiIndex].pEntry;
        const uint32_t uiRefCount = --pVirtualToPhysicalA[uiIndex].uiRefCount;
        if (pEntry)
        {
            if (pEntry->uiPinCount == 0)
            {
                PhysicalEntry* pRight = pEntry->pRight;
                if (pRight)
                {
                    if (pRight == pEntry)
                    {
                        pLRU = 0;
                    }
                    else
                    {
                        if (pLRU == pEntry)
                            pLRU = pRight;
                        pRight->pLeft = pEntry->pLeft;
                        pEntry->pLeft->pRight = pRight;
                    }
                    pEntry->pRight = 0;
                    pEntry->pLeft = 0;
                }

                if (pEntry->uiReadComplete && uiRefCount == 0)
                {
                    RecycleVirtual(uiIndex);
                    DeallocateEntry(pEntry);
                }
                else if (pLRU)
                {
                    pEntry->pRight = pLRU;
                    pEntry->pLeft = pLRU->pLeft;
                    pLRU->pLeft->pRight = pEntry;
                    pLRU->pLeft = pEntry;
                    pLRU = pEntry;
                }
                else
                {
                    pEntry->pRight = pEntry;
                    pEntry->pLeft = pEntry;
                    pLRU = pEntry;
                }
            }
        }
        else if (pVirtualToPhysicalA[uiIndex].uiRefCount == 0)
        {
            pVirtualToPhysicalA[uiIndex].uiPriority = 0x7fffffff;
            RecycleVirtual(uiIndex);
        }
    }
}

}
}   // namespace ns_BSTextureArray_MasterTexture_ReleaseVirtualIndexes

// @f4 0x141cf0400
namespace ns_BSTextureArray_MasterTextureDB_UpdateMappings {
// Takes the textures whose mappings are waiting for an update out of the pending list (under its lock) and
// updates the mapping of each one.

// The out-of-line destructor of the array base (see BSTArray.h).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Copies the entries of an array with another allocator.
    template <class U, class OtherAllocator>
    BSTArray(const BSTArray<U, OtherAllocator>& other);

    ~BSTArray()
    {
        if (this->data) {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* begin()
    {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(this->data);
    }

    T* end()
    {
        T* result = 0;
        if (size) {
            result = static_cast<T*>(this->data) + size;
        }
        return result;
    }

    void clear()
    {
        if (this->data) {
            size = 0;
        }
    }
};

namespace BSTextureArray {
    // src: PC_PDB_2019 (class name)
    class MasterTexture {
    public:
        // Stand-ins for the virtual functions before UpdateMapping; not identified yet.
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();


        // src: PC_PDB_2019 0x141cf0030
        virtual void UpdateMapping();
    };

    // src: PC_PDB_2019 (class name)
    class MasterTextureDB {
    public:
        void UpdateMappings();

        uint64_t unk000;
        uint64_t unk008;
        uint64_t unk010;
        uint64_t unk018;
        uint64_t unk020;
        uint64_t unk028;
        uint64_t unk030;
        uint64_t unk038;
        uint64_t unk040;
        uint64_t unk048;
        uint64_t unk050;
        uint64_t unk058;
        uint64_t unk060;
        uint64_t unk068;
        uint64_t unk070;
        uint64_t unk078;
        uint64_t unk080;
        uint64_t unk088;
        uint64_t unk090;
        uint64_t unk098;
        uint64_t unk0A0;
        uint64_t unk0A8;
        uint64_t unk0B0;
        uint64_t unk0B8;
        uint64_t unk0C0;
        uint64_t unk0C8;
        uint64_t unk0D0;
        uint64_t unk0D8;
        uint64_t unk0E0;
        uint64_t unk0E8;

        BSTArray<MasterTexture*, BSTArrayHeapAllocator> pendingMappings;  // src: reasoned name
        BSSpinLock pendingMappingsLock;                                     // src: reasoned name
    };

    // src: PC_PDB_2019 0x141cf0400
    void MasterTextureDB::UpdateMappings()
    {
        pendingMappingsLock.Lock();
        BSTArray<MasterTexture*, BSScrapArrayAllocator> textures(pendingMappings);
        pendingMappings.clear();
        pendingMappingsLock.Unlock();

        MasterTexture** it = textures.begin();
        MasterTexture** last = textures.end();
        for (; it != last; ++it) {
            (*it)->UpdateMapping();
        }
    }
}
}   // namespace ns_BSTextureArray_MasterTextureDB_UpdateMappings
