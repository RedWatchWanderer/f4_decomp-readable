// Functions of Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa05b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkMonitorStreamAnalyzer_navigateMonitors {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkMonitorStreamAnalyzer::navigateMonitors (0x141aa05b0, 367 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?navigateMonitors@hkMonitorStreamAnalyzer@@SAPEAUNode@1@AEBUCursorKeys@1@PEAU21@@Z
// signature:  public: static struct hkMonitorStreamAnalyzer::Node * __cdecl hkMonitorStreamAnalyzer::navigateMonitors(struct hkMonitorStreamAnalyzer::CursorKeys const &,struct hkMonitorStreamAnalyzer::Node *)
// params:     hkMonitorStreamAnalyzer::CursorKeys const & keys, hkMonitorStreamAnalyzer::Node * activeNodeIn
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// lines:      40 statement groups from the dev PDB line table (1.10.155 rva 0x1aa05a0, identical)
//   +0x00..+0x07 hkmonitorstreamanalyzer.cpp:643  3 ins
//   +0x08..+0x0c hkmonitorstreamanalyzer.cpp:646  2 ins
//   +0x0d..+0x0e hkmonitorstreamanalyzer.cpp:648  1 ins
//   +0x0f..+0x10 hkmonitorstreamanalyzer.cpp:751  2 ins
//   +0x11..+0x15 hkmonitorstreamanalyzer.cpp:651  1 ins
//   +0x16..+0x20 hkmonitorstreamanalyzer.cpp:653  3 ins
//   +0x21..+0x25 hkmonitorstreamanalyzer.cpp:655  2 ins
//   +0x26..+0x36 hkmonitorstreamanalyzer.cpp:658  6 ins
//   +0x37..+0x3b hkmonitorstreamanalyzer.cpp:660  2 ins
//   +0x3c..+0x4a hkmonitorstreamanalyzer.cpp:658  5 ins
//   +0x4b..+0x4c hkmonitorstreamanalyzer.cpp:703  1 ins
//   +0x4d..+0x54 hkmonitorstreamanalyzer.cpp:662  2 ins
//   +0x55..+0x68 hkmonitorstreamanalyzer.cpp:670  6 ins
//   +0x69..+0x7b hkmonitorstreamanalyzer.cpp:672  6 ins
//   +0x7c..+0x7e hkmonitorstreamanalyzer.cpp:677  1 ins
//   +0x7f..+0x80 hkmonitorstreamanalyzer.cpp:679  1 ins
//   +0x81..+0x89 hkmonitorstreamanalyzer.cpp:681  2 ins
//   +0x8a..+0x93 hkmonitorstreamanalyzer.cpp:689  2 ins
//   +0x94..+0xa7 hkmonitorstreamanalyzer.cpp:692  5 ins
//   +0xa8..+0xae hkmonitorstreamanalyzer.cpp:694  2 ins
//   +0xaf..+0xbf hkmonitorstreamanalyzer.cpp:696  4 ins
//   +0xc0..+0xd4 hkmonitorstreamanalyzer.cpp:701  7 ins
//   +0xd5..+0xe1 hkmonitorstreamanalyzer.cpp:703  5 ins
//   +0xe2..+0xf0 hkmonitorstreamanalyzer.cpp:701  5 ins
//   +0xf1..+0xf7 hkmonitorstreamanalyzer.cpp:710  2 ins
//   +0xf8..+0xfa hkmonitorstreamanalyzer.cpp:712  1 ins
//   +0xfb..+0xfc hkmonitorstreamanalyzer.cpp:699  1 ins
//   +0xfd..+0x10f hkmonitorstreamanalyzer.cpp:705  4 ins
//   +0x110..+0x115 hkmonitorstreamanalyzer.cpp:721  2 ins
//   +0x116..+0x120 hkmonitorstreamanalyzer.cpp:723  3 ins
//   +0x121..+0x12a hkmonitorstreamanalyzer.cpp:725  2 ins
//   +0x12b..+0x12c hkmonitorstreamanalyzer.cpp:727  1 ins
//   +0x12d..+0x137 hkmonitorstreamanalyzer.cpp:729  3 ins
//   +0x138..+0x141 hkmonitorstreamanalyzer.cpp:732  2 ins
//   +0x142..+0x147 hkmonitorstreamanalyzer.cpp:738  2 ins
//   +0x148..+0x157 hkmonitorstreamanalyzer.cpp:740  5 ins
//   +0x158..+0x161 hkmonitorstreamanalyzer.cpp:742  2 ins
//   +0x162..+0x169 hkmonitorstreamanalyzer.cpp:746  1 ins
//   +0x16a..+0x16c hkmonitorstreamanalyzer.cpp:750  1 ins
//   +0x16d..+0x16e hkmonitorstreamanalyzer.cpp:751  2 ins
//   statement order: 643 646 648 751 651 653 655 658 660 658 703 662 670 672 677 679 681 689 692 694 696 701 703 701 710 712 699 705 721 723 725 727 729 732 738 740 742 746 750 751
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkMonitorStreamAnalyzer.obj  (module hkMonitorStreamAnalyzer.obj, compiler 17.0.61030.0, build_diff identical, tier high)
// source:     Havok/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Base/hkBase.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:175
// types:      4 defined here, 0 forward-declared, 3 enums
// enums:      hkMonitorStreamAnalyzer::Node::NodeFlags, hkMonitorStreamAnalyzer::Node::NodeType, hkMonitorStreamFrameInfo::AbsoluteTimeCounter (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkMonitorStreamAnalyzer;
struct hkMonitorStreamFrameInfo;
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:175  (size 0x30)
class hkMonitorStreamAnalyzer
{
public:
    struct CursorKeys;
    struct Node;
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:373  (size 0x98)
    struct Node
    {
        enum NodeFlags {};   // enumerators are not in the PDB facts
        enum NodeType {};   // enumerators are not in the PDB facts
        float m_value[12];   // 0x0
        unsigned int m_count[12];   // 0x30
        hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator> m_children;   // 0x60
        double m_absoluteStartTime;   // 0x70
        hkMonitorStreamAnalyzer::Node* m_parent;   // 0x78
        const char* m_name;   // 0x80
        unsigned int m_userFlags;   // 0x88
        unsigned int m_totalCallCountForChildren;   // 0x8c
        hkEnum<hkMonitorStreamAnalyzer::Node::NodeType,unsigned short> m_type;   // 0x90
        hkFlags<hkMonitorStreamAnalyzer::Node::NodeFlags,unsigned short> m_flags;   // 0x92
    };
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:296  (size 0x4)
    struct CursorKeys
    {
        hkBool m_upPressed;   // 0x0
        hkBool m_downPressed;   // 0x1
        hkBool m_leftPressed;   // 0x2
        hkBool m_rightPressed;   // 0x3
    };
    static hkMonitorStreamAnalyzer::Node * navigateMonitors(hkMonitorStreamAnalyzer::CursorKeys const & keys, hkMonitorStreamAnalyzer::Node * activeNodeIn);   // the target
    hkArray<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>,hkContainerHeapAllocator> m_frameInfos;   // 0x0
    hkArray<char,hkContainerDebugAllocator> m_data;   // 0x10
    int m_numThreads;   // 0x20
    int m_numSpus;   // 0x24
    const char* m_nodeIdForFrameOverview;   // 0x28
};
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:55  (size 0x28)
struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};   // enumerators are not in the PDB facts
    hkStringPtr m_heading;   // 0x0
    int m_indexOfTimer0;   // 0x8
    int m_indexOfTimer1;   // 0xc
    hkEnum<hkMonitorStreamFrameInfo::AbsoluteTimeCounter,unsigned int> m_absoluteTimeCounter;   // 0x10
    float m_timerFactor0;   // 0x14
    float m_timerFactor1;   // 0x18
    int m_threadId;   // 0x1c
    int m_frameStreamStart;   // 0x20
    int m_frameStreamEnd;   // 0x24
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkMonitorStreamAnalyzer hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 48 ? 1 : -1];
typedef char hkl_off0_m_frameInfos[offsetof(hkl_t0, m_frameInfos) == 0 ? 1 : -1];
typedef char hkl_off0_m_data[offsetof(hkl_t0, m_data) == 16 ? 1 : -1];
typedef char hkl_off0_m_numThreads[offsetof(hkl_t0, m_numThreads) == 32 ? 1 : -1];
typedef char hkl_off0_m_numSpus[offsetof(hkl_t0, m_numSpus) == 36 ? 1 : -1];
typedef char hkl_off0_m_nodeIdForFrameOverview[offsetof(hkl_t0, m_nodeIdForFrameOverview) == 40 ? 1 : -1];
typedef hkMonitorStreamFrameInfo hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 40 ? 1 : -1];
typedef char hkl_off1_m_heading[offsetof(hkl_t1, m_heading) == 0 ? 1 : -1];
typedef char hkl_off1_m_indexOfTimer0[offsetof(hkl_t1, m_indexOfTimer0) == 8 ? 1 : -1];
typedef char hkl_off1_m_indexOfTimer1[offsetof(hkl_t1, m_indexOfTimer1) == 12 ? 1 : -1];
typedef char hkl_off1_m_absoluteTimeCounter[offsetof(hkl_t1, m_absoluteTimeCounter) == 16 ? 1 : -1];
typedef char hkl_off1_m_timerFactor0[offsetof(hkl_t1, m_timerFactor0) == 20 ? 1 : -1];
typedef char hkl_off1_m_timerFactor1[offsetof(hkl_t1, m_timerFactor1) == 24 ? 1 : -1];
typedef char hkl_off1_m_threadId[offsetof(hkl_t1, m_threadId) == 28 ? 1 : -1];
typedef char hkl_off1_m_frameStreamStart[offsetof(hkl_t1, m_frameStreamStart) == 32 ? 1 : -1];
typedef char hkl_off1_m_frameStreamEnd[offsetof(hkl_t1, m_frameStreamEnd) == 36 ? 1 : -1];
typedef hkMonitorStreamAnalyzer::Node hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 152 ? 1 : -1];
typedef char hkl_off2_m_value[offsetof(hkl_t2, m_value) == 0 ? 1 : -1];
typedef char hkl_off2_m_count[offsetof(hkl_t2, m_count) == 48 ? 1 : -1];
typedef char hkl_off2_m_children[offsetof(hkl_t2, m_children) == 96 ? 1 : -1];
typedef char hkl_off2_m_absoluteStartTime[offsetof(hkl_t2, m_absoluteStartTime) == 112 ? 1 : -1];
typedef char hkl_off2_m_parent[offsetof(hkl_t2, m_parent) == 120 ? 1 : -1];
typedef char hkl_off2_m_name[offsetof(hkl_t2, m_name) == 128 ? 1 : -1];
typedef char hkl_off2_m_userFlags[offsetof(hkl_t2, m_userFlags) == 136 ? 1 : -1];
typedef char hkl_off2_m_totalCallCountForChildren[offsetof(hkl_t2, m_totalCallCountForChildren) == 140 ? 1 : -1];
typedef char hkl_off2_m_type[offsetof(hkl_t2, m_type) == 144 ? 1 : -1];
typedef char hkl_off2_m_flags[offsetof(hkl_t2, m_flags) == 146 ? 1 : -1];
typedef hkMonitorStreamAnalyzer::CursorKeys hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 4 ? 1 : -1];
typedef char hkl_off3_m_upPressed[offsetof(hkl_t3, m_upPressed) == 0 ? 1 : -1];
typedef char hkl_off3_m_downPressed[offsetof(hkl_t3, m_downPressed) == 1 ? 1 : -1];
typedef char hkl_off3_m_leftPressed[offsetof(hkl_t3, m_leftPressed) == 2 ? 1 : -1];
typedef char hkl_off3_m_rightPressed[offsetof(hkl_t3, m_rightPressed) == 3 ? 1 : -1];

