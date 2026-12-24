// Functions of bsscript/BSScriptErrorLogger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x14270b000
namespace ns_BSScript_FormatError_char_char_char_char_BSScript_ErrorLogger_Severity_char_u_int {
class BSFixedString {
  const char *data;

public:
  BSFixedString();
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
  const char *QString() const;
};
extern BSFixedString sInfoSeverityC_BSScriptErrorLogger, sWarningSeverityC_BSScriptErrorLogger, sErrorSeverityC_BSScriptErrorLogger, sFatalSeverityC_BSScriptErrorLogger,
    sInvalidSeverityC_BSScriptErrorLogger;
extern const char *sformatStringC_BSScriptErrorLogger;
extern size_t uiformatStringLenC_BSScriptErrorLogger;
extern unsigned S4_BSScriptErrorLogger;
extern int BSsprintf_char_u_int64_char(char *, size_t, const char *, ...);
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS_2) {
    etMemContextS_2 = category;
  }
  void restore() { etMemContextS_2 = previous; }
};
namespace BSScript {
class ErrorLogger {
public:
  enum Severity { Info, Warning, Error, Fatal, Unknown };
};

// src: PC_PDB_2019 0x14270b000
void FormatError(const char *asSelfName, const char *asObjName,
                 const char *asFuncName, const char *asText,
                 ErrorLogger::Severity aeSeverity, char *apOut,
                 unsigned auiStringSize) {
  // static const size_t uiformatStringLenC = strlen(sformatStringC); (guard $S4 = S4_BSScriptErrorLogger)
  if (!(S4_BSScriptErrorLogger & 1)) {
    S4_BSScriptErrorLogger |= 1;
    uiformatStringLenC_BSScriptErrorLogger = strlen(sformatStringC_BSScriptErrorLogger);
  }
  if (apOut) {
    MemoryContext context(18);
    {
      BSFixedString sseverity;
      switch (aeSeverity) {
      case ErrorLogger::Info:
        sseverity = sInfoSeverityC_BSScriptErrorLogger;
        break;
      case ErrorLogger::Warning:
        sseverity = sWarningSeverityC_BSScriptErrorLogger;
        break;
      case ErrorLogger::Error:
        sseverity = sErrorSeverityC_BSScriptErrorLogger;
        break;
      case ErrorLogger::Fatal:
        sseverity = sFatalSeverityC_BSScriptErrorLogger;
        break;
      case ErrorLogger::Unknown:
        sseverity = sInvalidSeverityC_BSScriptErrorLogger;
        break;
      }
      size_t prefixLength = uiformatStringLenC_BSScriptErrorLogger + strlen(sseverity.QString()) +
                            strlen(asSelfName) + strlen(asObjName) +
                            strlen(asFuncName);
      if (auiStringSize >= prefixLength) {
        size_t available = auiStringSize - prefixLength;
        if (strlen(asText) >= available) {
          char struncatedText[1024];
          size_t count = available < sizeof(struncatedText) - 1
                             ? available
                             : sizeof(struncatedText) - 1;
          strncpy_s(struncatedText, count + 1, asText, count);
          struncatedText[count] = 0;
          const char *severityText = sseverity.QString();
          BSsprintf_char_u_int64_char(apOut, auiStringSize, sformatStringC_BSScriptErrorLogger, severityText,
                        struncatedText, asSelfName, asObjName, asFuncName);
        } else {
          const char *severityText = sseverity.QString();
          BSsprintf_char_u_int64_char(apOut, auiStringSize, sformatStringC_BSScriptErrorLogger, severityText,
                        asText, asSelfName, asObjName, asFuncName);
        }
      } else if (auiStringSize) {
        apOut[0] = 0;
      }
    }
    context.restore();
  }
}
} // namespace BSScript
}   // namespace ns_BSScript_FormatError_char_char_char_char_BSScript_ErrorLogger_Severity_char_u_int

