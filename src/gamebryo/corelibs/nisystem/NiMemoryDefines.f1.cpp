// Functions of gamebryo/corelibs/nisystem/NiMemoryDefines in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>

// @f4 0x141b38bd0
namespace ns_StartAddress_helper_4 {
struct PreparsedData;
struct HidCaps {
  unsigned short usage, usagePage;
  unsigned short inputReportLength, outputReportLength, featureReportLength;
  unsigned short reserved[17];
  unsigned short linkCollectionNodes, inputButtonCaps, inputValueCaps, inputDataIndices;
  unsigned short outputButtonCaps, outputValueCaps, outputDataIndices;
  unsigned short featureButtonCaps, featureValueCaps, featureDataIndices;
};
struct HidButtonCaps {
  unsigned char descriptor[72];
};
struct HidValueCaps {
  unsigned short usagePage;
  unsigned char reportID, isAlias;
  unsigned short bitField, linkCollection, linkUsage, linkUsagePage;
  unsigned char isRange, isStringRange, isDesignatorRange, isAbsolute, hasNull, reserved;
  unsigned short bitSize, reportCount, reserved2[5];
  unsigned unitsExp, units;
  int logicalMin, logicalMax, physicalMin, physicalMax;
  unsigned short usage, reportIndices[7];
};
struct MotionDeviceInfo {
  unsigned char identification[0x22];
  unsigned short firmware;
  unsigned char capabilities[12];
};
// Registration copies the numeric handle and report metadata into a device slot.
struct PadDescription {
  uintptr_t path;
  int id;
  uintptr_t handle, thread;
  unsigned short group, padIndex;
  int protocolVersion;
  unsigned char wireless, reportInfo[6], flags;
  char manufacturer[129], product[129], serial[129];
  MotionDeviceInfo info;
};
struct ControllerDevice {
  wchar_t *path;
  int id;
  void *handle, *thread;
  unsigned short group, padIndex;
  int protocolVersion;
  unsigned char wireless, reportInfo[6], flags;
  char manufacturer[129], product[129], serial[129];
  MotionDeviceInfo info;
};
struct CalibrationData {
  short gyroBias[3], gyroLimits[3][2], referenceSpeed[2], accelLimits[3][2];
  short reserved;
};
struct ControllerSample {
  unsigned __int64 timestamp;
  unsigned char group, index;
  unsigned flags;
  unsigned char parameters[6];
  unsigned short firstValue;
  unsigned char mode;
  unsigned short values[6];
  unsigned char reserved, rangeA, rangeB;
  unsigned short limits[4];
};
extern void *(*libpadDisconnect_data_3)(size_t);
extern void (*std_Alloc_destroy_Fn_data)(void *);
extern unsigned char StartAddress_data;
extern unsigned uPeriod;
extern void *libpadDisconnect_data_2[8];
extern "C" unsigned char HidD_GetPreparsedData(void *, PreparsedData **);
extern "C" unsigned char HidD_FreePreparsedData(PreparsedData *);
extern "C" unsigned char HidD_GetFeature(void *, void *, unsigned long);
extern "C" long HidP_GetCaps(PreparsedData *, HidCaps *);
extern "C" long HidP_GetButtonCaps(int, HidButtonCaps *, unsigned short *, PreparsedData *);
extern "C" long HidP_GetValueCaps(int, HidValueCaps *, unsigned short *, PreparsedData *);
extern "C" {
__declspec(dllimport) void *GetCurrentThread();
__declspec(dllimport) int SetThreadPriority(void *, int);
__declspec(dllimport) unsigned long GetLastError();
__declspec(dllimport) int ReadFile(void *, void *, unsigned long, unsigned long *, void *);
__declspec(dllimport) unsigned timeBeginPeriod(unsigned);
__declspec(dllimport) unsigned timeEndPeriod(unsigned);
__declspec(dllimport) void Sleep(unsigned long);
__declspec(dllimport) int TerminateThread(void *, unsigned);
__declspec(dllimport) void _endthread();
}
extern void StartAddress_helper_16(ControllerDevice *, const unsigned char *);
extern int libpadDisconnect(unsigned);
extern void StartAddress_helper_15(CalibrationData *, const unsigned char *, bool);
extern int libpadCreateDevice(int, int, const char *, const MotionDeviceInfo *, int,
                         CalibrationData *, unsigned char);
extern int jediIsInitialized();
extern unsigned __int64 libpadGetSystemTime();
extern void StartAddress_helper_14(ControllerDevice *, const unsigned char *, unsigned, bool,
                          ControllerSample *);
extern void libpadAppendReceiveData(unsigned, const ControllerSample *);
extern void libpadDeleteDevice(unsigned);
extern int libpadDeviceLock();
extern void libpadDeviceUnlock();

static inline void *Allocate(size_t size) {
  return libpadDisconnect_data_3 ? libpadDisconnect_data_3(size) : malloc(size);
}
static inline void FreeIfAllocated(void *buffer, void (*&release)(void *)) {
  if (buffer) {
    if (release) {
      release(buffer);
      release = std_Alloc_destroy_Fn_data;
    } else {
      free(buffer);
    }
  }
}
static inline bool HasFeature(const HidValueCaps *features, int count, unsigned short page,
                              unsigned short usage, unsigned short length, int reportID) {
  for (ptrdiff_t i = 0; i < count; ++i) {
    const HidValueCaps &f = features[i];
    if (f.usagePage == page && f.usage == usage && f.reportCount == length &&
        (reportID < 0 || f.reportID == reportID))
      return true;
  }
  return false;
}

struct PendingPad {
  bool active;
  int id;
};
extern PendingPad StartAddress_data_5[4];
extern "C" unsigned char HidD_SetFeature(void *, void *, unsigned long);
extern void StartAddress_helper_18(ControllerDevice *);
extern void StartAddress_helper_3(ControllerDevice *);
extern unsigned short get2BytesLe(const unsigned char *);
extern bool isJedi_u_short_u_short_int(unsigned short, unsigned short, int);
extern ControllerDevice *StartAddress_helper_10(const unsigned char *, unsigned char);
extern ControllerDevice *StartAddress_helper_5(const PadDescription *, wchar_t *, unsigned char);
extern int StartAddress_helper_8(ControllerDevice *);

static __forceinline void ClearPendingPad(int id) {
  for (ptrdiff_t i = 0; i < 4; ++i) {
    PendingPad &slot = StartAddress_data_5[i];
    if (slot.id == id) {
      slot.id = 0;
      slot.active = false;
      break;
    }
  }
}

static __forceinline void WaitForReport() {
  timeBeginPeriod(uPeriod);
  Sleep(2);
  timeEndPeriod(uPeriod);
}

void StartAddress_helper_4(ControllerDevice *device) {
  SetThreadPriority(GetCurrentThread(), 15);
  void *thread = device->thread;
  ControllerDevice *pad = 0;
  bool connected = false;
  bool waitingForDisconnect = false;
  bool pending = true;
  PreparsedData *data;
  if (HidD_GetPreparsedData(device->handle, &data)) {
    HidCaps caps;
    memset(&caps, 0, sizeof(caps));
    HidP_GetCaps(data, &caps);
    unsigned short buttonCount = caps.inputButtonCaps;
    HidButtonCaps *buttons =
        static_cast<HidButtonCaps *>(Allocate(buttonCount * sizeof(HidButtonCaps)));
    if (buttons)
      HidP_GetButtonCaps(0, buttons, &buttonCount, data);
    unsigned short valueCount = caps.inputValueCaps;
    HidValueCaps *values =
        static_cast<HidValueCaps *>(Allocate(valueCount * sizeof(HidValueCaps)));
    if (values)
      HidP_GetValueCaps(0, values, &valueCount, data);
    unsigned short featureCount = caps.featureValueCaps;
    HidValueCaps *features =
        static_cast<HidValueCaps *>(Allocate(featureCount * sizeof(HidValueCaps)));
    if (features)
      HidP_GetValueCaps(2, features, &featureCount, data);
    unsigned long inputLength = caps.inputReportLength;
    unsigned char *input = static_cast<unsigned char *>(Allocate(inputLength));
    unsigned long featureLength = caps.featureReportLength;
    size_t featureSize = featureLength;
    unsigned char *feature = static_cast<unsigned char *>(Allocate(featureSize));
    void (*release)(void *);
    if (inputLength >= 64 && featureLength >= 49) {
      if (!input || !feature) {
        release = std_Alloc_destroy_Fn_data;
        // Neither report buffer is released on this path.
        goto freeDescriptors;
      }
      bool firmware = HasFeature(features, featureCount, 0xff80, 0x43, 48, 0xa3);
      bool calibration = HasFeature(features, featureCount, 0xff00, 0x24, 36, 2);
      bool adapter = HasFeature(features, featureCount, 0xff80, 0x57, 48, 0xe1);
      bool pairing = HasFeature(features, featureCount, 0xff02, 0x21, 15, 0x12);
      bool identity = HasFeature(features, featureCount, 0xff80, 0x57, 4, 0xe3);
      bool control = HasFeature(features, featureCount, 0xff80, 0x57, 16, -1);
      if (firmware && calibration && pairing && adapter && control && identity) {
        memset(feature, 0, featureSize);
        feature[0] = 0xe1;
        if (HidD_GetFeature(device->handle, feature, 49)) {
          if (!libpadDeviceLock()) {
            StartAddress_helper_16(device, feature);
            libpadDeviceUnlock();
          }
          while (jediIsInitialized() && StartAddress_data) {
            if (!ReadFile(device->handle, input, inputLength, &inputLength, 0))
              break;
            unsigned char status = input[31];
            if (waitingForDisconnect) {
              if (!(status & 4)) {
                timeBeginPeriod(uPeriod);
                // The waiting path joins the delay after starting the timer period.
                goto sleep;
              }
              waitingForDisconnect = false;
              WaitForReport();
              continue;
            } else {
              if (connected) {
                if (status & 4) {
                  if (pad->flags) {
                    StartAddress_helper_18(pad);
                  } else if (!libpadDeviceLock()) {
                    if (pad->wireless) {
                      libpadDeleteDevice(pad->id);
                      StartAddress_helper_3(pad);
                    }
                    libpadDeviceUnlock();
                  }
                  pad = 0;
                  // Both detach paths clear the connection before the pending check.
                  goto disconnected;
                } else {
                  ControllerSample sample;
                  memset(&sample, 0, sizeof(sample));
                  sample.timestamp = libpadGetSystemTime();
                  sample.group = 0;
                  StartAddress_helper_14(pad, input, inputLength > 78 ? 78 : inputLength, false,
                                &sample);
                  libpadAppendReceiveData(pad->id, &sample);
                }
              } else if (!(status & 4)) {
                PadDescription description;
                memset(&description, 0, sizeof(description));
                memset(feature, 0, featureSize);
                feature[0] = 0xe3;
                if (!HidD_GetFeature(device->handle, feature, 5)) {
                  GetLastError();
                  break;
                }
                unsigned short group = get2BytesLe(feature + 1);
                description.group = group;
                description.padIndex = get2BytesLe(feature + 3);
                description.protocolVersion = device->protocolVersion;
                description.wireless = 1;
                description.flags = 0;
                if (!isJedi_u_short_u_short_int(group, description.padIndex, description.protocolVersion)) {
                  connected = false;
                  break;
                }
                memset(feature, 0, featureSize);
                feature[0] = 0x12;
                if (!HidD_GetFeature(device->handle, feature, 16)) {
                  GetLastError();
                  break;
                }
                for (int i = 0; i < 6; ++i) {
                  description.reportInfo[i] = feature[6 - i];
                  device->reportInfo[i] = feature[15 - i];
                }
                memcpy(description.manufacturer, device->manufacturer,
                       sizeof(description.manufacturer));
                memcpy(description.product, device->product, sizeof(description.product));
                memcpy(description.serial, device->serial, sizeof(description.serial));
                description.handle = reinterpret_cast<uintptr_t>(device->handle);
                pad = StartAddress_helper_10(description.reportInfo, 6);
                if (pad) {
                  memset(feature, 0, featureSize);
                  feature[0] = 0xe2;
                  feature[1] = 2;
                  if (!HidD_SetFeature(device->handle, feature, 17)) {
                    GetLastError();
                    break;
                  }
                  waitingForDisconnect = true;
                } else {
                  pad = StartAddress_helper_5(&description, device->path, 1);
                  if (pad) {
                    connected = true;
                    memset(feature, 0, featureSize);
                    feature[0] = 0xa3;
                    if (!HidD_GetFeature(device->handle, feature, 49)) {
                      GetLastError();
                      break;
                    }
                    if (!libpadDeviceLock()) {
                      StartAddress_helper_16(pad, feature);
                      libpadDeviceUnlock();
                    }
                    if (pad->info.firmware < 0x3100) {
                      libpadDisconnect(pad->id);
                      waitingForDisconnect = true;
                      // Old firmware skips the pending slot update for this report.
                      WaitForReport();
                      continue;
                    }
                    CalibrationData report;
                    memset(&report, 0, sizeof(report));
                    memset(feature, 0, featureSize);
                    feature[0] = 2;
                    if (!HidD_GetFeature(device->handle, feature, 37)) {
                      GetLastError();
                      break;
                    }
                    StartAddress_helper_15(&report, feature, true);
                    if (libpadCreateDevice(pad->id, pad->protocolVersion, pad->serial, &pad->info, 0,
                                      &report, calibration) < 0)
                      break;
                  } else {
                    memset(feature, 0, featureSize);
                    feature[0] = 0xe2;
                    feature[1] = 2;
                    if (!HidD_SetFeature(device->handle, feature, 17)) {
                      GetLastError();
                      break;
                    }
                    waitingForDisconnect = true;
                  disconnected:
                    connected = false;
                  }
                }
              }
              if (pending) {
                ClearPendingPad(device->id);
                pending = false;
              }
            }
            timeBeginPeriod(uPeriod);
          sleep:
            Sleep(2);
            timeEndPeriod(uPeriod);
          }
        } else {
          GetLastError();
        }
      }
    }
    if (pending)
      ClearPendingPad(device->id);
    release = std_Alloc_destroy_Fn_data;
    FreeIfAllocated(input, release);
    FreeIfAllocated(feature, release);
  freeDescriptors:
    FreeIfAllocated(buttons, release);
    FreeIfAllocated(values, release);
    FreeIfAllocated(features, release);
    HidD_FreePreparsedData(data);
    if (connected) {
      if (pad->flags)
        StartAddress_helper_18(pad);
      else {
        if (pad->wireless)
          libpadDeleteDevice(pad->id);
        StartAddress_helper_8(pad);
      }
    }
  }
  StartAddress_helper_8(device);
  if (!StartAddress_data)
    TerminateThread(thread, 0);
  else {
    for (ptrdiff_t i = 0; i < 8; ++i) {
      void **slot = &libpadDisconnect_data_2[i];
      if (*slot == thread) {
        *slot = 0;
        break;
      }
    }
  }
  _endthread();
}
}   // namespace ns_StartAddress_helper_4

