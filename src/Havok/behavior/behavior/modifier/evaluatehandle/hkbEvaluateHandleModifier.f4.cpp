// Functions of Havok/behavior/behavior/modifier/evaluatehandle/hkbEvaluateHandleModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141ed2c10
namespace ns_hkbEvaluateHandleModifier_dtor {
// src: Havok (hkBaseObject)
class hkBaseObject
{
public:
	virtual ~hkBaseObject() {}
};

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject : public hkBaseObject
{
public:
	virtual void Unk01();
	virtual void Unk02();
	virtual void deleteThisReferencedObject() const;   // slot 3

	void removeReference() const
	{
		if (m_memSizeAndFlags != 0)
		{
			long oldValue;
			long newValue;
			do
			{
				oldValue = m_countAndSize;
				newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
			} while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
			if ((short)newValue == 0)
				deleteThisReferencedObject();
		}
	}

	union
	{
		mutable volatile long m_countAndSize;
		struct
		{
			short m_referenceCount;
			unsigned short m_memSizeAndFlags;
		};
	};
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
	~hkRefPtr()
	{
		if (m_pntr)
			m_pntr->removeReference();
		m_pntr = 0;
	}

	T* m_pntr;
};

class hkLocalFrame;
class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
	hkLocalFrame* m_frame;
	hkRefPtr<hkReferencedObject> m_rigidBody;
	hkbCharacter* m_character;
	short m_animationBoneIndex;
};

class hkbNode
{
public:
	virtual ~hkbNode();

	char pad008[0x50];
};

class hkbModifier : public hkbNode
{
};

class hkbEvaluateHandleModifier : public hkbModifier
{
public:
	virtual ~hkbEvaluateHandleModifier();

	hkRefPtr<hkbHandle> m_handle;
	__m128 m_handlePositionOut;
	__m128 m_handleRotationOut;
	bool m_isValidOut;
	float m_extrapolationTimeStep;
	float m_handleChangeSpeed;
	signed char m_handleChangeMode;
	hkbHandle m_oldHandle;
	__m128 m_oldHandlePosition;
	__m128 m_oldHandleRotation;
	float m_timeSinceLastModify;
	bool m_smoothlyChangingHandles;
};

// src: PC_PDB_2019 0x141ed2c10
hkbEvaluateHandleModifier::~hkbEvaluateHandleModifier()
{
}
}   // namespace ns_hkbEvaluateHandleModifier_dtor

// @f4 0x141ed2e80
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbEvaluateHandleModifier_modify {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkbPhysicsInterface;
class hkbCharacter;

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
};

class hkbContext {
public:
  hkbCharacter *m_character;
  hkbPhysicsInterface *getPhysicsInterface() const;
};

class hkbHandle : public hkReferencedObject {
public:
  void getExtrapolatedWorldFromHandle(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle,
                                      float timeStep) const;
  void getWorldFromHandleTransform(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle,
                                   const hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> *characterOutputs) const;
  static bool areHandlesSame(const hkbHandle &a, const hkbHandle &b);
  __forceinline void operator=(const hkbHandle &handle) {
    m_frame = handle.m_frame;
    m_rigidBody = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
  }
  const void *m_frame;
  hkRefPtr<hkReferencedObject> m_rigidBody;
  hkbCharacter *m_character;
  hkInt16 m_animationBoneIndex;
};

class hkbEvaluateHandleModifier : public hkReferencedObject {
public:
  virtual void modify(const hkbContext &context, hkbGeneratorOutput &inOut);

  char m_pad[0x58 - 0x10];
  hkRefPtr<hkbHandle> m_handle;
  hkVector4f m_handlePositionOut;
  hkQuaternionf m_handleRotationOut;
  hkBool m_isValidOut;
  float m_extrapolationTimeStep;
  float m_handleChangeSpeed;
  hkInt8 m_handleChangeMode;
  hkbHandle m_oldHandle;
  hkVector4f m_oldHandlePosition;
  hkQuaternionf m_oldHandleRotation;
  float m_timeSinceLastModify;
  hkBool m_smoothlyChangingHandles;

private:
  __forceinline void clearOldHandle() {
    m_oldHandle.m_frame = 0;
    m_oldHandle.m_rigidBody = (hkReferencedObject *)0;
    m_oldHandle.m_character = 0;
    m_oldHandle.m_animationBoneIndex = -1;
  }
};

// src: PC_PDB_2019 0x141ed2e80
void hkbEvaluateHandleModifier::modify(const hkbContext &context, hkbGeneratorOutput &inOut) {
  hkbHandle *handle = m_handle;
  if (handle && (handle->m_rigidBody || handle->m_character)) {
    hkTransformf worldFromHandle;
    if (m_handle->m_rigidBody && m_extrapolationTimeStep > 0.0f) {
      handle->getExtrapolatedWorldFromHandle(context.getPhysicsInterface(), worldFromHandle,
                                             m_extrapolationTimeStep);
    } else if (handle->m_character == context.m_character && inOut.m_tracks->m_numTracks > 2 &&
               !(inOut.m_tracks->m_trackHeaders[2].m_flags & 0x10)) {
      hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> characterOutputs;
      characterOutputs.insert(handle->m_character, &inOut);
      m_handle->getWorldFromHandleTransform(context.getPhysicsInterface(), worldFromHandle, &characterOutputs);
    } else {
      handle->getWorldFromHandleTransform(context.getPhysicsInterface(), worldFromHandle, 0);
    }
    if (m_handleChangeMode == 0) {
      m_smoothlyChangingHandles = false;
      clearOldHandle();
      m_handlePositionOut = worldFromHandle.getTranslation();
      m_handleRotationOut.set(worldFromHandle.getRotation());
    } else {
      hkbHandle *oldHandle = &m_oldHandle;
      if (!oldHandle->m_rigidBody && !oldHandle->m_character) {
        *oldHandle = *m_handle;
      }
      bool same = hkbHandle::areHandlesSame(*oldHandle, *m_handle);
      if (same && !m_smoothlyChangingHandles) {
        m_handlePositionOut = worldFromHandle.getTranslation();
        m_handleRotationOut.set(worldFromHandle.getRotation());
      } else {
        hkVector4f diff;
        diff.setSub(worldFromHandle.getTranslation(), m_oldHandlePosition);
        float len = diff.length<3>().getReal();
        float maxStep = m_timeSinceLastModify * m_handleChangeSpeed;
        float step = hkMath::min2(maxStep, len);
        if (hkMath::equal(len, step, 1e-3f)) {
          m_handlePositionOut = worldFromHandle.getTranslation();
          m_handleRotationOut.set(worldFromHandle.getRotation());
          m_smoothlyChangingHandles = false;
        } else {
          hkVector4f dir = diff;
          dir.normalize<3>();
          m_handlePositionOut.setAddMul(m_oldHandlePosition, dir, hkSimdFloat32(step));
          hkQuaternionf target;
          target.set(worldFromHandle.getRotation());
          hkSimdFloat32 t = hkSimdFloat32(step / len);
          m_handleRotationOut.setSlerp(m_oldHandleRotation, target, t);
          m_smoothlyChangingHandles = true;
        }
        if (!same) {
          *oldHandle = *m_handle;
        }
      }
    }
    m_oldHandlePosition = m_handlePositionOut;
    m_oldHandleRotation = m_handleRotationOut;
    m_isValidOut = true;
  } else {
    m_isValidOut = false;
    m_smoothlyChangingHandles = false;
    clearOldHandle();
  }
  m_timeSinceLastModify = 0.0f;
}
}   // namespace ns_hkbEvaluateHandleModifier_modify
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
