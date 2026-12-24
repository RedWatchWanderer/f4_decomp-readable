// Functions of bssystem/win32/BSWin32TaskletManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x141b6aca0
#pragma push_macro("Assert")
#pragma push_macro("BL_CODES")
#pragma push_macro("BUSY_STATE")
#pragma push_macro("Buf_size")
#pragma push_macro("Bytef")
#pragma push_macro("COMMENT_STATE")
#pragma push_macro("Code")
#pragma push_macro("DEFLATE_H")
#pragma push_macro("DEF_MEM_LEVEL")
#pragma push_macro("DEF_WBITS")
#pragma push_macro("DIST_CODE_LEN")
#pragma push_macro("DYN_TREES")
#pragma push_macro("D_CODES")
#pragma push_macro("Dad")
#pragma push_macro("END_BLOCK")
#pragma push_macro("ERR_MSG")
#pragma push_macro("ERR_RETURN")
#pragma push_macro("EXTRA_STATE")
#pragma push_macro("FAR")
#pragma push_macro("FINISH_STATE")
#pragma push_macro("F_OPEN")
#pragma push_macro("Freq")
#pragma push_macro("GZIP")
#pragma push_macro("HAVE_MEMCPY")
#pragma push_macro("HCRC_STATE")
#pragma push_macro("HEAP_SIZE")
#pragma push_macro("INIT_STATE")
#pragma push_macro("LENGTH_CODES")
#pragma push_macro("LITERALS")
#pragma push_macro("L_CODES")
#pragma push_macro("Len")
#pragma push_macro("MAXSEG_64K")
#pragma push_macro("MAX_BITS")
#pragma push_macro("MAX_BL_BITS")
#pragma push_macro("MAX_DIST")
#pragma push_macro("MAX_MATCH")
#pragma push_macro("MAX_MEM_LEVEL")
#pragma push_macro("MAX_WBITS")
#pragma push_macro("MIN_LOOKAHEAD")
#pragma push_macro("MIN_MATCH")
#pragma push_macro("MSDOS")
#pragma push_macro("NAME_STATE")
#pragma push_macro("NO_DUMMY_DECL")
#pragma push_macro("NO_MEMCPY")
#pragma push_macro("OS2")
#pragma push_macro("OS_CODE")
#pragma push_macro("PRESET_DICT")
#pragma push_macro("REPZ_11_138")
#pragma push_macro("REPZ_3_10")
#pragma push_macro("REP_3_6")
#pragma push_macro("SEEK_CUR")
#pragma push_macro("SEEK_END")
#pragma push_macro("SEEK_SET")
#pragma push_macro("SMALLEST")
#pragma push_macro("SMALL_MEDIUM")
#pragma push_macro("STATIC_TREES")
#pragma push_macro("STDC")
#pragma push_macro("STDC99")
#pragma push_macro("STORED_BLOCK")
#pragma push_macro("SYS16BIT")
#pragma push_macro("TRY_FREE")
#pragma push_macro("Trace")
#pragma push_macro("Tracec")
#pragma push_macro("Tracecv")
#pragma push_macro("Tracev")
#pragma push_macro("Tracevv")
#pragma push_macro("UNALIGNED_OK")
#pragma push_macro("WIN32")
#pragma push_macro("WINDOWS")
#pragma push_macro("WIN_INIT")
#pragma push_macro("ZALLOC")
#pragma push_macro("ZCONF_H")
#pragma push_macro("ZEXPORT")
#pragma push_macro("ZEXPORTVA")
#pragma push_macro("ZEXTERN")
#pragma push_macro("ZFREE")
#pragma push_macro("ZLIB_H")
#pragma push_macro("ZLIB_INTERNAL")
#pragma push_macro("ZLIB_VERNUM")
#pragma push_macro("ZLIB_VERSION")
#pragma push_macro("ZLIB_VER_MAJOR")
#pragma push_macro("ZLIB_VER_MINOR")
#pragma push_macro("ZLIB_VER_REVISION")
#pragma push_macro("ZLIB_VER_SUBREVISION")
#pragma push_macro("ZSWAP32")
#pragma push_macro("ZUTIL_H")
#pragma push_macro("Z_ARG")
#pragma push_macro("Z_ASCII")
#pragma push_macro("Z_BEST_COMPRESSION")
#pragma push_macro("Z_BEST_SPEED")
#pragma push_macro("Z_BINARY")
#pragma push_macro("Z_BLOCK")
#pragma push_macro("Z_BUF_ERROR")
#pragma push_macro("Z_DATA_ERROR")
#pragma push_macro("Z_DEFAULT_COMPRESSION")
#pragma push_macro("Z_DEFAULT_STRATEGY")
#pragma push_macro("Z_DEFLATED")
#pragma push_macro("Z_ERRNO")
#pragma push_macro("Z_FILTERED")
#pragma push_macro("Z_FINISH")
#pragma push_macro("Z_FIXED")
#pragma push_macro("Z_FULL_FLUSH")
#pragma push_macro("Z_HAVE_STDARG_H")
#pragma push_macro("Z_HAVE_UNISTD_H")
#pragma push_macro("Z_HUFFMAN_ONLY")
#pragma push_macro("Z_LARGE64")
#pragma push_macro("Z_LFS64")
#pragma push_macro("Z_MEM_ERROR")
#pragma push_macro("Z_NEED_DICT")
#pragma push_macro("Z_NO_COMPRESSION")
#pragma push_macro("Z_NO_FLUSH")
#pragma push_macro("Z_NULL")
#pragma push_macro("Z_OK")
#pragma push_macro("Z_PARTIAL_FLUSH")
#pragma push_macro("Z_RLE")
#pragma push_macro("Z_STREAM_END")
#pragma push_macro("Z_STREAM_ERROR")
#pragma push_macro("Z_SYNC_FLUSH")
#pragma push_macro("Z_TEXT")
#pragma push_macro("Z_TREES")
#pragma push_macro("Z_U4")
#pragma push_macro("Z_UNKNOWN")
#pragma push_macro("Z_VERSION_ERROR")
#pragma push_macro("Z_WANT64")
#pragma push_macro("_PTRDIFF_T_DEFINED")
#pragma push_macro("_tr_tally_dist")
#pragma push_macro("_tr_tally_lit")
#pragma push_macro("adler32_combine")
#pragma push_macro("const")
#pragma push_macro("crc32_combine")
#pragma push_macro("d_code")
#pragma push_macro("deflateInit")
#pragma push_macro("deflateInit2")
#pragma push_macro("fdopen")
#pragma push_macro("gzgetc")
#pragma push_macro("gzoffset")
#pragma push_macro("gzopen")
#pragma push_macro("gzseek")
#pragma push_macro("gztell")
#pragma push_macro("inflateBackInit")
#pragma push_macro("inflateInit")
#pragma push_macro("inflateInit2")
#pragma push_macro("local")
#pragma push_macro("max_insert_length")
#pragma push_macro("pqremove")
#pragma push_macro("put_byte")
#pragma push_macro("put_short")
#pragma push_macro("send_bits")
#pragma push_macro("send_code")
#pragma push_macro("smaller")
#pragma push_macro("z_adler32_combine")
#pragma push_macro("z_const")
#pragma push_macro("z_crc32_combine")
#pragma push_macro("z_gzgetc")
#pragma push_macro("z_gzoffset")
#pragma push_macro("z_gzopen")
#pragma push_macro("z_gzseek")
#pragma push_macro("z_gztell")
#pragma push_macro("z_off64_t")
#pragma push_macro("z_off_t")
#pragma push_macro("zlib_version")
#pragma push_macro("zmemcmp")
#pragma push_macro("zmemcpy")
#pragma push_macro("zmemzero")
namespace ns_copy_block {
// copy_block  // src: zlib 1.2.7 trees.c (version string "1.2.7" in the executable)


#ifndef DEFLATE_H
#define DEFLATE_H

#ifndef ZUTIL_H
#define ZUTIL_H

#ifdef HAVE_HIDDEN
#  define ZLIB_INTERNAL __attribute__((visibility ("hidden")))
#else
#  define ZLIB_INTERNAL
#endif

#ifndef ZLIB_H
#define ZLIB_H

#ifndef ZCONF_H
#define ZCONF_H

#if defined(__MSDOS__) && !defined(MSDOS)
#  define MSDOS
#endif
#if (defined(OS_2) || defined(__OS2__)) && !defined(OS2)
#  define OS2
#endif
#if defined(_WINDOWS) && !defined(WINDOWS)
#  define WINDOWS
#endif
#if defined(_WIN32) || defined(_WIN32_WCE) || defined(__WIN32__)
#  ifndef WIN32
#    define WIN32
#  endif
#endif
#if (defined(MSDOS) || defined(OS2) || defined(WINDOWS)) && !defined(WIN32)
#  if !defined(__GNUC__) && !defined(__FLAT__) && !defined(__386__)
#    ifndef SYS16BIT
#      define SYS16BIT
#    endif
#  endif
#endif

#ifdef SYS16BIT
#  define MAXSEG_64K
#endif
#ifdef MSDOS
#  define UNALIGNED_OK
#endif

#ifdef __STDC_VERSION__
#  ifndef STDC
#    define STDC
#  endif
#  if __STDC_VERSION__ >= 199901L
#    ifndef STDC99
#      define STDC99
#    endif
#  endif
#endif
#if !defined(STDC) && (defined(__STDC__) || defined(__cplusplus))
#  define STDC
#endif
#if !defined(STDC) && (defined(__GNUC__) || defined(__BORLANDC__))
#  define STDC
#endif
#if !defined(STDC) && (defined(MSDOS) || defined(WINDOWS) || defined(WIN32))
#  define STDC
#endif
#if !defined(STDC) && (defined(OS2) || defined(__HOS_AIX__))
#  define STDC
#endif

#if defined(__OS400__) && !defined(STDC)
#  define STDC
#endif

#ifndef STDC
#  ifndef const
#    define const
#  endif
#endif

#if defined(ZLIB_CONST) && !defined(z_const)
#  define z_const const
#else
#  define z_const
#endif

#if defined(__MWERKS__)||defined(applec)||defined(THINK_C)||defined(__SC__)
#  define NO_DUMMY_DECL
#endif

#ifndef MAX_MEM_LEVEL
#  ifdef MAXSEG_64K
#    define MAX_MEM_LEVEL 8
#  else
#    define MAX_MEM_LEVEL 9
#  endif
#endif

#ifndef MAX_WBITS
#  define MAX_WBITS   15
#endif

#ifndef OF
#  ifdef STDC

#  else

#  endif
#endif

#ifndef Z_ARG
#  if defined(STDC) || defined(Z_HAVE_STDARG_H)
#    define Z_ARG(args)  args
#  else
#    define Z_ARG(args)  ()
#  endif
#endif

#ifdef SYS16BIT
#  if defined(M_I86SM) || defined(M_I86MM)

#    define SMALL_MEDIUM
#    ifdef _MSC_VER
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#  if (defined(__SMALL__) || defined(__MEDIUM__))

#    define SMALL_MEDIUM
#    ifdef __BORLANDC__
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#endif

#if defined(WINDOWS) || defined(WIN32)

#  ifdef ZLIB_DLL
#    if defined(WIN32) && (!defined(__BORLANDC__) || (__BORLANDC__ >= 0x500))
#      ifdef ZLIB_INTERNAL
#        define ZEXTERN extern __declspec(dllexport)
#      else
#        define ZEXTERN extern __declspec(dllimport)
#      endif
#    endif
#  endif

#  ifdef ZLIB_WINAPI
#    ifdef FAR
#      undef FAR
#    endif

#    define ZEXPORT WINAPI
#    ifdef WIN32
#      define ZEXPORTVA WINAPIV
#    else
#      define ZEXPORTVA FAR CDECL
#    endif
#  endif
#endif

#if defined (__BEOS__)
#  ifdef ZLIB_DLL
#    ifdef ZLIB_INTERNAL
#      define ZEXPORT   __declspec(dllexport)
#      define ZEXPORTVA __declspec(dllexport)
#    else
#      define ZEXPORT   __declspec(dllimport)
#      define ZEXPORTVA __declspec(dllimport)
#    endif
#  endif
#endif

#ifndef ZEXTERN
#  define ZEXTERN extern
#endif
#ifndef ZEXPORT
#  define ZEXPORT
#endif
#ifndef ZEXPORTVA
#  define ZEXPORTVA
#endif

#ifndef FAR
#  define FAR
#endif

#if !defined(__MACTYPES__)
typedef unsigned char  Byte;
#endif
typedef unsigned int   uInt;
typedef unsigned long  uLong;

#ifdef SMALL_MEDIUM

#  define Bytef Byte FAR
#else
   typedef Byte  FAR Bytef;
#endif
typedef char  FAR charf;
typedef int   FAR intf;
typedef uInt  FAR uIntf;
typedef uLong FAR uLongf;

#ifdef STDC
   typedef void const *voidpc;
   typedef void FAR   *voidpf;
   typedef void       *voidp;
#else
   typedef Byte const *voidpc;
   typedef Byte FAR   *voidpf;
   typedef Byte       *voidp;
#endif

#if !defined(Z_U4) && !defined(Z_SOLO) && defined(STDC)
#  if (UINT_MAX == 0xffffffffUL)
#    define Z_U4 unsigned
#  else
#    if (ULONG_MAX == 0xffffffffUL)
#      define Z_U4 unsigned long
#    else
#      if (USHRT_MAX == 0xffffffffUL)
#        define Z_U4 unsigned short
#      endif
#    endif
#  endif
#endif

#ifdef Z_U4
   typedef Z_U4 z_crc_t;
#else
   typedef unsigned long z_crc_t;
#endif

#ifdef HAVE_UNISTD_H
#  define Z_HAVE_UNISTD_H
#endif

#ifdef HAVE_STDARG_H
#  define Z_HAVE_STDARG_H
#endif

#ifdef STDC
#endif

#ifdef _WIN32
#endif

#if defined(LARGEFILE64_SOURCE) && -_LARGEFILE64_SOURCE - -1 == 1
#  undef _LARGEFILE64_SOURCE
#endif

#if defined(__WATCOMC__) && !defined(Z_HAVE_UNISTD_H)
#  define Z_HAVE_UNISTD_H
#endif
#  if defined(Z_HAVE_UNISTD_H) || defined(LARGEFILE64_SOURCE)
#    ifdef VMS
#    endif
#    ifndef z_off_t
#      define z_off_t off_t
#    endif
#  endif

#if defined(_LFS64_LARGEFILE) && _LFS64_LARGEFILE-0
#  define Z_LFS64
#endif

#if defined(_LARGEFILE64_SOURCE) && defined(Z_LFS64)
#  define Z_LARGE64
#endif

#if defined(_FILE_OFFSET_BITS) && _FILE_OFFSET_BITS-0 == 64 && defined(Z_LFS64)
#  define Z_WANT64
#endif

#if !defined(SEEK_SET) && !defined(Z_SOLO)
#  define SEEK_SET        0
#  define SEEK_CUR        1
#  define SEEK_END        2
#endif

#ifndef z_off_t
#  define z_off_t long
#endif

#if !defined(_WIN32) && defined(Z_LARGE64)
#  define z_off64_t off64_t
#else
#  if defined(_WIN32) && !defined(__GNUC__) && !defined(Z_SOLO)
#    define z_off64_t __int64
#  else
#    define z_off64_t z_off_t
#  endif
#endif

#if defined(__MVS__)
#endif

#endif

#ifdef __cplusplus
extern "C" {
#endif

#define ZLIB_VERSION "1.2.7"
#define ZLIB_VERNUM 0x1270
#define ZLIB_VER_MAJOR 1
#define ZLIB_VER_MINOR 2
#define ZLIB_VER_REVISION 7
#define ZLIB_VER_SUBREVISION 0

typedef voidpf (*alloc_func) (voidpf opaque, uInt items, uInt size);
typedef void   (*free_func)  (voidpf opaque, voidpf address);

struct internal_state;

typedef struct z_stream_s {
    z_const Bytef *next_in;
    uInt     avail_in;
    uLong    total_in;

    Bytef    *next_out;
    uInt     avail_out;
    uLong    total_out;

    z_const char *msg;
    struct internal_state FAR *state;

    alloc_func zalloc;
    free_func  zfree;
    voidpf     opaque;

    int     data_type;
    uLong   adler;
    uLong   reserved;
} z_stream;

typedef z_stream FAR *z_streamp;

typedef struct gz_header_s {
    int     text;
    uLong   time;
    int     xflags;
    int     os;
    Bytef   *extra;
    uInt    extra_len;
    uInt    extra_max;
    Bytef   *name;
    uInt    name_max;
    Bytef   *comment;
    uInt    comm_max;
    int     hcrc;
    int     done;
} gz_header;

typedef gz_header FAR *gz_headerp;

#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH    2
#define Z_FULL_FLUSH    3
#define Z_FINISH        4
#define Z_BLOCK         5
#define Z_TREES         6

#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_ERRNO        (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR   (-3)
#define Z_MEM_ERROR    (-4)
#define Z_BUF_ERROR    (-5)
#define Z_VERSION_ERROR (-6)

#define Z_NO_COMPRESSION         0
#define Z_BEST_SPEED             1
#define Z_BEST_COMPRESSION       9
#define Z_DEFAULT_COMPRESSION  (-1)

#define Z_FILTERED            1
#define Z_HUFFMAN_ONLY        2
#define Z_RLE                 3
#define Z_FIXED               4
#define Z_DEFAULT_STRATEGY    0

#define Z_BINARY   0
#define Z_TEXT     1
#define Z_ASCII    Z_TEXT
#define Z_UNKNOWN  2

#define Z_DEFLATED   8

#define Z_NULL  0

#define zlib_version zlibVersion()

ZEXTERN const char * ZEXPORT zlibVersion (void);

ZEXTERN int ZEXPORT deflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT deflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT inflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT inflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT deflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT deflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT deflateReset (z_streamp strm);

ZEXTERN int ZEXPORT deflateParams (z_streamp strm,
                                      int level,
                                      int strategy);

ZEXTERN int ZEXPORT deflateTune (z_streamp strm,
                                    int good_length,
                                    int max_lazy,
                                    int nice_length,
                                    int max_chain);

ZEXTERN uLong ZEXPORT deflateBound (z_streamp strm,
                                       uLong sourceLen);

ZEXTERN int ZEXPORT deflatePending (z_streamp strm,
                                       unsigned *pending,
                                       int *bits);

ZEXTERN int ZEXPORT deflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN int ZEXPORT deflateSetHeader (z_streamp strm,
                                         gz_headerp head);

ZEXTERN int ZEXPORT inflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT inflateSync (z_streamp strm);

ZEXTERN int ZEXPORT inflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT inflateReset (z_streamp strm);

ZEXTERN int ZEXPORT inflateReset2 (z_streamp strm,
                                      int windowBits);

ZEXTERN int ZEXPORT inflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN long ZEXPORT inflateMark (z_streamp strm);

ZEXTERN int ZEXPORT inflateGetHeader (z_streamp strm,
                                         gz_headerp head);

typedef unsigned (*in_func) (void FAR *, unsigned char FAR * FAR *);
typedef int (*out_func) (void FAR *, unsigned char FAR *, unsigned);

ZEXTERN int ZEXPORT inflateBack (z_streamp strm,
                                    in_func in, void FAR *in_desc,
                                    out_func out, void FAR *out_desc);

ZEXTERN int ZEXPORT inflateBackEnd (z_streamp strm);

ZEXTERN uLong ZEXPORT zlibCompileFlags (void);

ZEXTERN int ZEXPORT compress (Bytef *dest,   uLongf *destLen,
                                 const Bytef *source, uLong sourceLen);

ZEXTERN int ZEXPORT compress2 (Bytef *dest,   uLongf *destLen,
                                  const Bytef *source, uLong sourceLen,
                                  int level);

ZEXTERN uLong ZEXPORT compressBound (uLong sourceLen);

ZEXTERN int ZEXPORT uncompress (Bytef *dest,   uLongf *destLen,
                                   const Bytef *source, uLong sourceLen);

typedef struct gzFile_s *gzFile;

ZEXTERN gzFile ZEXPORT gzdopen (int fd, const char *mode);

ZEXTERN int ZEXPORT gzbuffer (gzFile file, unsigned size);

ZEXTERN int ZEXPORT gzsetparams (gzFile file, int level, int strategy);

ZEXTERN int ZEXPORT gzread (gzFile file, voidp buf, unsigned len);

ZEXTERN int ZEXPORT gzwrite (gzFile file,
                                voidpc buf, unsigned len);

ZEXTERN int ZEXPORTVA gzprintf Z_ARG((gzFile file, const char *format, ...));

ZEXTERN int ZEXPORT gzputs (gzFile file, const char *s);

ZEXTERN char * ZEXPORT gzgets (gzFile file, char *buf, int len);

ZEXTERN int ZEXPORT gzputc (gzFile file, int c);

ZEXTERN int ZEXPORT gzgetc (gzFile file);

ZEXTERN int ZEXPORT gzungetc (int c, gzFile file);

ZEXTERN int ZEXPORT gzflush (gzFile file, int flush);

ZEXTERN int ZEXPORT    gzrewind (gzFile file);

ZEXTERN int ZEXPORT gzeof (gzFile file);

ZEXTERN int ZEXPORT gzdirect (gzFile file);

ZEXTERN int ZEXPORT    gzclose (gzFile file);

ZEXTERN int ZEXPORT gzclose_r (gzFile file);
ZEXTERN int ZEXPORT gzclose_w (gzFile file);

ZEXTERN const char * ZEXPORT gzerror (gzFile file, int *errnum);

ZEXTERN void ZEXPORT gzclearerr (gzFile file);

ZEXTERN uLong ZEXPORT adler32 (uLong adler, const Bytef *buf, uInt len);

ZEXTERN uLong ZEXPORT crc32   (uLong crc, const Bytef *buf, uInt len);

ZEXTERN int ZEXPORT deflateInit_ (z_streamp strm, int level,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateInit_ (z_streamp strm,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT deflateInit2_ (z_streamp strm, int  level, int  method,
                                      int windowBits, int memLevel,
                                      int strategy, const char *version,
                                      int stream_size);
ZEXTERN int ZEXPORT inflateInit2_ (z_streamp strm, int  windowBits,
                                      const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateBackInit_ (z_streamp strm, int windowBits,
                                         unsigned char FAR *window,
                                         const char *version,
                                         int stream_size);
#define deflateInit(strm, level) deflateInit_((strm), (level), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit(strm) inflateInit_((strm), ZLIB_VERSION, (int)sizeof(z_stream))
#define deflateInit2(strm, level, method, windowBits, memLevel, strategy) deflateInit2_((strm),(level),(method),(windowBits),(memLevel), (strategy), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit2(strm, windowBits) inflateInit2_((strm), (windowBits), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateBackInit(strm, windowBits, window) inflateBackInit_((strm), (windowBits), (window), ZLIB_VERSION, (int)sizeof(z_stream))

struct gzFile_s {
    unsigned have;
    unsigned char *next;
    z_off64_t pos;
};
ZEXTERN int ZEXPORT gzgetc_ (gzFile file);
#ifdef Z_PREFIX_SET
#  undef z_gzgetc
#  define z_gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#else
#  define gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#endif

#ifdef Z_LARGE64
   ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
   ZEXTERN z_off64_t ZEXPORT gzseek64 (gzFile, z_off64_t, int);
   ZEXTERN z_off64_t ZEXPORT gztell64 (gzFile);
   ZEXTERN z_off64_t ZEXPORT gzoffset64 (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off64_t);
   ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off64_t);
#endif

#if !defined(ZLIB_INTERNAL) && defined(Z_WANT64)
#  ifdef Z_PREFIX_SET
#    define z_gzopen z_gzopen64
#    define z_gzseek z_gzseek64
#    define z_gztell z_gztell64
#    define z_gzoffset z_gzoffset64
#    define z_adler32_combine z_adler32_combine64
#    define z_crc32_combine z_crc32_combine64
#  else
#    define gzopen gzopen64
#    define gzseek gzseek64
#    define gztell gztell64
#    define gzoffset gzoffset64
#    define adler32_combine adler32_combine64
#    define crc32_combine crc32_combine64
#  endif
#  ifndef Z_LARGE64
     ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
     ZEXTERN z_off_t ZEXPORT gzseek64 (gzFile, z_off_t, int);
     ZEXTERN z_off_t ZEXPORT gztell64 (gzFile);
     ZEXTERN z_off_t ZEXPORT gzoffset64 (gzFile);
     ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
     ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#  endif
#else
   ZEXTERN gzFile ZEXPORT gzopen (const char *, const char *);
   ZEXTERN z_off_t ZEXPORT gzseek (gzFile, z_off_t, int);
   ZEXTERN z_off_t ZEXPORT gztell (gzFile);
   ZEXTERN z_off_t ZEXPORT gzoffset (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine (uLong, uLong, z_off_t);
   ZEXTERN uLong ZEXPORT crc32_combine (uLong, uLong, z_off_t);
#endif

#if !defined(ZUTIL_H) && !defined(NO_DUMMY_DECL)
    struct internal_state {int dummy;};
#endif

ZEXTERN const char   * ZEXPORT zError           (int);
ZEXTERN int            ZEXPORT inflateSyncPoint (z_streamp);
ZEXTERN const z_crc_t FAR * ZEXPORT get_crc_table    (void);
ZEXTERN int            ZEXPORT inflateUndermine (z_streamp, int);
ZEXTERN int            ZEXPORT inflateResetKeep (z_streamp);
ZEXTERN int            ZEXPORT deflateResetKeep (z_streamp);
#if defined(_WIN32) && !defined(Z_SOLO)
ZEXTERN gzFile         ZEXPORT gzopen_w (const wchar_t *path,
                                            const char *mode);
#endif

#ifdef __cplusplus
}
#endif

#endif

#if defined(STDC) && !defined(Z_SOLO)
#  if !(defined(_WIN32_WCE) && defined(_MSC_VER))
#  endif
#endif

#ifndef local
#  define local static
#endif

typedef unsigned char  uch;
typedef uch FAR uchf;
typedef unsigned short ush;
typedef ush FAR ushf;
typedef unsigned long  ulg;

extern const char * const z_errmsg[10];

#define ERR_MSG(err) z_errmsg[Z_NEED_DICT-(err)]

#define ERR_RETURN(strm,err) return (strm->msg = (char*)ERR_MSG(err), (err))

#ifndef DEF_WBITS
#  define DEF_WBITS MAX_WBITS
#endif

#if MAX_MEM_LEVEL >= 8
#  define DEF_MEM_LEVEL 8
#else
#  define DEF_MEM_LEVEL  MAX_MEM_LEVEL
#endif

#define STORED_BLOCK 0
#define STATIC_TREES 1
#define DYN_TREES    2

#define MIN_MATCH  3
#define MAX_MATCH  258

#define PRESET_DICT 0x20

#if defined(MSDOS) || (defined(WINDOWS) && !defined(WIN32))
#  define OS_CODE  0x00
#    if defined(__TURBOC__) || defined(__BORLANDC__)
#      if (__STDC__ == 1) && (defined(__LARGE__) || defined(__COMPACT__))

         void _Cdecl farfree( void *block );
         void *_Cdecl farmalloc( unsigned long nbytes );
#      else
#      endif
#    else
#    endif
#endif

#ifdef AMIGA
#  define OS_CODE  0x01
#endif

#if defined(VAXC) || defined(VMS)
#  define OS_CODE  0x02
#  define F_OPEN(name, mode) fopen((name), (mode), "mbc=60", "ctx=stm", "rfm=fix", "mrs=512")
#endif

#if defined(ATARI) || defined(atarist)
#  define OS_CODE  0x05
#endif

#ifdef OS2
#  define OS_CODE  0x06
#  if defined(M_I86) && !defined(Z_SOLO)
#  endif
#endif

#if defined(MACOS) || defined(TARGET_OS_MAC)
#  define OS_CODE  0x07
#    if defined(__MWERKS__) && __dest_os != __be_os && __dest_os != __win32_os
#    else
#      ifndef fdopen
#        define fdopen(fd,mode) NULL
#      endif
#    endif
#endif

#ifdef TOPS20
#  define OS_CODE  0x0a
#endif

#ifdef WIN32
#  ifndef __CYGWIN__
#    define OS_CODE  0x0b
#  endif
#endif

#ifdef __50SERIES
#  define OS_CODE  0x0f
#endif

#if defined(_BEOS_) || defined(RISCOS)
#  define fdopen(fd,mode) NULL
#endif

#if (defined(_MSC_VER) && (_MSC_VER > 600)) && !defined __INTERIX
#  if defined(_WIN32_WCE)
#    define fdopen(fd,mode) NULL
#    ifndef _PTRDIFF_T_DEFINED
       typedef int ptrdiff_t;
#      define _PTRDIFF_T_DEFINED
#    endif
#  else
#    define fdopen(fd,type)  _fdopen(fd,type)
#  endif
#endif

#if defined(__BORLANDC__) && !defined(MSDOS)
#endif

#if !defined(_WIN32) && (!defined(_LARGEFILE64_SOURCE) || _LFS64_LARGEFILE-0 == 0)
    ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
    ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#endif

#ifndef OS_CODE
#  define OS_CODE  0x03
#endif

#ifndef F_OPEN
#  define F_OPEN(name, mode) fopen((name), (mode))
#endif

#if defined(pyr) || defined(Z_SOLO)
#  define NO_MEMCPY
#endif
#if defined(SMALL_MEDIUM) && !defined(_MSC_VER) && !defined(__SC__)

#  define NO_MEMCPY
#endif
#if defined(STDC) && !defined(HAVE_MEMCPY) && !defined(NO_MEMCPY)
#  define HAVE_MEMCPY
#endif
#ifdef HAVE_MEMCPY
#  ifdef SMALL_MEDIUM
#    define zmemcpy _fmemcpy
#    define zmemcmp _fmemcmp
#    define zmemzero(dest, len) _fmemset(dest, 0, len)
#  else
#    define zmemcpy memcpy
#    define zmemcmp memcmp
#    define zmemzero(dest, len) memset(dest, 0, len)
#  endif
#else
   void ZLIB_INTERNAL zmemcpy (Bytef* dest, const Bytef* source, uInt len);
   int ZLIB_INTERNAL zmemcmp (const Bytef* s1, const Bytef* s2, uInt len);
   void ZLIB_INTERNAL zmemzero (Bytef* dest, uInt len);
#endif

#  define Assert(cond,msg)
#  define Trace(x)
#  define Tracev(x)
#  define Tracevv(x)
#  define Tracec(c,x)
#  define Tracecv(c,x)

   voidpf ZLIB_INTERNAL zcalloc (voidpf opaque, unsigned items,
                                    unsigned size);
   void ZLIB_INTERNAL zcfree  (voidpf opaque, voidpf ptr);

#define ZALLOC(strm, items, size) (*((strm)->zalloc))((strm)->opaque, (items), (size))
#define ZFREE(strm, addr)  (*((strm)->zfree))((strm)->opaque, (voidpf)(addr))
#define TRY_FREE(s, p) {if (p) ZFREE(s, p);}

#define ZSWAP32(q) ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

#endif

#  define GZIP

#define LENGTH_CODES 29

#define LITERALS  256

#define L_CODES (LITERALS+1+LENGTH_CODES)

#define D_CODES   30

#define BL_CODES  19

#define HEAP_SIZE (2*L_CODES+1)

#define MAX_BITS 15

#define Buf_size 16

#define INIT_STATE    42
#define EXTRA_STATE   69
#define NAME_STATE    73
#define COMMENT_STATE 91
#define HCRC_STATE   103
#define BUSY_STATE   113
#define FINISH_STATE 666

typedef struct ct_data_s {
    union {
        ush  freq;
        ush  code;
    } fc;
    union {
        ush  dad;
        ush  len;
    } dl;
} FAR ct_data;

#define Freq fc.freq
#define Code fc.code
#define Dad  dl.dad
#define Len  dl.len

typedef struct static_tree_desc_s  static_tree_desc;

typedef struct tree_desc_s {
    ct_data *dyn_tree;
    int     max_code;
    static_tree_desc *stat_desc;
} FAR tree_desc;

typedef ush Pos;
typedef Pos FAR Posf;
typedef unsigned IPos;

typedef struct internal_state {
    z_streamp strm;
    int   status;
    Bytef *pending_buf;
    ulg   pending_buf_size;
    Bytef *pending_out;
    uInt   pending;
    int   wrap;
    gz_headerp  gzhead;
    uInt   gzindex;
    Byte  method;
    int   last_flush;

    uInt  w_size;
    uInt  w_bits;
    uInt  w_mask;

    Bytef *window;

    ulg window_size;

    Posf *prev;

    Posf *head;

    uInt  ins_h;
    uInt  hash_size;
    uInt  hash_bits;
    uInt  hash_mask;

    uInt  hash_shift;

    long block_start;

    uInt match_length;
    IPos prev_match;
    int match_available;
    uInt strstart;
    uInt match_start;
    uInt lookahead;

    uInt prev_length;

    uInt max_chain_length;

    uInt max_lazy_match;

#   define max_insert_length  max_lazy_match

    int level;
    int strategy;

    uInt good_match;

    int nice_match;

    struct ct_data_s dyn_ltree[HEAP_SIZE];
    struct ct_data_s dyn_dtree[2*D_CODES+1];
    struct ct_data_s bl_tree[2*BL_CODES+1];

    struct tree_desc_s l_desc;
    struct tree_desc_s d_desc;
    struct tree_desc_s bl_desc;

    ush bl_count[MAX_BITS+1];

    int heap[2*L_CODES+1];
    int heap_len;
    int heap_max;

    uch depth[2*L_CODES+1];

    uchf *l_buf;

    uInt  lit_bufsize;

    uInt last_lit;

    ushf *d_buf;

    ulg opt_len;
    ulg static_len;
    uInt matches;
    uInt insert;

    ush bi_buf;

    int bi_valid;

    ulg high_water;

} FAR deflate_state;

#define put_byte(s, c) {s->pending_buf[s->pending++] = (c);}

#define MIN_LOOKAHEAD (MAX_MATCH+MIN_MATCH+1)

#define MAX_DIST(s)  ((s)->w_size-MIN_LOOKAHEAD)

#define WIN_INIT MAX_MATCH

void ZLIB_INTERNAL _tr_init (deflate_state *s);
int ZLIB_INTERNAL _tr_tally (deflate_state *s, unsigned dist, unsigned lc);
void ZLIB_INTERNAL _tr_flush_block (deflate_state *s, charf *buf,
                        ulg stored_len, int last);
void ZLIB_INTERNAL _tr_flush_bits (deflate_state *s);
void ZLIB_INTERNAL _tr_align (deflate_state *s);
void ZLIB_INTERNAL tr_stored_block (deflate_state *s, charf *buf,
                        ulg stored_len, int last);

#define d_code(dist) ((dist) < 256 ? dist_code[dist] : dist_code[256+((dist)>>7)])

#if defined(GEN_TREES_H) || !defined(STDC)
  extern uch ZLIB_INTERNAL length_code[];
  extern uch ZLIB_INTERNAL dist_code[];
#else
  extern const uch ZLIB_INTERNAL length_code[];
  extern const uch ZLIB_INTERNAL dist_code[];
#endif

# define _tr_tally_lit(s, c, flush) { uch cc = (c); s->d_buf[s->last_lit] = 0; s->l_buf[s->last_lit++] = cc; s->dyn_ltree[cc].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }
# define _tr_tally_dist(s, distance, length, flush) { uch len = (length); ush dist = (distance); s->d_buf[s->last_lit] = dist; s->l_buf[s->last_lit++] = len; dist--; s->dyn_ltree[length_code[len]+LITERALS+1].Freq++; s->dyn_dtree[d_code(dist)].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }

#endif

#define MAX_BL_BITS 7

#define END_BLOCK 256

#define REP_3_6      16

#define REPZ_3_10    17

#define REPZ_11_138  18

extern const int extra_lbits[LENGTH_CODES];

extern const int extra_dbits[D_CODES];

local const int extra_blbits[BL_CODES]
   = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,3,7};

extern const uch bl_order[BL_CODES];

#define DIST_CODE_LEN  512

#if defined(GEN_TREES_H) || !defined(STDC)

extern ct_data static_ltree_2[L_CODES+2];

extern ct_data static_dtree[D_CODES];

extern uch dist_code[DIST_CODE_LEN];

extern uch length_code[MAX_MATCH-MIN_MATCH+1];

extern int base_length[LENGTH_CODES];

extern int base_dist[D_CODES];

#else

extern const ct_data static_ltree_2[L_CODES+2];

extern const ct_data static_dtree[D_CODES];

extern const uch ZLIB_INTERNAL dist_code[DIST_CODE_LEN];

extern const uch ZLIB_INTERNAL length_code[MAX_MATCH-MIN_MATCH+1];

extern const int base_length[LENGTH_CODES];

extern const int base_dist[D_CODES];

#endif

struct static_tree_desc_s {
    const ct_data *static_tree;
    const intf *extra_bits;
    int     extra_base;
    int     elems;
    int     max_length;
};

extern static_tree_desc  static_l_desc;

extern static_tree_desc  static_d_desc;

extern static_tree_desc  static_bl_desc;

local void tr_static_init (void);
void init_block_2     (deflate_state *s);
void pqdownheap_2     (deflate_state *s, ct_data *tree, int k);
void gen_bitlen_2     (deflate_state *s, tree_desc *desc);
local void gen_codes      (ct_data *tree, int max_code, ushf *bl_count);
void build_tree_2     (deflate_state *s, tree_desc *desc);
void scan_tree_2      (deflate_state *s, ct_data *tree, int max_code);
void send_tree_internal_state_ct_data_s_int      (deflate_state *s, ct_data *tree, int max_code);
int  build_bl_tree_2  (deflate_state *s);
void send_all_trees_internal_state_int_int_int (deflate_state *s, int lcodes, int dcodes,
                              int blcodes);
void compress_block_2 (deflate_state *s, ct_data *ltree,
                              ct_data *dtree);
int  detect_data_type_2 (deflate_state *s);
local unsigned bi_reverse (unsigned value, int length);
local void bi_windup      (deflate_state *s);
void bi_flush_2       (deflate_state *s);
void copy_block     (deflate_state *s, charf *buf, unsigned len,
                              int header);

#  define send_code(s, c, tree) send_bits(s, tree[c].Code, tree[c].Len)

#define put_short(s, w) { put_byte(s, (uch)((w) & 0xff)); put_byte(s, (uch)((ush)(w) >> 8)); }

#define send_bits(s, value, length) { int len = length; if (s->bi_valid > (int)Buf_size - len) { int val = value; s->bi_buf |= (ush)val << s->bi_valid; put_short(s, s->bi_buf); s->bi_buf = (ush)val >> (Buf_size - s->bi_valid); s->bi_valid += len - Buf_size; } else { s->bi_buf |= (ush)(value) << s->bi_valid; s->bi_valid += len; } }

local void tr_static_init(void)
{
#if defined(GEN_TREES_H) || !defined(STDC)
    static int static_init_done = 0;
    int n;
    int bits;
    int length;
    int code;
    int dist;
    ush bl_count[MAX_BITS+1];

    if (static_init_done) return;

#ifdef NO_INIT_GLOBAL_POINTERS
extern static_l_desc.static_tree;
extern static_l_desc.extra_bits;
extern static_d_desc.static_tree;
extern static_d_desc.extra_bits;
extern static_bl_desc.extra_bits;
#endif

    length = 0;
    for (code = 0; code < LENGTH_CODES-1; code++) {
extern base_length[code];
        for (n = 0; n < (1<<extra_lbits[code]); n++) {
            length_code[length++] = (uch)code;
        }
    }
    Assert (length == 256, "tr_static_init: length != 256");

    length_code[length-1] = (uch)code;

    dist = 0;
    for (code = 0 ; code < 16; code++) {
extern base_dist[code];
        for (n = 0; n < (1<<extra_dbits[code]); n++) {
            dist_code[dist++] = (uch)code;
        }
    }
    Assert (dist == 256, "tr_static_init: dist != 256");
    dist >>= 7;
    for ( ; code < D_CODES; code++) {
extern base_dist[code];
        for (n = 0; n < (1<<(extra_dbits[code]-7)); n++) {
            dist_code[256 + dist++] = (uch)code;
        }
    }
    Assert (dist == 256, "tr_static_init: 256+dist != 512");

    for (bits = 0; bits <= MAX_BITS; bits++) bl_count[bits] = 0;
    n = 0;
    while (n <= 143) static_ltree_2[n++].Len = 8, bl_count[8]++;
    while (n <= 255) static_ltree_2[n++].Len = 9, bl_count[9]++;
    while (n <= 279) static_ltree_2[n++].Len = 7, bl_count[7]++;
    while (n <= 287) static_ltree_2[n++].Len = 8, bl_count[8]++;

    gen_codes((ct_data *)static_ltree_2, L_CODES+1, bl_count);

    for (n = 0; n < D_CODES; n++) {
extern static_dtree[n].Len;
        static_dtree[n].Code = bi_reverse((unsigned)n, 5);
    }
    static_init_done = 1;

#endif
}

#define SMALLEST 1

#define pqremove(s, tree, top) { top = s->heap[SMALLEST]; s->heap[SMALLEST] = s->heap[s->heap_len--]; pqdownheap_2(s, tree, SMALLEST); }

#define smaller(tree, n, m, depth) (tree[n].Freq < tree[m].Freq || (tree[n].Freq == tree[m].Freq && depth[n] <= depth[m]))

local void gen_codes(ct_data *tree, int max_code, ushf *bl_count)
{
    ush next_code[MAX_BITS+1];
    ush code = 0;
    int bits;
    int n;

    for (bits = 1; bits <= MAX_BITS; bits++) {
        next_code[bits] = code = (code + bl_count[bits-1]) << 1;
    }

    Assert (code + bl_count[MAX_BITS]-1 == (1<<MAX_BITS)-1,
            "inconsistent bit counts");
    Tracev((stderr,"\ngen_codes: max_code %d ", max_code));

    for (n = 0;  n <= max_code; n++) {
        int len = tree[n].Len;
        if (len == 0) continue;

        tree[n].Code = bi_reverse(next_code[len]++, len);

        Tracecv(tree != static_ltree_2, (stderr,"\nn %3d %c l %2d c %4x (%x) ",
             n, (isgraph(n) ? n : ' '), len, tree[n].Code, next_code[len]-1));
    }
}

local unsigned bi_reverse(unsigned code, int len)
{
    register unsigned res = 0;
    do {
        res |= code & 1;
        code >>= 1, res <<= 1;
    } while (--len > 0);
    return res >> 1;
}

local void bi_windup(deflate_state *s)
{
    if (s->bi_valid > 8) {
        put_short(s, s->bi_buf);
    } else if (s->bi_valid > 0) {
        put_byte(s, (Byte)s->bi_buf);
    }
    s->bi_buf = 0;
    s->bi_valid = 0;
}

void copy_block(deflate_state *s, charf *buf, unsigned len, int header)

{
    bi_windup(s);

    if (header) {
        put_short(s, (ush)len);
        put_short(s, (ush)~len);
    }
    while (len--) {
        put_byte(s, *buf++);
    }
}
}   // namespace ns_copy_block
#pragma pop_macro("Assert")
#pragma pop_macro("BL_CODES")
#pragma pop_macro("BUSY_STATE")
#pragma pop_macro("Buf_size")
#pragma pop_macro("Bytef")
#pragma pop_macro("COMMENT_STATE")
#pragma pop_macro("Code")
#pragma pop_macro("DEFLATE_H")
#pragma pop_macro("DEF_MEM_LEVEL")
#pragma pop_macro("DEF_WBITS")
#pragma pop_macro("DIST_CODE_LEN")
#pragma pop_macro("DYN_TREES")
#pragma pop_macro("D_CODES")
#pragma pop_macro("Dad")
#pragma pop_macro("END_BLOCK")
#pragma pop_macro("ERR_MSG")
#pragma pop_macro("ERR_RETURN")
#pragma pop_macro("EXTRA_STATE")
#pragma pop_macro("FAR")
#pragma pop_macro("FINISH_STATE")
#pragma pop_macro("F_OPEN")
#pragma pop_macro("Freq")
#pragma pop_macro("GZIP")
#pragma pop_macro("HAVE_MEMCPY")
#pragma pop_macro("HCRC_STATE")
#pragma pop_macro("HEAP_SIZE")
#pragma pop_macro("INIT_STATE")
#pragma pop_macro("LENGTH_CODES")
#pragma pop_macro("LITERALS")
#pragma pop_macro("L_CODES")
#pragma pop_macro("Len")
#pragma pop_macro("MAXSEG_64K")
#pragma pop_macro("MAX_BITS")
#pragma pop_macro("MAX_BL_BITS")
#pragma pop_macro("MAX_DIST")
#pragma pop_macro("MAX_MATCH")
#pragma pop_macro("MAX_MEM_LEVEL")
#pragma pop_macro("MAX_WBITS")
#pragma pop_macro("MIN_LOOKAHEAD")
#pragma pop_macro("MIN_MATCH")
#pragma pop_macro("MSDOS")
#pragma pop_macro("NAME_STATE")
#pragma pop_macro("NO_DUMMY_DECL")
#pragma pop_macro("NO_MEMCPY")
#pragma pop_macro("OS2")
#pragma pop_macro("OS_CODE")
#pragma pop_macro("PRESET_DICT")
#pragma pop_macro("REPZ_11_138")
#pragma pop_macro("REPZ_3_10")
#pragma pop_macro("REP_3_6")
#pragma pop_macro("SEEK_CUR")
#pragma pop_macro("SEEK_END")
#pragma pop_macro("SEEK_SET")
#pragma pop_macro("SMALLEST")
#pragma pop_macro("SMALL_MEDIUM")
#pragma pop_macro("STATIC_TREES")
#pragma pop_macro("STDC")
#pragma pop_macro("STDC99")
#pragma pop_macro("STORED_BLOCK")
#pragma pop_macro("SYS16BIT")
#pragma pop_macro("TRY_FREE")
#pragma pop_macro("Trace")
#pragma pop_macro("Tracec")
#pragma pop_macro("Tracecv")
#pragma pop_macro("Tracev")
#pragma pop_macro("Tracevv")
#pragma pop_macro("UNALIGNED_OK")
#pragma pop_macro("WIN32")
#pragma pop_macro("WINDOWS")
#pragma pop_macro("WIN_INIT")
#pragma pop_macro("ZALLOC")
#pragma pop_macro("ZCONF_H")
#pragma pop_macro("ZEXPORT")
#pragma pop_macro("ZEXPORTVA")
#pragma pop_macro("ZEXTERN")
#pragma pop_macro("ZFREE")
#pragma pop_macro("ZLIB_H")
#pragma pop_macro("ZLIB_INTERNAL")
#pragma pop_macro("ZLIB_VERNUM")
#pragma pop_macro("ZLIB_VERSION")
#pragma pop_macro("ZLIB_VER_MAJOR")
#pragma pop_macro("ZLIB_VER_MINOR")
#pragma pop_macro("ZLIB_VER_REVISION")
#pragma pop_macro("ZLIB_VER_SUBREVISION")
#pragma pop_macro("ZSWAP32")
#pragma pop_macro("ZUTIL_H")
#pragma pop_macro("Z_ARG")
#pragma pop_macro("Z_ASCII")
#pragma pop_macro("Z_BEST_COMPRESSION")
#pragma pop_macro("Z_BEST_SPEED")
#pragma pop_macro("Z_BINARY")
#pragma pop_macro("Z_BLOCK")
#pragma pop_macro("Z_BUF_ERROR")
#pragma pop_macro("Z_DATA_ERROR")
#pragma pop_macro("Z_DEFAULT_COMPRESSION")
#pragma pop_macro("Z_DEFAULT_STRATEGY")
#pragma pop_macro("Z_DEFLATED")
#pragma pop_macro("Z_ERRNO")
#pragma pop_macro("Z_FILTERED")
#pragma pop_macro("Z_FINISH")
#pragma pop_macro("Z_FIXED")
#pragma pop_macro("Z_FULL_FLUSH")
#pragma pop_macro("Z_HAVE_STDARG_H")
#pragma pop_macro("Z_HAVE_UNISTD_H")
#pragma pop_macro("Z_HUFFMAN_ONLY")
#pragma pop_macro("Z_LARGE64")
#pragma pop_macro("Z_LFS64")
#pragma pop_macro("Z_MEM_ERROR")
#pragma pop_macro("Z_NEED_DICT")
#pragma pop_macro("Z_NO_COMPRESSION")
#pragma pop_macro("Z_NO_FLUSH")
#pragma pop_macro("Z_NULL")
#pragma pop_macro("Z_OK")
#pragma pop_macro("Z_PARTIAL_FLUSH")
#pragma pop_macro("Z_RLE")
#pragma pop_macro("Z_STREAM_END")
#pragma pop_macro("Z_STREAM_ERROR")
#pragma pop_macro("Z_SYNC_FLUSH")
#pragma pop_macro("Z_TEXT")
#pragma pop_macro("Z_TREES")
#pragma pop_macro("Z_U4")
#pragma pop_macro("Z_UNKNOWN")
#pragma pop_macro("Z_VERSION_ERROR")
#pragma pop_macro("Z_WANT64")
#pragma pop_macro("_PTRDIFF_T_DEFINED")
#pragma pop_macro("_tr_tally_dist")
#pragma pop_macro("_tr_tally_lit")
#pragma pop_macro("adler32_combine")
#pragma pop_macro("const")
#pragma pop_macro("crc32_combine")
#pragma pop_macro("d_code")
#pragma pop_macro("deflateInit")
#pragma pop_macro("deflateInit2")
#pragma pop_macro("fdopen")
#pragma pop_macro("gzgetc")
#pragma pop_macro("gzoffset")
#pragma pop_macro("gzopen")
#pragma pop_macro("gzseek")
#pragma pop_macro("gztell")
#pragma pop_macro("inflateBackInit")
#pragma pop_macro("inflateInit")
#pragma pop_macro("inflateInit2")
#pragma pop_macro("local")
#pragma pop_macro("max_insert_length")
#pragma pop_macro("pqremove")
#pragma pop_macro("put_byte")
#pragma pop_macro("put_short")
#pragma pop_macro("send_bits")
#pragma pop_macro("send_code")
#pragma pop_macro("smaller")
#pragma pop_macro("z_adler32_combine")
#pragma pop_macro("z_const")
#pragma pop_macro("z_crc32_combine")
#pragma pop_macro("z_gzgetc")
#pragma pop_macro("z_gzoffset")
#pragma pop_macro("z_gzopen")
#pragma pop_macro("z_gzseek")
#pragma pop_macro("z_gztell")
#pragma pop_macro("z_off64_t")
#pragma pop_macro("z_off_t")
#pragma pop_macro("zlib_version")
#pragma pop_macro("zmemcmp")
#pragma pop_macro("zmemcpy")
#pragma pop_macro("zmemzero")

// @f4 0x141b6ad90
#pragma push_macro("Assert")
#pragma push_macro("BL_CODES")
#pragma push_macro("BUSY_STATE")
#pragma push_macro("Buf_size")
#pragma push_macro("Bytef")
#pragma push_macro("COMMENT_STATE")
#pragma push_macro("Code")
#pragma push_macro("DEFLATE_H")
#pragma push_macro("DEF_MEM_LEVEL")
#pragma push_macro("DEF_WBITS")
#pragma push_macro("DIST_CODE_LEN")
#pragma push_macro("DYN_TREES")
#pragma push_macro("D_CODES")
#pragma push_macro("Dad")
#pragma push_macro("END_BLOCK")
#pragma push_macro("ERR_MSG")
#pragma push_macro("ERR_RETURN")
#pragma push_macro("EXTRA_STATE")
#pragma push_macro("FAR")
#pragma push_macro("FINISH_STATE")
#pragma push_macro("F_OPEN")
#pragma push_macro("Freq")
#pragma push_macro("GZIP")
#pragma push_macro("HAVE_MEMCPY")
#pragma push_macro("HCRC_STATE")
#pragma push_macro("HEAP_SIZE")
#pragma push_macro("INIT_STATE")
#pragma push_macro("LENGTH_CODES")
#pragma push_macro("LITERALS")
#pragma push_macro("L_CODES")
#pragma push_macro("Len")
#pragma push_macro("MAXSEG_64K")
#pragma push_macro("MAX_BITS")
#pragma push_macro("MAX_BL_BITS")
#pragma push_macro("MAX_DIST")
#pragma push_macro("MAX_MATCH")
#pragma push_macro("MAX_MEM_LEVEL")
#pragma push_macro("MAX_WBITS")
#pragma push_macro("MIN_LOOKAHEAD")
#pragma push_macro("MIN_MATCH")
#pragma push_macro("MSDOS")
#pragma push_macro("NAME_STATE")
#pragma push_macro("NO_DUMMY_DECL")
#pragma push_macro("NO_MEMCPY")
#pragma push_macro("OS2")
#pragma push_macro("OS_CODE")
#pragma push_macro("PRESET_DICT")
#pragma push_macro("REPZ_11_138")
#pragma push_macro("REPZ_3_10")
#pragma push_macro("REP_3_6")
#pragma push_macro("SEEK_CUR")
#pragma push_macro("SEEK_END")
#pragma push_macro("SEEK_SET")
#pragma push_macro("SMALLEST")
#pragma push_macro("SMALL_MEDIUM")
#pragma push_macro("STATIC_TREES")
#pragma push_macro("STDC")
#pragma push_macro("STDC99")
#pragma push_macro("STORED_BLOCK")
#pragma push_macro("SYS16BIT")
#pragma push_macro("TRY_FREE")
#pragma push_macro("Trace")
#pragma push_macro("Tracec")
#pragma push_macro("Tracecv")
#pragma push_macro("Tracev")
#pragma push_macro("Tracevv")
#pragma push_macro("UNALIGNED_OK")
#pragma push_macro("WIN32")
#pragma push_macro("WINDOWS")
#pragma push_macro("WIN_INIT")
#pragma push_macro("ZALLOC")
#pragma push_macro("ZCONF_H")
#pragma push_macro("ZEXPORT")
#pragma push_macro("ZEXPORTVA")
#pragma push_macro("ZEXTERN")
#pragma push_macro("ZFREE")
#pragma push_macro("ZLIB_H")
#pragma push_macro("ZLIB_INTERNAL")
#pragma push_macro("ZLIB_VERNUM")
#pragma push_macro("ZLIB_VERSION")
#pragma push_macro("ZLIB_VER_MAJOR")
#pragma push_macro("ZLIB_VER_MINOR")
#pragma push_macro("ZLIB_VER_REVISION")
#pragma push_macro("ZLIB_VER_SUBREVISION")
#pragma push_macro("ZSWAP32")
#pragma push_macro("ZUTIL_H")
#pragma push_macro("Z_ARG")
#pragma push_macro("Z_ASCII")
#pragma push_macro("Z_BEST_COMPRESSION")
#pragma push_macro("Z_BEST_SPEED")
#pragma push_macro("Z_BINARY")
#pragma push_macro("Z_BLOCK")
#pragma push_macro("Z_BUF_ERROR")
#pragma push_macro("Z_DATA_ERROR")
#pragma push_macro("Z_DEFAULT_COMPRESSION")
#pragma push_macro("Z_DEFAULT_STRATEGY")
#pragma push_macro("Z_DEFLATED")
#pragma push_macro("Z_ERRNO")
#pragma push_macro("Z_FILTERED")
#pragma push_macro("Z_FINISH")
#pragma push_macro("Z_FIXED")
#pragma push_macro("Z_FULL_FLUSH")
#pragma push_macro("Z_HAVE_STDARG_H")
#pragma push_macro("Z_HAVE_UNISTD_H")
#pragma push_macro("Z_HUFFMAN_ONLY")
#pragma push_macro("Z_LARGE64")
#pragma push_macro("Z_LFS64")
#pragma push_macro("Z_MEM_ERROR")
#pragma push_macro("Z_NEED_DICT")
#pragma push_macro("Z_NO_COMPRESSION")
#pragma push_macro("Z_NO_FLUSH")
#pragma push_macro("Z_NULL")
#pragma push_macro("Z_OK")
#pragma push_macro("Z_PARTIAL_FLUSH")
#pragma push_macro("Z_RLE")
#pragma push_macro("Z_STREAM_END")
#pragma push_macro("Z_STREAM_ERROR")
#pragma push_macro("Z_SYNC_FLUSH")
#pragma push_macro("Z_TEXT")
#pragma push_macro("Z_TREES")
#pragma push_macro("Z_U4")
#pragma push_macro("Z_UNKNOWN")
#pragma push_macro("Z_VERSION_ERROR")
#pragma push_macro("Z_WANT64")
#pragma push_macro("_PTRDIFF_T_DEFINED")
#pragma push_macro("_tr_tally_dist")
#pragma push_macro("_tr_tally_lit")
#pragma push_macro("adler32_combine")
#pragma push_macro("const")
#pragma push_macro("crc32_combine")
#pragma push_macro("d_code")
#pragma push_macro("deflateInit")
#pragma push_macro("deflateInit2")
#pragma push_macro("fdopen")
#pragma push_macro("gzgetc")
#pragma push_macro("gzoffset")
#pragma push_macro("gzopen")
#pragma push_macro("gzseek")
#pragma push_macro("gztell")
#pragma push_macro("inflateBackInit")
#pragma push_macro("inflateInit")
#pragma push_macro("inflateInit2")
#pragma push_macro("local")
#pragma push_macro("max_insert_length")
#pragma push_macro("pqremove")
#pragma push_macro("put_byte")
#pragma push_macro("put_short")
#pragma push_macro("send_bits")
#pragma push_macro("send_code")
#pragma push_macro("smaller")
#pragma push_macro("z_adler32_combine")
#pragma push_macro("z_const")
#pragma push_macro("z_crc32_combine")
#pragma push_macro("z_gzgetc")
#pragma push_macro("z_gzoffset")
#pragma push_macro("z_gzopen")
#pragma push_macro("z_gzseek")
#pragma push_macro("z_gztell")
#pragma push_macro("z_off64_t")
#pragma push_macro("z_off_t")
#pragma push_macro("zlib_version")
#pragma push_macro("zmemcmp")
#pragma push_macro("zmemcpy")
#pragma push_macro("zmemzero")
namespace ns_detect_data_type {
// detect_data_type  // src: zlib 1.2.7 trees.c (version string "1.2.7" in the executable)


#ifndef DEFLATE_H
#define DEFLATE_H

#ifndef ZUTIL_H
#define ZUTIL_H

#ifdef HAVE_HIDDEN
#  define ZLIB_INTERNAL __attribute__((visibility ("hidden")))
#else
#  define ZLIB_INTERNAL
#endif

#ifndef ZLIB_H
#define ZLIB_H

#ifndef ZCONF_H
#define ZCONF_H

#if defined(__MSDOS__) && !defined(MSDOS)
#  define MSDOS
#endif
#if (defined(OS_2) || defined(__OS2__)) && !defined(OS2)
#  define OS2
#endif
#if defined(_WINDOWS) && !defined(WINDOWS)
#  define WINDOWS
#endif
#if defined(_WIN32) || defined(_WIN32_WCE) || defined(__WIN32__)
#  ifndef WIN32
#    define WIN32
#  endif
#endif
#if (defined(MSDOS) || defined(OS2) || defined(WINDOWS)) && !defined(WIN32)
#  if !defined(__GNUC__) && !defined(__FLAT__) && !defined(__386__)
#    ifndef SYS16BIT
#      define SYS16BIT
#    endif
#  endif
#endif

#ifdef SYS16BIT
#  define MAXSEG_64K
#endif
#ifdef MSDOS
#  define UNALIGNED_OK
#endif

#ifdef __STDC_VERSION__
#  ifndef STDC
#    define STDC
#  endif
#  if __STDC_VERSION__ >= 199901L
#    ifndef STDC99
#      define STDC99
#    endif
#  endif
#endif
#if !defined(STDC) && (defined(__STDC__) || defined(__cplusplus))
#  define STDC
#endif
#if !defined(STDC) && (defined(__GNUC__) || defined(__BORLANDC__))
#  define STDC
#endif
#if !defined(STDC) && (defined(MSDOS) || defined(WINDOWS) || defined(WIN32))
#  define STDC
#endif
#if !defined(STDC) && (defined(OS2) || defined(__HOS_AIX__))
#  define STDC
#endif

#if defined(__OS400__) && !defined(STDC)
#  define STDC
#endif

#ifndef STDC
#  ifndef const
#    define const
#  endif
#endif

#if defined(ZLIB_CONST) && !defined(z_const)
#  define z_const const
#else
#  define z_const
#endif

#if defined(__MWERKS__)||defined(applec)||defined(THINK_C)||defined(__SC__)
#  define NO_DUMMY_DECL
#endif

#ifndef MAX_MEM_LEVEL
#  ifdef MAXSEG_64K
#    define MAX_MEM_LEVEL 8
#  else
#    define MAX_MEM_LEVEL 9
#  endif
#endif

#ifndef MAX_WBITS
#  define MAX_WBITS   15
#endif

#ifndef OF
#  ifdef STDC

#  else

#  endif
#endif

#ifndef Z_ARG
#  if defined(STDC) || defined(Z_HAVE_STDARG_H)
#    define Z_ARG(args)  args
#  else
#    define Z_ARG(args)  ()
#  endif
#endif

#ifdef SYS16BIT
#  if defined(M_I86SM) || defined(M_I86MM)

#    define SMALL_MEDIUM
#    ifdef _MSC_VER
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#  if (defined(__SMALL__) || defined(__MEDIUM__))

#    define SMALL_MEDIUM
#    ifdef __BORLANDC__
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#endif

#if defined(WINDOWS) || defined(WIN32)

#  ifdef ZLIB_DLL
#    if defined(WIN32) && (!defined(__BORLANDC__) || (__BORLANDC__ >= 0x500))
#      ifdef ZLIB_INTERNAL
#        define ZEXTERN extern __declspec(dllexport)
#      else
#        define ZEXTERN extern __declspec(dllimport)
#      endif
#    endif
#  endif

#  ifdef ZLIB_WINAPI
#    ifdef FAR
#      undef FAR
#    endif

#    define ZEXPORT WINAPI
#    ifdef WIN32
#      define ZEXPORTVA WINAPIV
#    else
#      define ZEXPORTVA FAR CDECL
#    endif
#  endif
#endif

#if defined (__BEOS__)
#  ifdef ZLIB_DLL
#    ifdef ZLIB_INTERNAL
#      define ZEXPORT   __declspec(dllexport)
#      define ZEXPORTVA __declspec(dllexport)
#    else
#      define ZEXPORT   __declspec(dllimport)
#      define ZEXPORTVA __declspec(dllimport)
#    endif
#  endif
#endif

#ifndef ZEXTERN
#  define ZEXTERN extern
#endif
#ifndef ZEXPORT
#  define ZEXPORT
#endif
#ifndef ZEXPORTVA
#  define ZEXPORTVA
#endif

#ifndef FAR
#  define FAR
#endif

#if !defined(__MACTYPES__)
typedef unsigned char  Byte;
#endif
typedef unsigned int   uInt;
typedef unsigned long  uLong;

#ifdef SMALL_MEDIUM

#  define Bytef Byte FAR
#else
   typedef Byte  FAR Bytef;
#endif
typedef char  FAR charf;
typedef int   FAR intf;
typedef uInt  FAR uIntf;
typedef uLong FAR uLongf;

#ifdef STDC
   typedef void const *voidpc;
   typedef void FAR   *voidpf;
   typedef void       *voidp;
#else
   typedef Byte const *voidpc;
   typedef Byte FAR   *voidpf;
   typedef Byte       *voidp;
#endif

#if !defined(Z_U4) && !defined(Z_SOLO) && defined(STDC)
#  if (UINT_MAX == 0xffffffffUL)
#    define Z_U4 unsigned
#  else
#    if (ULONG_MAX == 0xffffffffUL)
#      define Z_U4 unsigned long
#    else
#      if (USHRT_MAX == 0xffffffffUL)
#        define Z_U4 unsigned short
#      endif
#    endif
#  endif
#endif

#ifdef Z_U4
   typedef Z_U4 z_crc_t;
#else
   typedef unsigned long z_crc_t;
#endif

#ifdef HAVE_UNISTD_H
#  define Z_HAVE_UNISTD_H
#endif

#ifdef HAVE_STDARG_H
#  define Z_HAVE_STDARG_H
#endif

#ifdef STDC
#endif

#ifdef _WIN32
#endif

#if defined(LARGEFILE64_SOURCE) && -_LARGEFILE64_SOURCE - -1 == 1
#  undef _LARGEFILE64_SOURCE
#endif

#if defined(__WATCOMC__) && !defined(Z_HAVE_UNISTD_H)
#  define Z_HAVE_UNISTD_H
#endif
#  if defined(Z_HAVE_UNISTD_H) || defined(LARGEFILE64_SOURCE)
#    ifdef VMS
#    endif
#    ifndef z_off_t
#      define z_off_t off_t
#    endif
#  endif

#if defined(_LFS64_LARGEFILE) && _LFS64_LARGEFILE-0
#  define Z_LFS64
#endif

#if defined(_LARGEFILE64_SOURCE) && defined(Z_LFS64)
#  define Z_LARGE64
#endif

#if defined(_FILE_OFFSET_BITS) && _FILE_OFFSET_BITS-0 == 64 && defined(Z_LFS64)
#  define Z_WANT64
#endif

#if !defined(SEEK_SET) && !defined(Z_SOLO)
#  define SEEK_SET        0
#  define SEEK_CUR        1
#  define SEEK_END        2
#endif

#ifndef z_off_t
#  define z_off_t long
#endif

#if !defined(_WIN32) && defined(Z_LARGE64)
#  define z_off64_t off64_t
#else
#  if defined(_WIN32) && !defined(__GNUC__) && !defined(Z_SOLO)
#    define z_off64_t __int64
#  else
#    define z_off64_t z_off_t
#  endif
#endif

#if defined(__MVS__)
#endif

#endif

#ifdef __cplusplus
extern "C" {
#endif

#define ZLIB_VERSION "1.2.7"
#define ZLIB_VERNUM 0x1270
#define ZLIB_VER_MAJOR 1
#define ZLIB_VER_MINOR 2
#define ZLIB_VER_REVISION 7
#define ZLIB_VER_SUBREVISION 0

typedef voidpf (*alloc_func) (voidpf opaque, uInt items, uInt size);
typedef void   (*free_func)  (voidpf opaque, voidpf address);

struct internal_state;

typedef struct z_stream_s {
    z_const Bytef *next_in;
    uInt     avail_in;
    uLong    total_in;

    Bytef    *next_out;
    uInt     avail_out;
    uLong    total_out;

    z_const char *msg;
    struct internal_state FAR *state;

    alloc_func zalloc;
    free_func  zfree;
    voidpf     opaque;

    int     data_type;
    uLong   adler;
    uLong   reserved;
} z_stream;

typedef z_stream FAR *z_streamp;

typedef struct gz_header_s {
    int     text;
    uLong   time;
    int     xflags;
    int     os;
    Bytef   *extra;
    uInt    extra_len;
    uInt    extra_max;
    Bytef   *name;
    uInt    name_max;
    Bytef   *comment;
    uInt    comm_max;
    int     hcrc;
    int     done;
} gz_header;

typedef gz_header FAR *gz_headerp;

#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH    2
#define Z_FULL_FLUSH    3
#define Z_FINISH        4
#define Z_BLOCK         5
#define Z_TREES         6

#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_ERRNO        (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR   (-3)
#define Z_MEM_ERROR    (-4)
#define Z_BUF_ERROR    (-5)
#define Z_VERSION_ERROR (-6)

#define Z_NO_COMPRESSION         0
#define Z_BEST_SPEED             1
#define Z_BEST_COMPRESSION       9
#define Z_DEFAULT_COMPRESSION  (-1)

#define Z_FILTERED            1
#define Z_HUFFMAN_ONLY        2
#define Z_RLE                 3
#define Z_FIXED               4
#define Z_DEFAULT_STRATEGY    0

#define Z_BINARY   0
#define Z_TEXT     1
#define Z_ASCII    Z_TEXT
#define Z_UNKNOWN  2

#define Z_DEFLATED   8

#define Z_NULL  0

#define zlib_version zlibVersion()

ZEXTERN const char * ZEXPORT zlibVersion (void);

ZEXTERN int ZEXPORT deflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT deflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT inflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT inflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT deflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT deflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT deflateReset (z_streamp strm);

ZEXTERN int ZEXPORT deflateParams (z_streamp strm,
                                      int level,
                                      int strategy);

ZEXTERN int ZEXPORT deflateTune (z_streamp strm,
                                    int good_length,
                                    int max_lazy,
                                    int nice_length,
                                    int max_chain);

ZEXTERN uLong ZEXPORT deflateBound (z_streamp strm,
                                       uLong sourceLen);

ZEXTERN int ZEXPORT deflatePending (z_streamp strm,
                                       unsigned *pending,
                                       int *bits);

ZEXTERN int ZEXPORT deflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN int ZEXPORT deflateSetHeader (z_streamp strm,
                                         gz_headerp head);

ZEXTERN int ZEXPORT inflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT inflateSync (z_streamp strm);

ZEXTERN int ZEXPORT inflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT inflateReset (z_streamp strm);

ZEXTERN int ZEXPORT inflateReset2 (z_streamp strm,
                                      int windowBits);

ZEXTERN int ZEXPORT inflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN long ZEXPORT inflateMark (z_streamp strm);

ZEXTERN int ZEXPORT inflateGetHeader (z_streamp strm,
                                         gz_headerp head);

typedef unsigned (*in_func) (void FAR *, unsigned char FAR * FAR *);
typedef int (*out_func) (void FAR *, unsigned char FAR *, unsigned);

ZEXTERN int ZEXPORT inflateBack (z_streamp strm,
                                    in_func in, void FAR *in_desc,
                                    out_func out, void FAR *out_desc);

ZEXTERN int ZEXPORT inflateBackEnd (z_streamp strm);

ZEXTERN uLong ZEXPORT zlibCompileFlags (void);

ZEXTERN int ZEXPORT compress (Bytef *dest,   uLongf *destLen,
                                 const Bytef *source, uLong sourceLen);

ZEXTERN int ZEXPORT compress2 (Bytef *dest,   uLongf *destLen,
                                  const Bytef *source, uLong sourceLen,
                                  int level);

ZEXTERN uLong ZEXPORT compressBound (uLong sourceLen);

ZEXTERN int ZEXPORT uncompress (Bytef *dest,   uLongf *destLen,
                                   const Bytef *source, uLong sourceLen);

typedef struct gzFile_s *gzFile;

ZEXTERN gzFile ZEXPORT gzdopen (int fd, const char *mode);

ZEXTERN int ZEXPORT gzbuffer (gzFile file, unsigned size);

ZEXTERN int ZEXPORT gzsetparams (gzFile file, int level, int strategy);

ZEXTERN int ZEXPORT gzread (gzFile file, voidp buf, unsigned len);

ZEXTERN int ZEXPORT gzwrite (gzFile file,
                                voidpc buf, unsigned len);

ZEXTERN int ZEXPORTVA gzprintf Z_ARG((gzFile file, const char *format, ...));

ZEXTERN int ZEXPORT gzputs (gzFile file, const char *s);

ZEXTERN char * ZEXPORT gzgets (gzFile file, char *buf, int len);

ZEXTERN int ZEXPORT gzputc (gzFile file, int c);

ZEXTERN int ZEXPORT gzgetc (gzFile file);

ZEXTERN int ZEXPORT gzungetc (int c, gzFile file);

ZEXTERN int ZEXPORT gzflush (gzFile file, int flush);

ZEXTERN int ZEXPORT    gzrewind (gzFile file);

ZEXTERN int ZEXPORT gzeof (gzFile file);

ZEXTERN int ZEXPORT gzdirect (gzFile file);

ZEXTERN int ZEXPORT    gzclose (gzFile file);

ZEXTERN int ZEXPORT gzclose_r (gzFile file);
ZEXTERN int ZEXPORT gzclose_w (gzFile file);

ZEXTERN const char * ZEXPORT gzerror (gzFile file, int *errnum);

ZEXTERN void ZEXPORT gzclearerr (gzFile file);

ZEXTERN uLong ZEXPORT adler32 (uLong adler, const Bytef *buf, uInt len);

ZEXTERN uLong ZEXPORT crc32   (uLong crc, const Bytef *buf, uInt len);

ZEXTERN int ZEXPORT deflateInit_ (z_streamp strm, int level,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateInit_ (z_streamp strm,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT deflateInit2_ (z_streamp strm, int  level, int  method,
                                      int windowBits, int memLevel,
                                      int strategy, const char *version,
                                      int stream_size);
ZEXTERN int ZEXPORT inflateInit2_ (z_streamp strm, int  windowBits,
                                      const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateBackInit_ (z_streamp strm, int windowBits,
                                         unsigned char FAR *window,
                                         const char *version,
                                         int stream_size);
#define deflateInit(strm, level) deflateInit_((strm), (level), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit(strm) inflateInit_((strm), ZLIB_VERSION, (int)sizeof(z_stream))
#define deflateInit2(strm, level, method, windowBits, memLevel, strategy) deflateInit2_((strm),(level),(method),(windowBits),(memLevel), (strategy), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit2(strm, windowBits) inflateInit2_((strm), (windowBits), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateBackInit(strm, windowBits, window) inflateBackInit_((strm), (windowBits), (window), ZLIB_VERSION, (int)sizeof(z_stream))

struct gzFile_s {
    unsigned have;
    unsigned char *next;
    z_off64_t pos;
};
ZEXTERN int ZEXPORT gzgetc_ (gzFile file);
#ifdef Z_PREFIX_SET
#  undef z_gzgetc
#  define z_gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#else
#  define gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#endif

#ifdef Z_LARGE64
   ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
   ZEXTERN z_off64_t ZEXPORT gzseek64 (gzFile, z_off64_t, int);
   ZEXTERN z_off64_t ZEXPORT gztell64 (gzFile);
   ZEXTERN z_off64_t ZEXPORT gzoffset64 (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off64_t);
   ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off64_t);
#endif

#if !defined(ZLIB_INTERNAL) && defined(Z_WANT64)
#  ifdef Z_PREFIX_SET
#    define z_gzopen z_gzopen64
#    define z_gzseek z_gzseek64
#    define z_gztell z_gztell64
#    define z_gzoffset z_gzoffset64
#    define z_adler32_combine z_adler32_combine64
#    define z_crc32_combine z_crc32_combine64
#  else
#    define gzopen gzopen64
#    define gzseek gzseek64
#    define gztell gztell64
#    define gzoffset gzoffset64
#    define adler32_combine adler32_combine64
#    define crc32_combine crc32_combine64
#  endif
#  ifndef Z_LARGE64
     ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
     ZEXTERN z_off_t ZEXPORT gzseek64 (gzFile, z_off_t, int);
     ZEXTERN z_off_t ZEXPORT gztell64 (gzFile);
     ZEXTERN z_off_t ZEXPORT gzoffset64 (gzFile);
     ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
     ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#  endif
#else
   ZEXTERN gzFile ZEXPORT gzopen (const char *, const char *);
   ZEXTERN z_off_t ZEXPORT gzseek (gzFile, z_off_t, int);
   ZEXTERN z_off_t ZEXPORT gztell (gzFile);
   ZEXTERN z_off_t ZEXPORT gzoffset (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine (uLong, uLong, z_off_t);
   ZEXTERN uLong ZEXPORT crc32_combine (uLong, uLong, z_off_t);
#endif

#if !defined(ZUTIL_H) && !defined(NO_DUMMY_DECL)
    struct internal_state {int dummy;};
#endif

ZEXTERN const char   * ZEXPORT zError           (int);
ZEXTERN int            ZEXPORT inflateSyncPoint (z_streamp);
ZEXTERN const z_crc_t FAR * ZEXPORT get_crc_table    (void);
ZEXTERN int            ZEXPORT inflateUndermine (z_streamp, int);
ZEXTERN int            ZEXPORT inflateResetKeep (z_streamp);
ZEXTERN int            ZEXPORT deflateResetKeep (z_streamp);
#if defined(_WIN32) && !defined(Z_SOLO)
ZEXTERN gzFile         ZEXPORT gzopen_w (const wchar_t *path,
                                            const char *mode);
#endif

#ifdef __cplusplus
}
#endif

#endif

#if defined(STDC) && !defined(Z_SOLO)
#  if !(defined(_WIN32_WCE) && defined(_MSC_VER))
#  endif
#endif

#ifndef local
#  define local static
#endif

typedef unsigned char  uch;
typedef uch FAR uchf;
typedef unsigned short ush;
typedef ush FAR ushf;
typedef unsigned long  ulg;

extern const char * const z_errmsg[10];

#define ERR_MSG(err) z_errmsg[Z_NEED_DICT-(err)]

#define ERR_RETURN(strm,err) return (strm->msg = (char*)ERR_MSG(err), (err))

#ifndef DEF_WBITS
#  define DEF_WBITS MAX_WBITS
#endif

#if MAX_MEM_LEVEL >= 8
#  define DEF_MEM_LEVEL 8
#else
#  define DEF_MEM_LEVEL  MAX_MEM_LEVEL
#endif

#define STORED_BLOCK 0
#define STATIC_TREES 1
#define DYN_TREES    2

#define MIN_MATCH  3
#define MAX_MATCH  258

#define PRESET_DICT 0x20

#if defined(MSDOS) || (defined(WINDOWS) && !defined(WIN32))
#  define OS_CODE  0x00
#    if defined(__TURBOC__) || defined(__BORLANDC__)
#      if (__STDC__ == 1) && (defined(__LARGE__) || defined(__COMPACT__))

         void _Cdecl farfree( void *block );
         void *_Cdecl farmalloc( unsigned long nbytes );
#      else
#      endif
#    else
#    endif
#endif

#ifdef AMIGA
#  define OS_CODE  0x01
#endif

#if defined(VAXC) || defined(VMS)
#  define OS_CODE  0x02
#  define F_OPEN(name, mode) fopen((name), (mode), "mbc=60", "ctx=stm", "rfm=fix", "mrs=512")
#endif

#if defined(ATARI) || defined(atarist)
#  define OS_CODE  0x05
#endif

#ifdef OS2
#  define OS_CODE  0x06
#  if defined(M_I86) && !defined(Z_SOLO)
#  endif
#endif

#if defined(MACOS) || defined(TARGET_OS_MAC)
#  define OS_CODE  0x07
#    if defined(__MWERKS__) && __dest_os != __be_os && __dest_os != __win32_os
#    else
#      ifndef fdopen
#        define fdopen(fd,mode) NULL
#      endif
#    endif
#endif

#ifdef TOPS20
#  define OS_CODE  0x0a
#endif

#ifdef WIN32
#  ifndef __CYGWIN__
#    define OS_CODE  0x0b
#  endif
#endif

#ifdef __50SERIES
#  define OS_CODE  0x0f
#endif

#if defined(_BEOS_) || defined(RISCOS)
#  define fdopen(fd,mode) NULL
#endif

#if (defined(_MSC_VER) && (_MSC_VER > 600)) && !defined __INTERIX
#  if defined(_WIN32_WCE)
#    define fdopen(fd,mode) NULL
#    ifndef _PTRDIFF_T_DEFINED
       typedef int ptrdiff_t;
#      define _PTRDIFF_T_DEFINED
#    endif
#  else
#    define fdopen(fd,type)  _fdopen(fd,type)
#  endif
#endif

#if defined(__BORLANDC__) && !defined(MSDOS)
#endif

#if !defined(_WIN32) && (!defined(_LARGEFILE64_SOURCE) || _LFS64_LARGEFILE-0 == 0)
    ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
    ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#endif

#ifndef OS_CODE
#  define OS_CODE  0x03
#endif

#ifndef F_OPEN
#  define F_OPEN(name, mode) fopen((name), (mode))
#endif

#if defined(pyr) || defined(Z_SOLO)
#  define NO_MEMCPY
#endif
#if defined(SMALL_MEDIUM) && !defined(_MSC_VER) && !defined(__SC__)

#  define NO_MEMCPY
#endif
#if defined(STDC) && !defined(HAVE_MEMCPY) && !defined(NO_MEMCPY)
#  define HAVE_MEMCPY
#endif
#ifdef HAVE_MEMCPY
#  ifdef SMALL_MEDIUM
#    define zmemcpy _fmemcpy
#    define zmemcmp _fmemcmp
#    define zmemzero(dest, len) _fmemset(dest, 0, len)
#  else
#    define zmemcpy memcpy
#    define zmemcmp memcmp
#    define zmemzero(dest, len) memset(dest, 0, len)
#  endif
#else
   void ZLIB_INTERNAL zmemcpy (Bytef* dest, const Bytef* source, uInt len);
   int ZLIB_INTERNAL zmemcmp (const Bytef* s1, const Bytef* s2, uInt len);
   void ZLIB_INTERNAL zmemzero (Bytef* dest, uInt len);
#endif

#  define Assert(cond,msg)
#  define Trace(x)
#  define Tracev(x)
#  define Tracevv(x)
#  define Tracec(c,x)
#  define Tracecv(c,x)

   voidpf ZLIB_INTERNAL zcalloc (voidpf opaque, unsigned items,
                                    unsigned size);
   void ZLIB_INTERNAL zcfree  (voidpf opaque, voidpf ptr);

#define ZALLOC(strm, items, size) (*((strm)->zalloc))((strm)->opaque, (items), (size))
#define ZFREE(strm, addr)  (*((strm)->zfree))((strm)->opaque, (voidpf)(addr))
#define TRY_FREE(s, p) {if (p) ZFREE(s, p);}

#define ZSWAP32(q) ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

#endif

#  define GZIP

#define LENGTH_CODES 29

#define LITERALS  256

#define L_CODES (LITERALS+1+LENGTH_CODES)

#define D_CODES   30

#define BL_CODES  19

#define HEAP_SIZE (2*L_CODES+1)

#define MAX_BITS 15

#define Buf_size 16

#define INIT_STATE    42
#define EXTRA_STATE   69
#define NAME_STATE    73
#define COMMENT_STATE 91
#define HCRC_STATE   103
#define BUSY_STATE   113
#define FINISH_STATE 666

typedef struct ct_data_s {
    union {
        ush  freq;
        ush  code;
    } fc;
    union {
        ush  dad;
        ush  len;
    } dl;
} FAR ct_data;

#define Freq fc.freq
#define Code fc.code
#define Dad  dl.dad
#define Len  dl.len

typedef struct static_tree_desc_s  static_tree_desc;

typedef struct tree_desc_s {
    ct_data *dyn_tree;
    int     max_code;
    static_tree_desc *stat_desc;
} FAR tree_desc;

typedef ush Pos;
typedef Pos FAR Posf;
typedef unsigned IPos;

typedef struct internal_state {
    z_streamp strm;
    int   status;
    Bytef *pending_buf;
    ulg   pending_buf_size;
    Bytef *pending_out;
    uInt   pending;
    int   wrap;
    gz_headerp  gzhead;
    uInt   gzindex;
    Byte  method;
    int   last_flush;

    uInt  w_size;
    uInt  w_bits;
    uInt  w_mask;

    Bytef *window;

    ulg window_size;

    Posf *prev;

    Posf *head;

    uInt  ins_h;
    uInt  hash_size;
    uInt  hash_bits;
    uInt  hash_mask;

    uInt  hash_shift;

    long block_start;

    uInt match_length;
    IPos prev_match;
    int match_available;
    uInt strstart;
    uInt match_start;
    uInt lookahead;

    uInt prev_length;

    uInt max_chain_length;

    uInt max_lazy_match;

#   define max_insert_length  max_lazy_match

    int level;
    int strategy;

    uInt good_match;

    int nice_match;

    struct ct_data_s dyn_ltree[HEAP_SIZE];
    struct ct_data_s dyn_dtree[2*D_CODES+1];
    struct ct_data_s bl_tree[2*BL_CODES+1];

    struct tree_desc_s l_desc;
    struct tree_desc_s d_desc;
    struct tree_desc_s bl_desc;

    ush bl_count[MAX_BITS+1];

    int heap[2*L_CODES+1];
    int heap_len;
    int heap_max;

    uch depth[2*L_CODES+1];

    uchf *l_buf;

    uInt  lit_bufsize;

    uInt last_lit;

    ushf *d_buf;

    ulg opt_len;
    ulg static_len;
    uInt matches;
    uInt insert;

    ush bi_buf;

    int bi_valid;

    ulg high_water;

} FAR deflate_state;

#define put_byte(s, c) {s->pending_buf[s->pending++] = (c);}

#define MIN_LOOKAHEAD (MAX_MATCH+MIN_MATCH+1)

#define MAX_DIST(s)  ((s)->w_size-MIN_LOOKAHEAD)

#define WIN_INIT MAX_MATCH

void ZLIB_INTERNAL _tr_init (deflate_state *s);
int ZLIB_INTERNAL _tr_tally (deflate_state *s, unsigned dist, unsigned lc);
void ZLIB_INTERNAL _tr_flush_block (deflate_state *s, charf *buf,
                        ulg stored_len, int last);
void ZLIB_INTERNAL _tr_flush_bits (deflate_state *s);
void ZLIB_INTERNAL _tr_align (deflate_state *s);
void ZLIB_INTERNAL tr_stored_block (deflate_state *s, charf *buf,
                        ulg stored_len, int last);

#define d_code(dist) ((dist) < 256 ? dist_code[dist] : dist_code[256+((dist)>>7)])

#if defined(GEN_TREES_H) || !defined(STDC)
  extern uch ZLIB_INTERNAL length_code[];
  extern uch ZLIB_INTERNAL dist_code[];
#else
  extern const uch ZLIB_INTERNAL length_code[];
  extern const uch ZLIB_INTERNAL dist_code[];
#endif

# define _tr_tally_lit(s, c, flush) { uch cc = (c); s->d_buf[s->last_lit] = 0; s->l_buf[s->last_lit++] = cc; s->dyn_ltree[cc].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }
# define _tr_tally_dist(s, distance, length, flush) { uch len = (length); ush dist = (distance); s->d_buf[s->last_lit] = dist; s->l_buf[s->last_lit++] = len; dist--; s->dyn_ltree[length_code[len]+LITERALS+1].Freq++; s->dyn_dtree[d_code(dist)].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }

#endif

#define MAX_BL_BITS 7

#define END_BLOCK 256

#define REP_3_6      16

#define REPZ_3_10    17

#define REPZ_11_138  18

extern const int extra_lbits[LENGTH_CODES];

extern const int extra_dbits[D_CODES];

local const int extra_blbits[BL_CODES]
   = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,3,7};

extern const uch bl_order[BL_CODES];

#define DIST_CODE_LEN  512

#if defined(GEN_TREES_H) || !defined(STDC)

extern ct_data static_ltree_2[L_CODES+2];

extern ct_data static_dtree[D_CODES];

extern uch dist_code[DIST_CODE_LEN];

extern uch length_code[MAX_MATCH-MIN_MATCH+1];

extern int base_length[LENGTH_CODES];

extern int base_dist[D_CODES];

#else

extern const ct_data static_ltree_2[L_CODES+2];

extern const ct_data static_dtree[D_CODES];

extern const uch ZLIB_INTERNAL dist_code[DIST_CODE_LEN];

extern const uch ZLIB_INTERNAL length_code[MAX_MATCH-MIN_MATCH+1];

extern const int base_length[LENGTH_CODES];

extern const int base_dist[D_CODES];

#endif

struct static_tree_desc_s {
    const ct_data *static_tree;
    const intf *extra_bits;
    int     extra_base;
    int     elems;
    int     max_length;
};

extern static_tree_desc  static_l_desc;

extern static_tree_desc  static_d_desc;

extern static_tree_desc  static_bl_desc;

local void tr_static_init (void);
void init_block_2     (deflate_state *s);
void pqdownheap_2     (deflate_state *s, ct_data *tree, int k);
void gen_bitlen_2     (deflate_state *s, tree_desc *desc);
local void gen_codes      (ct_data *tree, int max_code, ushf *bl_count);
void build_tree_2     (deflate_state *s, tree_desc *desc);
void scan_tree_2      (deflate_state *s, ct_data *tree, int max_code);
void send_tree_internal_state_ct_data_s_int      (deflate_state *s, ct_data *tree, int max_code);
int  build_bl_tree_2  (deflate_state *s);
void send_all_trees_internal_state_int_int_int (deflate_state *s, int lcodes, int dcodes,
                              int blcodes);
void compress_block_2 (deflate_state *s, ct_data *ltree,
                              ct_data *dtree);
int  detect_data_type (deflate_state *s);
local unsigned bi_reverse (unsigned value, int length);
local void bi_windup      (deflate_state *s);
void bi_flush_2       (deflate_state *s);
void copy_block_2     (deflate_state *s, charf *buf, unsigned len,
                              int header);

#  define send_code(s, c, tree) send_bits(s, tree[c].Code, tree[c].Len)

#define put_short(s, w) { put_byte(s, (uch)((w) & 0xff)); put_byte(s, (uch)((ush)(w) >> 8)); }

#define send_bits(s, value, length) { int len = length; if (s->bi_valid > (int)Buf_size - len) { int val = value; s->bi_buf |= (ush)val << s->bi_valid; put_short(s, s->bi_buf); s->bi_buf = (ush)val >> (Buf_size - s->bi_valid); s->bi_valid += len - Buf_size; } else { s->bi_buf |= (ush)(value) << s->bi_valid; s->bi_valid += len; } }

local void tr_static_init(void)
{
#if defined(GEN_TREES_H) || !defined(STDC)
    static int static_init_done = 0;
    int n;
    int bits;
    int length;
    int code;
    int dist;
    ush bl_count[MAX_BITS+1];

    if (static_init_done) return;

#ifdef NO_INIT_GLOBAL_POINTERS
extern static_l_desc.static_tree;
extern static_l_desc.extra_bits;
extern static_d_desc.static_tree;
extern static_d_desc.extra_bits;
extern static_bl_desc.extra_bits;
#endif

    length = 0;
    for (code = 0; code < LENGTH_CODES-1; code++) {
extern base_length[code];
        for (n = 0; n < (1<<extra_lbits[code]); n++) {
            length_code[length++] = (uch)code;
        }
    }
    Assert (length == 256, "tr_static_init: length != 256");

    length_code[length-1] = (uch)code;

    dist = 0;
    for (code = 0 ; code < 16; code++) {
extern base_dist[code];
        for (n = 0; n < (1<<extra_dbits[code]); n++) {
            dist_code[dist++] = (uch)code;
        }
    }
    Assert (dist == 256, "tr_static_init: dist != 256");
    dist >>= 7;
    for ( ; code < D_CODES; code++) {
extern base_dist[code];
        for (n = 0; n < (1<<(extra_dbits[code]-7)); n++) {
            dist_code[256 + dist++] = (uch)code;
        }
    }
    Assert (dist == 256, "tr_static_init: 256+dist != 512");

    for (bits = 0; bits <= MAX_BITS; bits++) bl_count[bits] = 0;
    n = 0;
    while (n <= 143) static_ltree_2[n++].Len = 8, bl_count[8]++;
    while (n <= 255) static_ltree_2[n++].Len = 9, bl_count[9]++;
    while (n <= 279) static_ltree_2[n++].Len = 7, bl_count[7]++;
    while (n <= 287) static_ltree_2[n++].Len = 8, bl_count[8]++;

    gen_codes((ct_data *)static_ltree_2, L_CODES+1, bl_count);

    for (n = 0; n < D_CODES; n++) {
extern static_dtree[n].Len;
        static_dtree[n].Code = bi_reverse((unsigned)n, 5);
    }
    static_init_done = 1;

#endif
}

#define SMALLEST 1

#define pqremove(s, tree, top) { top = s->heap[SMALLEST]; s->heap[SMALLEST] = s->heap[s->heap_len--]; pqdownheap_2(s, tree, SMALLEST); }

#define smaller(tree, n, m, depth) (tree[n].Freq < tree[m].Freq || (tree[n].Freq == tree[m].Freq && depth[n] <= depth[m]))

local void gen_codes(ct_data *tree, int max_code, ushf *bl_count)
{
    ush next_code[MAX_BITS+1];
    ush code = 0;
    int bits;
    int n;

    for (bits = 1; bits <= MAX_BITS; bits++) {
        next_code[bits] = code = (code + bl_count[bits-1]) << 1;
    }

    Assert (code + bl_count[MAX_BITS]-1 == (1<<MAX_BITS)-1,
            "inconsistent bit counts");
    Tracev((stderr,"\ngen_codes: max_code %d ", max_code));

    for (n = 0;  n <= max_code; n++) {
        int len = tree[n].Len;
        if (len == 0) continue;

        tree[n].Code = bi_reverse(next_code[len]++, len);

        Tracecv(tree != static_ltree_2, (stderr,"\nn %3d %c l %2d c %4x (%x) ",
             n, (isgraph(n) ? n : ' '), len, tree[n].Code, next_code[len]-1));
    }
}

int detect_data_type(deflate_state *s)

{

    unsigned long black_mask = 0xf3ffc07fUL;
    int n;

    for (n = 0; n <= 31; n++, black_mask >>= 1)
        if ((black_mask & 1) && (s->dyn_ltree[n].Freq != 0))
            return Z_BINARY;

    if (s->dyn_ltree[9].Freq != 0 || s->dyn_ltree[10].Freq != 0
            || s->dyn_ltree[13].Freq != 0)
        return Z_TEXT;
    for (n = 32; n < LITERALS; n++)
        if (s->dyn_ltree[n].Freq != 0)
            return Z_TEXT;

    return Z_BINARY;
}

local unsigned bi_reverse(unsigned code, int len)
{
    register unsigned res = 0;
    do {
        res |= code & 1;
        code >>= 1, res <<= 1;
    } while (--len > 0);
    return res >> 1;
}

local void bi_windup(deflate_state *s)
{
    if (s->bi_valid > 8) {
        put_short(s, s->bi_buf);
    } else if (s->bi_valid > 0) {
        put_byte(s, (Byte)s->bi_buf);
    }
    s->bi_buf = 0;
    s->bi_valid = 0;
}
}   // namespace ns_detect_data_type
#pragma pop_macro("Assert")
#pragma pop_macro("BL_CODES")
#pragma pop_macro("BUSY_STATE")
#pragma pop_macro("Buf_size")
#pragma pop_macro("Bytef")
#pragma pop_macro("COMMENT_STATE")
#pragma pop_macro("Code")
#pragma pop_macro("DEFLATE_H")
#pragma pop_macro("DEF_MEM_LEVEL")
#pragma pop_macro("DEF_WBITS")
#pragma pop_macro("DIST_CODE_LEN")
#pragma pop_macro("DYN_TREES")
#pragma pop_macro("D_CODES")
#pragma pop_macro("Dad")
#pragma pop_macro("END_BLOCK")
#pragma pop_macro("ERR_MSG")
#pragma pop_macro("ERR_RETURN")
#pragma pop_macro("EXTRA_STATE")
#pragma pop_macro("FAR")
#pragma pop_macro("FINISH_STATE")
#pragma pop_macro("F_OPEN")
#pragma pop_macro("Freq")
#pragma pop_macro("GZIP")
#pragma pop_macro("HAVE_MEMCPY")
#pragma pop_macro("HCRC_STATE")
#pragma pop_macro("HEAP_SIZE")
#pragma pop_macro("INIT_STATE")
#pragma pop_macro("LENGTH_CODES")
#pragma pop_macro("LITERALS")
#pragma pop_macro("L_CODES")
#pragma pop_macro("Len")
#pragma pop_macro("MAXSEG_64K")
#pragma pop_macro("MAX_BITS")
#pragma pop_macro("MAX_BL_BITS")
#pragma pop_macro("MAX_DIST")
#pragma pop_macro("MAX_MATCH")
#pragma pop_macro("MAX_MEM_LEVEL")
#pragma pop_macro("MAX_WBITS")
#pragma pop_macro("MIN_LOOKAHEAD")
#pragma pop_macro("MIN_MATCH")
#pragma pop_macro("MSDOS")
#pragma pop_macro("NAME_STATE")
#pragma pop_macro("NO_DUMMY_DECL")
#pragma pop_macro("NO_MEMCPY")
#pragma pop_macro("OS2")
#pragma pop_macro("OS_CODE")
#pragma pop_macro("PRESET_DICT")
#pragma pop_macro("REPZ_11_138")
#pragma pop_macro("REPZ_3_10")
#pragma pop_macro("REP_3_6")
#pragma pop_macro("SEEK_CUR")
#pragma pop_macro("SEEK_END")
#pragma pop_macro("SEEK_SET")
#pragma pop_macro("SMALLEST")
#pragma pop_macro("SMALL_MEDIUM")
#pragma pop_macro("STATIC_TREES")
#pragma pop_macro("STDC")
#pragma pop_macro("STDC99")
#pragma pop_macro("STORED_BLOCK")
#pragma pop_macro("SYS16BIT")
#pragma pop_macro("TRY_FREE")
#pragma pop_macro("Trace")
#pragma pop_macro("Tracec")
#pragma pop_macro("Tracecv")
#pragma pop_macro("Tracev")
#pragma pop_macro("Tracevv")
#pragma pop_macro("UNALIGNED_OK")
#pragma pop_macro("WIN32")
#pragma pop_macro("WINDOWS")
#pragma pop_macro("WIN_INIT")
#pragma pop_macro("ZALLOC")
#pragma pop_macro("ZCONF_H")
#pragma pop_macro("ZEXPORT")
#pragma pop_macro("ZEXPORTVA")
#pragma pop_macro("ZEXTERN")
#pragma pop_macro("ZFREE")
#pragma pop_macro("ZLIB_H")
#pragma pop_macro("ZLIB_INTERNAL")
#pragma pop_macro("ZLIB_VERNUM")
#pragma pop_macro("ZLIB_VERSION")
#pragma pop_macro("ZLIB_VER_MAJOR")
#pragma pop_macro("ZLIB_VER_MINOR")
#pragma pop_macro("ZLIB_VER_REVISION")
#pragma pop_macro("ZLIB_VER_SUBREVISION")
#pragma pop_macro("ZSWAP32")
#pragma pop_macro("ZUTIL_H")
#pragma pop_macro("Z_ARG")
#pragma pop_macro("Z_ASCII")
#pragma pop_macro("Z_BEST_COMPRESSION")
#pragma pop_macro("Z_BEST_SPEED")
#pragma pop_macro("Z_BINARY")
#pragma pop_macro("Z_BLOCK")
#pragma pop_macro("Z_BUF_ERROR")
#pragma pop_macro("Z_DATA_ERROR")
#pragma pop_macro("Z_DEFAULT_COMPRESSION")
#pragma pop_macro("Z_DEFAULT_STRATEGY")
#pragma pop_macro("Z_DEFLATED")
#pragma pop_macro("Z_ERRNO")
#pragma pop_macro("Z_FILTERED")
#pragma pop_macro("Z_FINISH")
#pragma pop_macro("Z_FIXED")
#pragma pop_macro("Z_FULL_FLUSH")
#pragma pop_macro("Z_HAVE_STDARG_H")
#pragma pop_macro("Z_HAVE_UNISTD_H")
#pragma pop_macro("Z_HUFFMAN_ONLY")
#pragma pop_macro("Z_LARGE64")
#pragma pop_macro("Z_LFS64")
#pragma pop_macro("Z_MEM_ERROR")
#pragma pop_macro("Z_NEED_DICT")
#pragma pop_macro("Z_NO_COMPRESSION")
#pragma pop_macro("Z_NO_FLUSH")
#pragma pop_macro("Z_NULL")
#pragma pop_macro("Z_OK")
#pragma pop_macro("Z_PARTIAL_FLUSH")
#pragma pop_macro("Z_RLE")
#pragma pop_macro("Z_STREAM_END")
#pragma pop_macro("Z_STREAM_ERROR")
#pragma pop_macro("Z_SYNC_FLUSH")
#pragma pop_macro("Z_TEXT")
#pragma pop_macro("Z_TREES")
#pragma pop_macro("Z_U4")
#pragma pop_macro("Z_UNKNOWN")
#pragma pop_macro("Z_VERSION_ERROR")
#pragma pop_macro("Z_WANT64")
#pragma pop_macro("_PTRDIFF_T_DEFINED")
#pragma pop_macro("_tr_tally_dist")
#pragma pop_macro("_tr_tally_lit")
#pragma pop_macro("adler32_combine")
#pragma pop_macro("const")
#pragma pop_macro("crc32_combine")
#pragma pop_macro("d_code")
#pragma pop_macro("deflateInit")
#pragma pop_macro("deflateInit2")
#pragma pop_macro("fdopen")
#pragma pop_macro("gzgetc")
#pragma pop_macro("gzoffset")
#pragma pop_macro("gzopen")
#pragma pop_macro("gzseek")
#pragma pop_macro("gztell")
#pragma pop_macro("inflateBackInit")
#pragma pop_macro("inflateInit")
#pragma pop_macro("inflateInit2")
#pragma pop_macro("local")
#pragma pop_macro("max_insert_length")
#pragma pop_macro("pqremove")
#pragma pop_macro("put_byte")
#pragma pop_macro("put_short")
#pragma pop_macro("send_bits")
#pragma pop_macro("send_code")
#pragma pop_macro("smaller")
#pragma pop_macro("z_adler32_combine")
#pragma pop_macro("z_const")
#pragma pop_macro("z_crc32_combine")
#pragma pop_macro("z_gzgetc")
#pragma pop_macro("z_gzoffset")
#pragma pop_macro("z_gzopen")
#pragma pop_macro("z_gzseek")
#pragma pop_macro("z_gztell")
#pragma pop_macro("z_off64_t")
#pragma pop_macro("z_off_t")
#pragma pop_macro("zlib_version")
#pragma pop_macro("zmemcmp")
#pragma pop_macro("zmemcpy")
#pragma pop_macro("zmemzero")

// @f4 0x141b6ae10
#pragma push_macro("Assert")
#pragma push_macro("BL_CODES")
#pragma push_macro("BUSY_STATE")
#pragma push_macro("Buf_size")
#pragma push_macro("Bytef")
#pragma push_macro("COMMENT_STATE")
#pragma push_macro("Code")
#pragma push_macro("DEFLATE_H")
#pragma push_macro("DEF_MEM_LEVEL")
#pragma push_macro("DEF_WBITS")
#pragma push_macro("DIST_CODE_LEN")
#pragma push_macro("DYN_TREES")
#pragma push_macro("D_CODES")
#pragma push_macro("Dad")
#pragma push_macro("END_BLOCK")
#pragma push_macro("ERR_MSG")
#pragma push_macro("ERR_RETURN")
#pragma push_macro("EXTRA_STATE")
#pragma push_macro("FAR")
#pragma push_macro("FINISH_STATE")
#pragma push_macro("F_OPEN")
#pragma push_macro("Freq")
#pragma push_macro("GZIP")
#pragma push_macro("HAVE_MEMCPY")
#pragma push_macro("HCRC_STATE")
#pragma push_macro("HEAP_SIZE")
#pragma push_macro("INIT_STATE")
#pragma push_macro("LENGTH_CODES")
#pragma push_macro("LITERALS")
#pragma push_macro("L_CODES")
#pragma push_macro("Len")
#pragma push_macro("MAXSEG_64K")
#pragma push_macro("MAX_BITS")
#pragma push_macro("MAX_BL_BITS")
#pragma push_macro("MAX_DIST")
#pragma push_macro("MAX_MATCH")
#pragma push_macro("MAX_MEM_LEVEL")
#pragma push_macro("MAX_WBITS")
#pragma push_macro("MIN_LOOKAHEAD")
#pragma push_macro("MIN_MATCH")
#pragma push_macro("MSDOS")
#pragma push_macro("NAME_STATE")
#pragma push_macro("NO_DUMMY_DECL")
#pragma push_macro("NO_MEMCPY")
#pragma push_macro("OS2")
#pragma push_macro("OS_CODE")
#pragma push_macro("PRESET_DICT")
#pragma push_macro("REPZ_11_138")
#pragma push_macro("REPZ_3_10")
#pragma push_macro("REP_3_6")
#pragma push_macro("SEEK_CUR")
#pragma push_macro("SEEK_END")
#pragma push_macro("SEEK_SET")
#pragma push_macro("SMALLEST")
#pragma push_macro("SMALL_MEDIUM")
#pragma push_macro("STATIC_TREES")
#pragma push_macro("STDC")
#pragma push_macro("STDC99")
#pragma push_macro("STORED_BLOCK")
#pragma push_macro("SYS16BIT")
#pragma push_macro("TRY_FREE")
#pragma push_macro("Trace")
#pragma push_macro("Tracec")
#pragma push_macro("Tracecv")
#pragma push_macro("Tracev")
#pragma push_macro("Tracevv")
#pragma push_macro("UNALIGNED_OK")
#pragma push_macro("WIN32")
#pragma push_macro("WINDOWS")
#pragma push_macro("WIN_INIT")
#pragma push_macro("ZALLOC")
#pragma push_macro("ZCONF_H")
#pragma push_macro("ZEXPORT")
#pragma push_macro("ZEXPORTVA")
#pragma push_macro("ZEXTERN")
#pragma push_macro("ZFREE")
#pragma push_macro("ZLIB_H")
#pragma push_macro("ZLIB_INTERNAL")
#pragma push_macro("ZLIB_VERNUM")
#pragma push_macro("ZLIB_VERSION")
#pragma push_macro("ZLIB_VER_MAJOR")
#pragma push_macro("ZLIB_VER_MINOR")
#pragma push_macro("ZLIB_VER_REVISION")
#pragma push_macro("ZLIB_VER_SUBREVISION")
#pragma push_macro("ZSWAP32")
#pragma push_macro("ZUTIL_H")
#pragma push_macro("Z_ARG")
#pragma push_macro("Z_ASCII")
#pragma push_macro("Z_BEST_COMPRESSION")
#pragma push_macro("Z_BEST_SPEED")
#pragma push_macro("Z_BINARY")
#pragma push_macro("Z_BLOCK")
#pragma push_macro("Z_BUF_ERROR")
#pragma push_macro("Z_DATA_ERROR")
#pragma push_macro("Z_DEFAULT_COMPRESSION")
#pragma push_macro("Z_DEFAULT_STRATEGY")
#pragma push_macro("Z_DEFLATED")
#pragma push_macro("Z_ERRNO")
#pragma push_macro("Z_FILTERED")
#pragma push_macro("Z_FINISH")
#pragma push_macro("Z_FIXED")
#pragma push_macro("Z_FULL_FLUSH")
#pragma push_macro("Z_HAVE_STDARG_H")
#pragma push_macro("Z_HAVE_UNISTD_H")
#pragma push_macro("Z_HUFFMAN_ONLY")
#pragma push_macro("Z_LARGE64")
#pragma push_macro("Z_LFS64")
#pragma push_macro("Z_MEM_ERROR")
#pragma push_macro("Z_NEED_DICT")
#pragma push_macro("Z_NO_COMPRESSION")
#pragma push_macro("Z_NO_FLUSH")
#pragma push_macro("Z_NULL")
#pragma push_macro("Z_OK")
#pragma push_macro("Z_PARTIAL_FLUSH")
#pragma push_macro("Z_RLE")
#pragma push_macro("Z_STREAM_END")
#pragma push_macro("Z_STREAM_ERROR")
#pragma push_macro("Z_SYNC_FLUSH")
#pragma push_macro("Z_TEXT")
#pragma push_macro("Z_TREES")
#pragma push_macro("Z_U4")
#pragma push_macro("Z_UNKNOWN")
#pragma push_macro("Z_VERSION_ERROR")
#pragma push_macro("Z_WANT64")
#pragma push_macro("_PTRDIFF_T_DEFINED")
#pragma push_macro("_tr_tally_dist")
#pragma push_macro("_tr_tally_lit")
#pragma push_macro("adler32_combine")
#pragma push_macro("const")
#pragma push_macro("crc32_combine")
#pragma push_macro("d_code")
#pragma push_macro("deflateInit")
#pragma push_macro("deflateInit2")
#pragma push_macro("fdopen")
#pragma push_macro("gzgetc")
#pragma push_macro("gzoffset")
#pragma push_macro("gzopen")
#pragma push_macro("gzseek")
#pragma push_macro("gztell")
#pragma push_macro("inflateBackInit")
#pragma push_macro("inflateInit")
#pragma push_macro("inflateInit2")
#pragma push_macro("local")
#pragma push_macro("max_insert_length")
#pragma push_macro("pqremove")
#pragma push_macro("put_byte")
#pragma push_macro("put_short")
#pragma push_macro("send_bits")
#pragma push_macro("send_code")
#pragma push_macro("smaller")
#pragma push_macro("z_adler32_combine")
#pragma push_macro("z_const")
#pragma push_macro("z_crc32_combine")
#pragma push_macro("z_gzgetc")
#pragma push_macro("z_gzoffset")
#pragma push_macro("z_gzopen")
#pragma push_macro("z_gzseek")
#pragma push_macro("z_gztell")
#pragma push_macro("z_off64_t")
#pragma push_macro("z_off_t")
#pragma push_macro("zlib_version")
#pragma push_macro("zmemcmp")
#pragma push_macro("zmemcpy")
#pragma push_macro("zmemzero")
namespace ns_gen_bitlen {
// gen_bitlen  // src: zlib 1.2.7 trees.c (version string "1.2.7" in the executable)


#ifndef DEFLATE_H
#define DEFLATE_H

#ifndef ZUTIL_H
#define ZUTIL_H

#ifdef HAVE_HIDDEN
#  define ZLIB_INTERNAL __attribute__((visibility ("hidden")))
#else
#  define ZLIB_INTERNAL
#endif

#ifndef ZLIB_H
#define ZLIB_H

#ifndef ZCONF_H
#define ZCONF_H

#if defined(__MSDOS__) && !defined(MSDOS)
#  define MSDOS
#endif
#if (defined(OS_2) || defined(__OS2__)) && !defined(OS2)
#  define OS2
#endif
#if defined(_WINDOWS) && !defined(WINDOWS)
#  define WINDOWS
#endif
#if defined(_WIN32) || defined(_WIN32_WCE) || defined(__WIN32__)
#  ifndef WIN32
#    define WIN32
#  endif
#endif
#if (defined(MSDOS) || defined(OS2) || defined(WINDOWS)) && !defined(WIN32)
#  if !defined(__GNUC__) && !defined(__FLAT__) && !defined(__386__)
#    ifndef SYS16BIT
#      define SYS16BIT
#    endif
#  endif
#endif

#ifdef SYS16BIT
#  define MAXSEG_64K
#endif
#ifdef MSDOS
#  define UNALIGNED_OK
#endif

#ifdef __STDC_VERSION__
#  ifndef STDC
#    define STDC
#  endif
#  if __STDC_VERSION__ >= 199901L
#    ifndef STDC99
#      define STDC99
#    endif
#  endif
#endif
#if !defined(STDC) && (defined(__STDC__) || defined(__cplusplus))
#  define STDC
#endif
#if !defined(STDC) && (defined(__GNUC__) || defined(__BORLANDC__))
#  define STDC
#endif
#if !defined(STDC) && (defined(MSDOS) || defined(WINDOWS) || defined(WIN32))
#  define STDC
#endif
#if !defined(STDC) && (defined(OS2) || defined(__HOS_AIX__))
#  define STDC
#endif

#if defined(__OS400__) && !defined(STDC)
#  define STDC
#endif

#ifndef STDC
#  ifndef const
#    define const
#  endif
#endif

#if defined(ZLIB_CONST) && !defined(z_const)
#  define z_const const
#else
#  define z_const
#endif

#if defined(__MWERKS__)||defined(applec)||defined(THINK_C)||defined(__SC__)
#  define NO_DUMMY_DECL
#endif

#ifndef MAX_MEM_LEVEL
#  ifdef MAXSEG_64K
#    define MAX_MEM_LEVEL 8
#  else
#    define MAX_MEM_LEVEL 9
#  endif
#endif

#ifndef MAX_WBITS
#  define MAX_WBITS   15
#endif

#ifndef OF
#  ifdef STDC

#  else

#  endif
#endif

#ifndef Z_ARG
#  if defined(STDC) || defined(Z_HAVE_STDARG_H)
#    define Z_ARG(args)  args
#  else
#    define Z_ARG(args)  ()
#  endif
#endif

#ifdef SYS16BIT
#  if defined(M_I86SM) || defined(M_I86MM)

#    define SMALL_MEDIUM
#    ifdef _MSC_VER
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#  if (defined(__SMALL__) || defined(__MEDIUM__))

#    define SMALL_MEDIUM
#    ifdef __BORLANDC__
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#endif

#if defined(WINDOWS) || defined(WIN32)

#  ifdef ZLIB_DLL
#    if defined(WIN32) && (!defined(__BORLANDC__) || (__BORLANDC__ >= 0x500))
#      ifdef ZLIB_INTERNAL
#        define ZEXTERN extern __declspec(dllexport)
#      else
#        define ZEXTERN extern __declspec(dllimport)
#      endif
#    endif
#  endif

#  ifdef ZLIB_WINAPI
#    ifdef FAR
#      undef FAR
#    endif

#    define ZEXPORT WINAPI
#    ifdef WIN32
#      define ZEXPORTVA WINAPIV
#    else
#      define ZEXPORTVA FAR CDECL
#    endif
#  endif
#endif

#if defined (__BEOS__)
#  ifdef ZLIB_DLL
#    ifdef ZLIB_INTERNAL
#      define ZEXPORT   __declspec(dllexport)
#      define ZEXPORTVA __declspec(dllexport)
#    else
#      define ZEXPORT   __declspec(dllimport)
#      define ZEXPORTVA __declspec(dllimport)
#    endif
#  endif
#endif

#ifndef ZEXTERN
#  define ZEXTERN extern
#endif
#ifndef ZEXPORT
#  define ZEXPORT
#endif
#ifndef ZEXPORTVA
#  define ZEXPORTVA
#endif

#ifndef FAR
#  define FAR
#endif

#if !defined(__MACTYPES__)
typedef unsigned char  Byte;
#endif
typedef unsigned int   uInt;
typedef unsigned long  uLong;

#ifdef SMALL_MEDIUM

#  define Bytef Byte FAR
#else
   typedef Byte  FAR Bytef;
#endif
typedef char  FAR charf;
typedef int   FAR intf;
typedef uInt  FAR uIntf;
typedef uLong FAR uLongf;

#ifdef STDC
   typedef void const *voidpc;
   typedef void FAR   *voidpf;
   typedef void       *voidp;
#else
   typedef Byte const *voidpc;
   typedef Byte FAR   *voidpf;
   typedef Byte       *voidp;
#endif

#if !defined(Z_U4) && !defined(Z_SOLO) && defined(STDC)
#  if (UINT_MAX == 0xffffffffUL)
#    define Z_U4 unsigned
#  else
#    if (ULONG_MAX == 0xffffffffUL)
#      define Z_U4 unsigned long
#    else
#      if (USHRT_MAX == 0xffffffffUL)
#        define Z_U4 unsigned short
#      endif
#    endif
#  endif
#endif

#ifdef Z_U4
   typedef Z_U4 z_crc_t;
#else
   typedef unsigned long z_crc_t;
#endif

#ifdef HAVE_UNISTD_H
#  define Z_HAVE_UNISTD_H
#endif

#ifdef HAVE_STDARG_H
#  define Z_HAVE_STDARG_H
#endif

#ifdef STDC
#endif

#ifdef _WIN32
#endif

#if defined(LARGEFILE64_SOURCE) && -_LARGEFILE64_SOURCE - -1 == 1
#  undef _LARGEFILE64_SOURCE
#endif

#if defined(__WATCOMC__) && !defined(Z_HAVE_UNISTD_H)
#  define Z_HAVE_UNISTD_H
#endif
#  if defined(Z_HAVE_UNISTD_H) || defined(LARGEFILE64_SOURCE)
#    ifdef VMS
#    endif
#    ifndef z_off_t
#      define z_off_t off_t
#    endif
#  endif

#if defined(_LFS64_LARGEFILE) && _LFS64_LARGEFILE-0
#  define Z_LFS64
#endif

#if defined(_LARGEFILE64_SOURCE) && defined(Z_LFS64)
#  define Z_LARGE64
#endif

#if defined(_FILE_OFFSET_BITS) && _FILE_OFFSET_BITS-0 == 64 && defined(Z_LFS64)
#  define Z_WANT64
#endif

#if !defined(SEEK_SET) && !defined(Z_SOLO)
#  define SEEK_SET        0
#  define SEEK_CUR        1
#  define SEEK_END        2
#endif

#ifndef z_off_t
#  define z_off_t long
#endif

#if !defined(_WIN32) && defined(Z_LARGE64)
#  define z_off64_t off64_t
#else
#  if defined(_WIN32) && !defined(__GNUC__) && !defined(Z_SOLO)
#    define z_off64_t __int64
#  else
#    define z_off64_t z_off_t
#  endif
#endif

#if defined(__MVS__)
#endif

#endif

#ifdef __cplusplus
extern "C" {
#endif

#define ZLIB_VERSION "1.2.7"
#define ZLIB_VERNUM 0x1270
#define ZLIB_VER_MAJOR 1
#define ZLIB_VER_MINOR 2
#define ZLIB_VER_REVISION 7
#define ZLIB_VER_SUBREVISION 0

typedef voidpf (*alloc_func) (voidpf opaque, uInt items, uInt size);
typedef void   (*free_func)  (voidpf opaque, voidpf address);

struct internal_state;

typedef struct z_stream_s {
    z_const Bytef *next_in;
    uInt     avail_in;
    uLong    total_in;

    Bytef    *next_out;
    uInt     avail_out;
    uLong    total_out;

    z_const char *msg;
    struct internal_state FAR *state;

    alloc_func zalloc;
    free_func  zfree;
    voidpf     opaque;

    int     data_type;
    uLong   adler;
    uLong   reserved;
} z_stream;

typedef z_stream FAR *z_streamp;

typedef struct gz_header_s {
    int     text;
    uLong   time;
    int     xflags;
    int     os;
    Bytef   *extra;
    uInt    extra_len;
    uInt    extra_max;
    Bytef   *name;
    uInt    name_max;
    Bytef   *comment;
    uInt    comm_max;
    int     hcrc;
    int     done;
} gz_header;

typedef gz_header FAR *gz_headerp;

#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH    2
#define Z_FULL_FLUSH    3
#define Z_FINISH        4
#define Z_BLOCK         5
#define Z_TREES         6

#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_ERRNO        (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR   (-3)
#define Z_MEM_ERROR    (-4)
#define Z_BUF_ERROR    (-5)
#define Z_VERSION_ERROR (-6)

#define Z_NO_COMPRESSION         0
#define Z_BEST_SPEED             1
#define Z_BEST_COMPRESSION       9
#define Z_DEFAULT_COMPRESSION  (-1)

#define Z_FILTERED            1
#define Z_HUFFMAN_ONLY        2
#define Z_RLE                 3
#define Z_FIXED               4
#define Z_DEFAULT_STRATEGY    0

#define Z_BINARY   0
#define Z_TEXT     1
#define Z_ASCII    Z_TEXT
#define Z_UNKNOWN  2

#define Z_DEFLATED   8

#define Z_NULL  0

#define zlib_version zlibVersion()

ZEXTERN const char * ZEXPORT zlibVersion (void);

ZEXTERN int ZEXPORT deflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT deflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT inflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT inflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT deflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT deflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT deflateReset (z_streamp strm);

ZEXTERN int ZEXPORT deflateParams (z_streamp strm,
                                      int level,
                                      int strategy);

ZEXTERN int ZEXPORT deflateTune (z_streamp strm,
                                    int good_length,
                                    int max_lazy,
                                    int nice_length,
                                    int max_chain);

ZEXTERN uLong ZEXPORT deflateBound (z_streamp strm,
                                       uLong sourceLen);

ZEXTERN int ZEXPORT deflatePending (z_streamp strm,
                                       unsigned *pending,
                                       int *bits);

ZEXTERN int ZEXPORT deflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN int ZEXPORT deflateSetHeader (z_streamp strm,
                                         gz_headerp head);

ZEXTERN int ZEXPORT inflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT inflateSync (z_streamp strm);

ZEXTERN int ZEXPORT inflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT inflateReset (z_streamp strm);

ZEXTERN int ZEXPORT inflateReset2 (z_streamp strm,
                                      int windowBits);

ZEXTERN int ZEXPORT inflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN long ZEXPORT inflateMark (z_streamp strm);

ZEXTERN int ZEXPORT inflateGetHeader (z_streamp strm,
                                         gz_headerp head);

typedef unsigned (*in_func) (void FAR *, unsigned char FAR * FAR *);
typedef int (*out_func) (void FAR *, unsigned char FAR *, unsigned);

ZEXTERN int ZEXPORT inflateBack (z_streamp strm,
                                    in_func in, void FAR *in_desc,
                                    out_func out, void FAR *out_desc);

ZEXTERN int ZEXPORT inflateBackEnd (z_streamp strm);

ZEXTERN uLong ZEXPORT zlibCompileFlags (void);

ZEXTERN int ZEXPORT compress (Bytef *dest,   uLongf *destLen,
                                 const Bytef *source, uLong sourceLen);

ZEXTERN int ZEXPORT compress2 (Bytef *dest,   uLongf *destLen,
                                  const Bytef *source, uLong sourceLen,
                                  int level);

ZEXTERN uLong ZEXPORT compressBound (uLong sourceLen);

ZEXTERN int ZEXPORT uncompress (Bytef *dest,   uLongf *destLen,
                                   const Bytef *source, uLong sourceLen);

typedef struct gzFile_s *gzFile;

ZEXTERN gzFile ZEXPORT gzdopen (int fd, const char *mode);

ZEXTERN int ZEXPORT gzbuffer (gzFile file, unsigned size);

ZEXTERN int ZEXPORT gzsetparams (gzFile file, int level, int strategy);

ZEXTERN int ZEXPORT gzread (gzFile file, voidp buf, unsigned len);

ZEXTERN int ZEXPORT gzwrite (gzFile file,
                                voidpc buf, unsigned len);

ZEXTERN int ZEXPORTVA gzprintf Z_ARG((gzFile file, const char *format, ...));

ZEXTERN int ZEXPORT gzputs (gzFile file, const char *s);

ZEXTERN char * ZEXPORT gzgets (gzFile file, char *buf, int len);

ZEXTERN int ZEXPORT gzputc (gzFile file, int c);

ZEXTERN int ZEXPORT gzgetc (gzFile file);

ZEXTERN int ZEXPORT gzungetc (int c, gzFile file);

ZEXTERN int ZEXPORT gzflush (gzFile file, int flush);

ZEXTERN int ZEXPORT    gzrewind (gzFile file);

ZEXTERN int ZEXPORT gzeof (gzFile file);

ZEXTERN int ZEXPORT gzdirect (gzFile file);

ZEXTERN int ZEXPORT    gzclose (gzFile file);

ZEXTERN int ZEXPORT gzclose_r (gzFile file);
ZEXTERN int ZEXPORT gzclose_w (gzFile file);

ZEXTERN const char * ZEXPORT gzerror (gzFile file, int *errnum);

ZEXTERN void ZEXPORT gzclearerr (gzFile file);

ZEXTERN uLong ZEXPORT adler32 (uLong adler, const Bytef *buf, uInt len);

ZEXTERN uLong ZEXPORT crc32   (uLong crc, const Bytef *buf, uInt len);

ZEXTERN int ZEXPORT deflateInit_ (z_streamp strm, int level,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateInit_ (z_streamp strm,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT deflateInit2_ (z_streamp strm, int  level, int  method,
                                      int windowBits, int memLevel,
                                      int strategy, const char *version,
                                      int stream_size);
ZEXTERN int ZEXPORT inflateInit2_ (z_streamp strm, int  windowBits,
                                      const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateBackInit_ (z_streamp strm, int windowBits,
                                         unsigned char FAR *window,
                                         const char *version,
                                         int stream_size);
#define deflateInit(strm, level) deflateInit_((strm), (level), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit(strm) inflateInit_((strm), ZLIB_VERSION, (int)sizeof(z_stream))
#define deflateInit2(strm, level, method, windowBits, memLevel, strategy) deflateInit2_((strm),(level),(method),(windowBits),(memLevel), (strategy), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit2(strm, windowBits) inflateInit2_((strm), (windowBits), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateBackInit(strm, windowBits, window) inflateBackInit_((strm), (windowBits), (window), ZLIB_VERSION, (int)sizeof(z_stream))

struct gzFile_s {
    unsigned have;
    unsigned char *next;
    z_off64_t pos;
};
ZEXTERN int ZEXPORT gzgetc_ (gzFile file);
#ifdef Z_PREFIX_SET
#  undef z_gzgetc
#  define z_gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#else
#  define gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#endif

#ifdef Z_LARGE64
   ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
   ZEXTERN z_off64_t ZEXPORT gzseek64 (gzFile, z_off64_t, int);
   ZEXTERN z_off64_t ZEXPORT gztell64 (gzFile);
   ZEXTERN z_off64_t ZEXPORT gzoffset64 (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off64_t);
   ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off64_t);
#endif

#if !defined(ZLIB_INTERNAL) && defined(Z_WANT64)
#  ifdef Z_PREFIX_SET
#    define z_gzopen z_gzopen64
#    define z_gzseek z_gzseek64
#    define z_gztell z_gztell64
#    define z_gzoffset z_gzoffset64
#    define z_adler32_combine z_adler32_combine64
#    define z_crc32_combine z_crc32_combine64
#  else
#    define gzopen gzopen64
#    define gzseek gzseek64
#    define gztell gztell64
#    define gzoffset gzoffset64
#    define adler32_combine adler32_combine64
#    define crc32_combine crc32_combine64
#  endif
#  ifndef Z_LARGE64
     ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
     ZEXTERN z_off_t ZEXPORT gzseek64 (gzFile, z_off_t, int);
     ZEXTERN z_off_t ZEXPORT gztell64 (gzFile);
     ZEXTERN z_off_t ZEXPORT gzoffset64 (gzFile);
     ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
     ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#  endif
#else
   ZEXTERN gzFile ZEXPORT gzopen (const char *, const char *);
   ZEXTERN z_off_t ZEXPORT gzseek (gzFile, z_off_t, int);
   ZEXTERN z_off_t ZEXPORT gztell (gzFile);
   ZEXTERN z_off_t ZEXPORT gzoffset (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine (uLong, uLong, z_off_t);
   ZEXTERN uLong ZEXPORT crc32_combine (uLong, uLong, z_off_t);
#endif

#if !defined(ZUTIL_H) && !defined(NO_DUMMY_DECL)
    struct internal_state {int dummy;};
#endif

ZEXTERN const char   * ZEXPORT zError           (int);
ZEXTERN int            ZEXPORT inflateSyncPoint (z_streamp);
ZEXTERN const z_crc_t FAR * ZEXPORT get_crc_table    (void);
ZEXTERN int            ZEXPORT inflateUndermine (z_streamp, int);
ZEXTERN int            ZEXPORT inflateResetKeep (z_streamp);
ZEXTERN int            ZEXPORT deflateResetKeep (z_streamp);
#if defined(_WIN32) && !defined(Z_SOLO)
ZEXTERN gzFile         ZEXPORT gzopen_w (const wchar_t *path,
                                            const char *mode);
#endif

#ifdef __cplusplus
}
#endif

#endif

#if defined(STDC) && !defined(Z_SOLO)
#  if !(defined(_WIN32_WCE) && defined(_MSC_VER))
#  endif
#endif

#ifndef local
#  define local static
#endif

typedef unsigned char  uch;
typedef uch FAR uchf;
typedef unsigned short ush;
typedef ush FAR ushf;
typedef unsigned long  ulg;

extern const char * const z_errmsg[10];

#define ERR_MSG(err) z_errmsg[Z_NEED_DICT-(err)]

#define ERR_RETURN(strm,err) return (strm->msg = (char*)ERR_MSG(err), (err))

#ifndef DEF_WBITS
#  define DEF_WBITS MAX_WBITS
#endif

#if MAX_MEM_LEVEL >= 8
#  define DEF_MEM_LEVEL 8
#else
#  define DEF_MEM_LEVEL  MAX_MEM_LEVEL
#endif

#define STORED_BLOCK 0
#define STATIC_TREES 1
#define DYN_TREES    2

#define MIN_MATCH  3
#define MAX_MATCH  258

#define PRESET_DICT 0x20

#if defined(MSDOS) || (defined(WINDOWS) && !defined(WIN32))
#  define OS_CODE  0x00
#    if defined(__TURBOC__) || defined(__BORLANDC__)
#      if (__STDC__ == 1) && (defined(__LARGE__) || defined(__COMPACT__))

         void _Cdecl farfree( void *block );
         void *_Cdecl farmalloc( unsigned long nbytes );
#      else
#      endif
#    else
#    endif
#endif

#ifdef AMIGA
#  define OS_CODE  0x01
#endif

#if defined(VAXC) || defined(VMS)
#  define OS_CODE  0x02
#  define F_OPEN(name, mode) fopen((name), (mode), "mbc=60", "ctx=stm", "rfm=fix", "mrs=512")
#endif

#if defined(ATARI) || defined(atarist)
#  define OS_CODE  0x05
#endif

#ifdef OS2
#  define OS_CODE  0x06
#  if defined(M_I86) && !defined(Z_SOLO)
#  endif
#endif

#if defined(MACOS) || defined(TARGET_OS_MAC)
#  define OS_CODE  0x07
#    if defined(__MWERKS__) && __dest_os != __be_os && __dest_os != __win32_os
#    else
#      ifndef fdopen
#        define fdopen(fd,mode) NULL
#      endif
#    endif
#endif

#ifdef TOPS20
#  define OS_CODE  0x0a
#endif

#ifdef WIN32
#  ifndef __CYGWIN__
#    define OS_CODE  0x0b
#  endif
#endif

#ifdef __50SERIES
#  define OS_CODE  0x0f
#endif

#if defined(_BEOS_) || defined(RISCOS)
#  define fdopen(fd,mode) NULL
#endif

#if (defined(_MSC_VER) && (_MSC_VER > 600)) && !defined __INTERIX
#  if defined(_WIN32_WCE)
#    define fdopen(fd,mode) NULL
#    ifndef _PTRDIFF_T_DEFINED
       typedef int ptrdiff_t;
#      define _PTRDIFF_T_DEFINED
#    endif
#  else
#    define fdopen(fd,type)  _fdopen(fd,type)
#  endif
#endif

#if defined(__BORLANDC__) && !defined(MSDOS)
#endif

#if !defined(_WIN32) && (!defined(_LARGEFILE64_SOURCE) || _LFS64_LARGEFILE-0 == 0)
    ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
    ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#endif

#ifndef OS_CODE
#  define OS_CODE  0x03
#endif

#ifndef F_OPEN
#  define F_OPEN(name, mode) fopen((name), (mode))
#endif

#if defined(pyr) || defined(Z_SOLO)
#  define NO_MEMCPY
#endif
#if defined(SMALL_MEDIUM) && !defined(_MSC_VER) && !defined(__SC__)

#  define NO_MEMCPY
#endif
#if defined(STDC) && !defined(HAVE_MEMCPY) && !defined(NO_MEMCPY)
#  define HAVE_MEMCPY
#endif
#ifdef HAVE_MEMCPY
#  ifdef SMALL_MEDIUM
#    define zmemcpy _fmemcpy
#    define zmemcmp _fmemcmp
#    define zmemzero(dest, len) _fmemset(dest, 0, len)
#  else
#    define zmemcpy memcpy
#    define zmemcmp memcmp
#    define zmemzero(dest, len) memset(dest, 0, len)
#  endif
#else
   void ZLIB_INTERNAL zmemcpy (Bytef* dest, const Bytef* source, uInt len);
   int ZLIB_INTERNAL zmemcmp (const Bytef* s1, const Bytef* s2, uInt len);
   void ZLIB_INTERNAL zmemzero (Bytef* dest, uInt len);
#endif

#  define Assert(cond,msg)
#  define Trace(x)
#  define Tracev(x)
#  define Tracevv(x)
#  define Tracec(c,x)
#  define Tracecv(c,x)

   voidpf ZLIB_INTERNAL zcalloc (voidpf opaque, unsigned items,
                                    unsigned size);
   void ZLIB_INTERNAL zcfree  (voidpf opaque, voidpf ptr);

#define ZALLOC(strm, items, size) (*((strm)->zalloc))((strm)->opaque, (items), (size))
#define ZFREE(strm, addr)  (*((strm)->zfree))((strm)->opaque, (voidpf)(addr))
#define TRY_FREE(s, p) {if (p) ZFREE(s, p);}

#define ZSWAP32(q) ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

#endif

#  define GZIP

#define LENGTH_CODES 29

#define LITERALS  256

#define L_CODES (LITERALS+1+LENGTH_CODES)

#define D_CODES   30

#define BL_CODES  19

#define HEAP_SIZE (2*L_CODES+1)

#define MAX_BITS 15

#define Buf_size 16

#define INIT_STATE    42
#define EXTRA_STATE   69
#define NAME_STATE    73
#define COMMENT_STATE 91
#define HCRC_STATE   103
#define BUSY_STATE   113
#define FINISH_STATE 666

typedef struct ct_data_s {
    union {
        ush  freq;
        ush  code;
    } fc;
    union {
        ush  dad;
        ush  len;
    } dl;
} FAR ct_data;

#define Freq fc.freq
#define Code fc.code
#define Dad  dl.dad
#define Len  dl.len

typedef struct static_tree_desc_s  static_tree_desc;

typedef struct tree_desc_s {
    ct_data *dyn_tree;
    int     max_code;
    static_tree_desc *stat_desc;
} FAR tree_desc;

typedef ush Pos;
typedef Pos FAR Posf;
typedef unsigned IPos;

typedef struct internal_state {
    z_streamp strm;
    int   status;
    Bytef *pending_buf;
    ulg   pending_buf_size;
    Bytef *pending_out;
    uInt   pending;
    int   wrap;
    gz_headerp  gzhead;
    uInt   gzindex;
    Byte  method;
    int   last_flush;

    uInt  w_size;
    uInt  w_bits;
    uInt  w_mask;

    Bytef *window;

    ulg window_size;

    Posf *prev;

    Posf *head;

    uInt  ins_h;
    uInt  hash_size;
    uInt  hash_bits;
    uInt  hash_mask;

    uInt  hash_shift;

    long block_start;

    uInt match_length;
    IPos prev_match;
    int match_available;
    uInt strstart;
    uInt match_start;
    uInt lookahead;

    uInt prev_length;

    uInt max_chain_length;

    uInt max_lazy_match;

#   define max_insert_length  max_lazy_match

    int level;
    int strategy;

    uInt good_match;

    int nice_match;

    struct ct_data_s dyn_ltree[HEAP_SIZE];
    struct ct_data_s dyn_dtree[2*D_CODES+1];
    struct ct_data_s bl_tree[2*BL_CODES+1];

    struct tree_desc_s l_desc;
    struct tree_desc_s d_desc;
    struct tree_desc_s bl_desc;

    ush bl_count[MAX_BITS+1];

    int heap[2*L_CODES+1];
    int heap_len;
    int heap_max;

    uch depth[2*L_CODES+1];

    uchf *l_buf;

    uInt  lit_bufsize;

    uInt last_lit;

    ushf *d_buf;

    ulg opt_len;
    ulg static_len;
    uInt matches;
    uInt insert;

    ush bi_buf;

    int bi_valid;

    ulg high_water;

} FAR deflate_state;

#define put_byte(s, c) {s->pending_buf[s->pending++] = (c);}

#define MIN_LOOKAHEAD (MAX_MATCH+MIN_MATCH+1)

#define MAX_DIST(s)  ((s)->w_size-MIN_LOOKAHEAD)

#define WIN_INIT MAX_MATCH

void ZLIB_INTERNAL _tr_init (deflate_state *s);
int ZLIB_INTERNAL _tr_tally (deflate_state *s, unsigned dist, unsigned lc);
void ZLIB_INTERNAL _tr_flush_block (deflate_state *s, charf *buf,
                        ulg stored_len, int last);
void ZLIB_INTERNAL _tr_flush_bits (deflate_state *s);
void ZLIB_INTERNAL _tr_align (deflate_state *s);
void ZLIB_INTERNAL tr_stored_block (deflate_state *s, charf *buf,
                        ulg stored_len, int last);

#define d_code(dist) ((dist) < 256 ? dist_code[dist] : dist_code[256+((dist)>>7)])

#if defined(GEN_TREES_H) || !defined(STDC)
  extern uch ZLIB_INTERNAL length_code[];
  extern uch ZLIB_INTERNAL dist_code[];
#else
  extern const uch ZLIB_INTERNAL length_code[];
  extern const uch ZLIB_INTERNAL dist_code[];
#endif

# define _tr_tally_lit(s, c, flush) { uch cc = (c); s->d_buf[s->last_lit] = 0; s->l_buf[s->last_lit++] = cc; s->dyn_ltree[cc].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }
# define _tr_tally_dist(s, distance, length, flush) { uch len = (length); ush dist = (distance); s->d_buf[s->last_lit] = dist; s->l_buf[s->last_lit++] = len; dist--; s->dyn_ltree[length_code[len]+LITERALS+1].Freq++; s->dyn_dtree[d_code(dist)].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }

#endif

#define MAX_BL_BITS 7

#define END_BLOCK 256

#define REP_3_6      16

#define REPZ_3_10    17

#define REPZ_11_138  18

extern const int extra_lbits[LENGTH_CODES];

extern const int extra_dbits[D_CODES];

local const int extra_blbits[BL_CODES]
   = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,3,7};

extern const uch bl_order[BL_CODES];

#define DIST_CODE_LEN  512

#if defined(GEN_TREES_H) || !defined(STDC)

extern ct_data static_ltree_2[L_CODES+2];

extern ct_data static_dtree[D_CODES];

extern uch dist_code[DIST_CODE_LEN];

extern uch length_code[MAX_MATCH-MIN_MATCH+1];

extern int base_length[LENGTH_CODES];

extern int base_dist[D_CODES];

#else

extern const ct_data static_ltree_2[L_CODES+2];

extern const ct_data static_dtree[D_CODES];

extern const uch ZLIB_INTERNAL dist_code[DIST_CODE_LEN];

extern const uch ZLIB_INTERNAL length_code[MAX_MATCH-MIN_MATCH+1];

extern const int base_length[LENGTH_CODES];

extern const int base_dist[D_CODES];

#endif

struct static_tree_desc_s {
    const ct_data *static_tree;
    const intf *extra_bits;
    int     extra_base;
    int     elems;
    int     max_length;
};

extern static_tree_desc  static_l_desc;

extern static_tree_desc  static_d_desc;

extern static_tree_desc  static_bl_desc;

local void tr_static_init (void);
void init_block_2     (deflate_state *s);
void pqdownheap_2     (deflate_state *s, ct_data *tree, int k);
void gen_bitlen     (deflate_state *s, tree_desc *desc);
local void gen_codes      (ct_data *tree, int max_code, ushf *bl_count);
void build_tree_2     (deflate_state *s, tree_desc *desc);
void scan_tree_2      (deflate_state *s, ct_data *tree, int max_code);
void send_tree_internal_state_ct_data_s_int      (deflate_state *s, ct_data *tree, int max_code);
int  build_bl_tree_2  (deflate_state *s);
void send_all_trees_internal_state_int_int_int (deflate_state *s, int lcodes, int dcodes,
                              int blcodes);
void compress_block_2 (deflate_state *s, ct_data *ltree,
                              ct_data *dtree);
int  detect_data_type_2 (deflate_state *s);
local unsigned bi_reverse (unsigned value, int length);
local void bi_windup      (deflate_state *s);
void bi_flush_2       (deflate_state *s);
void copy_block_2     (deflate_state *s, charf *buf, unsigned len,
                              int header);

#  define send_code(s, c, tree) send_bits(s, tree[c].Code, tree[c].Len)

#define put_short(s, w) { put_byte(s, (uch)((w) & 0xff)); put_byte(s, (uch)((ush)(w) >> 8)); }

#define send_bits(s, value, length) { int len = length; if (s->bi_valid > (int)Buf_size - len) { int val = value; s->bi_buf |= (ush)val << s->bi_valid; put_short(s, s->bi_buf); s->bi_buf = (ush)val >> (Buf_size - s->bi_valid); s->bi_valid += len - Buf_size; } else { s->bi_buf |= (ush)(value) << s->bi_valid; s->bi_valid += len; } }

local void tr_static_init(void)
{
#if defined(GEN_TREES_H) || !defined(STDC)
    static int static_init_done = 0;
    int n;
    int bits;
    int length;
    int code;
    int dist;
    ush bl_count[MAX_BITS+1];

    if (static_init_done) return;

#ifdef NO_INIT_GLOBAL_POINTERS
extern static_l_desc.static_tree;
extern static_l_desc.extra_bits;
extern static_d_desc.static_tree;
extern static_d_desc.extra_bits;
extern static_bl_desc.extra_bits;
#endif

    length = 0;
    for (code = 0; code < LENGTH_CODES-1; code++) {
extern base_length[code];
        for (n = 0; n < (1<<extra_lbits[code]); n++) {
            length_code[length++] = (uch)code;
        }
    }
    Assert (length == 256, "tr_static_init: length != 256");

    length_code[length-1] = (uch)code;

    dist = 0;
    for (code = 0 ; code < 16; code++) {
extern base_dist[code];
        for (n = 0; n < (1<<extra_dbits[code]); n++) {
            dist_code[dist++] = (uch)code;
        }
    }
    Assert (dist == 256, "tr_static_init: dist != 256");
    dist >>= 7;
    for ( ; code < D_CODES; code++) {
extern base_dist[code];
        for (n = 0; n < (1<<(extra_dbits[code]-7)); n++) {
            dist_code[256 + dist++] = (uch)code;
        }
    }
    Assert (dist == 256, "tr_static_init: 256+dist != 512");

    for (bits = 0; bits <= MAX_BITS; bits++) bl_count[bits] = 0;
    n = 0;
    while (n <= 143) static_ltree_2[n++].Len = 8, bl_count[8]++;
    while (n <= 255) static_ltree_2[n++].Len = 9, bl_count[9]++;
    while (n <= 279) static_ltree_2[n++].Len = 7, bl_count[7]++;
    while (n <= 287) static_ltree_2[n++].Len = 8, bl_count[8]++;

    gen_codes((ct_data *)static_ltree_2, L_CODES+1, bl_count);

    for (n = 0; n < D_CODES; n++) {
extern static_dtree[n].Len;
        static_dtree[n].Code = bi_reverse((unsigned)n, 5);
    }
    static_init_done = 1;

#endif
}

#define SMALLEST 1

#define pqremove(s, tree, top) { top = s->heap[SMALLEST]; s->heap[SMALLEST] = s->heap[s->heap_len--]; pqdownheap_2(s, tree, SMALLEST); }

#define smaller(tree, n, m, depth) (tree[n].Freq < tree[m].Freq || (tree[n].Freq == tree[m].Freq && depth[n] <= depth[m]))

void gen_bitlen(deflate_state *s, tree_desc *desc)

{
    ct_data *tree        = desc->dyn_tree;
    int max_code         = desc->max_code;
    const ct_data *stree = desc->stat_desc->static_tree;
    const intf *extra    = desc->stat_desc->extra_bits;
    int base             = desc->stat_desc->extra_base;
    int max_length       = desc->stat_desc->max_length;
    int h;
    int n, m;
    int bits;
    int xbits;
    ush f;
    int overflow = 0;

    for (bits = 0; bits <= MAX_BITS; bits++) s->bl_count[bits] = 0;

    tree[s->heap[s->heap_max]].Len = 0;

    for (h = s->heap_max+1; h < HEAP_SIZE; h++) {
        n = s->heap[h];
        bits = tree[tree[n].Dad].Len + 1;
        if (bits > max_length) bits = max_length, overflow++;
        tree[n].Len = (ush)bits;

        if (n > max_code) continue;

        s->bl_count[bits]++;
        xbits = 0;
        if (n >= base) xbits = extra[n-base];
        f = tree[n].Freq;
        s->opt_len += (ulg)f * (bits + xbits);
        if (stree) s->static_len += (ulg)f * (stree[n].Len + xbits);
    }
    if (overflow == 0) return;

    Trace((stderr,"\nbit length overflow\n"));

    do {
        bits = max_length-1;
        while (s->bl_count[bits] == 0) bits--;
        s->bl_count[bits]--;
        s->bl_count[bits+1] += 2;
        s->bl_count[max_length]--;

        overflow -= 2;
    } while (overflow > 0);

    for (bits = max_length; bits != 0; bits--) {
        n = s->bl_count[bits];
        while (n != 0) {
            m = s->heap[--h];
            if (m > max_code) continue;
            if ((unsigned) tree[m].Len != (unsigned) bits) {
                Trace((stderr,"code %d bits %d->%d\n", m, tree[m].Len, bits));
                s->opt_len += ((long)bits - (long)tree[m].Len)
                              *(long)tree[m].Freq;
                tree[m].Len = (ush)bits;
            }
            n--;
        }
    }
}

local void gen_codes(ct_data *tree, int max_code, ushf *bl_count)
{
    ush next_code[MAX_BITS+1];
    ush code = 0;
    int bits;
    int n;

    for (bits = 1; bits <= MAX_BITS; bits++) {
        next_code[bits] = code = (code + bl_count[bits-1]) << 1;
    }

    Assert (code + bl_count[MAX_BITS]-1 == (1<<MAX_BITS)-1,
            "inconsistent bit counts");
    Tracev((stderr,"\ngen_codes: max_code %d ", max_code));

    for (n = 0;  n <= max_code; n++) {
        int len = tree[n].Len;
        if (len == 0) continue;

        tree[n].Code = bi_reverse(next_code[len]++, len);

        Tracecv(tree != static_ltree_2, (stderr,"\nn %3d %c l %2d c %4x (%x) ",
             n, (isgraph(n) ? n : ' '), len, tree[n].Code, next_code[len]-1));
    }
}

local unsigned bi_reverse(unsigned code, int len)
{
    register unsigned res = 0;
    do {
        res |= code & 1;
        code >>= 1, res <<= 1;
    } while (--len > 0);
    return res >> 1;
}

local void bi_windup(deflate_state *s)
{
    if (s->bi_valid > 8) {
        put_short(s, s->bi_buf);
    } else if (s->bi_valid > 0) {
        put_byte(s, (Byte)s->bi_buf);
    }
    s->bi_buf = 0;
    s->bi_valid = 0;
}
}   // namespace ns_gen_bitlen
#pragma pop_macro("Assert")
#pragma pop_macro("BL_CODES")
#pragma pop_macro("BUSY_STATE")
#pragma pop_macro("Buf_size")
#pragma pop_macro("Bytef")
#pragma pop_macro("COMMENT_STATE")
#pragma pop_macro("Code")
#pragma pop_macro("DEFLATE_H")
#pragma pop_macro("DEF_MEM_LEVEL")
#pragma pop_macro("DEF_WBITS")
#pragma pop_macro("DIST_CODE_LEN")
#pragma pop_macro("DYN_TREES")
#pragma pop_macro("D_CODES")
#pragma pop_macro("Dad")
#pragma pop_macro("END_BLOCK")
#pragma pop_macro("ERR_MSG")
#pragma pop_macro("ERR_RETURN")
#pragma pop_macro("EXTRA_STATE")
#pragma pop_macro("FAR")
#pragma pop_macro("FINISH_STATE")
#pragma pop_macro("F_OPEN")
#pragma pop_macro("Freq")
#pragma pop_macro("GZIP")
#pragma pop_macro("HAVE_MEMCPY")
#pragma pop_macro("HCRC_STATE")
#pragma pop_macro("HEAP_SIZE")
#pragma pop_macro("INIT_STATE")
#pragma pop_macro("LENGTH_CODES")
#pragma pop_macro("LITERALS")
#pragma pop_macro("L_CODES")
#pragma pop_macro("Len")
#pragma pop_macro("MAXSEG_64K")
#pragma pop_macro("MAX_BITS")
#pragma pop_macro("MAX_BL_BITS")
#pragma pop_macro("MAX_DIST")
#pragma pop_macro("MAX_MATCH")
#pragma pop_macro("MAX_MEM_LEVEL")
#pragma pop_macro("MAX_WBITS")
#pragma pop_macro("MIN_LOOKAHEAD")
#pragma pop_macro("MIN_MATCH")
#pragma pop_macro("MSDOS")
#pragma pop_macro("NAME_STATE")
#pragma pop_macro("NO_DUMMY_DECL")
#pragma pop_macro("NO_MEMCPY")
#pragma pop_macro("OS2")
#pragma pop_macro("OS_CODE")
#pragma pop_macro("PRESET_DICT")
#pragma pop_macro("REPZ_11_138")
#pragma pop_macro("REPZ_3_10")
#pragma pop_macro("REP_3_6")
#pragma pop_macro("SEEK_CUR")
#pragma pop_macro("SEEK_END")
#pragma pop_macro("SEEK_SET")
#pragma pop_macro("SMALLEST")
#pragma pop_macro("SMALL_MEDIUM")
#pragma pop_macro("STATIC_TREES")
#pragma pop_macro("STDC")
#pragma pop_macro("STDC99")
#pragma pop_macro("STORED_BLOCK")
#pragma pop_macro("SYS16BIT")
#pragma pop_macro("TRY_FREE")
#pragma pop_macro("Trace")
#pragma pop_macro("Tracec")
#pragma pop_macro("Tracecv")
#pragma pop_macro("Tracev")
#pragma pop_macro("Tracevv")
#pragma pop_macro("UNALIGNED_OK")
#pragma pop_macro("WIN32")
#pragma pop_macro("WINDOWS")
#pragma pop_macro("WIN_INIT")
#pragma pop_macro("ZALLOC")
#pragma pop_macro("ZCONF_H")
#pragma pop_macro("ZEXPORT")
#pragma pop_macro("ZEXPORTVA")
#pragma pop_macro("ZEXTERN")
#pragma pop_macro("ZFREE")
#pragma pop_macro("ZLIB_H")
#pragma pop_macro("ZLIB_INTERNAL")
#pragma pop_macro("ZLIB_VERNUM")
#pragma pop_macro("ZLIB_VERSION")
#pragma pop_macro("ZLIB_VER_MAJOR")
#pragma pop_macro("ZLIB_VER_MINOR")
#pragma pop_macro("ZLIB_VER_REVISION")
#pragma pop_macro("ZLIB_VER_SUBREVISION")
#pragma pop_macro("ZSWAP32")
#pragma pop_macro("ZUTIL_H")
#pragma pop_macro("Z_ARG")
#pragma pop_macro("Z_ASCII")
#pragma pop_macro("Z_BEST_COMPRESSION")
#pragma pop_macro("Z_BEST_SPEED")
#pragma pop_macro("Z_BINARY")
#pragma pop_macro("Z_BLOCK")
#pragma pop_macro("Z_BUF_ERROR")
#pragma pop_macro("Z_DATA_ERROR")
#pragma pop_macro("Z_DEFAULT_COMPRESSION")
#pragma pop_macro("Z_DEFAULT_STRATEGY")
#pragma pop_macro("Z_DEFLATED")
#pragma pop_macro("Z_ERRNO")
#pragma pop_macro("Z_FILTERED")
#pragma pop_macro("Z_FINISH")
#pragma pop_macro("Z_FIXED")
#pragma pop_macro("Z_FULL_FLUSH")
#pragma pop_macro("Z_HAVE_STDARG_H")
#pragma pop_macro("Z_HAVE_UNISTD_H")
#pragma pop_macro("Z_HUFFMAN_ONLY")
#pragma pop_macro("Z_LARGE64")
#pragma pop_macro("Z_LFS64")
#pragma pop_macro("Z_MEM_ERROR")
#pragma pop_macro("Z_NEED_DICT")
#pragma pop_macro("Z_NO_COMPRESSION")
#pragma pop_macro("Z_NO_FLUSH")
#pragma pop_macro("Z_NULL")
#pragma pop_macro("Z_OK")
#pragma pop_macro("Z_PARTIAL_FLUSH")
#pragma pop_macro("Z_RLE")
#pragma pop_macro("Z_STREAM_END")
#pragma pop_macro("Z_STREAM_ERROR")
#pragma pop_macro("Z_SYNC_FLUSH")
#pragma pop_macro("Z_TEXT")
#pragma pop_macro("Z_TREES")
#pragma pop_macro("Z_U4")
#pragma pop_macro("Z_UNKNOWN")
#pragma pop_macro("Z_VERSION_ERROR")
#pragma pop_macro("Z_WANT64")
#pragma pop_macro("_PTRDIFF_T_DEFINED")
#pragma pop_macro("_tr_tally_dist")
#pragma pop_macro("_tr_tally_lit")
#pragma pop_macro("adler32_combine")
#pragma pop_macro("const")
#pragma pop_macro("crc32_combine")
#pragma pop_macro("d_code")
#pragma pop_macro("deflateInit")
#pragma pop_macro("deflateInit2")
#pragma pop_macro("fdopen")
#pragma pop_macro("gzgetc")
#pragma pop_macro("gzoffset")
#pragma pop_macro("gzopen")
#pragma pop_macro("gzseek")
#pragma pop_macro("gztell")
#pragma pop_macro("inflateBackInit")
#pragma pop_macro("inflateInit")
#pragma pop_macro("inflateInit2")
#pragma pop_macro("local")
#pragma pop_macro("max_insert_length")
#pragma pop_macro("pqremove")
#pragma pop_macro("put_byte")
#pragma pop_macro("put_short")
#pragma pop_macro("send_bits")
#pragma pop_macro("send_code")
#pragma pop_macro("smaller")
#pragma pop_macro("z_adler32_combine")
#pragma pop_macro("z_const")
#pragma pop_macro("z_crc32_combine")
#pragma pop_macro("z_gzgetc")
#pragma pop_macro("z_gzoffset")
#pragma pop_macro("z_gzopen")
#pragma pop_macro("z_gzseek")
#pragma pop_macro("z_gztell")
#pragma pop_macro("z_off64_t")
#pragma pop_macro("z_off_t")
#pragma pop_macro("zlib_version")
#pragma pop_macro("zmemcmp")
#pragma pop_macro("zmemcpy")
#pragma pop_macro("zmemzero")
