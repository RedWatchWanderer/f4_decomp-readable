// Functions of game/ai/combat/CombatArea in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <string.h>
#include <windows.h>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <float.h>
#include "BSFixedString.h"
#include <type_traits>

// @f4 0x140ffb2d0
namespace ns_CombatArea_lambda_3917b636_operator_call {
struct Object;

// Receives the forwarded events.
struct EventSource
{
    void BSResource_Streamer_RescheduleEntry_NiNode(Object* object, uint32_t value);
};

struct Manager
{
    uint8_t               unk000[0x200];
    EventSource source; // 0x200
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BSModelDB;

struct Event
{
    uint32_t value; // 0x00
};

// Forwards the event to the manager when the object is set; always returns false.
bool CombatArea_lambda_3917b636_operator_call(const Event* event, Object* const* object)
{
    if (*object)
    {
        BSTSingletonSDMBase_pinstanceS_BSModelDB->source.BSResource_Streamer_RescheduleEntry_NiNode(*object, event->value);
    }
    return false;
}
}   // namespace ns_CombatArea_lambda_3917b636_operator_call

// @f4 0x140ffb320
namespace ns_CombatArea_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatArea_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatArea_lambda_4b841932_operator_call

// @f4 0x140ffb3a0
namespace ns_CombatArea_dtor {
struct DispatchObject { const void* dispatch; };
extern const char CombatArea_vftable[];
void CombatObjectBase_dtor(DispatchObject* self);

void CombatArea_dtor(DispatchObject* self)
{
    self->dispatch = CombatArea_vftable;
    CombatObjectBase_dtor(self);
}
}   // namespace ns_CombatArea_dtor

// @f4 0x140ffb3c0
namespace ns_CombatArea_Update {
class CombatArea;

// src: RTTI (slot 12 of CombatArea's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatArea_Update(CombatArea* object)
{
}
}   // namespace ns_CombatArea_Update

// @f4 0x140ffb3d0
namespace ns_CombatArea_SaveGame {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct CombatAreaBaseSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(CombatAreaBaseSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void CombatAreaBaseWrite(CombatAreaBaseSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

void BGSSaveGameBuffer_SaveFormID_TESForm(CombatAreaBaseSaveBuffer* buffer, void* form, int unk);  // writes a form reference
void BGSSaveGameBuffer_SaveDataEndian(CombatAreaBaseSaveBuffer* buffer, const void* data, uint32_t size, uint32_t writeSize, int unk);  // writes raw bytes
void AITimer_SaveGame(void* value, CombatAreaBaseSaveBuffer* buffer);  // saves the member at +0x20

// src: RTTI (.?AVCombatArea@@, a CombatObject); fields from this function
struct CombatAreaSaveView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;        // 18
    uint8_t unk20[8];   // 20
    uint32_t unk28;     // 28
    uint8_t unk2C;      // 2C
    uint8_t unk2D;      // 2D
};

void CombatObjectT_SaveGame_CombatObject(CombatAreaSaveView* area, CombatAreaBaseSaveBuffer* buffer);  // the base object's save

// src: RTTI (slot 3 of CombatArea's vtable); the function's name is not known. Saves the base object, the form at
// +0x18, the 4 bytes at +0x28, the bytes at +0x2C and +0x2D, then the member at +0x20.
void CombatArea_SaveGame(CombatAreaSaveView* area, CombatAreaBaseSaveBuffer* buffer)
{
    CombatObjectT_SaveGame_CombatObject(area, buffer);
    BGSSaveGameBuffer_SaveFormID_TESForm(buffer, area->unk18, 0);
    BGSSaveGameBuffer_SaveDataEndian(buffer, &area->unk28, 4, 4, 0);
    CombatAreaBaseWrite(buffer, area->unk2C);
    CombatAreaBaseWrite(buffer, area->unk2D);
    AITimer_SaveGame(area->unk20, buffer);
}
}   // namespace ns_CombatArea_SaveGame

// @f4 0x140ffb490
namespace ns_CombatArea_LoadGame {
class AreaBaseLoadBuffer;
void BGSLoadGameBuffer_LoadFormID(AreaBaseLoadBuffer* buffer, uint32_t* formID);                               // reads a form ID
void BGSLoadGameBuffer_LoadDataEndian(AreaBaseLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void AITimer_LoadGame(void* value, AreaBaseLoadBuffer* buffer);                                   // loads the member at +0x20
void* TESForm_GetFormByNumericID(uint32_t formID);                                                          // TESForm::GetFormByID

// src: RTTI (.?AVCombatArea@@, a CombatObject); fields from this function
struct CombatAreaLoadView {
    void* vtable;
    void* unk08;
    void* unk10;        // 10 (cleared on load)
    void* unk18;        // 18 (a form)
    uint8_t unk20[8];   // 20
    uint32_t unk28;     // 28
    uint8_t unk2C;      // 2C
    uint8_t unk2D;      // 2D
};

void CombatObjectT_LoadGame_CombatObject(CombatAreaLoadView* area, AreaBaseLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatArea's vtable); the function's name is not known. Loads the base object, clears +0x10,
// then reads the form at +0x18 (as an ID), the value at +0x28, the bytes at +0x2C and +0x2D and the member at +0x20.
void CombatArea_LoadGame(CombatAreaLoadView* area, AreaBaseLoadBuffer* buffer)
{
    CombatObjectT_LoadGame_CombatObject(area, buffer);
    area->unk10 = 0;
    {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(buffer, &formID);
        area->unk18 = TESForm_GetFormByNumericID(formID);
    }
    BGSLoadGameBuffer_LoadDataEndian(buffer, &area->unk28, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &area->unk2C, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &area->unk2D, 1, 1);
    AITimer_LoadGame(area->unk20, buffer);
}
}   // namespace ns_CombatArea_LoadGame

// @f4 0x140ffb530
namespace ns_CombatArea_FinishLoadGame {
class CombatArea;

// src: RTTI (slot 14 of CombatArea's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatArea_FinishLoadGame(CombatArea* object)
{
}
}   // namespace ns_CombatArea_FinishLoadGame

// @f4 0x140ffb540
namespace ns_CombatArea_GetShapeID {
// CombatArea_GetShapeID: reads a global word.
// src: reasoned â€” movzx of a DAT_-bound global.
extern "C" unsigned short usCombatAreaShapeIDConst;
unsigned short CombatArea_GetShapeID(void* self) { return usCombatAreaShapeIDConst; }
}   // namespace ns_CombatArea_GetShapeID

// @f4 0x140ffb550
namespace ns_CombatAreaShape_CheckLocation_NiPoint3 {
namespace CombatMathUtilities
{
    struct Shape;
    typedef bool (*OverlapFunc)(const Shape&, const Shape&);
}

extern CombatMathUtilities::OverlapFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;
extern unsigned int CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType;
extern unsigned int CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

namespace CombatMathUtilities
{
    struct Shape
    {
        unsigned short usUnused;
        unsigned char ucType;
        unsigned char ucPad;

        Shape() {}
        Shape(unsigned char aucType)
            : usUnused(0)
            , ucType(aucType)
            , ucPad(0)
        {
        }

        bool CheckOverlap(const Shape& arOther) const
        {
            return CombatMathUtilities_pCheckIntersectionFunctionArray[ucType][arOther.ucType](*this, arOther);
        }
    };

    struct Point : public Shape
    {
        NiPoint3 Location;

        Point() {}
        Point(const NiPoint3& arLocation)
            : Shape(static_cast<unsigned char>(CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType))
        {
            Location.x = arLocation.x;
            Location.y = arLocation.y;
            Location.z = arLocation.z;
        }
    };

    struct Sphere : public Shape
    {
        NiPoint3 Center;
        float fRadius;

        Sphere() {}
        Sphere(const NiPoint3& arCenter, float afRadius)
            : Shape(static_cast<unsigned char>(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType))
            , Center(arCenter)
            , fRadius(afRadius)
        {
        }
    };

    struct GenericShape : public Shape
    {
        unsigned char aData[0x9C];
    };
}

class CombatArea
{
public:
    virtual ~CombatArea();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual bool CheckLocation(const NiPoint3& arLocation, float afBufferRadius) const;

    unsigned char pad08[0x28];
};

class CombatAreaShape : public CombatArea
{
public:
    virtual bool CheckLocation(const NiPoint3& arLocation, float afBufferRadius) const;

    CombatMathUtilities::GenericShape Shape;
};

// src: PC_PDB_2019 0x140ffb550
bool CombatAreaShape::CheckLocation(const NiPoint3& arLocation, float afBufferRadius) const
{
    return (afBufferRadius > 0.0f)
        ? Shape.CheckOverlap(CombatMathUtilities::Sphere(arLocation, afBufferRadius))
        : Shape.CheckOverlap(CombatMathUtilities::Point(arLocation));
}
}   // namespace ns_CombatAreaShape_CheckLocation_NiPoint3

// @f4 0x140ffb610
namespace ns_CombatAreaShape_CheckLocation_BGSWorldLocation {
// CombatAreaShape::CheckLocation  // src: PDB 1.10.155
// Minimal declaration of the argument's layout; only the space pointer is read.
struct BGSWorldLocation {
    char m_pad0[0x10];
    void* pSpace;  // +0x10
};

// CombatAreaShape  // src: RTTI
struct CombatAreaShape {
    void** m_vtable;                    // +0x00
    char m_pad[0xd0 - sizeof(void**)];
    void* pSpace;                       // +0xd0
};

typedef bool (*CheckLocationFn)(CombatAreaShape*, const BGSWorldLocation*, float);

bool CombatAreaShape_CheckLocation(CombatAreaShape* pShape, const BGSWorldLocation* arWorldLoc, float afBufferRadius)
{
    if (arWorldLoc->pSpace == pShape->pSpace)
        return ((CheckLocationFn)pShape->m_vtable[7])(pShape, arWorldLoc, afBufferRadius);
    return false;
}
}   // namespace ns_CombatAreaShape_CheckLocation_BGSWorldLocation

// @f4 0x140ffb630
namespace ns_CombatAreaShape_CheckLocation_BSPathingLocation {
class TESForm;
class PathingCell
{
public:
    TESForm* GetParentSpace() const;
};

class BSPathingCell : public PathingCell
{
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pObject;
};

class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;
};

class CombatArea
{
public:
    virtual ~CombatArea();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool CheckLocation(const BSPathingLocation& arPathingLocation, float afBufferRadius) const;
    virtual void Slot6();
    virtual bool Slot7(const BSPathingLocation& arPathingLocation, float afBufferRadius) const;

    char pad08[0x30 - 0x08];
};

class CombatAreaShape : public CombatArea
{
public:
    virtual bool CheckLocation(const BSPathingLocation& arPathingLocation, float afBufferRadius) const;

    char Shape[0xd0 - 0x30];
    TESForm* pSpace;                // 0xd0
};

// src: PC_PDB_2019 0x140ffb630
bool CombatAreaShape::CheckLocation(const BSPathingLocation& arPathingLocation, float afBufferRadius) const
{
    bool result = false;
    if (arPathingLocation.GetCell().pObject && arPathingLocation.GetCell().pObject->GetParentSpace() == pSpace)
        result = Slot7(arPathingLocation, afBufferRadius);
    return result;
}
}   // namespace ns_CombatAreaShape_CheckLocation_BSPathingLocation

// @f4 0x140ffb6b0
namespace ns_CombatAreaShape_CheckStraightLine {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& arRhs) { x = arRhs.x; y = arRhs.y; z = arRhs.z; return *this; }
    NiPoint3 operator+(const NiPoint3& arRhs) const { return NiPoint3(x + arRhs.x, y + arRhs.y, z + arRhs.z); }
    NiPoint3 operator-(const NiPoint3& arRhs) const { return NiPoint3(x - arRhs.x, y - arRhs.y, z - arRhs.z); }
    NiPoint3 operator*(float fScale) const { return NiPoint3(x * fScale, y * fScale, z * fScale); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

class NiPoint2
{
public:
    float x;
    float y;
};

class TESForm;
class CombatController;
class BSPathingLocation;
class BGSWorldLocation;
class BGSSaveGameBuffer;

class AITimer
{
public:
    float fStartTime, fDuration;  // names inferred
};

namespace CombatMathUtilities
{
    class LineSegment
    {
    public:
        NiPoint3 Start;
        NiPoint3 Vector;
        float fSquaredLength;
    };

    class GenericShape
    {
    public:
        unsigned char pBuffer[160];  // real pdb field: raw shape storage; byte 2 holds the shape type (guess)
    };
}

// Per shape type, a row of eight operation functions; only the ones used in this unit are named (guesses).
typedef void (*ShapeSetLocationFunc)(CombatMathUtilities::GenericShape&, const NiPoint3&);
typedef bool (*ShapeCalculateIntersectionFunc)(const CombatMathUtilities::LineSegment&,
                                               const CombatMathUtilities::GenericShape&, float&, float&);
struct GenericShapeFunctions
{
    void* pUnknown00;                                     // meaning unknown
    void* pUnknown08;                                     // meaning unknown
    ShapeSetLocationFunc pSetLocation;                    // +10
    void* pUnknown18;                                     // meaning unknown
    ShapeCalculateIntersectionFunc pCalculateIntersection; // +20
    void* pUnknown28;                                     // meaning unknown
    void* pUnknown30;                                     // meaning unknown
    void* pUnknown38;                                     // meaning unknown
};
extern GenericShapeFunctions* CombatMathUtilities_pShapeDataArray;

class CombatArea : public NiRefObject
{
public:
    virtual void UnknownVirtual10();  // placeholder: not used here
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void UnknownVirtual20();  // placeholder: not used here
    // The overloads are declared in reverse of their vtable order (+0x38, +0x30, +0x28).
    virtual bool CheckLocation(const NiPoint3& arLocation, float afRadius) const;
    virtual bool CheckLocation(const BGSWorldLocation& arLocation, float afRadius) const;  // guess from 0x140ffb610
    virtual bool CheckLocation(const BSPathingLocation& arLocation, float afRadius) const;
    virtual bool CheckStraightLine(const NiPoint3& arStart, NiPoint3& arEnd) const;

    CombatController* pCombatController;  // name inferred
    TESForm* pForm;                       // name inferred
    AITimer Timer;                        // name inferred
    unsigned uiUnknown28;       // meaning unknown
    unsigned char uiUnknown2C;  // meaning unknown
    unsigned char uiUnknown2D;  // meaning unknown
};

class CombatAreaShape : public CombatArea
{
public:
    virtual bool CheckStraightLine(const NiPoint3& arStart, NiPoint3& arEnd) const;

protected:
    CombatMathUtilities::GenericShape Shape;
};

// src: PC_PDB_2019 0x140ffb6b0
bool CombatAreaShape::CheckStraightLine(const NiPoint3& arStart, NiPoint3& arEnd) const
{
    bool bInside = CheckLocation(arEnd, 0.0f);
    if (!bInside)
    {
        CombatMathUtilities::LineSegment lineSegment;
        lineSegment.Start = arStart;
        lineSegment.Vector = arEnd - arStart;
        lineSegment.fSquaredLength = lineSegment.Vector.SqrLength();

        NiPoint2 fintersection;  // x: where the line enters the shape, y: where it leaves (fractions of the line)
        if (CombatMathUtilities_pShapeDataArray[Shape.pBuffer[2]].pCalculateIntersection(lineSegment, Shape, fintersection.x, fintersection.y))
            arEnd = arStart + lineSegment.Vector * fintersection.y;
        else
            arEnd = arStart;
    }
    return bInside;
}
}   // namespace ns_CombatAreaShape_CheckStraightLine

// @f4 0x140ffb7f0
namespace ns_CombatAreaShape_GetWorldLocation {
class TESForm;

struct BGSWorldLocation
{
    NiPoint3 Point;
    TESForm *pSpace;
};

namespace CombatMathUtilities
{
    struct Shape
    {
        unsigned __int8 pBuffer[160];
    };

    struct ShapeData
    {
        unsigned int uiShapeTypeID;
        void (__fastcall *pGetLocationFunction)(const Shape *, NiPoint3 *);
        void (__fastcall *pSetLocationFunction)(Shape *, const NiPoint3 *);
        bool (__fastcall *pCalculateLineIntersectionFunction)(const void *, const Shape *, float *, float *);
        bool (__fastcall *pCalculateSegmentIntersectionFunction)(const void *, const Shape *, float *, float *);
        void (__fastcall *pSaveFunction)(void *, const Shape *);
        void (__fastcall *pLoadFunction)(void *, Shape *);
        void (__fastcall *pCreateDebugGeometryFunction)(void *, const Shape *, const void *, bool);
    };
}

// The shape dispatch table, indexed by the shape type stored in the buffer.
extern CombatMathUtilities::ShapeData *CombatMathUtilities_pShapeDataArray;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

class CombatAreaShape
{
public:
    void *__vftable;
    char basePadding[0x28];
    CombatMathUtilities::Shape Shape;
    TESForm *pSpace;

