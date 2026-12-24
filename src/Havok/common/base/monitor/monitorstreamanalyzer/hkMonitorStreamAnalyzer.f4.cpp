// Functions of Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a9f210
namespace ns_hkMonitorStreamAnalyzer_writeStatistics {
struct hkMonitorStreamFrameInfo;

class hkMonitorStreamAnalyzer {
public:
    struct Node {
        uint8_t b[0x98];
        ~Node();
    };

    Node* makeStatisticsTreeForMultipleFrames(int numThreads, hkBool reportPerFrame);
    static void writeStatisticsDetails(hkOstream& outStream, hkArrayBase<Node*>& nodes, int a, int b, int c,
        const char* nodeId, bool d);
    void writeStatistics(hkOstream& outStream, int reportLevel);

    hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_frameInfos;
    hkArray<char, hkContainerDebugAllocator> m_data;
    int m_numThreads;
    int m_numSpus;
    const char* m_nodeIdForFrameOverview;
};

// src: PC_PDB_2019 0x141a9f210
void hkMonitorStreamAnalyzer::writeStatistics(hkOstream& outStream, int reportLevel)
{
    hkArray<Node*, hkContainerHeapAllocator> nodes;
    for (int i = 0; i < m_frameInfos.getSize(); i++) {
        nodes.pushBack(makeStatisticsTreeForMultipleFrames(i, false));
    }
    writeStatisticsDetails(outStream, nodes, m_numThreads, m_numSpus, reportLevel, m_nodeIdForFrameOverview, true);
    for (int i = 0; i < nodes.getSize(); i++) {
        Node* node = nodes[i];
        if (node) {
            node->~Node();
            hkMemoryRouter::getInstance().heap().blockFree(node, sizeof(Node));
        }
    }
}
}   // namespace ns_hkMonitorStreamAnalyzer_writeStatistics

// @f4 0x141a9f380
namespace ns_hkMonitorStreamAnalyzer_writeRawStatistics {
// Havok 2014.1 hkMonitorStream.h
class hkMonitorStream
{
	public:
		typedef hkUint32 TimerValue;

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct AddValueCommand : public hkMonitorStream::Command
		{
			float m_value;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue m_time0;
			TimerValue m_time1;
		};

		struct MultiTimerCommand
		{
			hkMonitorStream::TimerCommand m_timerCommand;
			hkUint32 m_callCount;
		};

		struct TimerBeginListCommand : public hkMonitorStream::TimerCommand
		{
			const char* m_nameOfFirstSplit;
		};

		struct MemoryCommand : public hkMonitorStream::Command
		{
			void* m_ptr;
			int m_sizeAndFlags;
		};
};

// Havok 2014.1 hkMonitorStreamAnalyzer.h
struct hkMonitorStreamFrameInfo
{
	hkStringPtr m_heading;
	hkInt32 m_indexOfTimer0;
	hkInt32 m_indexOfTimer1;

	enum AbsoluteTimeCounter
	{
		ABSOLUTE_TIME_TIMER_0 = 0,
		ABSOLUTE_TIME_TIMER_1 = 1,
		ABSOLUTE_TIME_NOT_TIMED = -1
	};

	hkEnum<AbsoluteTimeCounter,hkUint32> m_absoluteTimeCounter;
	hkReal m_timerFactor0;
	hkReal m_timerFactor1;
	int m_threadId;
	int m_frameStreamStart;
	int m_frameStreamEnd;
};

class hkMonitorStreamAnalyzer
{
	public:
		void writeRawStatistics(hkOstream& os);

