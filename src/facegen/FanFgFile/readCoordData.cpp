#define _HAS_EXCEPTIONS 0   // the library functions of the game are the ones without exception handling
#include <vector>
#include "MemoryManager.h"
#include "types/FutBinaryFileC.h"
#include "GameOperatorNew.h"
struct CoordMatrix {
  std::vector<float> data;
  unsigned nrows, ncols;
  void resize(int count) {
    nrows = count;
    ncols = 1;
    data.resize(count);
  }
};
// src: PC_PDB_2019 0x142931720
bool readCoordData(FutBinaryFileC &bfile, unsigned &egmKey, unsigned &egtKey,
                   unsigned &numResiduals, unsigned &detailTexture,
                   CoordMatrix &coordGs, CoordMatrix &coordGa,
                   CoordMatrix &coordTs, CoordMatrix &coordTa) {
  unsigned numGs, numGa, numTs, numTa;
  if (!bfile.read(&egmKey, 4, 1))
    return false;
  if (!bfile.read(&egtKey, 4, 1))
    return false;
  if (!bfile.read(&numGs, 4, 1))
    return false;
  if (!bfile.read(&numGa, 4, 1))
    return false;
  if (!bfile.read(&numTs, 4, 1))
    return false;
  if (!bfile.read(&numTa, 4, 1))
    return false;
  if (!bfile.read(&numResiduals, 4, 1))
    return false;
  if (!bfile.read(&detailTexture, 4, 1))
    return false;
  coordGs.resize(numGs);
  coordGa.resize(numGa);
  coordTs.resize(numTs);
  coordTa.resize(numTa);
  std::vector<short> tmpVect;
  if (numGs) {
    tmpVect.resize(numGs);
    short *samples = tmpVect.data();
    if (!bfile.read(samples, 2, numGs))
      return false;
    for (unsigned i = 0; i < numGs; ++i) {
      float &entry = coordGs.data[(size_t)i * coordGs.ncols];
      entry = static_cast<float>(samples[i] * 0.001);
    }
  }
  if (numGa) {
    tmpVect.resize(numGa);
    short *samples = tmpVect.data();
    if (!bfile.read(samples, 2, numGa))
      return false;
    for (unsigned i = 0; i < numGa; ++i) {
      float &entry = coordGa.data[(size_t)i * coordGa.ncols];
      entry = static_cast<float>(samples[i] * 0.001);
    }
  }
  if (numTs) {
    tmpVect.resize(numTs);
    short *samples = tmpVect.data();
    if (!bfile.read(samples, 2, numTs))
      return false;
    for (unsigned i = 0; i < numTs; ++i) {
      float &entry = coordTs.data[(size_t)i * coordTs.ncols];
      entry = static_cast<float>(samples[i] * 0.001);
    }
  }
  if (numTa) {
    tmpVect.resize(numTa);
    short *samples = tmpVect.data();
    if (!bfile.read(samples, 2, numTa))
      return false;
    for (unsigned i = 0; i < numTa; ++i) {
      float &entry = coordTa.data[(size_t)i * coordTa.ncols];
      entry = static_cast<float>(samples[i] * 0.001);
    }
  }
  return true;
}