// src: PDB 0x141aa05b0 hkMonitorStreamAnalyzer::navigateMonitors (hkMonitorStreamAnalyzer.cpp line map); declared in 2014 SDK hkMonitorStreamAnalyzer.h (navigateMonitors, CursorKeys)
hkMonitorStreamAnalyzer::Node* hkMonitorStreamAnalyzer_navigateMonitors(const hkMonitorStreamAnalyzer::CursorKeys& keys, hkMonitorStreamAnalyzer::Node* activeNodeIn)
{
    hkMonitorStreamAnalyzer::Node* activeNode = activeNodeIn;

    if (activeNode == 0)
    {
        return 0;
    }

    if (keys.m_upPressed)
    {
        hkMonitorStreamAnalyzer::Node* f = activeNode->m_parent->m_children[0];
        if (f != activeNode)
        {
            for (int i = 0; i < activeNode->m_parent->m_children.getSize(); ++i)
            {
                if (activeNode->m_parent->m_children[i] == activeNode)
                {
                    f = activeNode->m_parent->m_children[i - 1];
                    break;
                }
            }
            while (true)
            {
                if ((f->m_children.getSize() > 0) && f->m_userFlags & 1)
                {
                    f = f->m_children[f->m_children.getSize() - 1];
                    continue;
                }
                break;
            }
            activeNode = f;
        }
        else
        {
            if (activeNode->m_parent->m_parent)
            {
                activeNode = activeNode->m_parent;
            }
        }
    }

    if (keys.m_downPressed)
    {
        hkMonitorStreamAnalyzer::Node* f = activeNode;
        if ((f->m_children.getSize() > 0) && f->m_userFlags & 1)
        {
            activeNode = f->m_children[0];
        }
        else
        {
            bool foundChild = false;
            while (!foundChild)
            {
                for (int i = 0; i < f->m_parent->m_children.getSize(); ++i)
                {
                    if ((f->m_parent->m_children[i] == f) && i < (f->m_parent->m_children.getSize() - 1))
                    {
                        activeNode = f->m_parent->m_children[i + 1];
                        foundChild = true;
                        break;
                    }
                }
                if (!foundChild && f->m_parent->m_parent)
                {
                    f = f->m_parent;
                    continue;
                }
                break;
            }
        }
    }

    if (keys.m_leftPressed)
    {
        if (activeNode->m_userFlags & 1)
        {
            activeNode->m_userFlags &= ~1;
        }
        else
        {
            if (activeNode->m_parent->m_parent)
            {
                activeNode = activeNode->m_parent;
                activeNode->m_userFlags &= ~1;
            }
        }
    }

    if (keys.m_rightPressed)
    {
        if (0 == (activeNode->m_userFlags & 1))
        {
            activeNode->m_userFlags |= 1;
        }
        {
            activeNode->m_userFlags |= 1;
        }
    }

    return activeNode;
}
}   // namespace ns_hkMonitorStreamAnalyzer_navigateMonitors
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141aa1db0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("_byteSwapTimerValue")
namespace ns_hkMonitorStreamAnalyzer_applyStringMap {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkMonitorStreamAnalyzer::applyStringMap (0x141aa1db0, 844 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?applyStringMap@hkMonitorStreamAnalyzer@@SAXPEBD0AEBV?$hkPointerMap@PEBXPEBDUhkContainerHeapAllocator@@@@VhkBool@@@Z
// signature:  public: static void __cdecl hkMonitorStreamAnalyzer::applyStringMap(char const *,char const *,class hkPointerMap<void const *,char const *,struct hkContainerHeapAllocator> const &,class hkBool)
// params:     char const * frameStart, char const * frameEnd, hkPointerMap<void const *,char const *,hkContainerHeapAllocator> const & map, hkBool endianSwap
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1416dc8b0 hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >::get
// callee:     0x1416dc990 hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >::getWithDefault
//   note:     hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >::get is a member of the shared hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >: public: struct hkResult __cdecl hkMapBase<unsigned __int64,unsigned __int64,struct hkMapOperations<unsigned __int64> >::get(unsigned __int64,unsigned __int64 *)const
//   note:     hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >::getWithDefault is a member of the shared hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >: public: unsigned __int64 __cdecl hkMapBase<unsigned __int64,unsigned __int64,struct hkMapOperations<unsigned __int64> >::getWithDefault(unsigned __int64,unsigned __int64)const
// lines:      53 statement groups from the dev PDB line table (1.10.155 rva 0x1aa1da0, relocations only)
//   +0x00..+0x00 hkmonitorstreamanalyzer.cpp:195  0 ins
//   +0x00..+0x08 hkmonitorstreamanalyzer.cpp:208  2 ins
//   +0x09..+0x24 hkmonitorstreamanalyzer.cpp:195  10 ins
//   +0x25..+0x36 hkmonitorstreamanalyzer.cpp:208  3 ins
//   +0x37..+0x45 hkmonitorstreamanalyzer.cpp:213  4 ins
//   +0x46..+0x49 hkmonitorstreamanalyzer.cpp:216  1 ins
//   +0x4a..+0x4e hkmonitorstreamanalyzer.cpp:217  1 ins
//   +0x4f..+0x6b hkmonitorstreamanalyzer.cpp:223  11 ins
//   +0x6c..+0x75 hkmonitorstreamanalyzer.cpp:224  3 ins
//   +0x76..+0x77 hkmonitorstreamanalyzer.cpp:226  1 ins
//   +0x78..+0x7b hkmonitorstreamanalyzer.cpp:227  1 ins
//   +0x7c..+0x80 hkmonitorstreamanalyzer.cpp:228  1 ins
//   +0x81..+0xa3 hkmonitorstreamanalyzer.cpp:233  9 ins  calls ?get@?$hkMapBase@_K_KU?$hkMapOperations@_K@@@@QEBA?AUhkResul
//   +0xa4..+0xca hkmonitorstreamanalyzer.cpp:240  8 ins
//   +0xcb..+0xcd hkmonitorstreamanalyzer.cpp:248  1 ins
//   +0xce..+0xd1 hkmonitorstreamanalyzer.cpp:249  1 ins
//   +0xd2..+0xdb hkmonitorstreamanalyzer.cpp:250  2 ins
//   +0xdc..+0xff hkmonitorstreamanalyzer.cpp:252  13 ins
//   +0x100..+0x123 hkmonitorstreamanalyzer.cpp:254  13 ins
//   +0x124..+0x128 hkmonitorstreamanalyzer.cpp:257  1 ins
//   +0x129..+0x12b hkmonitorstreamanalyzer.cpp:262  1 ins
//   +0x12c..+0x139 hkmonitorstreamanalyzer.cpp:265  3 ins
//   +0x13a..+0x13d hkmonitorstreamanalyzer.cpp:263  1 ins
//   +0x13e..+0x142 hkmonitorstreamanalyzer.cpp:265  1 ins  calls ?getWithDefault@?$hkMapBase@_K_KU?$hkMapOperations@_K@@@@QEB
//   +0x143..+0x146 hkmonitorstreamanalyzer.cpp:267  1 ins
//   +0x147..+0x14a hkmonitorstreamanalyzer.cpp:265  1 ins
//   +0x14b..+0x150 hkmonitorstreamanalyzer.cpp:267  1 ins
//   +0x151..+0x174 hkmonitorstreamanalyzer.cpp:269  13 ins
//   +0x175..+0x198 hkmonitorstreamanalyzer.cpp:271  13 ins
//   +0x199..+0x19d hkmonitorstreamanalyzer.cpp:274  1 ins
//   +0x19e..+0x1a0 hkmonitorstreamanalyzer.cpp:279  1 ins
//   +0x1a1..+0x1af hkmonitorstreamanalyzer.cpp:282  4 ins
//   +0x1b0..+0x1b3 hkmonitorstreamanalyzer.cpp:280  1 ins
//   +0x1b4..+0x1c5 hkmonitorstreamanalyzer.cpp:282  5 ins  calls ?get@?$hkMapBase@_K_KU?$hkMapOperations@_K@@@@QEBA?AUhkResul
//   +0x1c6..+0x1cf hkmonitorstreamanalyzer.cpp:285  2 ins
//   +0x1d0..+0x1f3 hkmonitorstreamanalyzer.cpp:287  13 ins
//   +0x1f4..+0x217 hkmonitorstreamanalyzer.cpp:289  13 ins
//   +0x218..+0x21c hkmonitorstreamanalyzer.cpp:292  1 ins
//   +0x21d..+0x21f hkmonitorstreamanalyzer.cpp:297  1 ins
//   +0x220..+0x223 hkmonitorstreamanalyzer.cpp:298  1 ins
//   +0x224..+0x22d hkmonitorstreamanalyzer.cpp:299  2 ins
//   +0x22e..+0x251 hkmonitorstreamanalyzer.cpp:301  13 ins
//   +0x252..+0x275 hkmonitorstreamanalyzer.cpp:303  13 ins
//   +0x276..+0x299 hkmonitorstreamanalyzer.cpp:305  13 ins
//   +0x29a..+0x29b hkmonitorstreamanalyzer.cpp:308  1 ins
//   +0x29c..+0x29e hkmonitorstreamanalyzer.cpp:313  1 ins
//   +0x29f..+0x2a2 hkmonitorstreamanalyzer.cpp:314  1 ins
//   +0x2a3..+0x2a8 hkmonitorstreamanalyzer.cpp:315  2 ins
//   +0x2a9..+0x2da hkmonitorstreamanalyzer.cpp:317  15 ins
//   +0x2db..+0x2dc hkmonitorstreamanalyzer.cpp:319  1 ins
//   +0x2dd..+0x2e0 hkmonitorstreamanalyzer.cpp:334  1 ins
//   +0x2e1..+0x2f6 hkmonitorstreamanalyzer.cpp:208  4 ins
//   +0x2f7..+0x34b hkmonitorstreamanalyzer.cpp:342  9 ins
//   statement order: 195 208 195 208 213 216 217 223 224 226 227 228 233 240 248 249 250 252 254 257 262 265 263 265 267 265 267 269 271 274 279 282 280 282 285 287 289 292 297 298 299 301 303 305 308 313 314 315 317 319 334 208 342
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkMonitorStreamAnalyzer.obj  (module hkMonitorStreamAnalyzer.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Base/hkBase.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:175
// types:      2 defined here, 0 forward-declared, 1 enums
// enums:      hkMonitorStreamFrameInfo::AbsoluteTimeCounter (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkMonitorStreamAnalyzer;
struct hkMonitorStreamFrameInfo;
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:175  (size 0x30)
class hkMonitorStreamAnalyzer
{
public:
    static void applyStringMap(char const * frameStart, char const * frameEnd, hkPointerMap<void const *,char const *,hkContainerHeapAllocator> const & map, hkBool endianSwap);   // the target
    hkArray<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>,hkContainerHeapAllocator> m_frameInfos;   // 0x0
    hkArray<char,hkContainerDebugAllocator> m_data;   // 0x10
    int m_numThreads;   // 0x20
    int m_numSpus;   // 0x24
    const char* m_nodeIdForFrameOverview;   // 0x28
};
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:55  (size 0x28)
struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};   // enumerators are not in the PDB facts
    hkStringPtr m_heading;   // 0x0
    int m_indexOfTimer0;   // 0x8
    int m_indexOfTimer1;   // 0xc
    hkEnum<hkMonitorStreamFrameInfo::AbsoluteTimeCounter,unsigned int> m_absoluteTimeCounter;   // 0x10
    float m_timerFactor0;   // 0x14
    float m_timerFactor1;   // 0x18
    int m_threadId;   // 0x1c
    int m_frameStreamStart;   // 0x20
    int m_frameStreamEnd;   // 0x24
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkMonitorStreamAnalyzer hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 48 ? 1 : -1];
typedef char hkl_off0_m_frameInfos[offsetof(hkl_t0, m_frameInfos) == 0 ? 1 : -1];
typedef char hkl_off0_m_data[offsetof(hkl_t0, m_data) == 16 ? 1 : -1];
typedef char hkl_off0_m_numThreads[offsetof(hkl_t0, m_numThreads) == 32 ? 1 : -1];
typedef char hkl_off0_m_numSpus[offsetof(hkl_t0, m_numSpus) == 36 ? 1 : -1];
typedef char hkl_off0_m_nodeIdForFrameOverview[offsetof(hkl_t0, m_nodeIdForFrameOverview) == 40 ? 1 : -1];
typedef hkMonitorStreamFrameInfo hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 40 ? 1 : -1];
typedef char hkl_off1_m_heading[offsetof(hkl_t1, m_heading) == 0 ? 1 : -1];
typedef char hkl_off1_m_indexOfTimer0[offsetof(hkl_t1, m_indexOfTimer0) == 8 ? 1 : -1];
typedef char hkl_off1_m_indexOfTimer1[offsetof(hkl_t1, m_indexOfTimer1) == 12 ? 1 : -1];
typedef char hkl_off1_m_absoluteTimeCounter[offsetof(hkl_t1, m_absoluteTimeCounter) == 16 ? 1 : -1];
typedef char hkl_off1_m_timerFactor0[offsetof(hkl_t1, m_timerFactor0) == 20 ? 1 : -1];
typedef char hkl_off1_m_timerFactor1[offsetof(hkl_t1, m_timerFactor1) == 24 ? 1 : -1];
typedef char hkl_off1_m_threadId[offsetof(hkl_t1, m_threadId) == 28 ? 1 : -1];
typedef char hkl_off1_m_frameStreamStart[offsetof(hkl_t1, m_frameStreamStart) == 32 ? 1 : -1];
typedef char hkl_off1_m_frameStreamEnd[offsetof(hkl_t1, m_frameStreamEnd) == 36 ? 1 : -1];

