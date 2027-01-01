#define _VARIADIC_MAX 10
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "f4_common.h"
#include <chrono>
#include <functional>
#include <new>
#include "enums/bnet_LoggerSeverity.h"

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);

struct CreationString {
  char *pString;
  unsigned short sLen, sMaxLen;
  const char *c_str() const { return pString ? pString : ""; }
};

struct CategoryIterator {
  CreationString *pCurrent;
  ~CategoryIterator() {}
  CategoryIterator(const CategoryIterator &other) : pCurrent(other.pCurrent) {}
};
class Categories : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  // The category array uses the same one-pointer iterator return as the other
  // array instantiations.
  CategoryIterator BSTArray_begin_MainMenu_ModManager();
  CategoryIterator BSTArray_end_MainMenu_ModManager();
  __forceinline ~Categories() {
    if (data) {
      unsigned count = size;
      CreationString *s = static_cast<CreationString *>(data);
      if (count) {
        size_t left = count;
        do {
          char *text = s->pString;
          if (text) {
            MemoryManager::Instance().Deallocate(text, false);
            s->pString = 0;
          }
        } while (++s, --left);
      }
      Deallocate();
      size = 0;
    }
  }
};

// This build imports the container iterator invalidation routine.
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void *);
namespace bnet {
enum BNetError : __int64 {};
class HttpResponseInfo;
template <size_t N> struct EditString : std::_Container_base0 {
  char *first, *last, *end;
  size_t length;
  char buffer[N];
  __forceinline void clear() {
    length = 0;
    buffer[0] = 0;
    imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
    last = first;
  }
};
template <class T> class UniquePtr;
class UgcPagedContentListResult;
struct OptionalBool {
  bool value, present;
};
namespace _detail {
class UgcFilterInfo {
public:
  UgcFilterInfo();

protected:
  ~UgcFilterInfo();

public:
  void AddCategory(const char *);
  EditString<256> m_searchText;
  struct CategoryList {
    EditString<64> *first, *inlineBegin;
    size_t capacity, count;
    EditString<64> inlineCategories[40];
  } m_categories;
  EditString<128> m_contentName, m_franchise;
  EditString<10> m_platform;
  EditString<128> m_product;
  OptionalBool m_creationClubContent, m_creationClubStudioMods;
};
} // namespace _detail
struct AuthorStorage {
  char *_Myfirst, *_Mylast, *_Myend;
  __forceinline AuthorStorage() : _Myfirst(0), _Mylast(0), _Myend(0) {}
  __forceinline ~AuthorStorage() {
    if (_Myfirst) {
      imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
      bnet_impl_detail_ToValue_ctor_helper(_Myfirst);
      _Myfirst = 0;
      _Mylast = 0;
      _Myend = 0;
    }
  }
};
struct AuthorName {
  AuthorStorage m_dynamicBuffer;
  size_t m_length;
  char m_buffer[64];
  __forceinline AuthorName() { clear(); }
  __forceinline void clear() {
    m_length = 0;
    m_buffer[0] = 0;
    imp_Orphan_all_Container_base0_std_QEAAXXZ(&m_dynamicBuffer);
    m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
  }
};
struct BrowseParams : public _detail::UgcFilterInfo {
  AuthorName m_authorName;
  int m_sort, m_order, m_page, m_resultCount;
  __forceinline BrowseParams(int s, int o, int start, int count)
      : m_sort(s), m_order(o), m_page(start), m_resultCount(count) {}
};
} // namespace bnet
extern void bnet_impl_detail_FixedString_Append_10_uint64(void *, const char *, size_t);
extern void bnet_impl_detail_FixedString_Append_128_uint64(void *, const char *, size_t);
extern size_t bnet_impl_StringUtil_CodePointLength_char(const char *);
extern void *bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity, bnet_Logger_s_maxDetail;
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int, const char *, ...);
extern void bnet_impl_detail_FixedString_Append_char_256(void *, const char *);
extern void bnet_impl_detail_FixedString_Append_char_64(void *, const char *);
extern const char *BSPlatform_GetProductName();
extern int BSPlatform_GetBDKSortOrder(int);
extern int BSPlatform_GetBDKSortType(int);
extern int bnet_GetCurrentPlatform();
extern const char *bnet_PlatformEnumToString(int);

