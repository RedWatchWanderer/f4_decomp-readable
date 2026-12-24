// Functions of Havok/common/visualize/hkVisualDebugger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>

// @f4 0x1419c4de0
namespace ns_hkVisualDebugger_ctor {
extern hkError *hkSingleton_hkError_s_instance;
class hkSocket;
class hkProcessContext;
class hkServerProcessHandler;
class hkVtableClassRegistry : public hkReferencedObject {};
struct hkVisualDebuggerClient {
  hkSocket *m_socket;
  hkServerProcessHandler *m_processHandler;
};
struct hkVisualDebuggerTrackedObject {
  void *m_ptr;
  const hkClass *m_class;
  hkUlong m_tag;
};
struct hkStopwatch {
  hkUint64 m_ticks_at_start, m_ticks_total, m_ticks_at_split, m_split_total;
  hkBool m_running_flag;
  int m_num_timings;
  const char *m_name;
  hkStopwatch(const char *name) : m_name(name) {
    m_ticks_at_start = 0;
    m_ticks_total = 0;
    m_ticks_at_split = 0;
    m_split_total = 0;
    m_running_flag = false;
    m_num_timings = 0;
  }
};
class hkProcessRegisterUtil {
public:
  static void registerAllCommonProcesses();
};
class hkVisualDebugger : public hkReferencedObject {
  hkSocket *m_server;
  bool s_SuppressPollForNewClients;
  hkArray<hkVisualDebuggerClient> m_clients;
  hkArray<hkProcessContext *> m_contexts;
  hkArray<hkVisualDebuggerTrackedObject> m_trackedObjects;
  typedef void (*TrackCallback)(void *, const hkClass *, hkBool, hkUlong,
                                void *);
  hkArray<TrackCallback> m_trackCallbacks;
  hkArray<void *> m_trackCallbackHandles;
  const hkVtableClassRegistry *m_classReg;
  hkArray<hkStringPtr> m_defaultProcesses, m_requiredProcesses;
  hkBool m_amTimingFrame;
  hkStopwatch m_frameTimer;
  hkBool m_overrideFrameTimeIfZero;

public:
  hkVisualDebugger(const hkArray<hkProcessContext *> &contexts,
                   const hkVtableClassRegistry *classReg);
  virtual ~hkVisualDebugger();
  void addContext(hkProcessContext *);
  void addDefaultProcess(const char *);
};
// src: PC_PDB_2019 0x1419c4de0
hkVisualDebugger::hkVisualDebugger(const hkArray<hkProcessContext *> &contexts,
                                   const hkVtableClassRegistry *classReg)
    : m_server(0), s_SuppressPollForNewClients(false), m_classReg(classReg),
      m_amTimingFrame(false), m_frameTimer("Frame Timer"),
      m_overrideFrameTimeIfZero(true) {
  for (int i = 0; i < contexts.getSize(); ++i)
    addContext(contexts[i]);
  hkSingleton_hkError_s_instance->sectionBegin(0x1293adef, "Visual Debugger");
  {
    char reportBuf[512];
    hkErrStream ostr(reportBuf, sizeof(reportBuf));
    ostr << "VDB Server instance has been created";
    hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 37);
  }
  hkProcessRegisterUtil::registerAllCommonProcesses();
  addDefaultProcess("Debug Display");
  addDefaultProcess("Shapes");
  addDefaultProcess("Mouse Picking");
  addDefaultProcess("RemoteObject");
  if (m_classReg)
    m_classReg->addReference();
  hkSingleton_hkError_s_instance->sectionEnd();
}
}   // namespace ns_hkVisualDebugger_ctor

// @f4 0x1419c5010
namespace ns_hkVisualDebugger_serve {
// Havok 2014.1 hkSocket.h
class hkSocket : public hkReferencedObject
{
	public:
		enum SOCKET_EVENTS
		{
			SOCKET_NOEVENTS = 0,
			SOCKET_CAN_READ = 1,
			SOCKET_CAN_WRITE = 2,
			SOCKET_CONNECT = 4,
			SOCKET_CLOSED = 8,
			SOCKET_ALLEVENTS = 0xff
		};

		virtual hkBool isOk() const = 0;
		virtual void close() = 0;
		virtual int read( void* buf, int nbytes) = 0;
		virtual int write( const void* buf, int nbytes) = 0;
		virtual hkResult connect( const char* remote, int port) = 0;
		virtual hkResult listen(int port) = 0;
		virtual hkResult asyncSelect(void* notificationHandle, hkUint32 message, SOCKET_EVENTS events) { return HK_FAILURE; }
		virtual bool canRead() { return false; }
		virtual hkSocket* pollForNewClient() = 0;
};

// hkSocket::create (static function pointer, not in the shared map)
extern hkSocket* (*hkSocket_create)();
// hkSingleton<hkError>::s_instance (static member name not in the shared map)
extern hkError* hkSingleton_hkError_s_instance;

// Havok 2014.1 hkVisualDebugger.h
class hkVisualDebugger : public hkReferencedObject
{
	public:
		void serve(int listenPort);

