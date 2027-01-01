// Functions of shared/nvflex/Debris in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <stdio.h>
#include "MemoryManager.h"

// @f4 0x14025e360  shared/nvflex/Debris.cpp:502
namespace ns_NVFlex_InitDebris {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

namespace NVFlex {

struct DebrisTemplate;

// A BSTArray<DebrisTemplate*>.  src: PC_PDB_2019 (BSTArray<NVFlex::DebrisTemplate*> copy constructor)
struct Unknown_TemplateArray {
    Unknown_TemplateArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_TemplateArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor(Unknown_TemplateArray* array, const Unknown_TemplateArray& other);

// A BSTArray<BSTArray<DebrisTemplate*>>.
struct Unknown_Array {
    Unknown_TemplateArray* Data() const { return static_cast<Unknown_TemplateArray*>(allocator.data); }

    void Add(const Unknown_TemplateArray& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_TemplateArray));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        Unknown_TemplateArray* slot = Data() + index;
        if (slot) {
            BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor(slot, item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array NVFlex_debrisTemplates;

void LoadDebrisPrefs();
void InitDebris();

// Fills the debris template table with 24 empty template lists, then loads the debris preferences.
// src: PC_PDB_2019 0x14025e360
void InitDebris()
{
    for (int i = 0; i < 24; ++i) {
        Unknown_TemplateArray empty;
        NVFlex_debrisTemplates.Add(empty);
    }
    LoadDebrisPrefs();
}

}
}   // namespace ns_NVFlex_InitDebris

// @f4 0x14025f660  shared/nvflex/Debris.cpp:266
namespace ns_NVFlex_LoadDebris {
struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &other) {
    Set(other.x, other.y, other.z, other.w);
    return *this;
  }
};
struct NiMatrix3 {
  NiPoint4 m_pEntry[3];
};
extern const NiMatrix3 NiMatrix3_IDENTITY;
class NiAVObject {
public:
  char objectState[0x30];
  NiMatrix3 m_kLocal_m_Rotate;
  NiPoint3 m_kLocal_m_Translate;
};
struct FlexExtAsset;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
static inline MemoryManager *GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}
static inline char *AllocatePath(size_t bytes) {
  return static_cast<char *>(
      MemoryManager_Allocate(GetMemoryManager(), bytes, 0, false));
}
struct ModelEntry {
  char entryState[0x20];
  NiAVObject *model;
};
struct ModelQueue {
  unsigned Lock;
  ModelEntry *pHead, **ppTail;
};
extern void BSResource_EntryQueue_Push_NiNode(void *, void *);
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    BSResource_EntryQueue_Push_NiNode(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};
struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *);

struct BSResource_RHandleType {
  ModelEntry *pEntry;
  BSResource_RHandleType() : pEntry(0) {}
  ~BSResource_RHandleType() {
    ModelEntry *current = pEntry;
    if (current) {
      ModelDatabase *db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(current))
        db->queue.Push(current, 511);
    }
  }
};
struct BSModelDB_DBTraits_ArgsType {
  unsigned eLODFadeMult, uiLoadLevel;
  unsigned char useLOD : 1, forceLoad : 1, loadTextures : 1, loadCollision : 1,
      background : 1, postProcess : 1;
  BSModelDB_DBTraits_ArgsType() : eLODFadeMult(1), uiLoadLevel(0) {
    useLOD = 1;
    forceLoad = 0;
    loadTextures = 1;
    loadCollision = 1;
    background = 0;
    postProcess = 1;
  }
};
extern int BSModelDB_Demand_BSResource(const char *, void *, void *);
extern FlexExtAsset *NVFlex_ConvertMeshToFlexAsset(NiAVObject *, float, float, const char *);

