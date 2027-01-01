// Functions of shared/regions/TESRegionList in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140292230  shared/regions/TESRegionList.cpp:74
// Reference: saved FNV tesregionlist.cpp last-owner paired-cache teardown; target has eight pairs and an embedded list.
struct Cache {virtual ~Cache();};struct CachePair {Cache* first;Cache* second;};extern CachePair TESRegionList_pCachedData[8];extern unsigned TESRegionList_iOwnLists;
struct List_BSSimpleList_TESRegion_dtor {void* first;void* last;~List_BSSimpleList_TESRegion_dtor();};
// src: original RTTI TESRegionList.
struct TESRegionList {virtual ~TESRegionList();List_BSSimpleList_TESRegion_dtor regions;bool bOwnsRegionMemory;void Clear();};
TESRegionList::~TESRegionList(){Clear();if(bOwnsRegionMemory && --TESRegionList_iOwnLists==0){Cache* plistDelete=0;Cache* pdataDelete=0;for(unsigned i=0;i<8;++i){pdataDelete=TESRegionList_pCachedData[i].first;if(pdataDelete){TESRegionList_pCachedData[i].first=0;delete pdataDelete;}plistDelete=TESRegionList_pCachedData[i].second;if(plistDelete){TESRegionList_pCachedData[i].second=0;delete plistDelete;}}}}