	protected:
		hkSocket* m_server;
};

// src: PC_PDB_2019 0x1419c5010
void hkVisualDebugger::serve(int listenPort)
{
	hkSingleton_hkError_s_instance->sectionBegin(0x1293ade8, "Serving");

	if( m_server == 0 )
	{
		hkResult result = HK_FAILURE;
		m_server = hkSocket_create();
		if( m_server )
		{
			result = m_server->listen(listenPort);
			if( result == HK_SUCCESS )
			{
				char reportBuf[512];
				hkErrStream ostr(reportBuf, sizeof(reportBuf));
				ostr << "Server created and will poll for new client(s) on port " << listenPort << " every frame";
				hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 111);
			}
			else
			{
				m_server->removeReference();
				m_server = 0;
			}
		}
		if( result != HK_SUCCESS )
		{
			char reportBuf[512];
			hkErrStream ostr(reportBuf, sizeof(reportBuf));
			ostr << "Server could not be created, please check that you platform supports sockets with the hkBase library";
			hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 122);
		}
	}
	else
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, sizeof(reportBuf));
		ostr << "Server has already been created, only one server allowed per visual debugger instance";
		hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 127);
	}

	hkSingleton_hkError_s_instance->sectionEnd();
}
}   // namespace ns_hkVisualDebugger_serve

// @f4 0x1419c51e0
namespace ns_hkVisualDebugger_capture_char {
extern hkError *hkSingleton_hkError_s_instance;
class hkFileSystem : public hkReferencedObject {
public:
  virtual void openReader();
  virtual hkRefNew<hkStreamWriter> openWriter(const char *, int) = 0;
};
extern hkFileSystem *hkSingleton_hkFileSystem_s_instance;
extern char string_1348[];
class hkSocket;
class hkStreamReader;
struct hkVisualDebuggerClient {
  hkSocket *m_socket;
  void *m_processHandler;
};
class hkVisualDebugger : public hkReferencedObject {
  char contextState[16];
  hkArray<hkVisualDebuggerClient> m_clients;

protected:
  void createClient(hkSocket *, hkStreamReader *, hkStreamWriter *);

public:
  void capture(const char *captureFilename);
  void createRequiredAndDefaultProcessList(hkVisualDebuggerClient &,
                                           hkStringBuf &);
};
// src: PC_PDB_2019 0x1419c51e0
void hkVisualDebugger::capture(const char *captureFilename) {
  hkSingleton_hkError_s_instance->sectionBegin(0x1293ade7, "Capturing");
  hkRefPtr<hkStreamWriter> writer =
      hkSingleton_hkFileSystem_s_instance->openWriter(captureFilename, 3);
  if (writer && writer->isOk()) {
    {
      char reportBuf[512];
      hkErrStream ostr(reportBuf, sizeof(reportBuf));
      ostr << "Capturing simulation state to '" << captureFilename
           << string_1348;
      hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 171);
    }
    createClient(0, 0, writer);
    hkVisualDebuggerClient &client = m_clients.back();
    hkStringBuf viewerNames;
    createRequiredAndDefaultProcessList(client, viewerNames);
    {
      char reportBuf[512];
      hkErrStream ostr(reportBuf, sizeof(reportBuf));
      ostr << viewerNames.cString();
      hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 182);
    }
  } else {
    char reportBuf[512];
    hkErrStream ostr(reportBuf, sizeof(reportBuf));
    ostr << "Capture file '" << captureFilename
         << "' could not be opened for writing";
    hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 186);
  }
  hkSingleton_hkError_s_instance->sectionEnd();
}
}   // namespace ns_hkVisualDebugger_capture_char

// @f4 0x1419c5990
namespace ns_hkVisualDebugger_removeDefaultProcess {
// hkVisualDebugger::removeDefaultProcess
// src: PC_PDB_2019 0x1419c5990

extern hkError*   hkSingleton_hkError_s_instance;
extern const char string_1637[];

class hkVisualDebugger {
public:
    void removeDefaultProcess(const char* processName);

    char                 pad00[0x78];
    hkArray<hkStringPtr> m_defaultProcesses;  // 78
};

void hkVisualDebugger::removeDefaultProcess(const char* processName)
{
    for (int i = 0; i < m_defaultProcesses.getSize(); ++i) {
        if (hkString::strCmp(m_defaultProcesses[i], processName) == 0) {
            m_defaultProcesses.removeAtAndCopy(i);
            return;
        }
    }
    hkSingleton_hkError_s_instance->sectionBegin(0x76565454, "removeDefaultProcess");
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "The default Process'" << processName << string_1637;
        hkError::messageReport(-1, buf, "hkVisualDebugger.cpp", 0x196);
    }
    hkSingleton_hkError_s_instance->sectionEnd();
}
}   // namespace ns_hkVisualDebugger_removeDefaultProcess

