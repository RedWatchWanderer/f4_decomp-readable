// Functions of Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ec3d90
namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_isOk {
extern hkBool hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_hkaSplineCompressedAnimation_2(int);
extern hkBool hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_hkaSplineCompressedAnimation(int);
extern float hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy_hkaSplineCompressedAnimation_2(int);
extern float hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy_hkaSplineCompressedAnimation(int);
extern int hkError_messageWarning(int, const char *, const char *, int);
extern const char string_2322[], string_2323[], string_2324[],
    string_2325[], string_2326[];
class hkaSplineCompressedAnimation {
public:
  class TrackCompressionParams {
  public:
    float m_rotationTolerance, m_translationTolerance, m_scaleTolerance,
        m_floatingTolerance;
    unsigned short m_rotationDegree, m_translationDegree, m_scaleDegree,
        m_floatingDegree;
    unsigned char m_rotationQuantizationType, m_translationQuantizationType,
        m_scaleQuantizationType, m_floatQuantizationType;
    hkBool isOk() const;
  };
};
// src: PC_PDB_2019 0x141ec3d90
hkBool hkaSplineCompressedAnimation::TrackCompressionParams::isOk() const {
  const int translationQuantization = m_translationQuantizationType;
  bool quantization = hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_hkaSplineCompressedAnimation_2(translationQuantization) &&
                      hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_hkaSplineCompressedAnimation(m_rotationQuantizationType) &&
                      hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_hkaSplineCompressedAnimation_2(m_scaleQuantizationType) &&
                      hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_hkaSplineCompressedAnimation_2(m_floatQuantizationType);
  const float translationTolerance = m_translationTolerance;
  bool tolerances = translationTolerance >= 0 && !(m_rotationTolerance < 0) &&
                    !(m_scaleTolerance < 0) && !(m_floatingTolerance < 0);
  if (!(translationTolerance >= hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy_hkaSplineCompressedAnimation_2(translationQuantization))) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << string_2322;
    hkError_messageWarning(0xabba5a61, assertBuf, string_2323, 77);
  }
  if (m_scaleTolerance < hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy_hkaSplineCompressedAnimation_2(m_scaleQuantizationType)) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << string_2324;
    hkError_messageWarning(0xabba5a62, assertBuf, string_2323, 82);
  }
  if (m_floatingTolerance < hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy_hkaSplineCompressedAnimation_2(m_floatQuantizationType)) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << string_2325;
    hkError_messageWarning(0xabba5a63, assertBuf, string_2323, 87);
  }
  if (m_rotationTolerance <
      hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy_hkaSplineCompressedAnimation(m_rotationQuantizationType) * 0.16260162f) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << string_2326;
    hkError_messageWarning(0xabba5a64, assertBuf, string_2323, 98);
  }
  return quantization && tolerances;
}
}   // namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_isOk
