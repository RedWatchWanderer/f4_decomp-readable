// Functions of bsplatform/BSUserContent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x14256cc50
namespace ns_BSPlatform_BSUserContent_ReleaseNote_SetReleaseNote {
// BSPlatform::BSUserContent::ReleaseNote::SetReleaseNote  // src: PDB 1.10.155

// A string in the platform's release-note record: dynamic storage is described
// by the first/end pointers, and short content lives in the inline buffer.
struct UgcString  // src: PDB 1.10.155
{
    char* m_first;        // dynamicBuffer._Myfirst
    char* m_last;         // dynamicBuffer end of used storage
    char* m_end;          // dynamicBuffer._Myend
    char* m_capacity;     // dynamicBuffer end of allocated storage
    char m_buffer[0x10];  // inline buffer
};

struct UgcReleaseNote  // src: PDB 1.10.155
{
    UgcString m_id;           // 0x000
    int m_version;            // 0x030
    char m_pad034[4];         // 0x034
    UgcString m_versionName;  // 0x038
    char m_pad068[0x10];      // 0x068
    UgcString m_description;  // 0x078
    char m_pad0a8[0x1f8];     // 0x0a8
    UgcString m_published;    // 0x2a0
    char m_pad2d0[0x18];      // 0x2d0
    UgcString m_updated;      // 0x2e8
};

struct ReleaseNoteString
{
    char* m_data;
    char m_inline[8];
};

struct ReleaseNote  // src: PDB 1.10.155
{
    ReleaseNoteString sDescription;  // 0x00
    ReleaseNoteString sVersionName;  // 0x10
    ReleaseNoteString sPublished;    // 0x20
    ReleaseNoteString sUpdated;      // 0x30
    ReleaseNoteString sId;           // 0x40
    int iVersion;                    // 0x50
};

void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* destination, const char* source, int count);
void BSPlatform_BSUserContent_ReleaseNote_Clear(ReleaseNote* note);

void BSPlatform_BSUserContent_ReleaseNote_SetReleaseNote(ReleaseNote* note, const UgcReleaseNote* releaseNote)
{
    BSPlatform_BSUserContent_ReleaseNote_Clear(note);

    const char* text = releaseNote->m_description.m_first;
    if (releaseNote->m_description.m_end == text)
        text = releaseNote->m_description.m_buffer;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&note->sDescription, text, 0);

    text = releaseNote->m_versionName.m_first;
    if (releaseNote->m_versionName.m_end == text)
        text = releaseNote->m_versionName.m_buffer;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&note->sVersionName, text, 0);

    text = releaseNote->m_published.m_first;
    if (releaseNote->m_published.m_end == text)
        text = releaseNote->m_published.m_buffer;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&note->sPublished, text, 0);

    text = releaseNote->m_updated.m_first;
    if (releaseNote->m_updated.m_end == text)
        text = releaseNote->m_updated.m_buffer;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&note->sUpdated, text, 0);

    text = releaseNote->m_id.m_first;
    if (releaseNote->m_id.m_end == text)
        text = releaseNote->m_id.m_buffer;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&note->sId, text, 0);

    note->iVersion = releaseNote->m_version;
}
}   // namespace ns_BSPlatform_BSUserContent_ReleaseNote_SetReleaseNote

// @f4 0x14256cd20
namespace ns_BSPlatform_BSUserContent_ReleaseNote_Clear {
uint64_t BSStringT_char_1_DynamicMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);

extern unsigned char string_2[];

uint64_t BSPlatform_BSUserContent_ReleaseNote_Clear(uint64_t arg1)
{
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arg1, reinterpret_cast<uintptr_t>(string_2), 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arg1 + 0x10, reinterpret_cast<uintptr_t>(string_2), 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arg1 + 0x20, reinterpret_cast<uintptr_t>(string_2), 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arg1 + 0x30, reinterpret_cast<uintptr_t>(string_2), 0);
    const uint64_t callResult5 = BSStringT_char_1_DynamicMemoryManagementPol_Set(arg1 + 0x40, reinterpret_cast<uintptr_t>(string_2), 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = 0;
    return callResult5;
}
}   // namespace ns_BSPlatform_BSUserContent_ReleaseNote_Clear

