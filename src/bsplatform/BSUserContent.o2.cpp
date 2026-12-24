// Functions of bsplatform/BSUserContent in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include <vector>
#include "BSTArray.h"

// @f4 0x14256d800
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSUserContent_AddRequiredDLC {
// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope
{
	FunctorScope(A* apAllocator) : functor(apAllocator) {}
	~FunctorScope() { functor.allocator = 0; }
	BSTArrayAllocatorFunctor<A> functor;
};

#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform
{
	class BSUserContent
	{
	public:
		enum DLC																// src: PDB 1.10.155
		{
			UGC_DLC_NONE = 0,
			UGC_AUTOMATRON = 1,
			UGC_WASTELAND_WORKSHOP = 2,
			UGC_FAR_HARBOR = 3,
			UGC_CONTRAPTIONS = 4,
			UGC_VAULT_TEC = 5,
			UGC_NUKA_WORLD = 6
		};

		void AddRequiredDLC(DLC aRequiredDLC);

		unsigned char m_unknown[0x128];											// 0x000: title, description, author and image data
		BSTArray<DLC, BSTArrayHeapAllocator> RequiredDLC;						// 0x128
	};
}

// src: PDB 1.10.155 (BSTArrayIterator<DLC>): a cursor over the array's block
template <class T>
class BSTArrayIterator
{
public:
	bool operator!=(const BSTArrayIterator<T>& aRhs) const { return pCurrent != aRhs.pCurrent; }
	BSTArrayIterator<T>& operator++() { ++pCurrent; return *this; }
	T& operator*() const { return *pCurrent; }

	T* pCurrent;
};

typedef BSPlatform::BSUserContent::DLC DLC;
typedef BSTArray<DLC, BSTArrayHeapAllocator> DLCArray;
typedef BSTArrayIterator<DLC> DLCIterator;

// src: PDB 1.10.155: BSTArray<DLC, BSTArrayHeapAllocator>::begin and ::end, out of line in the game
DLCIterator* BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager(DLCArray& aArray, DLCIterator& aResult);
DLCIterator* BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager(DLCArray& aArray, DLCIterator& aResult);

// src: PC_PDB_2019 0x14256d800
void BSPlatform::BSUserContent::AddRequiredDLC(DLC aRequiredDLC)
{
	if (aRequiredDLC == UGC_DLC_NONE)
		return;

	DLCArray& dlcs = RequiredDLC;

	DLCIterator it;
	DLCIterator last;
	BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager(dlcs, it);

	bool more = it.pCurrent != BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager(dlcs, last)->pCurrent;
	DLC* pCurrent = it.pCurrent;
	while (more)
	{
		if (*pCurrent == aRequiredDLC)
			return;

		++pCurrent;
		more = pCurrent != BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager(dlcs, last)->pCurrent;
	}

	// the allocator callback the array's growth path hands to AddUninitialized
	uint32_t index;
	{
		FunctorScope<BSTArrayHeapAllocator> scope(&dlcs);
		index = dlcs.AddUninitialized(scope.functor, dlcs.capacity, sizeof(DLC));
	}
	if (index != (uint32_t)-1)
	{
		DLC* pItem = static_cast<DLC*>(dlcs.data) + index;
		if (pItem)
			*pItem = aRequiredDLC;
	}
}
}   // namespace ns_BSPlatform_BSUserContent_AddRequiredDLC
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256daf0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSUserContent_SetContent {
#define BSTARRAY_SPECIAL_MEMBERS

extern const char string_2[];
class DynamicMemoryManagementPol;
template<class Char, int Max, class Policy> class BSStringT {
public:
    Char* pString;
    unsigned short sLen, sMaxLen;
    bool Set(const Char* apString, size_t auiMaxLen = 0);
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT(const Char* text) : pString(0), sLen(0), sMaxLen(0) { Set(text); }
    ~BSStringT() { if (pString) delete[] pString; }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace bnet {
enum Platform : int;
template<int N> class FixedString {
public:
    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];
    const char* c_str() const {
        return m_dynamicBuffer.capacity() ? m_dynamicBuffer.data() : m_buffer;
    }
};

template<class T, int N> class FixedVector {
public:
    std::vector<T> m_dynamicBuffer;
    size_t m_length;
    T m_buffer[N];
    const T* cbegin() const {
        return m_dynamicBuffer.empty() ? m_buffer : m_dynamicBuffer.data();
    }
};

class MediaImageFile {
public:
    FixedString<300> m_url;
    int m_format;
    uint64_t m_fileSize;
    int m_size;
    size_t m_width, m_height;
};
class MediaImage {
public:
    FixedString<70> m_name;
    FixedVector<MediaImageFile, 3> m_files;
};
class MediaLink {
public:
    FixedString<70> m_name;
    int m_linkType;
    FixedString<300> m_url;
};
class UgcReleaseNote {
public:
    FixedString<10> m_id;
    int m_version;
    FixedString<32> m_versionName;
    FixedString<512> m_description;
    Platform m_platform;
    FixedString<33> m_published, m_updated;
};
class UgcContent {
public:
    FixedString<10> m_contentId;
    FixedString<128> m_name;
    FixedString<512> m_description;
    FixedString<128> m_product;
    FixedString<33> m_published, m_updated;
    FixedVector<FixedString<64>, 40> m_categories;
    FixedVector<FixedString<10>, 16> m_requiredMods;
    FixedVector<FixedString<128>, 16> m_requiredDlc;
    FixedString<50> m_language;
    FixedVector<Platform, 10> m_platforms;
    int m_entitlementId;
    FixedString<40> m_authorId;
    FixedString<64> m_username;
    int m_projectId, m_branchId, m_version;
    uint64_t m_fileSize;
    FixedString<256> m_urlPreview;
    uint64_t m_previewSize;
    int m_viewCount, m_followerCount, m_likeCount;
    float m_rating;
    int m_ratingCount;
    bool m_isPublished, m_isSubscribed, m_isPublic, m_canBeMarkedPublic;
    FixedString<33> m_canBeMarkedPublicDate;
    bool m_isWip;
    int m_downloadCount, m_weekDownloadCount;
    bool m_isBrief;
    FixedVector<MediaImage, 10> m_mediaImages;
    FixedVector<MediaLink, 10> m_mediaLinks;
    FixedVector<UgcReleaseNote, 10> m_releaseNotes;
};
}

// These end calls take distinct vectors. The image and mod loops advance by their own element sizes.
extern const bnet::MediaImage* bnet_impl_FixedVector_cend_BSUserContent_4(const bnet::FixedVector<bnet::MediaImage, 10>*);
extern const bnet::FixedString<64>* bnet_impl_FixedVector_cend_BSUserContent_2(const bnet::FixedVector<bnet::FixedString<64>, 40>*);
extern const bnet::FixedString<10>* bnet_impl_FixedVector_cend_BSUserContent(const bnet::FixedVector<bnet::FixedString<10>, 16>*);
extern const bnet::FixedString<128>* bnet_impl_FixedVector_cend_BSUserContent_3(const bnet::FixedVector<bnet::FixedString<128>, 16>*);
extern const bnet::Platform* bnet_impl_FixedVector_cend_BSUserContent_6(const bnet::FixedVector<bnet::Platform, 10>*);
extern const bnet::UgcReleaseNote* bnet_impl_FixedVector_cend_BSUserContent_5(const bnet::FixedVector<bnet::UgcReleaseNote, 10>*);
// The call passes an image and two selectors and reads the URL and file size from its result.
extern const bnet::MediaImageFile* bnet_MediaImage_FindFile(const bnet::MediaImage*, int, int);

template<class T> static inline void Reserve(BSTArray<T, BSTArrayHeapAllocator>& array, unsigned count) {
    array.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array), array.capacity, count, sizeof(T));
}