// @f4 0x141b3a070
namespace ns_StartAddress_helper_9 {
struct PreparsedData;
struct HidCaps {
  unsigned short usage, usagePage;
  unsigned short inputReportLength, outputReportLength, featureReportLength;
  unsigned short reserved[17];
  unsigned short linkCollectionNodes, inputButtonCaps, inputValueCaps, inputDataIndices;
  unsigned short outputButtonCaps, outputValueCaps, outputDataIndices;
  unsigned short featureButtonCaps, featureValueCaps, featureDataIndices;
};
struct HidButtonCaps {
  unsigned char descriptor[72];
};
struct HidValueCaps {
  unsigned short usagePage;
  unsigned char reportID, isAlias;
  unsigned short bitField, linkCollection, linkUsage, linkUsagePage;
  unsigned char isRange, isStringRange, isDesignatorRange, isAbsolute, hasNull, reserved;
  unsigned short bitSize, reportCount, reserved2[5];
  unsigned unitsExp, units;
  int logicalMin, logicalMax, physicalMin, physicalMax;
  unsigned short usage, reportIndices[7];
};
struct MotionDeviceInfo {
  unsigned char identification[0x22];
  unsigned short firmware;
  unsigned char capabilities[12];
};
struct ControllerDevice {
  wchar_t *path;
  int id;
  void *handle, *thread;
  unsigned short group, padIndex;
  int protocolVersion;
  unsigned char wireless, reportInfo[6], flags;
  char manufacturer[129], product[129], serial[129];
  MotionDeviceInfo info;
};
struct CalibrationData {
  short gyroBias[3], gyroLimits[3][2], referenceSpeed[2], accelLimits[3][2];
  short reserved;
};
struct ControllerSample {
  unsigned __int64 timestamp;
  unsigned char group, index;
  unsigned flags;
  unsigned char parameters[6];
  unsigned short firstValue;
  unsigned char mode;
  unsigned short values[6];
  unsigned char reserved, rangeA, rangeB;
  unsigned short limits[4];
};
extern void *(*libpadDisconnect_data_3)(size_t);
extern void (*std_Alloc_destroy_Fn_data)(void *);
extern unsigned char StartAddress_data;
extern unsigned uPeriod;
extern void *libpadDisconnect_data_2[8];
extern "C" unsigned char HidD_GetPreparsedData(void *, PreparsedData **);
extern "C" unsigned char HidD_FreePreparsedData(PreparsedData *);
extern "C" unsigned char HidD_GetFeature(void *, void *, unsigned long);
extern "C" long HidP_GetCaps(PreparsedData *, HidCaps *);
extern "C" long HidP_GetButtonCaps(int, HidButtonCaps *, unsigned short *, PreparsedData *);
extern "C" long HidP_GetValueCaps(int, HidValueCaps *, unsigned short *, PreparsedData *);
extern "C" {
__declspec(dllimport) void *GetCurrentThread();
__declspec(dllimport) int SetThreadPriority(void *, int);
__declspec(dllimport) unsigned long GetLastError();
__declspec(dllimport) int ReadFile(void *, void *, unsigned long, unsigned long *, void *);
__declspec(dllimport) unsigned timeBeginPeriod(unsigned);
__declspec(dllimport) unsigned timeEndPeriod(unsigned);
__declspec(dllimport) void Sleep(unsigned long);
__declspec(dllimport) int CloseHandle(void *);
__declspec(dllimport) int TerminateThread(void *, unsigned);
__declspec(dllimport) void _endthread();
}
extern void StartAddress_helper_16(ControllerDevice *, const unsigned char *);
extern int libpadDisconnect(unsigned);
extern void StartAddress_helper_15(CalibrationData *, const unsigned char *, bool);
extern int libpadCreateDevice(int, int, const char *, const MotionDeviceInfo *, int, CalibrationData *,
                         unsigned char);
extern int jediIsInitialized();
extern unsigned __int64 libpadGetSystemTime();
extern void StartAddress_helper_14(ControllerDevice *, const unsigned char *, unsigned, bool, ControllerSample *);
extern void libpadAppendReceiveData(unsigned, const ControllerSample *);
extern void libpadDeleteDevice(unsigned);
extern int libpadDeviceLock();
extern void libpadDeviceUnlock();

static inline void *Allocate(size_t size) {
  return libpadDisconnect_data_3 ? libpadDisconnect_data_3(size) : malloc(size);
}
static inline void Free(void *buffer) {
  if (std_Alloc_destroy_Fn_data)
    std_Alloc_destroy_Fn_data(buffer);
  else
    free(buffer);
}
static inline void FreeIfAllocated(void *buffer, void (*&release)(void *)) {
  if (!buffer)
    return;
  if (release) {
    release(buffer);
    release = std_Alloc_destroy_Fn_data;
  } else {
    free(buffer);
  }
}
static inline bool HasFeature(const HidValueCaps *features, int count, unsigned short page,
                              unsigned short usage, unsigned short length, int reportID) {
  for (ptrdiff_t i = 0; i < count; ++i) {
    const HidValueCaps &f = features[i];
    if (f.usagePage == page && f.usage == usage && f.reportCount == length &&
        (reportID < 0 || f.reportID == reportID))
      return true;
  }
  return false;
}

// Only input reports use a variable transfer length. Feature reads use fixed sizes.
struct ReportState {
  unsigned long transferLength;
  unsigned short descriptorCount;
};

struct ControllerReports {
  ReportState feature;
  ReportState input;
  unsigned short inputValueCount;
  PreparsedData *data;
};

void StartAddress_helper_9(ControllerDevice *device) {
  SetThreadPriority(GetCurrentThread(), 15);
  void *thread = device->thread;
  ControllerReports reports;
  if (HidD_GetPreparsedData(device->handle, &reports.data)) {
    HidCaps caps;
    memset(&caps, 0, sizeof(caps));
    HidP_GetCaps(reports.data, &caps);

    unsigned short &buttonCount = reports.input.descriptorCount;
    buttonCount = caps.inputButtonCaps;
    HidButtonCaps *buttons =
        static_cast<HidButtonCaps *>(Allocate(buttonCount * sizeof(HidButtonCaps)));
    HidP_GetButtonCaps(0, buttons, &buttonCount, reports.data);

    reports.inputValueCount = caps.inputValueCaps;
    HidValueCaps *values =
        static_cast<HidValueCaps *>(Allocate(reports.inputValueCount * sizeof(HidValueCaps)));
    HidP_GetValueCaps(0, values, &reports.inputValueCount, reports.data);

    reports.feature.descriptorCount = caps.featureValueCaps;
    HidValueCaps *features =
        static_cast<HidValueCaps *>(Allocate(reports.feature.descriptorCount * sizeof(HidValueCaps)));
    HidP_GetValueCaps(2, features, &reports.feature.descriptorCount, reports.data);

    unsigned long &inputLength = reports.input.transferLength;
    inputLength = caps.inputReportLength;
    unsigned char *input = static_cast<unsigned char *>(Allocate(inputLength));
    unsigned long featureLength = caps.featureReportLength;
    size_t featureSize = featureLength;
    unsigned char *feature = static_cast<unsigned char *>(Allocate(featureSize));
    void (*release)(void *);
    if (inputLength >= 64 && featureLength >= 49) {
      if (!input || !feature) {
        release = std_Alloc_destroy_Fn_data;
        // A missing buffer jumps directly to descriptor cleanup.
        goto freeDescriptors;
      }
      memset(input, 0, inputLength);
      if (device->protocolVersion >= 19) {
        bool firmwareSupported =
            HasFeature(features, reports.feature.descriptorCount, 0xff80, 0x43, 48, 0xa3);
        bool incompatible =
            HasFeature(features, reports.feature.descriptorCount, 0xff04, 0x27, 52, 6);
        if (!incompatible && firmwareSupported) {
          // The optional feature scan rejoins initialization on a hit or a miss.
          for (int i = 0; i < reports.feature.descriptorCount; ++i) {
            const HidValueCaps &f = features[i];
            if (f.usagePage == 0xff02 && f.usage == 0x22 && f.reportCount == 22)
              break;
          }
          memset(feature, 0, featureSize);
          feature[0] = 0xa3;
          if (HidD_GetFeature(device->handle, feature, 49)) {
            StartAddress_helper_16(device, feature);
            if (device->info.firmware >= 0x3100 && libpadDisconnect(device->id) >= 0) {
              CalibrationData calibration;
              memset(&calibration, 0, sizeof(calibration));
              memset(feature, 0, featureSize);
              feature[0] = 2;
              if (HidD_GetFeature(device->handle, feature, 37)) {
                StartAddress_helper_15(&calibration, feature, false);
                if (libpadCreateDevice(device->id, device->protocolVersion, device->serial, &device->info, 0,
                                  &calibration, true) >= 0) {
                  while (jediIsInitialized() && StartAddress_data) {
                    if (!ReadFile(device->handle, input, inputLength, &inputLength, 0))
                      break;
                    ControllerSample sample;
                    memset(&sample, 0, sizeof(sample));
                    sample.timestamp = libpadGetSystemTime();
                    sample.group = false;
                    StartAddress_helper_14(device, input, 78ul < inputLength ? 78ul : inputLength,
                                  false, &sample);
                    libpadAppendReceiveData(device->id, &sample);
                    timeBeginPeriod(uPeriod);
                    Sleep(2);
                    timeEndPeriod(uPeriod);
                  }
                }
              } else
                GetLastError();
            }
          } else
            GetLastError();
        }
      }
    }
    release = std_Alloc_destroy_Fn_data;
    FreeIfAllocated(input, release);
    FreeIfAllocated(feature, release);
  freeDescriptors:
    FreeIfAllocated(buttons, release);
    FreeIfAllocated(values, release);
    FreeIfAllocated(features, release);
    HidD_FreePreparsedData(reports.data);
  }
  libpadDeleteDevice(device->id);
  if (!libpadDeviceLock()) {
    if (!device->wireless)
      CloseHandle(device->handle);
    Free(device->path);
    memset(device, 0, sizeof(*device));
    libpadDeviceUnlock();
  }
  if (!StartAddress_data)
    TerminateThread(thread, 0);
  else {
    for (ptrdiff_t i = 0; i < 8; ++i) {
      void **slot = &libpadDisconnect_data_2[i];
      if (*slot == thread) {
        *slot = 0;
        break;
      }
    }
  }
  _endthread();
}
}   // namespace ns_StartAddress_helper_9