	protected:
		hkArray< hkArray< hkMonitorStreamFrameInfo > > m_frameInfos;
		hkArray<char>::Debug m_data;
		int m_numThreads;
		int m_numSpus;
		const char* m_nodeIdForFrameOverview;
};

// src: PC_PDB_2019 0x141a9f380
void hkMonitorStreamAnalyzer::writeRawStatistics(hkOstream& os)
{
	hkArray<char>::Debug indenter;
	indenter.reserve(64);
	indenter.pushBack(0);

	os.printf("StatisticsDumpInfo(num_threads=%i, num_spus=%i, num_frames=%i)\n", m_numThreads, m_numSpus, m_frameInfos[0].getSize());

	for (int t = 0; t < m_frameInfos.getSize(); t++)
	{
		const hkArray<hkMonitorStreamFrameInfo>& frames = m_frameInfos[t];
		for (int f = 0; f < frames.getSize(); f++)
		{
			const hkMonitorStreamFrameInfo& info = frames[f];
			os.printf("FrameInfo(heading='%s', frame=%i, thread_id=%i, time_counter=%i)\n", info.m_heading.cString(), f, info.m_threadId, (int)info.m_absoluteTimeCounter);

			const char* current = m_data.begin() + info.m_frameStreamStart;
			const char* end = m_data.begin() + info.m_frameStreamEnd;

			indenter.setSize(1);
			indenter[0] = 0;

			while (current < end)
			{
				const hkMonitorStream::Command* command = reinterpret_cast<const hkMonitorStream::Command*>(current);
				switch (command->m_commandAndMonitor[0])
				{
					case 'T':
					case 'R':
					{
						const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>(current);
						os.printf("%sTimerBegin('%s',%u,%u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
						indenter[indenter.getSize() - 1] = ' ';
						indenter.pushBack(' ');
						indenter.pushBack(0);
						current += sizeof(hkMonitorStream::TimerCommand);
						break;
					}
					case 'E':
					{
						const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>(current);
						indenter.popBack(2);
						indenter[indenter.getSize() - 1] = 0;
						os.printf("%sTimerEnd('%s',%u,%u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
						current += sizeof(hkMonitorStream::TimerCommand);
						break;
					}
					case 'Y':
					{
						indenter[indenter.getSize() - 1] = ' ';
						indenter.pushBack(' ');
						indenter.pushBack(0);
						os.printf("%sMultiTimerBegin('%s')\n", indenter.begin(), command->m_commandAndMonitor + 2);
						current += sizeof(hkMonitorStream::Command);
						break;
					}
					case 'W':
					{
						const hkMonitorStream::MultiTimerCommand* com = reinterpret_cast<const hkMonitorStream::MultiTimerCommand*>(current);
						indenter.popBack(2);
						indenter[indenter.getSize() - 1] = 0;
						os.printf("%sMultiTimerEnd('%s',%u,%u,%u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_timerCommand.m_time0, com->m_timerCommand.m_time1, com->m_callCount);
						current += sizeof(hkMonitorStream::MultiTimerCommand);
						break;
					}
					case 'L':
					{
						const hkMonitorStream::TimerBeginListCommand* com = reinterpret_cast<const hkMonitorStream::TimerBeginListCommand*>(current);
						os.printf("%sTimerBegin('%s', %u, %u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
						os.printf("%sTimerSplit('%s', %u, %u)\n", indenter.begin(), com->m_nameOfFirstSplit + 2, com->m_time0, com->m_time1);
						indenter[indenter.getSize() - 1] = ' ';
						indenter.pushBack(' ');
						indenter.pushBack(0);
						current += sizeof(hkMonitorStream::TimerBeginListCommand);
						break;
					}
					case 'S':
					{
						const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>(current);
						indenter.popBack(2);
						indenter[indenter.getSize() - 1] = 0;
						os.printf("%sTimerSplit('%s', %u, %u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
						indenter[indenter.getSize() - 1] = ' ';
						indenter.pushBack(' ');
						indenter.pushBack(0);
						current += sizeof(hkMonitorStream::TimerCommand);
						break;
					}
					case 'l':
					{
						const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>(current);
						indenter.popBack(2);
						indenter[indenter.getSize() - 1] = 0;
						os.printf("%sTimerEnd('%s', %u, %u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
						current += sizeof(hkMonitorStream::TimerCommand);
						break;
					}
					case 'M':
					{
						const hkMonitorStream::AddValueCommand* com = reinterpret_cast<const hkMonitorStream::AddValueCommand*>(current);
						os.printf("%sAddValue(%s,%f)\n", indenter.begin(), command->m_commandAndMonitor + 1, com->m_value);
						current += sizeof(hkMonitorStream::AddValueCommand);
						break;
					}
					case 'N':
					{
						current += sizeof(hkMonitorStream::Command);
						break;
					}
					case 'm':
					{
						const hkMonitorStream::MemoryCommand* com = reinterpret_cast<const hkMonitorStream::MemoryCommand*>(current);
						const char* what = (com->m_sizeAndFlags & 0x80000000) ? "Free" : "Alloc";
						os.printf("%s%s%s(ptr=0x%p, nbytes=%i)\n", indenter.begin(), what, command->m_commandAndMonitor + 1, com->m_ptr, com->m_sizeAndFlags & 0x7fffffff);
						current += sizeof(hkMonitorStream::MemoryCommand);
						break;
					}
					case 'F':
					case 'O':
					case 'P':
					case 'p':
					{
						break;
					}
					default:
					{
						return;
					}
				}
			}
		}
	}
}
}   // namespace ns_hkMonitorStreamAnalyzer_writeRawStatistics

// @f4 0x141a9f9f0
namespace ns_hkMonitorStreamAnalyzer_drawThreadsToTga {

struct hkMonitorStreamFrameInfo;
struct hkMonitorStreamColorTable;

class hkMonitorStreamAnalyzer {
public:
    struct Node {
        uint8_t b[0x98];
        ~Node();
    };
    struct SampleInfo;
    struct ThreadDrawInput {
        int m_frameStart;
        int m_numFrames;
        int m_heightPerThread;
        int m_gapBetweenThreads;
        int m_gapBetweenFrames;
        int m_outputPixelWidth;
        float m_limitFrameTime;
        float m_limitStartTime;
        hkBool m_warnAboutMissingTimers;
        hkMonitorStreamColorTable* m_colorTable;
    };

    Node* makeStatisticsTreeForMultipleFrames(int numThreads, hkBool reportPerFrame);
    static void writeStatisticsDetailsToTga(const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input,
        hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator>& frameInfos,
        hkOstream& outStream, SampleInfo* sampleInfo);
    void drawThreadsToTga(const ThreadDrawInput& input, hkOstream& outStream);

    hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_frameInfos;
};

// src: PC_PDB_2019 0x141a9f9f0
void hkMonitorStreamAnalyzer::drawThreadsToTga(const ThreadDrawInput& input, hkOstream& outStream)
{
    hkInplaceArray<Node*, 6> nodeList;
    int numFrames = m_frameInfos.getSize();
    nodeList.setSize(numFrames);
    for (int i = 0; i < numFrames; i++) {
        nodeList[i] = makeStatisticsTreeForMultipleFrames(i, false);
    }
    writeStatisticsDetailsToTga(nodeList, input, m_frameInfos, outStream, 0);
    for (int i = 0; i < numFrames; i++) {
        Node* node = nodeList[i];
        if (node) {
            node->~Node();
            hkMemoryRouter::getInstance().heap().blockFree(node, sizeof(Node));
        }
    }
}
}   // namespace ns_hkMonitorStreamAnalyzer_drawThreadsToTga

// @f4 0x141a9fb50
namespace ns_hkMonitorStreamAnalyzer_makeStatisticsTreeForSingleFrame {
// Havok 2014.1 hkMonitorStream.h
class hkMonitorStream
{
	public:
		typedef hkUint32 TimerValue;

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct AddValueCommand : public hkMonitorStream::Command
		{
			float m_value;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			__forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkMonitorStream::TimerCommand)); }
			__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkMonitorStream::TimerCommand)); } }
			__forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
			__forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
			__forceinline void __cdecl operator delete(void*, void*) { }
			__forceinline void __cdecl operator delete[](void*, void*) { }
			TimerValue m_time0;
			TimerValue m_time1;
		};

		struct MultiTimerCommand
		{
			hkMonitorStream::TimerCommand m_timerCommand;
			hkUint32 m_callCount;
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
struct hkMonitorStreamFrameInfo
{
	hkStringPtr m_heading;
	hkInt32 m_indexOfTimer0;
	hkInt32 m_indexOfTimer1;

	enum AbsoluteTimeCounter
	{
		ABSOLUTE_TIME_TIMER_0 = 0,
		ABSOLUTE_TIME_TIMER_1 = 1,
		ABSOLUTE_TIME_NOT_TIMED = -1
	};

	hkEnum<AbsoluteTimeCounter,hkUint32> m_absoluteTimeCounter;
	hkReal m_timerFactor0;
	hkReal m_timerFactor1;
	int m_threadId;
	int m_frameStreamStart;
	int m_frameStreamEnd;
};

class hkMonitorStreamAnalyzer
{
	public:
		enum { NUM_VALUES = 12 };