template<class T> static inline unsigned AppendSlot(BSTArray<T, BSTArrayHeapAllocator>& array) {
    return array.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array), array.capacity, sizeof(T));
}

static inline void AppendString(BSTArray<BSString, BSTArrayHeapAllocator>& array, const char* text) {
    unsigned index = AppendSlot(array);
    if (index != UINT32_MAX) {
        BSString* item = static_cast<BSString*>(array.data) + index;
        new (item) BSString(text);
    }
}

template<class T> static inline unsigned AppendValue(BSTArray<T, BSTArrayHeapAllocator>& array, T value) {
    unsigned index = AppendSlot(array);
    if (index != UINT32_MAX) {
        T* items = static_cast<T*>(array.data);
        new (items + index) T(value);
    }
    return index;
}

namespace BSPlatform {
enum BNetPlatform : int;
BNetPlatform GetBNetPlatform(bnet::Platform aPlatform);

class BNetImage {
public:
    BSString sImageURL;
    uint64_t uiImageSize;
    BNetImage(const char* url, uint64_t size) : sImageURL(url), uiImageSize(size) {}
};
class BSUserContent {
public:
    enum DLC : int;
    class ReleaseNote {
    public:
        BSString sDescription, sVersionName, sPublished, sUpdated, sId;
        int iVersion;
        ReleaseNote() {
            sDescription.Set(string_2);
            sVersionName.Set(string_2);
            sPublished.Set(string_2);
            sUpdated.Set(string_2);
            sId.Set(string_2);
            iVersion = 0;
        }
    };
    bool bIsBrief;
    BSString sTitle, sDescription, sAuthorName, sAuthorId, sContentId;
    int iContentId, iEntitlementId;
    bool bIsPublished, bIsPublic, bIsWIP;
    BSString sLastUpdated;
    int iProjectId, iBranchId, iVersion;
    uint64_t uiFileSize;
    float fRating;
    int iRatingCount, iViewCount, iLikeCount, iFollowerCount, iTotalDownloadCount, iWeekDownloadCount;
    BNetImage PreviewImage;
    BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
    BSTArray<BNetPlatform, BSTArrayHeapAllocator> Platforms;
    BSTArray<BSString, BSTArrayHeapAllocator> Categories, RequiredMods;
    BSTArray<DLC, BSTArrayHeapAllocator> RequiredDLC;
    BSTArray<ReleaseNote, BSTArrayHeapAllocator> ReleaseNotes;