// src: Havok 2014 SDK Common/Base/Monitor/hkMonitorStream.h:147-218 (MultiTimerCommand 194-207; command chars hkMonitorStream.inl:128-146) (Command structs, 32-bit TimerValue; allocator macros omitted)
struct hkMonitorStream
{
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
    struct TimerBeginObjectNameCommand : public hkMonitorStream::TimerCommand
    {
        const char* m_objectName;
    };
};

union b4Uint32
{
    hkUint8 b[4];
    hkUint32 d;
};

union b4Float
{
    hkUint8 b[4];
    hkReal d;
};

inline void _byteSwapUint32(hkUint32& v)
{
    union b4Uint32 dataIn, dataOut;
    dataIn.d = v;
    dataOut.b[0] = dataIn.b[3];
    dataOut.b[1] = dataIn.b[2];
    dataOut.b[2] = dataIn.b[1];
    dataOut.b[3] = dataIn.b[0];
    v = dataOut.d;
}

inline void _byteSwapFloat(float& v)
{
    union b4Float dataIn, dataOut;
    dataIn.d = v;
    dataOut.b[0] = dataIn.b[3];
    dataOut.b[1] = dataIn.b[2];
    dataOut.b[2] = dataIn.b[1];
    dataOut.b[3] = dataIn.b[0];
    v = float(dataOut.d);
}

