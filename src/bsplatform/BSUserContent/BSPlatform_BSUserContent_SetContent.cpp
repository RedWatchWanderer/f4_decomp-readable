#include "shared/bnet_ugc_content.h"
#include "shared/bs_containers.h"

#include <stdlib.h>
#include <string.h>

namespace BSPlatform {
enum BNetPlatform : int;

BNetPlatform GetBNetPlatform(bnet::Platform aPlatform);

class BNetImage
{
public:
    BNetImage(const char* apURL, unsigned __int64 auiSize) : sImageURL(apURL), uiImageSize(auiSize) {}

    void SetURL(const char* apURL) { sImageURL = apURL; }
    void SetSize(unsigned __int64 auiSize) { uiImageSize = auiSize; }

private:
    BSString sImageURL;              // 0x00
    unsigned __int64 uiImageSize;    // 0x10
};

// A mod on the server as the game's menus show it.
class BSUserContent
{
public:
    enum DLC : int
    {
        UGC_DLC_NONE = 0,
    };

    class ReleaseNote
    {
    public:
        ReleaseNote(const bnet::UgcReleaseNote& arReleaseNote) { SetReleaseNote(arReleaseNote); }

        void SetReleaseNote(const bnet::UgcReleaseNote& arReleaseNote)
        {
            Clear();
            sDescription = arReleaseNote.GetDescription();
            sVersionName = arReleaseNote.GetVersionName();
            sPublished = arReleaseNote.GetPublished();
            sUpdated = arReleaseNote.GetUpdated();
            sId = arReleaseNote.GetId();
            iVersion = arReleaseNote.GetVersion();
        }
        void Clear()
        {
            sDescription = "";
            sVersionName = "";
            sPublished = "";
            sUpdated = "";
            sId = "";
            iVersion = 0;
        }

    private:
        BSString sDescription;    // 0x00
        BSString sVersionName;    // 0x10
        BSString sPublished;      // 0x20
        BSString sUpdated;        // 0x30
        BSString sId;             // 0x40
        int iVersion;             // 0x50
    };

    void SetContent(const bnet::UgcContent& arContent);
    void Clear();

private:
    DLC ConvertDLC(const char* apName) const;

    bool bIsBrief;                         // 0x000
    BSString sTitle;                       // 0x008
    BSString sDescription;                 // 0x018
    BSString sAuthorName;                  // 0x028
    BSString sAuthorId;                    // 0x038
    BSString sContentId;                   // 0x048
    int iContentId;                        // 0x058
    int iEntitlementId;                    // 0x05c
    bool bIsPublished;                     // 0x060
    bool bIsPublic;                        // 0x061
    bool bIsWIP;                           // 0x062
    BSString sLastUpdated;                 // 0x068
    int iProjectId;                        // 0x078
    int iBranchId;                         // 0x07c
    int iVersion;                          // 0x080
    unsigned __int64 uiFileSize;           // 0x088
    float fRating;                         // 0x090
    int iRatingCount;                      // 0x094
    int iViewCount;                        // 0x098
    int iLikeCount;                        // 0x09c
    int iFollowerCount;                    // 0x0a0
    int iTotalDownloadCount;               // 0x0a4
    int iWeekDownloadCount;                // 0x0a8
    BNetImage PreviewImage;                // 0x0b0
    BSTArray<BNetImage> DetailedImages;    // 0x0c8
    BSTArray<BNetPlatform> Platforms;      // 0x0e0
    BSTArray<BSString> Categories;         // 0x0f8
    BSTArray<BSString> RequiredMods;       // 0x110
    BSTArray<DLC> RequiredDLC;             // 0x128
    BSTArray<ReleaseNote> ReleaseNotes;    // 0x140
};
}

// Copies what the library knows about a mod; pictures and release notes only when arContent has all its data.
// src: PC_PDB_2019 0x14256daf0
void BSPlatform::BSUserContent::SetContent(const bnet::UgcContent& arContent)
{
    Clear();

    bIsBrief = arContent.IsBrief();
    sTitle = arContent.GetName();
    sDescription = arContent.GetDescription();
    sAuthorName = arContent.GetUsername();
    sAuthorId = arContent.GetAuthorId();
    sContentId = arContent.GetContentId();
    iContentId = static_cast<int>(_strtoi64(sContentId.QString(), nullptr, 10));
    iEntitlementId = arContent.GetEntitlementId();
    bIsPublished = arContent.IsPublished();
    bIsPublic = arContent.IsPublic();
    bIsWIP = arContent.IsWorkInProgress();
    sLastUpdated = arContent.GetUpdated();
    iProjectId = arContent.GetProjectId();
    iBranchId = arContent.GetBranchId();
    iVersion = arContent.GetVersion();
    uiFileSize = arContent.GetFileSize();
    fRating = arContent.GetRating();
    iRatingCount = arContent.GetRatingCount();
    iViewCount = arContent.GetViewCount();
    iLikeCount = arContent.GetLikeCount();
    iFollowerCount = arContent.GetFollowerCount();
    iTotalDownloadCount = arContent.GetTotalDownloadCount();
    iWeekDownloadCount = arContent.GetWeekDownloadCount();

    if (arContent.HasPreview())
    {
        PreviewImage.SetURL(arContent.GetUrlPreview());
        PreviewImage.SetSize(arContent.GetPreviewSize());
    }

    if (!arContent.IsBrief())
    {
        const bnet::UgcContent::MediaImages& rimageArray = arContent.GetMediaImages();
        DetailedImages.SetAllocSize(static_cast<unsigned int>(rimageArray.size()));
        for (const bnet::MediaImage* it = rimageArray.cbegin(); it != rimageArray.cend(); ++it)
        {
            if (strcmp(it->GetName(), "preview") != 0)
            {
                const bnet::MediaImageFile* pimageFileSmall = it->FindFile(bnet::MediaImageFile::Small, bnet::MediaImage::BestQualityMatch);
                if (pimageFileSmall)
                    DetailedImages.Add(BNetImage(pimageFileSmall->GetUrl(), pimageFileSmall->GetFileSize()));
            }
        }
    }

    const bnet::UgcContent::Categories& rcategories = arContent.GetCategories();
    for (const bnet::UgcContent::Category* it = rcategories.cbegin(); it != rcategories.cend(); ++it)
        Categories.Add(it->c_str());

    const bnet::UgcContent::Platforms& rplatforms = arContent.GetPlatforms();
    for (const bnet::Platform* it = rplatforms.cbegin(); it != rplatforms.cend(); ++it)
        Platforms.Add(GetBNetPlatform(*it));

    const bnet::UgcContent::RequiredMods& rrequiredMods = arContent.GetRequiredMods();
    for (const bnet::UgcContent::ContentId* it = rrequiredMods.cbegin(); it != rrequiredMods.cend(); ++it)
        RequiredMods.Add(it->c_str());

    const bnet::UgcContent::RequiredDlc& rrequiredDLC = arContent.GetRequiredDlc();
    for (const bnet::UgcContent::Name* it = rrequiredDLC.cbegin(); it != rrequiredDLC.cend(); ++it)
    {
        const DLC eDLC = ConvertDLC(it->c_str());
        if (eDLC != UGC_DLC_NONE)
            RequiredDLC.Add(eDLC);
    }

    if (!arContent.IsBrief())
    {
        const bnet::UgcContent::ReleaseNotes& rreleaseNotes = arContent.GetReleaseNotes();
        ReleaseNotes.SetAllocSize(static_cast<unsigned int>(rreleaseNotes.size()));
        for (const bnet::UgcReleaseNote* it = rreleaseNotes.cbegin(); it != rreleaseNotes.cend(); ++it)
        {
            const ReleaseNote releaseNote(*it);
            ReleaseNotes.Add(releaseNote);
        }
    }
}
