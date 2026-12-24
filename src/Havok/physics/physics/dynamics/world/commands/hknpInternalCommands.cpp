// Functions of Havok/physics/physics/dynamics/world/commands/hknpInternalCommands in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x141772910
namespace ns_hknpMotionWeldTOICommand_printCommand {
class hkOstream;
class hknpWorld;

struct hkVector4f
{
    float m[4];
};

struct hkcdManifold4
{
    char reserved0[0x10];
    hkVector4f m_normal;
    char reserved1[0x20];
    hkVector4f m_pos0;
    hkVector4f m_pos1;
    hkVector4f m_pos2;
    hkVector4f m_pos3;
};

class hknpContactSolverEvent
{
    void* m_vtable;
public:
    void calculateContactPointPositions(hknpWorld* world, hkcdManifold4* manifold) const;
};

class hknpMotionWeldTOICommand : public hknpContactSolverEvent
{
public:
    unsigned int m_bodyIds[2];
    void printCommand(hknpWorld* world, hkOstream& out) const;
};

extern "C" void hknpContactSolverEvent_calculateContactPointPositions(const hknpMotionWeldTOICommand* self, hknpWorld* world, hkcdManifold4* manifold);
extern "C" hkOstream* hkOstream_operator_shl_char_2(hkOstream* stream, const char* text);
extern "C" hkOstream* hkOstream_operator_shl_uint(hkOstream* stream, unsigned int value);
extern "C" hkOstream* hkOstream_operator_shl_hkVector4f(hkOstream* stream, const hkVector4f& value);
extern "C" char str_empty_14;

void hknpMotionWeldTOICommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    hkcdManifold4 manifold;
    hknpContactSolverEvent_calculateContactPointPositions(this, world, &manifold);

    unsigned int id1 = m_bodyIds[1];
    unsigned int id0 = m_bodyIds[0];

    hkOstream* stream = &out;
    stream = hkOstream_operator_shl_char_2(stream, "hknpMotionWeldTOICommand bodyIds=");
    stream = hkOstream_operator_shl_uint(stream, id0);
    stream = hkOstream_operator_shl_char_2(stream, &str_empty_14);
    stream = hkOstream_operator_shl_uint(stream, id1);
    stream = hkOstream_operator_shl_char_2(stream, " normal=");
    stream = hkOstream_operator_shl_hkVector4f(stream, manifold.m_normal);
    stream = hkOstream_operator_shl_char_2(stream, " pos0=");
    stream = hkOstream_operator_shl_hkVector4f(stream, manifold.m_pos0);
    stream = hkOstream_operator_shl_char_2(stream, " pos1=");
    stream = hkOstream_operator_shl_hkVector4f(stream, manifold.m_pos1);
    stream = hkOstream_operator_shl_char_2(stream, " pos2=");
    stream = hkOstream_operator_shl_hkVector4f(stream, manifold.m_pos2);
    stream = hkOstream_operator_shl_char_2(stream, " pos3=");
    stream = hkOstream_operator_shl_hkVector4f(stream, manifold.m_pos3);
}
}   // namespace ns_hknpMotionWeldTOICommand_printCommand

// @f4 0x141772a20
namespace ns_hknpAddContactConstraintRangeCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpAddContactConstraintRangeCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("hknpAddContactConstraintRangeCommand idA="));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpAddContactConstraintRangeCommand_printCommand

// @f4 0x141773040
namespace ns_hknpInternalCommandProcessor_print {
// src: PDB 1.10.155 (class, members, the constructor and its parameter names, the nested enumeration and its enumerators, the size, 0x6)
class hkCommand
{
public:
    enum PrimaryType
    {
        TYPE_DEBUG_DISPLAY = 0,
        TYPE_PHYSICS_API = 1,
        TYPE_PHYSICS_INTERNAL = 2,
        TYPE_PHYSICS_EVENTS = 3,
        TYPE_DESTRUCTION_API = 4,
        TYPE_DESTRUCTION_INTERNAL = 5,
        TYPE_DESTRUCTION_EVENTS = 6,
        TYPE_MAX = 7
    };

    hkCommand(PrimaryType type, unsigned short subType, int sizeInBytes);

