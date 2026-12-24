// Functions of Havok/behavior/utilities/variables/hkVariableTweakingHelper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f556b0
namespace ns_hkVariableTweakingHelper_ctor_hkFinishLoadedObjectFlag {
struct hkEmptyArray
{
    void Reset()
    {
        m_data = nullptr;
        m_size = 0;
        m_capacityAndFlags = 0x80000000;
    }

    void* m_data;               // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};
struct ArrayGroup
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    hkEmptyArray first;         // 0x48
    hkEmptyArray second;        // 0x58
    hkEmptyArray third;         // 0x68
    hkEmptyArray fourth;        // 0x78
};

// Makes the four arrays of the object empty.
ArrayGroup* hkVariableTweakingHelper_ctor(ArrayGroup* group)
{
    group->first.Reset();
    group->second.Reset();
    group->third.Reset();
    group->fourth.Reset();
    return group;
}
}   // namespace ns_hkVariableTweakingHelper_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f55700
namespace ns_hkVariableTweakingHelper_updateVariables {
struct hkbVariableValue {
  int m_value;
  template <class T> T get() const { return (T)m_value; }
  template <class T> void set(T value) { m_value = int(value); }
};
template <> inline bool hkbVariableValue::get<bool>() const { return m_value != 0; }
template <> inline float hkbVariableValue::get<float>() const {
  union {
    int bits;
    float value;
  } word;
  word.bits = m_value;
  return word.value;
}
template <> inline void hkbVariableValue::set<float>(float value) {
  union {
    int bits;
    float value;
  } word;
  word.value = value;
  m_value = word.bits;
}
class hkbVariableValueSet : public hkReferencedObject {
public:
  hkArray<hkbVariableValue> m_wordVariableValues;
  hkArray<hkVector4f> m_quadVariableValues;
};
class hkbBehaviorGraph {
public:
  char graphState[0x110];
  hkbVariableValueSet *m_variableValueSet;
};
class hkVariableTweakingHelper {
public:
  struct BoolVariableInfo {
    hkStringPtr m_name;
    hkBool m_value, m_tweakOn;
  };
  struct IntVariableInfo {
    hkStringPtr m_name;
    int m_value;
    hkBool m_tweakOn;
  };
  struct RealVariableInfo {
    hkStringPtr m_name;
    float m_value;
    hkBool m_tweakOn;
  };
  struct Vector4VariableInfo {
    hkStringPtr m_name;
    float m_x, m_y, m_z, m_w;
    hkBool m_tweakOn;
  };
  hkArray<BoolVariableInfo> m_boolVariableInfo;
  hkArray<IntVariableInfo> m_intVariableInfo;
  hkArray<RealVariableInfo> m_realVariableInfo;
  hkArray<Vector4VariableInfo> m_vector4VariableInfo;
  hkbBehaviorGraph *m_behavior;
  hkArray<int> m_boolIndices, m_intIndices, m_realIndices, m_vector4Indices;
  void updateVariables();
};

// src: PC_PDB_2019 0x141f55700
void hkVariableTweakingHelper::updateVariables() {
  for (int i = 0; i < m_boolVariableInfo.getSize(); ++i) {
    int index = m_boolIndices[i];
    if (m_boolVariableInfo[i].m_tweakOn)
      m_behavior->m_variableValueSet->m_wordVariableValues[index].set<bool>(m_boolVariableInfo[i].m_value);
    else
      m_boolVariableInfo[i].m_value = m_behavior->m_variableValueSet->m_wordVariableValues[index].get<bool>();
  }
  for (int i = 0; i < m_realVariableInfo.getSize(); ++i) {
    int index = m_realIndices[i];
    if (m_realVariableInfo[i].m_tweakOn)
      m_behavior->m_variableValueSet->m_wordVariableValues[index].set<float>(m_realVariableInfo[i].m_value);
    else
      m_realVariableInfo[i].m_value =
          m_behavior->m_variableValueSet->m_wordVariableValues[index].get<float>();
  }
  for (int i = 0; i < m_intVariableInfo.getSize(); ++i) {
    int index = m_intIndices[i];
    if (m_intVariableInfo[i].m_tweakOn)
      m_behavior->m_variableValueSet->m_wordVariableValues[index].set<int>(m_intVariableInfo[i].m_value);
    else
      m_intVariableInfo[i].m_value = m_behavior->m_variableValueSet->m_wordVariableValues[index].get<int>();
  }
  for (int i = 0; i < m_vector4VariableInfo.getSize(); ++i) {
    int index = m_vector4Indices[i];
    if (m_vector4VariableInfo[i].m_tweakOn) {
      hkVector4f value;
      value.set(m_vector4VariableInfo[i].m_x, m_vector4VariableInfo[i].m_y, m_vector4VariableInfo[i].m_z,
                m_vector4VariableInfo[i].m_w);
      hkbVariableValueSet &values = *m_behavior->m_variableValueSet;
      values.m_quadVariableValues[values.m_wordVariableValues[index].m_value] = value;
    } else {
      hkbVariableValueSet &values = *m_behavior->m_variableValueSet;
      const hkVector4f &value = values.m_quadVariableValues[values.m_wordVariableValues[index].m_value];
      m_vector4VariableInfo[i].m_x = value(0);
      m_vector4VariableInfo[i].m_y = value(1);
      m_vector4VariableInfo[i].m_z = value(2);
      m_vector4VariableInfo[i].m_w = value(3);
    }
  }
}
}   // namespace ns_hkVariableTweakingHelper_updateVariables

