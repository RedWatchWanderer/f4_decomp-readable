// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x140200590
namespace ns_lambda_7cb17451_operator_call {
struct MarkerPoint {
  float x, y, z;
  MarkerPoint() {}
  MarkerPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  MarkerPoint &operator=(const MarkerPoint &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
struct __declspec(align(16)) MarkerVector : MarkerPoint {
  MarkerVector(float a, float b, float c) : MarkerPoint(a, b, c) {}
  MarkerVector(const MarkerPoint &p) : MarkerPoint(p.x, p.y, p.z) {}
  MarkerVector(__m128 v) { _mm_store_ps(&x, v); }
  MarkerVector operator+(const MarkerVector &p) const {
    return _mm_add_ps(packed(), p.packed());
  }
  MarkerVector operator*(float a) const {
    return _mm_mul_ps(packed(), _mm_set1_ps(a));
  }
  __m128 packed() const { return _mm_load_ps(&x); }
};
struct __declspec(align(16)) MarkerMatrix {
  float rotation[3][4];
  MarkerVector operator*(const MarkerPoint &v) const {
    return MarkerVector(
        v.x * rotation[0][0] + v.y * rotation[1][0] + v.z * rotation[2][0],
        v.x * rotation[0][1] + v.y * rotation[1][1] + v.z * rotation[2][1],
        v.x * rotation[0][2] + v.y * rotation[1][2] + v.z * rotation[2][2]);
  }
};
struct MarkerTransform {
  MarkerMatrix rotation;
  MarkerPoint translation;
  float scale;
  MarkerPoint apply(const MarkerPoint &v) const {
    return (rotation * v) * scale + MarkerVector(translation);
  }
  MarkerVector NiTransform_operator_mul_NiPoint3(const MarkerPoint &) const;
};
struct MarkerNode {
  char sceneState[0x70];
  MarkerTransform world;
};
struct SceneOwner;
struct SceneOwnerMethods {
  void *baseMethods[4];
  MarkerNode *(*getNode)(SceneOwner *);
};
struct SceneOwner {
  SceneOwnerMethods *methods;
};
struct MarkerForm {
  char formState[0x1a];
  unsigned char type;
};
struct MarkerActor : MarkerForm {
  enum { FormType = 65 };
};
struct Marker {
  void *methods;
  void *parentName;
  void *type;
  float orientation[4];
  MarkerPoint position;
};
struct MarkerSearch {
  bool *present;
  SceneOwner **owner;
  MarkerForm **reference;
  MarkerTransform *transform;
  MarkerPoint *point;
  float *closestSquared;
  unsigned *exclude;
  bool *found;
  unsigned *closestType;
};
extern void *FixedStrings_strWorkshopPowerInputString;
extern void *FixedStrings_strWorkshopPowerOutputString;
extern void *FixedStrings_strWorkshopSnapPointString;
void *BSFixedString_QString(void **);
MarkerNode *BSConnectPoint_Parent_FindParent(Marker *, MarkerNode *, void *, MarkerNode *);
unsigned lambda_7cb17451_operator_call(MarkerSearch *search, Marker *const &marker) {
  unsigned kind = marker->type == FixedStrings_strWorkshopPowerInputString   ? 1
                  : marker->type == FixedStrings_strWorkshopPowerOutputString ? 2
                                                  : 0;
  if (kind || marker->type == FixedStrings_strWorkshopSnapPointString) {
    *search->present = true;
    MarkerNode *root = (*search->owner)->methods->getNode(*search->owner);
    MarkerForm *form = *search->reference;
    MarkerActor *actor = form->type == MarkerActor::FormType
                             ? static_cast<MarkerActor *>(form)
                             : 0;
    MarkerPoint world;
    if (actor && root) {
      MarkerNode *parent =
          BSConnectPoint_Parent_FindParent(marker, root, BSFixedString_QString(&marker->parentName), 0);
      if (parent)
        world = parent->world.NiTransform_operator_mul_NiPoint3(marker->position);
    } else
      world = search->transform->apply(marker->position);
    const MarkerPoint &point = *search->point;
    float dx = point.x - world.x;
    float dy = point.y - world.y;
    float dz = point.z - world.z;
    float distance = dx * dx + dy * dy + dz * dz;
    if (distance < *search->closestSquared &&
        (!kind || kind != *search->exclude)) {
      *search->found = true;
      *search->closestType = kind;
      *search->closestSquared = distance;
    }
  }
  return 1;
}
}   // namespace ns_lambda_7cb17451_operator_call

// @f4 0x140200b50
namespace ns_SplineUtils_UpdateSpline_Workshop {
// Three-component vector.
struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    Point3 operator+(const Point3& other) const { return Point3(x + other.x, y + other.y, z + other.z); }
    Point3 operator-(const Point3& other) const { return Point3(x - other.x, y - other.y, z - other.z); }
    Point3 operator*(float scale) const { return Point3(x * scale, y * scale, z * scale); }
    float SquaredLength() const { return x * x + y * y + z * z; }
};

struct Path;
struct SceneNode;
struct ProcessManager;
struct Linker;

// Reference placed between two path points.
class SpanReference
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void SetFlags(uint32_t flags);

