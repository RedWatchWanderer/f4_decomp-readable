#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <functional>

// src: PC_PDB_2019 0x1425b4490

namespace BSPlatform
{
	enum BNetResult
	{
		BNET_SUCCESS = 0,
		BNET_IN_PROGRESS = 1,
		BNET_INVALID_REQUEST_ID = 2,
		BNET_INVALID_ARGUMENT = 3,
		BNET_UNKNOWN_ERROR = 4,
		BNET_NOT_ENABLED = 5,
		BNET_NOT_INITIALIZED = 6,
		BNET_NOT_LOGGED_IN = 7,
	};

	class BSBethesdaPlatform;

	class BSBNetAccountManager
	{
	public:
		BNetResult UnlinkSteam(char const* apPassword);

	private:
		void UnlinkSyncCallback(BNetResult aeResult, unsigned long long auiRequestId, BNetResult* apResult);

		BSBethesdaPlatform* pParent;
		int iEntitlementsProductId;
	};
}

extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(char* apMemoryManager, int* apInitFence);
void* MemoryManager_Allocate(char* apMemoryManager, unsigned long long auiSize, int aiAlignment, bool abAligned);
bool BSPlatform_BSBNetAccountManager_IsLoggedIn(BSPlatform::BSBNetAccountManager const* apThis, bool abCheckService);
unsigned long long BSPlatform_BSBNetAccountManager_UnlinkSteamAsync(BSPlatform::BSBNetAccountManager* apThis, char const* apPassword,
	std::function<void(BSPlatform::BNetResult, unsigned long long)> aCallback);
BSPlatform::BNetResult BSPlatform_BSBethesdaPlatform_FlushRequest(BSPlatform::BSBethesdaPlatform* apThis, unsigned long long auiRequestId);

inline void* operator new(size_t auiSize)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

	void* pMemory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, auiSize, 0, false);
	if (!pMemory)
		std::_Xbad_alloc();
	return pMemory;
}

BSPlatform::BNetResult BSPlatform::BSBNetAccountManager::UnlinkSteam(char const* apPassword)
{
	BNetResult eresult = BNET_UNKNOWN_ERROR;

	if (BSPlatform_BSBNetAccountManager_IsLoggedIn(this, false))
	{
		unsigned long long uirequestId = BSPlatform_BSBNetAccountManager_UnlinkSteamAsync(this, apPassword,
			std::bind(&BSBNetAccountManager::UnlinkSyncCallback, this,
				std::placeholders::_1, std::placeholders::_2, &eresult));
		BSPlatform_BSBethesdaPlatform_FlushRequest(pParent, uirequestId);
		return eresult;
	}
	return BNET_NOT_LOGGED_IN;
}