#define _byteSwapTimerValue _byteSwapUint32

// src: PDB 0x141aa1db0 hkMonitorStreamAnalyzer::applyStringMap; 2014 SDK hkMonitorStreamAnalyzer.h applyStringMap declaration (hkMonitorStreamStringMap section)
void hkMonitorStreamAnalyzer_applyStringMap(const char* frameStart, const char* frameEnd, const hkPointerMap<const void*, const char*>& map, hkBool endianSwap)
{
    char* current = const_cast<char*>(frameStart);
    char* end = const_cast<char*>(frameEnd);
    while (current < end)
    {
        hkMonitorStream::Command* command = reinterpret_cast<hkMonitorStream::Command*>(current);

        if (!endianSwap && (hkUlong(command->m_commandAndMonitor) <= 255))
        {
            int* elfId = (int*)command;
            current = (char*)(elfId + 1);
            continue;
        }
        else if (endianSwap)
        {
            int* elfId = (int*)command;
            hkUint32 elfIdVal = (hkUint32)*elfId;
            _byteSwapUint32(elfIdVal);
            if (elfIdVal <= 255)
            {
                *elfId = (int)elfIdVal;
                current = (char*)(elfId + 1);
                continue;
            }
        }

        hkResult res = map.get(command->m_commandAndMonitor, &command->m_commandAndMonitor);
        if (res == HK_FAILURE)
        {
            return;
        }

        switch (command->m_commandAndMonitor[0])
        {
        case 'T':
        case 'E':
        case 'S':
        case 'l':
        case 'R':
            {
                hkMonitorStream::TimerCommand* timerCommand = reinterpret_cast<hkMonitorStream::TimerCommand*>(current);
                current = (char*)(timerCommand + 1);
                if (endianSwap)
                {
                    _byteSwapTimerValue(timerCommand->m_time0);
                    _byteSwapTimerValue(timerCommand->m_time1);
                }
                break;
            }

        case 'O':
            {
                hkMonitorStream::TimerBeginObjectNameCommand* com = reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand*>(current);
                current = (char*)(com + 1);

                com->m_objectName = map.getWithDefault(com->m_objectName, "Unknown object name");

                if (endianSwap)
                {
                    _byteSwapTimerValue(com->m_time0);
                    _byteSwapTimerValue(com->m_time1);
                }
                break;
            }

        case 'L':
            {
                hkMonitorStream::TimerBeginListCommand* timerCommand = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(current);
                current = (char*)(timerCommand + 1);

                map.get(timerCommand->m_nameOfFirstSplit, &timerCommand->m_nameOfFirstSplit);

                if (endianSwap)
                {
                    _byteSwapTimerValue(timerCommand->m_time0);
                    _byteSwapTimerValue(timerCommand->m_time1);
                }
                break;
            }

        case 'W':
            {
                hkMonitorStream::MultiTimerCommand* multiTimerCommand = reinterpret_cast<hkMonitorStream::MultiTimerCommand*>(current);
                current = (char*)(multiTimerCommand + 1);
                if (endianSwap)
                {
                    _byteSwapUint32(multiTimerCommand->m_callCount);
                    _byteSwapTimerValue(multiTimerCommand->m_timerCommand.m_time0);
                    _byteSwapTimerValue(multiTimerCommand->m_timerCommand.m_time1);
                }
                break;
            }

        case 'M':
            {
                hkMonitorStream::AddValueCommand* serializedCommand = reinterpret_cast<hkMonitorStream::AddValueCommand*>(current);
                current = (char*)(serializedCommand + 1);
                if (endianSwap)
                {
                    _byteSwapFloat(serializedCommand->m_value);
                }
                break;
            }
        case 'P':
        case 'p':
            {
                hkMonitorStream::Command* serializedCommand = reinterpret_cast<hkMonitorStream::Command*>(current);
                current = (char*)(serializedCommand + 1);
                break;
            }

        case 'Y':
        case 'F':
        case 'N':
            {
                hkMonitorStream::Command* com = reinterpret_cast<hkMonitorStream::Command*>(current);
                current = (char*)(com + 1);
                break;
            }

        default:
            return;
        }
    }
}

}   // namespace ns_hkMonitorStreamAnalyzer_applyStringMap
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("_byteSwapTimerValue")
