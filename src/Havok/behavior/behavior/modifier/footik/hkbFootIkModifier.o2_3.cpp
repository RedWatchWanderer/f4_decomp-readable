// Functions of Havok/behavior/behavior/modifier/footik/hkbFootIkModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141edac00
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbFootIkModifier_alignWorldFromModelUpWithGroundNormal {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkbCharacterData {
public:
  char m_pad[0x40];
  hkVector4f m_modelUpMS;
};

class hkbCharacterSetup {
public:
  char m_pad[0x40];
  hkbCharacterData *m_data;
};

class hkbCharacter {
public:
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
};

class hkbContext {
public:
  hkbCharacter *m_character;
};

class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  enum StandardTracks { TRACK_WORLD_FROM_MODEL = 0 };
  __forceinline const hkQsTransformf *getTrackDataQsTransform(int trackId) const {
    const hkQsTransformf *p = reinterpret_cast<const hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
    return p;
  }
  __forceinline hkQsTransformf *accessTrackDataQsTransform(int trackId) {
    hkQsTransformf *p = reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
    return p;
  }
  __forceinline const hkQsTransformf &getWorldFromModel() const { return *(getTrackDataQsTransform(TRACK_WORLD_FROM_MODEL)); }
  __forceinline hkQsTransformf &accessWorldFromModel() { return *(accessTrackDataQsTransform(TRACK_WORLD_FROM_MODEL)); }
};

class hkbFootIkModifier {
private:
  void computeGroundNormal(const hkbContext &context, const hkQsTransformf &worldFromModel,
                           const hkVector4f &raycastUp, hkVector4f &groundNormal) throw();
public:
  void alignWorldFromModelUpWithGroundNormal(const hkbContext &context, const hkVector4f &raycastUp,
                                             hkbGeneratorOutput &inOut, float alignWorldFromModelGain);
};

// src: PC_PDB_2019 0x141edac00
void hkbFootIkModifier::alignWorldFromModelUpWithGroundNormal(const hkbContext &context,
                                                              const hkVector4f &raycastUp,
                                                              hkbGeneratorOutput &inOut,
                                                              float alignWorldFromModelGain)
{
  if (alignWorldFromModelGain > 0.0f) {
    const hkQsTransformf &worldFromModel = inOut.getWorldFromModel();
    hkVector4f groundNormal = hkVector4f::getConstant<HK_QUADREAL_0>();
    computeGroundNormal(context, worldFromModel, raycastUp, groundNormal);

    hkVector4f modelUp;
    modelUp.setRotatedDir(worldFromModel.m_rotation, context.m_character->m_setup->m_data->m_modelUpMS);
    modelUp.normalize<3>();

    hkSimdFloat32 eps(0.001f);
    if (!groundNormal.allEqual<3>(modelUp, eps)) {
      hkQuaternionf rot;
      hkQuaternionUtil::_computeShortestRotation(modelUp, groundNormal, rot);
      if (rot.getAngleSr().getReal() > 0.0f) {
        hkVector4f axis;
        rot.getAxis(axis);
        rot.setAxisAngle(axis, rot.getAngleSr().getReal() * alignWorldFromModelGain);
        inOut.accessWorldFromModel().m_rotation.setMul(rot, inOut.getWorldFromModel().m_rotation);
      }
    }
  }
}
}   // namespace ns_hkbFootIkModifier_alignWorldFromModelUpWithGroundNormal
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
