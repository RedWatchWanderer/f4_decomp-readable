// Functions of game/audio/TESAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140c915e0
namespace ns_lambda_b8533e12_operator_call {
// src: PC_PDB_2019 0x140c915e0

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

class BGSSoundCategory : public TESForm
{
public:
	char cPad20[0x4c - sizeof(TESForm)];
	float fCurrentMult;   // 0x4c  guess: name from use
};

class BGSSoundCategorySnapshot
{
public:
	float GetCategoryMult(BGSSoundCategory* apCategory) const;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct NoOpPreviousValueFunctor
	{
	};

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, Functor& arFunctor);

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

	__forceinline bool SetAtImpl(unsigned int uiHash, const Key& akKey, const Value& akValue)
	{
		NoOpPreviousValueFunctor kFunctor;
		while (!BSTScatterTableKernel_SetAt_TESAudio_3(this, this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			BSTScatterTableBase_Rehash_TESAudio_3(this);
		return true;
	}

	__forceinline bool SetAt(const Key& akKey, const Value& akValue, Key akHashKey)
	{
		return SetAtImpl(this->GetHash(akHashKey), akKey, akValue);
	}

};

namespace TESAudio
{
	namespace
	{
		struct SnapTransitionData
		{
			float fStep;     // guess: name from use
			float fTarget;   // guess: name from use
		};
	}
}

typedef BSTScatterTableEntry<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage> SnapEntry;
typedef BSTScatterTableTraits<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<BGSSoundCategory*>, BSTScatterTableHeapAllocator<SnapEntry>, 8> SnapTraits;
typedef BSTScatterTableBase<SnapTraits> SnapTable;

extern SnapTable lambda_b8533e12_operator_call_data;

// BSTScatterTableKernel<...SnapTransitionData...>::SetAt<NoOpPreviousValueFunctor> (the value type is file-local)
bool BSTScatterTableKernel_SetAt_TESAudio_3(BSTScatterTableKernel<SnapTraits>* apThis, SnapEntry* apEntries, unsigned int auiHash, BGSSoundCategory* const& akKey, const TESAudio::SnapTransitionData& akValue, BSTScatterTableKernel<SnapTraits>::NoOpPreviousValueFunctor& arFunctor);
// BSTScatterTableBase<...SnapTransitionData...>::Rehash
void BSTScatterTableBase_Rehash_TESAudio_3(BSTScatterTableBase<SnapTraits>* apThis);
extern const float real_3f800000;   // 1.0f

struct lambda_b8533e123c19b201f44378bca55b9501
{
	BSContainer::ForEachResult operator()(TESForm* apForm) const;

	BGSSoundCategorySnapshot*& rpSnapshot;
	const float& rfTime;
};

// src: PC_PDB_2019 0x140c915e0
BSContainer::ForEachResult lambda_b8533e123c19b201f44378bca55b9501::operator()(TESForm* apForm) const
{
	bool bDeleted = (apForm->iFormFlags >> 5) & 1;
	if (!bDeleted)
	{
		BGSSoundCategory* pcat = static_cast<BGSSoundCategory*>(apForm);
		float fMult = rpSnapshot ? rpSnapshot->GetCategoryMult(pcat) : real_3f800000;
		if (static_cast<BGSSoundCategory*>(apForm)->fCurrentMult != fMult)
		{
			TESAudio::SnapTransitionData newData;
			// __restrict (project rules allow it): tells cl the newData stores cannot alias the captured time,
			// so the post-RA scheduler hoists the fTarget store above subss/divss like the game.
			const float* __restrict pfTime = &rfTime;
			newData.fStep = (fMult - static_cast<BGSSoundCategory*>(apForm)->fCurrentMult) / *pfTime;
			newData.fTarget = fMult;
			lambda_b8533e12_operator_call_data.SetAt(pcat, newData, static_cast<BGSSoundCategory*>(apForm));
		}
	}
	return BSContainer::kContinue;
}
}   // namespace ns_lambda_b8533e12_operator_call

// @f4 0x140c91bd0
namespace ns_lambda_b8ce1088_operator_call {
struct AudioRefPoint {
    float x;
    float y;
    float z;
};

struct AudioObject {
    void** vtbl;
    char pad08[0xc8];
    float x;
    float y;
    float z;
};

struct AudioShape;

extern "C" float lambda_804b1305_operator_call(void* context, AudioShape* shape);

class AudioFunctor {
public:
    void* context;
    const AudioRefPoint* refPoint;
    const float* limit;

    bool operator()(AudioObject* obj) const;
};

// src: PC_PDB_2019 0x140c91bd0
bool AudioFunctor::operator()(AudioObject* obj) const
{
    float distance;
    AudioShape* shape = (AudioShape*)((void* (__fastcall*)(AudioObject*))obj->vtbl[0x5c])(obj);
    if (shape) {
        distance = lambda_804b1305_operator_call(context, shape);
    }
    else {
        __m128 delta;
        delta.m128_f32[0] = refPoint->x - obj->x;
        delta.m128_f32[1] = refPoint->y - obj->y;
        delta.m128_f32[2] = refPoint->z - obj->z;
        __m128 squared = _mm_mul_ps(delta, delta);
        __m128 shuffled = _mm_shuffle_ps(squared, squared, 0x99);
        squared = _mm_add_ss(squared, shuffled);
        shuffled = _mm_shuffle_ps(shuffled, shuffled, 0x55);
        squared = _mm_add_ss(squared, shuffled);
        distance = _mm_cvtss_f32(_mm_shuffle_ps(squared, squared, 0));
    }
    return distance <= *limit;
}
}   // namespace ns_lambda_b8ce1088_operator_call