    BGSWorldLocation *GetWorldLocation(BGSWorldLocation *result);
};

// Returns the shape's world location in the caller's buffer.  // src: PDB 1.10.155
BGSWorldLocation *CombatAreaShape::GetWorldLocation(BGSWorldLocation *result)
{
    CombatMathUtilities::Shape *pShape = &Shape;
    unsigned __int8 shapeType = pShape->pBuffer[2];
    float x, y, z;

    if (shapeType < 0xFF)
    {
        NiPoint3 shapeLocation;

        CombatMathUtilities_pShapeDataArray[shapeType].pGetLocationFunction(pShape, &shapeLocation);
        z = shapeLocation.z;
        y = shapeLocation.y;
        x = shapeLocation.x;
    }
    else
    {
        x = NiPoint3_ZERO;
        y = NiPoint3_ZERO_y;
        z = NiPoint3_ZERO_z;
    }

    TESForm *spaceForm = pSpace;
    result->Point.x = x;
    result->Point.y = y;
    result->pSpace = spaceForm;
    result->Point.z = z;
    return result;
}
}   // namespace ns_CombatAreaShape_GetWorldLocation

// @f4 0x140ffb960
namespace ns_CombatAreaShape_CalculateDistance {
struct Vector3
{
    float x;
    float y;
    float z;
};

struct MessageData
{
    uint16_t unknown000;
    uint8_t unknown002;
    uint8_t unknown003;
    float x;
    float y;
    float z;
};

struct DispatchSubobject
{
    uint8_t unknown000[2];
    uint8_t unknown002;
};

struct DispatchEntry
{
    uint8_t unknown000[0x30];
    DispatchSubobject unknown030;
};

typedef void (*Handler)(DispatchSubobject* self, MessageData* data);

extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType;
extern Handler** CombatMathUtilities_pCalculateDistanceFunctionArray;

void CombatAreaShape_CalculateDistance(DispatchEntry* object, const Vector3* position)
{
    DispatchSubobject* sub = &object->unknown030;
    uint8_t index = sub->unknown002;

    MessageData message;
    message.unknown000 = 0;
    uint32_t slotValue = CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType;
    message.x = position->x;
    message.unknown002 = slotValue;
    message.y = position->y;
    message.z = position->z;
    message.unknown003 = 0;

    uint8_t slot = slotValue;
    Handler* table = CombatMathUtilities_pCalculateDistanceFunctionArray[index];
    table[slot](sub, &message);
}
}   // namespace ns_CombatAreaShape_CalculateDistance

// @f4 0x140ffb9d0
namespace ns_CombatAreaShape_SaveGame {
struct Object;

struct Member30_Object
{
	char data[0xa0];
};

struct Object
{
	char pad00[0x30];
	Member30_Object k30;
	unsigned __int64 ud0;
};

void CombatArea_SaveGame();
void CombatMathUtilities_Save_Shape(unsigned __int64, void*);
void BGSSaveGameBuffer_SaveFormID_TESForm(unsigned __int64, unsigned __int64, unsigned int);

void CombatAreaShape_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatArea_SaveGame();
	CombatMathUtilities_Save_Shape(auiArg1, &apThis->k30);
	BGSSaveGameBuffer_SaveFormID_TESForm(auiArg1, apThis->ud0, 0);
}
}   // namespace ns_CombatAreaShape_SaveGame

// @f4 0x140ffba20
namespace ns_CombatAreaShape_LoadGame {
extern "C" void CombatArea_LoadGame(void* self);
extern "C" void CombatMathUtilities_Load_Shape(void* self, void* src);
extern "C" void BGSLoadGameBuffer_LoadFormID(void* self, uint32_t* out);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

struct Cls {
    uint8_t unk00[0x30];
    uint8_t field30[0xa0];
    void* fieldD0;
};

extern "C" void CombatAreaShape_LoadGame(Cls* self, void* arg)
{
    CombatArea_LoadGame(self);
    CombatMathUtilities_Load_Shape(arg, self->field30);
    uint32_t local = 0;
    BGSLoadGameBuffer_LoadFormID(arg, &local);
    self->fieldD0 = TESForm_GetFormByNumericID(local);
}
}   // namespace ns_CombatAreaShape_LoadGame

// @f4 0x140ffba80
namespace ns_CombatAreaShape_GetObjectType {
extern uint32_t CombatAreaShape_GetClassType_local_static_guard;
extern const char str_CombatAreaShape[];
extern uint32_t CombatAreaShape_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatAreaShape_GetObjectType()
{
    if ((CombatAreaShape_GetClassType_local_static_guard & 1) == 0) {
        CombatAreaShape_GetClassType_local_static_guard |= 1;
        CombatAreaShape_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatAreaShape);
    }
    return CombatAreaShape_GetClassType_uiclassType;
}
}   // namespace ns_CombatAreaShape_GetObjectType

// @f4 0x140ffbf50
namespace ns_CombatAreaReference_SaveGame {
struct BGSSaveGameBuffer;
struct TESObjectREFR;
struct AITimer;
struct CombatMathUtilitiesShape;

struct BSPointerHandle_TESObjectREFR
{
    unsigned int bits;
};

struct NiPointer_TESObjectREFR
{
    TESObjectREFR* object;
};

struct TESForm
{
    virtual void Dummy();
    char pad[0x18];
};

struct BSHandleRefObject
{
    virtual void Release();
    virtual void DeleteThis();
    long refCount;
};

struct TESObjectREFR : TESForm, BSHandleRefObject
{
};

class CombatArea
{
public:
    virtual void CombatArea_SaveGame(BGSSaveGameBuffer* buffer) const;
};

class CombatAreaReference : public CombatArea
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* buffer) const;
};

// The resolver writes a distinct smart pointer; its outputs do not alias the handle.
void __declspec(noalias) BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle_TESObjectREFR& handle, NiPointer_TESObjectREFR& outPointer);
void CombatMathUtilities_Save_Shape(BGSSaveGameBuffer* buffer, const CombatMathUtilitiesShape* shape);
void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer* buffer, const TESForm* form, unsigned int flags);
void AITimer_SaveGame(const AITimer* timer, BGSSaveGameBuffer* buffer);

// src: PC_PDB_2019 0x140ffbf50
void CombatAreaReference::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatArea::CombatArea_SaveGame(apSaveGameBuffer);
    CombatMathUtilities_Save_Shape(apSaveGameBuffer, (const CombatMathUtilitiesShape*)((const char*)this + 0x30));
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, *(TESForm**)((const char*)this + 0xd0), 0);

    TESObjectREFR* object;
    {
        BSPointerHandle_TESObjectREFR handle;
        handle.bits = *(unsigned int*)((const char*)this + 0xd8);
        NiPointer_TESObjectREFR smartPointer;
        smartPointer.object = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, smartPointer);
        object = smartPointer.object;
    }

    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, object, 0);
    if (object != nullptr)
    {
        BSHandleRefObject* refObject = object;
        if ((_InterlockedDecrement(&refObject->refCount) & 0x3ff) == 0)
            refObject->DeleteThis();
    }

    AITimer_SaveGame((const AITimer*)((const char*)this + 0xdc), apSaveGameBuffer);
}
}   // namespace ns_CombatAreaReference_SaveGame

// @f4 0x140ffc010
namespace ns_CombatAreaReference_LoadGame {
class AreaReferenceLoadBuffer;
void CombatMathUtilities_Load_Shape(AreaReferenceLoadBuffer* buffer, void* value);       // reads the area's shape
void BGSLoadGameBuffer_LoadFormID(AreaReferenceLoadBuffer* buffer, uint32_t* formID);  // reads a form ID
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(AreaReferenceLoadBuffer* buffer, uint32_t* handle);  // reads a reference handle
void AITimer_LoadGame(void* value, AreaReferenceLoadBuffer* buffer);       // loads the member at +0xDC
void* TESForm_GetFormByNumericID(uint32_t formID);                                   // TESForm::GetFormByID

// src: RTTI (.?AVCombatAreaReference@@, a CombatArea); fields from this function
struct CombatAreaReferenceLoadView {
    uint8_t unk00[0x30];
    uint8_t unk30[0xa0];  // 30
    void* unkD0;          // D0 (a form)
    uint32_t unkD8;       // D8 (a reference handle)
    uint8_t unkDC[8];     // DC
};

void CombatArea_LoadGame(CombatAreaReferenceLoadView* area, AreaReferenceLoadBuffer* buffer);  // CombatArea's load

// src: RTTI (slot 4 of CombatAreaReference's vtable); the function's name is not known. Loads the base area, the value
// at +0x30, the form at +0xD0 (as an ID), the handle at +0xD8 and the member at +0xDC.
void CombatAreaReference_LoadGame(CombatAreaReferenceLoadView* area, AreaReferenceLoadBuffer* buffer)
{
    CombatArea_LoadGame(area, buffer);
    CombatMathUtilities_Load_Shape(buffer, area->unk30);
    {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(buffer, &formID);
        area->unkD0 = TESForm_GetFormByNumericID(formID);
    }
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(buffer, &area->unkD8);
    AITimer_LoadGame(area->unkDC, buffer);
}
}   // namespace ns_CombatAreaReference_LoadGame

// @f4 0x140ffc090
namespace ns_CombatAreaReference_GetObjectType {
extern uint32_t CombatAreaReference_GetClassType_local_static_guard;
extern const char str_CombatAreaReference[];
extern uint32_t CombatAreaReference_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatAreaReference_GetObjectType()
{
    if ((CombatAreaReference_GetClassType_local_static_guard & 1) == 0) {
        CombatAreaReference_GetClassType_local_static_guard |= 1;
        CombatAreaReference_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatAreaReference);
    }
    return CombatAreaReference_GetClassType_uiclassType;
}
}   // namespace ns_CombatAreaReference_GetObjectType

// @f4 0x140ffc0d0
namespace ns_CombatAreaStandard_ctor {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
extern float fCombatAreaStandardMinimumRadius_uValue_str;

// src: PC_PDB_2019 CombatController
class CombatController;
// src: RTTI
class TESForm;

struct NiPoint3
{
    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 BGSWorldLocation
class BGSWorldLocation
{
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

struct SphereData
{
    uint16_t type;
    uint8_t flag;
    uint8_t extra;
    NiPoint3 center;
    float radius;

    SphereData(const NiPoint3& arCenter, float afRadius)
        : type(0), flag(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), extra(0), center(arCenter), radius(afRadius)
    {
    }
};

namespace CombatMathUtilities
{
    // src: PC_PDB_2019 CombatMathUtilities::GenericShape
    class GenericShape
    {
    public:
        uint8_t pBuffer[0xa0];

        // src: PC_PDB_2019 0x1408a3ca0
        template<class T>
        GenericShape(const T& s)
        {
            memcpy_s(pBuffer, sizeof(pBuffer), &s, sizeof(s));
        }
    };
}

// src: PC_PDB_2019 0x1408a70f0
class CombatAreaShape
{
public:
    CombatAreaShape(CombatController* apController, TESForm* apSpace, const CombatMathUtilities::GenericShape& arData);  // src: PC_PDB_2019 0x1408a70f0
    virtual ~CombatAreaShape();  // src: PC_PDB_2019 0x1408a82f0

    char pad08[0xd0];
};

// src: RTTI
class CombatAreaStandard : public CombatAreaShape
{
public:
    CombatAreaStandard(CombatController* apCombatController, const BGSWorldLocation& arWorldLoc);
    virtual ~CombatAreaStandard();  // src: PC_PDB_2019 0x141000a60

