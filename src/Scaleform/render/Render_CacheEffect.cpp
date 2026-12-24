// Functions of Scaleform/render/Render_CacheEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14244ae40
namespace f4m_14244ae40 {
// big2_predefinedEntityName  // src: expat 2.1.0 xmltok.cpp, expat_2.1.0 version string in the executable ("expat_2.1.0" version string in the executable)


extern "C" {

typedef char XML_Char;
typedef char XML_LChar;

typedef long XML_Index;
typedef unsigned long XML_Size;


}

extern "C" {

typedef struct position {

  XML_Size lineNumber;
  XML_Size columnNumber;
} POSITION;

typedef struct {
  const char *name;
  const char *valuePtr;
  const char *valueEnd;
  char normalized;
} ATTRIBUTE;

struct encoding;
typedef struct encoding ENCODING;

typedef int ( *SCANNER)(const ENCODING *,
                               const char *,
                               const char *,
                               const char **);

struct encoding {
  SCANNER scanners[4];
  SCANNER literalScanners[2];
  int ( *sameName)(const ENCODING *,
                          const char *,
                          const char *);
  int ( *nameMatchesAscii)(const ENCODING *,
                                  const char *,
                                  const char *,
                                  const char *);
  int ( *nameLength)(const ENCODING *, const char *);
  const char *( *skipS)(const ENCODING *, const char *);
  int ( *getAtts)(const ENCODING *enc,
                         const char *ptr,
                         int attsMax,
                         ATTRIBUTE *atts);
  int ( *charRefNumber)(const ENCODING *enc, const char *ptr);
  int ( *predefinedEntityName)(const ENCODING *,
                                      const char *,
                                      const char *);
  void ( *updatePosition)(const ENCODING *,
                                 const char *ptr,
                                 const char *end,
                                 POSITION *);
  int ( *isPublicId)(const ENCODING *enc,
                            const char *ptr,
                            const char *end,
                            const char **badPtr);
  void ( *utf8Convert)(const ENCODING *enc,
                              const char **fromP,
                              const char *fromLim,
                              char **toP,
                              const char *toLim);
  void ( *utf16Convert)(const ENCODING *enc,
                               const char **fromP,
                               const char *fromLim,
                               unsigned short **toP,
                               const unsigned short *toLim);
  int minBytesPerChar;
  char isUtf8;
  char isUtf16;
};

typedef struct {
  ENCODING initEnc;
  const ENCODING **encPtr;
} INIT_ENCODING;

int XmlParseXmlDecl(int isGeneralTextEntity,
                    const ENCODING *enc,
                    const char *ptr,
                    const char *end,
                    const char **badPtr,
                    const char **versionPtr,
                    const char **versionEndPtr,
                    const char **encodingNamePtr,
                    const ENCODING **namedEncodingPtr,
                    int *standalonePtr);

int XmlInitEncoding(INIT_ENCODING *, const ENCODING **, const char *name);
const ENCODING *XmlGetUtf8InternalEncoding(void);
const ENCODING *XmlGetUtf16InternalEncoding(void);
int  XmlUtf8Encode(int charNumber, char *buf);
int  XmlUtf16Encode(int charNumber, unsigned short *buf);
int XmlSizeOfUnknownEncoding(void);


typedef int (__cdecl *CONVERTER) (void *userData, const char *p);

ENCODING *
XmlInitUnknownEncoding(void *mem,
                       int *table,
                       CONVERTER convert,
                       void *userData);

int XmlParseXmlDeclNS(int isGeneralTextEntity,
                      const ENCODING *enc,
                      const char *ptr,
                      const char *end,
                      const char **badPtr,
                      const char **versionPtr,
                      const char **versionEndPtr,
                      const char **encodingNamePtr,
                      const ENCODING **namedEncodingPtr,
                      int *standalonePtr);

int XmlInitEncodingNS(INIT_ENCODING *, const ENCODING **, const char *name);
const ENCODING *XmlGetUtf8InternalEncodingNS(void);
const ENCODING *XmlGetUtf16InternalEncodingNS(void);
ENCODING *
XmlInitUnknownEncodingNS(void *mem,
                         int *table,
                         CONVERTER convert,
                         void *userData);

}

 const unsigned namingBitmap[] = {
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
0x00000000, 0x04000000, 0x87FFFFFE, 0x07FFFFFE,
0x00000000, 0x00000000, 0xFF7FFFFF, 0xFF7FFFFF,
0xFFFFFFFF, 0x7FF3FFFF, 0xFFFFFDFE, 0x7FFFFFFF,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFE00F, 0xFC31FFFF,
0x00FFFFFF, 0x00000000, 0xFFFF0000, 0xFFFFFFFF,
0xFFFFFFFF, 0xF80001FF, 0x00000003, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0xFFFFD740, 0xFFFFFFFB, 0x547F7FFF, 0x000FFFFD,
0xFFFFDFFE, 0xFFFFFFFF, 0xDFFEFFFF, 0xFFFFFFFF,
0xFFFF0003, 0xFFFFFFFF, 0xFFFF199F, 0x033FCFFF,
0x00000000, 0xFFFE0000, 0x027FFFFF, 0xFFFFFFFE,
0x0000007F, 0x00000000, 0xFFFF0000, 0x000707FF,
0x00000000, 0x07FFFFFE, 0x000007FE, 0xFFFE0000,
0xFFFFFFFF, 0x7CFFFFFF, 0x002F7FFF, 0x00000060,
0xFFFFFFE0, 0x23FFFFFF, 0xFF000000, 0x00000003,
0xFFF99FE0, 0x03C5FDFF, 0xB0000000, 0x00030003,
0xFFF987E0, 0x036DFDFF, 0x5E000000, 0x001C0000,
0xFFFBAFE0, 0x23EDFDFF, 0x00000000, 0x00000001,
0xFFF99FE0, 0x23CDFDFF, 0xB0000000, 0x00000003,
0xD63DC7E0, 0x03BFC718, 0x00000000, 0x00000000,
0xFFFDDFE0, 0x03EFFDFF, 0x00000000, 0x00000003,
0xFFFDDFE0, 0x03EFFDFF, 0x40000000, 0x00000003,
0xFFFDDFE0, 0x03FFFDFF, 0x00000000, 0x00000003,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0xFFFFFFFE, 0x000D7FFF, 0x0000003F, 0x00000000,
0xFEF02596, 0x200D6CAE, 0x0000001F, 0x00000000,
0x00000000, 0x00000000, 0xFFFFFEFF, 0x000003FF,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0xFFFFFFFF, 0xFFFF003F, 0x007FFFFF,
0x0007DAED, 0x50000000, 0x82315001, 0x002C62AB,
0x40000000, 0xF580C900, 0x00000007, 0x02010800,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
0x0FFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x03FFFFFF,
0x3F3FFFFF, 0xFFFFFFFF, 0xAAFF3F3F, 0x3FFFFFFF,
0xFFFFFFFF, 0x5FDFFFFF, 0x0FCF1FDC, 0x1FDC1FFF,
0x00000000, 0x00004C40, 0x00000000, 0x00000000,
0x00000007, 0x00000000, 0x00000000, 0x00000000,
0x00000080, 0x000003FE, 0xFFFFFFFE, 0xFFFFFFFF,
0x001FFFFF, 0xFFFFFFFE, 0xFFFFFFFF, 0x07FFFFFF,
0xFFFFFFE0, 0x00001FFF, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
0xFFFFFFFF, 0x0000003F, 0x00000000, 0x00000000,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
0xFFFFFFFF, 0x0000000F, 0x00000000, 0x00000000,
0x00000000, 0x07FF6000, 0x87FFFFFE, 0x07FFFFFE,
0x00000000, 0x00800000, 0xFF7FFFFF, 0xFF7FFFFF,
0x00FFFFFF, 0x00000000, 0xFFFF0000, 0xFFFFFFFF,
0xFFFFFFFF, 0xF80001FF, 0x00030003, 0x00000000,
0xFFFFFFFF, 0xFFFFFFFF, 0x0000003F, 0x00000003,
0xFFFFD7C0, 0xFFFFFFFB, 0x547F7FFF, 0x000FFFFD,
0xFFFFDFFE, 0xFFFFFFFF, 0xDFFEFFFF, 0xFFFFFFFF,
0xFFFF007B, 0xFFFFFFFF, 0xFFFF199F, 0x033FCFFF,
0x00000000, 0xFFFE0000, 0x027FFFFF, 0xFFFFFFFE,
0xFFFE007F, 0xBBFFFFFB, 0xFFFF0016, 0x000707FF,
0x00000000, 0x07FFFFFE, 0x0007FFFF, 0xFFFF03FF,
0xFFFFFFFF, 0x7CFFFFFF, 0xFFEF7FFF, 0x03FF3DFF,
0xFFFFFFEE, 0xF3FFFFFF, 0xFF1E3FFF, 0x0000FFCF,
0xFFF99FEE, 0xD3C5FDFF, 0xB080399F, 0x0003FFCF,
0xFFF987E4, 0xD36DFDFF, 0x5E003987, 0x001FFFC0,
0xFFFBAFEE, 0xF3EDFDFF, 0x00003BBF, 0x0000FFC1,
0xFFF99FEE, 0xF3CDFDFF, 0xB0C0398F, 0x0000FFC3,
0xD63DC7EC, 0xC3BFC718, 0x00803DC7, 0x0000FF80,
0xFFFDDFEE, 0xC3EFFDFF, 0x00603DDF, 0x0000FFC3,
0xFFFDDFEC, 0xC3EFFDFF, 0x40603DDF, 0x0000FFC3,
0xFFFDDFEC, 0xC3FFFDFF, 0x00803DCF, 0x0000FFC3,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0xFFFFFFFE, 0x07FF7FFF, 0x03FF7FFF, 0x00000000,
0xFEF02596, 0x3BFF6CAE, 0x03FF3F5F, 0x00000000,
0x03000000, 0xC2A003FF, 0xFFFFFEFF, 0xFFFE03FF,
0xFEBF0FDF, 0x02FE3FFF, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x1FFF0000, 0x00000002,
0x000000A0, 0x003EFFFE, 0xFFFFFFFE, 0xFFFFFFFF,
0x661FFFFF, 0xFFFFFFFE, 0xFFFFFFFF, 0x77FFFFFF,
};

