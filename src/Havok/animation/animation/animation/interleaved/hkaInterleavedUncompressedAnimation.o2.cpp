// Functions of Havok/animation/animation/animation/interleaved/hkaInterleavedUncompressedAnimation in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fa0f70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaInterleavedUncompressedAnimation_ctor_hkaAnimation {
// src: layouts from PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout, virtual names from the PDB type stream; function body rebuilt from the listing and PDB layouts (not ported from SDK source)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkaAnimatedReferenceFrame;
class hkaAnimation;
class hkaAnnotationTrack;
class hkaInterleavedUncompressedAnimation;
class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType {};   // enumerators are not in the PDB facts
    // virtual slots 4-9 from PC_PDB_2019 (tools\pdb_types.py --show hkaAnimation)
    virtual void sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const = 0;
    virtual void samplePartialTracks(float time, unsigned int maxNumTransformTracks, hkQsTransformf* transformTracksOut, unsigned int maxNumFloatTracks, float* floatTracksOut) const;
    virtual void sampleIndividualTransformTracks(float time, const short* tracks, unsigned int numTracks, hkQsTransformf* transformOut) const = 0;
    virtual void sampleIndividualFloatTracks(float time, const short* tracks, unsigned int numTracks, float* out) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
protected:
    hkaAnimation(hkaAnimation const & that) throw();   // callee 0x141a61680
public:
    hkEnum<hkaAnimation::AnimationType,int> m_type;   // 0x10
    float m_duration;   // 0x14
    int m_numberOfTransformTracks;   // 0x18
    int m_numberOfFloatTracks;   // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;   // 0x20
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;   // 0x28
};
class hkaInterleavedUncompressedAnimation : public hkaAnimation
{
public:
    // virtual list not emitted: base hkaAnimation: slot 4 (+0x20) holds __atonexitinit, not a hkaAnimation member (folded code or pure virtual)
    hkaInterleavedUncompressedAnimation(hkaAnimation const & that) throw();   // the target
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_transforms;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_floats;   // 0x48
};
class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    enum hkaReferenceFrameTypeEnum {};   // enumerators are not in the PDB facts
    // virtual list not emitted: slot 4 (+0x20) holds __atonexitinit, not a hkaAnimatedReferenceFrame member (folded code or pure virtual)
    hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum,signed char> m_frameType;   // 0x10
};
class hkaAnnotationTrack
{
public:
    struct Annotation;
    // havok/source/animation/animation/animation/hkaannotationtrack.h:32  (size 0x10)
    struct Annotation
    {
        float m_time;   // 0x0
        hkStringPtr m_text;   // 0x8
    };
    hkStringPtr m_trackName;   // 0x0
    hkArray<hkaAnnotationTrack::Annotation,hkContainerHeapAllocator> m_annotations;   // 0x8
};

// src: rebuilt from the listing and PDB layouts
hkaInterleavedUncompressedAnimation::hkaInterleavedUncompressedAnimation(const hkaAnimation& anim) throw()
    : hkaAnimation(anim)
{
    m_type = (hkaAnimation::AnimationType)1;
    const int numFrames = anim.getNumOriginalFrames();
    m_transforms.setSize(numFrames * m_numberOfTransformTracks);
    m_floats.setSize(numFrames * m_numberOfFloatTracks);

    hkSimdFloat32 duration; duration.setFromFloat(m_duration);

    hkSimdFloat32 inv; inv.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(hkSimdFloat32::fromInt32(numFrames - 1));
    for (int i = 0; i < numFrames; i++)
    {
        hkSimdFloat32 fi; fi.setFromInt32(i);
        hkSimdFloat32 t = fi * duration * inv;
        hkReal* floatsOut = m_numberOfFloatTracks ? &m_floats[i * m_numberOfFloatTracks] : 0;
        anim.sampleTracks(t.getReal(), &m_transforms[i * m_numberOfTransformTracks], floatsOut);
    }
    for (int i = 0; i < m_transforms.getSize(); i++)
    {
        m_transforms[i].m_rotation.normalize();
    }
}


}   // namespace ns_hkaInterleavedUncompressedAnimation_ctor_hkaAnimation
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fa1930
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaInterleavedUncompressedAnimation_sampleIndividualFloatTracks {
// src: PC_PDB_2019 0x141fa1930
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType {};
    virtual void sampleTracks(hkReal time, hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const = 0;
    virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut, hkReal* floatTracksOut2) const = 0;
    virtual void sampleIndividualTransformTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks, hkQsTransformf* transformOut) const = 0;
    virtual void sampleIndividualFloatTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks, hkReal* out) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    inline void getFrameAndDelta(hkReal time, hkUint32& frameOut, hkReal& deltaOut) const;
    hkEnum<hkaAnimation::AnimationType,int> m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;
};
class hkaInterleavedUncompressedAnimation : public hkaAnimation
{
public:
    virtual void sampleTracks(hkReal time, hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const;
    virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut, hkReal* floatTracksOut2) const;
    virtual void sampleIndividualTransformTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks, hkQsTransformf* transformOut) const;
    virtual void sampleIndividualFloatTracks(float time, short const* tracks, unsigned int numTracks, float* floatTracksOut) const;
    virtual int getSizeInBytes() const;
    virtual int getNumOriginalFrames() const;
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_transforms;
    hkArray<float,hkContainerHeapAllocator> m_floats;
};