		struct Node
		{
			__forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Node)); }
			__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Node)); } }
			__forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
			__forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
			__forceinline void __cdecl operator delete(void*, void*) { }
			__forceinline void __cdecl operator delete[](void*, void*) { }
			enum NodeType
			{
				NODE_TYPE_TIMER,
				NODE_TYPE_DIRECTORY,
				NODE_TYPE_SINGLE,
			};

			enum NodeFlags
			{
				FLAGS_REQUEST_SELF = 1<<0,
				FLAGS_TIME_IS_NOT_ABSOLUTE = 1<<1
			};

			Node(Node* parent, const char* name, NodeType type );

			void setTimers( const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::TimerCommand& start, const hkMonitorStream::TimerCommand& end);
			void setTimers( const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::MultiTimerCommand& multiTimer);
			void createSelfTimer( const hkMonitorStreamFrameInfo& frameInfo, Node* rootNode);

			hkReal m_value[NUM_VALUES];
			hkUint32 m_count[NUM_VALUES];
			hkArray<struct Node*> m_children;
			double m_absoluteStartTime;
			Node* m_parent;
			const char* m_name;
			hkUint32 m_userFlags;
			hkUint32 m_totalCallCountForChildren;
			hkEnum<NodeType,hkUint16> m_type;
			hkFlags<NodeFlags,hkUint16> m_flags;
		};

		static Node* __cdecl makeStatisticsTreeForSingleFrame( const char* frameStart, const char* frameEnd, const hkMonitorStreamFrameInfo& info, const char* rootNodeName, bool reuseNodesIfPossible );
};

// static helper in hkMonitorStreamAnalyzer.cpp: finds or creates the child node (name missing from the shared map)
hkMonitorStreamAnalyzer::Node* createNewNode_hkMonitorStreamAnalyzer( hkMonitorStreamAnalyzer::Node* rootNode, hkMonitorStreamAnalyzer::Node* parent, const char* name, hkMonitorStreamAnalyzer::Node::NodeType type, bool reuseNodesIfPossible );

