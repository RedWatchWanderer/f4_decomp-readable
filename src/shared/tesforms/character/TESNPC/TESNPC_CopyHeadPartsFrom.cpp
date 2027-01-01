#include "f4_common.h"
#include "MemoryManager.h"

class BGSHeadPart;

struct TESNPC
{
	void CopyHeadPartsFrom(BGSHeadPart* const* apFromHeadPartsA, unsigned int auiFromNumHeadParts,
			       BGSHeadPart**& apToHeadPartsA, unsigned int& auiToNumHeadParts);
};

inline void* operator new[](size_t size)
{
	return MemoryManager::Instance().Allocate(size, 0, false);
}

inline void operator delete[](void* block)
{
	MemoryManager::Instance().Deallocate(block, false);
}

// TESNPC::CopyHeadPartsFrom  // src: PC_PDB_2019 0x1405b98c0
void TESNPC::CopyHeadPartsFrom(BGSHeadPart* const* apFromHeadPartsA, unsigned int auiFromNumHeadParts,
			       BGSHeadPart**& apToHeadPartsA, unsigned int& auiToNumHeadParts)
{
	if (auiFromNumHeadParts == 0)
		return;

	unsigned int uistartAt = auiToNumHeadParts;
	if (apToHeadPartsA != 0) {
		BGSHeadPart** ppnew = new BGSHeadPart*[uistartAt + auiFromNumHeadParts];
		for (unsigned int i = 0; i < auiToNumHeadParts; ++i)
			ppnew[i] = apToHeadPartsA[i];
		delete[] apToHeadPartsA;
		apToHeadPartsA = ppnew;
	} else {
		apToHeadPartsA = new BGSHeadPart*[auiFromNumHeadParts];
	}

	unsigned int remaining = auiFromNumHeadParts;
	if (remaining > 0) {
		unsigned __int64 offset = (unsigned __int64)uistartAt * 8;
		__int64 n = remaining;
		char* source = (char*)apFromHeadPartsA - offset;
		do {
			*(BGSHeadPart**)((char*)apToHeadPartsA + offset) = *(BGSHeadPart**)(source + offset);
			offset += 8;
		} while (--n != 0);
	}

	auiToNumHeadParts = (unsigned char)(uistartAt + auiFromNumHeadParts);
}
