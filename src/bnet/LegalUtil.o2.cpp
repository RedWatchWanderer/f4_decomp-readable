// Functions of bnet/LegalUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1426ba370
namespace ns_bnet_LegalUtil_GenerateListRequiredUrl_2 {
int RemapCodes8And11(int code);
const char* bnet_LanguageEnumToString(int language);

class Result_bnet_ListRequiredUrl
{
public:
	Result_bnet_ListRequiredUrl(void* a, int b, const char* lang, void* extra, int flag);
	~Result_bnet_ListRequiredUrl();

	void* data;
};

Result_bnet_ListRequiredUrl bnet_LegalUtil_GenerateListRequiredUrl_2(void* a, int b, int code, void* extra, int flag)
{
	const char* lang = bnet_LanguageEnumToString(RemapCodes8And11(code));
	return Result_bnet_ListRequiredUrl(a, b, lang, extra, flag);
}
}   // namespace ns_bnet_LegalUtil_GenerateListRequiredUrl_2