// src: PC_PDB_2019 0x141a9fb50
hkMonitorStreamAnalyzer::Node* hkMonitorStreamAnalyzer::makeStatisticsTreeForSingleFrame( const char* frameStart, const char* frameEnd, const hkMonitorStreamFrameInfo& frameInfo, const char* rootNodeName, bool reuseNodesIfPossible )
{
	Node* currentNode = new Node( 0, rootNodeName, Node::NODE_TYPE_DIRECTORY );
	Node* rootNode = currentNode;

	hkInplaceArray<hkMonitorStream::TimerCommand, 16> timerStack;
	hkInplaceArray<Node*, 16> nodeStack;
	hkInplaceArray<hkMonitorStream::TimerCommand, 16> listStack;

	const char* current = frameStart;
	while ( current < frameEnd )
	{
		const hkMonitorStream::Command* command = reinterpret_cast<const hkMonitorStream::Command*>( current );
		if ( hkUlong( command->m_commandAndMonitor ) <= 0xff )
		{
			current += sizeof(hkUint32);
			continue;
		}

		const char* string = command->m_commandAndMonitor;
		switch ( string[0] )
		{
			case 'T':
			case 'R':
			{
				const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>( current );
				nodeStack.pushBack( currentNode );
				currentNode = createNewNode_hkMonitorStreamAnalyzer( rootNode, currentNode, string + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );
				timerStack.pushBack( *com );
				listStack.pushBack( *com );
				current += sizeof(hkMonitorStream::TimerCommand);
				if ( string[0] == 'R' )
				{
					currentNode->m_flags.orWith( Node::FLAGS_REQUEST_SELF );
				}
				break;
			}
			case 'E':
			{
				if ( timerStack.getSize() == 0 )
				{
					return rootNode;
				}
				const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>( current );
				const hkMonitorStream::TimerCommand& start = timerStack.back();
				if ( string[2] && hkString::strCmp( start.m_commandAndMonitor + 2, string + 2 ) != 0 )
				{
					return rootNode;
				}
				currentNode->setTimers( frameInfo, start, *com );
				if ( currentNode->m_flags.anyIsSet( Node::FLAGS_REQUEST_SELF ) )
				{
					currentNode->createSelfTimer( frameInfo, rootNode );
				}
				currentNode = nodeStack.back();
				nodeStack.popBack();
				timerStack.popBack();
				listStack.popBack();
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'Y':
			{
				nodeStack.pushBack( currentNode );
				currentNode = createNewNode_hkMonitorStreamAnalyzer( rootNode, currentNode, string + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );
				currentNode->m_flags.orWith( Node::FLAGS_TIME_IS_NOT_ABSOLUTE );
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'W':
			{
				const hkMonitorStream::MultiTimerCommand* com = reinterpret_cast<const hkMonitorStream::MultiTimerCommand*>( current );
				currentNode->setTimers( frameInfo, *com );
				currentNode = nodeStack.back();
				nodeStack.popBack();
				current += sizeof(hkMonitorStream::MultiTimerCommand);
				break;
			}
			case 'O':
			{
				const hkMonitorStream::TimerBeginObjectNameCommand* com = reinterpret_cast<const hkMonitorStream::TimerBeginObjectNameCommand*>( current );
				timerStack.pushBack( *com );
				nodeStack.pushBack( currentNode );
				currentNode = createNewNode_hkMonitorStreamAnalyzer( rootNode, currentNode, com->m_objectName, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );
				listStack.pushBack( *com );
				current += sizeof(hkMonitorStream::TimerBeginObjectNameCommand);
				break;
			}
			case 'L':
			{
				const hkMonitorStream::TimerBeginListCommand* com = reinterpret_cast<const hkMonitorStream::TimerBeginListCommand*>( current );
				timerStack.pushBack( *com );
				listStack.pushBack( *com );
				nodeStack.pushBack( currentNode );
				currentNode = createNewNode_hkMonitorStreamAnalyzer( rootNode, currentNode, string + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );

				hkMonitorStream::TimerCommand split = *com;
				split.m_commandAndMonitor = com->m_nameOfFirstSplit;
				timerStack.pushBack( split );
				listStack.pushBack( split );
				nodeStack.pushBack( currentNode );
				currentNode = createNewNode_hkMonitorStreamAnalyzer( rootNode, currentNode, split.m_commandAndMonitor + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );
				current += sizeof(hkMonitorStream::TimerBeginListCommand);
				break;
			}
			case 'S':
			{
				if ( timerStack.getSize() == 0 )
				{
					return rootNode;
				}
				const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>( current );
				hkMonitorStream::TimerCommand& start = timerStack.back();
				currentNode->setTimers( frameInfo, start, *com );
				currentNode = createNewNode_hkMonitorStreamAnalyzer( rootNode, currentNode->m_parent, string + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );
				start = *com;
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'l':
			{
				if ( timerStack.getSize() <= 1 )
				{
					return rootNode;
				}
				const hkMonitorStream::TimerCommand& split = timerStack.back();
				if ( split.m_commandAndMonitor[0] != 'S' )
				{
					return rootNode;
				}
				const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>( current );

				currentNode->setTimers( frameInfo, split, *com );
				currentNode = nodeStack.back();
				nodeStack.popBack();
				timerStack.popBack();
				listStack.setSize( listStack.getSize() - 1 );

				currentNode->setTimers( frameInfo, timerStack.back(), *com );
				currentNode = nodeStack.back();
				nodeStack.popBack();
				timerStack.popBack();
				listStack.setSize( listStack.getSize() - 1 );

				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'M':
			{
				const hkMonitorStream::AddValueCommand* com = reinterpret_cast<const hkMonitorStream::AddValueCommand*>( current );
				Node* node = createNewNode_hkMonitorStreamAnalyzer( rootNode, currentNode, string + 2, Node::NODE_TYPE_SINGLE, reuseNodesIfPossible );
				node->m_value[0] += com->m_value;
				node->m_count[0] += 1;
				current += sizeof(hkMonitorStream::AddValueCommand);
				break;
			}
			case 'P':
			{
				nodeStack.pushBack( currentNode );
				currentNode = createNewNode_hkMonitorStreamAnalyzer( rootNode, currentNode, string + 2, Node::NODE_TYPE_DIRECTORY, reuseNodesIfPossible );
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'p':
			{
				if ( nodeStack.getSize() == 0 )
				{
					return rootNode;
				}
				currentNode = nodeStack.back();
				nodeStack.popBack();
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'N':
			{
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'm':
			{
				current += sizeof(hkMonitorStream::MemoryCommand);
				break;
			}
			case 'F':
			{
				break;
			}
			default:
			{
				return rootNode;
			}
		}
	}
	return rootNode;
}
}   // namespace ns_hkMonitorStreamAnalyzer_makeStatisticsTreeForSingleFrame

// @f4 0x141aa0730
namespace ns_hkMonitorStreamAnalyzer_showCombinedThreadSummaryForSingleFrame {
// src: PC_PDB_2019 0x141aa0730

struct hkContainerHeapAllocator;

struct hkMemoryAllocatorVTable
{
    void* m_slots[8];
};

struct hkMemoryAllocatorObject
{
    hkMemoryAllocatorVTable* m_vtable;
};

extern hkMemoryAllocatorObject hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacity;

    hkArray() : m_data(0), m_size(0), m_capacity(0x80000000) {}
    ~hkArray()
    {
        m_size = 0;
        if (m_capacity >= 0)
        {
            typedef void (__fastcall* FreeBlock)(void*, void*, int);
            FreeBlock freeBlock = (FreeBlock)((void**)hkContainerHeapAllocator_s_alloc.m_vtable)[4];
            freeBlock(&hkContainerHeapAllocator_s_alloc, m_data, m_capacity & 0x3fffffff);
        }
    }
};

class hkOstream
{
public:
    virtual ~hkOstream();
    hkOstream(hkArray<char, hkContainerHeapAllocator>& buffer);
    hkOstream& operator<<(char c);
    hkOstream& operator<<(const char* s);
    void printf(const char* fmt, ...);

    unsigned __int64 m_refCount;
    void* m_writer;
};

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        float m_value[12];
        unsigned int m_count[12];
        hkArray<Node*, hkContainerHeapAllocator> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        unsigned int m_userFlags;
        unsigned int m_totalCallCountForChildren;
        unsigned short m_type;
        unsigned short m_flags;
    };

    struct CombinedThreadSummaryOptions
    {
        int m_indentationToFirstTimerValue;
        int m_timerColumnWidth;
        int m_tabSpacingForTimerNames;
        int m_tabSpacingForTimerValues;
        bool m_displayPartialTree;
        unsigned char m_pad[7];
        Node* m_activeNode;
        char m_rightArrowChar;
        char m_downArrowChar;
        bool m_useTabsNotSpacesForColumns;
        bool m_showUnaccountedForTimes;
    };

    static int findMaxTimerNameIndent(Node* node, int start, int tabSpacing, bool displayPartialTree);
    static void showCombinedThreadSummaryRec(hkOstream& os, Node* node, int first, int numThreads, int numSpus, const CombinedThreadSummaryOptions& options);

    static void showCombinedThreadSummaryForSingleFrame(Node* node, int numThreads, int numSpus, hkOstream& os, CombinedThreadSummaryOptions& options);
};

// src: PC_PDB_2019 0x141aa0730
void hkMonitorStreamAnalyzer::showCombinedThreadSummaryForSingleFrame(Node* node, int numThreads, int numSpus, hkOstream& os, CombinedThreadSummaryOptions& options)
{
    options.m_indentationToFirstTimerValue = findMaxTimerNameIndent(node, 0, options.m_tabSpacingForTimerNames, options.m_displayPartialTree);

    hkArray<char, hkContainerHeapAllocator> textLine;
    hkOstream lineOs(textLine);
    lineOs.printf("Timer Name");

    if (numThreads > 1 || numSpus > 0)
    {
        for (int i = 0; i < numThreads; ++i)
        {
            if (options.m_useTabsNotSpacesForColumns)
            {
                lineOs << '\t';
            }
            else
            {
                int spaces = options.m_timerColumnWidth * i - textLine.m_size + options.m_indentationToFirstTimerValue;
                if (spaces > 0)
                {
                    unsigned __int64 k = (unsigned int)spaces;
                    do
                    {
                        lineOs << ' ';
                    } while (--k != 0);
                }
            }
            lineOs.printf("Thread %d", i);
        }

        for (int i = 0; i < numSpus; ++i)
        {
            if (options.m_useTabsNotSpacesForColumns)
            {
                lineOs << '\t';
            }
            else
            {
                int spaces = (i + numThreads) * options.m_timerColumnWidth - textLine.m_size + options.m_indentationToFirstTimerValue;
                if (spaces > 0)
                {
                    unsigned __int64 k = (unsigned int)spaces;
                    do
                    {
                        lineOs << ' ';
                    } while (--k != 0);
                }
            }
            lineOs.printf("Spu %d", i);
        }
    }

    os << textLine.m_data;
    os.printf("\n\n");

    showCombinedThreadSummaryRec(os, node, 0, numThreads, numSpus, options);
}
}   // namespace ns_hkMonitorStreamAnalyzer_showCombinedThreadSummaryForSingleFrame

// @f4 0x141aa0940
namespace ns_hkMonitorStreamAnalyzer_Node_ctor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkMonitorStreamAnalyzer {
public:
    struct Node {
        enum NodeType { NODE_TYPE_TIMER, NODE_TYPE_DIRECTORY, NODE_TYPE_SINGLE };
        enum { NUM_VALUES = 12 };
        Node(Node* parent, const char* name, NodeType type);
        float m_value[NUM_VALUES];                                // 00
        unsigned m_count[NUM_VALUES];                             // 30
        hkArray<Node*, hkContainerHeapAllocator> m_children;      // 60
        uint64_t m_absoluteStartTime;                             // 70
        Node* m_parent;                                           // 78
        const char* m_name;                                       // 80
        unsigned m_userFlags;                                     // 88
        unsigned m_threadData;                                    // 8c (not set by this ctor)
        uint16_t m_type;                                          // 90
        uint16_t m_threadId;                                      // 92
    };
};

// src: PC_PDB_2019 0x141aa0940
hkMonitorStreamAnalyzer::Node::Node(Node* parent, const char* name, NodeType type)
    : m_parent(parent), m_name(name), m_userFlags(0), m_type(static_cast<uint16_t>(type)) {
    if (parent)
        parent->m_children.pushBack(this);
    for (int i = 0; i < NUM_VALUES; i++) {
        m_value[i] = 0;
        m_count[i] = 0;
    }
    m_absoluteStartTime = 0;
    m_threadId = 0;
}
}   // namespace ns_hkMonitorStreamAnalyzer_Node_ctor

// @f4 0x141aa0c80
namespace ns_hkMonitorStreamAnalyzer_Node_dtor {
struct Node {
    char pad[0x60];
    hkArray<Node*> m_children;
    char pad2[0x98 - 0x70];

    static void operator delete(void* p) {
        if (p) {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Node));
        }
    }

    ~Node();
};

Node::~Node() {
    for (int i = 0; i < m_children.getSize(); ++i) {
        delete m_children[i];
    }
}
}   // namespace ns_hkMonitorStreamAnalyzer_Node_dtor