// @f4 0x141b3aed0
namespace ns_StartAddress_helper_12 {
// HID feature-report read (no PDB name; same library as tried/0x141b37e50, whose HID types are reused here).
struct PreparsedData;
struct HidCaps {
  unsigned short usage, usagePage;
  unsigned short inputReportLength, outputReportLength, featureReportLength;
  unsigned short reserved[17];
  unsigned short linkCollectionNodes, inputButtonCaps, inputValueCaps, inputDataIndices;
  unsigned short outputButtonCaps, outputValueCaps, outputDataIndices;
  unsigned short featureButtonCaps, featureValueCaps, featureDataIndices;
};
extern void *(*libpadDisconnect_data_3)(size_t); // optional user allocator
extern void (*std_Alloc_destroy_Fn_data)(void *);   // optional user free
extern "C" unsigned char HidD_GetPreparsedData(void *, PreparsedData **);
extern "C" unsigned char HidD_FreePreparsedData(PreparsedData *);
extern "C" long HidP_GetCaps(PreparsedData *, HidCaps *);
extern "C" unsigned char HidD_GetFeature(void *, void *, unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

enum ReportStatus {
  reportOk = 0,
  reportFailed = 0x8001002b,
  lengthExceeded = 0x80010028,
  insufficientMemory = 0x80010004
};

unsigned StartAddress_helper_12(void *handle, unsigned char *data, unsigned char count, unsigned short length) {
  memset(data, 0, count);
  if (handle) {
    PreparsedData *preparsed;
    if (!HidD_GetPreparsedData(handle, &preparsed))
      return reportFailed;
    HidCaps caps;
    memset(&caps, 0, sizeof(caps));
    if (HidP_GetCaps(preparsed, &caps) != 0x110000) {
      HidD_FreePreparsedData(preparsed);
      return reportFailed;
    }
    unsigned featureLength = caps.featureReportLength;
    size_t size = featureLength;
    if (featureLength >= length) {
      unsigned char *buffer =
          static_cast<unsigned char *>(libpadDisconnect_data_3 ? libpadDisconnect_data_3(featureLength) : malloc(featureLength));
      if (buffer) {
        if (featureLength > 64) {
          // The listing tests the count as a signed int loop bound (movzx, test, jle), stores 0xff to the first byte
          // only and returns: a loop over the output that returns on its first pass (it also leaks the buffer and
          // the preparsed data, as the game does).
          for (int i = 0; i < count; ++i) {
            data[i] = 0xff;
            return reportOk;
          }
        }
        memset(buffer, 0, size);
        buffer[0] = length == 7 ? 0xe5 : 0x12;
        if (HidD_GetFeature(handle, buffer, length)) {
          for (int i = 0; i < count; ++i)
            data[i] = buffer[6 - i];
          if (std_Alloc_destroy_Fn_data)
            std_Alloc_destroy_Fn_data(buffer);
          else
            free(buffer);
          HidD_FreePreparsedData(preparsed);
        } else {
          if (std_Alloc_destroy_Fn_data)
            std_Alloc_destroy_Fn_data(buffer);
          else
            free(buffer);
          GetLastError();
          HidD_FreePreparsedData(preparsed);
          return reportFailed;
        }
      } else {
        HidD_FreePreparsedData(preparsed);
        return insufficientMemory;
      }
    } else {
      HidD_FreePreparsedData(preparsed);
      return lengthExceeded;
    }
  }
  return reportOk;
}
}   // namespace ns_StartAddress_helper_12

// @f4 0x141b3c880
namespace ns_StartAddress_helper_17 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);

