#include "shared/bnet_callback.h"
#include "shared/bnet_ugc_info.h"
#include "shared/bs_operator_new.h"
#include "shared/bs_platform_requests.h"

// The original was built with precompiled headers: only then the compiler calls std::_Container_base0::_Orphan_all in the DLL.
#pragma hdrstop("engine_headers.pch")

namespace bnet {
class UgcCreationResult;
class User;

namespace Ugc {
typedef Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> CreationCallback;    // name guessed

AsyncOperationProxy Create(const User& arUser, const UgcCreationInfo& arInfo, const CreationCallback& arCallback);
}
}

namespace BSPlatform {
enum BNetPlatform : int;

bnet::Platform GetBDKPlatform(BNetPlatform aePlatform);
const char* GetProductName();

struct BNetImage
{
    BSString sImageURL;              // 0x00
    unsigned __int64 uiImageSize;    // 0x10
};

class BSCreation
{
public:
    bool IsBundle() const { return bIsBundle; }
    const char* QTitle() const { return sTitle.QString(); }
    const char* QDescription() const { return sDescription.QString(); }
    const char* QAuthorEmail() const { return sAuthorEmail.QString(); }
    BNetPlatform QPlatform() const { return Platform; }
    void GetCategories(BSTArray<BSString>& arCategories) const;

private:
    bool bIsBrief;                         // 0x00
    bool bIsOwned;                         // 0x01
    bool bIsBundle;                        // 0x02
    BSString sTitle;                       // 0x08
    BSString sDescription;                 // 0x18
    BSString sAuthorName;                  // 0x28
    BSString sAuthorEmail;                 // 0x38
    BNetImage PreviewImage;                // 0x48
    BSTArray<BNetImage> DetailedImages;    // 0x60
    BNetPlatform Platform;                 // 0x78
    // more members follow: not used here
};

class BSBNetAccountManager
{
public:
    bool IsLoggedIn(bool abCheckExpiration) const;    // name of the parameter guessed
    const bnet::User& GetBNetUser() const { return *upUser; }

private:
    BSBethesdaPlatform* pParent;           // 0x00
    int iEntitlementsProductId;            // 0x08
    bnet::UniquePtr<bnet::User> upUser;    // 0x10
};

class BSCreationClubManager
{
public:
    unsigned __int64 CreateCreationAsync(const BSCreation& arCreation, std::function<void(BNetResult, unsigned __int64, const char*)> aCallback);

private:
    bool IsPlatformInitialized() const { return pParent && pParent->IsInitialized(); }
    bool IsLoggedIn() const { return IsPlatformInitialized() && pAccountManager && pAccountManager->IsLoggedIn(true); }
    void OnCreateCreation(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcCreationResult>&& aupResult, bnet::BNetError aeErrorCode,
        const bnet::HttpResponseInfo& arHttpResponseInfo);

    BSBethesdaPlatform* pParent;              // 0x00
    BSBNetAccountManager* pAccountManager;    // 0x08
    BSTArray<BSString> CachedCategories;      // 0x10
};
}

// Creates arCreation on the server for the user who is logged in; aCallback gets the id of the new content.
// Returns the number of the request, or -1.
// src: PC_PDB_2019 0x1425c7680
unsigned __int64 BSPlatform::BSCreationClubManager::CreateCreationAsync(
    const BSCreation& arCreation, std::function<void(BNetResult, unsigned __int64, const char*)> aCallback)
{
    typedef BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const char*)> > Request;
    typedef bnet::CallbackBind<bnet::Ugc::CreationCallback, BSCreationClubManager> Callback;

    unsigned __int64 uirequestId = static_cast<unsigned __int64>(-1);
    if (IsLoggedIn())
    {
        bnet::UgcCreationInfo ugcCreationInfo(arCreation.QTitle(), arCreation.QDescription(), GetBDKPlatform(arCreation.QPlatform()));
        ugcCreationInfo.SetProductName(GetProductName());
        ugcCreationInfo.SetCreationClubContent(true);
        ugcCreationInfo.SetCreationClubAuthorEmail(arCreation.QAuthorEmail());

        BSTArray<BSString> categories;
        arCreation.GetCategories(categories);
        for (BSTArrayIterator<BSString> it = categories.begin(); it != categories.end(); ++it)
            ugcCreationInfo.AddCategory(it->QString());
        ugcCreationInfo.SetIsBundle(arCreation.IsBundle());

        bnet::AsyncOperationProxy asyncProxy =
            bnet::Ugc::Create(pAccountManager->GetBNetUser(), ugcCreationInfo, Callback(*this, &BSCreationClubManager::OnCreateCreation));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != static_cast<unsigned __int64>(-1))
        {
            pParent->AddRequest(uirequestId, new Request(std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::Create");
        }
    }
    return uirequestId;
}
