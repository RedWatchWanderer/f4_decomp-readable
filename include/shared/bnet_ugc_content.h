#pragma once
// User-generated content as the library hands it out, with its pictures and release notes
// (src: PC_PDB_2019: types and names of the members, methods; of the methods, those that the source uses).
#include "shared/bnet_types.h"

namespace bnet {
enum class Platform;
enum class ImageFormat;

class MediaImageFile
{
public:
    enum Size
    {
        Small = 0,
        Medium = 1,
        Large = 2,
    };

    const char* GetUrl() const { return m_url.c_str(); }
    unsigned __int64 GetFileSize() const { return m_fileSize; }

private:
    _impl::FixedString<300, true, true, _impl::StdAllocator<char> > m_url;    // 0x000
    ImageFormat m_format;                                                     // 0x150
    unsigned __int64 m_fileSize;                                              // 0x158
    Size m_size;                                                              // 0x160
    unsigned __int64 m_width;                                                 // 0x168
    unsigned __int64 m_height;                                                // 0x170
};

// One picture in up to three sizes.
class MediaImage
{
public:
    enum SizeOption
    {
        ExactSize = 0,
        BestQualityMatch = 1,
        RequestedSizeOrSmaller = 2,
    };

    const char* GetName() const { return m_name.c_str(); }
    const MediaImageFile* FindFile(MediaImageFile::Size aSize, SizeOption aOption) const;

private:
    static const size_t FILE_ARRAY_SIZE = 3;    // value from the type of the member

    _impl::FixedString<70, true, true, _impl::StdAllocator<char> > m_name;                                         // 0x00
    _impl::FixedVector<MediaImageFile, FILE_ARRAY_SIZE, true, _impl::StdAllocator<MediaImageFile> > m_files;    // 0x68
};

class MediaLink
{
    unsigned __int64 unk000[0x38];    // its members are not written out: not used here
};

class UgcReleaseNote
{
public:
    const char* GetId() const { return m_id.c_str(); }
    int GetVersion() const { return m_version; }
    const char* GetVersionName() const { return m_versionName.c_str(); }
    const char* GetDescription() const { return m_description.c_str(); }
    const char* GetPublished() const { return m_published.c_str(); }
    const char* GetUpdated() const { return m_updated.c_str(); }

private:
    _impl::FixedString<10, true, true, _impl::StdAllocator<char> > m_id;              // 0x000
    int m_version;                                                                    // 0x030
    _impl::FixedString<32, true, true, _impl::StdAllocator<char> > m_versionName;     // 0x038
    _impl::FixedString<512, true, false, _impl::StdAllocator<char> > m_description;    // 0x078
    Platform m_platform;                                                              // 0x298
    _impl::FixedString<33, true, true, _impl::StdAllocator<char> > m_published;       // 0x2a0
    _impl::FixedString<33, true, true, _impl::StdAllocator<char> > m_updated;         // 0x2e8
};

class UgcContent
{
public:
    // The names of these types are guessed.
    typedef _impl::FixedString<10, true, true, _impl::StdAllocator<char> > ContentId;
    typedef _impl::FixedString<33, true, true, _impl::StdAllocator<char> > Date;
    typedef _impl::FixedString<40, true, true, _impl::StdAllocator<char> > AuthorId;
    typedef _impl::FixedString<50, true, true, _impl::StdAllocator<char> > Language;
    typedef _impl::FixedString<64, true, true, _impl::StdAllocator<char> > Category;
    typedef _impl::FixedString<64, true, true, _impl::StdAllocator<char> > Username;
    typedef _impl::FixedString<128, true, true, _impl::StdAllocator<char> > Name;
    typedef _impl::FixedString<256, true, true, _impl::StdAllocator<char> > Url;
    typedef _impl::FixedString<512, true, false, _impl::StdAllocator<char> > Text;
    typedef _impl::FixedVector<Category, 40, true, _impl::StdAllocator<Category> > Categories;
    typedef _impl::FixedVector<ContentId, 16, true, _impl::StdAllocator<ContentId> > RequiredMods;
    typedef _impl::FixedVector<Name, 16, true, _impl::StdAllocator<Name> > RequiredDlc;
    typedef _impl::FixedVector<Platform, 10, true, _impl::StdAllocator<Platform> > Platforms;
    typedef _impl::FixedVector<MediaImage, 10, true, _impl::StdAllocator<MediaImage> > MediaImages;
    typedef _impl::FixedVector<MediaLink, 10, true, _impl::StdAllocator<MediaLink> > MediaLinks;
    typedef _impl::FixedVector<UgcReleaseNote, 10, true, _impl::StdAllocator<UgcReleaseNote> > ReleaseNotes;

