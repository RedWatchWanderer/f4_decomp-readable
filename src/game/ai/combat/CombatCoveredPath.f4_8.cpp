// Functions of game/ai/combat/CombatCoveredPath in the original source (src: PDB 1.10.155).
#define AITIMER_SPECIAL_MEMBERS
#define BGSSAVELOADGAMEBUFFER_SPECIAL_MEMBERS
#define BGSWORLDLOCATION_SPECIAL_MEMBERS
#define BSFASTNAVMESH_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathRequestCovered.h"
#include "combat/CombatPathDestinationNone.h"
#include "combat/CombatCoverSearch.h"
#include "CombatSharedPathT.h"
#include "CombatPathT.h"
#include "combat/BSPathingRequest.h"
#include "combat/CombatPathingRequestCovered.h"
#include "CombatPathRequest.h"
#include "BSTArray.inl"

// @f4 0x1408b2b40  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestCovered&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1408b2bf0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestCovered&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1408b2d70  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestCovered&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1408b37a0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1408b37e0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1408b3820  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1408b3860  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1408b6da0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::BuildPath();

// @f4 0x1408b6db0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::BuildPath();

// @f4 0x1408b6dc0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::BuildPath();

// @f4 0x1408b6dd0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::BuildPath();

// @f4 0x1408b7300  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::CloneRequest();

// @f4 0x1408b7310  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::CloneRequest();

// @f4 0x1408b7320  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::CloneRequest();

// @f4 0x1408b7330  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::CloneRequest();

// @f4 0x1408b8b10  game/ai/combat/CombatPath.h:276
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::CreateRequest();

// @f4 0x1408b8b20  game/ai/combat/CombatPath.h:276
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::CreateRequest();

// @f4 0x1408b8b30  game/ai/combat/CombatPath.h:276
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::CreateRequest();

// @f4 0x1408b8b40  game/ai/combat/CombatPath.h:276
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::CreateRequest();

// @f4 0x1408bb890  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetObjectType() const;

// @f4 0x1408bb8a0  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetObjectType() const;

// @f4 0x1408bb8b0  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetObjectType() const;

// @f4 0x1408bb8c0  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetObjectType() const;

// @f4 0x1408bb8d0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x1408bb940  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x1408bb9b0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x1408bba20  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x1408bbc50  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x1408bbc60  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x1408bbc70  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x1408bbcb0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x1408bbd00  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x1408bbd10  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x1408bbd20  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x1408bbd30  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x1408bbd40  game/ai/combat/CombatPath.h:293
template CombatPathingRequestCovered* CombatPathRequest<CombatPathingRequestCovered>::GetRequest() const;

// @f4 0x1408bbd50  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x1408bbd60  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x1408bbd70  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x1408bbd80  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x1408bc580  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1408bc6e0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1408bc840  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1408bc9a0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1408bceb0  game/ai/combat/CombatPath.inl:112
template bool CombatPathRequest<CombatPathingRequestCovered>::Queue(CombatPath*);

// @f4 0x1408bcf00  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::QueueRequest();

// @f4 0x1408bcf60  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::QueueRequest();

// @f4 0x1408bcfc0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::QueueRequest();

// @f4 0x1408bd020  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::QueueRequest();

// @f4 0x1408bd1d0  game/ai/combat/CombatPath.inl:175
template void CombatPathRequest<CombatPathingRequestCovered>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1408bd230  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1408bd3d0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1408bd4a0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1408bee50  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::SetupDestination();

// @f4 0x1408bee60  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::SetupDestination();

// @f4 0x1408bee70  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::SetupDestination();

// @f4 0x1408bee80  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::SetupDestination();

// @f4 0x1408bf020  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::StartRequest();

// @f4 0x1408bf030  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::StartRequest();

// @f4 0x1408bf040  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::StartRequest();

// @f4 0x1408bf050  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::StartRequest();

// @f4 0x1408bf230  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x1408bf260  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x1408bf290  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x1408bf2c0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::UpdateDestination();