    void Clear();
    void SetContent(const bnet::UgcContent& arContent);
private:
    DLC ConvertDLC(const char* apDLC) const;
};

extern unsigned BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_Add_BSUserContent(BSTArray<BNetImage, BSTArrayHeapAllocator>* self, BNetImage&& amValue);
extern void BSTArray_ConstructItems_u_int_u_int_BSPlatform_BSUserContent_ReleaseNote(BSTArray<BSUserContent::ReleaseNote, BSTArrayHeapAllocator>* self,
                          unsigned aiStartIndex, unsigned aiCount, const BSUserContent::ReleaseNote& aP0);

// src: PC_PDB_2019 0x14256daf0
void BSUserContent::SetContent(const bnet::UgcContent& arContent) {
    Clear();
    bIsBrief = arContent.m_isBrief;
    sTitle.Set(arContent.m_name.c_str());
    sDescription.Set(arContent.m_description.c_str());
    sAuthorName.Set(arContent.m_username.c_str());
    sAuthorId.Set(arContent.m_authorId.c_str());
    sContentId.Set(arContent.m_contentId.c_str());
    iContentId = int(_strtoi64(sContentId.pString ? sContentId.pString : string_2, 0, 10));
    iEntitlementId = arContent.m_entitlementId;
    bIsPublished = arContent.m_isPublished;
    bIsPublic = arContent.m_isPublic;
    bIsWIP = arContent.m_isWip;
    sLastUpdated.Set(arContent.m_updated.c_str());
    iProjectId = arContent.m_projectId;
    iBranchId = arContent.m_branchId;
    iVersion = arContent.m_version;
    uiFileSize = arContent.m_fileSize;
    const float rating = arContent.m_rating;
    fRating = rating;
    iRatingCount = arContent.m_ratingCount;
    iViewCount = arContent.m_viewCount;
    iLikeCount = arContent.m_likeCount;
    iFollowerCount = arContent.m_followerCount;
    iTotalDownloadCount = arContent.m_downloadCount;
    iWeekDownloadCount = arContent.m_weekDownloadCount;
    if (arContent.m_urlPreview.m_length) {
        PreviewImage.sImageURL.Set(arContent.m_urlPreview.c_str());
        PreviewImage.uiImageSize = arContent.m_previewSize;
    }
    if (!arContent.m_isBrief) {
        const auto& images = arContent.m_mediaImages;
        Reserve(DetailedImages, unsigned(images.m_length));
        for (auto image = images.cbegin(); image != bnet_impl_FixedVector_cend_BSUserContent_4(&images); ++image) {
            if (strcmp(image->m_name.c_str(), "preview") == 0)
                continue;
            const auto* file = bnet_MediaImage_FindFile(image, 0, 1);
            if (file) {
                const uint64_t size = file->m_fileSize;
                BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_Add_BSUserContent(&DetailedImages, BNetImage(file->m_url.c_str(), size));
            }
        }
    }

    const auto& categories = arContent.m_categories;
    for (auto category = categories.cbegin(); category != bnet_impl_FixedVector_cend_BSUserContent_2(&categories); ++category)
        AppendString(Categories, category->c_str());

    const auto& platforms = arContent.m_platforms;
    for (auto platform = platforms.cbegin(); platform != bnet_impl_FixedVector_cend_BSUserContent_6(&platforms); ++platform) {
        BNetPlatform converted = GetBNetPlatform(*platform);
        const auto& platformArray = Platforms;
        unsigned index = AppendSlot(Platforms);
        BNetPlatform* items = static_cast<BNetPlatform*>(platformArray.data);
        new (items + index) BNetPlatform(converted);
    }

    const auto& mods = arContent.m_requiredMods;
    for (auto mod = mods.cbegin(); mod != bnet_impl_FixedVector_cend_BSUserContent(&mods); ++mod)
        AppendString(RequiredMods, mod->c_str());

    const auto& requirements = arContent.m_requiredDlc;
    for (auto item = requirements.cbegin(); item != bnet_impl_FixedVector_cend_BSUserContent_3(&requirements); ++item) {
        DLC dlc = ConvertDLC(item->c_str());
        if (dlc)
            AppendValue(RequiredDLC, dlc);
    }

    if (!arContent.m_isBrief) {
        const auto& notes = arContent.m_releaseNotes;
        Reserve(ReleaseNotes, unsigned(notes.m_length));
        for (auto note = notes.cbegin(); note != bnet_impl_FixedVector_cend_BSUserContent_5(&notes); ++note) {
            ReleaseNote releaseNote;
            releaseNote.sDescription.Set(note->m_description.c_str());
            releaseNote.sVersionName.Set(note->m_versionName.c_str());
            releaseNote.sPublished.Set(note->m_published.c_str());
            releaseNote.sUpdated.Set(note->m_updated.c_str());
            releaseNote.sId.Set(note->m_id.c_str());
            releaseNote.iVersion = note->m_version;
            unsigned index = AppendSlot(ReleaseNotes);
            if (index != UINT32_MAX)
                BSTArray_ConstructItems_u_int_u_int_BSPlatform_BSUserContent_ReleaseNote(&ReleaseNotes, index, 1, releaseNote);
        }
    }
}
}
}   // namespace ns_BSPlatform_BSUserContent_SetContent
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256eef0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSCreation_SetCreation {
#define BSTARRAY_SPECIAL_MEMBERS

extern const char string_2[];
class DynamicMemoryManagementPol;
template <class Char, int Max, class Policy> class BSStringT {
public:
  Char *pString;
  unsigned short sLen, sMaxLen;
  int SPrintF(const Char *apFormat, ...);
  bool Set(const Char *apString, size_t auiMaxLen = 0);
  BSStringT(const Char *text) : pString(0), sLen(0), sMaxLen(0) { Set(text); }
  ~BSStringT() {
    if (pString)
      delete[] pString;
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace bnet {
enum Platform : int;
template <int N> class FixedString {
public:
  std::vector<char> m_dynamicBuffer;
  size_t m_length;
  char m_buffer[N];
  const char *c_str() const { return m_dynamicBuffer.capacity() ? m_dynamicBuffer.data() : m_buffer; }
};

template <class T, int N> class FixedVector {
public:
  std::vector<T> m_dynamicBuffer;
  size_t m_length;
  T m_buffer[N];
  const T *cbegin() const { return m_dynamicBuffer.empty() ? m_buffer : m_dynamicBuffer.data(); }
};

class MediaImageFile {
public:
  FixedString<300> m_url;
  int m_format;
  uint64_t m_fileSize;
  int m_size;
  size_t m_width, m_height;
};
class MediaImage {
public:
  FixedString<70> m_name;
  FixedVector<MediaImageFile, 3> m_files;
};
namespace VCCS {
class Price {
public:
  unsigned m_id;
  uint64_t m_amount, m_originalAmount;
  bool m_isOnSale;
};
} // namespace VCCS
class UgcContent {
public:
  FixedString<10> m_contentId;
  FixedString<128> m_name;
  FixedString<512> m_description;
  FixedString<128> m_product;
  FixedString<33> m_published, m_updated;
  FixedVector<FixedString<64>, 40> m_categories;
  FixedVector<FixedString<10>, 16> m_requiredMods;
  FixedVector<FixedString<128>, 16> m_requiredDlc;
  FixedString<50> m_language;
  FixedVector<Platform, 10> m_platforms;
  int m_entitlementId;
  FixedString<40> m_authorId;
  FixedString<64> m_username;
  int m_projectId, m_branchId, m_version;
  uint64_t m_fileSize;
  FixedString<256> m_urlPreview;
  uint64_t m_previewSize;
  int m_viewCount, m_followerCount, m_likeCount;
  float m_rating;
  int m_ratingCount;
  bool m_isPublished, m_isSubscribed, m_isPublic, m_canBeMarkedPublic;
  FixedString<33> m_canBeMarkedPublicDate;
  bool m_isWip;
  int m_downloadCount, m_weekDownloadCount;
  bool m_isBrief;
  FixedVector<MediaImage, 10> m_mediaImages;
  char linksNotesPlatforms[34608 - 21760];
  bool m_cc_isCreationClubContent;
  unsigned m_cc_catalogItemId;
  struct {
    void *data, *local;
    size_t capacity, length;
    char prices[14464];
  } m_priceList;
  bool m_isBundle;
  const VCCS::Price *GetPrice(const char *externalCurrencyId) const;
};
} // namespace bnet
// The shared end routine here receives the image vector. The loop advances by one image per step.
extern const bnet::MediaImage *bnet_impl_FixedVector_cend_BSUserContent_4(const bnet::FixedVector<bnet::MediaImage, 10> *);
// The category loop advances by one fixed string per step.
extern const bnet::FixedString<64> *bnet_impl_FixedVector_cend_BSUserContent_2(const bnet::FixedVector<bnet::FixedString<64>, 40> *);
// The call passes an image and two selectors and reads the URL and file size from its result.
extern const bnet::MediaImageFile *bnet_MediaImage_FindFile(const bnet::MediaImage *, int, int);

template <class T> static inline void Reserve(BSTArray<T, BSTArrayHeapAllocator> &array, unsigned count) {
  array.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array), array.capacity, count,
                     sizeof(T));
}

// The category array precedes the string argument.
extern unsigned BSTArray_Add_BSUserContent(BSTArray<BSString, BSTArrayHeapAllocator> *, const char *);
extern const char *BSPlatform_GetVirtualCurrencyId();
namespace BSPlatform {
enum BNetPlatform : int;
BNetPlatform GetBNetPlatform(bnet::Platform aPlatform);

class BNetImage {
public:
  BSString sImageURL;
  uint64_t uiImageSize;
  BNetImage(const char *url, uint64_t size) : sImageURL(url), uiImageSize(size) {}
};
// The array precedes the temporary image passed for insertion.
extern unsigned BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_Add_BSUserContent(BSTArray<BNetImage, BSTArrayHeapAllocator> *self, BNetImage &&amValue);
class BSCreation {
public:
  bool bIsBrief, bIsOwned, bIsBundle;
  BSString sTitle, sDescription, sAuthorName, sAuthorEmail;
  BNetImage PreviewImage;
  BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
  BNetPlatform Platform;
  BSTArray<BSString, BSTArrayHeapAllocator> Categories;
  BSString sContentId;
  int iContentId, iEntitlementId;
  BSString sCatalogItemId;
  bool bIsPublished, bIsPublic;
  BSString sLastUpdated;
  int iProjectId, iBranchId, iVersion;
  uint64_t uiFileSize;
  bool bOnSale;
  unsigned uiPriceId;
  uint64_t uiOriginalPrice, uiCurrentPrice;
  void Clear();
  void SetCreation(const bnet::UgcContent &arContent);
};
// src: PC_PDB_2019 0x14256eef0
void BSCreation::SetCreation(const bnet::UgcContent &arContent) {
  Clear();
  if (!arContent.m_cc_isCreationClubContent)
    return;
  bIsBrief = arContent.m_isBrief;
  bIsOwned = arContent.m_isSubscribed;
  bIsBundle = arContent.m_isBundle;
  sTitle.Set(arContent.m_name.c_str());
  sDescription.Set(arContent.m_description.c_str());
  sAuthorName.Set(arContent.m_username.c_str());
  sAuthorEmail.Set(string_2);
  if (arContent.m_urlPreview.m_length) {
    PreviewImage.sImageURL.Set(arContent.m_urlPreview.c_str());
    PreviewImage.uiImageSize = arContent.m_previewSize;
  }
  if (arContent.m_platforms.m_length > 0)
    Platform = GetBNetPlatform(arContent.m_platforms.cbegin()[0]);
  for (auto it = arContent.m_categories.cbegin(); it != bnet_impl_FixedVector_cend_BSUserContent_2(&arContent.m_categories); ++it)
    BSTArray_Add_BSUserContent(&Categories, it->c_str());
  const auto &catalogItemId = arContent.m_cc_catalogItemId;
  const auto &entitlementId = arContent.m_entitlementId;
  const char *id = arContent.m_contentId.c_str();
  if (id && *id) {
    sContentId.Set(id);
    iContentId = int(_strtoi64(id, 0, 10));
  } else {
    sContentId.Set(string_2);
    iContentId = 0;
  }
  iEntitlementId = entitlementId;
  sCatalogItemId.SPrintF("%d", static_cast<int>(catalogItemId));
  bIsPublished = arContent.m_isPublished;
  bIsPublic = arContent.m_isPublic;
  sLastUpdated.Set(arContent.m_updated.c_str());
  iProjectId = arContent.m_projectId;
  iBranchId = arContent.m_branchId;
  iVersion = arContent.m_version;
  uiFileSize = arContent.m_fileSize;
  if (arContent.m_priceList.length > 0) {
    const bnet::VCCS::Price *price = arContent.GetPrice(BSPlatform_GetVirtualCurrencyId());
    if (price) {
      bOnSale = price->m_isOnSale;
      uiPriceId = price->m_id;
      uiOriginalPrice = price->m_originalAmount;
      uiCurrentPrice = price->m_amount;
    }
  }
  if (!arContent.m_isBrief) {
    const auto &images = arContent.m_mediaImages;
    Reserve(DetailedImages, unsigned(images.m_length));
    for (auto it = images.cbegin(); it != bnet_impl_FixedVector_cend_BSUserContent_4(&images); ++it) {
      if (strcmp(it->m_name.c_str(), "preview") == 0)
        continue;
      const bnet::MediaImageFile *file = bnet_MediaImage_FindFile(it, 0, 1);
      if (file) {
        const uint64_t size = file->m_fileSize;
        BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_Add_BSUserContent(&DetailedImages, BNetImage(file->m_url.c_str(), size));
      }
    }
  }
}
} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSCreation_SetCreation
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256f970
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_CopyTo_BSUserContent {
#define BSTARRAY_SPECIAL_MEMBERS


class DynamicMemoryManagementPol
{
};

template <class T, int N, class Policy>
class BSStringT
{
public:
    bool Set(const char* apString, unsigned __int64 auiLength);

    BSStringT& operator=(const BSStringT& arOther)
    {
        Set(arOther.pString ? arOther.pString : "", 0);
        return *this;
    }

    char* pString;
    uint16_t usLength;
    uint16_t usMaxLength;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator() : pCurrent(0) {}

    const T* pCurrent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> BSTArray_begin_CreationClubMenu() const;
    BSTArrayConstIterator<T> end() const;
    bool SetSize(uint32_t auiSize);
    uint32_t Add(const T& arItem);

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    bool Reserve(uint32_t auiCount)
    {
        if (Allocator::capacity < auiCount)
            return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, auiCount, sizeof(T));
        return true;
    }

    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDestArray) const;
};