// src: Havok 2014 hkaAnimation.inl:22
inline void hkaAnimation::getFrameAndDelta(hkReal time, hkUint32& frameOut, hkReal& deltaOut) const
{
    const hkUint32 maxFrameIndex = getNumOriginalFrames() - 1;
    const hkSimdReal t = hkSimdReal::fromFloat(time);
    hkSimdReal frameFloat;
    hkSimdReal d; d.load<1>(&m_duration);
    hkSimdReal q = t / d;
    frameFloat.setFromInt32((hkInt32)maxFrameIndex);
    frameFloat.mul(q);
    frameFloat.zeroIfFalse(d.greaterZero());
    hkSimdReal floorFrame;
    floorFrame.setFloor(frameFloat);
    floorFrame.storeSaturateInt32((hkInt32*)&frameOut);
    if (frameOut > maxFrameIndex - 1)
    {
        frameOut = maxFrameIndex - 1;
        deltaOut = hkReal(1);
        return;
    }
    hkSimdReal clampedDelta;
    clampedDelta.setClampedZeroOne(frameFloat - floorFrame);
    deltaOut = clampedDelta.getReal();
}

void hkaInterleavedUncompressedAnimation::sampleIndividualFloatTracks(float time, const short* tracks, unsigned int numTracks, float* floatTracksOut) const
{
    const hkaInterleavedUncompressedAnimation* self = this;
    hkUint32 frameIndex;
    hkReal deltaR = time;
    {
        const hkUint32 maxFrameIndex = self->getNumOriginalFrames() - 1;
        const hkSimdReal t = hkSimdReal::fromFloat(deltaR);
        hkSimdReal d; d.load<1>(&self->m_duration);
        hkSimdReal q = t / d;
        hkSimdReal frameFloat;
        frameFloat.setFromInt32((hkInt32)maxFrameIndex);
        frameFloat.mul(q);
        frameFloat.zeroIfFalse(d.greaterZero());
        hkSimdReal floorFrame;
        floorFrame.setFloor(frameFloat);
        floorFrame.storeSaturateInt32((hkInt32*)&frameIndex);
        if (frameIndex > maxFrameIndex - 1)
        {
            frameIndex = maxFrameIndex - 1;
            time = hkReal(1);
        }
        else
        {
            hkSimdReal clampedDelta;
            clampedDelta.setClampedZeroOne(frameFloat - floorFrame);
            time = clampedDelta.getReal();
        }
    }
    const hkSimdReal delta = hkSimdReal::fromFloat(time);
    for (hkUint32 i = 0; i < numTracks; i++)
    {
        hkInt16 track = tracks[i];
        if (track >= 0 && track < self->m_numberOfFloatTracks)
        {
            const float* f = self->m_floats.begin() + frameIndex * self->m_numberOfFloatTracks;
            hkSimdReal a; a.load<1>(&f[track]);
            hkSimdReal b; b.load<1>(&f[track + self->m_numberOfFloatTracks]);
            hkSimdReal r = b - a; r.mul(delta); r.add(a);
            r.store<1>(&floatTracksOut[i]);
        }
    }
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_sampleIndividualFloatTracks
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fa1ad0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkaInterleavedUncompressedAnimation_transformTrack {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject {
public:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    const hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack> m_annotationTracks;
};
class hkaInterleavedUncompressedAnimation : public hkaAnimation {
public:
    hkArray<hkQsTransformf> m_transforms;
    void transformTrack(int track, const hkQsTransformf& transform);
};

// src: PC_PDB_2019 0x141fa1ad0
void hkaInterleavedUncompressedAnimation::transformTrack(int track, const hkQsTransformf& transform)
{
    const int numFrames = m_transforms.getSize() / m_numberOfTransformTracks;
    for (int frame = 0; frame < numFrames; ++frame) {
        const int stride = m_numberOfTransformTracks;
        hkQsTransformf* samples = m_transforms.begin();
        const int writeIndex = frame * stride + track;
        const hkLong readIndex = static_cast<hkLong>(frame) * stride + track;
        const hkQsTransformf original = samples[readIndex];
        samples[writeIndex].setMul(transform, original);
    }
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_transformTrack
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
