// Functions of Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a9e400
namespace ns_hkMonitorStreamStringMap_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkMonitorStreamStringMap_ctor_void(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkMonitorStreamStringMap_ctor_void

// @f4 0x141a9e420
namespace ns_hkMonitorStreamStringMap_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141a9e420  hkMonitorStreamStringMap::hkMonitorStreamStringMap(hkFinishLoadedObjectFlag f)
struct hkMonitorStreamStringMap_ctor_hkFinishLoadedObjectFlag
{
    hkMonitorStreamStringMap_ctor_hkFinishLoadedObjectFlag();
};

hkMonitorStreamStringMap_ctor_hkFinishLoadedObjectFlag::hkMonitorStreamStringMap_ctor_hkFinishLoadedObjectFlag()
{
}
}   // namespace ns_hkMonitorStreamStringMap_ctor_hkFinishLoadedObjectFlag

// @f4 0x141a9e430
namespace ns_hkMonitorStreamStringMap_StringMap_ctor_void {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor_void(void*);

void* hkMonitorStreamStringMap_StringMap_ctor_void(Object* apArg1)
{
    hkStringPtr_ctor_void(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_hkMonitorStreamStringMap_StringMap_ctor_void

// @f4 0x141a9e460
namespace ns_hkMonitorStreamStringMap_StringMap_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkMonitorStreamStringMap_StringMap_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_hkMonitorStreamStringMap_StringMap_ctor_hkFinishLoadedObjectFlag

// @f4 0x141a9e490
namespace ns_hkMonitorStreamFrameInfo_ctor_void {
extern void hkStringPtr_ctor_char(uint64_t, uint64_t);

int64_t hkMonitorStreamFrameInfo_ctor_void(int64_t argument1)
{
  hkStringPtr_ctor_char((uint64_t)(argument1), (uint64_t)("Unknown Heading"));
  *(uint64_t *)(argument1 + 0xc) = 1;
  *(uint32_t *)(argument1 + 8) = 0;
  *(uint64_t *)(argument1 + 0x20) = 0;
  *(uint32_t *)(argument1 + 0x14) = 0x3f800000;
  *(uint64_t *)(argument1 + 0x18) = 0x3f800000;
  return argument1;
}
}   // namespace ns_hkMonitorStreamFrameInfo_ctor_void

// @f4 0x141a9e4e0
namespace ns_hkMonitorStreamColorTable_findColor {
extern uint64_t hkString_strCasecmp(uint64_t, uint64_t);

uint32_t hkMonitorStreamColorTable_findColor(int64_t argument1,uint64_t argument2)
{
  int value1;
  int value2;
  int64_t value3;

  value2 = 0;
  if (0 < *(int *)(argument1 + 0x18)) {
    value3 = 0;
    do {
      value1 = (int)hkString_strCasecmp((uint64_t)(*(uint64_t *)(value3 + *(int64_t *)(argument1 + 0x10)) &
                            0xfffffffffffffffe), (uint64_t)(argument2));
      if (value1 == 0) {
        return *(uint32_t *)(*(int64_t *)(argument1 + 0x10) + 8 + (int64_t)value2 * 0x10);
      }
      value2 = value2 + 1;
      value3 = value3 + 0x10;
    } while (value2 < *(int *)(argument1 + 0x18));
  }
  return *(uint32_t *)(argument1 + 0x20);
}
}   // namespace ns_hkMonitorStreamColorTable_findColor

// @f4 0x141a9e600
namespace ns_hkMonitorStreamColorTable_setupDefaultColorTable {
extern "C" unsigned int hkColor_MAROON;
extern "C" unsigned int hkColor_DARKRED;
extern "C" unsigned int hkColor_RED;
extern "C" unsigned int hkColor_CRIMSON;
extern "C" unsigned int hkColor_ORCHID;
extern "C" unsigned int hkColor_MEDIUMPURPLE;
extern "C" unsigned int hkColor_BLUE;
extern "C" unsigned int hkColor_MIDNIGHTBLUE;
extern "C" unsigned int hkColor_DARKSLATEBLUE;
extern "C" unsigned int hkColor_CORNFLOWERBLUE;
extern "C" unsigned int hkColor_LIGHTBLUE;
extern "C" unsigned int hkColor_SPRINGGREEN;
extern "C" unsigned int hkColor_SEAGREEN;
extern "C" unsigned int hkColor_LIMEGREEN;
extern "C" unsigned int hkColor_DARKGREEN;
extern "C" unsigned int hkColor_GREEN;
extern "C" unsigned int hkColor_FORESTGREEN;
extern "C" unsigned int hkColor_DARKSEAGREEN;
extern "C" unsigned int hkColor_LIGHTGREEN;
extern "C" unsigned int hkColor_PALEGREEN;
extern "C" unsigned int hkColor_BEIGE;
extern "C" unsigned int hkColor_OLIVE;
extern "C" unsigned int hkColor_YELLOW;
extern "C" unsigned int hkColor_DARKKHAKI;
extern "C" unsigned int hkColor_KHAKI;
extern "C" unsigned int hkColor_PALEGOLDENROD;
extern "C" unsigned int hkColor_WHEAT;
extern "C" unsigned int hkColor_GOLD;
extern "C" unsigned int hkColor_ORANGE;
extern "C" unsigned int hkColor_TAN;
extern "C" unsigned int hkColor_DARKORANGE;
extern "C" unsigned int hkColor_PINK;
extern "C" unsigned int hkColor_BROWN;
extern "C" unsigned int hkColor_GREY25;

struct hkMonitorStreamColorTable {
    void addColor(const char* name, unsigned int color);
    void setupDefaultColorTable();
};

// src: PC_PDB_2019 0x141a9e600
void hkMonitorStreamColorTable::setupDefaultColorTable() {
    addColor("Physics 2012", hkColor_GREY25);
    addColor("NarrowPhase", hkColor_CORNFLOWERBLUE);
    addColor("Broadphase", hkColor_BLUE);
    addColor("3AxisSweep", hkColor_MIDNIGHTBLUE);
    addColor("WaitForExport", hkColor_DARKSLATEBLUE);
    addColor("SplitIsle", hkColor_BROWN);
    addColor("PostCollide", hkColor_BEIGE);
    addColor("Maintenance", hkColor_YELLOW);
    addColor("InterIsland", hkColor_YELLOW);
    addColor("PendingOps", hkColor_YELLOW);
    addColor("ConstraintCallbacks", hkColor_YELLOW);
    addColor("SingleObj", hkColor_TAN);
    addColor("TOIs", hkColor_GOLD);
    addColor("PostSimCB", hkColor_WHEAT);
    addColor("Integrate", hkColor_GREEN);
    addColor("Actions", hkColor_SPRINGGREEN);
    addColor("SetupJobs", hkColor_LIMEGREEN);
    addColor("BuildJacTask", hkColor_SEAGREEN);
    addColor("BuildAccumulators", hkColor_OLIVE);
    addColor("BuildJacobians", hkColor_FORESTGREEN);
    addColor("Solver", hkColor_PALEGREEN);
    addColor("Solve", hkColor_PALEGREEN);
    addColor("IntegrateMotions", hkColor_LIGHTGREEN);
    addColor("SolverExport", hkColor_DARKSEAGREEN);
    addColor("GetNextJob", hkColor_DARKRED);
    addColor("GetNextTask", hkColor_DARKRED);
    addColor("FinishJob", hkColor_DARKRED);
    addColor("FinishTask", hkColor_DARKRED);
    addColor("FinishJobAndGetNext", hkColor_DARKRED);
    addColor("FinishTaskAndGetNext", hkColor_DARKRED);
    addColor("WaitForSignal", hkColor_MAROON);
    addColor("WaitForTasks", hkColor_MAROON);
    addColor("LockQueue", hkColor_RED);
    addColor("CriticalLock", hkColor_CRIMSON);
    addColor("hkSpuMoppRaycastQuery", hkColor_MEDIUMPURPLE);
    addColor("VehicleManager", hkColor_PALEGOLDENROD);
    addColor("Vehicle", hkColor_WHEAT);
    addColor("VehicleJob", hkColor_DARKKHAKI);
    addColor("ApplyVehicleForces", hkColor_KHAKI);
    addColor("Physics", 0xffffb300);
    addColor("PreCollide", hkColor_BEIGE);
    addColor("DispatchCommands", hkColor_GOLD);
    addColor("PostCollideEvent", hkColor_WHEAT);
    addColor("BroadPhase", hkColor_BLUE);
    addColor("NarrowPhase", hkColor_CORNFLOWERBLUE);
    addColor("2ndRoundNarrowPhase", hkColor_CORNFLOWERBLUE);
    addColor("PrepareConstraints", hkColor_LIMEGREEN);
    addColor("BuildConstraintJacobians", hkColor_LIMEGREEN);
    addColor("PreSolve", hkColor_OLIVE);
    addColor("Solve", hkColor_PALEGREEN);
    addColor("SolveConstraints", hkColor_LIGHTGREEN);
    addColor("SubIntegrate", hkColor_LIMEGREEN);
    addColor("UpdateBodies", hkColor_DARKSEAGREEN);
    addColor("PostSolve", hkColor_OLIVE);
    addColor("PostSimulateEvent", hkColor_WHEAT);
    addColor("WaitForMainThread", hkColor_DARKRED);
    addColor("WaitForWorkerThreads", hkColor_DARKRED);
    addColor("WaitForOtherTasks", hkColor_DARKRED);
    addColor("ReleaseSemaphore", hkColor_MEDIUMPURPLE);
    addColor("ReleaseSemaphore_1", hkColor_MEDIUMPURPLE);
    addColor("ReleaseSemaphore_2", hkColor_MEDIUMPURPLE);
    addColor("ReleaseSemaphore_3", hkColor_MEDIUMPURPLE);
    addColor("ReleaseSemaphore_4", hkColor_MEDIUMPURPLE);
    addColor("ReleaseSemaphore_5+", hkColor_MEDIUMPURPLE);
    addColor("hkaQuantizedSampleAndCombineJob", hkColor_ORCHID);
    addColor("SampleAndBlend", hkColor_MEDIUMPURPLE);
    addColor("hkaCpuSampleAnimationJob", hkColor_YELLOW);
    addColor("hkaCpuSampleAndCombineJob", hkColor_PALEGREEN);
    addColor("SpuAnim", hkColor_LIGHTBLUE);
    addColor("Cloth", hkColor_MEDIUMPURPLE);
    addColor("Simulate", hkColor_LIGHTGREEN);
    addColor("Accumulate Actions", hkColor_SPRINGGREEN);
    addColor("Collide", hkColor_DARKGREEN);
    addColor("Collide And Solve", hkColor_DARKGREEN);
    addColor("Input Conversion", hkColor_PINK);
    addColor("Output Conversion", hkColor_PINK);
    addColor("Mesh Mesh Deform", hkColor_LIGHTBLUE);
    addColor("Mesh Bone Deform", hkColor_LIGHTBLUE);
    addColor("Skin", hkColor_BLUE);
    addColor("Gather All Vertices", hkColor_YELLOW);
    addColor("Gather Some Vertices", hkColor_YELLOW);
    addColor("Copy Vertices", hkColor_YELLOW);
    addColor("Recalculate Some Normals", hkColor_ORANGE);
    addColor("Recalculate All Normals", hkColor_ORANGE);
    addColor("Update Some Vertex Frames (N)", hkColor_ORANGE);
    addColor("Update Some Vertex Frames (T)", hkColor_DARKORANGE);
    addColor("Update Some Vertex Frames (TB)", hkColor_DARKORANGE);
    addColor("Update All Vertex Frames (N)", hkColor_ORANGE);
    addColor("Update All Vertex Frames (T)", hkColor_DARKORANGE);
    addColor("Update All Vertex Frames (TB)", hkColor_DARKORANGE);
}
}   // namespace ns_hkMonitorStreamColorTable_setupDefaultColorTable

// @f4 0x141a9edd0
namespace ns_hkMonitorStreamAnalyzer_ctor {
// src: PC_PDB_2019 0x141a9edd0
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerDebugAllocator_s_alloc; // hkContainerDebugAllocator::s_alloc
extern float hkMonitorStreamAnalyzer_g_lastFrameTime;             // last frame time (microseconds)

struct hkResult
{
    hkResult(int e) : m_enum(e) {}
    int m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

template <class T> class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkResult reserve(int n, hkMemoryAllocator& alloc)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return hkResult(0);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkMonitorStreamFrameInfo;

class hkMonitorStreamAnalyzer
{
public:
    hkMonitorStreamAnalyzer(int memorySize, int numThreads, int numSpus);
    void resetNumThreads(int numThreads, int numSpus);
    hkArray<hkArray<hkMonitorStreamFrameInfo> > m_frameInfos; // +0x00
    hkArray<char> m_data;                                     // +0x10
    int m_numThreads;
    int m_numSpus;
    const char* m_nodeIdForFrameOverview;                     // +0x28
};

hkMonitorStreamAnalyzer::hkMonitorStreamAnalyzer(int memorySize, int numThreads, int numSpus)
{
    hkMonitorStreamAnalyzer_g_lastFrameTime = 16666.6f;
    m_data.reserve(memorySize, hkContainerDebugAllocator_s_alloc);
    m_nodeIdForFrameOverview = "Physics 2012";
    resetNumThreads(numThreads, numSpus);
}
}   // namespace ns_hkMonitorStreamAnalyzer_ctor

// @f4 0x141a9ee80
namespace ns_hkMonitorStreamAnalyzer_captureFrameDetails {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkStringPtr_operator_assign_hkStringPtr(__int64, __int64);
void hkArrayUtil_reserveMore(__int64, __int64, int);
void hkString_memCpy(__int64, __int64, int);
void hkMonitorStreamFrameInfo_ctor_void(__int64);

__int64 hkMonitorStreamAnalyzer_captureFrameDetails(__int64 obj, __int64 obj2, __int64 value, __int64 value2, __int64 obj3)
{
    unsigned int value3 = (unsigned int)*(int*)((char*)obj + 0x1c) & 1073741823;
    unsigned int value4 = (unsigned int)value2 - (unsigned int)value;
    if ((int)(value3 - *(int*)((char*)obj + 0x18)) < (int)value4) {
        *(unsigned char*)obj2 = 0;
        return obj2;
    }
    __int64 ptr = ((__int64)*(int*)((char*)obj3 + 0x1c) << 4) + *(__int64*)obj;
    if (*(int*)((char*)ptr + 8) == (int)((unsigned int)*(int*)((char*)ptr + 0xc) & 1073741823)) {
        hkArrayUtil_reserveMore((__int64)hkContainerHeapAllocator_s_alloc, ptr, 40);
    }
    __int64 value5 = *(int*)((char*)ptr + 8);
    __int64 value6 = *(__int64*)ptr + ((value5 + (value5 << 2)) << 3);
    if (value6 != 0) {
        hkMonitorStreamFrameInfo_ctor_void(value6);
    }
    __int64 value7 = *(int*)((char*)ptr + 8);
    __int64 ptr2 = *(__int64*)ptr + ((value7 + (value7 << 2)) << 3);
    unsigned int value8 = (unsigned int)value7 + 1;
    __int64 value9 = ptr2;
    *(int*)((char*)ptr + 8) = value8;
    hkStringPtr_operator_assign_hkStringPtr(value9, obj3);
    unsigned int value10 = *(int*)((char*)obj3 + 8);
    unsigned int value11 = value4;
    *(int*)((char*)ptr2 + 8) = value10;
    *(int*)((char*)ptr2 + 0xc) = (unsigned int)*(int*)((char*)obj3 + 0xc);
    *(int*)((char*)ptr2 + 0x10) = (unsigned int)*(int*)((char*)obj3 + 0x10);
    *(int*)((char*)ptr2 + 0x14) = (unsigned int)*(int*)((char*)obj3 + 0x14);
    *(int*)((char*)ptr2 + 0x18) = (unsigned int)*(int*)((char*)obj3 + 0x18);
    *(int*)((char*)ptr2 + 0x1c) = (unsigned int)*(int*)((char*)obj3 + 0x1c);
    *(int*)((char*)ptr2 + 0x20) = (unsigned int)*(int*)((char*)obj3 + 0x20);
    *(int*)((char*)ptr2 + 0x24) = (unsigned int)*(int*)((char*)obj3 + 0x24);
    unsigned int value12 = *(int*)((char*)obj + 0x18);
    *(int*)((char*)ptr2 + 0x20) = value12;
    *(int*)((char*)ptr2 + 0x24) = value12 + value4;
    __int64 value13 = *(int*)((char*)obj + 0x18);
    unsigned int value14 = (unsigned int)value13 + value4;
    __int64 value15 = value13 + *(__int64*)((char*)obj + 0x10);
    *(int*)((char*)obj + 0x18) = value14;
    hkString_memCpy(value15, value, value11);
    *(unsigned char*)obj2 = 1;
    return obj2;
}
}   // namespace ns_hkMonitorStreamAnalyzer_captureFrameDetails

// @f4 0x141a9efd0
namespace ns_hkMonitorStreamAnalyzer_resetNumThreads {
// Changing the number of monitored threads: resize the per-thread frame info lists, store the thread and SPU counts
// and reset the analyzer.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hkMonitorStreamFrameInfo
{
    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    int m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

class hkMonitorStreamAnalyzer
{
public:
    void resetNumThreads(int numThreads, int numSpus);
    void reset();

    hkArray<hkArray<hkMonitorStreamFrameInfo, ContainerHeap>, ContainerHeap> m_frameInfos;
    hkArray<char, ContainerHeap> m_data;
    int m_numThreads;
    int m_numSpus;
    const char* m_nodeIdForFrameOverview;
};

// src: PC_PDB_2019 0x141a9efd0
void hkMonitorStreamAnalyzer::resetNumThreads(int numThreads, int numSpus)
{
    m_frameInfos.setSize(numThreads + numSpus);
    m_numSpus = numSpus;
    m_numThreads = numThreads;
    reset();
}
}   // namespace ns_hkMonitorStreamAnalyzer_resetNumThreads

// @f4 0x141aa1ca0
namespace ns_hkMonitorStreamAnalyzer_extractStringMap {
// Havok 2014.1 hkMonitorStream.h
class hkMonitorStream
{
	public:
		typedef hkUint32 TimerValue;

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue m_time0;
			TimerValue m_time1;
		};

		struct TimerBeginListCommand : public hkMonitorStream::TimerCommand
		{
			const char* m_nameOfFirstSplit;
		};

		struct TimerBeginObjectNameCommand : public hkMonitorStream::TimerCommand
		{
			const char* m_objectName;
		};

		struct MemoryCommand : public hkMonitorStream::Command
		{
			void* m_ptr;
			int m_sizeAndFlags;
		};
};

// Havok 2014.1 hkMonitorStreamAnalyzer.h
class hkMonitorStreamAnalyzer
{
	public:
		static void __cdecl extractStringMap( const char* frameStart, const char* frameEnd, hkPointerMap<const void*, const char*>& map );
};

// src: PC_PDB_2019 0x141aa1ca0
void hkMonitorStreamAnalyzer::extractStringMap( const char* frameStart, const char* frameEnd, hkPointerMap<const void*, const char*>& map )
{
	const char* current = frameStart;
	while ( current < frameEnd )
	{
		const hkMonitorStream::Command* command = reinterpret_cast<const hkMonitorStream::Command*>( current );
		if ( hkUlong( command->m_commandAndMonitor ) <= 0xff )
		{
			current += sizeof(hkUint32);
			continue;
		}

		map.insert( command->m_commandAndMonitor, command->m_commandAndMonitor );

		switch ( command->m_commandAndMonitor[0] )
		{
			case 'T':
			case 'E':
			case 'S':
			case 'M':
			case 'R':
			case 'l':
			{
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'L':
			case 'O':
			{
				const hkMonitorStream::TimerBeginListCommand* com = reinterpret_cast<const hkMonitorStream::TimerBeginListCommand*>( current );
				map.insert( com->m_nameOfFirstSplit, com->m_nameOfFirstSplit );
				current += sizeof(hkMonitorStream::TimerBeginListCommand);
				break;
			}
			case 'W':
			{
				current += sizeof(hkMonitorStream::MemoryCommand);
				break;
			}
			case 'N':
			case 'P':
			case 'p':
			case 'Y':
			{
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			default:
			{
				return;
			}
		}
	}
}
}   // namespace ns_hkMonitorStreamAnalyzer_extractStringMap

// @f4 0x141aa2600
namespace ns_hkMonitorStreamAnalyzer_writeStatisticsDetailsToTga {
// Source: disassembly of 0x141aa2600 and 0x141aa2110 + Havok 2014.1 SDK header hkMonitorStreamAnalyzer.h (class layouts)
// and hkPlanarPrelude.h (hkArray, hkPointerMap, hkAllocate, hkMemoryRouter).

struct hkMonitorStreamFrameInfo;
struct hkMonitorStreamColorTable;

// hkString::memSet (hkString.h); the shared map has no name for its address.
void hkString_memSet(void* dst, const int c, int nBytes);

// File-local helper of the analyzer's object file: writes the picture as an uncompressed 32-bit TGA.
bool saveToTGA(int* textureData, hkOstream& s, int width, int height);

// Havok 2014.1 hkMonitorStreamAnalyzer.h
class hkMonitorStreamAnalyzer
{
	public:
		struct ThreadDrawInput
		{
			hkInt32 m_frameStart;
			hkInt32 m_numFrames;
			hkInt32 m_heightPerThread;
			hkInt32 m_gapBetweenThreads;
			hkInt32 m_gapBetweenFrames;
			hkInt32 m_outputPixelWidth;
			hkReal m_limitFrameTime;
			hkReal m_limitStartTime;
			hkBool m_warnAboutMissingTimers;
			struct hkMonitorStreamColorTable* m_colorTable;
		};

		// HK_MAX_NUM_THREADS in this build: m_children sits at +0x60 in the disassembly.
		enum { NUM_VALUES = 12 };

		struct Node
		{
			hkReal						m_value[NUM_VALUES];
			hkUint32					m_count[NUM_VALUES];
			hkArray<struct Node*>		m_children;
		};

		struct SampleInfo
		{
			hkReal m_maxSampleTime;
		};

		static void __cdecl getTimerLimits( const hkArrayBase<Node*>& nodeList, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, hkReal& maxFrameTime, hkArray<hkReal>& startTimes);
		static void __cdecl writeStatisticsDetailsToTexture( const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, int*& textureData, int& height, SampleInfo* sampleInfo = 0 );
		static void __cdecl writeStatisticsDetailsToTga( const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, hkOstream& outStream, SampleInfo* sampleInfo = 0 );
};

// File-local helpers of the analyzer's object file; the shared map has no names for them.
// Draws the frame number at the left edge of a frame row.
extern "C" void drawNumber_hkMonitorStreamAnalyzer(int frameIndex, int y, int pixelWidth, int* pixels);  // src: reasoned (signature from the call site)
// Draws one thread's timers for one frame.  // src: reasoned (signature from the call site; map key/value types not known)
extern "C" void drawStatistics_hkMonitorStreamAnalyzer(const hkMonitorStreamFrameInfo* frameInfo, int frameIndex, const hkArray<hkMonitorStreamAnalyzer::Node*>& frames,
	int* pixels, int heightPerThread, hkMonitorStreamColorTable* colorTable, int pixelWidth, int drawWidth,
	hkReal maxFrameTime, hkReal startTime, hkPointerMap<const char*, int>& unknownTimers);

// Builds the timer picture: one row per thread per frame, a frame number column when there is more than one
// frame, red millisecond lines and green 60 Hz lines.
// @f4-second-body 0x141aa2110
void __cdecl hkMonitorStreamAnalyzer::writeStatisticsDetailsToTexture( const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, int*& textureData, int& height, SampleInfo* sampleInfo )
{
	const int numThreads = nodes.getSize();
	if ( numThreads < 1 )
	{
		return;
	}

	hkArray<hkReal> startTimes;
	// Q14: the limit is read in its own scope and copied out; this gives the game's stack slots and keeps the copy in a register.
	hkReal frameTime;
	{
		hkReal maxFrameTime = -1.0f;
		getTimerLimits( nodes, input, frameInfos, maxFrameTime, startTimes );
		frameTime = maxFrameTime;
	}

	int numFrames = input.m_numFrames;
	if ( numFrames > frameInfos[0].getSize() - input.m_frameStart )
	{
		numFrames = frameInfos[0].getSize() - input.m_frameStart;
	}
	const int endFrame = input.m_frameStart + numFrames;
	const int threadHeight = input.m_heightPerThread + input.m_gapBetweenThreads;
	const int totalHeight = ( threadHeight * numThreads + input.m_gapBetweenFrames ) * numFrames;
	int y = totalHeight;
	const int labelWidth = ( numFrames > 1 ) ? 32 : 0;
	const int drawWidth = input.m_outputPixelWidth - labelWidth;

	const int numPixels = ( input.m_outputPixelWidth + 1 ) * totalHeight;
	textureData = hkAllocate<int>( numPixels, HK_MEMORY_CLASS_MONITOR );
	height = totalHeight;
	hkString_memSet( textureData, 0, numPixels * sizeof(int) );

	if ( sampleInfo )
	{
		sampleInfo->m_maxSampleTime = frameTime;
	}

	hkPointerMap<const char*, int> unknownTimers;

	for ( int f = input.m_frameStart; f < endFrame; f++ )
	{
		y -= input.m_gapBetweenFrames;
		if ( numFrames > 1 )
		{
			drawNumber_hkMonitorStreamAnalyzer( f, y, input.m_outputPixelWidth, textureData + ( y - threadHeight ) * input.m_outputPixelWidth );
		}

		for ( int t = 0; t < numThreads; t++ )
		{
			y -= threadHeight;
			int* pixels = textureData + ( input.m_outputPixelWidth * y + labelWidth );
			drawStatistics_hkMonitorStreamAnalyzer( frameInfos[t].begin(), f, nodes[t]->m_children, pixels, input.m_heightPerThread, input.m_colorTable,
				input.m_outputPixelWidth, drawWidth, frameTime, startTimes[f - input.m_frameStart], unknownTimers );
		}
	}

	const int startTimeMs = (int)input.m_limitStartTime;
	const hkReal invFrameTime = 1.0f / frameTime;
	const hkReal pixelsPerMs = hkReal( drawWidth * 1000 ) * invFrameTime;
	const int offset = (int)( hkReal( startTimeMs % 1000 ) * 0.001f * pixelsPerMs );

	if ( pixelsPerMs > 5.0f )
	{
		int ms = 0;
		for ( int x = labelWidth - offset; x < input.m_outputPixelWidth; x = (int)( ms * pixelsPerMs ) - offset + labelWidth )
		{
			if ( x >= 0 )
			{
				for ( int py = 0; py < totalHeight; py++ )
				{
					textureData[ py * input.m_outputPixelWidth + x ] = 0xff0000ff;
				}
			}
			ms++;
		}
	}

	const int pixelsPer60Hz = (int)( hkReal( drawWidth * 16666 ) * invFrameTime );
	if ( pixelsPer60Hz > 0 )
	{
		for ( int x = labelWidth - offset; x < input.m_outputPixelWidth; x += pixelsPer60Hz )
		{
			if ( x >= 0 )
			{
				for ( int py = 0; py < totalHeight; py++ )
				{
					textureData[ py * input.m_outputPixelWidth + x ] = 0xff00ff00;
					textureData[ py * input.m_outputPixelWidth + x + 1 ] = 0xff00ff00;
				}
			}
		}
	}

	if ( input.m_warnAboutMissingTimers )
	{
		for ( hkPointerMap<const char*, int>::Iterator it = unknownTimers.getIterator(); unknownTimers.isValid( it ); it = unknownTimers.getNext( it ) )
		{
		}
	}
}

// src: PC_PDB_2019 0x141aa2600
void __cdecl hkMonitorStreamAnalyzer::writeStatisticsDetailsToTga( const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, hkOstream& outStream, SampleInfo* sampleInfo )
{
	int* textureData = 0;
	int height = 0;
	writeStatisticsDetailsToTexture( nodes, input, frameInfos, textureData, height, sampleInfo );
	if ( textureData )
	{
		saveToTGA( textureData, outStream, input.m_outputPixelWidth, height );
		hkMemoryRouter::easyFree( hkMemoryRouter::getInstance().heap(), textureData );
	}
}
}   // namespace ns_hkMonitorStreamAnalyzer_writeStatisticsDetailsToTga

// @f4 0x141aa4460
namespace ns_printSingleNodeValues {
// src: PC_PDB_2019 0x141aa4460
// Havok/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp

struct hkOstream {
    void printf(const char* fmt, ...);
};

namespace hkString {
int snprintf(char* buffer, int count, const char* fmt, ...);
}

struct hkMonitorNode {
    float m_samples[12];
    unsigned int m_counts[12];
    char m_reserved[0x20];
    const char* m_name;
};

extern "C" {
extern const char string_1890[];
extern const char string_1891[];
extern const char string_1892[];
extern const char string_1893[];
extern const char string_1894[];
extern const char string_35[];
}

void printSingleNodeValues(hkOstream* outstream, float maxMem, const hkMonitorNode* node)
{
    char buffer[248];
    unsigned int maxCount = 0;
    for (int k = 12; k != 0; --k) {
        unsigned int count = node->m_counts[12 - k];
        if (count != 0 && count > maxCount) {
            maxCount = count;
        }
    }

    if (maxMem > 0.0f) {
        hkString::snprintf(buffer, 200, string_1891, node->m_name, maxCount,
                           node->m_samples[1] * 100.0f / maxMem);
    } else {
        hkString::snprintf(buffer, 200, string_1892, node->m_name, maxCount);
    }
    outstream->printf(string_1893, buffer, string_1890);

    for (int i = 0; i < 12; ++i) {
        if (node->m_counts[i] != 0) {
            outstream->printf(string_1894, node->m_samples[i]);
        }
    }
    outstream->printf(string_35);
}
}   // namespace ns_printSingleNodeValues

// @f4 0x141aa4880
namespace ns_getNodeAtSample {
struct hkMonitorStreamAnalyzer
{
    struct Node
    {
        float m_value[12];                  // 0x00
        unsigned int m_count[12];           // 0x30
        char m_children[0x10];              // 0x60
        double m_absoluteStartTime;         // 0x70
    };
};

hkMonitorStreamAnalyzer::Node* findChildNode(hkMonitorStreamAnalyzer::Node* node, double sampleTime, int absoluteTimeIndex);

// src: PC_PDB_2019 0x141aa4880
hkMonitorStreamAnalyzer::Node* getNodeAtSample(hkMonitorStreamAnalyzer::Node* currentNode, hkMonitorStreamAnalyzer::Node* lastHit, double sampleTime, int absoluteTimeIndex)
{
    if (lastHit)
    {
        if ((double)lastHit->m_value[absoluteTimeIndex] + lastHit->m_absoluteStartTime >= sampleTime)
            currentNode = lastHit;
    }
    while (currentNode)
    {
        hkMonitorStreamAnalyzer::Node* child = findChildNode(currentNode, sampleTime, absoluteTimeIndex);
        if (!child)
            break;
        currentNode = child;
    }
    return currentNode;
}
}   // namespace ns_getNodeAtSample

// @f4 0x141aa4900
namespace ns_outputStatsForFrame {
struct MonitorNode;

struct NodeArray {
  MonitorNode** m_data;
  int m_size;
  int m_capacityAndFlags;

  int getSize() const { return m_size; }
  MonitorNode*& operator[](int i) { return m_data[i]; }
  MonitorNode*& back() { return m_data[m_size - 1]; }
  void pushBack(MonitorNode* node);
};

struct MonitorNode {
  float m_value[24];
  NodeArray m_children;
  double m_absoluteStartTime;
  uint8_t m_pad78[0x18];
  uint16_t m_type;
};

extern double real_3ff0000000000000;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(void*, void*, int);
extern MonitorNode* getNodeAtSample_hkMonitorStreamAnalyzer(MonitorNode*, MonitorNode*, double, int);

inline void NodeArray::pushBack(MonitorNode* node) {
  if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
    hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(MonitorNode*));
  }
  m_data[m_size++] = node;
}

void outputStatsForFrame_hkMonitorStreamAnalyzer(MonitorNode* rootNode, float frameStartTime, float sampleInterval, int numSamples, NodeArray& outputNodes, int valueIndex) {
  MonitorNode* firstNode = rootNode->m_children[0];
  int i = 0;
  while (firstNode && firstNode->m_type == 2) {
    i++;
    if (i >= rootNode->m_children.getSize()) {
      firstNode = 0;
      break;
    }
    firstNode = rootNode->m_children[i];
  }

  MonitorNode* lastNode = rootNode->m_children.back();
  int j = rootNode->m_children.getSize() - 1;
  while (lastNode && lastNode->m_type == 2) {
    j--;
    if (j < 0) {
      return;
    }
    lastNode = rootNode->m_children[j];
  }

  if (!lastNode || !firstNode) {
    return;
  }

  double startTime = firstNode->m_absoluteStartTime - (double)frameStartTime;
  double currentTime = 0.0;
  while (numSamples != 0 && currentTime < startTime) {
    currentTime += (double)sampleInterval;
    outputNodes.pushBack(0);
    numSamples--;
  }

  double endTime = ((double)lastNode->m_value[valueIndex] + lastNode->m_absoluteStartTime) - (double)frameStartTime;
  rootNode->m_absoluteStartTime = firstNode->m_absoluteStartTime;
  rootNode->m_value[valueIndex] = (float)(((double)frameStartTime + endTime - rootNode->m_absoluteStartTime) + real_3ff0000000000000);

  MonitorNode* lastFound = 0;
  while (numSamples != 0 && currentTime < endTime) {
    lastFound = getNodeAtSample_hkMonitorStreamAnalyzer(rootNode, lastFound, (double)frameStartTime + currentTime, valueIndex);
    if (lastFound) {
      outputNodes.pushBack(lastFound);
    }
    currentTime += (double)sampleInterval;
    numSamples--;
  }
}
}   // namespace ns_outputStatsForFrame

// @f4 0x141aa4b30
namespace ns_saveToTGA {
extern "C" void hkString_memSet(void* buffer, uint32_t value, uint32_t size);
extern "C" void hkOstream_write(void* destination, void* source, uint32_t count);

bool saveToTGA_int_hkOstream_int_int(void* output, void* state, uint32_t width, uint32_t height)
{
    char header[0x12];
    hkString_memSet(header, 0, 0x12);
    header[2] = 2;
    *(uint16_t*)(header + 0xe) = (uint16_t)height;
    *(uint16_t*)(header + 0xc) = (uint16_t)width;
    header[0x10] = 0x20;
    hkOstream_write(state, header, 0x12);
    uint32_t count = width * height;
    count <<= 2;
    hkOstream_write(state, output, count);
    return true;
}
}   // namespace ns_saveToTGA

// @f4 0x141aa4bc0
namespace ns_drawDigit {
struct Glyph { uint32_t rows[7]; };
extern const Glyph* numbers_hkMonitorStreamAnalyzer[];

void drawDigit_hkMonitorStreamAnalyzer(int glyphIndex, int height, int stride, uint32_t* pixels) {
    const Glyph* glyph = numbers_hkMonitorStreamAnalyzer[glyphIndex];
    for (int column = 0; column < 8; ++column) {
        for (int row = 0; row < 7; ++row) {
            if ((glyph->rows[6 - row] << (4 * column)) & 0xf0000000u)
                pixels[column + ptrdiff_t(row) * stride] = 0xff000000u;
        }
    }
}
}   // namespace ns_drawDigit

// @f4 0x141aa4d60
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_getNodeSampledAtTick {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometryPredicates

// src: PC_PDB_2019 0x141aa4d60

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct Node
{
    char m_pad[0x68];
    int m_sampleCount;
};

struct FrameInfo
{
    char m_pad[8];
    int m_field08;
    int m_field0c;
    int m_field10;
};

struct NodeArray
{
    Node** m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct PtrArray
{
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    PtrArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000u) {}

};

static void clearAndDeallocate(hkMemoryAllocator& alloc, PtrArray& arr)
{
    int cap = arr.m_capacityAndFlags;
    arr.m_size = 0;
    if (cap >= 0)
        alloc.bufFree(arr.m_data, (cap & 0x3fffffff) * 8);
}

extern "C" void outputStatsForFrame_hkMonitorStreamAnalyzer(Node* node, float absoluteFrameStartTimes, float ratio,
                              int count, void* outNodes, int mode);

void* getNodeSampledAtTick(FrameInfo* info, int frameIndex, int tick,
                           NodeArray* nodes, int maxX, float frameTime,
                           float absoluteFrameStartTimes)
{
    PtrArray timerNodesAtTicks;
    float ratio = frameTime / (float)maxX;

    if (maxX > 0)
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &timerNodesAtTicks, maxX, 8);

    void* found = 0;
    if (nodes->m_data[frameIndex]->m_sampleCount > 0)
    {
        timerNodesAtTicks.m_size = 0;
        int mode = (info->m_field10 == 0) ? info->m_field08 : info->m_field0c;
        outputStatsForFrame_hkMonitorStreamAnalyzer(nodes->m_data[frameIndex], absoluteFrameStartTimes, ratio, maxX,
                      &timerNodesAtTicks, mode);
        if (tick < timerNodesAtTicks.m_size)
            found = timerNodesAtTicks.m_data[tick];
    }

    clearAndDeallocate(hkContainerHeapAllocator_s_alloc, timerNodesAtTicks);
    return found;
}
}   // namespace ns_getNodeSampledAtTick
#pragma pop_macro("HK_MASKTOCMP_F")