// @f4 0x14270b250
namespace ns_BSScript_FormatError_char_BSScript_ErrorLogger_Severity_char_u_int {
class BSFixedString {
  const char *data;

public:
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
  const char *QString() const;
};

extern __declspec(thread) unsigned etMemContextS_2;
extern const BSFixedString sInfoSeverityC_BSScriptErrorLogger;
extern const BSFixedString sErrorSeverityC_BSScriptErrorLogger;
extern const BSFixedString sWarningSeverityC_BSScriptErrorLogger;
extern const BSFixedString sFatalSeverityC_BSScriptErrorLogger;
extern const BSFixedString sInvalidSeverityC_BSScriptErrorLogger;
extern size_t uiformatStringLenC_BSScriptErrorLogger_2;
extern unsigned S5_BSScriptErrorLogger;
extern const char *sformatStringC_BSScriptErrorLogger_2;
extern int FormatTextBuffer(char *, size_t, const char *, ...);

struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 18; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

namespace BSScript {
namespace ErrorLogger {
enum Severity { kInfo, kWarning, kError, kFatal, kCritical };
}

// src: PC_PDB_2019 0x14270b250
void FormatError(const char *asText, ErrorLogger::Severity aeSeverity,
                 char *apOut, unsigned auiStringSize) {
  if (!(S5_BSScriptErrorLogger & 1)) {
    S5_BSScriptErrorLogger |= 1;
    uiformatStringLenC_BSScriptErrorLogger_2 = strlen(sformatStringC_BSScriptErrorLogger_2);
  }
  if (!apOut)
    return;
  MemoryContext context;
  BSFixedString sseverity;
  switch (aeSeverity) {
  case ErrorLogger::kInfo:
    sseverity = sInfoSeverityC_BSScriptErrorLogger;
    break;
  case ErrorLogger::kWarning:
    sseverity = sWarningSeverityC_BSScriptErrorLogger;
    break;
  case ErrorLogger::kError:
    sseverity = sErrorSeverityC_BSScriptErrorLogger;
    break;
  case ErrorLogger::kFatal:
    sseverity = sFatalSeverityC_BSScriptErrorLogger;
    break;
  case ErrorLogger::kCritical:
    sseverity = sInvalidSeverityC_BSScriptErrorLogger;
    break;
  }
  size_t used = strlen(sseverity.QString()) + uiformatStringLenC_BSScriptErrorLogger_2;
  if (auiStringSize >= used) {
    char struncatedText[0x400];
    size_t room = auiStringSize - used;
    if (strlen(asText) >= room) {
      size_t n = room < 0x3ff ? room : 0x3ff;
      strncpy_s(struncatedText, n + 1, asText, n);
      struncatedText[n] = 0;
      const char *pseverity = sseverity.QString();
      FormatTextBuffer(apOut, auiStringSize, sformatStringC_BSScriptErrorLogger_2, pseverity,
                       struncatedText);
    } else {
      const char *pseverity = sseverity.QString();
      FormatTextBuffer(apOut, auiStringSize, sformatStringC_BSScriptErrorLogger_2, pseverity,
                       asText);
    }
  } else if (auiStringSize) {
    apOut[0] = 0;
  }
}
} // namespace BSScript
}   // namespace ns_BSScript_FormatError_char_BSScript_ErrorLogger_Severity_char_u_int

// @f4 0x14270b440
#pragma push_macro("BSsprintf")
#pragma push_macro("sErrorSeverityC")
#pragma push_macro("sFatalSeverityC")
#pragma push_macro("sInfoSeverityC")
#pragma push_macro("sInvalidSeverityC")
#pragma push_macro("sWarningSeverityC")
namespace ns_lambda_96ccd348_operator_call {
// Formats one cached script error message: a source name, the severity and the
// message supplied by the thread's script stack.

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);
    BSFixedString& operator=(const char* text);
    const char* QString() const;

private:
    const char* m_data;
};

class MessageSource {
public:
    virtual ~MessageSource();
    virtual void GetMessage(BSFixedString& message) = 0;
};

#define BSsprintf FormatTextBuffer
int FormatTextBuffer(char* buffer, size_t maxLength, const char* format, ...);

#define sInfoSeverityC sInfoSeverityC_BSScriptErrorLogger
#define sErrorSeverityC sErrorSeverityC_BSScriptErrorLogger
#define sWarningSeverityC sWarningSeverityC_BSScriptErrorLogger
#define sFatalSeverityC sFatalSeverityC_BSScriptErrorLogger
#define sInvalidSeverityC sInvalidSeverityC_BSScriptErrorLogger

extern BSFixedString sInfoSeverityC_BSScriptErrorLogger;
extern BSFixedString sErrorSeverityC_BSScriptErrorLogger;
extern BSFixedString sWarningSeverityC_BSScriptErrorLogger;
extern BSFixedString sFatalSeverityC_BSScriptErrorLogger;
extern BSFixedString sInvalidSeverityC_BSScriptErrorLogger;

enum Severity {
    kInfo = 0,
    kWarning = 1,
    kError = 2,
    kFatal = 3,
    kInvalid = 4
};

struct lambda_96ccd3487d363b9ff44245908443dff5 {
    const char* sourceName;
    MessageSource* source;
    Severity severity;

    void operator()(BSFixedString& arsMessage) const;
};

// src: PC_PDB_2019 0x14270b440
void lambda_96ccd3487d363b9ff44245908443dff5::operator()(BSFixedString& arsMessage) const
{
    BSFixedString severityString;
    switch (severity) {
    case kInfo:    severityString = sInfoSeverityC;    break;
    case kWarning: severityString = sWarningSeverityC; break;
    case kError:   severityString = sErrorSeverityC;   break;
    case kFatal:   severityString = sFatalSeverityC;   break;
    case kInvalid: severityString = sInvalidSeverityC; break;
    }

    BSFixedString errMessage;
    source->GetMessage(errMessage);

    char messageBuffer[0x400];
    BSsprintf(messageBuffer, sizeof(messageBuffer), "%s : %s: %s", sourceName, severityString.QString(), errMessage.QString());
    arsMessage = messageBuffer;
}
}   // namespace ns_lambda_96ccd348_operator_call
#pragma pop_macro("BSsprintf")
#pragma pop_macro("sErrorSeverityC")
#pragma pop_macro("sFatalSeverityC")
#pragma pop_macro("sInfoSeverityC")
#pragma pop_macro("sInvalidSeverityC")
#pragma pop_macro("sWarningSeverityC")