 const unsigned char nmstrtPages[] = {
0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x00,
0x00, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
0x10, 0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x12, 0x13,
0x00, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x15, 0x16, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x17,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x18,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

 const unsigned char namePages[] = {
0x19, 0x03, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x00,
0x00, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25,
0x10, 0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x12, 0x13,
0x26, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x27, 0x16, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x17,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x18,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

int isNever(const ENCODING *enc, const char *p);

int utf8_isName2(const ENCODING *enc, const char *p);

int utf8_isName3(const ENCODING *enc, const char *p);

int utf8_isNmstrt2(const ENCODING *enc, const char *p);

int utf8_isNmstrt3(const ENCODING *enc, const char *p);

int utf8_isInvalid2(const ENCODING *enc, const char *p);

int utf8_isInvalid3(const ENCODING *enc, const char *p);

int utf8_isInvalid4(const ENCODING *enc, const char *p);

struct normal_encoding {
  ENCODING enc;
  unsigned char type[256];

  int ( *isName2)(const ENCODING *, const char *);
  int ( *isName3)(const ENCODING *, const char *);
  int ( *isName4)(const ENCODING *, const char *);
  int ( *isNmstrt2)(const ENCODING *, const char *);
  int ( *isNmstrt3)(const ENCODING *, const char *);
  int ( *isNmstrt4)(const ENCODING *, const char *);
  int ( *isInvalid2)(const ENCODING *, const char *);
  int ( *isInvalid3)(const ENCODING *, const char *);
  int ( *isInvalid4)(const ENCODING *, const char *);
};

 int  checkCharRefNumber(int);

enum {
  BT_NONXML,
  BT_MALFORM,
  BT_LT,
  BT_AMP,
  BT_RSQB,
  BT_LEAD2,
  BT_LEAD3,
  BT_LEAD4,
  BT_TRAIL,
  BT_CR,
  BT_LF,
  BT_GT,
  BT_QUOT,
  BT_APOS,
  BT_EQUALS,
  BT_QUEST,
  BT_EXCL,
  BT_SOL,
  BT_SEMI,
  BT_NUM,
  BT_LSQB,
  BT_S,
  BT_NMSTRT,
  BT_COLON,
  BT_HEX,
  BT_DIGIT,
  BT_NAME,
  BT_MINUS,
  BT_OTHER,
  BT_NONASCII,
  BT_PERCNT,
  BT_LPAR,
  BT_RPAR,
  BT_AST,
  BT_PLUS,
  BT_COMMA,
  BT_VERBAR
};

int normal_scanComment(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanDecl(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_checkPiTarget(const ENCODING *enc, const char *ptr, const char *end, int *tokPtr);

int normal_scanPi(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanCdataSection(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_cdataSectionTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanEndTag(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanHexCharRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanCharRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanAtts(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanLt(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_contentTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanPercent(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanPoundName(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanLit(int open, const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_prologTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_attributeValueTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_entityValueTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_ignoreSectionTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_isPublicId(const ENCODING *enc, const char *ptr, const char *end, const char **badPtr);

int normal_getAtts(const ENCODING *enc, const char *ptr, int attsMax, ATTRIBUTE *atts);

int normal_charRefNumber(const ENCODING *enc, const char *ptr);

int normal_predefinedEntityName(const ENCODING *enc, const char *ptr, const char *end);

int normal_sameName(const ENCODING *enc, const char *ptr1, const char *ptr2);

int normal_nameMatchesAscii(const ENCODING *enc, const char *ptr1, const char *end1, const char *ptr2);

int normal_nameLength(const ENCODING *enc, const char *ptr);

const char * normal_skipS(const ENCODING *enc, const char *ptr);

void normal_updatePosition(const ENCODING *enc, const char *ptr, const char *end, POSITION *pos);

enum {
  UTF8_cval1 = 0x00,
  UTF8_cval2 = 0xc0,
  UTF8_cval3 = 0xe0,
  UTF8_cval4 = 0xf0
};

void utf8_toUtf8(const ENCODING *enc, const char **fromP, const char *fromLim, char **toP, const char *toLim);

void utf8_toUtf16(const ENCODING *enc, const char **fromP, const char *fromLim, unsigned short **toP, const unsigned short *toLim);

 const struct normal_encoding utf8_encoding_ns = {
  { { normal_prologTok, normal_contentTok, normal_cdataSectionTok , normal_ignoreSectionTok }, { normal_attributeValueTok, normal_entityValueTok }, normal_sameName, normal_nameMatchesAscii, normal_nameLength, normal_skipS, normal_getAtts, normal_charRefNumber, normal_predefinedEntityName, normal_updatePosition, normal_isPublicId, utf8_toUtf8, utf8_toUtf16, 1, 1, 0 },
  {

 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_CR, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_COLON, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,

 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD4, BT_LEAD4, BT_LEAD4, BT_LEAD4,
 BT_LEAD4, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_MALFORM, BT_MALFORM,
  },
   utf8_isName2, utf8_isName3, isNever, utf8_isNmstrt2, utf8_isNmstrt3, isNever, utf8_isInvalid2, utf8_isInvalid3, utf8_isInvalid4
};

 const struct normal_encoding utf8_encoding = {
  { { normal_prologTok, normal_contentTok, normal_cdataSectionTok , normal_ignoreSectionTok }, { normal_attributeValueTok, normal_entityValueTok }, normal_sameName, normal_nameMatchesAscii, normal_nameLength, normal_skipS, normal_getAtts, normal_charRefNumber, normal_predefinedEntityName, normal_updatePosition, normal_isPublicId, utf8_toUtf8, utf8_toUtf16, 1, 1, 0 },
  {

 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_CR, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_NMSTRT, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,

 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD4, BT_LEAD4, BT_LEAD4, BT_LEAD4,
 BT_LEAD4, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_MALFORM, BT_MALFORM,
  },
   utf8_isName2, utf8_isName3, isNever, utf8_isNmstrt2, utf8_isNmstrt3, isNever, utf8_isInvalid2, utf8_isInvalid3, utf8_isInvalid4
};

 const struct normal_encoding internal_utf8_encoding_ns = {
  { { normal_prologTok, normal_contentTok, normal_cdataSectionTok , normal_ignoreSectionTok }, { normal_attributeValueTok, normal_entityValueTok }, normal_sameName, normal_nameMatchesAscii, normal_nameLength, normal_skipS, normal_getAtts, normal_charRefNumber, normal_predefinedEntityName, normal_updatePosition, normal_isPublicId, utf8_toUtf8, utf8_toUtf16, 1, 1, 0 },
  {

 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_S, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_COLON, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,

 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD4, BT_LEAD4, BT_LEAD4, BT_LEAD4,
 BT_LEAD4, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_MALFORM, BT_MALFORM,
  },
   utf8_isName2, utf8_isName3, isNever, utf8_isNmstrt2, utf8_isNmstrt3, isNever, utf8_isInvalid2, utf8_isInvalid3, utf8_isInvalid4
};

 const struct normal_encoding internal_utf8_encoding = {
  { { normal_prologTok, normal_contentTok, normal_cdataSectionTok , normal_ignoreSectionTok }, { normal_attributeValueTok, normal_entityValueTok }, normal_sameName, normal_nameMatchesAscii, normal_nameLength, normal_skipS, normal_getAtts, normal_charRefNumber, normal_predefinedEntityName, normal_updatePosition, normal_isPublicId, utf8_toUtf8, utf8_toUtf16, 1, 1, 0 },
  {

 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_S, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_NMSTRT, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,

 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD4, BT_LEAD4, BT_LEAD4, BT_LEAD4,
 BT_LEAD4, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_MALFORM, BT_MALFORM,
  },
   utf8_isName2, utf8_isName3, isNever, utf8_isNmstrt2, utf8_isNmstrt3, isNever, utf8_isInvalid2, utf8_isInvalid3, utf8_isInvalid4
};

void latin1_toUtf8(const ENCODING *enc, const char **fromP, const char *fromLim, char **toP, const char *toLim);

void latin1_toUtf16(const ENCODING *enc, const char **fromP, const char *fromLim, unsigned short **toP, const unsigned short *toLim);

 const struct normal_encoding latin1_encoding_ns = {
  { { normal_prologTok, normal_contentTok, normal_cdataSectionTok , normal_ignoreSectionTok }, { normal_attributeValueTok, normal_entityValueTok }, normal_sameName, normal_nameMatchesAscii, normal_nameLength, normal_skipS, normal_getAtts, normal_charRefNumber, normal_predefinedEntityName, normal_updatePosition, normal_isPublicId, latin1_toUtf8, latin1_toUtf16, 1, 0, 0 },
  {

 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_CR, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_COLON, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,

 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_NMSTRT, BT_OTHER, BT_NAME,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
  },

};

 const struct normal_encoding latin1_encoding = {
  { { normal_prologTok, normal_contentTok, normal_cdataSectionTok , normal_ignoreSectionTok }, { normal_attributeValueTok, normal_entityValueTok }, normal_sameName, normal_nameMatchesAscii, normal_nameLength, normal_skipS, normal_getAtts, normal_charRefNumber, normal_predefinedEntityName, normal_updatePosition, normal_isPublicId, latin1_toUtf8, latin1_toUtf16, 1, 0, 0 },
  {

 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_CR, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_NMSTRT, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,

 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_NMSTRT, BT_OTHER, BT_NAME,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
  },

};

void ascii_toUtf8(const ENCODING *enc, const char **fromP, const char *fromLim, char **toP, const char *toLim);

 const struct normal_encoding ascii_encoding_ns = {
  { { normal_prologTok, normal_contentTok, normal_cdataSectionTok , normal_ignoreSectionTok }, { normal_attributeValueTok, normal_entityValueTok }, normal_sameName, normal_nameMatchesAscii, normal_nameLength, normal_skipS, normal_getAtts, normal_charRefNumber, normal_predefinedEntityName, normal_updatePosition, normal_isPublicId, ascii_toUtf8, latin1_toUtf16, 1, 1, 0 },
  {

 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_CR, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_COLON, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,

  },

};

 const struct normal_encoding ascii_encoding = {
  { { normal_prologTok, normal_contentTok, normal_cdataSectionTok , normal_ignoreSectionTok }, { normal_attributeValueTok, normal_entityValueTok }, normal_sameName, normal_nameMatchesAscii, normal_nameLength, normal_skipS, normal_getAtts, normal_charRefNumber, normal_predefinedEntityName, normal_updatePosition, normal_isPublicId, ascii_toUtf8, latin1_toUtf16, 1, 1, 0 },
  {

 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_CR, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_NMSTRT, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,


  },

};

int unicode_byte_type(char hi, char lo);

void  little2_toUtf8(const ENCODING *enc, const char **fromP, const char *fromLim, char **toP, const char *toLim);

void  little2_toUtf16(const ENCODING *enc, const char **fromP, const char *fromLim, unsigned short **toP, const unsigned short *toLim);

void  big2_toUtf8(const ENCODING *enc, const char **fromP, const char *fromLim, char **toP, const char *toLim);

void  big2_toUtf16(const ENCODING *enc, const char **fromP, const char *fromLim, unsigned short **toP, const unsigned short *toLim);

int little2_scanComment(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanDecl(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_checkPiTarget(const ENCODING *enc, const char *ptr, const char *end, int *tokPtr);

int little2_scanPi(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanCdataSection(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_cdataSectionTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanEndTag(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanHexCharRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanCharRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanAtts(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanLt(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_contentTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanPercent(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanPoundName(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanLit(int open, const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_prologTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_attributeValueTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_entityValueTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_ignoreSectionTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_isPublicId(const ENCODING *enc, const char *ptr, const char *end, const char **badPtr);

int little2_getAtts(const ENCODING *enc, const char *ptr, int attsMax, ATTRIBUTE *atts);

int little2_charRefNumber(const ENCODING *enc, const char *ptr);

int little2_predefinedEntityName(const ENCODING *enc, const char *ptr, const char *end);

int little2_sameName(const ENCODING *enc, const char *ptr1, const char *ptr2);

int little2_nameMatchesAscii(const ENCODING *enc, const char *ptr1, const char *end1, const char *ptr2);

int little2_nameLength(const ENCODING *enc, const char *ptr);

const char * little2_skipS(const ENCODING *enc, const char *ptr);

void little2_updatePosition(const ENCODING *enc, const char *ptr, const char *end, POSITION *pos);

 const struct normal_encoding little2_encoding_ns = {
  { { little2_prologTok, little2_contentTok, little2_cdataSectionTok , little2_ignoreSectionTok }, { little2_attributeValueTok, little2_entityValueTok }, little2_sameName, little2_nameMatchesAscii, little2_nameLength, little2_skipS, little2_getAtts, little2_charRefNumber, little2_predefinedEntityName, little2_updatePosition, little2_isPublicId, little2_toUtf8, little2_toUtf16, 2, 0,

    1


  },
  {

 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_CR, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_COLON, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,

 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_NMSTRT, BT_OTHER, BT_NAME,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
  },

};

 const struct normal_encoding little2_encoding = {
  { { little2_prologTok, little2_contentTok, little2_cdataSectionTok , little2_ignoreSectionTok }, { little2_attributeValueTok, little2_entityValueTok }, little2_sameName, little2_nameMatchesAscii, little2_nameLength, little2_skipS, little2_getAtts, little2_charRefNumber, little2_predefinedEntityName, little2_updatePosition, little2_isPublicId, little2_toUtf8, little2_toUtf16, 2, 0,

    1


  },
  {

 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_CR, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_NMSTRT, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,

 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_NMSTRT, BT_OTHER, BT_NAME,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
  },

};

 const struct normal_encoding internal_little2_encoding_ns = {
  { { little2_prologTok, little2_contentTok, little2_cdataSectionTok , little2_ignoreSectionTok }, { little2_attributeValueTok, little2_entityValueTok }, little2_sameName, little2_nameMatchesAscii, little2_nameLength, little2_skipS, little2_getAtts, little2_charRefNumber, little2_predefinedEntityName, little2_updatePosition, little2_isPublicId, little2_toUtf8, little2_toUtf16, 2, 0, 1 },
  {

 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_S, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_COLON, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,

 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_NMSTRT, BT_OTHER, BT_NAME,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
  },

};

 const struct normal_encoding internal_little2_encoding = {
  { { little2_prologTok, little2_contentTok, little2_cdataSectionTok , little2_ignoreSectionTok }, { little2_attributeValueTok, little2_entityValueTok }, little2_sameName, little2_nameMatchesAscii, little2_nameLength, little2_skipS, little2_getAtts, little2_charRefNumber, little2_predefinedEntityName, little2_updatePosition, little2_isPublicId, little2_toUtf8, little2_toUtf16, 2, 0, 1 },
  {

 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_S, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_NMSTRT, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,

 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_NMSTRT, BT_OTHER, BT_NAME,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
  },

};

int big2_scanComment(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanDecl(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_checkPiTarget(const ENCODING *enc, const char *ptr, const char *end, int *tokPtr);

int big2_scanPi(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanCdataSection(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_cdataSectionTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanEndTag(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanHexCharRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanCharRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanAtts(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanLt(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_contentTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanPercent(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanPoundName(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanLit(int open, const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_prologTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_attributeValueTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_entityValueTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_ignoreSectionTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_isPublicId(const ENCODING *enc, const char *ptr, const char *end, const char **badPtr);

int big2_getAtts(const ENCODING *enc, const char *ptr, int attsMax, ATTRIBUTE *atts);

int big2_charRefNumber(const ENCODING *enc, const char *ptr);

// referenced game functions/data:

 int
big2_predefinedEntityName(const ENCODING *enc, const char *ptr,
                             const char *end)
{
  switch ((end - ptr)/2) {
  case 2:
    if (((ptr + 2)[0] == 0 && (ptr + 2)[1] == 0x74)) {
      switch (((ptr)[0] == 0 ? (ptr)[1] : -1)) {
      case 0x6C:
        return 0x3C;
      case 0x67:
        return 0x3E;
      }
    }
    break;
  case 3:
    if (((ptr)[0] == 0 && (ptr)[1] == 0x61)) {
      ptr += 2;
      if (((ptr)[0] == 0 && (ptr)[1] == 0x6D)) {
        ptr += 2;
        if (((ptr)[0] == 0 && (ptr)[1] == 0x70))
          return 0x26;
      }
    }
    break;
  case 4:
    switch (((ptr)[0] == 0 ? (ptr)[1] : -1)) {
    case 0x71:
      ptr += 2;
      if (((ptr)[0] == 0 && (ptr)[1] == 0x75)) {
        ptr += 2;
        if (((ptr)[0] == 0 && (ptr)[1] == 0x6F)) {
          ptr += 2;
          if (((ptr)[0] == 0 && (ptr)[1] == 0x74))
            return 0x22;
        }
      }
      break;
    case 0x61:
      ptr += 2;
      if (((ptr)[0] == 0 && (ptr)[1] == 0x70)) {
        ptr += 2;
        if (((ptr)[0] == 0 && (ptr)[1] == 0x6F)) {
          ptr += 2;
          if (((ptr)[0] == 0 && (ptr)[1] == 0x73))
            return 0x27;
        }
      }
      break;
    }
  }
  return 0;
}
}   // namespace f4m_14244ae40

// @f4 0x14244b360
namespace ns_IsWhitespaceCharacter {
// Returns 1 for tab, line feed, carriage return and space, and 0 otherwise.  src: reasoned name
int IsWhitespaceCharacter(int c)
{
    switch (c) {
    case 9:
    case 10:
        return 1;
    case 13:
    case 32:
        return 1;
    }
    return 0;
}
}   // namespace ns_IsWhitespaceCharacter

// @f4 0x14244c230
namespace ns_XmlGetUtf8InternalEncoding {
extern char internal_utf8_encoding_2;

class BGSProcedureRangeExecState
{
public:
    const void* XmlGetUtf8InternalEncoding_2() const;
};

const void* BGSProcedureRangeExecState::XmlGetUtf8InternalEncoding_2() const
{
    return &internal_utf8_encoding_2;
}
}   // namespace ns_XmlGetUtf8InternalEncoding

// @f4 0x14244c240
namespace ns_XmlGetUtf16InternalEncoding {
extern char internal_little2_encoding_2;

class BGSProcedureRangeExecState
{
public:
    const void* XmlGetUtf16InternalEncoding_2() const;
};

const void* BGSProcedureRangeExecState::XmlGetUtf16InternalEncoding_2() const
{
    return &internal_little2_encoding_2;
}
}   // namespace ns_XmlGetUtf16InternalEncoding

// @f4 0x14244c2b0
namespace ns_XmlInitEncoding {
extern "C" int32_t getEncodingIndex_2(void* self);
extern "C" void initScanProlog();
extern "C" void initScanContent();
extern "C" void initUpdatePosition();

struct Target {
    void* vtable0;
    void* vtable8;
    uint8_t unk10[0x58];
    void* field68;
    uint8_t unk70[0x1d];
    uint8_t field8d;
    uint8_t unk8e[2];
    void* field90;
};

extern "C" int32_t XmlInitEncoding_2(Target* self, void* param_rdx, void* param_r8)
{
    int32_t result = getEncodingIndex_2(param_r8);
    if (result == -1) {
        return 0;
    }
    self->field8d = static_cast<uint8_t>(result);
    self->field90 = param_rdx;
    self->vtable0 = reinterpret_cast<void*>(&initScanProlog);
    self->vtable8 = reinterpret_cast<void*>(&initScanContent);
    self->field68 = reinterpret_cast<void*>(&initUpdatePosition);
    *reinterpret_cast<void**>(param_rdx) = self;
    return 1;
}
}   // namespace ns_XmlInitEncoding

// @f4 0x14244c3f0
namespace ns_XmlParseXmlDecl {
struct XmlEncoding;

typedef const XmlEncoding* (*FindEncoding)(const XmlEncoding*, const char*, const char*);

const XmlEncoding* findEncoding_2(const XmlEncoding* encoding, const char* name, const char* nameEnd);
int doParseXmlDecl_2(FindEncoding findEncoding, int isTextDeclaration,
                  const XmlEncoding* encoding, const char* begin, const char* end,
                  const char** errorPosition, const char** version, const char** versionEnd,
                  const char** encodingName, const XmlEncoding** declaredEncoding, int* standalone);

int XmlParseXmlDecl_2(int isTextDeclaration, const XmlEncoding* encoding, const char* begin,
                  const char* end, const char** errorPosition, const char** version,
                  const char** versionEnd, const char** encodingName,
                  const XmlEncoding** declaredEncoding, int* standalone)
{
    return doParseXmlDecl_2(findEncoding_2, isTextDeclaration, encoding, begin, end,
                         errorPosition, version, versionEnd, encodingName, declaredEncoding,
                         standalone);
}
}   // namespace ns_XmlParseXmlDecl

// @f4 0x14244c460
namespace ns_XmlGetUtf8InternalEncodingNS {
extern char internal_utf8_encoding_ns_2;

class BGSProcedureRangeExecState
{
public:
    const void* XmlGetUtf8InternalEncodingNS_2() const;
};

const void* BGSProcedureRangeExecState::XmlGetUtf8InternalEncodingNS_2() const
{
    return &internal_utf8_encoding_ns_2;
}
}   // namespace ns_XmlGetUtf8InternalEncodingNS

// @f4 0x14244c470
namespace ns_XmlGetUtf16InternalEncodingNS {
extern char internal_little2_encoding_ns_2;

class BGSProcedureRangeExecState
{
public:
    const void* XmlGetUtf16InternalEncodingNS_2() const;
};

const void* BGSProcedureRangeExecState::XmlGetUtf16InternalEncodingNS_2() const
{
    return &internal_little2_encoding_ns_2;
}
}   // namespace ns_XmlGetUtf16InternalEncodingNS

// @f4 0x14244c4e0
namespace ns_XmlInitEncodingNS {
extern "C" int32_t getEncodingIndex_2(void* self);
extern "C" void initScanPrologNS();
extern "C" void initScanContentNS();
extern "C" void initUpdatePosition();

struct Target {
    void* vtable0;
    void* vtable8;
    uint8_t unk10[0x58];
    void* field68;
    uint8_t unk70[0x1d];
    uint8_t field8d;
    uint8_t unk8e[2];
    void* field90;
};

extern "C" int32_t XmlInitEncodingNS_2(Target* self, void* param_rdx, void* param_r8)
{
    int32_t result = getEncodingIndex_2(param_r8);
    if (result == -1) {
        return 0;
    }
    self->field8d = static_cast<uint8_t>(result);
    self->field90 = param_rdx;
    self->vtable0 = reinterpret_cast<void*>(&initScanPrologNS);
    self->vtable8 = reinterpret_cast<void*>(&initScanContentNS);
    self->field68 = reinterpret_cast<void*>(&initUpdatePosition);
    *reinterpret_cast<void**>(param_rdx) = self;
    return 1;
}
}   // namespace ns_XmlInitEncodingNS

// @f4 0x14244c620
namespace ns_XmlParseXmlDeclNS {
void findEncodingNS_2(unsigned int first, void* second, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth, void* ninth, void* tenth);

void doParseXmlDecl_2(void* object, unsigned int first, void* second, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth, void* ninth, void* tenth);

void XmlParseXmlDeclNS_2(unsigned int first, void* second, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth, void* ninth, void* tenth)
{
    doParseXmlDecl_2(&findEncodingNS_2, first, second, third, fourth, fifth, sixth, seventh, eighth, ninth, tenth);
}
}   // namespace ns_XmlParseXmlDeclNS

// @f4 0x14244c9d0
namespace ns_xmlrole_error {
int xmlrole_error()
{
    return 0;
}
}   // namespace ns_xmlrole_error

// @f4 0x14244c9e0
namespace ns_xmlrole_common {
extern unsigned char xmlrole_error_address[];

uint32_t xmlrole_common(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    if (!(value1 != 0)) {
        if (!(static_cast<uint32_t>(arg2) != 0x1c)) {
            return 0x3b;
        }
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(xmlrole_error_address);
        return (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(xmlrole_error_address)) | 0xffffffffu);
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(xmlrole_error_address);
    return (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(xmlrole_error_address)) | 0xffffffffu);
}
}   // namespace ns_xmlrole_common

// @f4 0x14244df70
namespace ns_create_node {
typedef struct FactoryObject {
  void *dispatch;
} FactoryObject;

typedef struct FactoryContext {
  char pad000[0x38];
  int (*compare)(void *, void *, void *, const char *);
  char pad040[0x48];
  int field088;
} FactoryContext;

extern "C" void prolog1(void);
extern "C" void xmlrole_error(void);
extern "C" char doctype0_2_address[];
extern "C" int xmlrole_common(void *object, int reason);

int create_node(void *object, int reason, void *cursor, void *value,
                FactoryContext *context)
{
   FactoryObject *factory = (FactoryObject *)object;

   switch (reason) {
   case 0xf:
      factory->dispatch = prolog1;
      return 0;

   case 0xe:
      return 0;

   case 0xc:
      factory->dispatch = prolog1;
      return 1;

   case 0xb:
      factory->dispatch = prolog1;
      return 0x37;

   case 0xd:
      factory->dispatch = prolog1;
      return 0x38;

   case 0x10:
      if (context->compare(context,
            (char *)cursor + context->field088 * 2, value, "DOCTYPE")) {
         factory->dispatch = doctype0_2_address;
         return 3;
      }
      break;

   case 0x1d:
      factory->dispatch = xmlrole_error;
      return 2;

   default:
      break;
   }

   return xmlrole_common(object, (unsigned int)reason);
}
}   // namespace ns_create_node

// @f4 0x14244ead0
namespace ns_Scaleform_Render_MaskEffect_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    void* m20;
    int m28;
    uint8_t pad2c[0x4];
    Object6* m30;
    void* m38;
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    int m68;
    uint8_t pad6c[0x4];
    void* m70;
    void* m78;
    void* m80;
    unsigned char m88;
    uint8_t pad89[0x7];
    void* m90;
    void* m98;
    void* ma0;
    int ma8;
    uint8_t padac[0x4];
    void* mb0;
    void* mb8;
    void* mc0;
    unsigned char mc8;
    uint8_t padc9[0x7];
    void* md0;
    int md8;
    uint8_t paddc[0x4];
    void* me0;
};

struct Object2
{
    Object3* m0;
    void* m8;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

struct Object5
{
    void* m0;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

struct Object7
{
    uint8_t pad0[0x8];
    int m8;
};

struct StackObj20
{
    Object4* m0;
    void* m8;
};

extern unsigned char Scaleform_Render_MaskEffect_vftable[];
extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];
Object2* Scaleform_Render_SortKey_ctor_Scaleform_Render_SortKeyMaskType(void*, int);

Object* Scaleform_Render_MaskEffect_ctor(Object* apArg1, void* apArg2, int apArg3, Object5* apArg4, void* apArg5)
{
    StackObj20 tmp;
    void* next = apArg5;
    (&apArg1->m8)[0] = next;
    (&apArg1->m0)[0] = (void*)Scaleform_Render_MaskEffect_vftable;
    int zero = 0;
    (&apArg1->m10)[0] = zero;
    Object2* result = Scaleform_Render_SortKey_ctor_Scaleform_Render_SortKeyMaskType(&tmp, zero);
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = (Object6*)(&result->m0)[0];
    void* value2b = result->m8;
    apArg1->m38 = value2b;
    ((Object3*)apArg1->m30)->vf1(value2b);
    apArg1->m40 = 0;
    apArg1->m50 = apArg2;
    apArg1->m48 = 0;
    tmp.m0->vf2(tmp.m8);
    Object2* result4 = Scaleform_Render_SortKey_ctor_Scaleform_Render_SortKeyMaskType(&tmp, zero + 1);
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = (&result4->m0)[0];
    void* value6b = result4->m8;
    apArg1->m78 = value6b;
    ((Object3*)apArg1->m70)->vf1(value6b);
    apArg1->m80 = 0;
    apArg1->m90 = apArg2;
    apArg1->m88 = 0;
    tmp.m0->vf2(tmp.m8);
    Object2* result7 = Scaleform_Render_SortKey_ctor_Scaleform_Render_SortKeyMaskType(&tmp, zero + 2);
    apArg1->m98 = 0;
    apArg1->ma0 = 0;
    apArg1->ma8 = 0;
    apArg1->mb0 = (&result7->m0)[0];
    void* value10b = result7->m8;
    apArg1->mb8 = value10b;
    ((Object3*)apArg1->mb0)->vf1(value10b);
    apArg1->mc0 = 0;
    apArg1->md0 = apArg2;
    apArg1->mc8 = 0;
    tmp.m0->vf2(tmp.m8);
    apArg1->md8 = apArg3;
    void* matrix = apArg4->m0;
    (&apArg1->me0)[0] = matrix;
    if (matrix != (void*)Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
    {
        ++((Object7*)(*(void**)matrix))->m8;
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_MaskEffect_ctor

// @f4 0x14244ec50
namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_ctor {
extern uint8_t* Scaleform_Render_ProjectionMatrix3DEffect_vftable;
uint64_t Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle_3(uint8_t *, uint32_t, uint8_t *);

uint8_t * Scaleform_Render_ProjectionMatrix3DEffect_ctor(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3)
{
    int64_t *v1;
    uint64_t v2;
    uint64_t *v3;
    struct { int64_t *f0; uint64_t f1; } m_s18;

    *(uint8_t **)(self + 8) = a3;
    *(uint8_t ***)self = &Scaleform_Render_ProjectionMatrix3DEffect_vftable;
    *(uint32_t *)(self + 0x10) = 0;
    v3 = (uint64_t *)Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle_3((uint8_t *)&m_s18.f0,0xc,*(uint8_t **)(a2 + 8));
    *(uint64_t *)(self + 0x18) = 0;
    *(uint64_t *)(self + 0x20) = 0;
    *(uint32_t *)(self + 0x28) = 0;
    v1 = (int64_t *)*v3;
    *(int64_t **)(self + 0x30) = v1;
    v2 = v3[1];
    *(uint64_t *)(self + 0x38) = v2;
    (*(void (**)(int64_t *, uint64_t))(*v1 + 8))(v1,v2);
    *(uint64_t *)(self + 0x40) = 0;
    *(uint8_t **)(self + 0x50) = a1;
    self[0x48] = (uint8_t)0x0;
    (*(void (**)(int64_t *, uint64_t))(*m_s18.f0 + 0x10))(m_s18.f0,m_s18.f1);
    v3 = (uint64_t *)Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle_3((uint8_t *)&m_s18.f0,0xd,(uint8_t *)0x0);
    *(uint64_t *)(self + 0x58) = 0;
    *(uint64_t *)(self + 0x60) = 0;
    *(uint32_t *)(self + 0x68) = 0;
    v1 = (int64_t *)*v3;
    *(int64_t **)(self + 0x70) = v1;
    v2 = v3[1];
    *(uint64_t *)(self + 0x78) = v2;
    (*(void (**)(int64_t *, uint64_t))(*v1 + 8))(v1,v2);
    *(uint64_t *)(self + 0x80) = 0;
    *(uint8_t **)(self + 0x90) = a1;
    self[0x88] = (uint8_t)0x0;
    (*(void (**)(int64_t *, uint64_t))(*m_s18.f0 + 0x10))(m_s18.f0,m_s18.f1);
    return self;
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_ctor

// @f4 0x14244ed30
namespace ns_Scaleform_Render_UserDataEffect_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    void* m20;
    int m28;
    uint8_t pad2c[0x4];
    Object6* m30;
    void* m38;
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    int m68;
    uint8_t pad6c[0x4];
    void* m70;
    void* m78;
    void* m80;
    unsigned char m88;
    uint8_t pad89[0x7];
    void* m90;
};

struct Object2
{
    Object3* m0;
    void* m8;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

struct Object5
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

struct StackObj20
{
    Object4* m0;
    void* m8;
};

extern unsigned char Scaleform_Render_UserDataEffect_vftable[];
Object2* Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle(void*, int, void*);

Object* Scaleform_Render_UserDataEffect_ctor(Object* apArg1, void* apArg2, Object5* apArg3, void* apArg4)
{
    StackObj20 tmp;
    apArg1->m0 = Scaleform_Render_UserDataEffect_vftable;
    apArg1->m8 = apArg4;
    apArg1->m10 = 0;
    int zero = 0;
    Object2* result = Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle(&tmp, zero + 14, 0);
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = (Object6*)(&result->m0)[0];
    void* value2b = result->m8;
    apArg1->m38 = value2b;
    ((Object3*)apArg1->m30)->vf1(value2b);
    apArg1->m40 = 0;
    apArg1->m50 = apArg2;
    apArg1->m48 = 0;
    tmp.m0->vf2(tmp.m8);
    Object2* result4 = Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle(&tmp, zero + 15, 0);
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = (&result4->m0)[0];
    void* value6b = result4->m8;
    apArg1->m78 = value6b;
    ((Object3*)apArg1->m70)->vf1(value6b);
    apArg1->m80 = 0;
    apArg1->m90 = apArg2;
    apArg1->m88 = 0;
    tmp.m0->vf2(tmp.m8);
    Object2* result7 = Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle(&tmp, zero + 14, apArg3->m8);
    result7->m0->vf1(result7->m8);
    apArg1->m30->vf2(apArg1->m38);
    apArg1->m30 = (Object6*)(&result7->m0)[0];
    apArg1->m38 = (&result7->m8)[0];
    tmp.m0->vf2(tmp.m8);
    return apArg1;
}
}   // namespace ns_Scaleform_Render_UserDataEffect_ctor

// @f4 0x14244f040
namespace ns_Scaleform_Render_CacheEffectChain_dtor {
class VirtualObject
{
public:
    virtual void unknown000(int value);

    VirtualObject* next;
};

struct ObjectList
{
    VirtualObject* head;
};

void Scaleform_Render_CacheEffectChain_dtor(ObjectList* root)
{
    VirtualObject* object = root->head;
    while (object)
    {
        VirtualObject* current = object;
        object = object->next;
        current->unknown000(1);
    }
}
}   // namespace ns_Scaleform_Render_CacheEffectChain_dtor

// @f4 0x14244f4c0
namespace ns_Scaleform_Render_BlendModeEffect_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_BlendModeEffect_dtor(void* apThis);

void* Scaleform_Render_BlendModeEffect_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_BlendModeEffect_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_BlendModeEffect_scalar_deleting_dtor

// @f4 0x14244f500
namespace ns_Scaleform_Render_CacheEffect_scalar_deleting_dtor {
extern "C" void* Scaleform_Render_CacheEffect_vftable;
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void* Scaleform_Render_CacheEffect_scalar_deleting_dtor(void* self, uint32_t flags)
{
    *reinterpret_cast<void**>(self) = &Scaleform_Render_CacheEffect_vftable;
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtable = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(mgr, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_CacheEffect_scalar_deleting_dtor

// @f4 0x14244f540
namespace ns_Scaleform_Render_FilterEffect_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_FilterEffect_dtor(void* apThis);

void* Scaleform_Render_FilterEffect_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_FilterEffect_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_FilterEffect_scalar_deleting_dtor

// @f4 0x14244f580
namespace ns_Scaleform_Render_MaskEffect_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_MaskEffect_dtor(void* apThis);

void* Scaleform_Render_MaskEffect_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_MaskEffect_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_MaskEffect_scalar_deleting_dtor

// @f4 0x14244f5c0
namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_ProjectionMatrix3DEffect_dtor(void* apThis);

void* Scaleform_Render_ProjectionMatrix3DEffect_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_ProjectionMatrix3DEffect_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_scalar_deleting_dtor

// @f4 0x14244f600
namespace ns_Scaleform_Render_UserDataEffect_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_UserDataEffect_dtor(void* apThis);

void* Scaleform_Render_UserDataEffect_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_UserDataEffect_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_UserDataEffect_scalar_deleting_dtor

// @f4 0x14244f640
namespace ns_Scaleform_Render_ViewMatrix3DEffect_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_ViewMatrix3DEffect_dtor(void* apThis);

void* Scaleform_Render_ViewMatrix3DEffect_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_ViewMatrix3DEffect_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DEffect_scalar_deleting_dtor

// @f4 0x14244f680
namespace ns_Scaleform_Render_BlendModeEffect_ChainNext {
// A list node: next link, a cleared pointer and flags.
struct Node
{
    Node* next;  // 0x00
    void*    unk08; // 0x08
    uint16_t flags; // 0x10
};

// A list header: head, tail and a count whose top bit is a flag.
struct List
{
    Node* head;  // 0x00
    Node* tail;  // 0x08
    uint32_t count; // 0x10
};

struct Object
{
    void Scaleform_Render_BlendModeEffect_ChainNext(List* list); // wrap the list between this object's two nodes

    uint8_t  unk00[0x10];
    uint32_t count; // 0x10
    uint8_t  unk14[4];
    Node  first; // 0x18
    uint8_t  unk30[0x28];
    Node  last;  // 0x58
};

void Object::Scaleform_Render_BlendModeEffect_ChainNext(List* list)
{
    Node* b = &last;
    Node* a = &first;
    a->next = list->head;
    a->unk08 = NULL;
    a->flags = 0;
    list->tail->next = b;
    b->unk08 = NULL;
    b->flags = 0;
    uint32_t n = (list->count & 0x7fffffff) + 2;
    count = n;
    list->head = a;
    list->tail = b;
    list->count = n;
}
}   // namespace ns_Scaleform_Render_BlendModeEffect_ChainNext

// @f4 0x14244f6d0
namespace ns_Scaleform_Render_FilterEffect_ChainNext {
// src: Scaleform GFx 4.3.28, Src/Render/Render_CacheEffect.cpp, FilterEffect::ChainNext
// src: PC_PDB_2019 0x14244f6d0
namespace Scaleform { namespace Render {

typedef void* SortKeyData;
typedef unsigned int UInt32;
typedef unsigned short UInt16;

enum { Range_Invalid = 0x80000000 };

class BundleEntry;

class BundleEntryRange
{
public:
    BundleEntry* GetFirst() const   { return pFirst; }
    BundleEntry* GetLast() const    { return pLast; }
    unsigned     GetLength() const  { return (unsigned)(Length & ~Range_Invalid); }
    void Init(BundleEntry* first, BundleEntry* last, UInt32 length)
    {
        pFirst = first;
        pLast = last;
        Length = length;
    }
private:
    BundleEntry* pFirst;
    BundleEntry* pLast;
    UInt32       Length;
};

class SortKey
{
protected:
    void*       pImpl;
    SortKeyData Data;
public:
    SortKeyData GetData() const { return Data; }
};

class BundleEntry
{
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    UInt16        IndexHint;
    SortKey       Key;
    void*         pBundle;
    bool          Removed;
    void*         pSourceNode;

    void     SetNextPattern(BundleEntry* nextPattern) { pNextPattern = nextPattern; }
    BundleEntry* GetNextPattern() const               { return pNextPattern; }
};

class FilterSet
{
public:
    bool IsContributing() const;
};

class CacheEffect
{
public:
    virtual ~CacheEffect();
    virtual void ChainNext(BundleEntryRange* chain, BundleEntryRange* maskChain = 0) = 0;
    inline void ChainNextDefault(BundleEntryRange* chain, BundleEntry& StartEntry, BundleEntry& EndEntry);
protected:
    CacheEffect* pNext;
    UInt32       Length;
};

inline void CacheEffect::ChainNextDefault(BundleEntryRange* chain, BundleEntry& StartEntry, BundleEntry& EndEntry)
{
    StartEntry.SetNextPattern(chain->GetFirst());
    StartEntry.pChain = 0;
    StartEntry.ChainHeight = 0;

    chain->GetLast()->SetNextPattern(&EndEntry);
    EndEntry.pChain = 0;
    EndEntry.ChainHeight = 0;

    Length = chain->GetLength() + 2;
    chain->Init(&StartEntry, &EndEntry, Length);
}

class FilterEffect : public CacheEffect
{
public:
    virtual void ChainNext(BundleEntryRange* chain, BundleEntryRange* maskChain = 0);
private:
    bool            Contributing;
    BundleEntry     StartEntry;
    BundleEntry     EndEntry;
    char            BoundsMatrix[8];
};

void FilterEffect::ChainNext(BundleEntryRange* chain, BundleEntryRange*)
{
    // If the filter does not contribute visually, then don't insert it into the chain
    const FilterSet* filters = (const FilterSet*)this->StartEntry.Key.GetData();

    Contributing = filters && filters->IsContributing();

    if ( Contributing )
    {
        CacheEffect::ChainNextDefault(chain, StartEntry, EndEntry);
    }
    else
    {
        // Chain is unmodified (filter had no effect)
        StartEntry.SetNextPattern(chain->GetFirst());
        EndEntry.SetNextPattern(chain->GetLast());
        Length = chain->GetLength();
    }
}

}}
}   // namespace ns_Scaleform_Render_FilterEffect_ChainNext

// @f4 0x14244f780
namespace ns_Scaleform_Render_MaskEffect_ChainNext {
void Scaleform_Render_MaskEffect_ChainNext(int64_t argument1,int64_t *argument2,uint64_t *argument3)

{

  uint64_t value1;

  int64_t value2;

  int value3;

  if (((*(int *)(argument1 + 0xd8) != 0) && (argument3 != (uint64_t *)0x0)) &&

     ((*(uint32_t *)(argument3 + 2) & 0x7fffffff) != 0)) {

    value1 = *argument3;

    *(uint64_t *)(argument1 + 0x20) = 0;

    *(uint16_t *)(argument1 + 0x28) = 0;

    *(uint64_t *)(argument1 + 0x18) = value1;

    *(int64_t **)argument3[1] = (int64_t *)(argument1 + 0x58);

    value2 = *argument2;

    *(uint64_t *)(argument1 + 0x60) = 0;

    *(uint16_t *)(argument1 + 0x68) = 0;

    *(int64_t *)(argument1 + 0x58) = value2;

    *(int64_t *)argument2[1] = argument1 + 0x98;

    *(uint64_t *)(argument1 + 0xa0) = 0;

    *(uint16_t *)(argument1 + 0xa8) = 0;

    value3 = (*(uint32_t *)(argument3 + 2) & 0x7fffffff) + 3 + (*(uint32_t *)(argument2 + 2) & 0x7fffffff);

    *(int *)(argument1 + 0x10) = value3;

    *argument2 = argument1 + 0x18;

    argument2[1] = argument1 + 0x98;

    *(int *)(argument2 + 2) = value3;

    return;

  }

  *(uint64_t *)(argument1 + 0x18) = 0;

  *(int64_t *)(argument1 + 0x58) = *argument2;

  *(int64_t *)(argument1 + 0x98) = argument2[1];

  *(uint32_t *)(argument1 + 0x10) = *(uint32_t *)(argument2 + 2) & 0x7fffffff;

  return;

}
}   // namespace ns_Scaleform_Render_MaskEffect_ChainNext

// @f4 0x14244f850
namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_ChainNext {
// A list node: next link, a cleared pointer and flags.
struct Node
{
    Node* next;  // 0x00
    void*    unk08; // 0x08
    uint16_t flags; // 0x10
};

// A list header: head, tail and a count whose top bit is a flag.
struct List
{
    Node* head;  // 0x00
    Node* tail;  // 0x08
    uint32_t count; // 0x10
};

struct Object
{
    void Scaleform_Render_ProjectionMatrix3DEffect_ChainNext(List* list); // wrap the list between this object's two nodes

    uint8_t  unk00[0x10];
    uint32_t count; // 0x10
    uint8_t  unk14[4];
    Node  first; // 0x18
    uint8_t  unk30[0x28];
    Node  last;  // 0x58
};

void Object::Scaleform_Render_ProjectionMatrix3DEffect_ChainNext(List* list)
{
    Node* b = &last;
    Node* a = &first;
    a->next = list->head;
    a->unk08 = NULL;
    a->flags = 0;
    list->tail->next = b;
    b->unk08 = NULL;
    b->flags = 0;
    uint32_t n = (list->count & 0x7fffffff) + 2;
    count = n;
    list->head = a;
    list->tail = b;
    list->count = n;
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_ChainNext

// @f4 0x14244f8a0
namespace ns_Scaleform_Render_UserDataEffect_ChainNext {
// A singly linked list node with a link to the next node and two cleared state fields.
struct LinkNode
{
    LinkNode* next;
    void* data;
    uint16_t state;
};

// A list with its first and last node; the top bit of the count is a flag kept separately.
struct LinkList
{
    LinkNode* head;
    LinkNode* tail;
    uint32_t count;
};

// An object that brackets a list with a node in front of it and a node behind it.
struct BracketedList
{
    void* vtable;
    void* owner;
    uint32_t count;
    LinkNode front;
    void* firstItem;
    void* lastItem;
    void* current;
    void* userData;
    void* context;
    LinkNode back;

    void Scaleform_Render_UserDataEffect_ChainNext(LinkList* list);
};

// Puts this object's front node before the list's head and its back node after the list's tail.
void BracketedList::Scaleform_Render_UserDataEffect_ChainNext(LinkList* list)
{
    LinkNode* last = &back;
    LinkNode* first = &front;
    first->next = list->head;
    first->data = 0;
    first->state = 0;
    list->tail->next = last;
    last->data = 0;
    last->state = 0;
    uint32_t total = (list->count & 0x7FFFFFFF) + 2;
    count = total;
    list->head = first;
    list->tail = last;
    list->count = total;
}
}   // namespace ns_Scaleform_Render_UserDataEffect_ChainNext

// @f4 0x14244f8f0
namespace ns_Scaleform_Render_ViewMatrix3DEffect_ChainNext {
// A list node: next link, a cleared pointer and flags.
struct Node
{
    Node* next;  // 0x00
    void*    unk08; // 0x08
    uint16_t flags; // 0x10
};

// A list header: head, tail and a count whose top bit is a flag.
struct List
{
    Node* head;  // 0x00
    Node* tail;  // 0x08
    uint32_t count; // 0x10
};

struct Object
{
    void Scaleform_Render_ViewMatrix3DEffect_ChainNext(List* list); // wrap the list between this object's two nodes

    uint8_t  unk00[0x10];
    uint32_t count; // 0x10
    uint8_t  unk14[4];
    Node  first; // 0x18
    uint8_t  unk30[0x28];
    Node  last;  // 0x58
};

void Object::Scaleform_Render_ViewMatrix3DEffect_ChainNext(List* list)
{
    Node* b = &last;
    Node* a = &first;
    a->next = list->head;
    a->unk08 = NULL;
    a->flags = 0;
    list->tail->next = b;
    b->unk08 = NULL;
    b->flags = 0;
    uint32_t n = (list->count & 0x7fffffff) + 2;
    count = n;
    list->head = a;
    list->tail = b;
    list->count = n;
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DEffect_ChainNext

// @f4 0x14244f940
namespace ns_Scaleform_Render_CacheEffect_ChainNextDefault {
struct Node {
    Node* unknown000;
    uint64_t unknown008;
    uint16_t unknown010;
};

struct Container {
    Node* unknown000;
    Node* unknown008;
    uint32_t unknown010;
};

struct Result {
    uint8_t unknown000[0x10];
    uint32_t unknown010;
};

void Scaleform_Render_CacheEffect_ChainNextDefault(Result* out, Container* source, Node* dest, Node* value)
{
    dest->unknown000 = source->unknown000;
    dest->unknown008 = 0;
    dest->unknown010 = 0;
    source->unknown008->unknown000 = value;
    value->unknown008 = 0;
    value->unknown010 = 0;
    uint32_t count = source->unknown010;
    count &= 0x7FFFFFFFu;
    count += 2;
    out->unknown010 = count;
    source->unknown000 = dest;
    source->unknown008 = value;
    source->unknown010 = count;
}
}   // namespace ns_Scaleform_Render_CacheEffect_ChainNextDefault

// @f4 0x14244f980
namespace ns_Scaleform_Render_SortKey_GetData {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_SortKey_GetData(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_SortKey_GetData

// @f4 0x14244f990
namespace ns_Scaleform_Render_BundleEntry_GetNextPattern {
__int64 Scaleform_Render_BundleEntry_GetNextPattern(const __int64* value)
{
    return *value;
}
}   // namespace ns_Scaleform_Render_BundleEntry_GetNextPattern

// @f4 0x14244f9a0
namespace ns_Scaleform_Render_BlendModeEffect_GetRange {
struct Object;
struct Arg1;

struct Member18_Object
{
	char data[0x40];
};

struct Member58_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x4];
	Member18_Object k18;
	Member58_Object k58;
};

struct Arg1
{
	void* p0;
	void* p8;
	unsigned int u10;
};

void Scaleform_Render_BlendModeEffect_GetRange(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->u10;
	apArg1->p0 = &apThis->k18;
	apArg1->u10 = v0;
	apArg1->p8 = &apThis->k58;
}
}   // namespace ns_Scaleform_Render_BlendModeEffect_GetRange

// @f4 0x14244f9c0
namespace ns_Scaleform_Render_FilterEffect_GetRange {
uint64_t Scaleform_Render_FilterEffect_GetRange(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
        *reinterpret_cast<uint64_t*>(arg2) = arg1 + 0x20;
        *reinterpret_cast<uint32_t*>(arg2 + 0x10) = value2;
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = arg1 + 0x60;
        return arg1 + 0x60;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg2) = value4;
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = value2;
    *reinterpret_cast<uint32_t*>(arg2 + 0x10) = value3;
    return value4;
}
}   // namespace ns_Scaleform_Render_FilterEffect_GetRange

// @f4 0x14244fa00
namespace ns_Scaleform_Render_MaskEffect_GetRange {
namespace Scaleform {
template <class T> class Ptr {
public:
    ~Ptr();

private:
    T* pObject;
};

namespace Render {
class HAL;
class State;
class Bundle;
class TreeCacheNode;
struct SortKeyInterface;
enum StateType : int;
enum MaskEffectState : int;

class SortKey {
    SortKeyInterface* pImpl;
    void* Data;
};

class BundleEntry {
public:
    bool HasNextPattern() const { return pNextPattern != nullptr; }
    BundleEntry* GetNextPattern() const { return pNextPattern; }

private:
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    uint16_t ChainHeight;
    uint16_t IndexHint;
    SortKey Key;
    Ptr<Bundle> pBundle;
    bool Removed;
    TreeCacheNode* pSourceNode;
};

class BundleEntryRange {
public:
    void Init(BundleEntry* first, BundleEntry* last, uint32_t length) {
        pFirst = first;
        pLast = last;
        Length = length;
    }

private:
    BundleEntry* pFirst;
    BundleEntry* pLast;
    uint32_t Length;
};

class CacheEffect {
public:
    virtual ~CacheEffect();
    virtual StateType GetType() const = 0;
    virtual TreeCacheNode* GetSourceNode() const = 0;
    virtual bool Update(HAL*, const State*) = 0;
    virtual void ChainNext(BundleEntryRange*, BundleEntryRange*) = 0;
    virtual void GetRange(BundleEntryRange*) = 0;

protected:
    CacheEffect* pNext;
    uint32_t Length;
};

namespace MatrixPoolImpl {
struct EntryHandle;
}

class HMatrix {
    MatrixPoolImpl::EntryHandle* pHandle;
};

class MaskEffect : public CacheEffect {
public:
    BundleEntry StartEntry, EndEntry, PopEntry;
    MaskEffectState MES;
    HMatrix BoundsMatrix;

    virtual StateType GetType() const;
    virtual TreeCacheNode* GetSourceNode() const;
    virtual bool Update(HAL*, const State*);
    virtual void ChainNext(BundleEntryRange*, BundleEntryRange*);
    virtual void GetRange(BundleEntryRange* result);
};

// src: PC_PDB_2019 0x14244fa00
void MaskEffect::GetRange(BundleEntryRange* result) {
    if (StartEntry.HasNextPattern())
        result->Init(&StartEntry, &PopEntry, Length);
    else
        result->Init(EndEntry.GetNextPattern(), PopEntry.GetNextPattern(), Length);
}
}
}
}   // namespace ns_Scaleform_Render_MaskEffect_GetRange

// @f4 0x14244fa40
namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_GetRange {
struct Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Param {
    uint32_t unknown_0;
    uint32_t unknown_4;
    uint32_t unknown_8;
    uint32_t unknown_c;
    uint32_t unknown_10;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
};

struct Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Out {
    uint64_t unknown_0;
    uint64_t unknown_8;
    uint32_t unknown_18;
};

extern "C" {
    void Scaleform_Render_ProjectionMatrix3DEffect_GetRange(Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Param* a1, Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Out* a2);
}

void Scaleform_Render_ProjectionMatrix3DEffect_GetRange(Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Param* a1, Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Out* a2) {
    uint32_t val = a1->unknown_10;

    a2->unknown_0 = (uint64_t)((uint8_t*)a1 + 0x18);
    a2->unknown_8 = (uint64_t)((uint8_t*)a1 + 0x58);
    a2->unknown_18 = val;
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_GetRange

// @f4 0x14244fa60
namespace ns_Scaleform_Render_UserDataEffect_GetRange {
struct Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Param {
    uint32_t unknown_0;
    uint32_t unknown_4;
    uint32_t unknown_8;
    uint32_t unknown_c;
    uint32_t unknown_10;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
};

struct Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Out {
    uint64_t unknown_0;
    uint64_t unknown_8;
    uint32_t unknown_18;
};

extern "C" {
    void Scaleform_Render_UserDataEffect_GetRange(Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Param* a1, Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Out* a2);
}

void Scaleform_Render_UserDataEffect_GetRange(Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Param* a1, Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Out* a2) {
    uint32_t val = a1->unknown_10;

    a2->unknown_0 = (uint64_t)((uint8_t*)a1 + 0x18);
    a2->unknown_8 = (uint64_t)((uint8_t*)a1 + 0x58);
    a2->unknown_18 = val;
}
}   // namespace ns_Scaleform_Render_UserDataEffect_GetRange

// @f4 0x14244fa80
namespace ns_Scaleform_Render_ViewMatrix3DEffect_GetRange {
struct Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Param {
    uint32_t unknown_0;
    uint32_t unknown_4;
    uint32_t unknown_8;
    uint32_t unknown_c;
    uint32_t unknown_10;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
};

struct Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Out {
    uint64_t unknown_0;
    uint64_t unknown_8;
    uint32_t unknown_18;
};

extern "C" {
    void Scaleform_Render_ViewMatrix3DEffect_GetRange(Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Param* a1, Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Out* a2);
}

void Scaleform_Render_ViewMatrix3DEffect_GetRange(Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Param* a1, Scaleform_Render_ProjectionMatrix3DEffect_GetRange_Out* a2) {
    uint32_t val = a1->unknown_10;

    a2->unknown_0 = (uint64_t)((uint8_t*)a1 + 0x18);
    a2->unknown_8 = (uint64_t)((uint8_t*)a1 + 0x58);
    a2->unknown_18 = val;
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DEffect_GetRange

// @f4 0x14244faa0
namespace ns_Scaleform_Render_BlendModeEffect_GetSourceNode {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

void* Scaleform_Render_BlendModeEffect_GetSourceNode(UnkObject* self) {
    return self->unk50;
}
}   // namespace ns_Scaleform_Render_BlendModeEffect_GetSourceNode

// @f4 0x14244fab0
namespace ns_Scaleform_Render_FilterEffect_GetSourceNode {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* Scaleform_Render_FilterEffect_GetSourceNode(UnkObject* self) {
    return self->unk58;
}
}   // namespace ns_Scaleform_Render_FilterEffect_GetSourceNode

// @f4 0x14244fac0
namespace ns_Scaleform_Render_MaskEffect_GetSourceNode {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

void* Scaleform_Render_MaskEffect_GetSourceNode(UnkObject* self) {
    return self->unk50;
}
}   // namespace ns_Scaleform_Render_MaskEffect_GetSourceNode

// @f4 0x14244fad0
namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_GetSourceNode {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

void* Scaleform_Render_ProjectionMatrix3DEffect_GetSourceNode(UnkObject* self) {
    return self->unk50;
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_GetSourceNode

// @f4 0x14244fae0
namespace ns_Scaleform_Render_UserDataEffect_GetSourceNode {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

void* Scaleform_Render_UserDataEffect_GetSourceNode(UnkObject* self) {
    return self->unk50;
}
}   // namespace ns_Scaleform_Render_UserDataEffect_GetSourceNode

// @f4 0x14244faf0
namespace ns_Scaleform_Render_ViewMatrix3DEffect_GetSourceNode {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

void* Scaleform_Render_ViewMatrix3DEffect_GetSourceNode(UnkObject* self) {
    return self->unk50;
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DEffect_GetSourceNode

// @f4 0x14244fb00
namespace ns_Scaleform_Render_BlendModeEffect_GetType {
// Returns the fixed value 0x1; what the value means is not known yet.
int Scaleform_Render_BlendModeEffect_GetType()
{
    return 0x1;
}
}   // namespace ns_Scaleform_Render_BlendModeEffect_GetType

// @f4 0x14244fb10
namespace ns_Scaleform_Render_FilterEffect_GetType {
// Returns the fixed value 0x3; what the value means is not known yet.
int Scaleform_Render_FilterEffect_GetType()
{
    return 0x3;
}
}   // namespace ns_Scaleform_Render_FilterEffect_GetType

// @f4 0x14244fb20
namespace ns_Scaleform_Render_MaskEffect_GetType {
// Returns the fixed value 0x4; what the value means is not known yet.
int Scaleform_Render_MaskEffect_GetType()
{
    return 0x4;
}
}   // namespace ns_Scaleform_Render_MaskEffect_GetType

// @f4 0x14244fb30
namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_GetType {
// Returns the fixed value 0x6; what the value means is not known yet.
int Scaleform_Render_ProjectionMatrix3DEffect_GetType()
{
    return 0x6;
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_GetType

// @f4 0x14244fb40
namespace ns_Scaleform_Render_UserDataEffect_GetType {
// Returns the fixed value 0x7; what the value means is not known yet.
int Scaleform_Render_UserDataEffect_GetType()
{
    return 0x7;
}
}   // namespace ns_Scaleform_Render_UserDataEffect_GetType

// @f4 0x14244fb50
namespace ns_Scaleform_Render_ViewMatrix3DEffect_GetType {
// Returns the fixed value 0x5; what the value means is not known yet.
int Scaleform_Render_ViewMatrix3DEffect_GetType()
{
    return 0x5;
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DEffect_GetType

// @f4 0x14244fb60
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_GetUserDataFloat {
// addr: 0x14214d4b0
// src: reasoned

struct DataA
{
    uint8_t pad[0xf];
    uint8_t flags;
};

struct DataB
{
    uint8_t pad[0xf];
    volatile uint8_t flags;
};

struct Holder
{
    DataA* data;
};

extern uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3[];

void* Scaleform_Render_MatrixPoolImpl_HMatrix_GetUserDataFloat(Holder** holder)
{
    DataA* data = (*holder)->data;
    if ((data->flags & 8) == 0)
        return nullptr;
    DataB* other = (DataB*)data;
    uint32_t entry = Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3[(other->flags & 0xf) * 5];
    return (uint8_t*)data + ((int64_t)(int32_t)(entry << 4) + 0x10);
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_GetUserDataFloat

// @f4 0x14244fba0
namespace ns_Scaleform_Render_BundleEntryRange_Init {
// src: reasoned
struct Triple
{
    void Scaleform_Render_BundleEntryRange_Init(void* a, void* b, uint32_t c);

    void*    first;  // 0x00
    void*    second; // 0x08
    uint32_t third;  // 0x10
};

// Sets all three fields.
void Triple::Scaleform_Render_BundleEntryRange_Init(void* a, void* b, uint32_t c)
{
    first = a;
    second = b;
    third = c;
}
}   // namespace ns_Scaleform_Render_BundleEntryRange_Init

// @f4 0x14244fbb0
namespace ns_Scaleform_Render_StateBag_IsEmpty {
struct Object
{
    bool Scaleform_Render_StateBag_IsEmpty() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object::Scaleform_Render_StateBag_IsEmpty() const
{
    return value == NULL;
}
}   // namespace ns_Scaleform_Render_StateBag_IsEmpty

// @f4 0x14244fbc0
namespace ns_Scaleform_Render_BundleEntry_SetNextPattern {
struct Object
{
    uint64_t value; // 0x00
};

// Sets the 64-bit field at offset 0x0.
void Scaleform_Render_BundleEntry_SetNextPattern(Object* object, uint64_t value)
{
    object->value = value;
}
}   // namespace ns_Scaleform_Render_BundleEntry_SetNextPattern

// @f4 0x14244fbd0
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_SetUserDataFloat {
void Scaleform_Render_MatrixPoolImpl_HMatrix_SetUserData(void* a, void* b, uint64_t bytes);

// Reasoned: Scaleform_Render_MatrixPoolImpl_HMatrix_SetUserData for a count of 32-bit items.
void Scaleform_Render_MatrixPoolImpl_HMatrix_SetUserDataFloat(void* a, void* b, uint64_t count)
{
    Scaleform_Render_MatrixPoolImpl_HMatrix_SetUserData(a, b, count * 4);
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_SetUserDataFloat

// @f4 0x142450310
namespace ns_Scaleform_Render_BlendModeEffect_UpdateCxform {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void Scaleform_Render_MatrixPoolImpl_HMatrix_SetCxform(void*);

void Scaleform_Render_BlendModeEffect_UpdateCxform(Object* apArg1)
{
    Scaleform_Render_MatrixPoolImpl_HMatrix_SetCxform(&apArg1->m98);
}
}   // namespace ns_Scaleform_Render_BlendModeEffect_UpdateCxform

// @f4 0x142450320
namespace ns_Scaleform_Render_FilterEffect_UpdateCxform {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned char ma0; // +0xa0
};

void Scaleform_Render_MatrixPoolImpl_HMatrix_SetCxform(void*);

void Scaleform_Render_FilterEffect_UpdateCxform(Object* apArg1)
{
    Scaleform_Render_MatrixPoolImpl_HMatrix_SetCxform(&apArg1->ma0);
}
}   // namespace ns_Scaleform_Render_FilterEffect_UpdateCxform

// @f4 0x142450330
namespace ns_Scaleform_Render_CacheEffectChain_UpdateEffects {
// src: PC_PDB_2019 0x142450330 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (members)
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            class Entry;
            struct SnapshotPage;

            // src: PDB 1.10.155 (slots, layout)
            class EntryData
            {
            public:
                virtual ~EntryData();
                virtual void unknownVirtual008();
                virtual void unknown010();
                virtual void unknown018();
                virtual void unknown020();

                uint8_t unknown008[0x8];
            };

            // src: PDB 1.10.155 (layout, GetDisplayDataBase)
            class Entry
            {
            public:
                inline const EntryData* GetDisplayDataBase() const;

                uint8_t unknown000[0x38];
            };

            // src: PDB 1.10.155 (base, members, GetCleanData)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                // the lowest bit of an item marks it destroyed
                EntryData* GetCleanData(unsigned int index) { return (EntryData*)((unsigned __int64)pData[index] & ~(unsigned __int64)1); }

                uint8_t unknown010[0x8];
                SnapshotPage* pOlderSnapshotPage;
                SnapshotPage* pNewerSnapshotPage;
                EntryData* pData[72];
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPageBase : public ListNode<EntryPageBase>
            {
                uint8_t unknown010[0x10];
                SnapshotPage* pSnapshotPage;
                SnapshotPage* pDisplaySnapshotPage;
                SnapshotPage* pTempPage;
            };

            // src: PDB 1.10.155 (base, member)
            struct EntryPage : public EntryPageBase
            {
                Entry Entries[72];
            };

            // src: PDB 1.10.155 (members, constructor, GetDisplayData)
            class EntryRef
            {
            public:
                // entry pages are 4 KB aligned: the page is the entry's address rounded down
                EntryRef(const Entry* pentry)
                {
                    pPage = (EntryPage*)((unsigned __int64)pentry & ~(unsigned __int64)(0x1000 - 1));
                    Index = unsigned(pentry - &pPage->Entries[0]);
                }

                EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }

            private:
                EntryPage* pPage;
                unsigned int Index;
            };

            const EntryData* Entry::GetDisplayDataBase() const { return EntryRef(this).GetDisplayData(); }
        }

        class State;
        class TreeCacheNode;
        class TreeCacheRoot;

        // src: PDB 1.10.155 (enum)
        enum StateType
        {
        };

        // src: PDB 1.10.155 (members)
        class StateData
        {
        public:
            union
            {
                unsigned __int64 ArraySize;
                uint8_t unknown000[0x8];
            };
            uint8_t unknown008[0x8];
        };

        // src: PDB 1.10.155 (base, IsEmpty, GetState)
        class StateBag : private StateData
        {
        public:
            bool IsEmpty() const { return ArraySize == 0; }
            const State* GetState(StateType state) const;
        };

        // src: PDB 1.10.155 (base, member, layout, GetDisplayData)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            class NodeData : public ContextImpl::EntryData
            {
            public:
                uint8_t unknown010[0x30];
                StateBag States;
            };

            const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
        };

        // src: PDB 1.10.155 (slots, member)
        class CacheEffect
        {
        public:
            virtual ~CacheEffect();
            virtual StateType GetType() const = 0;
            virtual TreeCacheNode* unknown010() const = 0;
            virtual bool Update(const State* state) = 0;

            CacheEffect* pNext;
        };

        // src: PDB 1.10.155 (members)
        struct ChainOrderRecord
        {
            StateType Type;
            unsigned int ChangeFlag;
            CacheEffect* (*Factory)(TreeCacheNode* node, const State* state, CacheEffect* next);
        };

        // the effect kinds in the order they apply, each with its change flag and factory
        extern ChainOrderRecord Scaleform_Render_ChainOrderSequence[6];

        // src: PDB 1.10.155 (members)
        class TreeCacheNode
        {
        public:
            virtual ~TreeCacheNode();

            uint8_t unknown008[0x10];
            TreeCacheRoot* pRoot;
            TreeNode* pNode;
        };

        // src: PDB 1.10.155 (member, UpdateEffects)
        class CacheEffectChain
        {
        public:
            bool UpdateEffects(TreeCacheNode* node, unsigned int changeFlags);

            CacheEffect* pEffect;
        };

        bool CacheEffectChain::UpdateEffects(TreeCacheNode* node, unsigned int changeFlags)
        {
            bool parentChanged = false;

            if (!node->pNode)
            {
                return false;
            }
            const StateBag& states = node->pNode->GetDisplayData()->States;

            // walk the effects in table order: update, remove or create each kind
            CacheEffect** link = &pEffect;
            CacheEffect* effect = pEffect;

            if (!effect && states.IsEmpty())
            {
                return false;
            }

            for (unsigned __int64 i = 0; i < sizeof(Scaleform_Render_ChainOrderSequence) / sizeof(Scaleform_Render_ChainOrderSequence[0]); i++)
            {
                ChainOrderRecord& record = Scaleform_Render_ChainOrderSequence[i];

                if (effect && effect->GetType() == record.Type)
                {
                    CacheEffect* next = effect->pNext;

                    if (changeFlags & record.ChangeFlag)
                    {
                        const State* state = states.GetState(record.Type);
                        if (!state)
                        {
                            // its state is gone: the effect goes
                            delete effect;
                            *link = next;
                            parentChanged = true;
                            effect = next;
                            continue;
                        }

                        parentChanged |= effect->Update(state);
                    }
                    link = &effect->pNext;
                    effect = next;
                }
                else if (changeFlags & record.ChangeFlag)
                {
                    // no effect of this kind yet: one is made if the state is there
                    const State* state = states.GetState(record.Type);
                    if (state)
                    {
                        CacheEffect* created = record.Factory(node, state, effect);
                        if (created)
                        {
                            *link = created;
                            link = &created->pNext;
                        }
                    }
                }
            }

            return parentChanged;
        }
    }
}
}   // namespace ns_Scaleform_Render_CacheEffectChain_UpdateEffects

// @f4 0x1424504c0
namespace ns_Scaleform_Render_BlendModeEffect_UpdateMatrix {
extern "C" void Scaleform_Render_MatrixPoolImpl_HMatrix_SetMatrix2D(void* param_rcx);

bool Scaleform_Render_BlendModeEffect_UpdateMatrix(void* param_rcx)
{
    Scaleform_Render_MatrixPoolImpl_HMatrix_SetMatrix2D((uint8_t*)param_rcx + 0x98);
    return true;
}
}   // namespace ns_Scaleform_Render_BlendModeEffect_UpdateMatrix

// @f4 0x142450ae0
namespace ns_Scaleform_Render_MaskEffect_UpdateMatrix {
struct Sub {
    char data[8];
};

struct Obj {
    char pad[0xd8];
    int value;
    char pad2[4];
    Sub sub;
};

void Scaleform_Render_MatrixPoolImpl_HMatrix_SetMatrix2D(Sub* sub, void* arg);

bool Scaleform_Render_MaskEffect_UpdateMatrix(Obj* self, int expected, void* arg)
{
    Scaleform_Render_MatrixPoolImpl_HMatrix_SetMatrix2D(&self->sub, arg);
    return expected != self->value;
}
}   // namespace ns_Scaleform_Render_MaskEffect_UpdateMatrix

// @f4 0x142450b20
namespace ns_Scaleform_Render_UserDataEffect_rebuildBundles {
struct Pair
{
    void* first;
    void* second;
};

struct VTable
{
    void* unk00;
    void (*unk08)(void*, void*);
    void (*unk10)(void*, void*);
};

struct Source
{
    uint64_t unk00;
    Pair* pair;
};

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Pair stored;
};

Pair* Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle(void* buffer, uint32_t code, void* value);

void Scaleform_Render_UserDataEffect_rebuildBundles(Owner* owner, Source* source)
{
    void* buffer[2];
    Pair* pair = Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle(buffer, 14, source->pair);

    VTable* sourceVtable = *(VTable**)pair->first;
    void* sourceArg = pair->second;
    sourceVtable->unk08(pair->first, sourceArg);

    VTable* ownerVtable = *(VTable**)owner->stored.first;
    ownerVtable->unk10(owner->stored.first, owner->stored.second);

    owner->stored.first = pair->first;
    owner->stored.second = pair->second;

    VTable* finalVtable = *(VTable**)buffer[0];
    finalVtable->unk10(buffer[0], buffer[1]);
}
}   // namespace ns_Scaleform_Render_UserDataEffect_rebuildBundles

// @f4 0x142450b90
namespace ns_Scaleform_Render_CacheEffectChain_updateBundleChain {
class ChainNode {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Visit(void* first, void* second);

    ChainNode* next;
};

// Visits the chain from its far end back to node.
void Scaleform_Render_CacheEffectChain_updateBundleChain(void* visitor, ChainNode* node, void* first, void* second) {
    if (node->next) {
        Scaleform_Render_CacheEffectChain_updateBundleChain(visitor, node->next, first, second);
    }
    node->Visit(first, second);
}
}   // namespace ns_Scaleform_Render_CacheEffectChain_updateBundleChain

// @f4 0x142b37fa0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_CacheEffect {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_CacheEffect