    unsigned short m_sizePaddedTo16;                                // 0x0
    unsigned char m_filterBits;                                    // 0x2
    hkEnum<enum PrimaryType, unsigned char> m_primaryType;         // 0x3
    unsigned short m_secondaryType;                                // 0x4
};

// src: PDB 1.10.155 (struct, the size, 0x1)
struct hknpBodyIdBaseDiscriminant
{
};

// src: PDB 1.10.155 (struct, the size, 0x1)
struct hknpConstraintIdDiscriminant
{
};

// src: PDB 1.10.155 (struct, base, the constructors and its parameter names, the nested enumeration and its enumerators,
// the size, 0x4)
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0x7fffffff,
        PRESET_WORLD = 0,
        NUM_PRESETS = 1
    };

    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& b);
    hknpBodyId(Preset p);
    hknpBodyId(int i);
    hknpBodyId(hkFinishLoadedObjectFlag flag);
    hknpBodyId();
};

// src: PDB 1.10.155 (class, base, the constructor and its parameter names, the member, the nested enumeration and its
// enumerators, the size, 0xc)
class hknpInternalCommand : public hkCommand
{
public:
    enum SecondaryType
    {
        CMD_CELL_INDEX_MODIFIED = 0,
        CMD_ATOM_SOLVER_FORCE_CLIPPED = 1,
        CMD_VALIDATE_TRIGGER_EVENT = 2,
        CMD_MOTION_WELD_TOI = 3,
        CMD_ADD_CONSTRAINT_RANGE = 4,
        CMD_EMPTY = 5
    };

    hknpInternalCommand(hknpBodyId bodyId, unsigned short subType, int sizeInBytes);

    hknpBodyId m_bodyId; // 0x8
};

class hknpWorld;
class hknpSolverData;
class hknpSimulationThreadContext;

// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the members, the size, 0x10)
struct hknpCellIndexModifiedCommand : hknpInternalCommand
{
    hknpCellIndexModifiedCommand(hknpBodyId id, unsigned char oldIndex, unsigned char newIndex);

    void printCommand(hknpWorld* world, hkOstream& out) const;

    unsigned char m_oldCellIndex; // 0xc
    unsigned char m_newCellIndex; // 0xd
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the members, the size, 0x18)
struct hknpAtomSolverForceClippedCommand : hknpInternalCommand
{
    hknpAtomSolverForceClippedCommand(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId,
                                      int atomIndex, const hkSimdFloat32& impulseFactor);

    void printCommand(hknpWorld* world, hkOstream& out) const;

    float m_impulseFactor; // 0xc
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId; // 0x10
    int m_atomIndex;                                                                // 0x14
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter name, the size, 0xc)
struct hknpEmptyInternalCommand : hknpInternalCommand
{
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

// src: PDB 1.10.155 (struct, the nested enumeration and its enumerators)
struct hknpEventType
{
    enum Enum
    {
        TRIGGER = 0,
        MANIFOLD_STATUS = 1,
        MANIFOLD_PROCESSED = 2,
        CONTACT_IMPULSE = 3,
        CONTACT_IMPULSE_CLIPPED = 4,
        BINARY_BODY_DEBUG_EVENT = 5,
        USER_BINARY_0 = 6,
        USER_BINARY_1 = 7,
        USER_BINARY_2 = 8,
        USER_BINARY_3 = 9,
        END_OF_BINARY_BODY_EVENT = 10,
        BODY_ACTIVATION = 11,
        BODY_EXITED_BROAD_PHASE = 12,
        LINEAR_INTEGRATION_CLIPPED = 13,
        BODY_BREACHED_EXPANDED_AABB = 14,
        UNARY_BODY_DEBUG_EVENT = 15,
        USER_UNARY_0 = 0x10,
        USER_UNARY_1 = 0x11,
        USER_UNARY_2 = 0x12,
        USER_UNARY_3 = 0x13,
        END_OF_UNARY_BODY_EVENTS = 0x14,
        CONSTRAINT_FORCE = 0x15,
        CONSTRAINT_FORCE_EXCEEDED = 0x16,
        RESERVED_0 = 0x17,
        RESERVED_1 = 0x18,
        RESERVED_2 = 0x19,
        RESERVED_3 = 0x1a
    };
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the size, 0x6)
struct hknpEvent : hkCommand
{
    hknpEvent(hknpEventType::Enum subType, int sizeInBytes);
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the member, the size, 0x10)
struct hknpBinaryBodyEvent : hknpEvent
{
    hknpBinaryBodyEvent(hknpEventType::Enum subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB);

    hknpBodyId m_bodyIds[2]; // 0x8
};

class hknpContactJacobian;

// src: PDB 1.10.155 (struct, the nested enumeration and its enumerators)
namespace hknpContactSolverType
{
    enum Enum
    {
        STREAM = 0,
        MX = 1,
        NUM_TYPES = 2
    };
}

// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the members, the size, 0x20)
struct hknpContactSolverEvent : hknpBinaryBodyEvent
{
    hknpContactSolverEvent(hknpEventType::Enum subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB);