namespace NVFlex {
struct DebrisTemplate {
  char *path;
  FlexExtAsset *asset;
  float scale;
  char particleState[20];
  DebrisTemplate() : path(0), asset(0) {}
};
// src: PC_PDB_2019 0x14025f660
DebrisTemplate *LoadDebris(const char *path, float scale,
                           float particleSpacingScale) {
  BSModelDB_DBTraits_ArgsType argstype;
  BSResource_RHandleType hmodel;
  int errorCode = BSModelDB_Demand_BSResource(path, &hmodel, &argstype);
  if (!errorCode) {
    NiAVObject *mesh = hmodel.pEntry->model;
    FlexExtAsset *asset =
        NVFlex_ConvertMeshToFlexAsset(mesh, scale, particleSpacingScale, path);
    mesh->m_kLocal_m_Translate.x = 0;
    mesh->m_kLocal_m_Translate.y = 0;
    mesh->m_kLocal_m_Translate.z = 0;
    mesh->m_kLocal_m_Rotate = NiMatrix3_IDENTITY;
    DebrisTemplate *debris = new (MemoryManager_Allocate(
        GetMemoryManager(), sizeof(DebrisTemplate), 0, false)) DebrisTemplate;
    debris->asset = asset;
    debris->scale = scale;
    debris->path = AllocatePath(strlen(path) + 1);
    strcpy(debris->path, path);
    return debris;
  } else {
    printf("%s:", path);
    if (errorCode == 1)
      printf("EC_NOT_EXIST\n");
    else if (errorCode == 2)
      printf("EC_INVALID_PATH\n");
    else if (errorCode == 3)
      printf("EC_FILE_ERROR\n");
    else if (errorCode == 4)
      printf("EC_INVALID_TYPE\n");
    else if (errorCode == 5)
      printf("EC_MEMORY_ERROR\n");
    else if (errorCode == 7)
      printf("EC_INVALID_PARAM\n");
    else if (errorCode == 8)
      printf("EC_UNSUPPORTED\n");
    else
      printf("POOP ERROR\n");
    return 0;
  }
}
} // namespace NVFlex
}   // namespace ns_NVFlex_LoadDebris

// @f4 0x140260a70  VC/fstream:950
extern "C" int std_basic_filebuf_char_std_char_traits_char_Init_Stinit;

namespace std {

template <class T>
struct char_traits {
    typedef T char_type;
    typedef int int_type;
    typedef int state_type;
};

class ios_base {
public:
    virtual ~ios_base();
};

template <class C, class T>
class basic_ios : public ios_base {
protected:
    __declspec(dllimport) basic_ios();

public:
    __declspec(dllimport) void setstate(int state, bool reraise);
    virtual void _Add_vtordisp1();
    virtual void _Add_vtordisp2();
};

template <class C, class T>
class basic_streambuf {
public:
    virtual ~basic_streambuf();

protected:
    __declspec(dllimport) basic_streambuf();
    __declspec(dllimport) void _Init();

private:
    char _padding[0x60];
};

template <class C, class T>
class basic_filebuf : public basic_streambuf<C, T> {
public:
    basic_filebuf();
    virtual ~basic_filebuf();

    basic_filebuf *open(const char *filename, int mode, int prot);

private:
    char _Set_eback[8];
    char _Set_egptr[8];
    const void *_Pcvt;
    C _Mychar;
    bool _Wrotesome;
    char _align_state[2];
    int _State;
    bool _Closef;
    char _align_file[7];
    void *_Myfile;
};

template <class C, class T>
class basic_ostream : virtual public basic_ios<C, T> {
public:
    __declspec(dllimport) basic_ostream(basic_streambuf<C, T> *buffer, bool noskipws);
};

template <class C, class T>
class basic_ofstream : public basic_ostream<C, T> {
public:
    basic_ofstream(const char *filename, int mode, int prot);
    virtual ~basic_ofstream();
    virtual void _Add_vtordisp1();
    virtual void _Add_vtordisp2();

private:
    basic_filebuf<C, T> _Filebuffer;
};

template <class C, class T>
basic_filebuf<C, T>::basic_filebuf() : basic_streambuf<C, T>()
{
    this->_Closef = false;
    this->_Wrotesome = false;
    this->_Init();
    this->_Myfile = 0;
    this->_State = std_basic_filebuf_char_std_char_traits_char_Init_Stinit;
    this->_Pcvt = 0;
}

// src: PC_PDB_2019 0x140260a70
template <class C, class T>
basic_ofstream<C, T>::basic_ofstream(const char *filename, int mode, int prot)
    : basic_ostream<C, T>(&this->_Filebuffer, false)
{
    if (this->_Filebuffer.open(filename, mode | 2, prot) == 0)
        this->setstate(2, false);
}

}  // namespace std

template std::basic_ofstream<char, std::char_traits<char> >::basic_ofstream(
    const char *, int, int);
