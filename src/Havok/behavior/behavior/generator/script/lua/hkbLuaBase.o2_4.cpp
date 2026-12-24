// Functions of Havok/behavior/behavior/generator/script/lua/hkbLuaBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419f9080
namespace ns_hkbLuaBase_hklua_hkbGetBoneLocalSpace {
// src: PC_PDB_2019 0x1419f9080 (hkbLuaBase::hklua_hkbGetBoneLocalSpace, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: pushes the local-space transform of a bone from the generator output the script is working on, or the
// identity when that output has no valid pose track.

namespace hkbInternal
{
    struct lua_State;
}

class hkaSkeleton;

// src: Havok (hkQsTransformf)
class hkQsTransformf
{
public:
    float m_translation[4];
    float m_rotation[4];
    float m_scale[4];
};

// The identity transform.  src: Havok (hkQsTransformf::getIdentity)
extern const hkQsTransformf hkQsTransformf_identityStorage_2;

// src: Havok (hkbGeneratorOutput)
class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    // src: Havok (hkbGeneratorOutput::TrackHeader)
    struct TrackHeader
    {
        short m_capacity;          // 00
        short m_numData;           // 02
        short m_dataOffset;        // 04
        short m_elementSizeBytes;  // 06
        float m_onFraction;        // 08
        signed char m_flags;       // 0c
        signed char m_type;        // 0d
    };

    // src: Havok (hkbGeneratorOutput::TrackMasterHeader)
    struct TrackMasterHeader
    {
        int m_numBytes;            // 00
        int m_numTracks;           // 04
        signed char m_unused[8];   // 08
    };

    // src: Havok (hkbGeneratorOutput::Tracks)
    struct Tracks
    {
        TrackMasterHeader m_masterHeader;   // 00
        TrackHeader m_trackHeaders[1];      // 10
    };

    // 0x10: the track holds no valid data.  src: reasoned (the pose is used only when it is clear)
    enum { TRACK_FLAG_INVALID = 0x10 };

    bool isValid(int track) const
    {
        return m_tracks->m_masterHeader.m_numTracks > track
            && !(m_tracks->m_trackHeaders[track].m_flags & TRACK_FLAG_INVALID);
    }

    const hkQsTransformf* getPoseLocal() const
    {
        return (const hkQsTransformf*)((const char*)m_tracks + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }

    Tracks* m_tracks;   // 00
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbGetBoneLocalSpace(hkbInternal::lua_State* L);

    class LuaOptions;

    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static hkbGeneratorOutput* accessGeneratorOutput(hkbInternal::lua_State* L, const LuaOptions* options);
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const LuaOptions* options);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int argIndex, const hkaSkeleton* skeleton, bool allowNone, const hkbGeneratorOutput* output);
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& transform);
};

int hkbLuaBase::hklua_hkbGetBoneLocalSpace(hkbInternal::lua_State* L)
{
    const LuaOptions* options = getOptions(L);
    hkbGeneratorOutput* output = accessGeneratorOutput(L, options);

    if (output->isValid(hkbGeneratorOutput::TRACK_POSE))
    {
        checkNumArgs(L, 1, "getBoneLocalSpace");
        const hkaSkeleton* skeleton = accessSkeleton(L, options);
        int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, output);
        hkQsTransform_push(L, output->getPoseLocal()[boneIndex]);
    }
    else
    {
        hkQsTransform_push(L, hkQsTransformf_identityStorage_2);
    }
    return 1;
}
}   // namespace ns_hkbLuaBase_hklua_hkbGetBoneLocalSpace

// @f4 0x1419f9140
namespace ns_hkbLuaBase_hklua_hkbSetBoneLocalSpace {
// src: PC_PDB_2019 0x1419f9140 (hkbLuaBase::hklua_hkbSetBoneLocalSpace, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: sets the local-space transform of a bone in the generator output the script is working on, when that
// output has a valid pose track.

namespace hkbInternal
{
    struct lua_State;
}

class hkaSkeleton;

// src: Havok (hkQsTransformf)
// src: Havok (hkVector4f)
class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// src: Havok (hkQuaternionf)
class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

// src: Havok (hkQsTransformf)
class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

// src: Havok (hkbGeneratorOutput)
class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    // src: Havok (hkbGeneratorOutput::TrackHeader)
    struct TrackHeader
    {
        short m_capacity;          // 00
        short m_numData;           // 02
        short m_dataOffset;        // 04
        short m_elementSizeBytes;  // 06
        float m_onFraction;        // 08
        signed char m_flags;       // 0c
        signed char m_type;        // 0d
    };

    // src: Havok (hkbGeneratorOutput::TrackMasterHeader)
    struct TrackMasterHeader
    {
        int m_numBytes;            // 00
        int m_numTracks;           // 04
        signed char m_unused[8];   // 08
    };

    // src: Havok (hkbGeneratorOutput::Tracks)
    struct Tracks
    {
        TrackMasterHeader m_masterHeader;   // 00
        TrackHeader m_trackHeaders[1];      // 10
    };

    // 0x10: the track holds no valid data.  src: reasoned (the pose is used only when it is clear)
    enum { TRACK_FLAG_INVALID = 0x10 };

    bool isValid(int track) const
    {
        return m_tracks->m_masterHeader.m_numTracks > track
            && !(m_tracks->m_trackHeaders[track].m_flags & TRACK_FLAG_INVALID);
    }

    hkQsTransformf* accessPoseLocal()
    {
        return (hkQsTransformf*)((char*)m_tracks + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }

    Tracks* m_tracks;   // 00
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbSetBoneLocalSpace(hkbInternal::lua_State* L);

    class LuaOptions;

    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static hkbGeneratorOutput* accessGeneratorOutput(hkbInternal::lua_State* L, const LuaOptions* options);
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const LuaOptions* options);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int argIndex, const hkaSkeleton* skeleton, bool allowNone, const hkbGeneratorOutput* output);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
};

int hkbLuaBase::hklua_hkbSetBoneLocalSpace(hkbInternal::lua_State* L)
{
    const LuaOptions* options = getOptions(L);
    hkbGeneratorOutput* output = accessGeneratorOutput(L, options);

    if (output->isValid(hkbGeneratorOutput::TRACK_POSE))
    {
        checkNumArgs(L, 2, "setBoneLocalSpace");
        const hkaSkeleton* skeleton = accessSkeleton(L, options);
        int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, output);
        const hkQsTransformf& transform = hkQsTransform_check(L, 2);
        output->accessPoseLocal()[boneIndex] = transform;
    }
    return 0;
}
}   // namespace ns_hkbLuaBase_hklua_hkbSetBoneLocalSpace

// @f4 0x1419f9210
namespace ns_hkbLuaBase_hklua_hkbGetBoneModelSpace {
namespace hkbInternal {
struct lua_State;
}

class hkaSkeleton;
class hkbGeneratorOutput;

class hkQsTransformf
{
public:
    float data[12];
};

class hkbLuaBase
{
public:
    class LuaOptions;
private:
    static int hklua_hkbGetBoneModelSpace(hkbInternal::lua_State* L);
    static int hklua_error(hkbInternal::lua_State* L, bool cond, const char* fmt, ...);
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const LuaOptions* o);
    static hkbGeneratorOutput* accessGeneratorOutput(hkbInternal::lua_State* L, const LuaOptions* o);
    static hkQsTransformf* getLocalPose(hkbInternal::lua_State* L, hkbGeneratorOutput* out);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int idx, const hkaSkeleton* s, bool b, const hkbGeneratorOutput* out);
    static void getBoneModelSpaceInternal(int boneIndex, const hkaSkeleton* s, const hkQsTransformf* localPose, hkQsTransformf& out);
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& t);
};