// @f4 0x141aa11a0
namespace ns_hkMonitorStreamAnalyzer_makeStatisticsTreeForMultipleFrames {
// Building the statistics tree over every captured frame of one thread: a root directory node gets one child tree
// per frame, each built from that frame's slice of the monitor stream.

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

// The memory router's thread-local slot (hkMemoryRouter::s_memoryRouter) is not in the symbol map; read the router
// through its TLS index placeholder, as the shared havok_base.h does.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        enum NodeType
        {
            NODE_TYPE_TIMER,
            NODE_TYPE_DIRECTORY,
            NODE_TYPE_SINGLE
        };

        // The class allocator (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), reading the router through the TLS placeholder.
        void* operator new(hk_size_t)
        {
            return static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap().blockAlloc(sizeof(Node));
        }
        void operator delete(void* p)
        {
            static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap().blockFree(p, sizeof(Node));
        }

        Node(Node* parent, const char* name, NodeType type);

        hkReal m_value[12];
        hkUint32 m_count[12];
        hkArray<Node*, ContainerHeap> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkUint16 m_type;
        hkUint16 m_flags;
    };

    static Node* makeStatisticsTreeForSingleFrame(const char* frameStart, const char* frameEnd,
                                                  const hkMonitorStreamFrameInfo& frameInfo, const char* rootNodeName,
                                                  bool reuseNodesIfPossible);
    Node* makeStatisticsTreeForMultipleFrames(int threadId, hkBool reuseNodesIfPossible);

    hkArray<hkArray<hkMonitorStreamFrameInfo, ContainerHeap>, ContainerHeap> m_frameInfos;
    hkArray<char, ContainerHeap> m_data;
    int m_numThreads;
    int m_numSpus;
    const char* m_nodeIdForFrameOverview;
};

// src: PC_PDB_2019 0x141aa11a0
hkMonitorStreamAnalyzer::Node* hkMonitorStreamAnalyzer::makeStatisticsTreeForMultipleFrames(int threadId, hkBool reuseNodesIfPossible)
{
    Node* rootNode = new Node(0, "/", Node::NODE_TYPE_DIRECTORY);
    rootNode->m_children.setSize(m_frameInfos[threadId].getSize());
    for (int i = 0; i < m_frameInfos[threadId].getSize(); i++)
    {
        const hkMonitorStreamFrameInfo& info = m_frameInfos[threadId][i];
        const char* frameStart = m_data.begin() + info.m_frameStreamStart;
        const char* frameEnd = m_data.begin() + info.m_frameStreamEnd;
        rootNode->m_children[i] = makeStatisticsTreeForSingleFrame(frameStart, frameEnd, info, info.m_heading.cString(), reuseNodesIfPossible);
    }
    return rootNode;
}
}   // namespace ns_hkMonitorStreamAnalyzer_makeStatisticsTreeForMultipleFrames

// @f4 0x141aa2690
namespace ns_hkMonitorStreamAnalyzer_reverseLookupNodeAtTgaSample {
// src: PC_PDB_2019 0x141aa2690
// static hkMonitorStreamAnalyzer::Node* hkMonitorStreamAnalyzer::reverseLookupNodeAtTgaSample(int x, int y, ...)
// (Havok/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp): finds the timer node drawn at a
// pixel of the timer graph image.

struct hkMonitorStreamFrameInfo;
struct hkMonitorStreamColorTable;
struct hkContainerDebugAllocator;

// src: PC_PDB_2019 (hkMonitorStreamAnalyzer, 0x30 bytes)
class hkMonitorStreamAnalyzer
{
public:
    // src: PC_PDB_2019 (hkMonitorStreamAnalyzer::Node, 0x98 bytes)
    struct Node
    {
        float m_value[12];                                          // 00
        unsigned int m_count[12];                                   // 30
        hkArray<Node*, hkContainerHeapAllocator> m_children;        // 60
        double m_absoluteStartTime;                                 // 70
        Node* m_parent;                                             // 78
        const char* m_name;                                         // 80
        unsigned int m_userFlags;                                   // 88
        unsigned int m_totalCallCountForChildren;                   // 8c
        unsigned short m_type;                                      // 90
        unsigned short m_flags;                                     // 92
    };

    // src: PC_PDB_2019 (hkMonitorStreamAnalyzer::ThreadDrawInput, 0x30 bytes)
    struct ThreadDrawInput
    {
        int m_frameStart;                               // 00
        int m_numFrames;                                // 04
        int m_heightPerThread;                          // 08
        int m_gapBetweenThreads;                        // 0c
        int m_gapBetweenFrames;                         // 10
        int m_outputPixelWidth;                         // 14
        float m_limitFrameTime;                         // 18
        float m_limitStartTime;                         // 1c
        hkBool m_warnAboutMissingTimers;                // 20
        hkMonitorStreamColorTable* m_colorTable;        // 28
    };

    static void getTimerLimits(const hkArrayBase<Node*>& nodeList, const ThreadDrawInput& input,
                               hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>,
                                       hkContainerHeapAllocator>& frameInfos,
                               float& maxFrameTime, hkArray<float, hkContainerHeapAllocator>& frameTimes);

    static Node* reverseLookupNodeAtTgaSample(int x, int y, const hkArrayBase<Node*>& nodeList,
                                              const ThreadDrawInput& input,
                                              hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>,
                                                      hkContainerHeapAllocator>& frameInfos);

    hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_frameInfos;
    hkArray<char, hkContainerDebugAllocator> m_data;
    int m_numThreads;
    int m_numSpus;
    const char* m_nodeIdForFrameOverview;
};

// getNodeSampledAtTick (file-local in hkMonitorStreamAnalyzer.cpp)
hkMonitorStreamAnalyzer::Node* getNodeSampledAtTick_hkMonitorStreamAnalyzer(hkMonitorStreamFrameInfo* frameInfos, int frameIndex, int pixelX,
                                             hkArray<hkMonitorStreamAnalyzer::Node*, hkContainerHeapAllocator>& nodes,
                                             int pixelWidth, float maxFrameTime, float frameTime);

hkMonitorStreamAnalyzer::Node* hkMonitorStreamAnalyzer::reverseLookupNodeAtTgaSample(
    int x, int y, const hkArrayBase<Node*>& nodeList, const ThreadDrawInput& input,
    hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator>& frameInfos)
{
    int numThreads = nodeList.getSize();
    int numFrames = input.m_numFrames;
    if (numThreads < 1)
        return 0;

    int frameGap = numFrames > 1 ? 32 : 0;
    if (x < frameGap || x >= input.m_outputPixelWidth)
        return 0;
    int pixelWidth = input.m_outputPixelWidth - frameGap;

    int threadHeight = input.m_heightPerThread + input.m_gapBetweenThreads;
    int frameHeight = threadHeight * numThreads + input.m_gapBetweenFrames;
    int totalHeight = frameHeight * numFrames;
    if (y < 0 || y >= totalHeight)
        return 0;

    int flippedY = totalHeight - y - 1;
    int frameIndex = flippedY / frameHeight;
    int threadIndex = (flippedY % frameHeight) / threadHeight;

    float maxFrameTime = -1.0f;
    hkArray<float, hkContainerHeapAllocator> frameTimes;
    getTimerLimits(nodeList, input, frameInfos, maxFrameTime, frameTimes);

    return getNodeSampledAtTick_hkMonitorStreamAnalyzer(frameInfos[threadIndex].begin(), frameIndex, x - frameGap, nodeList[threadIndex]->m_children, pixelWidth,
                         maxFrameTime, frameTimes[frameIndex]);
}
}   // namespace ns_hkMonitorStreamAnalyzer_reverseLookupNodeAtTgaSample

// @f4 0x141aa2f10
#pragma push_macro("HK_MAX_ELF_ID")
namespace ns_hkMonitorStreamAnalyzer_gatherRawStreamTimerValues {
// hkMonitorStream.h
#define HK_MAX_ELF_ID		255

class hkMonitorStream
{
	public:
		typedef hkUint32 TimerValue;

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct AddValueCommand : public hkMonitorStream::Command
		{
			float m_value;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue	m_time0;
			TimerValue	m_time1;
		};

		struct MultiTimerCommand
		{
			hkMonitorStream::TimerCommand	m_timerCommand;
			hkUint32						m_callCount;
		};

		struct TimerBeginListCommand : public hkMonitorStream::TimerCommand
		{
			const char* m_nameOfFirstSplit;
		};
};

// hkMonitorStreamAnalyzer.h
struct hkMonitorStreamFrameInfo
{
	hkStringPtr m_heading;
	hkInt32 m_indexOfTimer0;
	hkInt32 m_indexOfTimer1;
	hkUint32 m_absoluteTimeCounter;
	hkReal m_timerFactor0;
	hkReal m_timerFactor1;
	int m_threadId;
	int m_frameStreamStart;
	int m_frameStreamEnd;
};

class hkMonitorStreamAnalyzer
{
	public:
		enum { NUM_VALUES = 12 };	// HK_MAX_NUM_THREADS

		struct Node
		{
			enum NodeType
			{
				NODE_TYPE_TIMER,
				NODE_TYPE_DIRECTORY,
				NODE_TYPE_SINGLE,
			};

			Node(Node* parent, const char* name, NodeType type );
			Node() {}
			Node& operator=(const Node& rhs);

			void setTimers( const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::TimerCommand& start, const hkMonitorStream::TimerCommand& end);
			void setTimers( const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::MultiTimerCommand& multiTimer);

			~Node();

			hkReal						m_value[NUM_VALUES];
			hkUint32					m_count[NUM_VALUES];
			hkArray<struct Node*>		m_children;
			double						m_absoluteStartTime;
			Node*						m_parent;
			const char*					m_name;
			hkUint32					m_userFlags;
			hkUint32					m_totalCallCountForChildren;
			hkEnum<NodeType,hkUint16>	m_type;
			hkUint16					m_flags;
		};