// @f4 0x14256cda0
namespace ns_BSPlatform_BSUserContent_ctor_void {
extern const char string_2[];
class DynamicMemoryManagementPol;
template<class T,int N,class P> class BSStringT {
    T* data; unsigned short size,capacity;
public:
    bool Set(const T*,size_t);
    BSStringT(const T* initial=string_2):data(0),size(0),capacity(0){ Set(initial,0); }
    ~BSStringT();
};
typedef BSStringT<char,-1,DynamicMemoryManagementPol> BSString;
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
struct ArrayStorage : BSTArrayHeapAllocator {
    ArrayStorage(){ BSTArrayHeapAllocator_ctor(this); } ~ArrayStorage(){ BSTArrayHeapAllocator_dtor(this); }
};
struct ArrayCount : BSTArrayBase {
    ArrayCount(){ BSTArrayBase_ctor(this); } ~ArrayCount(){ BSTArrayBase_dtor(this); }
};
template<class T> class BSTArray : ArrayStorage, ArrayCount { public: ~BSTArray(); };
namespace BSPlatform {
struct BNetImage { BSString url; union { unsigned long long dims; struct { unsigned width, height; }; }; BNetImage():url(string_2), dims(0) {} };
enum BNetPlatform : int;
class BSUserContent {
    bool bIsBrief;
    BSString sTitle,sDescription,sAuthorName,sAuthorId,sContentId;
    int iContentId,iEntitlementId; bool bIsPublished,bIsPublic,bIsWIP;
    BSString sLastUpdated;
    int iProjectId,iBranchId,iVersion; uint64_t uiFileSize; float fRating;
    int iRatingCount,iViewCount,iLikeCount,iFollowerCount,iTotalDownloadCount,iWeekDownloadCount;
    BNetImage PreviewImage;
    enum DLC : int; struct ReleaseNote;
    BSTArray<BNetImage> DetailedImages; BSTArray<BNetPlatform> Platforms;
    BSTArray<BSString> Categories,RequiredMods; BSTArray<DLC> RequiredDLC; BSTArray<ReleaseNote> ReleaseNotes;
public: BSUserContent();
};
// src: PC_PDB_2019 0x14256cda0
BSUserContent::BSUserContent():bIsBrief(false),iContentId(0),iEntitlementId(0),bIsPublished(false),bIsPublic(false),bIsWIP(false),iProjectId(-1),iBranchId(-1),iVersion(-1),uiFileSize(0),fRating(0),iRatingCount(0),iViewCount(0),iLikeCount(0),iFollowerCount(0),iTotalDownloadCount(0),iWeekDownloadCount(0),PreviewImage(),sTitle(string_2),sDescription(string_2),sAuthorName(string_2),sAuthorId(string_2),sContentId(string_2),sLastUpdated(string_2) {}
}
}   // namespace ns_BSPlatform_BSUserContent_ctor_void

// @f4 0x14256cfa0
namespace ns_BSPlatform_BSUserContent_ctor_bnet_UgcContent {
struct Content;
struct BSPlatform_BSUserContent_ctor_bnet_UgcContent;

extern const char string_2[];

bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, const char*, uint64_t);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSPlatform_BSUserContent_SetContent(BSPlatform_BSUserContent_ctor_bnet_UgcContent*, const Content&);

struct Text
{
    char* data;
    uint32_t sizeInfo;

    Text() : data(0), sizeInfo(0)
    {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(this, string_2, 0);
    }

    ~Text();
};

struct Detail
{
    char* data;
    uint32_t sizeInfo;
    uint8_t padc[0x4];
    void* value;

    Detail() : data(0), sizeInfo(0)
    {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(this, string_2, 0);
        value = 0;
    }

    ~Detail();
};

struct ContentStorage
{
    void* data;
    uint32_t capacity;

    ContentStorage()
    {
        BSTArrayHeapAllocator_ctor(this);
    }

    ~ContentStorage();
};

struct ContentCount
{
    uint32_t size;

    ContentCount()
    {
        BSTArrayBase_ctor(this);
    }
};

template <int kPart>
struct ContentList
{
    ContentStorage storage;
    ContentCount count;

    ContentList() : storage(), count()
    {
    }

    ~ContentList();
};

struct BSPlatform_BSUserContent_ctor_bnet_UgcContent
{
    bool ready;
    Text name;
    Text title;
    Text description;
    Text author;
    Text category;
    uint64_t flags;
    uint16_t version;
    uint8_t status;
    Text tag;
    int64_t identifier;
    int32_t index;
    void* first;
    void* second;
    void* third;
    void* fourth;
    uint32_t count;
    Detail detail;
    ContentList<0> files;
    ContentList<1> images;
    ContentList<2> links;
    ContentList<3> requirements;
    ContentList<4> entries;
    ContentList<5> records;

    BSPlatform_BSUserContent_ctor_bnet_UgcContent(const Content& content);
};

BSPlatform_BSUserContent_ctor_bnet_UgcContent::BSPlatform_BSUserContent_ctor_bnet_UgcContent(const Content& content)
    : ready(false),
      name(),
      title(),
      description(),
      author(),
      category(),
      flags(0),
      version(0),
      status(0),
      tag(),
      identifier(-1),
      index(-1),
      first(0),
      second(0),
      third(0),
      fourth(0),
      count(0),
      detail(),
      files(),
      images(),
      links(),
      requirements(),
      entries(),
      records()
{
    BSPlatform_BSUserContent_SetContent(this, content);
}
}   // namespace ns_BSPlatform_BSUserContent_ctor_bnet_UgcContent
