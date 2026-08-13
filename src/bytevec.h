#ifndef BYTEVEC_H
#define BYTEVEC_H

#define __STDC_WANT_IEC_60559_TYPES_EXT__

#include <float.h>

#include "fmgr.h"
#include "utils/palloc.h"

#if PG_VERSION_NUM < 190000
#include "storage/shmem.h"		/* for add_size()/mul_size() in some versions */
#endif

/* We use two types of dispatching: intrinsics and target_clones */
/* TODO Move to better place */
#ifndef DISABLE_DISPATCH
/* Only enable for more recent compilers to keep build process simple */
#if defined(__x86_64__) && defined(__GNUC__) && __GNUC__ >= 9
#define USE_DISPATCH
#elif defined(__x86_64__) && defined(__clang_major__) && __clang_major__ >= 7
#define USE_DISPATCH
#elif defined(_M_AMD64) && defined(_MSC_VER) && _MSC_VER >= 1920
#define USE_DISPATCH
#endif
#endif

/* target_clones requires glibc */
#if defined(USE_DISPATCH) && defined(__gnu_linux__) && defined(__has_attribute)
/* Use separate line for portability */
#if __has_attribute(target_clones)
#define USE_TARGET_CLONES
#endif
#endif

/* Apple clang check needed for universal binaries on Mac */
#if defined(USE_DISPATCH) && (defined(HAVE__GET_CPUID) || defined(__apple_build_version__))
#define USE__GET_CPUID
#endif

#if defined(USE_DISPATCH)
#define BYTEVEC_DISPATCH
#endif

#define BYTEVEC_MAX_DIM 16000

#define BYTEVEC_SIZE(_dim)	add_size(offsetof(HalfVector, x), mul_size(sizeof(uint8), _dim))
#define DatumGetByteVector(x)	((ByteVector *) PG_DETOAST_DATUM(x))
#define PG_GETARG_BYTEVEC_P(x)	DatumGetByteVector(PG_GETARG_DATUM(x))
#define PG_RETURN_BYTEVEC_P(x)	PG_RETURN_POINTER(x)

typedef struct ByteVector
{
	int32		vl_len_;		/* varlena header (do not touch directly!) */
	int16		dim;			/* number of dimensions */
	int16		unused;			/* reserved for future use, always zero */
	half		x[FLEXIBLE_ARRAY_MEMBER];
}			ByteVector;

HalfVector *InitByteVector(int dim);

#endif