    float fBaseRadius;
};

// src: PC_PDB_2019 0x140ffc0d0
CombatAreaStandard::CombatAreaStandard(CombatController* apCombatController, const BGSWorldLocation& arWorldLoc)
    : CombatAreaShape(apCombatController, arWorldLoc.pSpace, CombatMathUtilities::GenericShape(SphereData(arWorldLoc.Point, fCombatAreaStandardMinimumRadius_uValue_str)))
{
    fBaseRadius = 0.0f;
}
}   // namespace ns_CombatAreaStandard_ctor

// @f4 0x140ffc5c0
namespace ns_CombatAreaStandard_SaveGame {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct CombatAreaSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(CombatAreaSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void CombatAreaWrite(CombatAreaSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

void CombatMathUtilities_Save_Shape(CombatAreaSaveBuffer* buffer, void* value);       // writes the area's shape
void BGSSaveGameBuffer_SaveFormID_TESForm(CombatAreaSaveBuffer* buffer, void* form, int unk);  // writes a form reference

// src: RTTI (.?AVCombatAreaStandard@@, a CombatArea); fields from this function
struct CombatAreaStandardSaveView {
    uint8_t unk00[0x30];
    uint8_t unk30[0xa0];  // 30
    void* unkD0;          // D0
    float unkD8;          // D8
};

void CombatArea_SaveGame(CombatAreaStandardSaveView* area, CombatAreaSaveBuffer* buffer);  // CombatArea's save

// src: RTTI (slot 3 of CombatAreaStandard's vtable); the function's name is not known. Saves the base area, the value
// at +0x30, the form at +0xD0 and the float at +0xD8.
void CombatAreaStandard_SaveGame(CombatAreaStandardSaveView* area, CombatAreaSaveBuffer* buffer)
{
    CombatArea_SaveGame(area, buffer);
    CombatMathUtilities_Save_Shape(buffer, area->unk30);
    BGSSaveGameBuffer_SaveFormID_TESForm(buffer, area->unkD0, 0);
    CombatAreaWrite(buffer, area->unkD8);
}
}   // namespace ns_CombatAreaStandard_SaveGame

// @f4 0x140ffc640
namespace ns_CombatAreaStandard_LoadGame {
class AreaLoadBuffer;
void CombatMathUtilities_Load_Shape(AreaLoadBuffer* buffer, void* value);                                    // reads the area's shape
void BGSLoadGameBuffer_LoadFormID(AreaLoadBuffer* buffer, uint32_t* formID);                               // reads a form ID
void BGSLoadGameBuffer_LoadDataEndian(AreaLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void* TESForm_GetFormByNumericID(uint32_t formID);                                                       // TESForm::GetFormByID

// src: RTTI (.?AVCombatAreaStandard@@, a CombatArea); fields from this function
struct CombatAreaStandardLoadView {
    uint8_t unk00[0x30];
    uint8_t unk30[0xa0];  // 30
    void* unkD0;          // D0
    float unkD8;          // D8
};

void CombatArea_LoadGame(CombatAreaStandardLoadView* area, AreaLoadBuffer* buffer);  // CombatArea's load

// src: RTTI (slot 4 of CombatAreaStandard's vtable); the function's name is not known. Loads the base area, the value
// at +0x30, the form at +0xD0 (read as an ID and looked up) and the float at +0xD8.
void CombatAreaStandard_LoadGame(CombatAreaStandardLoadView* area, AreaLoadBuffer* buffer)
{
    CombatArea_LoadGame(area, buffer);
    CombatMathUtilities_Load_Shape(buffer, area->unk30);
    {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(buffer, &formID);
        area->unkD0 = TESForm_GetFormByNumericID(formID);
    }
    BGSLoadGameBuffer_LoadDataEndian(buffer, &area->unkD8, 4, 4);
}
}   // namespace ns_CombatAreaStandard_LoadGame

// @f4 0x140ffc6b0
namespace ns_CombatAreaStandard_GetObjectType {
extern uint32_t CombatAreaStandard_GetClassType_local_static_guard;
extern const char str_CombatAreaStandard[];
extern uint32_t CombatAreaStandard_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatAreaStandard_GetObjectType()
{
    if ((CombatAreaStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatAreaStandard_GetClassType_local_static_guard |= 1;
        CombatAreaStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatAreaStandard);
    }
    return CombatAreaStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatAreaStandard_GetObjectType

// @f4 0x140ffcdd0
namespace ns_CombatAreaHoldPosition_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct CombatAreaHoldPosition;

struct CombatAreaHoldPosition
{
    ~CombatAreaHoldPosition();
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xd0];
    void* me8; // +0xe8
    uint8_t padf0[0x8];
    int mf8; // +0xf8
};

extern int CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID;
extern int CombatEventT_CombatActorKilledEvent_uiEventID;
extern int CombatEventT_CombatGroupMergedEvent_uiEventID;
extern unsigned char CombatArea_vftable[];
extern unsigned char CombatAreaHoldPosition_vftable[];
void* CombatEventSource_Unregister(void*, int, void*);
void* CombatPtr_ctor(void*, CombatAreaHoldPosition*);
void CombatObjectBase_dtor(CombatAreaHoldPosition*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

// src: PC_PDB_2019 0x140ffcdd0
CombatAreaHoldPosition::~CombatAreaHoldPosition()
{
    this->m0 = CombatAreaHoldPosition_vftable;
    {
        unsigned char tmp[16];
        if (this->m10 != 0)
        {
            CombatPtr_ctor(tmp, this);
            CombatEventSource_Unregister(this->m10, CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID, tmp);
            CombatPtr_ctor(tmp, this);
            CombatEventSource_Unregister(this->m10, CombatEventT_CombatActorKilledEvent_uiEventID, tmp);
            CombatPtr_ctor(tmp, this);
            CombatEventSource_Unregister(this->m10, CombatEventT_CombatGroupMergedEvent_uiEventID, tmp);
        }
    }
    if (this->me8 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&this->me8);
        this->mf8 = 0;
    }
    BSTArrayBase_dtor(&this->mf8);
    BSTArrayHeapAllocator_dtor(&this->me8);
    this->m0 = CombatArea_vftable;
    CombatObjectBase_dtor(this);
}
}   // namespace ns_CombatAreaHoldPosition_dtor

// @f4 0x140ffcfa0
namespace ns_CombatAreaHoldPosition_ClearCombatController {
// ClearCombatController: CombatAreaHoldPosition, virtual function slot 13: removes this area's entries
// from the three tracked lists of its owner, then forgets the owner.

class CombatAreaHoldPosition;

struct CombatAreaKey
{
    CombatAreaKey* CombatPtr_ctor(CombatAreaHoldPosition* a_area);

    unsigned char data[0x10];
};

struct CombatAreaOwner
{
    void CombatEventSource_Unregister(unsigned int a_list, CombatAreaKey* a_key);
};

extern unsigned int CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID;
extern unsigned int CombatEventT_CombatActorKilledEvent_uiEventID;
extern unsigned int CombatEventT_CombatGroupMergedEvent_uiEventID;

class CombatAreaHoldPosition
{
public:
    void ClearCombatController();

    unsigned char pad00[0x10];
    CombatAreaOwner* owner;
};

void CombatAreaHoldPosition::ClearCombatController()
{
    if (owner) {
        CombatAreaKey key;
        key.CombatPtr_ctor(this);
        owner->CombatEventSource_Unregister(CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID, &key);
        key.CombatPtr_ctor(this);
        owner->CombatEventSource_Unregister(CombatEventT_CombatActorKilledEvent_uiEventID, &key);
        key.CombatPtr_ctor(this);
        owner->CombatEventSource_Unregister(CombatEventT_CombatGroupMergedEvent_uiEventID, &key);
    }
    owner = 0;
}
}   // namespace ns_CombatAreaHoldPosition_ClearCombatController

// @f4 0x140ffd0b0
namespace ns_CombatAreaHoldPosition_ProcessEvent_CombatActorKilledEvent {
struct StageEntry {
    int32_t state;
    uint8_t unk04[0xb4];
};

struct ActorData {
    uint8_t unk00[0xd0];
    uint8_t position[0xc];
};

class SceneAction {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual bool IsInRange(const void* position, float tolerance);

    void CombatAreaHoldPosition_InvalidateActiveArea();
    void CombatAreaHoldPosition_ProcessEvent_CombatActorKilledEvent(ActorData** actor);

    uint8_t unk08[0x24];
    bool active;
    uint8_t unk2d[0xe8 - 0x2d];
    StageEntry* stages;
    uint8_t unkf0[0x108 - 0xf0];
    int32_t currentStage;
};

// Advances when the current stage is waiting and the actor is in range.
void SceneAction::CombatAreaHoldPosition_ProcessEvent_CombatActorKilledEvent(ActorData** actor) {
    if (active) {
        int32_t stage = currentStage;
        if (stage >= 0 && stages[static_cast<uint32_t>(stage)].state == 2 && IsInRange((*actor)->position, 0.0f)) {
            CombatAreaHoldPosition_InvalidateActiveArea();
        }
    }
}
}   // namespace ns_CombatAreaHoldPosition_ProcessEvent_CombatActorKilledEvent

// @f4 0x140ffd120
namespace ns_CombatAreaHoldPosition_ProcessEvent_CombatGroupMergedEvent {
extern "C" void* CombatAreaInvalidatedAreaSetKey;
extern "C" bool CombatBlackboard_HasData(void* self, void* a, void* b);
extern "C" void CombatAreaHoldPosition_SetActiveArea(void* self, int index);

struct Cls {
    uint8_t unk00[0x2c];
    uint8_t unk2c;
    uint8_t unk2d[0xbb];
    void* unkE8;
    uint8_t unkF0[0x18];
    int unk108;
};

extern "C" void CombatAreaHoldPosition_ProcessEvent_CombatGroupMergedEvent(Cls* self, void** arg)
{
    if (self->unk2c != 0) {
        int idx = self->unk108;
        if (idx >= 0) {
            uint64_t off = static_cast<uint64_t>(static_cast<uint32_t>(idx)) * 0xb8;
            uint8_t* r8 = static_cast<uint8_t*>(self->unkE8) + off;
            if (*reinterpret_cast<int*>(r8) == 2) {
                void* rax = *arg;
                void* rcx = *reinterpret_cast<void**>(static_cast<uint8_t*>(rax) + 0x78);
                if (CombatBlackboard_HasData(rcx, &CombatAreaInvalidatedAreaSetKey, r8 + 0xb0)) {
                    CombatAreaHoldPosition_SetActiveArea(self, self->unk108 - 1);
                }
            }
        }
    }
}
}   // namespace ns_CombatAreaHoldPosition_ProcessEvent_CombatGroupMergedEvent

// @f4 0x140ffd190
namespace ns_CombatAreaHoldPosition_SaveGame {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
    int8_t pade9[0xf];
    int mf8; // +0xf8
    uint8_t padfc[0x4];
    unsigned char m100; // +0x100
    uint8_t pad101[0x7];
    int m108; // +0x108
    __forceinline Object(const Object& rhs_) { me8 = rhs_.me8; mf8 = rhs_.mf8; m100 = rhs_.m100; m108 = rhs_.m108; memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pade9, rhs_.pade9, sizeof(pade9)); memcpy(padfc, rhs_.padfc, sizeof(padfc)); memcpy(pad101, rhs_.pad101, sizeof(pad101)); }
    Object() {}
};

struct Object2
{
    void* __restrict m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x9f];
    void* ma8; // +0xa8
    int mb0; // +0xb0
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned int m10; // +0x10
    int m14; // +0x14
};

struct StackObj70
{
    void* m0; // +0x0
};


void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* CombatMathUtilities_Save_Shape(void*, void*);
void* BGSSaveGameBuffer_SaveFormID_TESForm(void*, void*, int);
void* BGSSaveGameBuffer_SaveVariableSizedValue(void*, int);
void* BGSSaveGameBuffer_SaveDataEndian(void*, void*, int, int, int);
void* BGSSaveGameBuffer_ExpandBuffer(void*, int);
void* AITimer_SaveGame(void*, void*);
void* CombatAreaReference_SaveGame(void*, void*);

static __forceinline void Help_1(Object6*& apArg2, int& value22, int& value19, int& value23, int& value20)
{
    BGSSaveGameBuffer_ExpandBuffer(apArg2, apArg2->m14 + 4);
    value22 = value19;
    value23 = value20;
}

void* CombatAreaHoldPosition_SaveGame(Object* apArg1, Object6* apArg2)
{
    __declspec(align(16)) StackObj70 tmp;

    CombatAreaReference_SaveGame(apArg1, apArg2);
    int value2;
    if (&apArg1->me8 != 0)
    {
        value2 = apArg1->mf8;
    }
    else
    {
        value2 = 0;
    }
    BGSSaveGameBuffer_SaveVariableSizedValue(apArg2, value2);
    if (value2 != 0)
    {
        int tmp2;
        unsigned __int64 cur;
        cur = (unsigned int)value2;

        Object4* value13;
        __int64 cur2 = 0;
        do
        {
            Object2* sub = (Object2*)&apArg1->me8;
            auto t3 = (uint8_t*)sub->m0;
            Object3* value7 = (Object3*)(t3 + cur2);
            BGSSaveGameBuffer_SaveDataEndian(apArg2, (uint8_t*)sub->m0 + cur2, 4, 4, 0);
            CombatMathUtilities_Save_Shape(apArg2, &value7->m8);
            auto t2 = value7->ma8;
            BGSSaveGameBuffer_SaveFormID_TESForm(apArg2, t2, 0);
            tmp2 = value7->mb0;
            tmp.m0 = 0;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&tmp2, &tmp);
            value13 = (Object4*)tmp.m0;
            BGSSaveGameBuffer_SaveFormID_TESForm(apArg2, tmp.m0, 0);
            if (value13 != 0)
            {
                __declspec(align(16)) Object5* sub2 = (Object5*)&value13->m20;
                long result8 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
                if ((0x3ff & (result8 - 1)) == 0)
                {
                    sub2->vf1();
                }
            }
            cur2 = cur2 + 0xb8;
            cur = cur - 1;
        } while ((cur) != 0);
    }
    AITimer_SaveGame(&apArg1->m100, apArg2);
    auto t1 = apArg2->m14;
    int value22 = t1 + 4;
    int value23 = apArg1->m108;
    if (((unsigned int)(apArg2->m14 + 4)) > apArg2->m10)
    {
        int value19;
        value19 = apArg2->m14 + 4;
        int value20 = apArg1->m108;
        Help_1(apArg2, value22, value19, value23, value20);
    }
    void* __restrict value24 = apArg2->m8;
    (*(int*)((uint8_t*)apArg2->m8 + ((unsigned int)apArg2->m14))) = value23;
    apArg2->m14 = value22;
    return value24;
}
}   // namespace ns_CombatAreaHoldPosition_SaveGame

// @f4 0x140ffd2f0
namespace ns_CombatAreaHoldPosition_LoadGame {
struct NiObject;

struct Object
{
    uint8_t pad0[0xe8];
    void* me8;
    uint8_t padf0[0x10];
    unsigned char m100;
    uint8_t pad101[0x7];
    unsigned char m108;
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x9f];
    void* ma8;
    unsigned char mb0;
};

void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void*, void*);
void* TESForm_GetFormByNumericID(int);
void CombatMathUtilities_Load_Shape(void*, void*);
bool BGSLoadGameBuffer_LoadFormID(void*, void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);
void AITimer_LoadGame(NiObject*, void*);
void CombatAreaReference_LoadGame(void*, void*);
bool BSTArray_SetSize_CombatAreaHoldPosition(void*, uint32_t);

void CombatAreaHoldPosition_LoadGame(Object* apThis, void* buffer)
{
    CombatAreaReference_LoadGame(apThis, buffer);
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(buffer);
    BSTArray_SetSize_CombatAreaHoldPosition(&apThis->me8, count);
    if (count != 0)
    {
        uint64_t index = 0;
        uint64_t remaining = count;
        do
        {
            Object2* entry = (Object2*)((uint8_t*)(&apThis->me8)[0] + index);
            BGSLoadGameBuffer_LoadDataEndian(buffer, entry, 4, 4);
            CombatMathUtilities_Load_Shape(buffer, &entry->m8);
            uint32_t formID = 0;
            BGSLoadGameBuffer_LoadFormID(buffer, &formID);
            (&entry->ma8)[0] = TESForm_GetFormByNumericID(formID);
            BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(buffer, &entry->mb0);
            index += 0xb8;
            --remaining;
        } while (remaining != 0);
    }
    AITimer_LoadGame((NiObject*)&apThis->m100, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &apThis->m108, 4, 4);
}
}   // namespace ns_CombatAreaHoldPosition_LoadGame

// @f4 0x140ffd3f0
namespace ns_CombatAreaHoldPosition_FinishLoadGame {
struct WorkQueue;
struct WorkContext;
struct WorkRange
{
    WorkContext* context;
    uint32_t index;
};

struct WorkResult;
typedef void (*WorkCallback)(WorkRange* range, WorkResult* result);

struct WorkRequest
{
    WorkRange range;
    WorkCallback callback;
};

struct WorkContext
{
    unsigned char schedulerState[0x10];
    WorkQueue* queue;

    void CombatAreaHoldPosition_FinishLoadGame();
};

extern uint32_t CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID;
extern uint32_t CombatEventT_CombatActorKilledEvent_uiEventID;
extern uint32_t CombatEventT_CombatGroupMergedEvent_uiEventID;

WorkRange* CombatPtr_ctor(WorkRange* range, WorkContext* context);
void CombatEventSource_Register(WorkQueue* queue, uint32_t category, WorkRequest* request);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatHoldPositionAreaInvalidatedEvent(WorkRange* range, WorkResult* result);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatActorKilledEvent(WorkRange* range, WorkResult* result);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatGroupMergedEvent(WorkRange* range, WorkResult* result);

inline void SubmitWork(WorkContext* context, const uint32_t& category, WorkCallback callback)
{
    WorkRequest request;
    CombatPtr_ctor(&request.range, context);
    request.callback = callback;
    CombatEventSource_Register(context->queue, category, &request);
}

void WorkContext::CombatAreaHoldPosition_FinishLoadGame()
{
    if (queue)
    {
        SubmitWork(this, CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID, CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatHoldPositionAreaInvalidatedEvent);
        SubmitWork(this, CombatEventT_CombatActorKilledEvent_uiEventID, CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatActorKilledEvent);
        SubmitWork(this, CombatEventT_CombatGroupMergedEvent_uiEventID, CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatGroupMergedEvent);
    }
}
}   // namespace ns_CombatAreaHoldPosition_FinishLoadGame

// @f4 0x140ffd4a0
namespace ns_CombatAreaHoldPosition_GetObjectType {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatAreaHoldPosition_GetClassType_uiclassType;
extern uint32_t CombatAreaHoldPosition_GetClassType_local_static_guard;

// Returns the type id of the combat area hold-position behaviour, looked up by name on first use.
uint32_t CombatAreaHoldPosition_GetObjectType()
{
    if (!(CombatAreaHoldPosition_GetClassType_local_static_guard & 1)) {
        CombatAreaHoldPosition_GetClassType_local_static_guard |= 1;
        CombatAreaHoldPosition_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatAreaHoldPosition");
    }
    return CombatAreaHoldPosition_GetClassType_uiclassType;
}
}   // namespace ns_CombatAreaHoldPosition_GetObjectType

// @f4 0x140ffd7b0
namespace ns_CombatAreaHoldPosition_SetActiveArea {
struct TESForm;

namespace CombatMathUtilities
{
class GenericShape // src: PDB 1.10.155
{
    unsigned char pBuffer[160];
};
}

struct BSPointerHandle // src: PDB 1.10.155
{
    int iBits;
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        iBits = other.iBits;
        return *this;
    }
};

struct CombatAreaShape // src: PDB 1.10.155
{
    char pad00[0x2c];
    bool bEnabled;
    char pad2d[0xa3];
    TESForm* pSpace;
    BSPointerHandle hRef;
    char padDC[0xc];

protected:
    void SetShape(const CombatMathUtilities::GenericShape& shape); // src: PC_PDB_2019
};

struct HoldArea // src: PDB 1.10.155
{
    int areaType;
    char pad04[4];
    CombatMathUtilities::GenericShape shape;
    TESForm* pSpace;
    BSPointerHandle hRef;
    char padB4[4];
};

struct AITimer // src: PDB 1.10.155
{
    float fStartTime;
    float fTargetTime;
};

class CombatAreaHoldPosition : public CombatAreaShape // src: PDB 1.10.155
{
public:
    void SetActiveArea(int aiAreaIndex); // src: PC_PDB_2019 0x140ffd7b0

private:
    HoldArea* holdAreas;
    char padF0[0x10];
    AITimer invalidateAreaTimer;
    int iActiveAreaIndex;
};

void CombatAreaHoldPosition::SetActiveArea(int aiAreaIndex) // src: PC_PDB_2019 0x140ffd7b0
{
    if (aiAreaIndex < 0)
    {
        bEnabled = false;
        return;
    }
    if (iActiveAreaIndex == aiAreaIndex)
        return;

    unsigned int index = static_cast<unsigned int>(aiAreaIndex);
    hRef = holdAreas[index].hRef;
    pSpace = holdAreas[index].pSpace;
    SetShape(holdAreas[index].shape);
    iActiveAreaIndex = aiAreaIndex;
    invalidateAreaTimer.fStartTime = -3.4028234663852886e+38f;
    invalidateAreaTimer.fTargetTime = -3.4028234663852886e+38f;
}
}   // namespace ns_CombatAreaHoldPosition_SetActiveArea

// @f4 0x140ffde40
namespace ns_CombatArea_lambda_13485466_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatArea_lambda_13485466_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_CombatArea_lambda_13485466_operator_call

// @f4 0x140ffdeb0
namespace ns_CombatArea_lambda_ab7f036d_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatArea_lambda_ab7f036d_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_CombatArea_lambda_ab7f036d_operator_call

