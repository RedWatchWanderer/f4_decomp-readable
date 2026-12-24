// Functions of bnet/UgcConverter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <stdint.h>

// @f4 0x1426af8c0
namespace ns_bnet_UgcConverter_ConvertUploadDetails {
struct JsonObject;
struct EscapedStringView {
    const char *data;
    size_t size;
    EscapedStringView() : data(0), size(0) {}
};
template<unsigned N> struct UploadString {
    char *begin, *end, *heapEnd;
    size_t capacity;
    char local[N];
};
struct Upload {
    unsigned status;
    UploadString<40> startTime;
    unsigned __int64 size, bytesUploaded;
    UploadString<72> checksum;
    UploadString<256> filename;
    unsigned __int64 uploadId, numberOfParts, partSize;
    UploadString<16> contentId;
};
struct UploadError {
    size_t capacity, length;
    char text[1];
    void assign(const char *message);
};

extern int bnet_ElementNode_GetString(const JsonObject *, const char *, EscapedStringView *);
extern size_t bnet_impl_StringUtil_CodePointLength_char(const char *);
extern int bnet_impl_StringUtil_Compare_char_char_u_int64(const char *, const char *, size_t);
extern void bnet_impl_detail_FixedString_Append_14(UploadError *, const char *, size_t);
extern int bnet_ElementNode_GetInteger(const JsonObject *, const char *, unsigned *);
extern int bnet_ElementNode_GetSizeType(const JsonObject *, const char *, unsigned __int64 *);
extern int bnet_ElementNode_GetUnsignedLongLong(const JsonObject *, const char *, unsigned __int64 *);
extern void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_33_1_1_bnet_impl_StdAllocator_char(const EscapedStringView *, UploadString<40> *);
extern void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_65_1_1_bnet_impl_StdAllocator_char(const EscapedStringView *, UploadString<72> *);
extern void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char(const EscapedStringView *, UploadString<256> *);
extern void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(const EscapedStringView *, UploadString<16> *);
extern const char string_3060[], string_3061[], string_3062[],
    string_3063[], string_3064[], string_3065[], string_3066[];

inline void UploadError::assign(const char *message) {
    length = 0;
    text[0] = 0;
    bnet_impl_detail_FixedString_Append_14(this, message, bnet_impl_StringUtil_CodePointLength_char(message));
}

void bnet_UgcConverter_ConvertUploadDetails(const JsonObject *object, Upload *upload,
                   unsigned __int64 *result, UploadError *error) {
    *result = 0x2000000000005ULL;
    EscapedStringView type;
    if (bnet_ElementNode_GetString(object, "type", &type))
        return error->assign(string_3060);
    bool multipart = type.size == bnet_impl_StringUtil_CodePointLength_char("multipart") &&
                     bnet_impl_StringUtil_Compare_char_char_u_int64(type.data, "multipart", type.size) == 0;
    unsigned status;
    if (bnet_ElementNode_GetInteger(object, "status", &status))
        return error->assign(string_3061);
    upload->status = status;
    EscapedStringView start;
    if (bnet_ElementNode_GetString(object, "start_dt_tm", &start))
        return error->assign(string_3062);
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_33_1_1_bnet_impl_StdAllocator_char(&start, &upload->startTime);
    unsigned __int64 size;
    if (bnet_ElementNode_GetSizeType(object, "size", &size))
        return error->assign(string_3063);
    upload->size = size;
    EscapedStringView checksum;
    bnet_ElementNode_GetString(object, "checksum", &checksum);
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_65_1_1_bnet_impl_StdAllocator_char(&checksum, &upload->checksum);
    EscapedStringView filename;
    if (bnet_ElementNode_GetString(object, "filename", &filename))
        return error->assign(string_3064);
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char(&filename, &upload->filename);
    if (bnet_ElementNode_GetUnsignedLongLong(object, "upload_id", &upload->uploadId))
        return error->assign(string_3065);
    EscapedStringView content;
    if (bnet_ElementNode_GetString(object, "content_id", &content))
        return error->assign(string_3066);
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(&content, &upload->contentId);
    if (multipart) {
        unsigned __int64 bytesUploaded;
        bnet_ElementNode_GetUnsignedLongLong(object, "bytes_uploaded", &bytesUploaded);
        upload->bytesUploaded = bytesUploaded;
        unsigned __int64 numberOfParts;
        bnet_ElementNode_GetSizeType(object, "number_of_parts", &numberOfParts);
        upload->numberOfParts = numberOfParts;
    }
    *result = 0;
}
}   // namespace ns_bnet_UgcConverter_ConvertUploadDetails