struct BSStringArrayIter {
    const BSString* p;
    BSStringArrayIter(const BSString* ptr) : p(ptr) {}
    bool operator!=(const BSStringArrayIter& o) const { return p != o.p; }
    BSStringArrayIter& operator++() { ++p; return *this; }
    const BSString& operator*() const { return *p; }
};

// src: PC_PDB_2019 0x14256f970
template <>
template <>
bool BSTArray<BSString, BSTArrayHeapAllocator>::CopyTo<BSString, BSTArrayHeapAllocator>(BSTArray<BSString, BSTArrayHeapAllocator>& arDestArray) const
{
    if (arDestArray.size >= size)
    {
        uint32_t index = 0;
        BSTArrayConstIterator<BSString> itObj = BSTArray_begin_CreationClubMenu();
        BSTArrayConstIterator<BSString> lastObj = end();
        for (BSStringArrayIter it(itObj.pCurrent), last(lastObj.pCurrent); it != last; ++it)
        {
            arDestArray[index++] = *it;
        }
        arDestArray.SetSize(size);
    }
    else
    {
        if (!arDestArray.Reserve(size))
            return false;

        uint32_t oldSize = arDestArray.size;
        uint32_t index = 0;
        BSTArrayConstIterator<BSString> itObj = BSTArray_begin_CreationClubMenu();
        BSTArrayConstIterator<BSString> lastObj = end();
        for (BSStringArrayIter it(itObj.pCurrent), last(lastObj.pCurrent); it != last; ++it)
        {
            if (index < oldSize)
            {
                arDestArray[index++] = *it;
            }
            else
            {
                arDestArray.Add(*it);
            }
        }
    }

    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSUserContent
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256fae0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_CopyTo_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator {
#define BSTARRAY_SPECIAL_MEMBERS


class DynamicMemoryManagementPol
{
};

template <class T, int N, class Policy>
class BSStringT
{
public:
    bool Set(const char* apString, unsigned __int64 auiLength);

    BSStringT& operator=(const BSStringT& arOther)
    {
        Set(arOther.pString ? arOther.pString : "", 0);
        return *this;
    }

    char* pString;
    uint16_t usLength;
    uint16_t usMaxLength;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform
{
class BNetImage
{
public:
    BSString kURL;
    uint64_t unk10;
};
}

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator() : pCurrent(0) {}

    const T* pCurrent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_begin() const;
    BSTArrayConstIterator<T> end() const;
    bool SetSize(uint32_t auiSize);
    uint32_t Add(const T& arItem);

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    bool Reserve(uint32_t auiCount)
    {
        if (Allocator::capacity < auiCount)
            return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, auiCount, sizeof(T));
        return true;
    }

    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDestArray) const;
};