// src: PC_PDB_2019 0x1419f9210
int hkbLuaBase::hklua_hkbGetBoneModelSpace(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "getBoneModelSpace");
    const LuaOptions* options = getOptions(L);
    hkbGeneratorOutput* output = accessGeneratorOutput(L, options);
    const hkaSkeleton* skeleton = accessSkeleton(L, options);
    int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, output);
    hkQsTransformf* localPose = getLocalPose(L, output);
    hklua_error(L, localPose != 0, "Local pose is not available.");
    hkQsTransformf boneMS;
    getBoneModelSpaceInternal(boneIndex, skeleton, localPose, boneMS);
    hkQsTransform_push(L, boneMS);
    return 1;
}
}   // namespace ns_hkbLuaBase_hklua_hkbGetBoneModelSpace

// @f4 0x1419f92f0
namespace ns_hkbLuaBase_hklua_hkbSetBoneModelSpace {
namespace hkbInternal {
struct lua_State;
}

class hkbGeneratorOutput;

class hkaSkeleton : public hkReferencedObject {
public:
    const char* m_name;
    hkArray<hkInt16, hkContainerHeapAllocator> m_parentIndices;
};

class hkbLuaBase {
    class LuaOptions;

    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static hkbGeneratorOutput* accessGeneratorOutput(hkbInternal::lua_State* L, const LuaOptions* options);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const LuaOptions* options);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int argument, const hkaSkeleton* skeleton,
                                      bool requirePose, const hkbGeneratorOutput* output);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int argument);
    static hkQsTransformf* getLocalPose(hkbInternal::lua_State* L, hkbGeneratorOutput* output);
    static void getBoneModelSpaceInternal(int boneIndex, const hkaSkeleton* skeleton,
                                          const hkQsTransformf* pose, hkQsTransformf& transform);

    static int hklua_hkbSetBoneModelSpace(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419f92f0
int hkbLuaBase::hklua_hkbSetBoneModelSpace(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "setBoneModelSpace");
    const LuaOptions* options = getOptions(L);
    hkbGeneratorOutput* output = accessGeneratorOutput(L, options);
    const hkaSkeleton* skeleton = accessSkeleton(L, options);
    const int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, output);
    const hkQsTransformf& boneMS = hkQsTransform_check(L, 2);
    hkQsTransformf* pose = getLocalPose(L, output);

    hkQsTransformf parentMS;
    getBoneModelSpaceInternal(skeleton->m_parentIndices[boneIndex], skeleton, pose, parentMS);
    hkQsTransformf boneLocal;
    boneLocal.setMulInverseMul(parentMS, boneMS);
    pose[boneIndex] = boneLocal;
    return 0;
}
}   // namespace ns_hkbLuaBase_hklua_hkbSetBoneModelSpace

// @f4 0x1419f9540
namespace ns_hkbLuaBase_hklua_hkbGetOldBoneLocalSpace {
// src: PC_PDB_2019 0x1419f9540 (hkbLuaBase::hklua_hkbGetOldBoneLocalSpace, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: pushes the local-space transform of a bone from the character's previous pose output, or the identity
// when that output has no valid pose track.

namespace hkbInternal
{
    struct lua_State;
}

class hkaSkeleton;

// src: Havok (hkQsTransformf)
class hkQsTransformf
{
public:
    float m_translation[4];
    float m_rotation[4];
    float m_scale[4];
};

// The identity transform.  src: Havok (hkQsTransformf::getIdentity)
extern const hkQsTransformf hkQsTransformf_identityStorage_2;

// src: Havok (hkbGeneratorOutput)
class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    // src: Havok (hkbGeneratorOutput::TrackHeader)
    struct TrackHeader
    {
        short m_capacity;          // 00
        short m_numData;           // 02
        short m_dataOffset;        // 04
        short m_elementSizeBytes;  // 06
        float m_onFraction;        // 08
        signed char m_flags;       // 0c
        signed char m_type;        // 0d
    };

    // src: Havok (hkbGeneratorOutput::TrackMasterHeader)
    struct TrackMasterHeader
    {
        int m_numBytes;            // 00
        int m_numTracks;           // 04
        signed char m_unused[8];   // 08
    };

    // src: Havok (hkbGeneratorOutput::Tracks)
    struct Tracks
    {
        TrackMasterHeader m_masterHeader;   // 00
        TrackHeader m_trackHeaders[1];      // 10
    };

    // 0x10: the track holds no valid data.  src: reasoned (the pose is used only when it is clear)
    enum { TRACK_FLAG_INVALID = 0x10 };

    bool isValid(int track) const
    {
        return m_tracks->m_masterHeader.m_numTracks > track
            && !(m_tracks->m_trackHeaders[track].m_flags & TRACK_FLAG_INVALID);
    }

    const hkQsTransformf* getPoseLocal() const
    {
        return (const hkQsTransformf*)((const char*)m_tracks + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }

    Tracks* m_tracks;   // 00
};

// src: Havok (hkbCharacter)
class hkbCharacter
{
public:
    char unk00[0x30];
    hkbGeneratorOutput* m_generatorOutput;   // 30
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbGetOldBoneLocalSpace(hkbInternal::lua_State* L);

    class LuaOptions;

    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const LuaOptions* options);
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const hkbCharacter* character);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int argIndex, const hkaSkeleton* skeleton, bool allowNone, const hkbGeneratorOutput* output);
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& transform);
};

int hkbLuaBase::hklua_hkbGetOldBoneLocalSpace(hkbInternal::lua_State* L)
{
    const LuaOptions* options = getOptions(L);
    const hkbCharacter* character = accessCharacter(L, options);

    if (character->m_generatorOutput->isValid(hkbGeneratorOutput::TRACK_POSE))
    {
        checkNumArgs(L, 1, "getBoneLocalSpace");
        const hkaSkeleton* skeleton = accessSkeleton(L, character);
        int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, 0);
        hkQsTransform_push(L, character->m_generatorOutput->getPoseLocal()[boneIndex]);
    }
    else
    {
        hkQsTransform_push(L, hkQsTransformf_identityStorage_2);
    }
    return 1;
}
}   // namespace ns_hkbLuaBase_hklua_hkbGetOldBoneLocalSpace

// @f4 0x1419f9600
namespace ns_hkbLuaBase_hklua_hkbGetOldBoneModelSpace {
// src: PC_PDB_2019 0x1419f9600 (hkbLuaBase::hklua_hkbGetOldBoneModelSpace, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: pushes the model-space transform of a bone, built from the character's last generator output pose, or
// the identity when that output has no valid pose track.

namespace hkbInternal
{
    struct lua_State;
}

class hkaSkeleton;

// src: Havok (hkQsTransformf)
class hkQsTransformf
{
public:
    float m_translation[4];
    float m_rotation[4];
    float m_scale[4];
};

// The identity transform.  src: Havok (hkQsTransformf::getIdentity)
extern const hkQsTransformf hkQsTransformf_identityStorage_2;

// src: Havok (hkbGeneratorOutput)
class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    // src: Havok (hkbGeneratorOutput::TrackHeader)
    struct TrackHeader
    {
        short m_capacity;          // 00
        short m_numData;           // 02
        short m_dataOffset;        // 04
        short m_elementSizeBytes;  // 06
        float m_onFraction;        // 08
        signed char m_flags;       // 0c
        signed char m_type;        // 0d
    };

    // src: Havok (hkbGeneratorOutput::TrackMasterHeader)
    struct TrackMasterHeader
    {
        int m_numBytes;            // 00
        int m_numTracks;           // 04
        signed char m_unused[8];   // 08
    };

    // src: Havok (hkbGeneratorOutput::Tracks)
    struct Tracks
    {
        TrackMasterHeader m_masterHeader;   // 00
        TrackHeader m_trackHeaders[1];      // 10
    };