static __forceinline void assignPlatform(bnet::EditString<10> &dest,
                                         const char *platform) {
  dest.clear();
  if (!platform) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
      bnet_Logger_Log_bnet_BdkMemoryLogT(bnet::Warning, "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", "Appending FixedString with nullptr");
    return;
  }
  bnet_impl_detail_FixedString_Append_10_uint64(&dest, platform, bnet_impl_StringUtil_CodePointLength_char(platform));
}
static __forceinline void assignProduct(bnet::EditString<128> &dest,
                                        const char *currency) {
  dest.clear();
  if (!currency) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
      bnet_Logger_Log_bnet_BdkMemoryLogT(bnet::Warning, "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", "Appending FixedString with nullptr");
    return;
  }
  bnet_impl_detail_FixedString_Append_128_uint64(&dest, currency, bnet_impl_StringUtil_CodePointLength_char(currency));
}
struct SearchCallback;
namespace BSPlatform {
enum BNetResult {};
class BSUserContent;
typedef std::function<void(
    BNetResult, uint64_t,
    const BSTArray<BSUserContent, BSTArrayHeapAllocator> &)>
    Completion;
class BSSearchParams {
public:
  int iPage, iCount, eSearchOrder;
  CreationString sSearchText, sSearchAuthor;
};
class BSBNetAccountManager {
public:
  char accountData[16];
  void *upUser_m_ptr;
  void *GetService() const { return upUser_m_ptr; }
  bool IsLoggedIn(bool) const;
};
class BSBethesdaPlatform {
public:
  char initializationData[10];
  bool bInitialized, bEditor;
};
struct Operation;
extern void bnet_impl_Observer_Release(Operation *);
extern void bnet_AsyncOperationProxy_ctor(Operation *, const Operation *);
struct Operation {
  void *observer[3];
  uint64_t id;
  Operation(const Operation &o) { bnet_AsyncOperationProxy_ctor(this, &o); }
  ~Operation() { bnet_impl_Observer_Release(this); }
};
class BSAsyncRequestBase {
public:
  __forceinline static void *operator new(size_t bytes) {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
  virtual ~BSAsyncRequestBase();
  Operation operation;
  int64_t startTime;
  BSFixedString name;
  unsigned state;
  BSAsyncRequestBase(const Operation &op)
      : operation(op), startTime(0), state(0) {
    startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
};
template <class Callback> class BSAsyncRequest : public BSAsyncRequestBase {
public:
  Callback callback;
  BSAsyncRequest(const Operation &op, Callback &&fn)
      : BSAsyncRequestBase(op), callback(std::move(fn)) {}
};
class BSModsManager {
public:
  BSBethesdaPlatform *pParent;
  BSBNetAccountManager *pAccountManager;
  uint64_t SearchContentAsync(const BSSearchParams &, Completion);

private:
  friend struct ::SearchCallback;
  void OnSearchContent(uint64_t,
                       bnet::UniquePtr<bnet::UgcPagedContentListResult> &&,
                       bnet::BNetError, const bnet::HttpResponseInfo &);
};
} // namespace BSPlatform
using namespace BSPlatform;
extern void BSPlatform_BSSearchParams_GetCategories(const BSSearchParams *, Categories *);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(BSBethesdaPlatform *, uint64_t, BSAsyncRequestBase *);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t, const char *);
struct FixedMessage {
  size_t length;
  char text[0x208];
  FixedMessage() : length(0) { text[0] = 0; }
};
struct FixedDetail {
  size_t length;
  char text[0x200];
  FixedDetail() : length(0) { text[0] = 0; }
};
// The response and the function that frees it.
struct ResponseOwner {
  void *response;
  void (*release)(void *);
  ResponseOwner() : response(0), release(0) {}
  ~ResponseOwner() {
    if (release)
      release(response);
    response = 0;
  }
};
struct RootCallback {
  virtual ~RootCallback() {}
};
struct CallbackBase : RootCallback {
  uint64_t id;
  bool active;
  ResponseOwner owner;
  void *userData;
  int result, status;
  void *responseMetadata;
  FixedMessage message;
  FixedDetail detail;
  CallbackBase()
      : id(-1), active(false), owner(), userData(0), result(-1),
        status(-1) {}
  virtual ~CallbackBase() {}
};
struct SearchCallback : CallbackBase {
  BSModsManager *manager;
  void (BSModsManager::*onSearch)(
      uint64_t, bnet::UniquePtr<bnet::UgcPagedContentListResult> &&,
      bnet::BNetError, const bnet::HttpResponseInfo &);
  SearchCallback(BSModsManager *self) {
    manager = self;
    onSearch = &BSModsManager::OnSearchContent;
  }
};
extern Operation bnet_Ugc_Browse(void *, const bnet::BrowseParams &,
                               const SearchCallback &);

uint64_t BSModsManager::SearchContentAsync(const BSSearchParams &arSearchParams,
                                           Completion aCallback) {
  uint64_t uirequestId = uint64_t(-1);
  if (pParent && pParent->bInitialized && pAccountManager &&
      pAccountManager->IsLoggedIn(true)) {
    int limit = arSearchParams.iCount, offset = arSearchParams.iPage,
        searchOrder = arSearchParams.eSearchOrder;
    int order = BSPlatform_GetBDKSortOrder(searchOrder);
    int sort = BSPlatform_GetBDKSortType(searchOrder);
    bnet::BrowseParams browseInfo(sort, order, offset, limit);
    bnet::_detail::UgcFilterInfo &info = browseInfo;
    const auto &search = arSearchParams;
    const auto &authorString = search.sSearchAuthor;
    const char *text = search.sSearchText.pString;
    if (text && *text) {
      info.m_searchText.clear();
      bnet_impl_detail_FixedString_Append_char_256(&info.m_searchText, text);
    }

    const char *author = authorString.pString;
    if (author && *author) {
      browseInfo.m_authorName.clear();
      bnet_impl_detail_FixedString_Append_char_64(&browseInfo.m_authorName, author);
    }
    Categories categories;
    BSPlatform_BSSearchParams_GetCategories(&arSearchParams, &categories);
    {
      CategoryIterator it = categories.BSTArray_begin_MainMenu_ModManager();
      if (it.pCurrent != categories.BSTArray_end_MainMenu_ModManager().pCurrent) {
        CreationString *cursor = it.pCurrent;
        do {
          info.AddCategory(cursor->c_str());
          ++cursor;
        } while (cursor != categories.BSTArray_end_MainMenu_ModManager().pCurrent);
      }
    }
    if (!pParent->bEditor) {
      const char *platform = bnet_PlatformEnumToString(bnet_GetCurrentPlatform());
      assignPlatform(info.m_platform, platform);
    }
    const char *currency = BSPlatform_GetProductName();
    if (currency && *currency) {
      currency = BSPlatform_GetProductName();
      assignProduct(info.m_product, currency);
    }
    Operation asyncProxy = bnet_Ugc_Browse(pAccountManager->GetService(), browseInfo,
                                 SearchCallback(this));
    uirequestId = asyncProxy.id;
    if (uirequestId != uint64_t(-1)) {
      typedef BSAsyncRequest<Completion> Request;
      Request *request = new Request(asyncProxy, std::move(aCallback));
      BSPlatform_BSBethesdaPlatform_AddRequest(pParent, uirequestId, request);
      BSPlatform_BSBNetLogger_SubmitRequestForLogging(uirequestId, "bnet::Ugc::Browse");
    }
  }
  return uirequestId;
}