struct BNetImageArrayIter {
    const BSPlatform::BNetImage* p;
    BNetImageArrayIter(const BSPlatform::BNetImage* ptr) : p(ptr) {}
    bool operator!=(const BNetImageArrayIter& o) const { return p != o.p; }
    BNetImageArrayIter& operator++() { ++p; return *this; }
    const BSPlatform::BNetImage& operator*() const { return *p; }
};

// src: PC_PDB_2019 0x14256fae0
template <>
template <>
bool BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BNetImage, BSTArrayHeapAllocator>(BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>& arDestArray) const
{
    if (arDestArray.size >= size)
    {
        uint32_t index = 0;
        BSTArrayConstIterator<BSPlatform::BNetImage> itObj = BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_begin();
        BSTArrayConstIterator<BSPlatform::BNetImage> lastObj = end();
        for (BNetImageArrayIter it(itObj.pCurrent), last(lastObj.pCurrent); it != last; ++it)
        {
            arDestArray[index++] = *it;
        }
        arDestArray.SetSize(size);
    }
    else
    {
        if (!arDestArray.Reserve(size))
            return false;

        uint32_t oldSize = arDestArray.size;
        uint32_t index = 0;
        BSTArrayConstIterator<BSPlatform::BNetImage> itObj = BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_begin();
        BSTArrayConstIterator<BSPlatform::BNetImage> lastObj = end();
        for (BNetImageArrayIter it(itObj.pCurrent), last(lastObj.pCurrent); it != last; ++it)
        {
            if (index < oldSize)
            {
                arDestArray[index++] = *it;
            }
            else
            {
                arDestArray.Add(*it);
            }
        }
    }

    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256fc90
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_CopyTo_BSUserContent_2 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform
{
    namespace BSUserContent
    {
        class ReleaseNote
        {
        public:
            ReleaseNote& operator=(const ReleaseNote& arOther);
            char pad00[0x58];
        };
    }
}

template <class T>
class BSTArrayConstIterator
{
public:
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayConstIterator() : pCurrent(0) {}
    const T* pCurrent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayConstIterator<T> const_iterator;

    const_iterator BSTArray_begin_MainMenu_ModManager_2() const;   // begin()
    const_iterator end() const;
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14256fc90
template <>
template <>
bool BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>(BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>& arDestArray) const
{
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        {
            const const_iterator& rBegin = BSTArray_begin_MainMenu_ModManager_2();
            const const_iterator& rEnd = end();
            for (const_iterator kIter = rBegin, kEnd = rEnd; kIter != kEnd; ++kIter)
                arDestArray[uiIndex++] = *kIter;
        }
        arDestArray.SetSize(size);
        return true;
    }

    const uint32_t uiCapacity = arDestArray.capacity;
    if (uiCapacity < size)
    {
        const bool bAllocated = arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPlatform::BSUserContent::ReleaseNote));
        if (!bAllocated)
            return bAllocated;
    }

    const uint32_t uiDestSize = arDestArray.size;
    uint32_t uiIndex = 0;
    {
        const const_iterator& rBegin = BSTArray_begin_MainMenu_ModManager_2();
        const const_iterator& rEnd = end();
        for (const_iterator kIter = rBegin, kEnd = rEnd; kIter != kEnd; ++kIter)
        {
            if (uiIndex < uiDestSize)
                arDestArray[uiIndex++] = *kIter;
            else
                arDestArray.Add(*kIter);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSUserContent_2
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256fde0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_CopyTo_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform {
    enum BNetPlatform {
        kNone = 0
    };
}

struct BNetPlatformConstIter {
    const BSPlatform::BNetPlatform* p;
    BNetPlatformConstIter() : p(0) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BNetPlatformConstIter BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_MainMenu_ModManager() const;
    BNetPlatformConstIter BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_MainMenu_ModManager() const;
    bool BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_SetSize(uint32_t newSize);

    BNetPlatformConstIter begin() const { return BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_MainMenu_ModManager(); }
    BNetPlatformConstIter end() const { return BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_MainMenu_ModManager(); }

    T& operator[](uint32_t index)
    {
        return static_cast<T*>(Allocator::data)[index];
    }

    bool Reserve(uint32_t count)
    {
        if (Allocator::capacity < count)
        {
            return BSTArrayBase::SetAllocSize(
                BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, count, sizeof(T));
        }
        return true;
    }

    void PushBack(const T& item)
    {
        uint32_t idx = BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu)
        {
            new (&(*this)[idx]) T(item);
        }
    }

    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDestArray) const;
};