    // 0x10: the track holds no valid data.  src: reasoned (the pose is used only when it is clear)
    enum { TRACK_FLAG_INVALID = 0x10 };

    bool isValid(int track) const
    {
        return m_tracks->m_masterHeader.m_numTracks > track
            && !(m_tracks->m_trackHeaders[track].m_flags & TRACK_FLAG_INVALID);
    }

    const hkQsTransformf* getPoseLocal() const
    {
        return (const hkQsTransformf*)((const char*)m_tracks + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }

    Tracks* m_tracks;   // 00
};

// src: Havok (hkbCharacter)
class hkbCharacter
{
public:
    char unk00[0x30];
    hkbGeneratorOutput* m_generatorOutput;   // 30
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbGetOldBoneModelSpace(hkbInternal::lua_State* L);

    class LuaOptions;

    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const LuaOptions* options);
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const hkbCharacter* character);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int argIndex, const hkaSkeleton* skeleton, bool allowNone, const hkbGeneratorOutput* output);
    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static void getBoneModelSpaceInternal(int boneIndex, const hkaSkeleton* skeleton, const hkQsTransformf* poseLocal, hkQsTransformf& boneModelSpace);
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& transform);
};

int hkbLuaBase::hklua_hkbGetOldBoneModelSpace(hkbInternal::lua_State* L)
{
    const LuaOptions* options = getOptions(L);
    const hkbCharacter* character = accessCharacter(L, options);

    if (character->m_generatorOutput->isValid(hkbGeneratorOutput::TRACK_POSE))
    {
        checkNumArgs(L, 1, "getBoneModelSpace");
        const hkaSkeleton* skeleton = accessSkeleton(L, character);
        int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, 0);
        const hkQsTransformf* poseLocal = character->m_generatorOutput->getPoseLocal();
        hklua_error(L, poseLocal != 0, "Local pose is not available.");
        hkQsTransformf boneModelSpace;
        getBoneModelSpaceInternal(boneIndex, skeleton, poseLocal, boneModelSpace);
        hkQsTransform_push(L, boneModelSpace);
    }
    else
    {
        hkQsTransform_push(L, hkQsTransformf_identityStorage_2);
    }
    return 1;
}
}   // namespace ns_hkbLuaBase_hklua_hkbGetOldBoneModelSpace

// @f4 0x1419f9710
namespace ns_hkbLuaBase_hklua_hkbIsBoneValid {
extern void hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbLuaBase_getOptions(uint64_t);
extern uint64_t hkbLuaBase_accessSkeleton_hkbInternal_lua_State_hkbLuaBase_LuaOptions(uint64_t, uint64_t);
extern uint64_t hkbLuaBase_accessGeneratorOutput(uint64_t, uint64_t);
extern uint64_t hkbLuaBase_checkBoneIndexInternal(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_lua_pushboolean(uint64_t, uint64_t);

uint64_t hkbLuaBase_hklua_hkbIsBoneValid(uint64_t argument1)
{
  int value1;
  uint64_t value2;
  uint64_t value3;

  hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char((uint64_t)(argument1), (uint64_t)(1), (uint64_t)("isBoneValid"));
  value2 = hkbLuaBase_getOptions((uint64_t)(argument1));
  value3 = hkbLuaBase_accessGeneratorOutput((uint64_t)(argument1), (uint64_t)(value2));
  value2 = hkbLuaBase_accessSkeleton_hkbInternal_lua_State_hkbLuaBase_LuaOptions((uint64_t)(argument1), (uint64_t)(value2));
  value1 = (int)hkbLuaBase_checkBoneIndexInternal((uint64_t)(argument1), (uint64_t)(1), (uint64_t)(value2), (uint64_t)(0), (uint64_t)(value3));
  hkbInternal_lua_pushboolean((uint64_t)(argument1), (uint64_t)(value1 != -1));
  return 1;
}
}   // namespace ns_hkbLuaBase_hklua_hkbIsBoneValid

// @f4 0x1419f97a0
namespace ns_hkbLuaBase_hklua_hkbFireEvent {
// src: PC_PDB_2019 0x1419f97a0 (hkbLuaBase::hklua_hkbFireEvent, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: looks up the named behavior event and queues it on the context's event queue (or the character's when
// the context has none). Not allowed while the behavior graph is generating.

namespace hkbInternal
{
    struct lua_State;

    const char* luaL_checklstring(lua_State* L, int index, size_t* length);
}

class hkbEventPayload;
class hkbNode;

// src: Havok (hkbEvent)
class hkbEvent
{
public:
    hkbEvent(int id) : m_id(id), m_payload(0), m_sender(0) {}

    int m_id;                     // 00
    hkbEventPayload* m_payload;   // 08
    hkbNode* m_sender;            // 10
};

// src: Havok (hkQueue)
template <class T>
class hkQueue
{
public:
    void enqueue(const T& element);
};

// src: Havok (hkbEventQueue)
class hkbEventQueue : public hkQueue<hkbEvent>
{
};

// src: Havok (hkbWorld)
class hkbWorld
{
public:
    int getEventId(const char* eventName) const;
};

// src: Havok (hkbCharacter)
class hkbCharacter
{
public:
    virtual ~hkbCharacter();

    int m_memSizeAndRefCount;      // 08 hkReferencedObject
    char m_unk10[0x90];
    hkbWorld* m_world;             // a0
    char m_unkA8[0x10];
    hkbEventQueue* m_eventQueue;   // b8
};

// src: Havok (hkbContext)
class hkbContext
{
public:
    hkbEventQueue* getEventQueue() const
    {
        return m_eventQueue ? m_eventQueue : m_character->m_eventQueue;
    }

    hkbCharacter* m_character;     // 00
    void* m_rootBehavior;          // 08
    void* m_behavior;              // 10
    void* m_projectData;           // 18
    hkbEventQueue* m_eventQueue;   // 20
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static int hklua_hkbFireEvent(hkbInternal::lua_State* L);

    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static bool isGenerating(const LuaOptions* options);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const hkbContext* context);
};

// hkbLuaBase::accessBehavior (src: PC_PDB_2019), not bound in the shared symbol map: returns the behavior context.
const hkbContext* hkbLuaBase_accessContext(hkbInternal::lua_State* L, const hkbLuaBase::LuaOptions* options);

int hkbLuaBase::hklua_hkbFireEvent(hkbInternal::lua_State* L)
{
    const char* eventName = hkbInternal::luaL_checklstring(L, 1, 0);
    const LuaOptions* options = getOptions(L);
    hklua_error(L, !isGenerating(options), "Cannot raise events during generate");

    const hkbContext* context = hkbLuaBase_accessContext(L, options);
    const hkbCharacter* character = accessCharacter(L, context);
    int eventId = character->m_world->getEventId(eventName);
    hklua_error(L, eventId >= 0, "Event '%s' not found.", eventName);

    hkbEventQueue* eventQueue = context->getEventQueue();
    eventQueue->enqueue(hkbEvent(eventId));
    return 0;
}
}   // namespace ns_hkbLuaBase_hklua_hkbFireEvent

// @f4 0x1419f9880
namespace ns_hkbLuaBase_hklua_hkbGetHandleEventName {
// src: PC_PDB_2019 0x1419f9880 (hkbLuaBase::hklua_hkbGetHandleEventName, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: pushes the name of the event the script is currently handling, looked up in the behavior's string data.

namespace hkbInternal
{
    struct lua_State;

    void lua_pushstring(lua_State* L, const char* s);
}

class hkbContext;

// src: Havok (hkStringPtr)
class hkStringPtr
{
public:
    enum { OWNED_FLAG = 0x1 };

    const char* cString() const { return (const char*)((size_t)m_stringAndFlag & ~(size_t)OWNED_FLAG); }

    const char* m_stringAndFlag;
};

// src: Havok (hkbEvent)
class hkbEvent
{
public:
    int getId() const { return m_id; }

