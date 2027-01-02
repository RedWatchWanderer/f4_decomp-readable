#include "f4_common.h"
#include <float.h>
#include <string.h>
#include <math.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "hknpCollisionTypes.h"
#include "hkPlanarPrelude.h"
#include "shared/TESChildCell.h"

enum LandChunk {
  CHUNK_ATXT = 0x54585441,
  CHUNK_BTXT = 0x54585442,
  CHUNK_DATA = 0x41544144,
  CHUNK_MPCD = 0x4443504d,
  CHUNK_VCLR = 0x524c4356,
  CHUNK_VHGT = 0x54474856,
  CHUNK_VNML = 0x4c4d4e56,
  CHUNK_VTXT = 0x54585456
};
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_VERY_LOW = 5 };

extern __declspec(thread) unsigned etMemContextS;
extern __declspec(thread) bool TESDataHandler_bHotLoading;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

class TESFile {
public:
  char fileState[0x2b8];
  unsigned m_actualChunkSize;
};
extern ENUM_FORM_ID TESFile_GetTESForm(TESFile *self);
extern bool TESFile_GetActive(const TESFile *self);
extern CHUNK_ID TESFile_GetTESChunk(TESFile *self);
extern bool TESFile_GetChunkData_uint(TESFile *self, void *apData, unsigned int auiMaxSize);
extern bool TESFile_NextChunk(TESFile *self);
extern bool TESObjectCELL_GetLoadingTempData();
extern void *operator_new(unsigned __int64 aSize);

extern void TESForm_LoadForm(TESForm *self, TESFile *apFile);
extern void TESForm_AddCompileIndex(unsigned int &aiID, TESFile *apFile);
extern TESForm *TESForm_GetFormByNumericID(unsigned int aiSearchID);
extern void TESForm_SetInitialized(TESForm *self, bool abInit);

class QueuedFile {
public:
  void IncRefCount();
  void DecRefCount();
  QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile *apParent, bool abFlag);
  static void *operator new(size_t size) { return operator_new(size); }
  char data[0x60];
};
extern NiPointer<QueuedFile>& NiPointer_QueuedFile_operator_assign_ExtraDataObjects(NiPointer<QueuedFile> *self,
                                            QueuedFile *apObject);

class TESLandTexture : public TESForm {
public:
  bool IsQueueable() const { return (iFormFlags >> 3) & 1; }
};
extern void TESLandTexture_QueueTexture(TESLandTexture *self, IO_TASK_PRIORITY aePriority,
                          QueuedFile *apParent);
extern TESLandTexture *pDefText;

typedef BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> HfCollisionArray;
extern void CellHfCollision_LoadChunkData(TESFile &arFile, HfCollisionArray &arLoadHfDataA);

struct LandColor {
  unsigned char r, g, b;
};
struct LandNormal {
  unsigned char cX, cY, cZ;
};
struct HeightExtents {
  float x, y;
};
class TESObjectCELL;

struct OBJ_LAND {
  unsigned iFlags;
  bool TestFlag(unsigned bit) const { return (iFlags >> bit) & 1; }
};
struct VHGT_DATA {
  float fOrigin;
  signed char pVdelta[33 * 33];
  char unused[3];
};
union TEX_DATA {
  struct {
    unsigned uiFormID;
    unsigned char cQuadrant;
    unsigned char cPad;
    unsigned short sLayer;
  } fields;
  uint64_t packed;
};
struct VTXT_DATA {
  unsigned short sVertex;
  unsigned short sPad;
  float fPercent;
};

class TESObjectLAND : public TESForm, public TESChildCell {
public:
  struct LoadedLandData;
  OBJ_LAND Data;
  TESObjectCELL *pParentCell;
  NiPointer<QueuedFile> spQueuedTextures;
  LoadedLandData *pLoadedData;

  bool Load(TESFile *pFile) override;
  bool CreateLandscape();
  void SetTexturePercent(unsigned char acBlock, unsigned short asVertIndex,
                     unsigned short asTexIndex, float afPercent);
  void AdjustTextureArrays();
  __forceinline void QueueTexture(TESLandTexture *apTexture) {
    if (!spQueuedTextures)
      NiPointer_QueuedFile_operator_assign_ExtraDataObjects(&spQueuedTextures,
                    new QueuedFile(IO_TASK_PRIORITY_VERY_LOW, 0, true));
    TESLandTexture_QueueTexture(apTexture, IO_TASK_PRIORITY_VERY_LOW, spQueuedTextures);
  }
};

