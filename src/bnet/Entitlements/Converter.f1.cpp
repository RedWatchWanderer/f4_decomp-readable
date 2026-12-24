// Functions of bnet/Entitlements/Converter in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1426cb910
namespace ns_bnet_Entitlements_Converter_ConvertItem {
namespace bnet {
namespace _impl {

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}
    StringRef(const StringRef& arOther) : pText(arOther.pText), uiLength(arOther.uiLength) {}
    void clear()
    {
        pText = 0;
        uiLength = 0;
    }

    // Copies into the in-game id or the annotation.
    void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char(_impl::TextBuffer<0x100>* apText) const;
    // Copies into the name.
    void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_50_1_1_bnet_impl_StdAllocator_char(_impl::TextBuffer<0x48>* apText) const;
    // Copies into the description.
    void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_200_1_1_bnet_impl_StdAllocator_char(_impl::TextBuffer<0xd8>* apText) const;
    // Copies into the business id.
    void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_80_1_1_bnet_impl_StdAllocator_char(_impl::TextBuffer<0x60>* apText) const;
    // Copies into the buid.
    void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char(_impl::TextBuffer<0x38>* apText) const;
    // Reads the creation date.
    void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_33_1_1_bnet_impl_StdAllocator_char(_impl::TextBuffer<0x38>* apDate) const;

    const char* pText;
    size_t uiLength;
};

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Reads the named string child.
    ErrorCode GetString(const char* apName, StringRef* apValue) const;
};

// A value that may be unset, kept in raw storage.  src: f4decomp_symbols.json (mangled names)
template <class T, int N>
class __declspec(align(16)) Optional {
public:
    bool IsSet() const { return m_bSet; }
    const T& Get() const { return *reinterpret_cast<const T*>(m_acStorage); }

private:
    char m_acStorage[sizeof(T)];
    bool m_bSet;
};

namespace EntitlementsType {

// An entitlement's status.  src: f4decomp_symbols.json (mangled names)
enum Status {
};

}  // namespace EntitlementsType

typedef _impl::TextBuffer<0x200> ErrorText;

namespace ConversionUtil {

// Reads an enum child through its parse function, reporting a missing one in the caller's name.
// src: f4decomp_symbols.json (mangled names)
struct ConvertEnumT {
    template <class T>
    bool operator()(const char* apName, Optional<T, 1> (*apParse)(const char*), T& arValue, bool abOptional) const;

    const char* pFunction;
    const ElementNode* pNode;
    uint64_t* pError;
    ErrorText* pErrorText;
};

}  // namespace ConversionUtil
}  // namespace bnet

// Reads an int child.
struct Unknown_ConvertInt {
    bool bnet_ConversionUtil_ConvertIntegerT_operator_call(const char* apName, int& arValue, bool abOptional) const;
    const char* pFunction;
    const bnet::ElementNode* pNode;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// Reads a bool child.
struct Unknown_ConvertBool {
    bool bnet_ConversionUtil_ConvertBoolT_operator_call_char_bool_bool(const char* apName, bool& arValue, bool abOptional) const;
    const char* pFunction;
    const bnet::ElementNode* pNode;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// Reads a 64-bit child.
struct Unknown_ConvertUInt64 {
    bool bnet_ConversionUtil_ConvertInteger64T_operator_call_char_int64_bool(const char* apName, uint64_t& arValue, bool abOptional) const;
    const char* pFunction;
    const bnet::ElementNode* pNode;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// The platform ids of an item.
struct Unknown_PlatformIds {
    void* apHeader[4];
    int aiFixed[8];
};

// A platform id, parsed from its name.
struct Unknown_PlatformId;

// Reads an array of enum children.
struct Unknown_ConvertEnumArray {
    bool bnet_ConversionUtil_ConvertArrayT_operator_call_4(const char* apName, bnet::Optional<int, 1> (*apParse)(const char*),
        Unknown_PlatformIds* apValues, bool abOptional) const;
    const char* pFunction;
    const bnet::ElementNode* pNode;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// Reads the not-yet-valid and expired flags into a validity state.
struct Unknown_ConvertValidity {
    bnet::Optional<int, 1> bnet_Entitlements_Converter_ConvertItem_helper(const char* apNotYetValid, const char* apExpired) const;