    int m_id;   // 00
};

// src: Havok (hkbBehaviorGraphStringData)
class hkbBehaviorGraphStringData
{
public:
    virtual ~hkbBehaviorGraphStringData();

    int m_memSizeAndRefCount;      // 08 hkReferencedObject
    hkStringPtr* m_eventNames;     // 10 hkArray<hkStringPtr>
    int m_eventNamesSize;          // 18
    int m_eventNamesCapacity;      // 1c
};

// src: Havok (hkbBehaviorGraphData)
class hkbBehaviorGraphData
{
public:
    virtual ~hkbBehaviorGraphData();

    char m_unk08[0x60];
    hkbBehaviorGraphStringData* m_stringData;   // 68
};

// src: Havok (hkbBehaviorGraph)
class hkbBehaviorGraph
{
public:
    virtual ~hkbBehaviorGraph();

    char m_unk08[0xc0];
    hkbBehaviorGraphData* m_data;   // c8
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static int hklua_hkbGetHandleEventName(hkbInternal::lua_State* L);

    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkbEvent* accessHandleEvent(hkbInternal::lua_State* L, const LuaOptions* options);
};

// hkbLuaBase::accessBehavior overloads (src: PC_PDB_2019), not bound in the shared symbol map.
const hkbContext* hkbLuaBase_accessContext(hkbInternal::lua_State* L, const hkbLuaBase::LuaOptions* options);
hkbBehaviorGraph* hkbLuaBase_accessBehavior(hkbInternal::lua_State* L, const hkbContext* context);

int hkbLuaBase::hklua_hkbGetHandleEventName(hkbInternal::lua_State* L)
{
    const LuaOptions* options = getOptions(L);
    int eventId = accessHandleEvent(L, options)->getId();
    hkbBehaviorGraph* behavior = hkbLuaBase_accessBehavior(L, hkbLuaBase_accessContext(L, options));

    hkbBehaviorGraphData* data = behavior->m_data;
    hklua_error(L, data != 0, "No event names available for this behavior");
    hkbBehaviorGraphStringData* stringData = data->m_stringData;
    hklua_error(L, eventId >= 0 && eventId < stringData->m_eventNamesSize, "Event %d does not exist for this behavior", eventId);

    hkbInternal::lua_pushstring(L, stringData->m_eventNames[eventId].cString());
    return 1;
}
}   // namespace ns_hkbLuaBase_hklua_hkbGetHandleEventName

// @f4 0x1419f9940
namespace ns_hkbLuaBase_hklua_hkbIsNodeActive {
void* hkbInternal_luaL_checklstring(void* obj, int mode, int zero);
void* hkbLuaBase_getOptions(void* obj);
void* hkbLuaBase_accessContext(void* obj, void* arg);
void* hkbLuaBase_accessBehavior(void* obj, void* arg);
bool hkbBehaviorQueryUtils_isNodeActive(void* a, void* b);
void hkbInternal_lua_pushboolean(void* obj, uint8_t flag);

int hkbLuaBase_hklua_hkbIsNodeActive(void* obj)
{
    void* a = hkbInternal_luaL_checklstring(obj, 1, 0);
    void* b = hkbLuaBase_getOptions(obj);
    void* c = hkbLuaBase_accessContext(obj, b);
    void* d = hkbLuaBase_accessBehavior(obj, c);
    bool result = hkbBehaviorQueryUtils_isNodeActive(d, a);
    hkbInternal_lua_pushboolean(obj, result);
    return 1;
}
}   // namespace ns_hkbLuaBase_hklua_hkbIsNodeActive

// @f4 0x1419f9b50
namespace ns_hkbLuaBase_hklua_hkbCastRay {
namespace hkbInternal {
struct lua_State;
}

struct hkbSpatialQueryInterface;

struct hkbSpatialQueryInterfaceVTable {
    void (*destroy)(hkbSpatialQueryInterface*);
    hkBool* (*castRay)(hkbSpatialQueryInterface*, hkBool*, const hkVector4f*, const hkVector4f*, unsigned int, float*,
                       hkVector4f*);
    hkBool* (*castRay_2)(hkbSpatialQueryInterface*, hkBool*, const hkVector4f*, const hkVector4f*, float*, hkVector4f*);
    void (*getNearbyRigidBodies)();
    void (*lock)(hkbSpatialQueryInterface*);
    void (*unlock)(hkbSpatialQueryInterface*);
};

struct hkbSpatialQueryInterface {
    hkbSpatialQueryInterfaceVTable* vftable;
};

extern __declspec(align(16)) float g_vectorfConstants_2_m128_f32_0;
extern const char string_1714[];

extern "C" {
int hkbLuaBase_hklua_error(hkbInternal::lua_State* L, bool condition, const char* message, ...);
const void* hkbLuaBase_getOptions(hkbInternal::lua_State* L);
hkbSpatialQueryInterface* hkbLuaBase_accessQueryInterface(hkbInternal::lua_State* L, const void* options);
void hkbLuaBase_hkBool_push(hkbInternal::lua_State* L, bool value);
void hkbLuaBase_hkReal_push(hkbInternal::lua_State* L, float value);
void hkbLuaBase_hkVector4_push(hkbInternal::lua_State* L, const hkVector4f* value);
hkVector4f* hkbLuaBase_hkVector4_check(hkbInternal::lua_State* L, int index);
int hkbInternal_luaL_checkinteger(hkbInternal::lua_State* L, int index);
int hkbInternal_lua_gettop(hkbInternal::lua_State* L);
}

class hkbLuaBase {
    static int hklua_hkbCastRay(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419f9b50
int hkbLuaBase::hklua_hkbCastRay(hkbInternal::lua_State* L)
{
    hkVector4f* from = hkbLuaBase_hkVector4_check(L, 1);
    hkVector4f* to = hkbLuaBase_hkVector4_check(L, 2);
    hkbLuaBase_hklua_error(L,
                  (_mm_movemask_ps(_mm_cmpord_ps(from->m_quad, from->m_quad)) & 7) == 7 &&
                      (_mm_movemask_ps(_mm_cmpord_ps(to->m_quad, to->m_quad)) & 7) == 7,
                  string_1714);

    int filter = 0;
    if (hkbInternal_lua_gettop(L) == 3)
        filter = hkbInternal_luaL_checkinteger(L, 3);

    const void* options = hkbLuaBase_getOptions(L);
    hkbSpatialQueryInterface* interface = hkbLuaBase_accessQueryInterface(L, options);
    hkVector4f normalWSOut;
    hkBool hit;
    float hitFraction;
    hitFraction = 0.0f;
    normalWSOut.m_quad = *reinterpret_cast<const __m128*>(&g_vectorfConstants_2_m128_f32_0);
    interface->vftable->lock(interface);
    bool didHit = static_cast<bool>(*interface->vftable->castRay(interface, &hit, from, to,
                                                                  static_cast<unsigned int>(filter), &hitFraction,
                                                                  &normalWSOut));
    interface->vftable->unlock(interface);

    hkVector4f hitPosition;
    hitPosition.m_quad = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(to->m_quad, from->m_quad), _mm_set1_ps(hitFraction)),
                                    from->m_quad);
    hkbLuaBase_hkBool_push(L, didHit);
    hkbLuaBase_hkReal_push(L, hitFraction);
    hkbLuaBase_hkVector4_push(L, &normalWSOut);
    hkbLuaBase_hkVector4_push(L, &hitPosition);
    return 4;
}
}   // namespace ns_hkbLuaBase_hklua_hkbCastRay

// @f4 0x1419f9cd0
namespace ns_hkbLuaBase_hklua_hkbGetVariable {
// src: PC_PDB_2019 0x1419f9cd0 (hkbLuaBase::hklua_hkbGetVariable, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: looks up a behavior variable by name (world id, then the behavior's internal id) and pushes its value.

namespace hkbInternal
{
    struct lua_State;