struct TESObjectLAND::LoadedLandData {
  char ppMesh[0x20];
  float pfHeights[4 * 289];
  char pPercentArrays[0x4860 - 0x1230];
  LandColor pColors[4][289];
  LandNormal pNormals[4][289];
  HfCollisionArray SaveLoadHfDataA;
  char collisionData[0x40 - sizeof(HfCollisionArray)];
  HeightExtents Extents;
  TESLandTexture *pDefQuadTexture[4];
  TESLandTexture *pQuadTextureArray[4][12];
  char textureData[8];
  float fBaseHeight;
};

struct HeightRowLoader {
  TESObjectLAND *pLand;
  unsigned &uiBlock;
  float &fLastHeight;
  signed char *&pData;
  float &fBlockHeight;
  void TESLand_lambda_1dca6b4e_operator_call(unsigned int auiCount);
};

// The row loader the game keeps out of line (a lambda in the original).
// @f4-second-body 0x1403a9250
void HeightRowLoader::TESLand_lambda_1dca6b4e_operator_call(unsigned int auiCount) {
  float *pheight = &pLand->pLoadedData->pfHeights[uiBlock];
  for (unsigned int i = 0; i < auiCount; ++i) {
    fLastHeight += (float)*pData;
    ++pData;
    modff(fLastHeight, &fBlockHeight);
    fBlockHeight *= 8.0f;
    if (fBlockHeight < pLand->pLoadedData->Extents.x)
      pLand->pLoadedData->Extents.x = fBlockHeight;
    else if (fBlockHeight > pLand->pLoadedData->Extents.y)
      pLand->pLoadedData->Extents.y = fBlockHeight;
    *pheight++ = fBlockHeight;
  }
}