// src: PC_PDB_2019 0x14256fde0
template <>
template <>
bool BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>(
    BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>& arDestArray) const
{
    struct Iter {
        const BSPlatform::BNetPlatform* p;
        Iter(const BSPlatform::BNetPlatform* ptr) : p(ptr) {}
        bool operator!=(const Iter& o) const { return p != o.p; }
        Iter& operator++() { ++p; return *this; }
        const BSPlatform::BNetPlatform& operator*() const { return *p; }
    };

    if (arDestArray.size >= size)
    {
        uint32_t index = 0;
        BNetPlatformConstIter itObj = begin();
        BNetPlatformConstIter lastObj = end();
        for (Iter it(itObj.p), last(lastObj.p); it != last; ++it)
        {
            arDestArray[index] = *it;
            ++index;
        }
        arDestArray.BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_SetSize(size);
    }
    else
    {
        if (!arDestArray.Reserve(size))
            return false;

        uint32_t oldSize = arDestArray.size;
        uint32_t index = 0;
        BNetPlatformConstIter itObj = begin();
        BNetPlatformConstIter lastObj = end();
        for (Iter it(itObj.p), last(lastObj.p); it != last; ++it)
        {
            if (index < oldSize)
            {
                arDestArray[index] = *it;
                ++index;
            }
            else
            {
                arDestArray.PushBack(*it);
            }
        }
    }

    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256ff60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_CopyTo_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform {
    namespace BSUserContent {
        enum DLC {
            kDLCNone = 0
        };
    }
}

struct BNetPlatformConstIter {
    const BSPlatform::BSUserContent::DLC* p;
    BNetPlatformConstIter() : p(0) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BNetPlatformConstIter BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager_2() const;
    BNetPlatformConstIter BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager_2() const;
    bool BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_SetSize(uint32_t newSize);

    BNetPlatformConstIter begin() const { return BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager_2(); }
    BNetPlatformConstIter end() const { return BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager_2(); }

    T& operator[](uint32_t index)
    {
        return static_cast<T*>(Allocator::data)[index];
    }

    bool Reserve(uint32_t count)
    {
        if (Allocator::capacity < count)
        {
            return BSTArrayBase::SetAllocSize(
                BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, count, sizeof(T));
        }
        return true;
    }

    void PushBack(const T& item)
    {
        uint32_t idx = BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu)
        {
            new (&(*this)[idx]) T(item);
        }
    }

    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDestArray) const;
};