    const char* luaL_checklstring(lua_State* L, int index, size_t* length);
}

class hkClass;
class hkbContext;

// src: Havok (hkbWorld)
class hkbWorld
{
public:
    int getVariableId(const char* variableName) const;
};

// src: Havok (hkbCharacter)
class hkbCharacter
{
public:
    virtual ~hkbCharacter();

    int m_memSizeAndRefCount;      // 08 hkReferencedObject
    char m_unk10[0x90];
    hkbWorld* m_world;             // a0
};

// src: Havok (hkbSymbolIdMap): maps world-wide symbol ids to the ids a behavior graph uses internally.
class hkbSymbolIdMap
{
public:
    // hkBaseObject / hkReferencedObject slots.  src: Havok
    virtual ~hkbSymbolIdMap();
    virtual void __first_virtual_table_function__();
    virtual const hkClass* getClassType() const;
    virtual void calcContentStatistics(void* collector, const hkClass* cls) const;
    virtual void deleteThisReferencedObject() const;

    // src: reasoned (takes the world variable id, returns the behavior's id, negative when not mapped)
    virtual int getInternal(int externalId) const;
};

// src: Havok (hkbBehaviorGraph)
class hkbBehaviorGraph
{
public:
    virtual ~hkbBehaviorGraph();

    char m_unk08[0xf8];
    hkbSymbolIdMap* m_variableIdMap;   // 100 hkRefPtr
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static int hklua_hkbGetVariable(hkbInternal::lua_State* L);

    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const hkbContext* context);
    static void pushVariableValueInternal(hkbInternal::lua_State* L, int variableIndex, const hkbContext& context);
};

// hkbLuaBase::accessBehavior overloads (src: PC_PDB_2019), not bound in the shared symbol map.
const hkbContext* hkbLuaBase_accessContext(hkbInternal::lua_State* L, const hkbLuaBase::LuaOptions* options);
hkbBehaviorGraph* hkbLuaBase_accessBehavior(hkbInternal::lua_State* L, const hkbContext* context);

int hkbLuaBase::hklua_hkbGetVariable(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "getVariable");
    const char* variableName = hkbInternal::luaL_checklstring(L, 1, 0);
    const hkbContext* context = hkbLuaBase_accessContext(L, getOptions(L));

    int variableId = accessCharacter(L, context)->m_world->getVariableId(variableName);
    hklua_error(L, variableId >= 0, "Variable '%s' was not found", variableName);

    int variableIndex = hkbLuaBase_accessBehavior(L, context)->m_variableIdMap->getInternal(variableId);
    hklua_error(L, variableIndex >= 0, "Variable '%s' was not found", variableName);

    pushVariableValueInternal(L, variableIndex, *context);
    return 1;
}
}   // namespace ns_hkbLuaBase_hklua_hkbGetVariable

// @f4 0x1419f9dc0
namespace ns_hkbLuaBase_hklua_hkbSetVariable {
// src: PC_PDB_2019 0x1419f9dc0
// Original source: Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp

namespace hkbInternal
{
    struct lua_State;
    const char* luaL_checklstring(lua_State*, int, unsigned __int64*);
    const char* lua_tolstring(lua_State*, int, unsigned __int64*);
}

class hkbContext;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbWorld;

struct VariableTable
{
    virtual ~VariableTable() {}
    virtual int unused1() = 0;
    virtual int unused2() = 0;
    virtual int unused3() = 0;
    virtual int unused4() = 0;
    virtual int getValue(int) const = 0;
};

class hkbContext
{
public:
    char m_reserved0[0x10];
    hkbContext* m_context;
    char m_reserved1[0xe8];
    VariableTable* m_table;
};

class hkbBehaviorGraph : public hkbContext
{
};

class hkbCharacter
{
public:
    char m_reserved[0xa0];
    hkbWorld* m_world;
};

class hkbWorld
{
public:
    int getVariableId(const char*) const;
};

extern "C" hkbContext* hkbLuaBase_accessBehavior(hkbInternal::lua_State*, const hkbContext*);

class hkbLuaBase
{
public:
    class LuaOptions;

private:
    // src: PC_PDB_2019 0x1419f9dc0
    static int hklua_hkbSetVariable(hkbInternal::lua_State* L);

    static int checkNumArgs(hkbInternal::lua_State*, int, int, const char*);
    static const LuaOptions* getOptions(hkbInternal::lua_State*);
    static const hkbBehaviorGraph* accessBehavior(hkbInternal::lua_State*, const hkbContext*);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State*, const hkbContext*);
    static int hklua_error(hkbInternal::lua_State*, bool, const char*, ...);
    static void setVariableValueInternal(hkbInternal::lua_State*, int, int, int, bool, const hkbContext&);
};

class hkbLuaBase::LuaOptions : public hkbContext
{
};

int hkbLuaBase::hklua_hkbSetVariable(hkbInternal::lua_State* L)
{
    int nArgs = checkNumArgs(L, 2, 3, "setVariable");
    const char* name = hkbInternal::luaL_checklstring(L, 1, 0);
    const LuaOptions* options = getOptions(L);
    const hkbBehaviorGraph* behavior = accessBehavior(L, options);
    const hkbCharacter* character = accessCharacter(L, behavior);
    int variableId = character->m_world->getVariableId(name);
    hklua_error(L, variableId >= 0, "Variable \"%s\" was not found", name);

    hkbContext* context = hkbLuaBase_accessBehavior(L, behavior);
    int value = context->m_table->getValue(variableId);
    hklua_error(L, value >= 0, "Variable \"%s\" was not found", name);

    bool hasValue = true;
    if (nArgs == 3)
    {
        typedef int (*CheckFn)(hkbInternal::lua_State*, int);
        CheckFn check = reinterpret_cast<CheckFn>(&hkbInternal::lua_tolstring);
        hasValue = check(L, 3) != 0;
    }
    setVariableValueInternal(L, variableId, value, 2, hasValue, *behavior);
    return 0;
}
}   // namespace ns_hkbLuaBase_hklua_hkbSetVariable

// @f4 0x1419f9ee0
namespace ns_hkbLuaBase_hklua_hkbGetTimestep {
// addr: 0x1419f9ee0
// src: STRING "getTimestep"; reasoned from the exported Havok Lua binding symbols

struct lua_State;
struct LuaOptions;

void hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(lua_State* L, int numArgs, const char* functionName);
const LuaOptions* hkbLuaBase_getOptions(lua_State* L);
float hkbLuaBase_accessTimestep(lua_State* L, const LuaOptions* options);
void hkbInternal_lua_pushnumber(lua_State* L, float value);

int hkbLuaBase_hklua_hkbGetTimestep(lua_State* L)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(L, 0, "getTimestep");
    hkbInternal_lua_pushnumber(L, hkbLuaBase_accessTimestep(L, hkbLuaBase_getOptions(L)));
    return 1;
}
}   // namespace ns_hkbLuaBase_hklua_hkbGetTimestep