    Unknown_ConvertBool kConvert;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// An entitlement item.  src: layout from the code
struct Unknown_Item {
    int iEntitlementId;                                 // 000
    int iEntitlementValidity;                           // 004
    int iMappingId;                                     // 008
    int iMappingValidity;                               // 00c
    bnet::_impl::TextBuffer<0x100> kInGameId;           // 010
    bnet::_impl::TextBuffer<0x48> kName;                // 120
    bnet::_impl::TextBuffer<0xd8> kDescription;         // 178
    bnet::_impl::TextBuffer<0x60> kBusinessId;          // 260
    bnet::EntitlementsType::Status eStatus;             // 2d0
    int iFranchiseId;                                   // 2d4
    int iProductId;                                     // 2d8
    int iPublisherId;                                   // 2dc
    int iCategoryId;                                    // 2e0
    bnet::_impl::TextBuffer<0x38> kCreationDate;        // 2e8
    bool bConsumable;                                   // 330
    bool bStackable;                                    // 331
    bool bConsumed;                                     // 332
    uint64_t uiQuantity;                                // 338
    bnet::_impl::TextBuffer<0x38> kBuid;                // 340
    bnet::_impl::TextBuffer<0x100> kAnnotation;         // 388
    Unknown_PlatformIds kPlatformIds;           // 498
    char acPlatforms[0x10];                             // 4d8
};

// Parses an entitlement status name.
bnet::Optional<bnet::EntitlementsType::Status, 1> bnet_Entitlements_ItemStatusStringToEnum(const char* apName);
// Parses a platform name.
bnet::Optional<int, 1> bnet_Entitlements_ConvertPlatformId(const char* apName);
// Reads the platforms list.
void bnet_Entitlements_ParsePlatformsOld_8(bnet::StringRef aPlatforms, char* apPlatforms);
// Formats into the error text.
void bnet_impl_detail_FixedString_format_8(bnet::ErrorText* apText, const char* apFormat, ...);

// The reply's field names, the caller's name ("ConvertItem") and the "%s: \"%s\" not found in JSON" format.
extern const char string_3104[];
extern const char string_1715[];
extern const char string_3105[];
extern const char string_3106[];
extern const char string_3107[];
extern const char string_3108[];
extern const char string_3109[];
extern const char string_3110[];
extern const char string_681[];
extern const char string_643[];
extern const char string_3111[];
extern const char string_3103[];
extern const char string_3102[];
extern const char string_3101[];
extern const char string_3100[];
extern const char string_3112[];
extern const char string_2946[];
extern const char string_2493[];
extern const char string_3113[];
extern const char string_3114[];
extern const char string_3115[];
extern const char string_3116[];
extern const char string_2963[];
extern const char string_3117[];
extern const char string_2838[];
extern const char string_2967[];

// Reads an entitlement item: ids, validity, names, flags, quantity and platforms.
// src: reasoned from the code (bnet SDK ConvertItem, named by its own error text)
void bnet_Entitlements_Converter_ConvertItem(const bnet::ElementNode* apNode, Unknown_Item* apItem, uint64_t* apError,
    bnet::ErrorText* apErrorText)
{
    const char* const pFunction = string_3104;
    Unknown_ConvertInt kConvertInt = { pFunction, apNode, apError, apErrorText };
    Unknown_ConvertUInt64 kConvertUInt64 = { pFunction, apNode, apError, apErrorText };
    Unknown_ConvertBool kConvertBool = { pFunction, apNode, apError, apErrorText };
    Unknown_ConvertEnumArray kConvertArray;
    {
        bnet::ConversionUtil::ConvertEnumT kConvertEnum = { pFunction, apNode, apError, apErrorText };
        kConvertArray.pFunction = pFunction;
        kConvertArray.pNode = apNode;
        kConvertArray.pError = apError;
        kConvertArray.pErrorText = apErrorText;
        if (!kConvertEnum(string_1715, bnet_Entitlements_ItemStatusStringToEnum, apItem->eStatus, false)) {
            return;
        }
    }
    if (!kConvertInt.bnet_ConversionUtil_ConvertIntegerT_operator_call(string_3105, apItem->iEntitlementId, false)) {
        return;
    }
    if (!kConvertInt.bnet_ConversionUtil_ConvertIntegerT_operator_call(string_3106, apItem->iMappingId, false)) {
        return;
    }
    Unknown_ConvertValidity kConvertValidity = { kConvertBool, apError, apErrorText };
    {
        bnet::Optional<int, 1> kValidity = kConvertValidity.bnet_Entitlements_Converter_ConvertItem_helper(string_3108, string_3107);
        if (!kValidity.IsSet()) {
            return;
        }
        apItem->iEntitlementValidity = kValidity.Get();
    }
    {
        bnet::Optional<int, 1> kValidity = kConvertValidity.bnet_Entitlements_Converter_ConvertItem_helper(string_3110, string_3109);
        if (!kValidity.IsSet()) {
            return;
        }
        apItem->iMappingValidity = kValidity.Get();
    }
    {
        bnet::StringRef kValue;
        if (apNode->GetString(string_681, &kValue) == bnet::ElementNode::kOK) {
            kValue.bnet_JsonSubString_CopyTo_bnet_impl_FixedString_50_1_1_bnet_impl_StdAllocator_char(&apItem->kName);
            kValue.clear();
            if (apNode->GetString(string_643, &kValue) == bnet::ElementNode::kOK) {
                kValue.bnet_JsonSubString_CopyTo_bnet_impl_FixedString_200_1_1_bnet_impl_StdAllocator_char(&apItem->kDescription);
                kValue.clear();
                if (apNode->GetString(string_3111, &kValue) == bnet::ElementNode::kOK) {
                    kValue.bnet_JsonSubString_CopyTo_bnet_impl_FixedString_80_1_1_bnet_impl_StdAllocator_char(&apItem->kBusinessId);
                }
                if (!kConvertInt.bnet_ConversionUtil_ConvertIntegerT_operator_call(string_3103, apItem->iFranchiseId, false)) {
                    return;
                }
                if (!kConvertInt.bnet_ConversionUtil_ConvertIntegerT_operator_call(string_3102, apItem->iProductId, false)) {
                    return;
                }
                if (!kConvertInt.bnet_ConversionUtil_ConvertIntegerT_operator_call(string_3101, apItem->iCategoryId, false)) {
                    return;
                }
                if (!kConvertInt.bnet_ConversionUtil_ConvertIntegerT_operator_call(string_3100, apItem->iPublisherId, false)) {
                    return;
                }
                kValue.clear();
                if (apNode->GetString(string_3112, &kValue) == bnet::ElementNode::kOK) {
                    kValue.bnet_JsonSubString_CopyTo_bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char(&apItem->kInGameId);
                }
                kValue.clear();
                if (apNode->GetString(string_2946, &kValue) == bnet::ElementNode::kOK) {
                    kValue.bnet_JsonSubString_CopyTo_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char(&apItem->kBuid);
                    kValue.clear();
                    if (apNode->GetString(string_2493, &kValue) == bnet::ElementNode::kOK) {
                        kValue.bnet_JsonSubString_CopyTo_bnet_impl_FixedString_33_1_1_bnet_impl_StdAllocator_char(&apItem->kCreationDate);
                        if (!kConvertBool.bnet_ConversionUtil_ConvertBoolT_operator_call_char_bool_bool(string_3113, apItem->bConsumable, false)) {
                            return;
                        }
                        if (!kConvertBool.bnet_ConversionUtil_ConvertBoolT_operator_call_char_bool_bool(string_3114, apItem->bStackable, false)) {
                            return;
                        }
                        kConvertBool.bnet_ConversionUtil_ConvertBoolT_operator_call_char_bool_bool(string_3115, apItem->bConsumed, true);
                        kConvertUInt64.bnet_ConversionUtil_ConvertInteger64T_operator_call_char_int64_bool(string_3116, apItem->uiQuantity, true);
                        kValue.clear();
                        if (apNode->GetString(string_2963, &kValue) == bnet::ElementNode::kOK) {
                            kValue.bnet_JsonSubString_CopyTo_bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char(&apItem->kAnnotation);
                        }
                        kConvertArray.bnet_ConversionUtil_ConvertArrayT_operator_call_4(string_3117, bnet_Entitlements_ConvertPlatformId, &apItem->kPlatformIds, true);
                        kValue.clear();
                        if (apNode->GetString(string_2838, &kValue) == bnet::ElementNode::kOK) {
                            bnet_Entitlements_ParsePlatformsOld_8(kValue, apItem->acPlatforms);
                        }
                        *apError = 0;
                    } else {
                        bnet_impl_detail_FixedString_format_8(apErrorText, string_2967, pFunction, string_2493);
                        *apError = 0x0002000000000005ull;
                    }
                } else {
                    bnet_impl_detail_FixedString_format_8(apErrorText, string_2967, pFunction, string_2946);
                    *apError = 0x0002000000000005ull;
                }
            } else {
                bnet_impl_detail_FixedString_format_8(apErrorText, string_2967, pFunction, string_643);
                *apError = 0x0002000000000005ull;
            }
        } else {
            bnet_impl_detail_FixedString_format_8(apErrorText, string_2967, pFunction, string_681);
            *apError = 0x0002000000000005ull;
        }
    }
}
}   // namespace ns_bnet_Entitlements_Converter_ConvertItem