// @f4 0x141f55940
namespace ns_hkVariableTweakingHelper_getBoolVariableIndex {
extern uint64_t hkString_strCmp(uint64_t, uint64_t);

int hkVariableTweakingHelper_getBoolVariableIndex(int64_t *argument1,int64_t argument2)
{
  int value1;
  int value2;
  int64_t value3;

  if ((argument2 != 0) && (value2 = 0, 0 < (int)argument1[1])) {
    value3 = 0;
    do {
      value1 = (int)hkString_strCmp((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(value3 + *argument1) & 0xfffffffffffffffe));
      if (value1 == 0) {
        return value2;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x10;
    } while (value2 < (int)argument1[1]);
  }
  return -1;
}
}   // namespace ns_hkVariableTweakingHelper_getBoolVariableIndex

// @f4 0x141f559c0
namespace ns_hkVariableTweakingHelper_getIntVariableIndex {
extern uint64_t hkString_strCmp(uint64_t, uint64_t);

int hkVariableTweakingHelper_getIntVariableIndex(int64_t argument1,int64_t argument2)
{
  int value1;
  int value2;
  int64_t value3;

  if ((argument2 != 0) && (value2 = 0, 0 < *(int *)(argument1 + 0x18))) {
    value3 = 0;
    do {
      value1 = (int)hkString_strCmp((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(value3 + *(int64_t *)(argument1 + 0x10)) &
                                    0xfffffffffffffffe));
      if (value1 == 0) {
        return value2;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x10;
    } while (value2 < *(int *)(argument1 + 0x18));
  }
  return -1;
}
}   // namespace ns_hkVariableTweakingHelper_getIntVariableIndex

// @f4 0x141f55a40
namespace ns_hkVariableTweakingHelper_getRealVariableIndex {
extern uint64_t hkString_strCmp(uint64_t, uint64_t);

int hkVariableTweakingHelper_getRealVariableIndex(int64_t argument1,int64_t argument2)
{
  int value1;
  int value2;
  int64_t value3;

  if ((argument2 != 0) && (value2 = 0, 0 < *(int *)(argument1 + 0x28))) {
    value3 = 0;
    do {
      value1 = (int)hkString_strCmp((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(value3 + *(int64_t *)(argument1 + 0x20)) &
                                    0xfffffffffffffffe));
      if (value1 == 0) {
        return value2;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x10;
    } while (value2 < *(int *)(argument1 + 0x28));
  }
  return -1;
}
}   // namespace ns_hkVariableTweakingHelper_getRealVariableIndex

// @f4 0x141f55ac0
namespace ns_hkVariableTweakingHelper_getVector4VariableIndex {
extern uint64_t hkString_strCmp(uint64_t, uint64_t);

int hkVariableTweakingHelper_getVector4VariableIndex(int64_t argument1,int64_t argument2)
{
  int value1;
  int value2;
  int64_t value3;

  if ((argument2 != 0) && (value2 = 0, 0 < *(int *)(argument1 + 0x38))) {
    value3 = 0;
    do {
      value1 = (int)hkString_strCmp((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(value3 + *(int64_t *)(argument1 + 0x30)) &
                                    0xfffffffffffffffe));
      if (value1 == 0) {
        return value2;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x20;
    } while (value2 < *(int *)(argument1 + 0x38));
  }
  return -1;
}
}   // namespace ns_hkVariableTweakingHelper_getVector4VariableIndex

// @f4 0x141f55b40
namespace ns_hkVariableTweakingHelper_setTweakOn {
extern uint64_t hkVariableTweakingHelper_getBoolVariableIndex(void);
extern uint64_t hkVariableTweakingHelper_getIntVariableIndex(uint64_t, uint64_t);
extern uint64_t hkVariableTweakingHelper_getRealVariableIndex(uint64_t, uint64_t);
extern uint64_t hkVariableTweakingHelper_getVector4VariableIndex(uint64_t, uint64_t);

void hkVariableTweakingHelper_setTweakOn(int64_t *argument1,uint64_t argument2,uint8_t argument3)
{
  int value1;

  value1 = (int)hkVariableTweakingHelper_getBoolVariableIndex();
  if (value1 != -1) {
    *(uint8_t *)(*argument1 + 9 + (int64_t)value1 * 0x10) = argument3;
    return;
  }
  value1 = (int)hkVariableTweakingHelper_getRealVariableIndex((uint64_t)(argument1), (uint64_t)(argument2));
  if (value1 != -1) {
    *(uint8_t *)(argument1[4] + 0xc + (int64_t)value1 * 0x10) = argument3;
  }
  value1 = (int)hkVariableTweakingHelper_getIntVariableIndex((uint64_t)(argument1), (uint64_t)(argument2));
  if (value1 != -1) {
    *(uint8_t *)(argument1[2] + 0xc + (int64_t)value1 * 0x10) = argument3;
  }
  value1 = (int)hkVariableTweakingHelper_getVector4VariableIndex((uint64_t)(argument1), (uint64_t)(argument2));
  if (value1 != -1) {
    *(uint8_t *)((int64_t)value1 * 0x20 + 0x18 + argument1[6]) = argument3;
  }
  return;
}
}   // namespace ns_hkVariableTweakingHelper_setTweakOn

// @f4 0x141f55d80
namespace ns_hkArrayUtil_destruct_hkVariableTweakingHelper_BoolVariableInfo {
// src: PC_PDB_2019 0x141f55d80
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkUnnamedElement
{
public:
	hkStringPtr m_name;
	unsigned __int64 m_rest;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~hkUnnamedElement();
}

template void hkArrayUtil::destruct<hkUnnamedElement>(hkUnnamedElement* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkVariableTweakingHelper_BoolVariableInfo

// @f4 0x141f55dc0
namespace ns_hkArrayUtil_destruct_hkVariableTweakingHelper_IntVariableInfo {
// src: PC_PDB_2019 0x141f55dc0
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkUnnamedElement
{
public:
	hkStringPtr m_name;
	unsigned __int64 m_rest;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~hkUnnamedElement();
}

template void hkArrayUtil::destruct<hkUnnamedElement>(hkUnnamedElement* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkVariableTweakingHelper_IntVariableInfo

// @f4 0x141f55e00
namespace ns_hkArrayUtil_destruct_hkVariableTweakingHelper_RealVariableInfo {
// src: PC_PDB_2019 0x141f55e00
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkUnnamedElement
{
public:
	hkStringPtr m_name;
	unsigned __int64 m_rest;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~hkUnnamedElement();
}

template void hkArrayUtil::destruct<hkUnnamedElement>(hkUnnamedElement* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkVariableTweakingHelper_RealVariableInfo

// @f4 0x141f55e40
namespace ns_hkArrayUtil_destruct_hkVariableTweakingHelper_Vector4VariableInfo {
typedef int hkBool;

// A plain pointer to a constant string; its destructor lives in another unit.
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_pString;           // 0x00
};

namespace hkTrait {

template <int N> struct TraitBool
{
};

}

namespace hkVariableTweakingHelper {

struct Vector4VariableInfo
{
    hkStringPtr m_name;              // 0x00
    float m_x;                       // 0x08
    float m_y;                       // 0x0c
    float m_z;                       // 0x10
    float m_w;                       // 0x14
    hkBool m_tweakOn;                // 0x18
};

}

class hkArrayUtil
{
public:
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);

    int m_dummy;                     // 0x00
};

// Destroys n elements in place, newest first.
template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}

template void hkArrayUtil::destruct<hkVariableTweakingHelper::Vector4VariableInfo>(
    hkVariableTweakingHelper::Vector4VariableInfo* t, int n, hkTrait::TraitBool<0>);
}   // namespace ns_hkArrayUtil_destruct_hkVariableTweakingHelper_Vector4VariableInfo