int libpadDeviceLock(); // _libpadDeviceLock
void libpadDeviceUnlock(); // _libpadDeviceUnlock

struct PadDevice
{
    wchar_t* name;
    uint32_t deviceId;
    uint32_t unknown00c;
    void* handle;
    uint64_t unknown018;
    uint16_t unknown020;
    uint16_t unknown022;
    uint32_t unknown024;
    uint8_t unknown028;
    uint8_t unknown029[7];
    uint8_t unknown030[0x80];
    uint8_t unknown0b0;
    uint8_t unknown0b1[0x81];
    uint8_t unknown132[0x81];
    uint8_t unknown1b3[0x35];
};

PadDevice* StartAddress_helper_2(const wchar_t* name, bool value, uint32_t deviceId);
extern void (*std_Alloc_destroy_Fn_data)(void*);

// src: unknown (no PDB)
PadDevice* StartAddress_helper_17(PadDevice* device, const wchar_t* name, void* handle)
{
    if (libpadDeviceLock() != 0) {
        return 0;
    }
    if (device == 0) {
        return 0;
    }
    uint32_t deviceId = device->deviceId;
    if (deviceId >= 1 && deviceId <= 8) {
        uint8_t savedBuf[0x1e8];
        PadDevice& saved = *reinterpret_cast<PadDevice*>(savedBuf);
        saved.handle = handle;
        saved.unknown020 = device->unknown020;
        saved.unknown022 = device->unknown022;
        saved.unknown024 = device->unknown024;
        saved.unknown028 = 0;
        saved.unknown029[0] = device->unknown029[0];
        saved.unknown029[1] = device->unknown029[1];
        saved.unknown029[6] = 0;
        for (int i = 2; i < 6; ++i) {
            saved.unknown029[i] = device->unknown029[i];
        }
        memcpy(saved.unknown030, device->unknown030, sizeof(saved.unknown030));
        saved.unknown0b0 = device->unknown0b0;
        memcpy(savedBuf + 0xb1, device->unknown0b1, 0x81);
        memcpy(savedBuf + 0x132, device->unknown132, 0x81);

        if (device->unknown028 == 0) {
            CloseHandle(device->handle);
        }
        if (std_Alloc_destroy_Fn_data != 0) {
            std_Alloc_destroy_Fn_data(device->name);
        } else {
            free(device->name);
        }
        memset(device, 0, sizeof(PadDevice));

        PadDevice* result = StartAddress_helper_2(name, true, deviceId);
        if (result != 0) {
            result->handle = saved.handle;
            result->unknown020 = saved.unknown020;
            result->unknown022 = saved.unknown022;
            result->unknown024 = saved.unknown024;
            result->unknown028 = saved.unknown028;
            result->unknown029[6] = saved.unknown029[6];
            memcpy(result->unknown029, saved.unknown029, 6);
            uint8_t* dst30 = result->unknown030;
            memcpy(dst30, saved.unknown030, 0x80);
            result->unknown0b0 = saved.unknown0b0;
            memcpy(result->unknown0b1, savedBuf + 0xb1, 0x81);
            memcpy(result->unknown132, saved.unknown132, sizeof(result->unknown132));
        }
        libpadDeviceUnlock();
        return result;
    }
    return 0;
}
}   // namespace ns_StartAddress_helper_17
