#include "shared/bnet_callback.h"
#include "shared/bnet_ugc_info.h"
#include "shared/bs_operator_new.h"
#include "shared/bs_platform_requests.h"

// The original was built with precompiled headers: only then the compiler calls std::_Container_base0::_Orphan_all in the DLL.
#pragma hdrstop("engine_headers.pch")

namespace bnet {
class UgcContent;

Platform GetCurrentPlatform();

namespace VCCS {
namespace Fulfillment {
enum EntitlementId : unsigned __int64;
}
}

namespace Ugc {
typedef Callback<UniquePtr<_impl::FixedVector<UgcContent, 25, true, _impl::StdAllocator<UgcContent> > >, HttpResponseInfo> ContentListCallback;    // name guessed

AsyncOperationProxy ListContentByVccsEntitlementIds(const ArrayView<VCCS::Fulfillment::EntitlementId>& arEntitlementIds, const UgcBrowseInfo& arBrowseInfo,
    const ContentListCallback& arCallback);
}
}

namespace BSPlatform {
class BSCreation;

class BSSearchParams
{
public:
    enum SearchOrder : int
    {
        BNET_UNORDERED = 0,
    };

    BSSearchParams() : iPage(1), iCount(DEFAULT_NUM_RESULTS), eSearchOrder(BNET_UNORDERED) {}

    int QPage() const { return iPage; }
    int QCount() const { return iCount; }
    SearchOrder QSearchOrder() const { return eSearchOrder; }

private:
    static const int DEFAULT_NUM_RESULTS = 500;

    int iPage;                        // 0x00
    int iCount;                       // 0x04
    SearchOrder eSearchOrder;         // 0x08
    BSString sSearchText;             // 0x10
    BSString sSearchAuthor;           // 0x20
    BSTArray<BSString> Categories;    // 0x30
};

bnet::UgcType::Sort GetBDKSortType(BSSearchParams::SearchOrder aeOrder);
bnet::UgcType::Order GetBDKSortOrder(BSSearchParams::SearchOrder aeOrder);
const char* GetProductName();

class BSCreationClubManager
{
public:
    typedef std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation>&)> CreationsListFunction;    // name guessed

    unsigned __int64 GetCreationsListFromVccsEntitlementsAsync(const BSTArray<unsigned int>& arEntitlementIdList, CreationsListFunction aCallback);

private:
    bool IsPlatformInitialized() const { return pParent && pParent->IsInitialized(); }
    void OnGetCreationsListFromVccsEntitlements(unsigned __int64 aOperationId, bnet::Ugc::ContentListCallback::Data&& aupResult,
        bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

    BSBethesdaPlatform* pParent;              // 0x00
    BSBNetAccountManager* pAccountManager;    // 0x08
    BSTArray<BSString> CachedCategories;      // 0x10
};
}

// Asks the server for the creations that belong to the entitlements in arEntitlementIdList; aCallback gets them.
// Returns the number of the request, or -1.
// src: PC_PDB_2019 0x1425c6a00
unsigned __int64 BSPlatform::BSCreationClubManager::GetCreationsListFromVccsEntitlementsAsync(
    const BSTArray<unsigned int>& arEntitlementIdList, CreationsListFunction aCallback)
{
    typedef bnet::VCCS::Fulfillment::EntitlementId EntitlementId;
    typedef bnet::CallbackBind<bnet::Ugc::ContentListCallback, BSCreationClubManager> Callback;

    unsigned __int64 uirequestId = static_cast<unsigned __int64>(-1);
    if (IsPlatformInitialized() && arEntitlementIdList.QSize() > 0)
    {
        BSSearchParams searchParams;
        bnet::UgcBrowseInfo browseInfo(GetBDKSortType(searchParams.QSearchOrder()), GetBDKSortOrder(searchParams.QSearchOrder()),
            searchParams.QPage(), searchParams.QCount());
        browseInfo.SetPlatform(bnet::GetCurrentPlatform());
        browseInfo.SetProduct(GetProductName());
        browseInfo.SetCreationClubContent(true);

        BSTArray<EntitlementId> entitlementIdList(arEntitlementIdList.QSize());
        for (unsigned int uientitlementId : arEntitlementIdList)
            entitlementIdList.Add(static_cast<EntitlementId>(uientitlementId));

        bnet::ArrayView<EntitlementId> entitlementIdListView(&entitlementIdList.GetFirst(), entitlementIdList.QSize());
        bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::ListContentByVccsEntitlementIds(
            entitlementIdListView, browseInfo, Callback(*this, &BSCreationClubManager::OnGetCreationsListFromVccsEntitlements));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != static_cast<unsigned __int64>(-1))
        {
            pParent->AddRequest(uirequestId, new BSAsyncRequest<CreationsListFunction>(std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::ListContentByVccsEntitlementIds");
        }
    }
    return uirequestId;
}