// @f4 0x140ffdf20
namespace ns_CombatArea_lambda_6b0a2e76_operator_call {
struct Node {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn)(Node*, Node*);
extern PredFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int CombatArea_lambda_6b0a2e76_operator_call(Node** a, Node* b) {
    if ((b->flags & 0x80) != 0) {
        Node* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatArea_lambda_6b0a2e76_operator_call

// @f4 0x140ffdf90
namespace ns_CombatArea_lambda_b33a9f2a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatArea_lambda_b33a9f2a_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatArea_lambda_b33a9f2a_operator_call

// @f4 0x140ffe010
namespace ns_CombatArea_lambda_7be1ccda_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatArea_lambda_7be1ccda_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatArea_lambda_7be1ccda_operator_call

// @f4 0x140ffe0a0
namespace ns_CombatArea_lambda_35465d25_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatArea_lambda_35465d25_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CombatArea_lambda_35465d25_operator_call

// @f4 0x140ffe0c0
namespace ns_CombatArea_lambda_35465d25_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatArea_lambda_35465d25_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_CombatArea_lambda_35465d25_helper_func_cdecl

// @f4 0x140ffe110
namespace ns_CombatArea_lambda_f6ebb504_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatArea_lambda_f6ebb504_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatArea_lambda_f6ebb504_operator_call

// @f4 0x140ffe160
namespace ns_CombatArea_lambda_f6ebb504_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatArea_lambda_f6ebb504_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatArea_lambda_f6ebb504_helper_func_cdecl

// @f4 0x140ffe1d0
namespace ns_CombatArea_lambda_5a5097b3_operator_call {
void BSTScatterTableBase_SetAtImpl_PipboyMapData_4(void* apThis, void* apA, void* apB);

int CombatArea_lambda_5a5097b3_operator_call(char** apThis, void* apA)
{
	BSTScatterTableBase_SetAtImpl_PipboyMapData_4(*apThis + 8, apA, apA);
	return 1;
}
}   // namespace ns_CombatArea_lambda_5a5097b3_operator_call

// @f4 0x140ffe290
namespace ns_CombatMathUtilities_GenericShape_operator_assign_Box {
void* CombatMathUtilities_GenericShape_operator_assign_Box(void* destination, const void* source)
{
    memcpy_s(destination, 0xa0, source, 0x60);
    return destination;
}
}   // namespace ns_CombatMathUtilities_GenericShape_operator_assign_Box

// @f4 0x140ffe2c0
namespace ns_CombatMathUtilities_GenericShape_operator_assign_Sphere {
void* CombatMathUtilities_GenericShape_operator_assign_Sphere(void* destination, const void* source)
{
    memcpy_s(destination, 0xa0, source, 0x14);
    return destination;
}
}   // namespace ns_CombatMathUtilities_GenericShape_operator_assign_Sphere

// @f4 0x140ffe300
namespace ns_CombatBlackboard_Add_TESObjectREFR {
struct RecursiveLock
{
    uint32_t owner;
    long depth;
};

void BSReadWriteLock_LockForWrite(RecursiveLock* lock);
void BSReadWriteLock_UnlockWrite(RecursiveLock* lock);

struct LockScope
{
    RecursiveLock* lock;

    void Enter(RecursiveLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

struct GroupKey;

struct Binding
{
    uint32_t id;
};

struct BindingTable
{
    uint8_t tableData[0x28];
};

struct BindingGroup
{
    void* key;
    BindingTable bindings;
};

struct BindingRegistry
{
    uint8_t registryData[0x40];
    RecursiveLock lock;

    BindingGroup* CombatBlackboard_GetData_TESObjectREFR(const GroupKey& key);
    void CombatBlackboard_Add_TESObjectREFR(const GroupKey& key, const Binding& binding);
};

void BSTScatterTableBase_SetAtImpl_PipboyMapData_4(BindingTable* table, const uint32_t& id, const Binding& binding);

void BindingRegistry::CombatBlackboard_Add_TESObjectREFR(const GroupKey& key, const Binding& binding)
{
    LockScope scope;
    scope.Enter(&lock);
    BindingGroup* group = CombatBlackboard_GetData_TESObjectREFR(key);
    BSTScatterTableBase_SetAtImpl_PipboyMapData_4(&group->bindings, binding.id, binding);
    scope.Leave();
}
}   // namespace ns_CombatBlackboard_Add_TESObjectREFR

// @f4 0x140ffe370
namespace ns_BSTSetBase_CopyTo_TESObjectREFR {
// An element of the trailing array: the second word holds a reference that is
// released by BSTScatterTableKernel_NoOpFunctor_PipboyMapData before the slot is cleared.
struct Element {
    void* unk00;
    void* ref;
};

// Container whose elements are released before it is reused as a source.
struct Source {
    void* unk00;      // 0x00
    uint32_t unk08;   // 0x08
    uint32_t count;   // 0x0c
    uint32_t field10; // 0x10
    uint32_t field14; // 0x14
    void* unk18;      // 0x18
    void* unk20;      // 0x20
    Element* items;   // 0x28
};

// One-element array view handed to the copy helper.
struct ArrayView {
    void** data;
};

void BSTScatterTableKernel_NoOpFunctor_PipboyMapData(void* a1, void* a2);
void BSTScatterTableBase_ForEachImpl_BSPointerHandle_CopyValues(void* dst, ArrayView* src);

void BSTSetBase_CopyTo_TESObjectREFR(Source* self, Source* other)
{
    if (self == other)
        return;

    Element* items = other->items;
    if (items != nullptr) {
        uint32_t remaining = other->count;
        if (remaining != 0) {
            while (remaining--) {
                if (items->ref != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_PipboyMapData(items, items);
                    items->ref = nullptr;
                }
                items = reinterpret_cast<Element*>(reinterpret_cast<char*>(items) + sizeof(Element));
            }
        }
    } else {
        other->count = 0;
    }

    uint32_t n = other->count;
    other->field10 = n;
    other->field14 = n;

    void* element = other;
    ArrayView view;
    view.data = &element;
    BSTScatterTableBase_ForEachImpl_BSPointerHandle_CopyValues(reinterpret_cast<void*>(reinterpret_cast<char*>(self) + 8), &view);
}
}   // namespace ns_BSTSetBase_CopyTo_TESObjectREFR

// @f4 0x140ffe410
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatActorKilledEvent {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatActorKilledEvent(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatActorKilledEvent(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatActorKilledEvent;
    return apArg1;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatActorKilledEvent

// @f4 0x140ffe440
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatGroupMergedEvent {
// The object being set up: the base part, then the handler that acts on it.
// src: reasoned name
struct HandlerObject {
    unsigned char unknown00[0x10];  // 0x00
    void (*handler)(void*, void*);  // 0x10
};

extern "C" HandlerObject* CombatPtr_ctor(HandlerObject* self, void* arg);
extern "C" void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatGroupMergedEvent(void* self, void* arg);

// Builds the object on the caller's storage, installing the handler.
// src: reasoned name
HandlerObject* MakeHandlerObject(HandlerObject* self, void* arg)
{
    CombatPtr_ctor(self, arg);
    self->handler = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatGroupMergedEvent;
    return self;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatGroupMergedEvent

// @f4 0x140ffe470
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatHoldPositionAreaInvalidatedEvent {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatHoldPositionAreaInvalidatedEvent(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatHoldPositionAreaInvalidatedEvent(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatHoldPositionAreaInvalidatedEvent;
    return apArg1;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatHoldPositionAreaInvalidatedEvent

// @f4 0x140ffe4a0
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatActorKilledEvent {
// src: PC_PDB_2019 0x140ffe4a0

class CombatActorKilledEvent
{
public:
    Actor& rActor;
    Actor* pAttacker;
};

namespace CombatDelegateUtilities
{
    template <class T, class R, class A>
    class CombatDelegateFactory1;
}

class CombatPtr
{
protected:
    void* GetObjectA() const;
    template <class T, class R, class A> friend class CombatDelegateUtilities::CombatDelegateFactory1;
private:
    const void* pPointer;
    unsigned int uiOffset;
};

struct HoldAreaEntry
{
    int32_t iHoldArea;
    uint8_t unk04[0xb4];
};

class CombatAreaHoldPosition
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void SaveGame(void* apBuffer);
    virtual void LoadGame(void* apBuffer);
    virtual void Unk28();
    virtual void Unk30();
    virtual bool CheckLocation(const NiPoint3& arPoint, float afRadius) const;

    void ProcessEvent(CombatActorKilledEvent const& arEvent);

protected:
    void InvalidateActiveArea();
    template <class T, class R, class A> friend class CombatDelegateUtilities::CombatDelegateFactory1;

private:
    uint8_t unk08[0x24];
    uint8_t bAreaEnabled;
    uint8_t unk2d[0xbb];
    HoldAreaEntry* pAreas;
    uint8_t unkF0[0x18];
    int32_t iActiveArea;
};

namespace CombatDelegateUtilities
{
    template <class T, class R, class A>
    class CombatDelegateFactory1
    {
    public:
        template <R (T::*F)(A)>
        static void EvaluateFunction(CombatPtr const& arObjectPtr, A aArgument1);
    };

    template <>
    template <>
    void CombatDelegateFactory1<CombatAreaHoldPosition, void, CombatActorKilledEvent const&>
        ::EvaluateFunction<&CombatAreaHoldPosition::ProcessEvent>(CombatPtr const& arObjectPtr, CombatActorKilledEvent const& aArgument1)
    {
        CombatAreaHoldPosition* pObject = (CombatAreaHoldPosition*)arObjectPtr.GetObjectA();
        if (!pObject->bAreaEnabled)
            return;
        if (pObject->iActiveArea < 0)
            return;
        if (pObject->pAreas[(uint32_t)pObject->iActiveArea].iHoldArea != 2)
            return;
        const NiPoint3& point = aArgument1.rActor.data.Location;
        if (pObject->CheckLocation(point, 0.0f))
            pObject->InvalidateActiveArea();
    }
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatActorKilledEvent

// @f4 0x140ffe510
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatGroupMergedEvent {
extern "C" unsigned char CombatAreaInvalidatedAreaSetKey[];

// src: PDB 1.10.155
struct HoldAreaEntry
{
    unsigned int areaType;               // +0x00
    unsigned char pad[0xac];             // +0x04
    unsigned __int64 invalidatedHandle;  // +0xb0
};

// src: PDB 1.10.155  CombatAreaHoldPosition
struct LocalCombatAreaHoldPosition
{
    unsigned char pad0[0x2c];
    bool bEnabled;                        // +0x2c
    unsigned char pad1[0xe8 - 0x2d];
    HoldAreaEntry* holdAreas;   // +0xe8
    unsigned char pad2[0x108 - 0xf0];
    int activeAreaIndex;                  // +0x108
};

struct LocalCombatGroup
{
    unsigned char pad[0x78];
    void* blackboard;    // +0x78
};

// src: PDB 1.10.155  CombatGroupMergedEvent
struct LocalCombatGroupMergedEvent
{
    LocalCombatGroup* newGroup;      // +0x00  (CombatGroup& rNewGroup)
    LocalCombatGroup* mergingGroup;  // +0x08
};

extern "C" {
void* CombatPtr_GetObjectA(void* combatPtr);  // CombatPtr::GetObjectA
bool CombatBlackboard_HasData(void* blackboard, const unsigned char* key, const void* handle);
void CombatAreaHoldPosition_SetActiveArea(void* object, int index);  // CombatAreaHoldPosition::SetActiveArea
}

// CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition, void,
// CombatGroupMergedEvent const&>::EvaluateFunction<&CombatAreaHoldPosition::ProcessEvent>
// src: PC_PDB_2019 0x140ffe510
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatGroupMergedEvent(void* arObjectPtr, LocalCombatGroupMergedEvent* aArgument1)
{
    LocalCombatAreaHoldPosition* objectA =
        (LocalCombatAreaHoldPosition*)CombatPtr_GetObjectA(arObjectPtr);
    if (objectA->bEnabled)
    {
        int activeIndex = objectA->activeAreaIndex;
        if (activeIndex >= 0)
        {
            unsigned __int64 slot = (unsigned int)activeIndex;
            HoldAreaEntry* entries = objectA->holdAreas;
            if (entries[slot].areaType == 2)
            {
                void* blackboard = aArgument1->newGroup->blackboard;
                if (CombatBlackboard_HasData(blackboard, CombatAreaInvalidatedAreaSetKey,
                                  &entries[slot].invalidatedHandle))
                {
                    CombatAreaHoldPosition_SetActiveArea(objectA, objectA->activeAreaIndex - 1);
                }
            }
        }
    }
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatGroupMergedEvent

// @f4 0x140ffe590
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatHoldPositionAreaInvalidatedEvent {
struct Entry {
    int kind;
    char pad[0xac];
    int id;
    int pad2;
};

struct Info {
    int pad[2];
    int id;
    int kind;
};

struct Arr {
    Entry* data;
    uint32_t cap;
    uint32_t size;
};

struct State {
    char pad0[0x2c];
    char active;
    char pad1[0xbb];
    Arr entries;
    char pad2[0xc];
    float threshold;
    int index;
};

extern const float real_ff7fffff;
State* CombatPtr_GetObjectA(void* self) throw();
void CombatAreaHoldPosition_SetActiveArea(State* state, int index) throw();

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatHoldPositionAreaInvalidatedEvent(void* self, Info* info) {
    State* s = CombatPtr_GetObjectA(self);
    if (s->active) {
        int idx = s->index;
        if (idx >= 0) {
            Entry* data = s->entries.data;
            uint32_t i = idx;
            if (data[i].kind == info->kind && data[i].id == info->id) {
                if (data[i].kind != 1 || !(real_ff7fffff >= s->threshold))
                    CombatAreaHoldPosition_SetActiveArea(s, idx - 1);
            }
        }
    }
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatHoldPositionAreaInvalidatedEvent

// @f4 0x140ffe610
namespace ns_BSTSetBase_ForEach_BSPointerHandle_CopyValues {
void BSTScatterTableBase_ForEachImpl_BSPointerHandle_CopyValues(void* self, void** value);

void BSTSetBase_ForEach_BSPointerHandle_CopyValues(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_BSPointerHandle_CopyValues((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_BSPointerHandle_CopyValues

// @f4 0x140ffe630
namespace ns_BSTSetBase_ForEach_lambda_5a5097b3 {
void BSTScatterTableBase_ForEachImpl_lambda_5a5097b3(void* self, void** value);

void BSTSetBase_ForEach_lambda_5a5097b3(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_lambda_5a5097b3((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_5a5097b3

// @f4 0x140ffe650
namespace ns_BSTSetBase_ForEach_lambda_7ac1b119 {
void BSTScatterTableBase_ForEachImpl_lambda_7ac1b119(void* self, void** value);

void BSTSetBase_ForEach_lambda_7ac1b119(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_lambda_7ac1b119((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_7ac1b119

// @f4 0x140ffe670
namespace ns_BSTScatterTableBase_ForEachImpl_BSPointerHandle_CopyValues {
struct Entry {
    uint32_t key;
    uint32_t field_4;
    void* value;
};

struct Table {
    uint32_t field_0;
    uint32_t bucket_count;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

static bool IsEmpty(const Entry* entry, const Entry* scan_end) { return entry < scan_end && entry->value == nullptr; }

struct Sub {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct Node {
    uint64_t field_0;
    Sub sub;
};

struct Holder {
    Node* node;
};

void BSCRC32_GenerateCRC_2(int* result, uint32_t key, int flag);
bool BSTScatterTableKernel_SetAt_PipboyMapData_2(Sub* sub, uint64_t field, int index, Entry* entry, Entry* entry_copy, uint8_t* out);
void BSTScatterTableBase_Rehash_PipboyMapData(Sub* sub);

// Walks the occupied entries of a table and retries a step for each one until it succeeds.
void BSTScatterTableBase_ForEachImpl_BSPointerHandle_CopyValues(Table* table, Holder* const& holder) {
    Entry* entry = nullptr;
    Entry* scan_end = nullptr;
    if (table->entries != nullptr) {
        entry = table->entries;
        scan_end = table->entries + table->bucket_count;
        while (IsEmpty(entry, scan_end))
            ++entry;
    }
    Entry* end = nullptr;
    if (table->entries != nullptr) {
        end = table->entries + table->bucket_count;
    }
    while (entry != end) {
        Sub* sub = &holder->node->sub;
        int slot;
        BSCRC32_GenerateCRC_2(&slot, entry->key, 0);
        int index = slot;
        uint8_t out;
        while (!BSTScatterTableKernel_SetAt_PipboyMapData_2(sub, sub->field_20, index, entry, entry, &out)) {
            BSTScatterTableBase_Rehash_PipboyMapData(sub);
        }
        do {
            ++entry;
        } while (entry < scan_end && entry->value == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSPointerHandle_CopyValues

// @f4 0x140ffe780
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5a5097b3 {
struct Entry {
    uint32_t key;
    uint32_t field_4;
    void* value;
};

struct Table {
    uint32_t field_0;
    uint32_t bucket_count;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

static bool IsEmpty(const Entry* entry, const Entry* scan_end) { return entry < scan_end && entry->value == nullptr; }

struct Sub {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct Node {
    uint64_t field_0;
    Sub sub;
};

struct Holder {
    Node* node;
};

void BSCRC32_GenerateCRC_2(int* result, uint32_t key, int flag);
bool BSTScatterTableKernel_SetAt_PipboyMapData_2(Sub* sub, uint64_t field, int index, Entry* entry, Entry* entry_copy, uint8_t* out);
void BSTScatterTableBase_Rehash_PipboyMapData(Sub* sub);

// Walks the occupied entries of a table and retries a step for each one until it succeeds.
void BSTScatterTableBase_ForEachImpl_lambda_5a5097b3(Table* table, Holder* const& holder) {
    Entry* entry = nullptr;
    Entry* scan_end = nullptr;
    if (table->entries != nullptr) {
        entry = table->entries;
        scan_end = table->entries + table->bucket_count;
        while (IsEmpty(entry, scan_end))
            ++entry;
    }
    Entry* end = nullptr;
    if (table->entries != nullptr) {
        end = table->entries + table->bucket_count;
    }
    while (entry != end) {
        Sub* sub = &holder->node->sub;
        int slot;
        BSCRC32_GenerateCRC_2(&slot, entry->key, 0);
        int index = slot;
        uint8_t out;
        while (!BSTScatterTableKernel_SetAt_PipboyMapData_2(sub, sub->field_20, index, entry, entry, &out)) {
            BSTScatterTableBase_Rehash_PipboyMapData(sub);
        }
        do {
            ++entry;
        } while (entry < scan_end && entry->value == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5a5097b3

// @f4 0x140ffe990
namespace ns_CombatBlackboard_Get_TESObjectREFR {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint8_t padc[0x4];
    Entry* next;
};

extern "C" void BSReadWriteLock_LockForRead(void* lock);
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t key, int seed);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);

struct LockGuard {
    void* lock;
    LockGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~LockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

class HashTable {
public:
    uint32_t unk0;
    uint32_t unk4;
    uint32_t unk8;
    uint32_t capacity;
    uint64_t unk10;
    Entry* sentinel;
    uint64_t unk20;
    Entry* table;

    bool Find(uint64_t key, Entry** out) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* tbl = table;
        Entry* found = 0;
        if (tbl) {
            Entry* e = tbl + (uint64_t)((capacity - 1) & hash);
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok) {
            *out = found;
        }
        return ok;
    }
};

class Owner {
public:
    uint64_t CombatBlackboard_Get_TESObjectREFR(uint64_t key);

    HashTable table;
    uint64_t base;
    uint64_t unk38;
    uint64_t lock;
};

uint64_t Owner::CombatBlackboard_Get_TESObjectREFR(uint64_t key)
{
    LockGuard guard((uint8_t*)this + 0x40);
    uint64_t result = 0;
    Entry* found = 0;
    if (table.Find(key, &found)) {
        uint32_t val = found->value;
        if (!(val & 0xf0000000)) {
            result = base + val;
        }
    }
    return result;
}
}   // namespace ns_CombatBlackboard_Get_TESObjectREFR

// @f4 0x140ffea50
namespace ns_CombatBlackboard_GetData_TESObjectREFR {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class TESObjectREFR;

// src: symbol map (BSUntypedPointerHandle<IndexBits, AgeBits>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle;

// src: symbol map (BSPointerHandle<T, Handle>)
template <class T, class Handle>
class BSPointerHandle;

// src: symbol map (BSTSet<Key, HashPolicy>)
template <class Key, template <class> class HashPolicy>
class BSTSet;

typedef BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> RefHandleSet;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // A value slot on a stack: the stack and the slot's offset.  src: reasoned name
    struct Handle
    {
        Handle(CombatBehaviorStack* apStack, uint32_t auiOffset) : pStack(apStack), uiOffset(auiOffset) {}
        // Address of the slot (0 without a stack).  src: reasoned name
        void* GetData() const
        {
            void* pdata = 0;
            if (pStack)
                pdata = pStack->GetData(uiOffset);
            return pdata;
        }

        CombatBehaviorStack* pStack;    // 00
        uint32_t uiOffset;              // 08
    };

    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    Handle Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const Handle handle(this, uiSize);
        uiSize = uinewSize;
        return handle;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    T& GetData(const CombatBlackboardKey<T>& arKey);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x140ffea50
template <>
RefHandleSet& CombatBlackboard::GetData<RefHandleSet>(const CombatBlackboardKey<RefHandleSet>& arKey)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset = 0;
    if (!Map.m_table.GetAt(&arKey, uiOffset) || (uiOffset & 0xf0000000)) {
        const uint32_t uiSize = arKey.GetSize();
        const CombatBehaviorStack::Handle handle = !(uiOffset & 0xf0000000) ? Stack.Allocate(uiSize)
                                                                             : CombatBehaviorStack::Handle(&Stack, uiOffset & 0x0fffffff);
        uiOffset = handle.uiOffset;
        void* pdata = handle.GetData();
        memset(pdata, 0, uiSize);
        arKey.Construct(pdata);
        Map.m_table.SetAt(&arKey, uiOffset);
    }
    RefHandleSet& rdata = *(RefHandleSet*)Stack.GetData(uiOffset);
    lock.Release();
    return rdata;
}
}   // namespace ns_CombatBlackboard_GetData_TESObjectREFR

// @f4 0x140ffed10
namespace ns_CombatBlackboard_HasData_TESObjectREFR {
// The holder owns a lock at +0x40 and a table of entries searched by key.
// src: reasoned from the lock and lookup helpers the holder calls.
struct EntryHolder {
    char pad00[0x40];
    BSSpinLock lock;  // +0x40
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void* CombatBlackboard_Get_TESObjectREFR(EntryHolder* holder, const void* key);
bool BSTSetBase_GetIsElement_TESObjectREFR(const void* entry, const void* key);
}

// Keeps the holder's lock held until the guarded lookup leaves its scope.
struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* value) : lock(value) { BSReadWriteLock_LockForRead(lock); }
    ~SpinLockGuard() {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

bool CombatBlackboard_HasData(EntryHolder* holder, const void* key, const void* value)
{
    SpinLockGuard guard(&holder->lock);
    const void* entry = CombatBlackboard_Get_TESObjectREFR(holder, key);
    bool result;
    if (entry && BSTSetBase_GetIsElement_TESObjectREFR(entry, value))
        result = true;
    else
        result = false;
    return result;
}
}   // namespace ns_CombatBlackboard_HasData_TESObjectREFR

// @f4 0x140ffeeb0
namespace ns_CombatBlackboardUtilities_LoadObject_CombatArea {
extern int BSUntypedPointerHandle_21_5_hNull;
extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char TESObjectREFR_RTTI_Type_Descriptor[];

extern "C" void* __RTDynamicCast(void*, long, void*, void*, int);
int BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void* BGSLoadGameBuffer_LoadFormID(void*, void*);
void* TESForm_GetFormByNumericID(int);
void BSCRC32_GenerateCRC_2(void*, int, int);
void BSTScatterTableBase_Rehash_PipboyMapData(void*);

struct TESObjectREFRHandle
{
    uint32_t m_handle;

    TESObjectREFRHandle() { m_handle = BSUntypedPointerHandle_21_5_hNull; }
    TESObjectREFRHandle(const TESObjectREFRHandle& other) : m_handle(other.m_handle) {}
    TESObjectREFRHandle& operator=(const TESObjectREFRHandle& other) { m_handle = other.m_handle; return *this; }
    bool operator==(const TESObjectREFRHandle& other) const { return m_handle == other.m_handle; }
};

TESObjectREFRHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR*);

static TESObjectREFRHandle GetHandle(TESObjectREFR* apPointer)
{
    if (!apPointer || (apPointer->m_uiRefCount & 0x3ff) != 0)
        return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(apPointer);
    return TESObjectREFRHandle();
}

struct HandleSetEntry
{
    TESObjectREFRHandle key;
    HandleSetEntry* next;
};

struct HandleSetTable
{
    static uint32_t CalcHash(const TESObjectREFRHandle& arKey)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, arKey.m_handle, 0);
        return hash;
    }

    HandleSetEntry* GetFreeEntry(HandleSetEntry* apEntries)
    {
        HandleSetEntry* free = 0;
        const uint32_t freeCount = m_freeCount;
        if (freeCount) {
            do {
                m_freeIndex = (m_freeIndex - 1) & (m_capacity - 1);
                HandleSetEntry* candidate = &apEntries[m_freeIndex];
                if (!candidate->next)
                    free = candidate;
            } while (!free);
            m_freeCount = freeCount - 1;
        }
        return free;
    }

    __forceinline void Insert(TESObjectREFRHandle aKey)
    {
        const uint32_t hash = CalcHash(aKey);
        for (;;) {
            HandleSetEntry* entries = m_entries;
            if (entries) {
                const uint32_t mask = m_capacity - 1;
                HandleSetEntry* entry = &entries[hash & mask];
                if (!entry->next) {
                    HandleSetEntry* sentinel = m_sentinel;
                    entry->key = aKey;
                    entry->next = sentinel;
                    --m_freeCount;
                    return;
                }
                HandleSetEntry* iter = entry;
                do {
                    if (iter->key == aKey)
                        return;
                    iter = iter->next;
                } while (iter != m_sentinel);
                HandleSetEntry* free = GetFreeEntry(entries);
                if (free) {
                    HandleSetEntry* home = &entries[CalcHash(entry->key) & (m_capacity - 1)];
                    if (entry == home) {
                        HandleSetEntry* next = entry->next;
                        free->key = aKey;
                        free->next = next;
                        entry->next = free;
                    } else {
                        HandleSetEntry* prev = home;
                        while (prev->next != entry)
                            prev = prev->next;
                        memcpy_s(free, sizeof(HandleSetEntry), entry, sizeof(HandleSetEntry));
                        prev->next = free;
                        HandleSetEntry* sentinel = m_sentinel;
                        entry->key = aKey;
                        entry->next = sentinel;
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash_PipboyMapData(this);
        }
    }

    uint32_t m_pad00;
    uint32_t m_capacity;
    uint32_t m_freeCount;
    uint32_t m_freeIndex;
    HandleSetEntry* m_sentinel;
    uint64_t m_pad18;
    HandleSetEntry* m_entries;
};

struct HandleSet
{
    uint64_t m_pad00;
    HandleSetTable m_table;
};

void CombatBlackboardUtilities_LoadObject_CombatArea(void* apLoadGameBuffer, HandleSet& arObject)
{
    const uint32_t uiCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    for (uint32_t i = 0; i < uiCount; ++i) {
        uint32_t uiFormID = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &uiFormID);
        TESObjectREFR* refr = (TESObjectREFR*)__RTDynamicCast(TESForm_GetFormByNumericID(uiFormID), 0, TESForm_RTTI_Type_Descriptor, TESObjectREFR_RTTI_Type_Descriptor, 0);
        TESObjectREFRHandle handle = GetHandle(refr);
        arObject.m_table.Insert(handle);
    }
}
}   // namespace ns_CombatBlackboardUtilities_LoadObject_CombatArea

// @f4 0x140fff0d0
namespace ns_CombatBlackboardUtilities_MergeObjects_BSTSet_BSPointerHandle {
// src: reasoned layout from this function: the second argument (the target at +8)
struct PointerTargetOwner {
    uint8_t unk00[8];
    uint8_t target[8];   // 08
};

void BSTScatterTableBase_ForEachImpl_lambda_5a5097b3(void* target, void* argument);   // handles the target

// src: the function's name is not known. Passes owner + 8 and the address of a pointer to the first argument to
// BSTScatterTableBase_ForEachImpl_lambda_5a5097b3, then returns true.
bool CombatBlackboardUtilities_MergeObjects_BSTSet_BSPointerHandle(void* value, PointerTargetOwner* owner)
{
    void* copy = value;
    void* pointer = &copy;
    BSTScatterTableBase_ForEachImpl_lambda_5a5097b3(owner->target, &pointer);
    return true;
}
}   // namespace ns_CombatBlackboardUtilities_MergeObjects_BSTSet_BSPointerHandle

// @f4 0x140fff110
namespace ns_CombatController_NotifyGroupMembers {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

struct UnlockGuard {
    explicit UnlockGuard(BSSpinLock* l)
        : target(l->owningThread == GetCurrentThreadId() ? l : 0) {
        if (target) {
            target->Unlock();
        }
    }
    ~UnlockGuard() {
        if (target) {
            target->Lock();
        }
    }
    BSSpinLock* target;
};

struct Obj {
    uint8_t unk00[0x30];
    BSSpinLock lock;
    uint8_t unk38[8];
    void* ptr40;
};

extern "C" void CombatGroup_NotifyMembers_CombatHoldPositionAreaInvalidatedEvent(void* p, void* a, void* b);

void CombatController_NotifyGroupMembers(Obj* self, void* a, void* b) {
    UnlockGuard guard(&self->lock);
    CombatGroup_NotifyMembers_CombatHoldPositionAreaInvalidatedEvent(self->ptr40, a, b);
}
}   // namespace ns_CombatController_NotifyGroupMembers

// @f4 0x140fff390
namespace ns_CombatGroup_NotifyMembers_CombatHoldPositionAreaInvalidatedEvent {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct NiPointerActor;

extern "C" {
void __declspec(noalias) BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned int* handle, NiPointerActor* outActor);
void CombatEventSource_NotifyInternal_CombatHoldPositionAreaInvalidatedEvent(void* controller, const void* event);
}

struct Actor;
struct CombatSuppressiveFireRequest;    // src: PDB 1.10.155

struct CombatMember {           // src: PDB 1.10.155
    unsigned int handle;
    char pad[20];
};

struct MemberArray {            // src: PDB 1.10.155 (BSTArray shape)
    CombatMember* pBuffer;
    unsigned __int64 allocator;
    unsigned int size;
};

struct HandleRefObject {        // src: PDB 1.10.155
    virtual void DestroyUnused();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct Actor {                  // src: PDB 1.10.155
    char pad0[0x20];
    HandleRefObject refObject;
    char pad1[0x2F8];
    void* pCombatController;
};

struct NiPointerActor {         // src: PDB 1.10.155
    Actor* m_pObject;
};

struct CombatHandlePtr {        // src: PDB 1.10.155
    NiPointerActor spObject;
    Actor* pObject;
};

struct CombatGroup {            // src: PDB 1.10.155
    char pad0[0x20];
    MemberArray MemberArray;

    template <class T> void NotifyMembers(const T& arEvent, Actor* apIgnoreMember) const;
};

template <class T>
void CombatGroup::NotifyMembers(const T& arEvent, Actor* apIgnoreMember) const  // src: PC_PDB_2019 0x140fff390
{
    for (unsigned int i = 0; i < MemberArray.size; ++i)
    {
        CombatHandlePtr spmember;
        spmember.spObject.m_pObject = nullptr;
        unsigned int handle = MemberArray.pBuffer[i].handle;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &spmember.spObject);
        Actor* m_pObject = spmember.spObject.m_pObject;
        spmember.pObject = m_pObject;
        if (m_pObject != nullptr)
        {
            void* pCombatController = m_pObject->pCombatController;
            if (pCombatController != nullptr && m_pObject != apIgnoreMember)
                CombatEventSource_NotifyInternal_CombatHoldPositionAreaInvalidatedEvent(pCombatController, &arEvent);
            HandleRefObject* ref = &m_pObject->refObject;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
}

// Instantiate the specialization the game uses.
template void CombatGroup::NotifyMembers<CombatSuppressiveFireRequest>(const CombatSuppressiveFireRequest& arEvent, Actor* apIgnoreMember) const;
}   // namespace ns_CombatGroup_NotifyMembers_CombatHoldPositionAreaInvalidatedEvent

// @f4 0x140fff480
namespace ns_CombatBlackboardUtilities_SaveObject_TESObjectREFR {
// A reference held by a handle lookup (no destructor; released by hand).
struct RefPointer {
    TESObjectREFR* object;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& handle, RefPointer& out);

struct RefTarget {
    void BGSSaveGameBuffer_SaveFormID_TESForm(TESObjectREFR* ref, bool flag);
    void CombatBlackboardUtilities_SaveObject_TESObjectREFR(const uint32_t& handle);
};

// Resolves the handle and passes the reference on.
void RefTarget::CombatBlackboardUtilities_SaveObject_TESObjectREFR(const uint32_t& handle)
{
    uint32_t id = handle;
    RefPointer ref = { 0 };
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(id, ref);
    RefPointer held = ref;
    BGSSaveGameBuffer_SaveFormID_TESForm(held.object, false);
    if (held.object)
        held.object->DecRefCount();
}
}   // namespace ns_CombatBlackboardUtilities_SaveObject_TESObjectREFR

// @f4 0x140fff4f0
namespace ns_CombatBlackboardUtilities_SaveObject_BSTSet_TESObjectREFR {
struct Source;

void BGSSaveGameBuffer_SaveVariableSizedValue(Source* source, uint32_t diff);
void BSTScatterTableBase_ForEachImpl_lambda_7ac1b119(uint32_t* field, Source**** sourceChain);

struct Object
{
    uint8_t unknown000[8];
    uint32_t unknown008;
    uint32_t unknown00c;
    uint32_t unknown010;
};

void CombatBlackboardUtilities_SaveObject_BSTSet_TESObjectREFR(Source* source, Object* object)
{
    BGSSaveGameBuffer_SaveVariableSizedValue(source, object ? object->unknown00c - object->unknown010 : 0);

    Source** sourceRef = &source;
    Source*** chain = &sourceRef;
    BSTScatterTableBase_ForEachImpl_lambda_7ac1b119(&object->unknown008, &chain);
}
}   // namespace ns_CombatBlackboardUtilities_SaveObject_BSTSet_TESObjectREFR

// @f4 0x140fff5a0
namespace ns_AutoRegisterCombatObject_CombatAreaHoldPosition_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_CombatAreaHoldPosition;
extern char AutoRegisterCombatObject_CombatAreaHoldPosition_vftable;
extern unsigned int CombatAreaHoldPosition_GetClassType_uiclassType;
extern unsigned int CombatAreaHoldPosition_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatAreaHoldPosition_ctor(Registrant* object)
{
    if ((CombatAreaHoldPosition_GetClassType_local_static_guard & 1) == 0) {
        CombatAreaHoldPosition_GetClassType_local_static_guard |= 1;
        CombatAreaHoldPosition_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatAreaHoldPosition");
    }
    unsigned int handle;
    unsigned int id = CombatAreaHoldPosition_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatAreaHoldPosition;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatAreaHoldPosition_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatAreaHoldPosition_ctor

// @f4 0x140fff690
namespace ns_AutoRegisterCombatObject_CombatAreaReference_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_CombatAreaReference;
extern char AutoRegisterCombatObject_CombatAreaReference_vftable;
extern unsigned int CombatAreaReference_GetClassType_uiclassType;
extern unsigned int CombatAreaReference_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatAreaReference_ctor(Registrant* object)
{
    if ((CombatAreaReference_GetClassType_local_static_guard & 1) == 0) {
        CombatAreaReference_GetClassType_local_static_guard |= 1;
        CombatAreaReference_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatAreaReference");
    }
    unsigned int handle;
    unsigned int id = CombatAreaReference_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatAreaReference;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatAreaReference_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatAreaReference_ctor

// @f4 0x140fff780
namespace ns_AutoRegisterCombatObject_CombatAreaShape_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_CombatAreaShape;
extern char AutoRegisterCombatObject_CombatAreaShape_vftable;
extern unsigned int CombatAreaShape_GetClassType_uiclassType;
extern unsigned int CombatAreaShape_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatAreaShape_ctor(Registrant* object)
{
    if ((CombatAreaShape_GetClassType_local_static_guard & 1) == 0) {
        CombatAreaShape_GetClassType_local_static_guard |= 1;
        CombatAreaShape_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatAreaShape");
    }
    unsigned int handle;
    unsigned int id = CombatAreaShape_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatAreaShape;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatAreaShape_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatAreaShape_ctor

// @f4 0x140fff870
namespace ns_AutoRegisterCombatObject_CombatAreaStandard_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_CombatAreaStandard;
extern char AutoRegisterCombatObject_CombatAreaStandard_vftable;
extern unsigned int CombatAreaStandard_GetClassType_uiclassType;
extern unsigned int CombatAreaStandard_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatAreaStandard_ctor(Registrant* object)
{
    if ((CombatAreaStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatAreaStandard_GetClassType_local_static_guard |= 1;
        CombatAreaStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatAreaStandard");
    }
    unsigned int handle;
    unsigned int id = CombatAreaStandard_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatAreaStandard;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatAreaStandard_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatAreaStandard_ctor

// @f4 0x140fff960
namespace ns_AutoRegisterCreator_ctor_CombatAreaHoldPosition {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAreaHoldPosition;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatAreaHoldPosition

// @f4 0x140fff9b0
namespace ns_AutoRegisterCreator_ctor_CombatAreaReference {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAreaReference;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatAreaReference, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatAreaReference

// @f4 0x140fffa00
namespace ns_AutoRegisterCreator_ctor_CombatAreaShape {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAreaShape;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatAreaShape, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatAreaShape

// @f4 0x140fffa50
namespace ns_AutoRegisterCreator_ctor_CombatAreaStandard {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAreaStandard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatAreaStandard, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatAreaStandard

// @f4 0x140fffaa0
namespace ns_AutoRegisterFactory_ctor_CombatAreaHoldPosition {
// Combat-object types from the hold-position factory registration's RTTI. src: RTTI
class CombatAreaHoldPosition {};
class CombatObjectBase {};
template <class T, class Base> struct BSTDerivedCreator {};
template <class Key, class T, unsigned int Capacity> class BSTCreateFactoryManager {};

void* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* manager, unsigned int* key, void** value);

typedef BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase> CombatAreaHoldPositionCreator;
typedef BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512> CombatObjectFactoryManager;

// Registers the combat-area hold-position creator with the object factory on construction.
// src: RTTI (AutoRegisterFactory, BSTDerivedCreator)
template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(unsigned int* key)
    {
        void* self = this;
        BSTScatterTableBase_SetAtImpl_CombatObjectBase_512((char*)BSTSingletonImplicit_QInstance_CombatObjectBase() + 8, key, &self);
    }

    virtual void Unregister() {}
};

template class AutoRegisterFactory<CombatAreaHoldPositionCreator, CombatObjectFactoryManager>;
}   // namespace ns_AutoRegisterFactory_ctor_CombatAreaHoldPosition

// @f4 0x140fffaf0
namespace ns_AutoRegisterFactory_ctor_CombatAreaReference {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAreaReference;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatAreaReference

// @f4 0x140fffb40
namespace ns_AutoRegisterFactory_ctor_CombatAreaShape {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAreaShape;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatAreaShape

// @f4 0x140fffb90
namespace ns_AutoRegisterFactory_ctor_CombatAreaStandard {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAreaStandard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatAreaStandard

// @f4 0x140fffbe0
namespace ns_BSTArray_ctor_CombatAreaHoldPosition {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_CombatAreaHoldPosition(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_CombatAreaHoldPosition

// @f4 0x140fffc40
namespace ns_BSTSet_ctor_TESObjectREFR {
// The end marks of the hash maps.  src: reasoned (.data)
extern uint32_t BSTScatterTableKernel_deadbeef_5;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// A set of reference handles.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSTSet {
public:
    BSTSet(BSTSet& other);

    // BSTSetBase<...>::CopyTo  // src: modding community (Buffout 4 PDB)
    void BSTSetBase_CopyTo_TESObjectREFR(BSTSet& destination);

    BSTHashMap<&BSTScatterTableKernel_deadbeef_5> table;
};

// src: modding community (Buffout 4 PDB)
BSTSet::BSTSet(BSTSet& other)
{
    other.BSTSetBase_CopyTo_TESObjectREFR(*this);
}
}   // namespace ns_BSTSet_ctor_TESObjectREFR

// @f4 0x140fffc80
namespace ns_BSTSetBase_ctor_TESObjectREFR {
extern uint8_t BSTScatterTableKernel_deadbeef_5[];

#pragma pack(push, 4)
struct Object
{
    Object* BSTSetBase_ctor_TESObjectREFR(void* source); // constructor

    uint8_t  unk00[0xc];
    uint64_t unk0C; // 0x0c
    uint32_t unk14; // 0x14
    void*    unk18; // 0x18
    uint8_t  unk20[8];
    uint64_t unk28; // 0x28
};
#pragma pack(pop)

void BSTSetBase_CopyTo_TESObjectREFR(void* source, Object* object);

Object* Object::BSTSetBase_ctor_TESObjectREFR(void* source)
{
    unk0C = 0;
    unk14 = 0;
    unk18 = BSTScatterTableKernel_deadbeef_5;
    unk28 = 0;
    BSTSetBase_CopyTo_TESObjectREFR(source, this);
    return this;
}
}   // namespace ns_BSTSetBase_ctor_TESObjectREFR

// @f4 0x140fffcc0
namespace ns_BSTTuple_ctor_CombatAreaHoldPosition_HOLD_AREA_Area_CombatArea {
void CombatAreaHoldPosition_Area_ctor(void* apThis, void* apOther);

char* BSTTuple_ctor_CombatAreaHoldPosition_HOLD_AREA_Area_CombatArea(char* apThis, char* apOther)
{
	*reinterpret_cast<int*>(apThis) = *reinterpret_cast<int*>(apOther);
	CombatAreaHoldPosition_Area_ctor(apThis + 8, apOther + 8);
	return apThis;
}
}   // namespace ns_BSTTuple_ctor_CombatAreaHoldPosition_HOLD_AREA_Area_CombatArea

// @f4 0x140fffcf0
namespace ns_BSTTuple_ctor_CombatAreaHoldPosition_HOLD_AREA_Area_CombatArea_2 {
// The head of a record: a 32-bit value followed by an embedded container
// starting at offset 8.
struct RecordHead
{
    int value;
    int unk04;
};

void CombatAreaHoldPosition_Area_ctor(void* container, void* other);

// src: reasoned name (stores the incoming value, initialises the embedded
// container and returns the record).
RecordHead* BSTTuple_ctor_CombatAreaHoldPosition_HOLD_AREA_Area_CombatArea_2(RecordHead* self, const int* value, void* other)
{
    self->value = *value;
    CombatAreaHoldPosition_Area_ctor((unsigned char*)self + 8, other);
    return self;
}
}   // namespace ns_BSTTuple_ctor_CombatAreaHoldPosition_HOLD_AREA_Area_CombatArea_2

// @f4 0x140fffd40
namespace ns_CombatBlackboardKey_ctor_TESObjectREFR {
extern void* CombatBlackboardKey_vftable_TESObjectREFR[];  // the vtable of CombatBlackboardKey<AITimeStamp> (src: RTTI)
extern __declspec(thread) uint32_t etMemContextS;  // this thread's context word

class CombatBlackboardKeyRegistry;

// src: RTTI (CombatBlackboardKey<AITimeStamp>), seen as its vtable.
struct CombatBlackboardKeyView_AITimeStamp {
    void** vtable;  // 00
};

void CombatBlackboardMemberBase_ctor(CombatBlackboardKeyView_AITimeStamp* key);  // the base part's constructor
CombatBlackboardKeyRegistry* BSTSingletonImplicit_CombatBlackboardManager_QInstance();  // the registry
void CombatBlackboardManager_AddMember(CombatBlackboardKeyRegistry* registry, CombatBlackboardKeyView_AITimeStamp* key);  // registers the key

// src: RTTI (CombatBlackboardKey<AITimeStamp>'s constructor, written out as a free function). Builds the base part,
// sets the vtable and registers the key with the thread's context word set to 0x71 for the call; returns it.
CombatBlackboardKeyView_AITimeStamp* CombatBlackboardKey_ctor(CombatBlackboardKeyView_AITimeStamp* key)
{
    CombatBlackboardMemberBase_ctor(key);
    key->vtable = CombatBlackboardKey_vftable_TESObjectREFR;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x71;
    CombatBlackboardManager_AddMember(BSTSingletonImplicit_CombatBlackboardManager_QInstance(), key);
    etMemContextS = saved;
    return key;
}
}   // namespace ns_CombatBlackboardKey_ctor_TESObjectREFR

// @f4 0x140fffdb0
namespace ns_CombatBlackboardMember_ctor_BSTSet_BSPointerHandle {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void CombatBlackboardMemberBase_ctor(ConstructedObject* object);

extern const char CombatBlackboardMember_vftable_BSTSet_BSPointerHandle;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBlackboardMember_ctor_BSTSet_BSPointerHandle(ConstructedObject* object)
{
    CombatBlackboardMemberBase_ctor(object);
    object->vtable = &CombatBlackboardMember_vftable_BSTSet_BSPointerHandle;
    return object;
}
}   // namespace ns_CombatBlackboardMember_ctor_BSTSet_BSPointerHandle

// @f4 0x140fffde0
namespace ns_CombatDelegate_void_cdecl_CombatActorKilledEvent_ctor {
extern "C" {
    void CombatPtr_ctor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
    uint64_t unk_field_3;
};

TargetObject* CombatDelegate_void_cdecl_CombatActorKilledEvent_ctor(TargetObject* self, void* unk_arg1, void* unk_arg2) {
    CombatPtr_ctor(self);
    ((TargetObject*)self)->unk_field_2 = unk_arg2;
    return self;
}
}   // namespace ns_CombatDelegate_void_cdecl_CombatActorKilledEvent_ctor

// @f4 0x140fffe10
namespace ns_CombatDelegate_void_cdecl_CombatGroupMergedEvent_ctor {
// CombatDelegate_void_cdecl_CombatGroupMergedEvent_ctor: chained constructor.  CombatPtr_ctor initializes the base portion
// (first value + an invalid-status marker); this level also keeps the second value
// at offset 0x10 and returns the constructed object.
// src: reasoned name - chained constructor; original symbol not recovered.
void* CombatPtr_ctor(void* self, void* firstValue, void* secondValue);

void* CombatDelegate_void_cdecl_CombatGroupMergedEvent_ctor(void* self, void* firstValue, void* secondValue)
{
    CombatPtr_ctor(self, firstValue, secondValue);
    *(void**)((char*)self + 0x10) = secondValue;
    return self;
}
}   // namespace ns_CombatDelegate_void_cdecl_CombatGroupMergedEvent_ctor

// @f4 0x140fffe40
namespace ns_CombatDelegate_void_cdecl_CombatHoldPositionAreaInvalidatedEvent_ctor {
extern "C" {
    void CombatPtr_ctor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
    uint64_t unk_field_3;
};

TargetObject* CombatDelegate_void_cdecl_CombatHoldPositionAreaInvalidatedEvent_ctor(TargetObject* self, void* unk_arg1, void* unk_arg2) {
    CombatPtr_ctor(self);
    ((TargetObject*)self)->unk_field_2 = unk_arg2;
    return self;
}
}   // namespace ns_CombatDelegate_void_cdecl_CombatHoldPositionAreaInvalidatedEvent_ctor

// @f4 0x140fffeb0
namespace ns_CombatAreaHoldPosition_Area_ctor {
struct AlignedPayload
{
    __m128 vectors[10];
};

struct VectorRecord
{
    AlignedPayload payload;
    const void* metadata;
    uint32_t flags;
};

VectorRecord* CombatAreaHoldPosition_Area_ctor(VectorRecord* destination, const VectorRecord* source)
{
    destination->payload = source->payload;
    destination->metadata = source->metadata;
    destination->flags = source->flags;
    return destination;
}
}   // namespace ns_CombatAreaHoldPosition_Area_ctor

// @f4 0x140ffffc0
namespace ns_CombatAreaHoldPosition_ctor {
extern "C" long NiRefObject_ms_uiObjects;
extern "C" void BSTArrayHeapAllocator_ctor(void* apThis);
extern "C" void BSTArrayBase_ctor(void* apThis);

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Tail_ { uint32_t count; float a; float b; Tail_() : count(0), a(-3.402823466e+38f), b(-3.402823466e+38f) {} };
struct Flag_ { uint8_t v; Flag_() : v(0xff) {} };
class CombatArea : public NiRefObject {
public:
    CombatArea() {}
    virtual ~CombatArea();
    uint8_t pad10[0x10];
    Range2_ range20;
    uint8_t pad28[0xa];
    Flag_ flag32;
    uint8_t pad33[0xd8 - 0x33];
    Tail_ tailD8;
};
struct Array_ { BSTArrayHeapAllocator allocator; BSTArrayBase base; Array_() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); } };
class CombatAreaHoldPosition : public CombatArea {
public:
    CombatAreaHoldPosition();
    virtual ~CombatAreaHoldPosition();
    Array_ points;
    Range2_ range100;
};

// src: PC_PDB_2019 0x140ffffc0
CombatAreaHoldPosition::CombatAreaHoldPosition()
{
}
}   // namespace ns_CombatAreaHoldPosition_ctor

// @f4 0x141000210
namespace ns_BSTArray_dtor_CombatAreaHoldPosition {
struct BSTTupleCombatAreaHoldPosition_HOLD_AREACombatAreaHoldPosition_Area;  // BSTTuple<CombatAreaHoldPosition::HOLD_AREA,CombatAreaHoldPosition::Area>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA,CombatAreaHoldPosition::Area>, BSTArrayHeapAllocator>
struct BSTTupleCombatAreaHoldPosition_HOLD_AREACombatAreaHoldPosition_AreaArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_CombatAreaHoldPosition();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleCombatAreaHoldPosition_HOLD_AREACombatAreaHoldPosition_AreaArray::BSTArray_dtor_CombatAreaHoldPosition()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_CombatAreaHoldPosition

// @f4 0x141000300
namespace ns_BSTSetBase_CopyValues_operator_call_TESObjectREFR {
void BSTScatterTableBase_SetAtImpl_PipboyMapData_4(void* apThis, void* apA, void* apB);

int BSTSetBase_CopyValues_operator_call_TESObjectREFR(char** apThis, void* apA)
{
	BSTScatterTableBase_SetAtImpl_PipboyMapData_4(*apThis + 8, apA, apA);
	return 1;
}
}   // namespace ns_BSTSetBase_CopyValues_operator_call_TESObjectREFR

// @f4 0x141000320
namespace ns_BSTSetBase_SetForEachConstShimFunctor_operator_call_TESObjectREFR {
struct Field
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Inner
{
    Field* unknown000;
};

struct Outer
{
    Inner* unknown000;
};

void BSTScatterTableBase_SetAtImpl_PipboyMapData_4(uint8_t* field, void* source, void* other);

int BSTSetBase_SetForEachConstShimFunctor_operator_call_TESObjectREFR(Outer* object, void* source)
{
    Inner* inner = object->unknown000;
    BSTScatterTableBase_SetAtImpl_PipboyMapData_4(&inner->unknown000->unknown008, source, source);
    return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_operator_call_TESObjectREFR

// @f4 0x141000340
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_5a5097b3_operator_call {
struct Set
{
    void BSTScatterTableBase_SetAtImpl_PipboyMapData_4(void* key, void* value); // inserts
};

struct Owner
{
    uint64_t      unk00;
    Set set; // 0x08
};

struct Visitor
{
    uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_5a5097b3_operator_call(void* item);

    Owner** owner; // 0x00
};

// Adds the item to the owner's set; always returns 1.
uint32_t Visitor::BSTSetBase_SetForEachConstShimFunctor_lambda_5a5097b3_operator_call(void* item)
{
    (*owner)->set.BSTScatterTableBase_SetAtImpl_PipboyMapData_4(item, item);
    return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_5a5097b3_operator_call

// @f4 0x141000360
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_7ac1b119_operator_call {
void CombatArea_lambda_7ac1b119_operator_call(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTSetBase_SetForEachConstShimFunctor_lambda_7ac1b119_operator_call(char* arg0, char* arg1)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    out1 = value1;
    CombatArea_lambda_7ac1b119_operator_call(value2, &out1);
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_7ac1b119_operator_call

// @f4 0x141000380
namespace ns_AutoRegisterCombatObject_CombatAreaHoldPosition_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaHoldPosition;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaHoldPosition@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaHoldPosition@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAreaHoldPosition@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatAreaHoldPosition@@@@)
template <>
class AutoRegisterCombatObject<CombatAreaHoldPosition> : public AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatAreaHoldPosition>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatAreaHoldPosition>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatAreaHoldPosition>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatAreaHoldPosition_scalar_deleting_dtor

// @f4 0x1410003d0
namespace ns_AutoRegisterCombatObject_CombatAreaReference_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaReference;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaReference@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaReference, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaReference@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaReference, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAreaReference@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatAreaReference@@@@)
template <>
class AutoRegisterCombatObject<CombatAreaReference> : public AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatAreaReference>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatAreaReference>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatAreaReference>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatAreaReference_scalar_deleting_dtor

// @f4 0x141000420
namespace ns_AutoRegisterCombatObject_CombatAreaShape_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaShape;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaShape@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaShape, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaShape@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaShape, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAreaShape@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatAreaShape@@@@)
template <>
class AutoRegisterCombatObject<CombatAreaShape> : public AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatAreaShape>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatAreaShape>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatAreaShape>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatAreaShape_scalar_deleting_dtor

// @f4 0x141000470
namespace ns_AutoRegisterCombatObject_CombatAreaStandard_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaStandard;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaStandard@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaStandard, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAreaStandard@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatAreaStandard@@@@)
template <>
class AutoRegisterCombatObject<CombatAreaStandard> : public AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatAreaStandard>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatAreaStandard>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatAreaStandard>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatAreaStandard_scalar_deleting_dtor

// @f4 0x1410004c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatAreaHoldPosition {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaHoldPosition;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaHoldPosition@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaHoldPosition@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAreaHoldPosition@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatAreaHoldPosition

// @f4 0x141000510
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatAreaReference {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaReference;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaReference@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaReference, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaReference@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaReference, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAreaReference@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatAreaReference

// @f4 0x141000560
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatAreaShape {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaShape;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaShape@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaShape, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaShape@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaShape, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAreaShape@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatAreaShape

// @f4 0x1410005b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatAreaStandard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaStandard;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaStandard@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaStandard, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAreaStandard@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatAreaStandard

// @f4 0x141000600
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatAreaHoldPosition {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaHoldPosition;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaHoldPosition@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaHoldPosition@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatAreaHoldPosition

// @f4 0x141000650
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatAreaReference {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaReference;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaReference@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaReference, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaReference@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaReference, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatAreaReference

// @f4 0x1410006a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatAreaShape {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaShape;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaShape@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaShape, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaShape@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaShape, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatAreaShape

// @f4 0x1410006f0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatAreaStandard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaStandard;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaStandard@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaStandard, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatAreaStandard

// @f4 0x141000740
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatAreaHoldPosition {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaHoldPosition;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaHoldPosition@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatAreaHoldPosition

// @f4 0x141000790
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatAreaReference {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaReference;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaReference@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaReference, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatAreaReference, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatAreaReference, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatAreaReference, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatAreaReference

// @f4 0x1410007e0
namespace ns_BSTDerivedCreator_CombatAreaShape_CombatObjectBase_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaShape;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaShape@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaShape, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatAreaShape, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatAreaShape, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatAreaShape, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_CombatAreaShape_CombatObjectBase_scalar_deleting_dtor

// @f4 0x141000830
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatAreaStandard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaStandard;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatAreaStandard

// @f4 0x141000880
namespace ns_BSTSet_scalar_deleting_dtor_TESObjectREFR {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_PipboyMapData(void*, int);

void* BSTSet_scalar_deleting_dtor_TESObjectREFR(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_PipboyMapData((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTSet_scalar_deleting_dtor_TESObjectREFR

// @f4 0x1410008e0
namespace ns_CombatBlackboardKey_scalar_deleting_dtor_BSTSet_BSPointerHandle {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BSTScatterTableDefaultHashPolicy;

class TESObjectREFR;

template <class T0, class T1> class BSPointerHandle;

template <class T0, class T1> class BSTSet;

template <int T0, int T1> class BSUntypedPointerHandle;

template <class T> class CombatBlackboardKey;

void CombatBlackboardMemberBase_dtor(CombatBlackboardKey<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>* object);  // CombatBlackboardKey<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>'s destructor

// src: RTTI (slot 0 of CombatBlackboardKey<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>'s vtable, .?AV?$CombatBlackboardKey@V?$BSTSet@V?$BSPointerHandle@VTESObjectREFR@@V?$BSUntypedPointerHandle@$0BF@$04@@@@UBSTScatterTableDefaultHashPolicy@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBlackboardKey<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>* object, unsigned int flags)
{
    CombatBlackboardMemberBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBlackboardKey_scalar_deleting_dtor_BSTSet_BSPointerHandle

// @f4 0x141000940
namespace ns_CombatBlackboardMember_scalar_deleting_dtor_BSTSet_BSPointerHandle {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BSTScatterTableDefaultHashPolicy;

class CombatBlackboardMemberBase;

class TESObjectREFR;

template <class T0, class T1> class BSPointerHandle;

template <class T0, class T1> class BSTSet;

template <int T0, int T1> class BSUntypedPointerHandle;

template <class T0, class T1> class CombatBlackboardMember;

void CombatBlackboardMemberBase_dtor(CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>* object);  // CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>'s destructor

// src: RTTI (slot 0 of CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>'s vtable, .?AV?$CombatBlackboardMember@VCombatBlackboardMemberBase@@V?$BSTSet@V?$BSPointerHandle@VTESObjectREFR@@V?$BSUntypedPointerHandle@$0BF@$04@@@@UBSTScatterTableDefaultHashPolicy@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>* object, unsigned int flags)
{
    CombatBlackboardMemberBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBlackboardMember_scalar_deleting_dtor_BSTSet_BSPointerHandle

// @f4 0x1410009a0
namespace ns_CombatAreaHoldPosition_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaHoldPosition;

void CombatAreaHoldPosition_dtor(CombatAreaHoldPosition* object);  // CombatAreaHoldPosition's destructor

// src: RTTI (slot 0 of CombatAreaHoldPosition's vtable, .?AVCombatAreaHoldPosition@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatAreaHoldPosition* object, unsigned int flags)
{
    CombatAreaHoldPosition_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatAreaHoldPosition_scalar_deleting_dtor

// @f4 0x141000a00
namespace ns_CombatAreaReference_scalar_deleting_dtor {
struct MemoryManager;
class CombatArea;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, uint32_t);
void CombatObjectBase_dtor(CombatArea*);

class CombatArea {
public:
    virtual ~CombatArea() { CombatObjectBase_dtor(this); }
    CombatArea* CombatAreaReference_scalar_deleting_dtor(uint32_t deleteFlags);
};

CombatArea* CombatArea::CombatAreaReference_scalar_deleting_dtor(uint32_t deleteFlags)
{
    this->CombatArea::~CombatArea();
    if (deleteFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_CombatAreaReference_scalar_deleting_dtor

// @f4 0x141000a60
namespace ns_CombatAreaStandard_scalar_deleting_dtor {
extern const void* const CombatArea_vftable;   // CombatArea vtable
extern int MemoryManager_Instance_uiinitFence;                 // memory manager initialisation state
extern uint8_t MemoryManager_Instance_cbuffer[];           // memory manager
void CombatObjectBase_dtor(void* area);           // releases the area's members
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// src: RTTI CombatArea (vtable slot 0, the scalar deleting destructor)
void* CombatArea_ScalarDeletingDestructor(const void** area, uint32_t flags)
{
    *area = &CombatArea_vftable;
    CombatObjectBase_dtor(area);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, area, 0);
    }
    return area;
}
}   // namespace ns_CombatAreaStandard_scalar_deleting_dtor

// @f4 0x141000ac0
namespace ns_BSTArray_Add_CombatAreaHoldPosition {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

struct Functor {
    void* vftable;
    void* m_o08;
};

struct Elem {
    uint32_t m_o00;
    uint32_t m_o04;
    uint8_t m_o08[0xb0];
};

struct Array {
    Elem* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[1];
};

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, Functor* a2, uint32_t a3, uint32_t a4);
extern void CombatAreaHoldPosition_Area_ctor(void* a1, const void* a2);

uint32_t BSTArray_Add_CombatAreaHoldPosition(Array* a1, const Elem* a2) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o08 = a1;
    uint32_t idx = BSTArrayBase_AddUninitialized(a1->m_o10, &functor, a1->m_o08, 0xb8);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    Elem* dst = a1->m_o00 + idx;
    if (dst) {
        dst->m_o00 = a2->m_o00;
        CombatAreaHoldPosition_Area_ctor(dst->m_o08, a2->m_o08);
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_CombatAreaHoldPosition

// @f4 0x141000b40
namespace ns_BSTArray_AddUninitialized_CombatAreaHoldPosition {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_CombatAreaHoldPosition();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_CombatAreaHoldPosition()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 184);
}
}   // namespace ns_BSTArray_AddUninitialized_CombatAreaHoldPosition

// @f4 0x141000ba0
namespace ns_CombatUtilities_CheckRange {
// A pair of floats (x, y).
struct FloatPair
{
    FloatPair(float x, float y) : x(x), y(y) {}

    float x;
    float y;
};

float CombatUtilities_GetAttackerTargetExtents_TESObjectREFR(void* source, void* context);
float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(void* source, void* context);

// Returns the two values the source gives for the context.
FloatPair CombatUtilities_CheckRange(void* source, void* context)
{
    return FloatPair(CombatUtilities_CalculateDistanceSquared_TESObjectREFR(source, context), CombatUtilities_GetAttackerTargetExtents_TESObjectREFR(source, context));
}
}   // namespace ns_CombatUtilities_CheckRange

// @f4 0x141000c00
namespace ns_BSTArray_Clear_CombatAreaHoldPosition {
struct BSTTupleCombatAreaHoldPosition_HOLD_AREACombatAreaHoldPosition_Area;  // BSTTuple<CombatAreaHoldPosition::HOLD_AREA,CombatAreaHoldPosition::Area>

// BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA,CombatAreaHoldPosition::Area>, BSTArrayHeapAllocator>
struct BSTTupleCombatAreaHoldPosition_HOLD_AREACombatAreaHoldPosition_AreaArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleCombatAreaHoldPosition_HOLD_AREACombatAreaHoldPosition_AreaArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_CombatAreaHoldPosition

// @f4 0x141000c60
namespace ns_BSTArray_ConstructDefaultItems_CombatAreaHoldPosition {
class CombatAreaHoldPosition
{
public:
    enum HOLD_AREA { };

    struct ReferenceHandle
    {
        unsigned int index;     // 0: no reference

        ReferenceHandle() : index(0) {}
    };

    struct ShapeData
    {
        unsigned short unk00;
        unsigned char shapeType;     // 0x02: 0xff when no shape is set
        unsigned char unk03;
        unsigned int unk04;
        uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
        uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;

        ShapeData() : shapeType(0xff) {}
    };

    class Area
    {
    public:
        ShapeData shape;                 // 0x00
        void* space;                     // 0xa0: the space the reference is in
        ReferenceHandle reference;       // 0xa8

        Area() : space(nullptr) {}
    };
};

template<class First, class Second> struct BSTTuple
{
    First first;
    Second second;

    BSTTuple() {}
};

typedef BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area> HoldAreaEntry;

struct HoldAreaArrayData
{
    HoldAreaEntry* items;     // 0x00
};

// Builds new entries in place; called by BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>>::SetSize when the array grows.
void BSTArray_ConstructDefaultItems_CombatAreaHoldPosition(HoldAreaArrayData* areas, unsigned int first, unsigned int count)
{
    HoldAreaEntry* entry = areas->items + first;
    for (unsigned int i = 0; i < count; ++i, ++entry)
        new (entry) HoldAreaEntry();
}
}   // namespace ns_BSTArray_ConstructDefaultItems_CombatAreaHoldPosition

// @f4 0x141000cb0
namespace ns_BSTDerivedCreator_CombatAreaHoldPosition_CombatObjectBase_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaHoldPosition;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatAreaHoldPosition_ctor(void* memory);  // CombatAreaHoldPosition's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatAreaHoldPosition on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x110, 0, false);
    if (memory) {
        return CombatAreaHoldPosition_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatAreaHoldPosition_CombatObjectBase_Create

// @f4 0x141000d00
namespace ns_BSTDerivedCreator_CombatAreaReference_CombatObjectBase_Create {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// A pair of floats that start at the lowest float.  src: reasoned
struct FloatRange {
    FloatRange() : low(-3.402823466e+38f), high(-3.402823466e+38f) {}

    float low;
    float high;
};

// A byte that starts at 0xFF.  src: reasoned
struct ByteIndex {
    ByteIndex() : value(-1) {}

    int8_t value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatArea : public CombatObjectBase {
public:
    CombatArea() : minDistance(-3.402823466e+38f), maxDistance(-3.402823466e+38f), index(-1) {}
    virtual ~CombatArea();

    uint8_t unknown10[0x10];
    float minDistance;
    float maxDistance;
    uint8_t unknown28[0xa];
    int8_t index;
};

// A combat area around a reference.  src: RTTI (vtable name); layout src: reasoned
class CombatAreaReference : public CombatArea {
public:
    CombatAreaReference()
    {
    }
    ~CombatAreaReference();

    uint8_t unknown38[0xa0];
    Counter flags;
    FloatRange distance;
};

// Allocates and constructs a new CombatAreaReference.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatAreaReference, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0xE8, 0, false);  // sizeof(CombatAreaReference)
    return memory ? new (memory) CombatAreaReference : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatAreaReference_CombatObjectBase_Create

// @f4 0x141000da0
namespace ns_BSTDerivedCreator_CombatAreaShape_CombatObjectBase_Create {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

class AITimeStamp {
    float value;
public:
    AITimeStamp() : value(-FLT_MAX) {}
};

class CombatArea : public CombatObject {
    unsigned char areaState[0x10];
    AITimeStamp firstTimeStamp, secondTimeStamp;

};

class CombatAreaShape : public CombatArea {
    unsigned char shapeState[10];
    unsigned char shapeIndex;
    unsigned char shapeData[0xa5];
public:
    CombatAreaShape() : shapeIndex(0xff) {}
    virtual ~CombatAreaShape();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x141000da0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatAreaShape, CombatObjectBase>::Create() const;
}   // namespace ns_BSTDerivedCreator_CombatAreaShape_CombatObjectBase_Create

// @f4 0x141000e20
namespace ns_BSTDerivedCreator_CombatAreaStandard_CombatObjectBase_Create {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton
extern volatile long NiRefObject_ms_uiObjects; // NiRefObject live object count

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool alignedBlock);

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void*);

    unsigned int m_uiRefCount;  // 08
};

// src: RTTI (CombatObjectBase, CombatAreaStandard).
class __declspec(novtable) CombatObjectBase : public NiRefObject
{
public:


    uint64_t unk10;     // 10
    uint64_t unk18;     // 18
    struct Range { Range() : minX(-3.402823466e+38f), minY(-3.402823466e+38f) {} float minX; float minY; } range;  // 20
    uint64_t unk28;     // 28
    uint16_t unk30;     // 30
    struct Index { Index() : value(-1) {} int8_t value; } index;  // 32
};

class CombatAreaStandard : public CombatObjectBase
{
public:
    virtual ~CombatAreaStandard();

    char pad38[0xe0 - 0x38];
};

class CombatObjectCreator
{
public:
    virtual ~CombatObjectCreator();
    virtual CombatObjectBase* CreateObject() = 0;
};

// src: RTTI. BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, virtual slot 1.
template <class Derived, class Base>
class BSTDerivedCreator : public CombatObjectCreator
{
public:
    virtual Base* CreateObject();
};

template <class Derived, class Base>
Base* BSTDerivedCreator<Derived, Base>::CreateObject()
{
    return new Derived;
}

template class BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>;
}   // namespace ns_BSTDerivedCreator_CombatAreaStandard_CombatObjectBase_Create

// @f4 0x141000ea0
namespace ns_CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTSet_BSPointerHandle_CombatArea {
// The static value stored in the member's +0x18 slot.  src: reasoned name
extern "C" char BSTScatterTableKernel_deadbeef_5;

// The blackboard member being initialised.  src: reasoned name
#pragma pack(push, 4)
struct Object
{
    uint8_t  pad000[0xc];
    uint64_t field0c;    // +0x0c
    uint32_t field14;    // +0x14
    uint64_t field18;    // +0x18
    uint8_t  pad020[8];
    uint64_t field28;    // +0x28
};
#pragma pack(pop)

// Copies the source object into the destination.  src: reasoned name
extern "C" void BSTSetBase_CopyTo_TESObjectREFR(void* dst, Object* src);

// Initialises the member and copies it to the destination.  src: reasoned name
void CombatBlackboardMember_CreateObject_BSTSet_BSPointerHandle(void* unused, Object* self, void* out)
{
    if (self == NULL)
        return;
    self->field0c = 0;
    self->field14 = 0;
    self->field18 = (uint64_t)&BSTScatterTableKernel_deadbeef_5;
    self->field28 = 0;
    BSTSetBase_CopyTo_TESObjectREFR(out, self);
}
}   // namespace ns_CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTSet_BSPointerHandle_CombatArea

// @f4 0x141000ed0
namespace ns_CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTSet_BSPointerHandle_CombatArea_2 {
extern char BSTScatterTableKernel_deadbeef_5[];
struct StringSlot { char pad[0xc]; uint32_t a, b, c; const char* str; uint64_t pad2; void* d; };
void ConstructStringSlot(void* self, StringSlot* p) { if (p) { p->a = 0; p->b = 0; p->c = 0; p->str = BSTScatterTableKernel_deadbeef_5; p->d = 0; } }
}   // namespace ns_CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTSet_BSPointerHandle_CombatArea_2

// @f4 0x141000ef0
namespace ns_BSTDerivedCreator_CombatAreaHoldPosition_CombatObjectBase_Destroy {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAreaHoldPosition;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AVCombatObjectBase@@)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>* creator, CombatObjectBase* object)
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_CombatAreaHoldPosition_CombatObjectBase_Destroy

// @f4 0x141000f10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatAreaReference_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatAreaReference_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatAreaReference_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141000f30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatAreaShape_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatAreaShape_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatAreaShape_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141000f50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatAreaStandard_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatAreaStandard_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatAreaStandard_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141000f70
namespace ns_CombatBlackboardMember_DestroyObject_BSTSet_BSPointerHandle {
void BSTScatterTableBase_dtor_PipboyMapData(void* object);

// src: reasoned — tail call on a sub-object at offset 8
void CombatBlackboardMember_DestroyObject_BSTSet_BSPointerHandle(void* self, void* object)
{
    BSTScatterTableBase_dtor_PipboyMapData((char*)object + 8);
}
}   // namespace ns_CombatBlackboardMember_DestroyObject_BSTSet_BSPointerHandle

// @f4 0x141000f80
namespace ns_BSTArray_DestructItems_CombatAreaHoldPosition {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CombatAreaHoldPosition()
{
}
}   // namespace ns_BSTArray_DestructItems_CombatAreaHoldPosition

// @f4 0x141000f90
namespace ns_CombatAreaReference_GetClassType {
extern uint32_t CombatAreaReference_GetClassType_local_static_guard;
extern const char str_CombatAreaReference[];
extern uint32_t CombatAreaReference_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatAreaReference_GetClassType()
{
    if ((CombatAreaReference_GetClassType_local_static_guard & 1) == 0) {
        CombatAreaReference_GetClassType_local_static_guard |= 1;
        CombatAreaReference_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatAreaReference);
    }
    return CombatAreaReference_GetClassType_uiclassType;
}
}   // namespace ns_CombatAreaReference_GetClassType

// @f4 0x141000fd0
namespace ns_CombatAreaShape_GetClassType {
extern uint32_t CombatAreaShape_GetClassType_local_static_guard;
extern const char str_CombatAreaShape[];
extern uint32_t CombatAreaShape_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatAreaShape_GetClassType()
{
    if ((CombatAreaShape_GetClassType_local_static_guard & 1) == 0) {
        CombatAreaShape_GetClassType_local_static_guard |= 1;
        CombatAreaShape_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatAreaShape);
    }
    return CombatAreaShape_GetClassType_uiclassType;
}
}   // namespace ns_CombatAreaShape_GetClassType

// @f4 0x141001010
namespace ns_CombatAreaStandard_GetClassType {
extern uint32_t CombatAreaStandard_GetClassType_local_static_guard;
extern const char str_CombatAreaStandard[];
extern uint32_t CombatAreaStandard_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatAreaStandard_GetClassType()
{
    if ((CombatAreaStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatAreaStandard_GetClassType_local_static_guard |= 1;
        CombatAreaStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatAreaStandard);
    }
    return CombatAreaStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatAreaStandard_GetClassType

// @f4 0x141001070
namespace ns_CombatBlackboardMember_GetObjectSize_BSTSet_BSPointerHandle {
// src: reasoned — constant 0x30
int CombatBlackboardMember_GetObjectSize_BSTSet_BSPointerHandle()
{
    return 0x30;
}
}   // namespace ns_CombatBlackboardMember_GetObjectSize_BSTSet_BSPointerHandle

// @f4 0x141001080
namespace ns_CombatMathUtilities_GetShapeLocation_CombatArea {
extern "C" void* CombatMathUtilities_pShapeDataArray;
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

struct Cls {
    uint8_t unk00[2];
    uint8_t unk02;
};

extern "C" bool CombatMathUtilities_GetShapeLocation_CombatArea(Cls* self, float* out)
{
    uint8_t idx = self->unk02;
    if (idx < 0xFF) {
        uint64_t offset = static_cast<uint64_t>(idx) << 6;
        void (*fn)(Cls*, float*) = *reinterpret_cast<void (**)(Cls*, float*)>(
            reinterpret_cast<uint8_t*>(CombatMathUtilities_pShapeDataArray) + offset + 8);
        fn(self, out);
    } else {
        out[0] = NiPoint3_ZERO;
        out[1] = NiPoint3_ZERO_y;
        out[2] = NiPoint3_ZERO_z;
    }
    return self->unk02 < 0xFF;
}
}   // namespace ns_CombatMathUtilities_GetShapeLocation_CombatArea

// @f4 0x1410010f0
namespace ns_CombatBlackboardMember_LoadObject_BSTSet_BSPointerHandle {
void CombatBlackboardUtilities_LoadObject_CombatArea(void*, void*, void*);

void CombatBlackboardMember_LoadObject_TESObjectREFR(void* apArg1, void* apArg2, void* apArg3)
{
    CombatBlackboardUtilities_LoadObject_CombatArea(apArg2, apArg3, apArg3);
}
}   // namespace ns_CombatBlackboardMember_LoadObject_BSTSet_BSPointerHandle

// @f4 0x141001100
namespace ns_CombatBlackboardMember_MergeObjects_BSTSet_BSPointerHandle {
struct CombatBlackboardActorSet;

struct CombatBlackboardSetMember {
	void* vtable;
	CombatBlackboardActorSet* set;
};

extern void BSTScatterTableBase_ForEachImpl_lambda_5a5097b3(void* set, void* handleRef);

// Forwards the handle to the other member's actor set.
void CombatBlackboardMember_MergeObjects_BSTSet_BSPointerHandle(CombatBlackboardSetMember* self, uint64_t value, CombatBlackboardSetMember* other)
{
	uint64_t handle = value;
	uint64_t* valuePtr = &handle;
	BSTScatterTableBase_ForEachImpl_lambda_5a5097b3(&other->set, &valuePtr);
}
}   // namespace ns_CombatBlackboardMember_MergeObjects_BSTSet_BSPointerHandle

// @f4 0x141001220
namespace ns_CombatBlackboardMember_SaveObject_BSTSet_BSPointerHandle {
struct BGSSaveGameBuffer;
struct SaveObjectSet;

extern "C" {
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* aBuffer, unsigned int aValue);
void BSTScatterTableBase_ForEachImpl_lambda_7ac1b119(void* aTable, void* aFunctor);
}

// Storage of the saved set: the entry bounds sit just past the table header. // src: PDB 1.10.155
struct SaveObjectSet {
    unsigned __int64 padding0;
    unsigned int padding8;
    unsigned int countEnd;
    unsigned int countBegin;
};

struct SaveFunctor {
    BGSSaveGameBuffer*** bufferRef;
};

// CombatBlackboardMember<...>::SaveObject // src: PDB 1.10.155
void CombatBlackboardMember_SaveObject_BSTSet(void* /*aOwner*/, BGSSaveGameBuffer* apSaveGameBuffer, SaveObjectSet* apObject)
{
    BGSSaveGameBuffer* bufferCopy = apSaveGameBuffer;
    unsigned int count = apObject ? apObject->countEnd - apObject->countBegin : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, count);

    BGSSaveGameBuffer** savedBuffer = &bufferCopy;
    SaveFunctor functor;
    functor.bufferRef = &savedBuffer;
    BSTScatterTableBase_ForEachImpl_lambda_7ac1b119(&apObject->padding8, &functor);
}
}   // namespace ns_CombatBlackboardMember_SaveObject_BSTSet_BSPointerHandle

// @f4 0x1410012b0
namespace ns_BSTArray_SetSize_CombatAreaHoldPosition {
namespace CombatAreaHoldPosition
{
    enum HOLD_AREA
    {
        HOLD_AREA_NONE = 0
    };

    struct Area
    {
        unsigned char m_padding[0xb4];
    };
}

template <typename A, typename B>
struct BSTTuple
{
    A m_first;
    B m_second;
};

extern "C" bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount,
                              uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
extern "C" void BSTArray_ConstructDefaultItems_CombatAreaHoldPosition(void* array, uint32_t start, uint32_t count);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    bool CommitSize(uint32_t count, bool succeeded)
    {
        if (succeeded)
            size = count;
        return succeeded;
    }
};

// src: PC_PDB_2019 0x1410012b0
template <>
bool BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>,
              BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    typedef BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area> T;
    bool success = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else
    {
        const uint32_t oldSize = size;
        if (aiNewSize == oldSize)
        {
            success = true;
        }
        else
        {
            if (aiNewSize > capacity)
            {
                if (capacity == 0)
                    success = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
                else
                    success = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, oldSize, 0, 0, sizeof(T));
                if (success)
                {
                    const uint32_t reloadSize = size;
                    BSTArray_ConstructDefaultItems_CombatAreaHoldPosition(this, reloadSize, aiNewSize - reloadSize);
                }
            }
            else if (aiNewSize >= oldSize)
            {
                BSTArray_ConstructDefaultItems_CombatAreaHoldPosition(this, oldSize, aiNewSize - oldSize);
            }
        }
    }
    return CommitSize(aiNewSize, success);
}
}   // namespace ns_BSTArray_SetSize_CombatAreaHoldPosition

// @f4 0x142ab7830
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatArea {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatArea();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatArea() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatArea);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatArea

// @f4 0x142ab7860
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatArea {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatArea()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatArea

// @f4 0x142ab7870
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatArea {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatArea();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatArea()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatArea);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatArea

// @f4 0x142ab7880
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatArea {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatArea();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatArea()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatArea);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatArea

// @f4 0x142ab7890
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatArea {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatArea();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatArea()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatArea);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatArea

// @f4 0x142ab78a0
namespace ns_init_CombatEventT_CombatActorKilledEvent_uiEventID_CombatArea {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatActorKilledEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatActorKilledEvent_uiEventID_CombatArea()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatActorKilledEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatActorKilledEvent_uiEventID_CombatArea

// @f4 0x142ab78c0
namespace ns_init_CombatEventT_CombatAreaChangedEvent_uiEventID {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatAreaChangedEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatAreaChangedEvent_uiEventID()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatAreaChangedEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatAreaChangedEvent_uiEventID

// @f4 0x142ab78e0
namespace ns_init_CombatEventT_CombatGroupMergedEvent_uiEventID_CombatArea {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatGroupMergedEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatGroupMergedEvent_uiEventID_CombatArea()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatGroupMergedEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatGroupMergedEvent_uiEventID_CombatArea

// @f4 0x142ab7900
namespace ns_init_CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID

// @f4 0x142ab7920
namespace ns_init_CombatAreaInvalidatedAreaSetKey {
extern char str_CombatAreaInvalidatedAreaSet;

struct KeyObject {
    void* vtable;
};

extern KeyObject CombatAreaInvalidatedAreaSetKey;
extern char CombatBlackboardKey_vftable_TESObjectREFR;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatAreaInvalidatedAreaSetKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatAreaInvalidatedAreaSetKey() {
    CombatBlackboardMemberBase_ctor(&CombatAreaInvalidatedAreaSetKey, &str_CombatAreaInvalidatedAreaSet);
    CombatAreaInvalidatedAreaSetKey.vtable = &CombatBlackboardKey_vftable_TESObjectREFR;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatAreaInvalidatedAreaSetKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatAreaInvalidatedAreaSetKey);
}
}   // namespace ns_init_CombatAreaInvalidatedAreaSetKey

// @f4 0x142ab79a0
namespace ns_init_DEG_15_CombatArea {
extern float DEG_1_CombatArea;
extern float DEG_15_CombatArea;

// Derives one global setting from another at startup.
void init_DEG_15_CombatArea()
{
    DEG_15_CombatArea = DEG_1_CombatArea * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatArea

// @f4 0x142ab79c0
namespace ns_init_DEG_1_CombatArea {
extern float DEG_TO_RAD_CombatArea;
extern float DEG_1_CombatArea;

void init_DEG_1_CombatArea()
{
    DEG_1_CombatArea = DEG_TO_RAD_CombatArea;
}
}   // namespace ns_init_DEG_1_CombatArea

// @f4 0x142ab79e0
namespace ns_init_DEG_30_CombatArea {
extern float DEG_1_CombatArea;
extern float DEG_30_CombatArea;

// Derives one global setting from another at startup.
void init_DEG_30_CombatArea()
{
    DEG_30_CombatArea = DEG_1_CombatArea * 30.0f;
}
}   // namespace ns_init_DEG_30_CombatArea

// @f4 0x142ab7a00
namespace ns_init_DEG_360_CombatArea {
extern float DEG_1_CombatArea;
extern float DEG_360_CombatArea;

// Derives one global setting from another at startup.
void init_DEG_360_CombatArea()
{
    DEG_360_CombatArea = DEG_1_CombatArea * 360.0f;
}
}   // namespace ns_init_DEG_360_CombatArea

// @f4 0x142ab7a20
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatArea {
extern unsigned char EmptyIdentifierSC_CombatArea[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatArea()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatArea, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatArea

// @f4 0x142ab7a30
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatArea {
extern float fHk2BSScaleSC_CombatArea;
extern float fBS2HkScaleSC_CombatArea;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatArea()
{
    fBS2HkScaleSC_CombatArea = 1.0f / fHk2BSScaleSC_CombatArea;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatArea

// @f4 0x142ab7a50
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatArea {
extern float DEG_15_CombatArea;
extern float fMaxAngleToConsiderForwardC_CombatArea;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatArea()
{
    fMaxAngleToConsiderForwardC_CombatArea = DEG_15_CombatArea;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatArea

// @f4 0x142ab7a70
namespace ns_init_Movement_Constants_fSmallAngleS_CombatArea {
extern float DEG_1_CombatArea;
extern float fSmallAngleS_CombatArea;

void init_Movement_Constants_fSmallAngleS_CombatArea()
{
    fSmallAngleS_CombatArea = DEG_1_CombatArea;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatArea

// @f4 0x142ab7a90
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatArea {
extern float DEG_1_CombatArea;
extern float fSmallAngleSpeedS_CombatArea;

void init_Movement_Constants_fSmallAngleSpeedS_CombatArea()
{
    fSmallAngleSpeedS_CombatArea = DEG_1_CombatArea;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatArea

// @f4 0x142ab7ab0
namespace ns_init_registerCombatAreaHoldPosition {
struct GlobalObject;
extern GlobalObject registerCombatAreaHoldPosition;
void AutoRegisterCombatObject_CombatAreaHoldPosition_ctor(GlobalObject* object);
void atexit_registerCombatAreaHoldPosition();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatAreaHoldPosition()
{
    AutoRegisterCombatObject_CombatAreaHoldPosition_ctor(&registerCombatAreaHoldPosition);
    return atexit_atonexit(atexit_registerCombatAreaHoldPosition);
}
}   // namespace ns_init_registerCombatAreaHoldPosition

// @f4 0x142ab7ad0
namespace ns_init_registerCombatAreaReference {
struct GlobalObject;
extern GlobalObject registerCombatAreaReference;
void AutoRegisterCombatObject_CombatAreaReference_ctor(GlobalObject* object);
void atexit_registerCombatAreaReference();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatAreaReference()
{
    AutoRegisterCombatObject_CombatAreaReference_ctor(&registerCombatAreaReference);
    return atexit_atonexit(atexit_registerCombatAreaReference);
}
}   // namespace ns_init_registerCombatAreaReference

// @f4 0x142ab7af0
namespace ns_init_registerCombatAreaShape {
struct GlobalObject;
extern GlobalObject registerCombatAreaShape;
void AutoRegisterCombatObject_CombatAreaShape_ctor(GlobalObject* object);
void atexit_registerCombatAreaShape();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatAreaShape()
{
    AutoRegisterCombatObject_CombatAreaShape_ctor(&registerCombatAreaShape);
    return atexit_atonexit(atexit_registerCombatAreaShape);
}
}   // namespace ns_init_registerCombatAreaShape

// @f4 0x142ab7b10
namespace ns_init_registerCombatAreaStandard {
struct GlobalObject;
extern GlobalObject registerCombatAreaStandard;
void AutoRegisterCombatObject_CombatAreaStandard_ctor(GlobalObject* object);
void atexit_registerCombatAreaStandard();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatAreaStandard()
{
    AutoRegisterCombatObject_CombatAreaStandard_ctor(&registerCombatAreaStandard);
    return atexit_atonexit(atexit_registerCombatAreaStandard);
}
}   // namespace ns_init_registerCombatAreaStandard

// @f4 0x142ab7b30
namespace ns_init_usCombatAreaShapeIDConst {
extern unsigned short usCombatAreaShapeIDConst;
unsigned short CombatObjectBase_GenerateClassType(const char*);

void init_usCombatAreaShapeIDConst()
{
    usCombatAreaShapeIDConst = CombatObjectBase_GenerateClassType("Combat Area Shape");
}
}   // namespace ns_init_usCombatAreaShapeIDConst

// @f4 0x142ab7b50
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatArea {
extern float fBS2HkScaleSC_CombatArea;
extern float vBS2HkScaleSC_CombatArea;
extern float vBS2HkScaleSC_m128_f32_1_CombatArea;
extern float vBS2HkScaleSC_m128_f32_2_CombatArea;

void init_bhkConvert_vBS2HkScaleSC_CombatArea()
{
	vBS2HkScaleSC_CombatArea = fBS2HkScaleSC_CombatArea;
	vBS2HkScaleSC_m128_f32_1_CombatArea = fBS2HkScaleSC_CombatArea;
	vBS2HkScaleSC_m128_f32_2_CombatArea = fBS2HkScaleSC_CombatArea;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatArea

// @f4 0x142ab7b80
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatArea {
extern float fHk2BSScaleSC_CombatArea;
extern float vHk2BSScaleSC_CombatArea;
extern float vHk2BSScaleSC_m128_f32_1_CombatArea;
extern float vHk2BSScaleSC_m128_f32_2_CombatArea;

void init_bhkConvert_vHk2BSScaleSC_CombatArea()
{
	vHk2BSScaleSC_CombatArea = fHk2BSScaleSC_CombatArea;
	vHk2BSScaleSC_m128_f32_1_CombatArea = fHk2BSScaleSC_CombatArea;
	vHk2BSScaleSC_m128_f32_2_CombatArea = fHk2BSScaleSC_CombatArea;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatArea

// @f4 0x142be9e80
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatArea {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatArea

// @f4 0x142be9ee0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatArea {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatArea()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatArea

// @f4 0x142be9ef0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatArea {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatArea()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatArea

// @f4 0x142be9f00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatArea {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatArea()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatArea

// @f4 0x142be9f10
namespace ns_atexit_CombatAreaInvalidatedAreaSetKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatAreaInvalidatedAreaSetKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatAreaInvalidatedAreaSetKey() { CombatBlackboardMemberBase_dtor(&CombatAreaInvalidatedAreaSetKey); }
}   // namespace ns_atexit_CombatAreaInvalidatedAreaSetKey

// @f4 0x142be9f20
namespace ns_atexit_registerCombatAreaHoldPosition {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatAreaHoldPosition;

void atexit_registerCombatAreaHoldPosition()
{
    registerCombatAreaHoldPosition = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatAreaHoldPosition

// @f4 0x142be9f30
namespace ns_atexit_registerCombatAreaReference {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatAreaReference;

void atexit_registerCombatAreaReference()
{
    registerCombatAreaReference = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatAreaReference

// @f4 0x142be9f40
namespace ns_atexit_registerCombatAreaShape {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatAreaShape;

void atexit_registerCombatAreaShape()
{
    registerCombatAreaShape = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatAreaShape

// @f4 0x142be9f50
namespace ns_atexit_registerCombatAreaStandard {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatAreaStandard;

void atexit_registerCombatAreaStandard()
{
    registerCombatAreaStandard = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatAreaStandard
