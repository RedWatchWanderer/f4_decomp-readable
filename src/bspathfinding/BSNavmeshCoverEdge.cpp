// Functions of bspathfinding/BSNavmeshCoverEdge in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1424f9d70
namespace ns_BSNavmeshCoverEdge_ctor {
struct Pair
{
    uint16_t low;
    uint16_t high;
    uint32_t extra;
    Pair() : low(0), high(0), extra(0) {}
    Pair(uint16_t l, uint16_t h) : low(l), high(h), extra(0) {}
};

Pair* BSNavmeshCoverEdge_ctor(Pair* self, uint16_t l, uint16_t h)
{
    uint16_t* w = &self->low;
    self->extra = 0;
    w[0] = l;
    w[1] = h;
    return self;
}
}   // namespace ns_BSNavmeshCoverEdge_ctor

// @f4 0x1424f9e70
namespace ns_BSNavmeshCoverEdge_GetVertexPositionIndex {
extern volatile const float real_477fff00;

// src: reasoned - scales input by real_477fff00 and truncates to int64
long long BSNavmeshCoverEdge_GetVertexPositionIndex(float value)
{
    return (long long)(value * real_477fff00);
}
}   // namespace ns_BSNavmeshCoverEdge_GetVertexPositionIndex

// @f4 0x1424f9e90
namespace ns_BSNavmeshCoverEdge_Write {
// BSNavmeshCoverEdge::Write  // src: PDB 1.10.155

struct BSPathingStreamWrite;

struct BSPathingStreamWriteVTable
{
    void* unusedSlots[4];
    void (*doWrite5)(BSPathingStreamWrite*, unsigned int);
    void* unusedSlot5;
    void (*doWrite7)(BSPathingStreamWrite*, unsigned short);
};

struct BSPathingStreamWrite
{
    BSPathingStreamWriteVTable* vtable;
};

struct BSNavmeshCoverEdge
{
    unsigned short usVertexArray[2];
    unsigned int uiData;
};

void BSNavmeshCoverEdge_Write(BSNavmeshCoverEdge* edge, BSPathingStreamWrite* stream)
{
    stream->vtable->doWrite7(stream, edge->usVertexArray[0]);
    stream->vtable->doWrite7(stream, edge->usVertexArray[1]);
    stream->vtable->doWrite5(stream, edge->uiData);
}
}   // namespace ns_BSNavmeshCoverEdge_Write

// @f4 0x1424f9ee0
namespace ns_BSNavmeshCoverEdge_Read {
struct BSNavmeshCoverEdge_Read_VTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void (*unk20)(void* self, void* dst);
    void* unk28;
    void (*unk30)(void* self, void* dst);
};

struct BSNavmeshCoverEdge_Read_Object {
    BSNavmeshCoverEdge_Read_VTable* vtable;
};

extern "C" void BSNavmeshCoverEdge_Read(void* dst, BSNavmeshCoverEdge_Read_Object* obj)
{
    BSNavmeshCoverEdge_Read_VTable* vt = obj->vtable;
    vt->unk30(obj, dst);
    vt = obj->vtable;
    vt->unk30(obj, static_cast<uint8_t*>(dst) + 2);
    vt = obj->vtable;
    vt->unk20(obj, static_cast<uint8_t*>(dst) + 4);
}
}   // namespace ns_BSNavmeshCoverEdge_Read

// @f4 0x1424f9f30
namespace ns_BSNavmeshCoverEdge_SetHeight {
extern uint32_t BSNavmeshCoverEdgeBase_HEIGHT_MASK;  // the field's mask
extern uint32_t BSNavmeshCoverEdgeBase_HEIGHT_MASK_uiPosition;  // the field's position
extern uint32_t BSNavmeshCoverEdgeBase_HEIGHT_MASK_uiGranularity;  // the shift applied to the value first

// Stores a value into the bit field of the 32-bit word at offset 4 that the globals BSNavmeshCoverEdgeBase_HEIGHT_MASK/cc/d0 describe.
void BSNavmeshCoverEdge_SetHeight(uint32_t* object, uint32_t value)
{
    object[1] = (object[1] & ~BSNavmeshCoverEdgeBase_HEIGHT_MASK) | ((value >> BSNavmeshCoverEdgeBase_HEIGHT_MASK_uiGranularity) << BSNavmeshCoverEdgeBase_HEIGHT_MASK_uiPosition);
}
}   // namespace ns_BSNavmeshCoverEdge_SetHeight

// @f4 0x1424f9f60
namespace ns_BSNavmeshCoverEdge_SetConnectionData {
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_0_uiPosition;
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiPosition;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_0_uiPosition;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_0_uiGranularity;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiMask;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiPosition;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiGranularity;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_START_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_START_MASK_uiPosition;

class BSNavmeshCoverEdge {
protected:
    uint16_t usVertexArray[2];
    uint32_t uiData;

    void SetConnectionData(bool abContinuousLeft, bool abContinuousRight, unsigned int auiConnectedHeightLeft, unsigned int auiConnectedHeightRight, bool abConnectedStart);
};

// src: PC_PDB_2019 0x1424f9f60
void BSNavmeshCoverEdge::SetConnectionData(bool abContinuousLeft, bool abContinuousRight, unsigned int auiConnectedHeightLeft, unsigned int auiConnectedHeightRight, bool abConnectedStart)
{
    uint32_t& ruiData = uiData;
    unsigned int uiLeftHeight = (auiConnectedHeightLeft == 16) ? 1 : (auiConnectedHeightLeft >> BSNavmeshCoverEdgeBase_CONNECTED_MASK_0_uiGranularity);
    unsigned int uiRightHeight = (auiConnectedHeightRight == 16) ? 1 : (auiConnectedHeightRight >> BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiGranularity);

    ruiData = (ruiData & ~BSNavmeshCoverEdgeBase_CONTINUOUS_MASK) | (static_cast<unsigned int>(abContinuousLeft) << BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_0_uiPosition);
    ruiData = (ruiData & ~BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask) | (static_cast<unsigned int>(abContinuousRight) << BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiPosition);
    ruiData = (ruiData & ~BSNavmeshCoverEdgeBase_CONNECTED_MASK) | (uiLeftHeight << BSNavmeshCoverEdgeBase_CONNECTED_MASK_0_uiPosition);
    ruiData = (ruiData & ~BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiMask) | (uiRightHeight << BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiPosition);
    ruiData = (ruiData & ~BSNavmeshCoverEdgeBase_CONNECTED_START_MASK) | (static_cast<unsigned int>(abConnectedStart) << BSNavmeshCoverEdgeBase_CONNECTED_START_MASK_uiPosition);
}
}   // namespace ns_BSNavmeshCoverEdge_SetConnectionData

// @f4 0x1424fa040
namespace ns_BSNavmeshCoverEdge_SetLOSDistance {
extern uint32_t BSNavmeshCoverEdgeBase_LOS_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_LOS_MASK_0_uiPosition;
extern uint32_t BSNavmeshCoverEdgeBase_LOS_MASK_0_uiGranularity;
extern uint32_t BSNavmeshCoverEdgeBase_LOS_MASK_1_uiMask;
extern uint32_t BSNavmeshCoverEdgeBase_LOS_MASK_1_uiPosition;
extern uint32_t BSNavmeshCoverEdgeBase_LOS_MASK_1_uiGranularity;

struct PackedRange {
    uint32_t unk00;
    uint32_t packed;
};

void BSNavmeshCoverEdge_SetLOSDistance(PackedRange* self, float minValue, float maxValue)
{
    int64_t highRaw = (int64_t)maxValue;
    uint32_t mask = (1u << BSNavmeshCoverEdgeBase_LOS_MASK_0_uiGranularity) - 1;
    int64_t lowRaw = (int64_t)minValue;
    uint32_t highPacked = (uint32_t)(highRaw + mask) >> BSNavmeshCoverEdgeBase_LOS_MASK_1_uiGranularity;
    uint32_t lowPacked = (uint32_t)(lowRaw + mask) >> BSNavmeshCoverEdgeBase_LOS_MASK_0_uiGranularity;
    uint32_t merged = (self->packed & ~BSNavmeshCoverEdgeBase_LOS_MASK) | (lowPacked << BSNavmeshCoverEdgeBase_LOS_MASK_0_uiPosition);
    self->packed = merged;
    self->packed = (merged & ~BSNavmeshCoverEdgeBase_LOS_MASK_1_uiMask) | (highPacked << BSNavmeshCoverEdgeBase_LOS_MASK_1_uiPosition);
}
}   // namespace ns_BSNavmeshCoverEdge_SetLOSDistance

// @f4 0x1424fa0c0
namespace ns_BSNavmeshCoverEdge_SetExtendEdge {
// Layout of the packed fields in BSNavmeshCoverEdge::uiData: a mask and a shift per field.
struct BSNavmeshCoverEdgeField {
    unsigned int uiMask;
    unsigned int uiShift;
};

extern BSNavmeshCoverEdgeField BSNavmeshCoverEdgeBase_EXTEND_EDGE_MASK[];  // cover edge data fields

// src: PC_PDB_2019 (class and member names, layout)
class BSNavmeshCoverEdge {
public:
    enum Field { FIELD_EXTEND_LEFT = 0, FIELD_EXTEND_RIGHT = 2 };

    void SetExtendEdge(bool abExtendLeft, bool abExtendRight);

    void SetField(Field aeField, unsigned int auiValue)
    {
        const BSNavmeshCoverEdgeField& field = BSNavmeshCoverEdgeBase_EXTEND_EDGE_MASK[aeField];
        uiData = (uiData & ~field.uiMask) | (auiValue << field.uiShift);
    }

    unsigned short usVertexArray[2];  // 00
    unsigned int uiData;              // 04
};

// src: PC_PDB_2019 0x1424fa0c0
void BSNavmeshCoverEdge::SetExtendEdge(bool abExtendLeft, bool abExtendRight)
{
    SetField(FIELD_EXTEND_LEFT, abExtendLeft);
    SetField(FIELD_EXTEND_RIGHT, abExtendRight);
}
}   // namespace ns_BSNavmeshCoverEdge_SetExtendEdge

// @f4 0x1424fa110
namespace ns_BSNavmeshCoverEdge_SetData {
// The bit-field description: which bits the caller owns and where the value goes.
struct DataMask {
    uint32_t clearMask;
    uint32_t position;
};

// A record whose data word is updated inside a bit field.
struct MaskedData {
    uint16_t unk00;
    uint16_t unk02;
    uint32_t value;
};

// Clear the caller's bits of the data word and store the shifted value there.
void BSNavmeshCoverEdge_SetData(MaskedData* self, uint32_t data, const DataMask* mask)
{
    self->value = (self->value & ~mask->clearMask) | (data << mask->position);
}
}   // namespace ns_BSNavmeshCoverEdge_SetData

// @f4 0x1424fa130
namespace ns_BSNavmeshCoverUtilities_FindConnectedCoverEdge {
// src: PC_PDB_2019 0x1424fa130 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and layout names of the stand-in types)

// src: PDB 1.10.155 (the member at its offset, the size, 0x4)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted(const BSIntrusiveRefCounted&);
    BSIntrusiveRefCounted();
    ~BSIntrusiveRefCounted();
    BSIntrusiveRefCounted& operator=(const BSIntrusiveRefCounted&);

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (static members, the size, 0x1)
class BSNavmeshCoverEdgeBase
{
public:
    struct BitMask
    {
        BitMask(unsigned int, unsigned int, unsigned int);

        unsigned int uiMask;
        unsigned int uiPosition;
        unsigned int uiGranularity;
        unsigned int uiShift;
    };

    static const BitMask HEIGHT_MASK;
    static const BitMask CONTINUOUS_MASK[2];
    static const BitMask CONNECTED_MASK[2];
    static const BitMask CONNECTED_START_MASK;
    static const BitMask LOS_MASK[2];
    static const BitMask EXTEND_EDGE_MASK[2];
    static const unsigned char HEIGHT_MIN;
    static const unsigned char HEIGHT_MAX;
    static const unsigned int HEIGHT_GRANULARITY;
    static const float HEIGHT_GRANULARITY_INVERSE;
    static const float MIN_WIDTH;
    static const unsigned int CONNECTED_LEDGE_COVER_HEIGHT;
    static const unsigned char CONNECTED_HEIGHT_MAX;
    static const unsigned char LEDGE_COVER_HEIGHT;
    static const float VERTEX_POSITION_MULT;
};

// .data globals with no name in the shared map, read through their addresses: BSNavmeshCoverEdgeBase::CONNECTED_MASK
// and BSNavmeshCoverEdgeBase::CONNECTED_START_MASK (src: PDB 1.10.155)
extern const BSNavmeshCoverEdgeBase::BitMask BSNavmeshCoverEdgeBase_CONNECTED_MASK[2];
extern const BSNavmeshCoverEdgeBase::BitMask BSNavmeshCoverEdgeBase_CONNECTED_START_MASK;

// src: PDB 1.10.155 (base, the constructors with their parameter names, members at their offsets, the size, 0x8,
// the data accessors with their parameter names)
class BSNavmeshCoverEdge : public BSNavmeshCoverEdgeBase
{
public:
    BSNavmeshCoverEdge(unsigned short ausLeftVertex, unsigned short ausRightVertex);
    BSNavmeshCoverEdge();

    bool QConnected(unsigned int auiDirection) const { return QDataShifted(BSNavmeshCoverEdgeBase_CONNECTED_MASK[auiDirection]) != 0; }
    unsigned int QConnectedStart() const { return QData(BSNavmeshCoverEdgeBase_CONNECTED_START_MASK); }

protected:
    unsigned int QData(const BitMask& arBitMask) const { return uiData & arBitMask.uiMask; }
    unsigned int QDataShifted(const BitMask& arBitMask) const { return (uiData & arBitMask.uiMask) >> arBitMask.uiShift; }

public:
    unsigned short usVertexArray[2];
    unsigned int uiData;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slot 1, parameter names, the size, 0x208;
// the members are one gap named by their offset)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    BSNavmesh();

    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;

    unsigned short QCoverEdgeCount() const;
    const BSNavmeshCoverEdge& QCoverEdge(unsigned short ausCoverEdgeIndex) const;

    unsigned char unknown010[0x1f8];
};

namespace BSNavmeshCoverUtilities
{

// src: PC_PDB_2019 0x1424fa130
unsigned short FindConnectedCoverEdge(const BSNavmesh* apNavmesh, unsigned short ausCoverEdgeIndex, unsigned int auiDirection)
{
    unsigned short usRetIndex = 0xffff;
    const BSNavmeshCoverEdge& rCoverEdge = apNavmesh->QCoverEdge(ausCoverEdgeIndex);  // Q14: the cover edge reference, kept for the bytes (the PDB lists no such local; QCoverEdge written out at each use the target DIFFERS)
    if (rCoverEdge.QConnected(auiDirection))
    {
        if (auiDirection == 0)
        {
            if (rCoverEdge.QConnectedStart() != 0)
            {
                unsigned short usCoverEdgeCount = apNavmesh->QCoverEdgeCount();  // Q14: the edge count read once, kept for the bytes (the PDB lists no such local; QCoverEdgeCount written out in the two places the target DIFFERS)
                usRetIndex = usCoverEdgeCount - 1;
                for (unsigned short usIndex = ausCoverEdgeIndex + 1; usIndex < usCoverEdgeCount; ++usIndex)
                {
                    if (apNavmesh->QCoverEdge(usIndex).QConnectedStart() != 0)
                    {
                        usRetIndex = usIndex - 1;
                        break;
                    }
                }
            }
            else
            {
                usRetIndex = ausCoverEdgeIndex - 1;
            }
        }
        else
        {
            unsigned short usIndex = ausCoverEdgeIndex + 1;
            if (usIndex < apNavmesh->QCoverEdgeCount() && apNavmesh->QCoverEdge(usIndex).QConnectedStart() == 0)
            {
                usRetIndex = usIndex;
            }
            else
            {
                usIndex = ausCoverEdgeIndex - 1;
                while (apNavmesh->QCoverEdge(usIndex).QConnectedStart() == 0)
                {
                    --usIndex;
                }
                usRetIndex = usIndex;
            }
        }
    }
    return usRetIndex;
}

}
}   // namespace ns_BSNavmeshCoverUtilities_FindConnectedCoverEdge

// @f4 0x1424fa250
namespace ns_BSNavmeshCoverUtilities_FindConnectedEdges {
class BSNavmeshCoverEdge
{
public:
    unsigned short Vertices[2];
    unsigned int uiData;
};

class BSNavmesh
{
public:
    const BSNavmeshCoverEdge& QCoverEdge(unsigned short ausIndex) const;
    unsigned short QCoverEdgeCount() const;
};

extern unsigned int BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiMask;
extern unsigned int BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiShift;
extern unsigned int BSNavmeshCoverEdgeBase_CONNECTED_START_MASK;

namespace BSNavmeshCoverUtilities
{
// src: PC_PDB_2019 0x1424fa250
bool FindConnectedEdges(const BSNavmesh* apNavmesh, unsigned short ausCoverEdgeIndex, unsigned short& arusConnectedStartIndex, unsigned short& arusConnectedEndIndex)
{
    arusConnectedStartIndex = ausCoverEdgeIndex;
    arusConnectedEndIndex = ausCoverEdgeIndex;
    while (!(apNavmesh->QCoverEdge(arusConnectedStartIndex).uiData & BSNavmeshCoverEdgeBase_CONNECTED_START_MASK))
    {
        --arusConnectedStartIndex;
    }
    if ((apNavmesh->QCoverEdge(ausCoverEdgeIndex).uiData & BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiMask) >> BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiShift)
    {
        arusConnectedEndIndex = apNavmesh->QCoverEdgeCount() - 1;
        for (unsigned short i = ausCoverEdgeIndex + 1; i < apNavmesh->QCoverEdgeCount(); ++i)
        {
            if (apNavmesh->QCoverEdge(i).uiData & BSNavmeshCoverEdgeBase_CONNECTED_START_MASK)
            {
                arusConnectedEndIndex = i - 1;
                break;
            }
        }
    }
    return arusConnectedStartIndex != arusConnectedEndIndex;
}
}
}   // namespace ns_BSNavmeshCoverUtilities_FindConnectedEdges

// @f4 0x1424fa360
namespace ns_BSNavmeshCoverUtilities_GetConnectionHeight {
// src: PC_PDB_2019 0x1424fa360

class BSNavmeshCoverEdge;

class BSNavmesh
{
public:
    BSNavmeshCoverEdge const& QCoverEdge(unsigned short) const;
};

class BSNavmeshCoverEdge
{
public:
    unsigned short Connections[2];
    union
    {
        unsigned int Flags;
        unsigned char Height;
    };
};

struct ConnectionMask
{
    unsigned int mask;
    unsigned char pad[8];
    unsigned int shift;
};

extern "C" unsigned int BSNavmeshCoverEdgeBase_HEIGHT_MASK;
extern "C" ConnectionMask BSNavmeshCoverEdgeBase_CONNECTED_MASK[];

inline unsigned char MaskLow(unsigned int auiHeight)
{
    return (unsigned char)(auiHeight & BSNavmeshCoverEdgeBase_HEIGHT_MASK);
}

class BSNavmeshCoverUtilities
{
public:
    static unsigned char GetConnectionHeight(BSNavmesh const* apNavmesh, unsigned short ausCoverEdgeIndex, unsigned short ausConnectedCoverEdgeIndex, unsigned int auiDirection);
};

unsigned char BSNavmeshCoverUtilities::GetConnectionHeight(BSNavmesh const* apNavmesh, unsigned short ausCoverEdgeIndex, unsigned short ausConnectedCoverEdgeIndex, unsigned int auiDirection)
{
    BSNavmeshCoverEdge const& edge = apNavmesh->QCoverEdge(ausCoverEdgeIndex);
    BSNavmeshCoverEdge const& connected = apNavmesh->QCoverEdge(ausConnectedCoverEdgeIndex);

    // Compare the connection indices; the masked height is only needed on equality.
    if (edge.Connections[auiDirection] == connected.Connections[auiDirection == 0])
    {
        unsigned char altHeight = MaskLow(connected.Height);
        unsigned char dirHeight = MaskLow(edge.Height);
        return dirHeight < altHeight ? dirHeight : altHeight;
    }

    ConnectionMask const* table = BSNavmeshCoverEdgeBase_CONNECTED_MASK;
    unsigned int flags = edge.Flags;
    unsigned int mask = table[auiDirection].mask;
    unsigned int shift = table[auiDirection].shift;
    return (unsigned char)((flags & mask) >> shift);
}
}   // namespace ns_BSNavmeshCoverUtilities_GetConnectionHeight

// @f4 0x1424fa400
namespace ns_BSNavmeshCoverUtilities_GetConnectedCoverHeight {
extern const unsigned BSNavmeshCoverEdgeBase_HEIGHT_MASK;
struct CoverHeightField {
    unsigned mask, firstBit, resultBit, shift;
    unsigned Decode(unsigned flags) const { return (flags & mask) >> shift; }
};
extern const CoverHeightField BSNavmeshCoverEdgeBase_CONNECTED_MASK[];
class BSNavmeshCoverEdge {
public:
    unsigned short vertex[2];
    unsigned flags;
    unsigned char Height() const { return static_cast<unsigned char>(flags & BSNavmeshCoverEdgeBase_HEIGHT_MASK); }
    unsigned char HeightAt(unsigned dir) const {
        return static_cast<unsigned char>(BSNavmeshCoverEdgeBase_CONNECTED_MASK[dir].Decode(flags));
    }
};
class BSNavmesh { public: const BSNavmeshCoverEdge& QCoverEdge(unsigned short) const; };
namespace BSNavmeshCoverUtilities {
unsigned short FindConnectedCoverEdge(const BSNavmesh*, unsigned short, unsigned);
inline unsigned char LowerHeight(unsigned char a, unsigned char b) { return a < b ? a : b; }
inline unsigned char UpperHeight(unsigned char a, unsigned char b) { return a > b ? a : b; }

// src: PC_PDB_2019 0x1424fa400
void GetConnectedCoverHeight(const BSNavmesh* apNavmesh, unsigned short ausCoverEdgeStartIndex,
    unsigned short ausCoverEdgeEndIndex, unsigned auiDirection, unsigned char& arucMinHeight, unsigned char& arucMaxHeight) {
    unsigned short current = ausCoverEdgeStartIndex;
    arucMinHeight = apNavmesh->QCoverEdge(current).Height();
    arucMaxHeight = arucMinHeight;
    while (current != ausCoverEdgeEndIndex) {
        unsigned short next = FindConnectedCoverEdge(apNavmesh, current, auiDirection);
        const BSNavmeshCoverEdge& edge = apNavmesh->QCoverEdge(current);
        const BSNavmeshCoverEdge& neighbor = apNavmesh->QCoverEdge(next);
        unsigned char height;
        if (edge.vertex[auiDirection] == neighbor.vertex[!auiDirection]) {
            height = LowerHeight(edge.Height(), neighbor.Height());
        } else {
            height = edge.HeightAt(auiDirection);
        }
        arucMinHeight = LowerHeight(arucMinHeight, height);
        arucMaxHeight = UpperHeight(arucMaxHeight, height);
        current = next;
    }
}
}
}   // namespace ns_BSNavmeshCoverUtilities_GetConnectedCoverHeight

// @f4 0x1424fa540
namespace ns_BSNavmeshCoverUtilities_FindContinuousEdges {
struct NavigationMesh;

struct NavigationEntry
{
    uint32_t index;
    uint32_t flags;
};

extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;
const NavigationEntry* BSNavmesh_QCoverEdge(const NavigationMesh* mesh, uint16_t index);

void BSNavmeshCoverUtilities_FindContinuousEdges(const NavigationMesh* mesh, uint16_t index, uint16_t* first, uint16_t* last)
{
    *first = index;
    *last = index;

    while (BSNavmesh_QCoverEdge(mesh, *first)->flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK)
        --*first;
    while (BSNavmesh_QCoverEdge(mesh, *last)->flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask)
        ++*last;
}
}   // namespace ns_BSNavmeshCoverUtilities_FindContinuousEdges

// @f4 0x1424fa5f0
namespace ns_BSNavmeshCoverUtilities_FindContinuousEdgeExtent {
struct Item {
	uint32_t pad;
	uint32_t flags;     // 0x04
};

struct List {
	Item* BSNavmesh_QCoverEdge(uint16_t index);
	uint16_t BSNavmeshCoverUtilities_FindContinuousEdgeExtent(uint16_t index, int direction);
};

extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK;

uint16_t List::BSNavmeshCoverUtilities_FindContinuousEdgeExtent(uint16_t index, int direction)
{
	switch (direction) {
	case 0:
		if (BSNavmesh_QCoverEdge(index)->flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK) {
			do {
				index += 0xffff;
			} while (BSNavmesh_QCoverEdge(index)->flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK);
		}
		break;
	case 1:
		if (BSNavmesh_QCoverEdge(index)->flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask) {
			do {
				++index;
			} while (BSNavmesh_QCoverEdge(index)->flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask);
		}
		break;
	}
	return index;
}
}   // namespace ns_BSNavmeshCoverUtilities_FindContinuousEdgeExtent

// @f4 0x1424fa6b0
namespace ns_BSNavmeshCoverUtilities_FindContinuousConnectedEdgeExtent {
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiMask;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiShift;
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_0_uiShift;

struct Node
{
    uint32_t pad00;
    uint32_t flags;                   // 0x04
};

class Owner
{
public:
    uint16_t BSNavmeshCoverUtilities_FindContinuousConnectedEdgeExtent(uint16_t index, int direction);
    Node* BSNavmesh_QCoverEdge(uint16_t index);
};

uint16_t Owner::BSNavmeshCoverUtilities_FindContinuousConnectedEdgeExtent(uint16_t index, int direction)
{
    switch (direction)
    {
    case 0:
    {
        if (BSNavmesh_QCoverEdge(index)->flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK)
        {
            do
            {
                if (!((BSNavmesh_QCoverEdge(index)->flags & BSNavmeshCoverEdgeBase_CONNECTED_MASK) >> BSNavmeshCoverEdgeBase_CONNECTED_MASK_0_uiShift))
                    break;
                index += 0xffff;
            } while (BSNavmesh_QCoverEdge(index)->flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK);
        }
        break;
    }
    case 1:
    {
        if (BSNavmesh_QCoverEdge(index)->flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask)
        {
            do
            {
                if (!((BSNavmesh_QCoverEdge(index)->flags & BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiMask) >> BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiShift))
                    break;
                ++index;
            } while (BSNavmesh_QCoverEdge(index)->flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask);
        }
        break;
    }
    }
    return index;
}
}   // namespace ns_BSNavmeshCoverUtilities_FindContinuousConnectedEdgeExtent

// @f4 0x1424fa7b0
namespace ns_BSNavmeshCoverUtilities_FindOverlappingCoverEdges {
struct NavPoint { float x, y, z; };
struct EdgeRecord {
    uint16_t start;
    uint16_t end;
    uint32_t flags;
};
struct EdgeMesh;
const EdgeRecord& BSNavmesh_QCoverEdge(const EdgeMesh*, uint16_t);
bool BSNavmeshMath_CheckSegmentsOverlap(const NavPoint&, const NavPoint&, const NavPoint&, const NavPoint&, float&, float&);
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK, BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;
extern const float real_37800080;  // Reciprocal of the largest 16-bit fraction.
extern NavPoint NiPoint3_ZERO_2;

struct EdgeMesh {
    char base[0x10];
    NavPoint* vertices;
    uint64_t allocatorState;
    uint32_t vertexCount;

    const NavPoint& Vertex(uint16_t index) const {
        return index < vertexCount ? vertices[index] : NiPoint3_ZERO_2;
    }
};

// src: reasoned from the linked edge flags and the normalized subdivision endpoints.
bool FindOverlappingEdgeRange(const EdgeMesh* mesh, uint16_t edge, const NavPoint& a,
                              const NavPoint& b, uint16_t& first, uint16_t& last) {
    uint16_t start = edge, end = edge;
    while (BSNavmesh_QCoverEdge(mesh, start).flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK)
        --start;
    while (BSNavmesh_QCoverEdge(mesh, end).flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask)
        ++end;

    const NavPoint& startPoint = mesh->Vertex(BSNavmesh_QCoverEdge(mesh, start).start);
    const NavPoint& endPoint = mesh->Vertex(BSNavmesh_QCoverEdge(mesh, end).end);
    float lower = 0.0f, upper = 1.0f;
    if (BSNavmeshMath_CheckSegmentsOverlap(startPoint, endPoint, a, b, lower, upper)) {
        if (start == end) {
            first = last = edge;
            return true;
        }

        first = start;
        while (BSNavmesh_QCoverEdge(mesh, first).flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask) {
            if (BSNavmesh_QCoverEdge(mesh, first).end * real_37800080 >= lower)
                break;
            ++first;
        }
        last = first;
        while (BSNavmesh_QCoverEdge(mesh, last).flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask) {
            if (BSNavmesh_QCoverEdge(mesh, last).end * real_37800080 >= upper)
                break;
            ++last;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSNavmeshCoverUtilities_FindOverlappingCoverEdges

// @f4 0x1424fa9e0
namespace ns_BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmesh_u_short_NiPoint3_NiPoint3 {
void* BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmesh_u_short_u_short_NiPoint3_NiPoint3(void* object, uint16_t from, uint16_t to, void* first, void* second);

// Calls BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmesh_u_short_u_short_NiPoint3_NiPoint3 with the same 16-bit id as both its start and end ids.
void* BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmesh_u_short_NiPoint3_NiPoint3(void* object, uint16_t id, void* first, void* second)
{
    return BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmesh_u_short_u_short_NiPoint3_NiPoint3(object, id, id, first, second);
}
}   // namespace ns_BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmesh_u_short_NiPoint3_NiPoint3

// @f4 0x1424faa00
namespace ns_BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmesh_u_short_u_short_NiPoint3_NiPoint3 {
struct NavPoint {
    float x, y, z;
    NavPoint(float a, float b, float c) : x(a), y(b), z(c) {}
    NavPoint(const NavPoint& p) : x(p.x), y(p.y), z(p.z) {}
    NavPoint operator+(const NavPoint& p) const { return NavPoint(x+p.x,y+p.y,z+p.z); }
    NavPoint operator-(const NavPoint& p) const { return NavPoint(x-p.x,y-p.y,z-p.z); }
    NavPoint operator*(float s) const { return NavPoint(x*s,y*s,z*s); }
};
extern const NavPoint NiPoint3_ZERO_2;
extern const unsigned BSNavmeshCoverEdgeBase_CONTINUOUS_MASK, BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;
struct NavEdge {
    unsigned short start, end;
    unsigned flags;
};
struct EdgeMesh {
    void* meshHeader[2];
    NavPoint* vertices;
    unsigned capacity, allocatorState, vertexCount;
    const NavPoint& vertex(unsigned short index) const {
        return index < vertexCount ? vertices[index] : NiPoint3_ZERO_2;
    }
};
extern const NavEdge& BSNavmesh_QCoverEdge(const EdgeMesh*, unsigned short);

void BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmesh_u_short_u_short_NiPoint3_NiPoint3(const EdgeMesh* mesh, unsigned short first, unsigned short last,
                   NavPoint& start, NavPoint& end) {
    const NavEdge& firstEdge = BSNavmesh_QCoverEdge(mesh, first);
    const NavEdge& lastEdge = BSNavmesh_QCoverEdge(mesh, last);
    NavPoint origin = NiPoint3_ZERO_2;
    NavPoint span = NiPoint3_ZERO_2;
    if ((firstEdge.flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK) || (lastEdge.flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask)) {
        unsigned short low = first, high = first;
        while (BSNavmesh_QCoverEdge(mesh, low).flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK)
            --low;
        while (BSNavmesh_QCoverEdge(mesh, high).flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask)
            ++high;
        origin = mesh->vertex(BSNavmesh_QCoverEdge(mesh, low).start);
        span = mesh->vertex(BSNavmesh_QCoverEdge(mesh, high).end) - origin;
    }
    start = (firstEdge.flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK)
        ? origin + span * (firstEdge.start * (1.0f / 65535.0f))
        : mesh->vertex(firstEdge.start);
    end = (lastEdge.flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask)
        ? origin + span * (lastEdge.end * (1.0f / 65535.0f))
        : mesh->vertex(lastEdge.end);
}
}   // namespace ns_BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmesh_u_short_u_short_NiPoint3_NiPoint3

// @f4 0x1424fad30
namespace ns_BSNavmeshCoverUtilities_GetVertexPosition {
struct BitField {
    uint32_t mask;
    uint32_t unused4;
    uint32_t unused8;
    uint32_t shift;
};

extern const BitField BSNavmeshCoverEdgeBase_CONTINUOUS_MASK[];  // the bit-field table
extern const float real_37800080;  // the scale of a stored 16-bit value
extern const float real_3f800000;  // the default of every value but the first

// Returns value `index` of the record: its stored 16-bit value scaled by real_37800080 when its bit is set, otherwise
// 0 for the first value and real_3f800000 for the others.
float BSNavmeshCoverUtilities_GetVertexPosition(const uint16_t* record, uint32_t index)
{
    if (*reinterpret_cast<const uint32_t*>(record + 2) & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK[index].mask) {
        return static_cast<float>(record[index]) * real_37800080;
    }
    if (index == 0) {
        return 0.0f;
    }
    return real_3f800000;
}
}   // namespace ns_BSNavmeshCoverUtilities_GetVertexPosition

// @f4 0x1424fad80
namespace ns_GetVertex {
struct Entry {
    float x;
    float y;
    float z;
};

extern Entry NiPoint3_ZERO_2;  // the entry returned for an index out of range

// Returns entry `index` of the 12-byte entry table at +0x10, or NiPoint3_ZERO_2 past the count at +0x20.
Entry* GetVertex_BSNavmeshCoverEdge(char* object, uint16_t index)
{
    if (index < *reinterpret_cast<uint32_t*>(object + 0x20)) {
        return *reinterpret_cast<Entry**>(object + 0x10) + index;
    }
    return &NiPoint3_ZERO_2;
}
}   // namespace ns_GetVertex

// @f4 0x1424fada0
namespace ns_BSMIN {
// The smaller of a 32-bit unsigned value and an 8-bit one.
unsigned int BSMIN_u_int_u_char(unsigned int a_value, unsigned char a_limit)
{
	return a_value < a_limit ? a_value : a_limit;
}
}   // namespace ns_BSMIN

// @f4 0x1424fadb0
namespace ns_BSNavmeshCoverEdge_QConnected {
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK[][4];

bool BSNavmeshCoverEdge_QConnected(const uint32_t* obj, uint32_t index)
{
    uint32_t value = obj[1];
    const uint32_t (*table)[4] = BSNavmeshCoverEdgeBase_CONNECTED_MASK;
    value &= table[index][0];
    uint32_t shift = table[index][3];
    value >>= shift;
    return value != 0;
}
}   // namespace ns_BSNavmeshCoverEdge_QConnected

// @f4 0x1424fadd0
namespace ns_BSNavmeshCoverEdge_QConnectedHeight {
struct BitField
{
    uint32_t mask;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t shift;

    uint32_t Extract(uint32_t value) const { return (value & mask) >> shift; }
};

extern const BitField BSNavmeshCoverEdgeBase_CONNECTED_MASK[];

struct PackedFlags
{
    uint32_t unk00;
    uint32_t bits;

    uint32_t BSNavmeshCoverEdge_QConnectedHeight(uint32_t field) const;
};

// Extracts one packed bit field using its mask/shift table entry.
uint32_t PackedFlags::BSNavmeshCoverEdge_QConnectedHeight(uint32_t field) const
{
    return BSNavmeshCoverEdgeBase_CONNECTED_MASK[field].Extract(bits);
}
}   // namespace ns_BSNavmeshCoverEdge_QConnectedHeight

// @f4 0x1424fadf0
namespace ns_BSNavmeshCoverEdge_QConnectedStart {
extern unsigned int BSNavmeshCoverEdgeBase_CONNECTED_START_MASK;  // a global bit mask

// Returns the 32-bit value at offset 4 of the object masked with the global mask BSNavmeshCoverEdgeBase_CONNECTED_START_MASK.
unsigned int BSNavmeshCoverEdge_QConnectedStart(const unsigned int* object)
{
    return object[1] & BSNavmeshCoverEdgeBase_CONNECTED_START_MASK;
}
}   // namespace ns_BSNavmeshCoverEdge_QConnectedStart

// @f4 0x142b3a570
namespace ns_init_BSNavmeshCoverEdgeBase_CONNECTED_HEIGHT_MAX {
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_0_uiShift;
extern uint8_t BSNavmeshCoverEdgeBase_CONNECTED_HEIGHT_MAX;

// Stores the value at 0x1438a55f8 shifted right by the count at 0x1438a5604 into the byte at 0x1465947bd.
void init_BSNavmeshCoverEdgeBase_CONNECTED_HEIGHT_MAX()
{
    BSNavmeshCoverEdgeBase_CONNECTED_HEIGHT_MAX = static_cast<uint8_t>(BSNavmeshCoverEdgeBase_CONNECTED_MASK >> BSNavmeshCoverEdgeBase_CONNECTED_MASK_0_uiShift);
}
}   // namespace ns_init_BSNavmeshCoverEdgeBase_CONNECTED_HEIGHT_MAX

// @f4 0x142b3a590
namespace ns_init_BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY {
extern uint32_t BSNavmeshCoverEdgeBase_HEIGHT_MASK_uiGranularity; // a bit index
extern uint32_t BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY;

// Static initialiser: the mask for the configured bit.
void init_BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY()
{
    BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY = 1 << BSNavmeshCoverEdgeBase_HEIGHT_MASK_uiGranularity;
}
}   // namespace ns_init_BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY

// @f4 0x142b3a5b0
namespace ns_init_BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY_INVERSE {
extern uint32_t BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY;
extern float real_3f800000;
extern float BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY_INVERSE;

// Stores the constant at 0x142c48d60 divided by the count at 0x1465947c0.
void init_BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY_INVERSE()
{
    BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY_INVERSE = real_3f800000 / static_cast<float>(BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY);
}
}   // namespace ns_init_BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY_INVERSE

// @f4 0x142b3a5e0
namespace ns_init_BSNavmeshCoverEdgeBase_HEIGHT_MAX {
extern unsigned char BSNavmeshCoverEdgeBase_HEIGHT_MASK;
extern unsigned char BSNavmeshCoverEdgeBase_HEIGHT_MAX;

void init_BSNavmeshCoverEdgeBase_HEIGHT_MAX()
{
	unsigned int v0 = BSNavmeshCoverEdgeBase_HEIGHT_MASK;
	BSNavmeshCoverEdgeBase_HEIGHT_MAX = (unsigned char)v0;
}
}   // namespace ns_init_BSNavmeshCoverEdgeBase_HEIGHT_MAX