// @f4 0x1419c5f50
namespace ns_hkVisualDebugger_step {
extern "C" hkUint64 hkStopwatch_getTickCounter();
extern "C" hkUint64 hkStopwatch_getTicksPerSecond();

class hkStopwatch {
public:
    hkUint64 m_ticks_at_start;  // +0x00
    hkUint64 m_running_total;   // +0x08
    hkUint64 m_ticks_at_split;  // +0x10
    hkUint64 m_split_total;     // +0x18
    bool m_running_flag;        // +0x20
    int m_num_timings;          // +0x24

protected:
    static float divide64(hkUint64 a, hkUint64 b);

public:
    inline hkUint64 getElapsedTicks() const {
        hkUint64 t = m_running_total;
        if (m_running_flag) {
            t += hkStopwatch_getTickCounter() - m_ticks_at_start;
        }
        return t;
    }

    inline float getElapsedSeconds() const {
        return divide64(getElapsedTicks(), hkStopwatch_getTicksPerSecond());
    }

    inline void stop() {
        hkUint64 now = hkStopwatch_getTickCounter();
        m_running_flag = false;
        m_running_total += now - m_ticks_at_start;
        m_split_total += now - m_ticks_at_split;
        ++m_num_timings;
    }

    inline void reset() {
        m_ticks_at_start = 0;
        m_running_total = 0;
        m_ticks_at_split = 0;
        m_split_total = 0;
        m_num_timings = 0;
    }

    inline void start() {
        m_running_flag = true;
        m_ticks_at_start = hkStopwatch_getTickCounter();
        m_ticks_at_split = m_ticks_at_start;
    }
};

class hkVdbError {
public:
    virtual ~hkVdbError() {}
    virtual void p1() {}
    virtual void p2() {}
    virtual void p3() {}
    virtual void p4() {}
    virtual void p5() {}
    virtual void p6() {}
    virtual void p7() {}
    virtual void p8() {}
    virtual void p9() {}
    virtual void sectionBegin(int id, const char* name) = 0; // +0x50
    virtual void sectionEnd() = 0;                            // +0x58
};

extern hkVdbError* hkSingleton_hkError_s_instance;

class hkProcessHandler {
public:
    virtual ~hkProcessHandler() {}
    virtual void p1() {}
    virtual void p2() {}
    virtual void p3() {}
    virtual void p4() {}
    virtual bool isOk() const { return false; } // +0x28
    virtual void p6() {}
    virtual void step(float frameTimeMs) {} // +0x38
};

class hkServerProcessHandler {
public:
    hkUint8 m_pad[0x18];
    hkProcessHandler* m_handler; // wait: secondary base at +0x18
};

struct hkVdbProcessHandler : public hkReferencedObject {
    hkUint8 m_pad[8];
    hkProcessHandler m_iface; // +0x18
};

struct hkVdbClient {
    void* m_socket;
    hkVdbProcessHandler* m_handler;
};

static inline float hkFabsF(float r) {
    __m128i v = _mm_castps_si128(_mm_load_ss(&r));
    v = _mm_slli_epi32(v, 1);
    v = _mm_srli_epi32(v, 1);
    return _mm_cvtss_f32(_mm_castsi128_ps(v));
}

class hkVisualDebugger {
public:
    virtual ~hkVisualDebugger() {}
    virtual void p1() {}
    virtual void p2() {}
    virtual void p3() {}
    virtual void p4() {}
    virtual void pollForNewClients() = 0; // +0x28

    hkUint8 m_pad0[0x18];
    hkArray<hkVdbClient> m_clients;       // +0x20
    hkUint8 m_pad1[0x68];
    bool m_useDefaultTimer;               // +0x98
    hkStopwatch m_frameTimer;             // +0xa0
    hkUint8 m_pad2[0x08];
    bool m_suppressTimerWarning;          // +0xd0

protected:
    void writeStep(int clientIndex, float frameTimeMs);
    void deleteClient(int clientIndex);
public:
    void step(float frameTimeInMs);
};

void hkVisualDebugger::step(float frameTimeInMs) {
    float timeMs = 16.0f;
    if (m_useDefaultTimer) {
        timeMs = m_frameTimer.getElapsedSeconds() * 1000.0f;
        m_frameTimer.stop();
    }
    m_useDefaultTimer = true;
    if (hkFabsF(frameTimeInMs) > 1.1920928955078125e-07f || !m_suppressTimerWarning) {
        timeMs = frameTimeInMs;
    }

    pollForNewClients();

    for (int i = m_clients.getSize() - 1; i >= 0; --i) {
        hkVdbClient* clients = m_clients.begin();
        if (clients[i].m_handler->m_iface.isOk()) {
            clients[i].m_handler->m_iface.step(timeMs);
            writeStep(i, timeMs);
        }
        if (!clients[i].m_handler->m_iface.isOk()) {
            hkSingleton_hkError_s_instance->sectionBegin(0x76e3a642, "Client Dies");
            {
                char buf[512];
                hkErrStream err(buf, 512);
                err << "Client has died, cleaning up (host name not available at present)";
                hkError::messageReport(-1, buf, "hkVisualDebugger.cpp", 0x170);
            }
            hkSingleton_hkError_s_instance->sectionEnd();
            deleteClient(i);
        }
    }

    if (m_useDefaultTimer) {
        m_frameTimer.reset();
        m_frameTimer.start();
    }
}
}   // namespace ns_hkVisualDebugger_step