		static void __cdecl gatherRawStreamTimerValues( const char* frameStart, const char* frameEnd, const hkMonitorStreamFrameInfo& info,
														const char** timerNames, int numTimers, hkReal* valuesOut );
};

// hkString::memCmp (the shared map spells it as a class static; the SDK declares it in namespace hkString)
int __cdecl hkString_memCmp(const void* buf1, const void* buf2, int n);

// One requested timer: its node, the length of its name, the command that opened it and how deep inside it we are.
struct RawTimerInfo
{
	hkMonitorStreamAnalyzer::Node m_node;
	int m_nameLength;
	const hkMonitorStream::Command* m_start;
	int m_depth;
};

// Q14: the loop bounds (numTimers or timers.getSize()) and where a reference to the element is taken follow the game's code.
// src: PC_PDB_2019 0x141aa2f10
void __cdecl hkMonitorStreamAnalyzer::gatherRawStreamTimerValues( const char* frameStart, const char* frameEnd, const hkMonitorStreamFrameInfo& info,
																  const char** timerNames, int numTimers, hkReal* valuesOut )
{
	if ( numTimers <= 0 )
	{
		return;
	}

	hkArray<RawTimerInfo, hkContainerTempAllocator> timers( numTimers );
	for ( int i = 0; i < numTimers; i++ )
	{
		RawTimerInfo& t = timers[i];
		const char* name = timerNames[i];
		t.m_node = Node( 0, name, Node::NODE_TYPE_TIMER );
		t.m_nameLength = hkString::strLen( name ) + 1;
		t.m_start = 0;
		t.m_depth = 0;
	}

	const char* current = frameStart;
	while ( current < frameEnd )
	{
		const hkMonitorStream::Command* command = reinterpret_cast<const hkMonitorStream::Command*>( current );
		const char* string = command->m_commandAndMonitor;
		if ( hkUlong(string) <= HK_MAX_ELF_ID )
		{
			current += sizeof(hkUint32);
			continue;
		}

		switch ( string[0] )
		{
			case 'T':
			case 'R':
			{
				for ( int i = 0; i < numTimers; i++ )
				{
					if ( timers[i].m_start )
					{
						timers[i].m_depth++;
					}
					else if ( hkString_memCmp( string + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_start = command;
						timers[i].m_depth = 0;
					}
				}
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'E':
			{
				for ( int i = 0; i < timers.getSize(); i++ )
				{
					if ( timers[i].m_start )
					{
						if ( timers[i].m_depth == 0 )
						{
							timers[i].m_node.setTimers( info, *static_cast<const hkMonitorStream::TimerCommand*>( timers[i].m_start ), *static_cast<const hkMonitorStream::TimerCommand*>( command ) );
							timers[i].m_start = 0;
						}
						else
						{
							timers[i].m_depth--;
						}
					}
				}
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'Y':
			{
				for ( int i = 0; i < numTimers; i++ )
				{
					if ( timers[i].m_start )
					{
						timers[i].m_depth++;
					}
					else if ( hkString_memCmp( string + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_start = command;
						timers[i].m_depth = 0;
					}
				}
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'W':
			{
				for ( int i = 0; i < timers.getSize(); i++ )
				{
					if ( timers[i].m_start )
					{
						if ( timers[i].m_depth == 0 )
						{
							timers[i].m_node.setTimers( info, *reinterpret_cast<const hkMonitorStream::MultiTimerCommand*>( command ) );
							timers[i].m_start = 0;
						}
						else
						{
							timers[i].m_depth--;
						}
					}
				}
				current += sizeof(hkMonitorStream::MultiTimerCommand);
				break;
			}
			case 'L':
			{
				for ( int i = 0; i < numTimers; i++ )
				{
					if ( timers[i].m_start )
					{
						timers[i].m_depth += 2;
					}
					else if ( hkString_memCmp( string + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_start = command;
						timers[i].m_depth = 1;
					}
					else if ( hkString_memCmp( static_cast<const hkMonitorStream::TimerBeginListCommand*>( command )->m_nameOfFirstSplit + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_start = command;
						timers[i].m_depth = 0;
					}
				}
				current += sizeof(hkMonitorStream::TimerBeginListCommand);
				break;
			}
			case 'S':
			{
				for ( int i = 0; i < timers.getSize(); i++ )
				{
					if ( timers[i].m_start )
					{
						if ( timers[i].m_depth == 0 )
						{
							timers[i].m_node.setTimers( info, *static_cast<const hkMonitorStream::TimerCommand*>( timers[i].m_start ), *static_cast<const hkMonitorStream::TimerCommand*>( command ) );
							timers[i].m_start = 0;
						}
					}
					else if ( hkString_memCmp( string + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_start = command;
						timers[i].m_depth = 0;
					}
				}
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'l':
			{
				for ( int i = 0; i < timers.getSize(); i++ )
				{
					if ( timers[i].m_start )
					{
						if ( timers[i].m_depth <= 1 )
						{
							timers[i].m_node.setTimers( info, *static_cast<const hkMonitorStream::TimerCommand*>( timers[i].m_start ), *static_cast<const hkMonitorStream::TimerCommand*>( command ) );
							timers[i].m_start = 0;
						}
						timers[i].m_depth -= 2;
					}
				}
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'M':
			{
				const hkMonitorStream::AddValueCommand* addValue = static_cast<const hkMonitorStream::AddValueCommand*>( command );
				for ( int i = 0; i < numTimers; i++ )
				{
					if ( hkString_memCmp( string + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_node.m_type = Node::NODE_TYPE_SINGLE;
						timers[i].m_node.m_value[info.m_indexOfTimer0] = addValue->m_value;
						timers[i].m_node.m_count[info.m_indexOfTimer0]++;
					}
				}
				current += sizeof(hkMonitorStream::AddValueCommand);
				break;
			}
			case 'N':
			case 'P':
			case 'p':
			{
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'O':
			case 'm':
			{
				current += sizeof(hkMonitorStream::TimerBeginListCommand);
				break;
			}
		}
	}

	for ( int i = 0; i < numTimers; i++ )
	{
		valuesOut[i] = timers[i].m_node.m_value[0];
	}
}
}   // namespace ns_hkMonitorStreamAnalyzer_gatherRawStreamTimerValues
#pragma pop_macro("HK_MAX_ELF_ID")

// @f4 0x141aa3580
namespace ns_createNewNode {
class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        enum NodeType
        {
            NODE_TYPE_TIMER,
            NODE_TYPE_TIMER_DRILL_DOWN,
            NODE_TYPE_SINGLE,
            NODE_TYPE_DIRECTORY
        };

        __forceinline void* __cdecl operator new(hk_size_t nbytes)
        {
            void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Node));
            return obj;
        }
        __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes)
        {
            if (p) {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Node));
            }
        }

        Node(Node* parent, const char* name, NodeType type);

        char m_pad00[0x60];
        hkArray<Node*> m_children;   // 60
        char m_pad70[0x10];
        const char* m_name;          // 80
        char m_pad88[0x10];
    };
};

// src: PC_PDB_2019 0x141aa3580
hkMonitorStreamAnalyzer::Node* createNewNode(hkMonitorStreamAnalyzer::Node* root, hkMonitorStreamAnalyzer::Node* parent,
                                             const char* name, hkMonitorStreamAnalyzer::Node::NodeType type, bool wantNodeReuse)
{
    if (name[0] == '/') {
        name++;
        parent = root;
    }

    if (wantNodeReuse) {
        for (int i = 0; parent && name && i < parent->m_children.getSize(); i++) {
            if (parent->m_children[i]->m_name && hkString::strCmp(parent->m_children[i]->m_name, name) == 0) {
                return parent->m_children[i];
            }
        }
    }

    return new hkMonitorStreamAnalyzer::Node(parent, name, type);
}
}   // namespace ns_createNewNode

// @f4 0x141aa3c40
namespace ns_hkMakeSumRecursive {
class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        enum NodeType;
        Node(Node* parent, const char* name, NodeType type);

        void* operator new(hk_size_t size)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
        }

        // Field names inferred from construction and use. Each node tracks 12 timer totals and counts.
        float values[12];
        int counts[12];
        hkArray<Node*> children;
        hkUint64 uiUnknown70; // meaning unknown
        Node* parent;
        const char* name;
        hkUint32 uiUnknown88; // meaning unknown
        hkUint32 uiUnknown8C; // meaning unknown
        hkEnum<NodeType, hkUint16> type;
    };
};

typedef hkMonitorStreamAnalyzer::Node Node;

// hkFindChildByName
extern "C" Node* hkFindChildByName_hkMonitorStreamAnalyzer(Node* parent, const char* name, bool useFirstChild);

// src: PC_PDB_2019 0x141aa3c40
void hkMakeSumRecursive(Node* sum, const Node* tree)
{
    for (int i = 0; i < tree->children.getSize(); ++i)
    {
        const Node* child = tree->children[i];
        Node* total = hkFindChildByName_hkMonitorStreamAnalyzer(sum, child->name, false);
        if (!total)
            total = new Node(sum, child->name, child->type);

        for (int j = 0; j < 12; ++j)
        {
            total->values[j] += child->values[j];
            total->counts[j] += child->counts[j];
        }
        hkMakeSumRecursive(total, child);
    }
}
}   // namespace ns_hkMakeSumRecursive

// @f4 0x141aa4e90
namespace ns_drawStatistics {
// src: Havok 2014.1.0 SDK, Common/Base/Types/Color/hkColor.h
struct hkColor
{
	typedef hkUint32 Argb;

	static Argb darken(Argb col, int n = 1)
	{
		Argb masklo = (((1 << n) - 1) * 0x00010101);
		Argb maskLoAndAlpha = masklo | 0xff000000;
		Argb colShifted = (col & ~maskLoAndAlpha) >> n;
		return (col & 0xff000000) | colShifted;
	}
};

extern unsigned int hkColor_WHITE; // hkColor::WHITE, src: Havok 2014.1.0 SDK, hkColor.h

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.h
struct hkMonitorStreamFrameInfo
{
	enum AbsoluteTimeCounter
	{
		ABSOLUTE_TIME_TIMER_0 = 0,
		ABSOLUTE_TIME_TIMER_1 = 1,
		ABSOLUTE_TIME_NOT_TIMED = -1
	};

	hkStringPtr m_heading;
	int m_indexOfTimer0;
	int m_indexOfTimer1;
	hkEnum<AbsoluteTimeCounter, hkUint32> m_absoluteTimeCounter;
	float m_timerFactor0;
	float m_timerFactor1;
	int m_threadId;
	int m_frameStreamStart;
	int m_frameStreamEnd;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.h
struct hkMonitorStreamColorTable : public hkReferencedObject
{
	struct ColorPair
	{
		hkStringPtr m_colorName;
		hkColor::Argb m_color;
	};

	hkArray<ColorPair> m_colorPairs;
	hkUint32 m_defaultColor;
};

class hkMonitorStreamAnalyzer
{
public:
	// src: Havok 2014.1.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.h
	struct Node
	{
		enum NodeType
		{
			NODE_TYPE_TIMER,
			NODE_TYPE_DIRECTORY,
			NODE_TYPE_SINGLE,
		};

		enum NodeFlags
		{
			FLAGS_REQUEST_SELF = 1 << 0,
			FLAGS_TIME_IS_NOT_ABSOLUTE = 1 << 1
		};

		float m_value[12];
		hkUint32 m_count[12];
		hkArray<Node*> m_children;
		double m_absoluteStartTime;
		Node* m_parent;
		const char* m_name;
		hkUint32 m_userFlags;
		hkUint32 m_totalCallCountForChildren;
		hkEnum<NodeType, hkUint16> m_type;
		hkFlags<NodeFlags, hkUint16> m_flags;
	};
};

typedef float hkReal;

void outputStatsForFrame_hkMonitorStreamAnalyzer(hkMonitorStreamAnalyzer::Node* root, float startTime, float timeInc, int maxFrames, hkArray<hkMonitorStreamAnalyzer::Node*, hkContainerHeapAllocator>& timerNodesAtTicks, int absoluteTimeIndex); // outputStatsForFrame

// src: PDB 1.10.155 0x141aa4e90
void drawStatistics(const hkMonitorStreamFrameInfo& info, int frameIndex, const hkArrayBase<hkMonitorStreamAnalyzer::Node*>& nodes, int* texture, int height, hkMonitorStreamColorTable& colorTable, int pixelWidth, int maxX, float frameTime, float absoluteFrameStartTimes, hkPointerMap<const char*, unsigned int, hkContainerHeapAllocator>& unknownColorMap)
{
	hkMonitorStreamAnalyzer::Node* rootNode = nodes[frameIndex];
	if (rootNode->m_children.getSize() == 0)
	{
		return;
	}

	hkPointerMap<const char*, hkColor::Argb, hkContainerHeapAllocator> colorMap;
	hkReal timeIncrement = frameTime / (hkReal)maxX;
	hkArray<hkMonitorStreamAnalyzer::Node*, hkContainerHeapAllocator> timerNodesAtTicks;
	timerNodesAtTicks.reserveExactly(maxX);

	{
		int absoluteTimeIndex = (info.m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0) ? info.m_indexOfTimer0 : info.m_indexOfTimer1;
		outputStatsForFrame_hkMonitorStreamAnalyzer(rootNode, absoluteFrameStartTimes, timeIncrement, maxX, timerNodesAtTicks, absoluteTimeIndex);
	}

	int numSamplesThisFrame = timerNodesAtTicks.getSize();

	hkMonitorStreamAnalyzer::Node* prevNode = 0;
	hkColor::Argb prevColor = hkColor_WHITE;
	for (int j = 0; (j < numSamplesThisFrame) && (j < maxX); j++)
	{
		hkMonitorStreamAnalyzer::Node* node = timerNodesAtTicks[j];

		if (node == 0 || node->m_type != hkMonitorStreamAnalyzer::Node::NODE_TYPE_TIMER)
		{
			continue;
		}

		hkColor::Argb color;
		if (node == prevNode)
		{
			color = prevColor;
		}
		else
		{
			prevNode = node;
			color = hkColor_WHITE;

			while (node != 0)
			{
				if (node->m_flags.anyIsSet(hkMonitorStreamAnalyzer::Node::FLAGS_TIME_IS_NOT_ABSOLUTE))
				{
					node = node->m_parent;
					continue;
				}

				const char* name = node->m_name;
				if (colorMap.get(name, &color) == HK_FAILURE)
				{
					if (unknownColorMap.get(name, &color) != HK_FAILURE)
					{
						node = node->m_parent;
						continue;
					}

					bool colorFound = false;
					for (int i = 0; i < colorTable.m_colorPairs.getSize(); ++i)
					{
						if (hkString::strCasecmp(colorTable.m_colorPairs[i].m_colorName, name) == 0)
						{
							color = colorTable.m_colorPairs[i].m_color;
							colorFound = true;
							break;
						}
					}
					if (colorFound)
					{
						colorMap.insert(name, color);
						break;
					}
					else
					{
						unknownColorMap.insert(name, color);
						node = node->m_parent;
					}
				}
				else
				{
					break;
				}
			}

			prevColor = color;
			color = hkColor::darken(color, 1);
		}

		for (int k = 0; k < height; k++)
		{
			texture[k * pixelWidth + j] = color;
		}
	}
}
}   // namespace ns_drawStatistics