    const char* GetContentId() const { return m_contentId.c_str(); }
    const char* GetName() const { return m_name.c_str(); }
    const char* GetDescription() const { return m_description.c_str(); }
    const char* GetUpdated() const { return m_updated.c_str(); }
    const Categories& GetCategories() const { return m_categories; }
    const RequiredMods& GetRequiredMods() const { return m_requiredMods; }
    const RequiredDlc& GetRequiredDlc() const { return m_requiredDlc; }
    const Platforms& GetPlatforms() const { return m_platforms; }
    int GetEntitlementId() const { return m_entitlementId; }
    const char* GetAuthorId() const { return m_authorId.c_str(); }
    const char* GetUsername() const { return m_username.c_str(); }
    int GetProjectId() const { return m_projectId; }
    int GetBranchId() const { return m_branchId; }
    int GetVersion() const { return m_version; }
    unsigned __int64 GetFileSize() const { return m_fileSize; }
    bool HasPreview() const { return m_urlPreview.length() != 0; }
    const char* GetUrlPreview() const { return m_urlPreview.c_str(); }
    unsigned __int64 GetPreviewSize() const { return m_previewSize; }
    int GetViewCount() const { return m_viewCount; }
    int GetFollowerCount() const { return m_followerCount; }
    int GetLikeCount() const { return m_likeCount; }
    float GetRating() const { return m_rating; }
    int GetRatingCount() const { return m_ratingCount; }
    bool IsPublished() const { return m_isPublished; }
    bool IsPublic() const { return m_isPublic; }
    bool IsWorkInProgress() const { return m_isWip; }
    int GetTotalDownloadCount() const { return m_downloadCount; }
    int GetWeekDownloadCount() const { return m_weekDownloadCount; }
    bool IsBrief() const { return m_isBrief; }
    const MediaImages& GetMediaImages() const { return m_mediaImages; }
    const ReleaseNotes& GetReleaseNotes() const { return m_releaseNotes; }

private:
    ContentId m_contentId;            // 0x0000
    Name m_name;                      // 0x0030
    Text m_description;               // 0x00d0
    Name m_product;                   // 0x02f0
    Date m_published;                 // 0x0390
    Date m_updated;                   // 0x03d8
    Categories m_categories;          // 0x0420
    RequiredMods m_requiredMods;      // 0x1340
    RequiredDlc m_requiredDlc;        // 0x1660
    Language m_language;              // 0x2080
    Platforms m_platforms;            // 0x20d8
    int m_entitlementId;              // 0x2120
    AuthorId m_authorId;              // 0x2128
    Username m_username;              // 0x2170
    int m_projectId;                  // 0x21d0
    int m_branchId;                   // 0x21d4
    int m_version;                    // 0x21d8
    unsigned __int64 m_fileSize;      // 0x21e0
    Url m_urlPreview;                 // 0x21e8
    unsigned __int64 m_previewSize;   // 0x2308
    int m_viewCount;                  // 0x2310
    int m_followerCount;              // 0x2314
    int m_likeCount;                  // 0x2318
    float m_rating;                   // 0x231c
    int m_ratingCount;                // 0x2320
    bool m_isPublished;               // 0x2324
    bool m_isSubscribed;              // 0x2325
    bool m_isPublic;                  // 0x2326
    bool m_canBeMarkedPublic;         // 0x2327
    Date m_canBeMarkedPublicDate;     // 0x2328
    bool m_isWip;                     // 0x2370
    int m_downloadCount;              // 0x2374
    int m_weekDownloadCount;          // 0x2378
    bool m_isBrief;                   // 0x237c
    MediaImages m_mediaImages;        // 0x2380
    MediaLinks m_mediaLinks;          // 0x5500
    ReleaseNotes m_releaseNotes;      // 0x66a0
    Platforms m_publicPlatforms;      // 0x86a0
    Platforms m_privatePlatforms;     // 0x86e8
    // more members follow (creation club, prices): not used here
};
}   // namespace bnet