    const hknpContactJacobian* m_contactJacobian;                                  // 0x10
    unsigned char m_manifoldIndex;                                                 // 0x18
    hkEnum<enum hknpContactSolverType::Enum, unsigned char> m_contactSolverType;   // 0x19
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the size, 0x20)
struct hknpValidateTriggerEventCommand : hknpContactSolverEvent
{
    hknpValidateTriggerEventCommand(hknpBodyId idA, hknpBodyId idB);

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the size, 0x20)
struct hknpMotionWeldTOICommand : hknpContactSolverEvent
{
    hknpMotionWeldTOICommand(hknpBodyId idA, hknpBodyId idB);

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PDB 1.10.155 (namespace, struct, class, members, the constructors and their parameter names, the size, 0x10)
namespace hkBlockStreamBase
{
    struct Block;

    // src: PDB 1.10.155 (class, members, the constructor, the size, 0x10)
    class Range
    {
    public:
        Range();

        Block* m_startBlock;              // 0x0
        unsigned short m_startByteLocation; // 0x8
        unsigned short m_startBlockNumElements; // 0xa
        int m_numElements;                // 0xc
    };

    // src: PDB 1.10.155 (class, base, the constructor, the size, 0x20, the gap named by its offset)
    class LinkedRange : public Range
    {
    public:
        LinkedRange();

        unsigned char unknown010[0x10]; // 0x10
    };
}

// src: PDB 1.10.155 (class, base, the constructor and its parameter name, the size, 0x30, the gap named by its offset)
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    hknpCsJacRange(unsigned char solverId);

    unsigned char unknown020[0x10]; // 0x20
};

// src: PDB 1.10.155 (class, base, the constructor and its parameter name, the size, 0x40, the gap named by its offset)
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
    hknpCsJacAndTempsRange(unsigned char solverId);

    unsigned char unknown030[0x10]; // 0x30
};

class hknpCsContactJacGrid;

// src: PDB 1.10.155 (class, base, the constructor, the size, 0x50, the gap named by its offset)
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
    hknpCsContactJacRange();

    unsigned char unknown040[0x10]; // 0x40
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter name, the members, the size, 0x70)
struct hknpAddContactConstraintRangeCommand : hknpInternalCommand
{
    hknpAddContactConstraintRangeCommand(hknpBodyId idA);

    void printCommand(hknpWorld* world, hkOstream& out) const;

    hknpCsContactJacRange m_range; // 0x10
    hknpCsContactJacGrid* m_grid;  // 0x60
    int m_linkIndex;               // 0x68
    unsigned int m_sortKey;        // 0x6c
};

// src: PDB 1.10.155 (class, base, the destructor, virtual slots 4 to 5, the size, 0x10)
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
    virtual ~hkSecondaryCommandDispatcher();
    virtual void exec(const hkCommand& command) = 0;
    virtual void print(const hkCommand& command, hkOstream& stream) const;
};

// src: PDB 1.10.155 (class, base, the constructor and its parameter name, the overrides declared, the members, the size, 0x28)
class hknpInternalCommandProcessor : public hkSecondaryCommandDispatcher
{
public:
    hknpInternalCommandProcessor(hknpWorld* world);

    virtual void exec(const hkCommand& command);
    virtual void print(const hkCommand& command, hkOstream& stream) const;

    hknpWorld* m_world;                                     // 0x10
    hknpSolverData* m_solverData;                           // 0x18
    hknpSimulationThreadContext* m_simulationThreadContext; // 0x20
};

// The four printCommand bodies below are written force-inlined: the game inlines them into print, and plain inline
// DIFFERs (measured); the SDK header declaring them is not shipped.
// @f4-second-body 0x1417732e0
__forceinline void hknpCellIndexModifiedCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "CellIndexModifiedCommand Id=" << m_bodyId.value() << " OldCellIndex=" << int(m_oldCellIndex)
        << " NewCellIndex=" << int(m_newCellIndex);
}

// @f4-second-body 0x1417732b0
__forceinline void hknpAtomSolverForceClippedCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "hknpAtomSolverForceClippedCommand factor=" << m_impulseFactor;
}

// @f4-second-body 0x141773370
__forceinline void hknpValidateTriggerEventCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "hknpValidateTriggerEventCommand id[0]=" << m_bodyIds[0].value() << " id[1]=" << m_bodyIds[1].value();
}

