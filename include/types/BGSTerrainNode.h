// BGSTerrainNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSDistantTreeBlock;
class BGSTerrainChunk;
class BGSTerrainManager;
class NiNode;
class NiPoint2;
class NiPoint3;
class TESObjectCELL;

class BGSTerrainNode
{
public:
    bool QState(const int) const;
    void Update(const NiPoint3 &, TESObjectCELL *, const unsigned int);
    bool UpdateTerrain(const NiPoint3 &, const bool, const bool);
    bool UpdateBlocks(const NiPoint3 &, const bool, const bool, const bool, const bool);
    bool UpdateTrees(const NiPoint3 &, const bool, const bool);
    void StartFade(const int);
    void StartFadeRecurse(const int);
    void UpdateFade();
    unsigned int GetLevel() const;
    void UnloadData(int);
    void UnloadDataRecurse(int);
    void CheckIntersectsLoadedRange();
    bool GetPointIsInNode(const NiPoint3 &);
    BGSTerrainChunk *GetChunkForPoint(const NiPoint3 &, const bool);
    BGSDistantTreeBlock *GetTreeBlockForPoint(const NiPoint3 &);
    void UpdateWaterVisibility(NiNode *);
    void UpdateBlockVisibility();
    BGSTerrainManager *QManager();
    void SetMapMode();
    void LeaveMapMode();
    void LoadMapData();
    void Show(bool);
    bool CheckNodeIntersectsViewFrustum2D();
    static void RefreshSettings();
    void CreateChildren(unsigned int);
    bool ShouldSplitTerrain(const NiPoint3 &);
    bool ShouldSplitObjects(const NiPoint3 &);
    float GetRangeSq(const NiPoint3 &);
    bool CheckNodeVisible(TESObjectCELL *, const bool);
    bool CheckBoxOnPositiveSideOfLine(const NiPoint2 &, const NiPoint2 &, const NiPoint2 *);

    BGSTerrainManager *pManager;   // 0x0
    __declspec(align(8)) uint8_t ChunkHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSB, 0x8
    __declspec(align(8)) uint8_t BlockHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTrait, 0x10
    __declspec(align(8)) uint8_t TreeHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<, 0x18
    __declspec(align(8)) uint8_t MapChunkHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSB, 0x20
    __declspec(align(8)) uint8_t MapBlockHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTrait, 0x28
    BGSTerrainNode *pChildren;   // 0x30
    BGSTerrainNode *pParent;   // 0x38
    unsigned int uiNodeState;   // 0x40
    unsigned int uiNodeNumber;   // 0x44
    short sBaseCellX;   // 0x48
    short sBaseCellY;   // 0x4a
    float fFade;   // 0x4c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    short GetX() const;
    short GetY() const;
    BGSTerrainNode *GetNodeForPoint(const NiPoint3 &, const unsigned int);
    static float DistToSquareSq(const NiPoint2 &, const float, const NiPoint2 &);
    bool ShouldLoadBlock(const NiPoint3 &);
    bool ShouldLoadTrees(const NiPoint3 &);
    bool GetInRangeSq(const NiPoint3 &, float);
};   // 0x50
