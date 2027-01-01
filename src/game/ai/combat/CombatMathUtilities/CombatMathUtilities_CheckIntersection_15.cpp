// src: PC_PDB_2019 0x140965380
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include <math.h>
#include "BSTArray.h"
#include "NiPoint3.h"

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Capsule_5(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_5(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Capsule_5(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int uiiterations = 0; cResult == -1 && uiiterations < 20; ++uiiterations)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Capsule_5(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
