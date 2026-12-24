// Functions of shared/speedtree/BSTreeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x140694f80
namespace ns_BSTreeManager_dtor {
void BSTArrayBase_dtor(BSTArrayBase*);void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
template<class T,class Allocator>class BSTArray:public Allocator,public BSTArrayBase {public:~BSTArray(){if(this->data){this->Deallocate();this->size=0;}BSTArrayBase_dtor(this);BSTArrayHeapAllocator_dtor(this);}};
template<class T>class NiPointer {public:T* ptr;};class BSTreeNode;class BSLeafAnimNode;
template<> BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::~BSTArray();
template<> BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::~BSTArray();
class BSTreeManager;extern "C" BSTreeManager* BSTSingletonSDMBase_pinstanceS_25;
template<class T>class BSTSingletonSDMOpStaticBuffer{};
template<class T,template<class>class Op>class BSTSingletonSDM {public:~BSTSingletonSDM(){BSTSingletonSDMBase_pinstanceS_25=0;}};
class NiPoint2 {public:float x,y;};
class BSTreeManager:public BSTSingletonSDM<BSTreeManager,BSTSingletonSDMOpStaticBuffer> {public:
 bool bTreesEnabled,bTreeAnimationsEnabled,m_bForceFullDetail;class IQueryCullingCamera* pICamera;BSSpinLock kSkinnedLock,kTreeLock;
 BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator> kSkinnedTreeList;
 BSTArray<BSTreeNode*,BSTArrayHeapAllocator> kSortedVisibleTreeA;
 BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator> kTreeList;
 unsigned uiNumSkinnedTreesUpdated,uiNumTreesUpdated;NiPoint2 kWindDir;float fWindStrength,fLastUpdateTime,fLodDistSqr;
 void RemoveAllTrees();~BSTreeManager();
};
// src: PC_PDB_2019 0x140694f80
BSTreeManager::~BSTreeManager(){RemoveAllTrees();}
}   // namespace ns_BSTreeManager_dtor

// @f4 0x142bb78d0
namespace ns_atexit_fFlutterTurbulentC0 {
// src: PC_PDB_2019 0x142a548b0: fFlutterTurbulentC0. One definition, two functions: its dynamic initializer 0x142a548b0 and its atexit
// destructor 0x142bb78d0.
SettingT<INISettingCollection> fFlutterTurbulentC0("fFlutterTurbulentC0:Trees", 1.0f);
}   // namespace ns_atexit_fFlutterTurbulentC0

// @f4 0x142bb7910
namespace ns_atexit_fFlutterTurbulentC1 {
// src: PC_PDB_2019 0x142a54920: fFlutterTurbulentC1. One definition, two functions: its dynamic initializer 0x142a54920 and its atexit
// destructor 0x142bb7910.
SettingT<INISettingCollection> fFlutterTurbulentC1("fFlutterTurbulentC1:Trees", 3.0f);
}   // namespace ns_atexit_fFlutterTurbulentC1

// @f4 0x142bb7950
namespace ns_atexit_fFlutterTurbulentC2 {
// src: PC_PDB_2019 0x142a54990: fFlutterTurbulentC2. One definition, two functions: its dynamic initializer 0x142a54990 and its atexit
// destructor 0x142bb7950.
SettingT<INISettingCollection> fFlutterTurbulentC2("fFlutterTurbulentC2:Trees", 5.0f);
}   // namespace ns_atexit_fFlutterTurbulentC2

// @f4 0x142bb7990
namespace ns_atexit_fFlutterTurbulentC3 {
// src: PC_PDB_2019 0x142a54a00: fFlutterTurbulentC3. One definition, two functions: its dynamic initializer 0x142a54a00 and its atexit
// destructor 0x142bb7990.
SettingT<INISettingCollection> fFlutterTurbulentC3("fFlutterTurbulentC3:Trees", 7.0f);
}   // namespace ns_atexit_fFlutterTurbulentC3

// @f4 0x142bb79d0
namespace ns_atexit_fFlutterTurbulentSinC0 {
// src: PC_PDB_2019 0x142a54a70: fFlutterTurbulentSinC0. One definition, two functions: its dynamic initializer 0x142a54a70 and its atexit
// destructor 0x142bb79d0.
SettingT<INISettingCollection> fFlutterTurbulentSinC0("fFlutterTurbulentSinC0:Trees", 25.0f);
}   // namespace ns_atexit_fFlutterTurbulentSinC0

// @f4 0x142bb7a10
namespace ns_atexit_fFlutterTurbulentSinC1 {
// src: PC_PDB_2019 0x142a54ae0: fFlutterTurbulentSinC1. One definition, two functions: its dynamic initializer 0x142a54ae0 and its atexit
// destructor 0x142bb7a10.
SettingT<INISettingCollection> fFlutterTurbulentSinC1("fFlutterTurbulentSinC1:Trees", -0.1f);
}   // namespace ns_atexit_fFlutterTurbulentSinC1

// @f4 0x142bb7a50
namespace ns_atexit_fFlutterTurbulentSinC2 {
// src: PC_PDB_2019 0x142a54b50: fFlutterTurbulentSinC2. One definition, two functions: its dynamic initializer 0x142a54b50 and its atexit
// destructor 0x142bb7a50.
SettingT<INISettingCollection> fFlutterTurbulentSinC2("fFlutterTurbulentSinC2:Trees", 0.0f);
}   // namespace ns_atexit_fFlutterTurbulentSinC2

// @f4 0x142bb7a90
namespace ns_atexit_fFlutterTurbulentSinC3 {
// src: PC_PDB_2019 0x142a54bc0: fFlutterTurbulentSinC3. One definition, two functions: its dynamic initializer 0x142a54bc0 and its atexit
// destructor 0x142bb7a90.
SettingT<INISettingCollection> fFlutterTurbulentSinC3("fFlutterTurbulentSinC3:Trees", 0.25f);
}   // namespace ns_atexit_fFlutterTurbulentSinC3

// @f4 0x142bb7ad0
namespace ns_atexit_fUpdateBudget {
// src: PC_PDB_2019 0x142a54c30: fUpdateBudget. One definition, two functions: its dynamic initializer 0x142a54c30 and its atexit
// destructor 0x142bb7ad0.
SettingT<INISettingCollection> fUpdateBudget("fUpdateBudget:Trees", 1.5f);
}   // namespace ns_atexit_fUpdateBudget