// src: PC_PDB_2019 0x14039c5b0
bool TESObjectLAND::Load(TESFile *pFile) {
  MemoryContext context(0x69);
  const unsigned char landFormID = 0x4b;
  if (static_cast<unsigned char>(TESFile_GetTESForm(pFile)) != landFormID)
    return false;
  TESForm_LoadForm(this, pFile);
  int ilayer = -1;
  int ilastblock = -1;
  bool bcreate = false;
  if (TESFile_GetActive(pFile) || TESObjectCELL_GetLoadingTempData()) {
    if (!Data.TestFlag(10))
      bcreate = true;
  }
  if (TESDataHandler_bHotLoading)
    bcreate = true;
  if (bcreate)
    CreateLandscape();
  bool badjust = false;
  int q, j;
  do {
    switch (static_cast<int>(TESFile_GetTESChunk(pFile))) {
    case CHUNK_DATA: {
      bool bold = Data.TestFlag(10);
      TESFile_GetChunkData_uint(pFile, &Data, sizeof(Data));
      Data.iFlags &= ~8u;
      if (bold)
        Data.iFlags |= 0x400;
      else
        Data.iFlags &= ~0x400u;
      break;
    }
    case CHUNK_VNML:
      if (bcreate && (Data.iFlags & 1)) {
        LandNormal norms[33 * 33];
        TESFile_GetChunkData_uint(pFile, norms, sizeof(norms));
        for (q = 0; q < 4; ++q) {
          int orig = (((unsigned)q >> 1) * 33 + (q & 1)) * 16;
          for (j = 0; j < 289; ++j)
            pLoadedData->pNormals[q][j] = norms[j / 17 * 33 + j % 17 + orig];
        }
      }
      break;
    case CHUNK_VHGT:
      if (bcreate && (Data.iFlags & 1)) {
        VHGT_DATA hgts;
        if (TESFile_GetChunkData_uint(pFile, &hgts, sizeof(hgts))) {
          HeightExtents extents = {FLT_MAX, -FLT_MAX};
          pLoadedData->Extents = extents;
          signed char *pdata = hgts.pVdelta;
          float flastHeight = hgts.fOrigin;
          unsigned uisecond = 0;
          for (unsigned uirow = 0; uirow < 33; ++uirow) {
            unsigned uiheightRowRem = uirow % 17;
            unsigned uiblock = uirow / 17 * 578;
            if (uiheightRowRem == 0 && uirow / 17 != 0) {
              float *prow = &pLoadedData->pfHeights[uiblock];
              // Adjacent quadrants share a row of vertices.
              const float *previous = prow - 306;
              memcpy_s(prow, 17 * sizeof(float), previous, 17 * sizeof(float));
              memcpy_s(prow + 289, 17 * sizeof(float), previous + 289,
                       17 * sizeof(float));
              uisecond = 1;
            }
            uiblock += (uiheightRowRem + uisecond) * 17;
            float fblockHeight;
            HeightRowLoader docols = {this, uiblock, flastHeight, pdata,
                                      fblockHeight};
            float frowHeight = (float)*pdata + flastHeight;
            docols.TESLand_lambda_1dca6b4e_operator_call(17);
            uiblock += 289;
            pLoadedData->pfHeights[uiblock] = fblockHeight;
            ++uiblock;
            docols.TESLand_lambda_1dca6b4e_operator_call(16);
            flastHeight = frowHeight;
          }
          pLoadedData->fBaseHeight =
              (pLoadedData->Extents.y + pLoadedData->Extents.x) * 0.5f;
          for (int i = 0; i < 4 * 289; ++i)
            pLoadedData->pfHeights[i] -= pLoadedData->fBaseHeight;
        }
      }
      break;
    case CHUNK_VCLR:
      if (bcreate && (Data.iFlags & 2)) {
        LandColor clrarray[33 * 33];
        TESFile_GetChunkData_uint(pFile, clrarray, sizeof(clrarray));
        for (q = 0; q < 4; ++q) {
          int orig = (((unsigned)q >> 1) * 33 + (q & 1)) * 16;
          for (j = 0; j < 289; ++j) {
            int curvert = orig + j / 17 * 33 + j % 17;
            pLoadedData->pColors[q][j].r = clrarray[curvert].r;
            pLoadedData->pColors[q][j].g = clrarray[curvert].g;
            pLoadedData->pColors[q][j].b = clrarray[curvert].b;
          }
        }
      }
      break;
    case CHUNK_BTXT:
      if (bcreate) {
        TEX_DATA texdata;
        memset(&texdata, 0, sizeof(texdata));
        TESFile_GetChunkData_uint(pFile, &texdata, sizeof(texdata));
        TESForm_AddCompileIndex(texdata.fields.uiFormID, pFile);
        pLoadedData->pDefQuadTexture[texdata.fields.cQuadrant] =
            dynamic_cast<TESLandTexture *>(TESForm_GetFormByNumericID(texdata.fields.uiFormID));
        TESLandTexture *ptex =
            pLoadedData->pDefQuadTexture[texdata.fields.cQuadrant];
        if (!ptex)
          badjust = true;
        else if (ptex->IsQueueable())
          QueueTexture(ptex);
      }
      break;
    case CHUNK_ATXT:
      if (bcreate) {
        TEX_DATA texdata;
        memset(&texdata, 0, sizeof(texdata));
        TESFile_GetChunkData_uint(pFile, &texdata, sizeof(texdata));
        if (texdata.fields.sLayer > 11) {
          badjust = true;
          texdata.fields.sLayer = 11;
        }
        TESLandTexture *ptex;
        if (texdata.fields.uiFormID) {
          TESForm_AddCompileIndex(texdata.fields.uiFormID, pFile);
          ptex =
              dynamic_cast<TESLandTexture *>(TESForm_GetFormByNumericID(texdata.fields.uiFormID));
          if (!ptex)
            badjust = true;
        } else {
          ptex = pDefText;
        }
        pLoadedData->pQuadTextureArray[texdata.fields.cQuadrant][texdata.fields.sLayer] =
            ptex;
        if (ptex && ptex->IsQueueable())
          QueueTexture(ptex);
        ilastblock = texdata.fields.cQuadrant;
        ilayer = texdata.fields.sLayer;
      }
      break;
    case CHUNK_VTXT:
      if (bcreate) {
        if (ilastblock >= 0 && ilayer >= 0) {
          unsigned uisize = pFile->m_actualChunkSize;
          if (!(uisize & 7)) {
            MemoryManager::AutoScrapBuffer buffer(uisize, 8);
            VTXT_DATA *pvertdata = reinterpret_cast<VTXT_DATA *>(buffer.pPtr);
            TESFile_GetChunkData_uint(pFile, pvertdata, uisize);
            unsigned ivertcount = uisize >> 3;
            for (unsigned i = 0; i < ivertcount; ++i) {
              if (pvertdata[i].fPercent > 1.0f)
                pvertdata[i].fPercent *= 0.01f;
              SetTexturePercent((unsigned char)ilastblock, pvertdata[i].sVertex,
                            (unsigned short)ilayer, pvertdata[i].fPercent);
            }
          } else {
            badjust = true;
          }
        }
        ilastblock = -1;
        ilayer = -1;
      }
      break;
    case CHUNK_MPCD: {
      MemoryContext collision(0x32);
      if (bcreate && pLoadedData)
        CellHfCollision_LoadChunkData(*pFile, pLoadedData->SaveLoadHfDataA);
      break;
    }
    }
  } while (TESFile_NextChunk(pFile));
  if (badjust)
    AdjustTextureArrays();
  if (bcreate)
    Data.iFlags |= 8;
  else
    Data.iFlags &= ~8u;
  TESForm_SetInitialized(this, true);
  return true;
}