// @f4-second-body 0x141773360
__forceinline void hknpEmptyInternalCommand::printCommand(hknpWorld* world, hkOstream& stream) const
{
}

// src: PC_PDB_2019 0x141773040
void hknpInternalCommandProcessor::print(const hkCommand& command, hkOstream& stream) const
{
    switch (command.m_secondaryType)
    {
    case hknpInternalCommand::CMD_CELL_INDEX_MODIFIED:
        static_cast<const hknpCellIndexModifiedCommand&>(command).printCommand(m_world, stream);
        break;
    case hknpInternalCommand::CMD_ATOM_SOLVER_FORCE_CLIPPED:
        static_cast<const hknpAtomSolverForceClippedCommand&>(command).printCommand(m_world, stream);
        break;
    case hknpInternalCommand::CMD_VALIDATE_TRIGGER_EVENT:
        static_cast<const hknpValidateTriggerEventCommand&>(command).printCommand(m_world, stream);
        break;
    case hknpInternalCommand::CMD_MOTION_WELD_TOI:
        static_cast<const hknpMotionWeldTOICommand&>(command).printCommand(m_world, stream);
        break;
    case hknpInternalCommand::CMD_ADD_CONSTRAINT_RANGE:
        static_cast<const hknpAddContactConstraintRangeCommand&>(command).printCommand(m_world, stream);
        break;
    case hknpInternalCommand::CMD_EMPTY:
        static_cast<const hknpEmptyInternalCommand&>(command).printCommand(m_world, stream);
        break;
    case 6:
        static_cast<const hknpEmptyInternalCommand&>(command).printCommand(m_world, stream);
        break;
    case 7:
        static_cast<const hknpEmptyInternalCommand&>(command).printCommand(m_world, stream);
        break;
    case 8:
        static_cast<const hknpEmptyInternalCommand&>(command).printCommand(m_world, stream);
        break;
    }
}
}   // namespace ns_hknpInternalCommandProcessor_print

// @f4 0x1417732b0
namespace ns_hknpAtomSolverForceClippedCommand_printCommand {
void* hkOstream_operator_shl_char_2(void* stream, const char* text);
void hkOstream_operator_shl_float(void* stream, float value);

struct Object {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    float factor;
};

void hknpAtomSolverForceClippedCommand_printCommand(Object* self, void* unused, void* stream)
{
    void* result = hkOstream_operator_shl_char_2(stream, "hknpAtomSolverForceClippedCommand factor=");
    hkOstream_operator_shl_float(result, self->factor);
}
}   // namespace ns_hknpAtomSolverForceClippedCommand_printCommand

// @f4 0x1417732e0
namespace ns_hknpCellIndexModifiedCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_int(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpCellIndexModifiedCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint8_t value1;
  uint8_t value2;
  uint32_t value3;
  uint64_t value4;

  value3 = *(uint32_t *)(argument1 + 8);
  value1 = *(uint8_t *)(argument1 + 0xd);
  value2 = *(uint8_t *)(argument1 + 0xc);
  value4 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("CellIndexModifiedCommand Id="));
  value4 = hkOstream_operator_shl_uint((uint64_t)(value4), (uint64_t)(value3));
  value4 = hkOstream_operator_shl_char_2((uint64_t)(value4), (uint64_t)(" OldCellIndex="));
  value4 = hkOstream_operator_shl_int((uint64_t)(value4), (uint64_t)(value2));
  value4 = hkOstream_operator_shl_char_2((uint64_t)(value4), (uint64_t)(" NewCellIndex="));
  hkOstream_operator_shl_int((uint64_t)(value4), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpCellIndexModifiedCommand_printCommand

// @f4 0x141773370
namespace ns_hknpValidateTriggerEventCommand_printCommand {
extern char str_hknpValidateTriggerEventCommand_id_0[];
extern char str_id_1[];

struct TriggerEvent
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t id0;
    uint32_t id1;
};

void* hkOstream_operator_shl_char_2(void* stream, const char* text);
void* hkOstream_operator_shl_uint(void* stream, uint32_t value);

void hknpValidateTriggerEventCommand_printCommand(const TriggerEvent* event, void* unused, void* stream)
{
    uint32_t id1 = event->id1;
    uint32_t id0 = event->id0;
    void* result = hkOstream_operator_shl_char_2(stream, str_hknpValidateTriggerEventCommand_id_0);
    result = hkOstream_operator_shl_uint(result, id0);
    result = hkOstream_operator_shl_char_2(result, str_id_1);
    hkOstream_operator_shl_uint(result, id1);
}
}   // namespace ns_hknpValidateTriggerEventCommand_printCommand