// @f4 0x141a01030
namespace ns_hkbLuaBase_hkQsTransform_tostring {
namespace hkbInternal
{
    struct lua_State;
    const char* lua_pushfstring(lua_State* L, const char* fmt, ...);
}

// src: Havok SDK (hkVector4f holds one __m128; operator() reads a component)
class hkVector4f
{
public:
    float operator()(int i) const { return m_quad.m128_f32[i]; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkbLuaBase
{
private:
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static int hkQsTransform___tostring(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x141a01030
int hkbLuaBase::hkQsTransform___tostring(hkbInternal::lua_State* L)
{
    const hkQsTransformf& t = hkQsTransform_check(L, 1);
    hkbInternal::lua_pushfstring(L, "Translation: %f %f %f  Rotation: %f %f %f %f  Scale: %f %f %f",
        t.m_translation(0), t.m_translation(1), t.m_translation(2),
        t.m_rotation.m_vec(0), t.m_rotation.m_vec(1), t.m_rotation.m_vec(2), t.m_rotation.m_vec(3),
        t.m_scale(0), t.m_scale(1), t.m_scale(2));
    return 1;
}
}   // namespace ns_hkbLuaBase_hkQsTransform_tostring

// @f4 0x141a01130
namespace ns_hkbLuaBase_hkQsTransform_open {
extern uint8_t hkQsTransform_lib_functions[];
extern uint8_t hkQsTransform_lib_members[];
extern void hkbInternal_luaL_newmetatable(uint64_t, uint64_t);
extern void hkbInternal_luaL_register(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_lua_pushstring(uint64_t, uint64_t);
extern void hkbInternal_lua_pushvalue(uint64_t, uint64_t);
extern void hkbInternal_lua_settable(uint64_t, uint64_t);

uint64_t hkbLuaBase_hkQsTransform_open(uint64_t argument1)
{
  hkbInternal_luaL_newmetatable((uint64_t)(argument1), (uint64_t)("Havok.hkQsTransform"));
  hkbInternal_lua_pushstring((uint64_t)(argument1), (uint64_t)("__index"));
  hkbInternal_lua_pushvalue((uint64_t)(argument1), (uint64_t)(0xfffffffe));
  hkbInternal_lua_settable((uint64_t)(argument1), (uint64_t)(0xfffffffd));
  hkbInternal_luaL_register((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(hkQsTransform_lib_members));
  hkbInternal_luaL_register((uint64_t)(argument1), (uint64_t)("hkQsTransform"), (uint64_t)(hkQsTransform_lib_functions));
  return 1;
}
}   // namespace ns_hkbLuaBase_hkQsTransform_open

// @f4 0x141a011b0
namespace ns_hkbLuaBase_hkQsTransform_mul {
extern const char string_1690[];

namespace hkbInternal
{
    struct lua_State;
    int __cdecl luaL_error(lua_State* L, const char* fmt, ...);
}

class hkbLuaBase
{
private:
    static hkQsTransformf& __cdecl hkQsTransform_check(hkbInternal::lua_State* L, int idx);
    static bool __cdecl hkQsTransform_isType(hkbInternal::lua_State* L, int idx);
    static hkQsTransformf& __cdecl hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& val);
    static bool __cdecl hkVector4_isType(hkbInternal::lua_State* L, int idx);
    static hkVector4f& __cdecl hkVector4_check(hkbInternal::lua_State* L, int idx);
    static hkVector4f& __cdecl hkVector4_push(hkbInternal::lua_State* L, const hkVector4f& val);
    static int __cdecl hkQsTransform___mul(hkbInternal::lua_State* L);
};

static inline void mulRotScale(hkQsTransformf& out, const hkQsTransformf& a, const hkQsTransformf* __restrict b)
{
    out.m_rotation.setMul(a.m_rotation, b->m_rotation);
    out.m_scale.setMul(a.m_scale, b->m_scale);
}

// src: PDB 1.10.155
int hkbLuaBase::hkQsTransform___mul(hkbInternal::lua_State* L)
{
    hkQsTransformf& u = hkQsTransform_check(L, 1);
    if (hkQsTransform_isType(L, 2))
    {
        hkQsTransformf tmp;
        const hkQsTransformf* __restrict b = &hkQsTransform_check(L, 2);
        hkVector4f extraTrans;
        extraTrans._setRotatedDir(u.m_rotation, b->m_translation);
        tmp.m_translation.setAdd(u.m_translation, extraTrans);
        mulRotScale(tmp, u, b);
        hkQsTransform_push(L, tmp);
    }
    else if (hkVector4_isType(L, 2))
    {
        hkVector4f v = hkVector4_check(L, 2);
        hkVector4f tmp;
        tmp.setTransformedPos(u, v);
        hkVector4_push(L, tmp);
    }
    else
    {
        hkbInternal::luaL_error(L, string_1690);
    }
    return 1;
}
}   // namespace ns_hkbLuaBase_hkQsTransform_mul

// @f4 0x141a01360
namespace ns_hkbLuaBase_hkQsTransform_div {
// src: PC_PDB_2019 0x141a01360

namespace hkbInternal
{
	struct lua_State;
}

class hkbLuaBase
{
private:
	static hkQsTransformf& __cdecl hkQsTransform_check(hkbInternal::lua_State* L, int idx);
	static hkQsTransformf& __cdecl hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& val);
	static int __cdecl hkQsTransform___div(hkbInternal::lua_State* L);
};

static inline void mulRotScale(hkQsTransformf& out, const hkQsTransformf* __restrict a, const hkQuaternionf& invRot, const hkVector4f& invScale)
{
	out.m_rotation.setMul(a->m_rotation, invRot);
	out.m_scale.setMul(a->m_scale, invScale);
}

int hkbLuaBase::hkQsTransform___div(hkbInternal::lua_State* L)
{
	const hkQsTransformf* __restrict b = &hkQsTransform_check(L, 2);
	const hkQsTransformf* __restrict a = &hkQsTransform_check(L, 1);
	hkQsTransformf tmp;
	tmp.m_translation.setRotatedInverseDir(b->m_rotation, b->m_translation);
	hkVector4f invTrans;
	invTrans.setNeg<4>(tmp.m_translation);
	hkQuaternionf invRot;
	invRot.setInverse(b->m_rotation);
	hkVector4f invScale;
	invScale.setReciprocal(b->m_scale);
	invScale.zeroComponent<3>();
	hkVector4f extraTrans;
	extraTrans._setRotatedDir(a->m_rotation, invTrans);
	tmp.m_translation.setAdd(a->m_translation, extraTrans);
	mulRotScale(tmp, a, invRot, invScale);
	hkQsTransform_push(L, tmp);
	return 1;
}
}   // namespace ns_hkbLuaBase_hkQsTransform_div

// @f4 0x141a01610
namespace ns_hkbLuaBase_hkDebugDisplay_showPoint {
// hkbLuaBase_hkDebugDisplay_showPoint: 306 bytes.
// Real name (PC_PDB_2019): hkbLuaBase::hkDebugDisplay_showPoint
// Declaration: static int hkbLuaBase::hkDebugDisplay_showPoint(hkbInternal::lua_State* L)
// Decorated: ?hkDebugDisplay_showPoint@hkbLuaBase@@CAHPEAUlua_State@hkbInternal@@@Z
// Locals: pos
// Original source file: Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp
// Tag it: // src: PC_PDB_2019 0x141a01610   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141a01610` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace hkbInternal
{
    struct lua_State;

    int lua_gettop(lua_State* L);
    float luaL_checknumber(lua_State* L, int narg);
    int luaL_error(lua_State* L, const char* fmt, ...);
}

using hkbInternal::lua_State;

class hkVector4f;

class hkDebugDisplay
{
public:
    void displayStar(const hkVector4f& position, float scale, unsigned int color, int id, int tag);
};

class hkbLuaBase
{
public:
    static int hkDebugDisplay_showPoint(lua_State* L);

private:
    static hkVector4f& hkVector4_check(lua_State* L, int narg);
};

extern const unsigned int hkColor_BLACK;     // default point color
extern const float real_40000000;            // star size
extern hkDebugDisplay* hkSingleton_hkDebugDisplay_s_instance;        // hkDebugDisplay singleton
extern int hkDebugDisplayProcess_m_tag;                    // debug display tag

// src: PC_PDB_2019 0x141a01610
int hkbLuaBase::hkDebugDisplay_showPoint(lua_State* L)
{
    unsigned int color = hkColor_BLACK;
    __m128 point;

    switch (hkbInternal::lua_gettop(L)) {
    case 2:
        color = (unsigned int)hkbInternal::luaL_checknumber(L, 2);
    case 1:
        point = reinterpret_cast<const __m128&>(hkVector4_check(L, 1));
        break;
    case 4:
        color = (unsigned int)hkbInternal::luaL_checknumber(L, 4);
    case 3:
        {
            float x = hkbInternal::luaL_checknumber(L, 1);
            float y = hkbInternal::luaL_checknumber(L, 2);
            float z = hkbInternal::luaL_checknumber(L, 3);
            point = _mm_setr_ps(x, y, z, 0.0f);
        }
        break;
    default:
        hkbInternal::luaL_error(L, "Error: %s expected %s arguments, found %d.", "hkDebugDisplay.showPoint", "1, 2, 3 or 4", hkbInternal::lua_gettop(L));
        break;
    }

    hkSingleton_hkDebugDisplay_s_instance->displayStar(reinterpret_cast<const hkVector4f&>(point), real_40000000, color | 0xff000000, 0, hkDebugDisplayProcess_m_tag);
    return 1;
}
}   // namespace ns_hkbLuaBase_hkDebugDisplay_showPoint

// @f4 0x141a01750
namespace ns_hkbLuaBase_hkDebugDisplay_showLine {
extern "C" int hkbInternal_lua_gettop(void* L);
extern "C" float hkbInternal_luaL_checknumber(void* L, int idx);
extern "C" int hkbInternal_luaL_error(void* L, const char* fmt, const char* a, const char* b, int n);
extern "C" hkVector4f* hkbLuaBase_hkVector4_check(void* L, int idx);
extern "C" void hkDebugDisplay_displayLine(void* self, const hkVector4f* a, const hkVector4f* b, unsigned int color, int p5, int p6);

extern "C" int hkColor_BLACK;
extern "C" int hkDebugDisplayProcess_m_tag;
extern "C" void* hkSingleton_hkDebugDisplay_s_instance;
extern "C" const char string_1691[];
extern "C" const char string_1692[];
extern "C" const char string_1666[];

// src: PC_PDB_2019 0x141a01750
int hkbLuaBase_hkDebugDisplay_showLine(void* L)
{
    int color = hkColor_BLACK;
    hkVector4f start;
    hkVector4f end;
    int argc = hkbInternal_lua_gettop(L);
    switch (argc)
    {
    case 2:
        start = *hkbLuaBase_hkVector4_check(L, 1);
        end = *hkbLuaBase_hkVector4_check(L, 2);
        break;
    case 3:
        color = (int)(int64_t)hkbInternal_luaL_checknumber(L, 3);
        start = *hkbLuaBase_hkVector4_check(L, 1);
        end = *hkbLuaBase_hkVector4_check(L, 2);
        break;
    case 7:
        color = (int)(int64_t)hkbInternal_luaL_checknumber(L, 7);
    case 6:
    {
        float f1 = hkbInternal_luaL_checknumber(L, 1);
        float f2 = hkbInternal_luaL_checknumber(L, 2);
        float f3 = hkbInternal_luaL_checknumber(L, 3);
        start = hkVector4f(f1, f2, f3, 0.0f);
        float f4 = hkbInternal_luaL_checknumber(L, 4);
        float f5 = hkbInternal_luaL_checknumber(L, 5);
        float f6 = hkbInternal_luaL_checknumber(L, 6);
        end = hkVector4f(f4, f5, f6, 0.0f);
        break;
    }
    default:
    {
        int n = hkbInternal_lua_gettop(L);
        hkbInternal_luaL_error(L, string_1666, string_1692, string_1691, n);
        break;
    }
    }

    unsigned int c = (unsigned int)(color | 0xff000000);
    int v = hkDebugDisplayProcess_m_tag;
    hkDebugDisplay_displayLine(hkSingleton_hkDebugDisplay_s_instance, &start, &end, c, 0, v);
    return 1;
}
}   // namespace ns_hkbLuaBase_hkDebugDisplay_showLine

// @f4 0x141a01c00
namespace ns_hkbBehaviorGraph_setVariableValueQuad_hkQuaternionf {
// hkbBehaviorGraph_setVariableValueQuad_hkQuaternionf: 72 bytes.
// Real name (PC_PDB_2019): hkbBehaviorGraph::setVariableValueQuad<hkQuaternionf>
// Declaration: void hkbBehaviorGraph::setVariableValueQuad<hkQuaternionf>(int externalVariableIndex, hkQuaternionf const& value)
// Decorated: ??$setVariableValueQuad@VhkQuaternionf@@@hkbBehaviorGraph@@QEAAXHAEBVhkQuaternionf@@@Z
// Original source file: Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp
// Tag it: // src: PC_PDB_2019 0x141a01c00   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141a01c00` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

class hkSymbolIdMapBase
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int internalIdFromExternalId(int externalId) const;   // 0x28
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

struct hkbVariableValueSet
{
    char pad00[0x10];
    int* m_indexMapping;                // 0x10
    char pad18[8];
    hkVector4f* m_quadVariableValues;   // 0x20
};

class hkbGenerator
{
public:
    virtual void Slot0();
    char pad[0x88 - 8];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    template <typename T>
    void setVariableValueQuad(int externalVariableIndex, const T& value);

    char pad88[0x100 - 0x88];
    hkSymbolIdMapBase* m_variableIdMap;         // 0x100
    char pad108[0x110 - 0x108];
    hkbVariableValueSet* m_variableValueSet;    // 0x110
};

template <>
// src: PC_PDB_2019 0x141a01c00
void hkbBehaviorGraph::setVariableValueQuad<hkQuaternionf>(int externalVariableIndex, const hkQuaternionf& value)
{
    int internalIndex = m_variableIdMap->internalIdFromExternalId(externalVariableIndex);
    int index = m_variableValueSet->m_indexMapping[internalIndex];
    m_variableValueSet->m_quadVariableValues[index].m_quad = value.m_vec.m_quad;
}
}   // namespace ns_hkbBehaviorGraph_setVariableValueQuad_hkQuaternionf

// @f4 0x141a01ca0
namespace ns_hkbBehaviorGraph_setVariableValueWord_signed_char {
class hkbSymbolIdMap
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int internalIdFromExternalId(int externalId) const;   // 0x28
};

struct hkbVariableInfo
{
    signed char m_min;      // 0x00
    char m_pad[3];
    signed char m_max;      // 0x04
    char m_pad2[3];
};

struct hkbBehaviorGraphData
{
    char pad00[0x50];
    hkbVariableInfo* m_variableInfos;   // 0x50
    int m_numVariableInfos;             // 0x58
};

struct hkbVariableValueSet
{
    char pad00[0x10];
    int* m_wordVariableValues;          // 0x10
};

class hkbGenerator
{
public:
    virtual void Slot0();
    char pad[0x88 - 8];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    template <typename T>
    void setVariableValueWord(int externalVariableIndex, T value, bool clamp);

    char pad88[0xc8 - 0x88];
    hkbBehaviorGraphData* m_data;               // 0xc8
    char padd0[0x100 - 0xd0];
    hkbSymbolIdMap* m_variableIdMap;            // 0x100
    char pad108[0x110 - 0x108];
    hkbVariableValueSet* m_variableValueSet;    // 0x110
};

// src: PC_PDB_2019 0x141a01ca0
template <>
void hkbBehaviorGraph::setVariableValueWord<signed char>(int externalVariableIndex, signed char value, bool clamp)
{
    int internalIndex = m_variableIdMap->internalIdFromExternalId(externalVariableIndex);
    if (clamp && m_data->m_numVariableInfos != 0)
    {
        const hkbVariableInfo& info = m_data->m_variableInfos[internalIndex];
        const signed char minValue = info.m_min;
        const signed char maxValue = info.m_max;
        if (value < minValue)
            value = minValue;
        else if (value > maxValue)
            value = maxValue;
    }
    if (internalIndex != -1)
        m_variableValueSet->m_wordVariableValues[internalIndex] = value;
}
}   // namespace ns_hkbBehaviorGraph_setVariableValueWord_signed_char

// @f4 0x141a01d30
namespace ns_hkbBehaviorGraph_setVariableValueWord_short {
class hkbSymbolIdMap
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int internalIdFromExternalId(int externalId) const;   // 0x28
};

struct hkbVariableInfo
{
    short m_min;            // 0x00
    short m_pad;
    short m_max;            // 0x04
    short m_pad2;
};

struct hkbBehaviorGraphData
{
    char pad00[0x50];
    hkbVariableInfo* m_variableInfos;   // 0x50
    int m_numVariableInfos;             // 0x58
};

struct hkbVariableValueSet
{
    char pad00[0x10];
    int* m_wordVariableValues;          // 0x10
};

class hkbGenerator
{
public:
    virtual void Slot0();
    char pad[0x88 - 8];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    template <typename T>
    void setVariableValueWord(int externalVariableIndex, T value, bool clamp);

    char pad88[0xc8 - 0x88];
    hkbBehaviorGraphData* m_data;               // 0xc8
    char padd0[0x100 - 0xd0];
    hkbSymbolIdMap* m_variableIdMap;            // 0x100
    char pad108[0x110 - 0x108];
    hkbVariableValueSet* m_variableValueSet;    // 0x110
};

// src: PC_PDB_2019 0x141a01d30
template <>
void hkbBehaviorGraph::setVariableValueWord<short>(int externalVariableIndex, short value, bool clamp)
{
    int internalIndex = m_variableIdMap->internalIdFromExternalId(externalVariableIndex);
    if (clamp && m_data->m_numVariableInfos != 0)
    {
        const hkbVariableInfo& info = m_data->m_variableInfos[internalIndex];
        const short minValue = info.m_min;
        const short maxValue = info.m_max;
        if (value < minValue)
            value = minValue;
        else if (value > maxValue)
            value = maxValue;
    }
    if (internalIndex != -1)
        m_variableValueSet->m_wordVariableValues[internalIndex] = value;
}
}   // namespace ns_hkbBehaviorGraph_setVariableValueWord_short

// @f4 0x141a01dc0
namespace ns_hkbBehaviorGraph_setVariableValueWord_int {
struct hkbSymbolIdMap {
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual int getInternal(int external) const;
};
struct hkbVariableBounds { int m_min; int m_max; };
struct hkbBehaviorGraphData {
	char pad[0x50];
	hkbVariableBounds* m_bounds;
	int m_boundsSize;
};
struct hkbVariableValueSet {
	char pad[0x10];
	int* m_words;
};
struct hkbBehaviorGraph {
	char pad0[0xc8];
	hkbBehaviorGraphData* m_data;
	char pad1[0x100 - 0xd0];
	hkbSymbolIdMap* m_variableIdMap;
	char pad2[0x110 - 0x108];
	hkbVariableValueSet* m_variableValueSet;
	template <typename T> void setVariableValueWord(int externalVariableIndex, T value, bool clamp);
};

// src: PC_PDB_2019 0x141a01dc0
template <>
void hkbBehaviorGraph::setVariableValueWord<int>(int externalVariableIndex, int value, bool clamp)
{
	int internalVariableIndex = m_variableIdMap->getInternal(externalVariableIndex);
	if (clamp && m_data->m_boundsSize != 0) {
		const hkbVariableBounds& bounds = m_data->m_bounds[internalVariableIndex];
		value = hkMath::clamp(value, bounds.m_min, bounds.m_max);
	}
	if (internalVariableIndex != -1) {
		m_variableValueSet->m_words[internalVariableIndex] = value;
	}
}
}   // namespace ns_hkbBehaviorGraph_setVariableValueWord_int

// @f4 0x141a01e40
namespace ns_hkbBehaviorGraph_setVariableValueWord_float {
struct hkbSymbolIdMap {
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual int getInternal(int external) const;
};
struct hkbVariableValue {
	int m_value;
	template <typename T> T get() const { union { int i; T t; } u; u.i = m_value; return u.t; }
};
struct hkbVariableBounds { hkbVariableValue m_min; hkbVariableValue m_max; };
struct hkbBehaviorGraphData {
	char pad[0x50];
	hkbVariableBounds* m_bounds;
	int m_boundsSize;
};
struct hkbVariableValueSet {
	char pad[0x10];
	int* m_words;
	template <typename T> void setWord(int i, T v) { union { T t; int w; } u; u.t = v; m_words[i] = u.w; }
};
struct hkbBehaviorGraph {
	char pad0[0xc8];
	hkbBehaviorGraphData* m_data;
	char pad1[0x100 - 0xd0];
	hkbSymbolIdMap* m_variableIdMap;
	char pad2[0x110 - 0x108];
	hkbVariableValueSet* m_variableValueSet;
	template <typename T> void setVariableValueWord(int externalVariableIndex, T value, bool clamp);
};

// src: PC_PDB_2019 0x141a01e40
template <>
void hkbBehaviorGraph::setVariableValueWord<float>(int externalVariableIndex, float value, bool clamp)
{
	int internalVariableIndex = m_variableIdMap->getInternal(externalVariableIndex);
	if (clamp && m_data->m_boundsSize != 0) {
		const hkbVariableBounds& bounds = m_data->m_bounds[internalVariableIndex];
		value = hkMath::clamp(value, bounds.m_min.get<float>(), bounds.m_max.get<float>());
	}
	if (internalVariableIndex != -1) {
		m_variableValueSet->setWord<float>(internalVariableIndex, value);
	}
}
}   // namespace ns_hkbBehaviorGraph_setVariableValueWord_float

// @f4 0x141a01ef0
namespace ns_hkbBehaviorGraph_setVariableValueWord_bool {
class hkbGenerator
{
public:
    virtual ~hkbGenerator();
};

class hkbSymbolIdMap
{
public:
    virtual ~hkbSymbolIdMap();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual int getInternal(int externalId) const;
};

struct hkVariableBounds
{
    int m_min;
    int m_max;
};

struct hkVariableBoundsArray
{
    hkVariableBounds* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbBehaviorGraphData
{
public:
    char pad00[0x50];
    hkVariableBoundsArray m_variableBounds;
};

struct hkWordVariableValues
{
    char pad00[0x10];
    int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbVariableValueSet
{
public:
    hkWordVariableValues m_wordVariableValues;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    char pad08[0xC0];
    hkbBehaviorGraphData* m_data;
    char padD0[0x30];
    hkbSymbolIdMap* m_variableIdMap;
    char pad108[0x8];
    hkbVariableValueSet* m_variableValueSet;
};

// src: PC_PDB_2019 0x141a01ef0
void hkbBehaviorGraph_setVariableValueWord_bool(hkbBehaviorGraph* obj, int externalVariableIndex, bool value, bool clamp)
{
    int internalVariableIndex = obj->m_variableIdMap->getInternal(externalVariableIndex);

    if (clamp && obj->m_data->m_variableBounds.m_size != 0)
    {
        hkVariableBounds* bounds = &obj->m_data->m_variableBounds.m_data[internalVariableIndex];
        bool maxValue = bounds->m_max != 0;
        bool minValue = bounds->m_min != 0;

        if (value < minValue)
            value = minValue;
        else if (value > maxValue)
            value = maxValue;
    }

    if (internalVariableIndex != -1)
        obj->m_variableValueSet->m_wordVariableValues.m_data[internalVariableIndex] = value;
}
}   // namespace ns_hkbBehaviorGraph_setVariableValueWord_bool