    char unk08[0xf8];
    SceneNode* node;
};

extern float fWorkshopWireMaxLength_uValue_str; // longest span
extern float fWorkshopSplineMinSlack_uValue_str; // scale of a zero-length span
extern float fWorkshopSplineMaxSlack_uValue_str; // scale of the longest span
extern ProcessManager* TaskQueueInterface_pInstance;

void SplineUtils_GetSplineSnapPointLocation(Path* path, uint32_t index, Point3* point);
void TESObjectREFR_SetLocationOnReference(SpanReference* reference, const Point3* position);
void ExtraDataList_SetBendableSplineInfo(SceneNode* node, void* unused, float* scale, Point3* extent, void* data);
void TaskQueueInterface_QueueRebuildBendableSpline(ProcessManager* manager, SpanReference* reference, bool update, void* data);
bool Workshop_CheckSplineIntersections(Linker* linker, SpanReference* reference, Path* first, Path* second);
bool Workshop_IsSplineValid(SpanReference* reference);

// Centres the reference between the two path points, scales it by the span length and links it.
bool SplineUtils_UpdateSpline(Linker* linker, SpanReference* reference, Path* first, uint32_t firstIndex, Path* second,
                   uint32_t secondIndex)
{
    Point3 start;
    SplineUtils_GetSplineSnapPointLocation(first, firstIndex, &start);
    Point3 end;
    SplineUtils_GetSplineSnapPointLocation(second, secondIndex, &end);
    Point3 center = (start + end) * 0.5f;
    TESObjectREFR_SetLocationOnReference(reference, &center);
    Point3 delta = end - start;
    Point3 extent = delta * 0.5f;
    float squaredLength = delta.SquaredLength();
    float squaredLimit = fWorkshopWireMaxLength_uValue_str * fWorkshopWireMaxLength_uValue_str;
    if (squaredLength >= squaredLimit)
        squaredLength = squaredLimit;
    float ratio = 1.0f;
    if (squaredLimit != 0.0f)
        ratio = 1.0f - (squaredLimit - squaredLength) / squaredLimit;
    float scale = (fWorkshopSplineMaxSlack_uValue_str - fWorkshopSplineMinSlack_uValue_str) * ratio + fWorkshopSplineMinSlack_uValue_str;
    ExtraDataList_SetBendableSplineInfo(reference->node, 0, &scale, &extent, 0);
    TaskQueueInterface_QueueRebuildBendableSpline(TaskQueueInterface_pInstance, reference, true, 0);
    reference->SetFlags(0x80000000);
    return !(linker && Workshop_CheckSplineIntersections(linker, reference, first, second)) && Workshop_IsSplineValid(reference);
}
}   // namespace ns_SplineUtils_UpdateSpline_Workshop