// src: PC_PDB_2019 0x14256ff60
template <>
template <>
bool BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>(
    BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>& arDestArray) const
{
    struct Iter {
        const BSPlatform::BSUserContent::DLC* p;
        Iter(const BSPlatform::BSUserContent::DLC* ptr) : p(ptr) {}
        bool operator!=(const Iter& o) const { return p != o.p; }
        Iter& operator++() { ++p; return *this; }
        const BSPlatform::BSUserContent::DLC& operator*() const { return *p; }
    };

    if (arDestArray.size >= size)
    {
        uint32_t index = 0;
        BNetPlatformConstIter itObj = begin();
        BNetPlatformConstIter lastObj = end();
        for (Iter it(itObj.p), last(lastObj.p); it != last; ++it)
        {
            arDestArray[index] = *it;
            ++index;
        }
        arDestArray.BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_SetSize(size);
    }
    else
    {
        if (!arDestArray.Reserve(size))
            return false;

        uint32_t oldSize = arDestArray.size;
        uint32_t index = 0;
        BNetPlatformConstIter itObj = begin();
        BNetPlatformConstIter lastObj = end();
        for (Iter it(itObj.p), last(lastObj.p); it != last; ++it)
        {
            if (index < oldSize)
            {
                arDestArray[index] = *it;
                ++index;
            }
            else
            {
                arDestArray.PushBack(*it);
            }
        }
    }

    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425712d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_RemoveAt_BSTArrayIterator_BSStringT_char_1_DynamicMemoryManagementPol {
#define BSTARRAY_SPECIAL_MEMBERS

class DynamicMemoryManagementPol;

template <class Char, int MaxLength, class Policy>
class BSStringT {
    Char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* position) : pCurrent(position) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}
    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* position) : BSTArrayConstIterator<T>(position) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere);
    unsigned GetIndex(BSTArrayIterator<T> aWhere) const {
        return static_cast<unsigned>(aWhere.pCurrent - static_cast<const T*>(data));
    }
    void Remove(unsigned index, unsigned count);
    BSTArrayIterator<T> end();
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

// src: PC_PDB_2019 0x1425712d0
template <>
BSTArrayIterator<String> BSTArray<String, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<String> aWhere)
{
    const unsigned index = GetIndex(aWhere);
    Remove(index, 1);
    if (size == 0)
        return end();
    return BSTArrayIterator<String>(static_cast<String*>(data) + index);
}
}   // namespace ns_BSTArray_RemoveAt_BSTArrayIterator_BSStringT_char_1_DynamicMemoryManagementPol
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
