#ifndef _STDLIB_H
#define _STDLIB_H

#ifdef __cplusplus
extern "C" {
#endif

#include <features.h>

#ifdef __cplusplus
#define NULL 0L
#else
#define NULL ((void*)0)
#endif

#define __NEED_size_t
#define __NEED_wchar_t

#if defined(_GNU_SOURCE) || defined(_BSD_SOURCE)
/**
 * @brief Requests the int32_t definition required by struct random_data.
 * @since 26.1.0
 */
#define __NEED_int32_t
#endif

#include <bits/alltypes.h>

int atoi (const char *);
long atol (const char *);
long long atoll (const char *);
double atof (const char *);

float strtof (const char *__restrict, char **__restrict);
double strtod (const char *__restrict, char **__restrict);
long double strtold (const char *__restrict, char **__restrict);

long strtol (const char *__restrict, char **__restrict, int);
unsigned long strtoul (const char *__restrict, char **__restrict, int);
long long strtoll (const char *__restrict, char **__restrict, int);
unsigned long long strtoull (const char *__restrict, char **__restrict, int);

/**
 * @brief Converts a string to long with C23 binary-prefix support.
 *
 * Define _OHOS_ISOC23_CONVERSION_SOURCE before including any header to enable
 * redirection of the ordinary names in this header to the C23 entry points.
 * Defining it as 0 also enables redirection. Without it, ordinary names keep
 * their legacy behavior. _GNU_SOURCE, _ALL_SOURCE, _ISOC23_SOURCE,
 * _ISOC2X_SOURCE and C2x/C23 language modes do not enable this redirection.
 * Explicit __isoc23_* calls do not require this macro.
 *
 * Skips leading whitespace and accepts an optional sign. Base 0 detects decimal,
 * leading-zero octal, and 0x/0X hexadecimal input. Base 16 also accepts 0x/0X.
 * Base 0 or 2 also accepts 0b/0B followed by a binary digit. Conversion stops at
 * the first character outside the selected base. An incomplete prefix such as
 * 0b converts the leading zero and leaves the prefix letter unconsumed.
 *
 * @param nptr [in] Readable, null-terminated input string. Must not be NULL.
 * @param endptr [out] May be NULL. Otherwise, points to writable pointer storage that
 *     receives the first unconverted character, or nptr if no conversion is performed.
 * @param base [in] Numeric base: 0 for automatic detection, or an integer from 2 to 36.
 * @return <ul>
 *     <li>The converted value on success. Successful conversions leave errno unchanged.</li>
 *     <li>0 if no initial digit can be converted. errno is set to EINVAL.</li>
 *     <li>LONG_MIN or LONG_MAX, according to the sign, on overflow. errno is set to ERANGE.</li>
 *     </ul>
 * @since 26.1.0
 */
long __isoc23_strtol (const char *__restrict nptr, char **__restrict endptr, int base);

/**
 * @brief Converts a string to unsigned long with C23 binary-prefix support.
 *
 * Skips leading whitespace and accepts an optional sign. Base 0 detects decimal,
 * leading-zero octal, and 0x/0X hexadecimal input. Base 16 also accepts 0x/0X.
 * Base 0 or 2 also accepts 0b/0B followed by a binary digit. Conversion stops at
 * the first character outside the selected base. An incomplete prefix such as
 * 0b converts the leading zero and leaves the prefix letter unconsumed.
 * A leading minus sign negates a representable magnitude in unsigned arithmetic.
 *
 * @param nptr [in] Readable, null-terminated input string. Must not be NULL.
 * @param endptr [out] May be NULL. Otherwise, points to writable pointer storage that
 *     receives the first unconverted character, or nptr if no conversion is performed.
 * @param base [in] Numeric base: 0 for automatic detection, or an integer from 2 to 36.
 * @return <ul>
 *     <li>The converted value on success. Successful conversions leave errno unchanged.</li>
 *     <li>0 if no initial digit can be converted. errno is set to EINVAL.</li>
 *     <li>ULONG_MAX on overflow. errno is set to ERANGE.</li>
 *     </ul>
 * @since 26.1.0
 */
unsigned long __isoc23_strtoul (const char *__restrict nptr, char **__restrict endptr, int base);

/**
 * @brief Converts a string to long long with C23 binary-prefix support.
 *
 * Skips leading whitespace and accepts an optional sign. Base 0 detects decimal,
 * leading-zero octal, and 0x/0X hexadecimal input. Base 16 also accepts 0x/0X.
 * Base 0 or 2 also accepts 0b/0B followed by a binary digit. Conversion stops at
 * the first character outside the selected base. An incomplete prefix such as
 * 0b converts the leading zero and leaves the prefix letter unconsumed.
 *
 * @param nptr [in] Readable, null-terminated input string. Must not be NULL.
 * @param endptr [out] May be NULL. Otherwise, points to writable pointer storage that
 *     receives the first unconverted character, or nptr if no conversion is performed.
 * @param base [in] Numeric base: 0 for automatic detection, or an integer from 2 to 36.
 * @return <ul>
 *     <li>The converted value on success. Successful conversions leave errno unchanged.</li>
 *     <li>0 if no initial digit can be converted. errno is set to EINVAL.</li>
 *     <li>LLONG_MIN or LLONG_MAX, according to the sign, on overflow. errno is set to ERANGE.</li>
 *     </ul>
 * @since 26.1.0
 */
long long __isoc23_strtoll (const char *__restrict nptr, char **__restrict endptr, int base);

/**
 * @brief Converts a string to unsigned long long with C23 binary-prefix support.
 *
 * Skips leading whitespace and accepts an optional sign. Base 0 detects decimal,
 * leading-zero octal, and 0x/0X hexadecimal input. Base 16 also accepts 0x/0X.
 * Base 0 or 2 also accepts 0b/0B followed by a binary digit. Conversion stops at
 * the first character outside the selected base. An incomplete prefix such as
 * 0b converts the leading zero and leaves the prefix letter unconsumed.
 * A leading minus sign negates a representable magnitude in unsigned arithmetic.
 *
 * @param nptr [in] Readable, null-terminated input string. Must not be NULL.
 * @param endptr [out] May be NULL. Otherwise, points to writable pointer storage that
 *     receives the first unconverted character, or nptr if no conversion is performed.
 * @param base [in] Numeric base: 0 for automatic detection, or an integer from 2 to 36.
 * @return <ul>
 *     <li>The converted value on success. Successful conversions leave errno unchanged.</li>
 *     <li>0 if no initial digit can be converted. errno is set to EINVAL.</li>
 *     <li>ULLONG_MAX on overflow. errno is set to ERANGE.</li>
 *     </ul>
 * @since 26.1.0
 */
unsigned long long __isoc23_strtoull (const char *__restrict nptr, char **__restrict endptr, int base);

#ifdef _OHOS_ISOC23_CONVERSION_SOURCE
__REDIR(strtol, __isoc23_strtol);
__REDIR(strtoul, __isoc23_strtoul);
__REDIR(strtoll, __isoc23_strtoll);
__REDIR(strtoull, __isoc23_strtoull);
#endif

int rand (void);
void srand (unsigned);

void *malloc (size_t);
void *calloc (size_t, size_t);
void *realloc (void *, size_t);
void free (void *);
void *aligned_alloc(size_t, size_t);

_Noreturn void abort (void);
int atexit (void (*) (void));
_Noreturn void exit (int);
_Noreturn void _Exit (int);
int at_quick_exit (void (*) (void));
_Noreturn void quick_exit (int);

char *getenv (const char *);

int system (const char *);

void *bsearch (const void *, const void *, size_t, size_t, int (*)(const void *, const void *));
void qsort (void *, size_t, size_t, int (*)(const void *, const void *));

int abs (int);
long labs (long);
long long llabs (long long);

typedef struct { int quot, rem; } div_t;
typedef struct { long quot, rem; } ldiv_t;
typedef struct { long long quot, rem; } lldiv_t;

div_t div (int, int);
ldiv_t ldiv (long, long);
lldiv_t lldiv (long long, long long);

int mblen (const char *, size_t);
int mbtowc (wchar_t *__restrict, const char *__restrict, size_t);
int wctomb (char *, wchar_t);
size_t mbstowcs (wchar_t *__restrict, const char *__restrict, size_t);
size_t wcstombs (char *__restrict, const wchar_t *__restrict, size_t);

unsigned int arc4random(void);
unsigned int arc4random_uniform(unsigned int);
void arc4random_buf(void *, size_t);

#define EXIT_FAILURE 1
#define EXIT_SUCCESS 0

size_t __ctype_get_mb_cur_max(void);
#define MB_CUR_MAX (__ctype_get_mb_cur_max())

#define RAND_MAX (0x7fffffff)


#if defined(_POSIX_SOURCE) || defined(_POSIX_C_SOURCE) \
 || defined(_XOPEN_SOURCE) || defined(_GNU_SOURCE) \
 || defined(_BSD_SOURCE)

#define WNOHANG    1
#define WUNTRACED  2

#define WEXITSTATUS(s) (((s) & 0xff00) >> 8)
#define WTERMSIG(s) ((s) & 0x7f)
#define WSTOPSIG(s) WEXITSTATUS(s)
#define WIFEXITED(s) (!WTERMSIG(s))
#define WIFSTOPPED(s) ((short)((((s)&0xffff)*0x10001)>>8) > 0x7f00)
#define WIFSIGNALED(s) (((s)&0xffff)-1U < 0xffu)

int posix_memalign (void **, size_t, size_t);
int setenv (const char *, const char *, int);
int unsetenv (const char *);
int mkstemp (char *);
int mkostemp (char *, int);
char *mkdtemp (char *);
int getsubopt (char **, char *const *, char **);
int rand_r (unsigned *);

#endif


#if defined(_XOPEN_SOURCE) || defined(_GNU_SOURCE) \
 || defined(_BSD_SOURCE)
char *realpath (const char *__restrict, char *__restrict);
long int random (void);
void srandom (unsigned int);
char *initstate (unsigned int, char *, size_t);
char *setstate (char *);
int putenv (char *);
int posix_openpt (int);
int grantpt (int);
int unlockpt (int);
char *ptsname (int);
double drand48 (void);
double erand48 (unsigned short [3]);
long int lrand48 (void);
long int nrand48 (unsigned short [3]);
long mrand48 (void);
long jrand48 (unsigned short [3]);
void srand48 (long);
unsigned short *seed48 (unsigned short [3]);
void lcong48 (unsigned short [7]);
#endif

#if defined(_GNU_SOURCE) || defined(_BSD_SOURCE)
#include <alloca.h>

/**
 * @brief Represents the state context of a reentrant pseudo-random number generator.
 *
 * @since 26.1.0
 */
struct random_data {
	int32_t *fptr;
	int32_t *rptr;
	int32_t *state;
	int rand_type;
	int rand_deg;
	int rand_sep;
	int32_t *end_ptr;
};

/**
 * @brief Generates a pseudo-random number using a caller-owned generator.
 *
 * The generator described by buf must first be initialized by initstate_r(). This function
 * updates the context and its state buffer in place without using the global generator.
 *
 * @param buf [in,out] Generator context initialized by initstate_r(). Cannot be NULL.
 * @param result [out] Receives the generated value in the range [0, 2147483647]. Cannot be NULL.
 * @return <ul>
 *     <li>0 if the operation is successful.</li>
 *     <li>-1 if buf or result is NULL, or buf is not initialized. errno is set to EINVAL.</li>
 *     </ul>
 * @since 26.1.0
 */
int random_r (struct random_data *__restrict buf, int32_t *__restrict result);

/**
 * @brief Reseeds an initialized reentrant pseudo-random number generator.
 *
 * Resets the state of a context previously initialized by initstate_r() and restarts the
 * sequence from the beginning, preserving the buffer and its capacity tier.
 *
 * @param seed [in] New seed value. A seed of 0 is equivalent to 1.
 * @param buf [in,out] Generator context initialized by initstate_r(). Cannot be NULL.
 * @return <ul>
 *     <li>0 if the operation is successful.</li>
 *     <li>-1 if buf is NULL, not initialized, or has an invalid generator type. errno is not set.</li>
 *     </ul>
 * @since 26.1.0
 */
int srandom_r (unsigned seed, struct random_data *buf);

/**
 * @brief Initializes a reentrant pseudo-random number generator in caller-owned memory.
 *
 * The buffer pointed to by state is prepared for use by random_r() and srandom_r(). Before the
 * first call, set buf->state to NULL or zero-initialize the whole context. A seed of 0 is
 * treated as 1. The generator is selected by size: 8 to 31 bytes selects a linear congruential
 * generator, while 32 bytes or more selects an additive feedback generator.
 *
 * @param seed [in] Seed value. A seed of 0 is treated as 1.
 * @param state [out] Caller-owned buffer used to hold the generator state. Cannot be NULL.
 * @param size [in] Size of state in bytes, including a four-byte metadata header. Must be at least 8.
 * @param buf [in,out] Generator context. On success it records pointers into state.
 * @return <ul>
 *     <li>0 if the operation is successful.</li>
 *     <li>-1 if buf or state is NULL, or size is less than 8. errno is set to EINVAL.</li>
 *     </ul>
 * @since 26.1.0
 */
int initstate_r (unsigned seed, char *__restrict state, size_t size, struct random_data *__restrict buf);

char *mktemp (char *);
int mkstemps (char *, int);
int mkostemps (char *, int, int);
void *valloc (size_t);
void *memalign(size_t, size_t);
int getloadavg(double *, int);
int clearenv(void);

/**
 * @brief Determines whether the response to a yes/no question is affirmative or negative.
 *
 * The response is matched against the locale's YESEXPR and NOEXPR regular expressions, as
 * obtained from nl_langinfo().
 *
 * @param response [in] NUL-terminated response string. Passing NULL results in undefined behavior.
 * @return <ul>
 *     <li>1 if the response is affirmative.</li>
 *     <li>0 if the response is negative.</li>
 *     <li>-1 if the response is undetermined or the pattern cannot be compiled. errno is not
 *     used to report failures; however, the internal regular-expression engine may modify errno.</li>
 *     </ul>
 * @since 26.1.0
 */
int rpmatch(const char *response);

#define WCOREDUMP(s) ((s) & 0x80)
#define WIFCONTINUED(s) ((s) == 0xffff)
#endif

#ifdef _GNU_SOURCE
int ptsname_r(int, char *, size_t);
struct __locale_struct;
float strtof_l(const char *__restrict, char **__restrict, struct __locale_struct *);
double strtod_l(const char *__restrict, char **__restrict, struct __locale_struct *);
long double strtold_l(const char *__restrict, char **__restrict, struct __locale_struct *);

/**
 * @brief Converts a string to long using legacy integer parsing.
 *
 * Skips leading whitespace and accepts an optional sign. Base 0 detects decimal,
 * leading-zero octal, and 0x/0X hexadecimal input. Base 16 also accepts 0x/0X.
 * Binary prefixes 0b/0B are not recognized, even when
 * _OHOS_ISOC23_CONVERSION_SOURCE is defined.
 * Requires _GNU_SOURCE. The locale argument is ignored; parsing is identical to
 * strtol(). No locale object is modified or retained.
 *
 * @param nptr [in] Readable, null-terminated input string. Must not be NULL.
 * @param endptr [out] May be NULL. Otherwise, points to writable pointer storage that
 *     receives the first unconverted character, or nptr if no conversion is performed.
 * @param base [in] Numeric base: 0 for automatic detection, or an integer from 2 to 36.
 * @param loc [in] Ignored locale handle. NULL and LC_GLOBAL_LOCALE are accepted by
 *     this implementation; this behavior is not portable to other C libraries.
 * @return <ul>
 *     <li>The converted value on success. Successful conversions leave errno unchanged.</li>
 *     <li>0 if no initial digit can be converted. errno is set to EINVAL.</li>
 *     <li>LONG_MIN or LONG_MAX, according to the sign, on overflow. errno is set to ERANGE.</li>
 *     </ul>
 * @since 26.1.0
 */
long strtol_l(const char *__restrict nptr, char **__restrict endptr, int base, struct __locale_struct *loc);

/**
 * @brief Converts a string to long long with C23 binary-prefix support.
 *
 * Skips leading whitespace and accepts an optional sign. Base 0 detects decimal,
 * leading-zero octal, and 0x/0X hexadecimal input. Base 16 also accepts 0x/0X.
 * Base 0 or 2 also accepts 0b/0B followed by a binary digit. Conversion stops at
 * the first character outside the selected base. An incomplete prefix such as
 * 0b converts the leading zero and leaves the prefix letter unconsumed.
 * Requires _GNU_SOURCE. The locale argument is ignored; parsing is identical to
 * __isoc23_strtoll(). No locale object is modified or retained.
 *
 * @param nptr [in] Readable, null-terminated input string. Must not be NULL.
 * @param endptr [out] May be NULL. Otherwise, points to writable pointer storage that
 *     receives the first unconverted character, or nptr if no conversion is performed.
 * @param base [in] Numeric base: 0 for automatic detection, or an integer from 2 to 36.
 * @param loc [in] Ignored locale handle. NULL and LC_GLOBAL_LOCALE are accepted by
 *     this implementation; this behavior is not portable to other C libraries.
 * @return <ul>
 *     <li>The converted value on success. Successful conversions leave errno unchanged.</li>
 *     <li>0 if no initial digit can be converted. errno is set to EINVAL.</li>
 *     <li>LLONG_MIN or LLONG_MAX, according to the sign, on overflow. errno is set to ERANGE.</li>
 *     </ul>
 * @since 26.1.0
 */
long long __isoc23_strtoll_l(const char *__restrict nptr, char **__restrict endptr, int base, struct __locale_struct *loc);

/**
 * @brief Converts a string to unsigned long long with C23 binary-prefix support.
 *
 * Skips leading whitespace and accepts an optional sign. Base 0 detects decimal,
 * leading-zero octal, and 0x/0X hexadecimal input. Base 16 also accepts 0x/0X.
 * Base 0 or 2 also accepts 0b/0B followed by a binary digit. Conversion stops at
 * the first character outside the selected base. An incomplete prefix such as
 * 0b converts the leading zero and leaves the prefix letter unconsumed.
 * A leading minus sign negates a representable magnitude in unsigned arithmetic.
 * Requires _GNU_SOURCE. The locale argument is ignored; parsing is identical to
 * __isoc23_strtoull(). No locale object is modified or retained.
 *
 * @param nptr [in] Readable, null-terminated input string. Must not be NULL.
 * @param endptr [out] May be NULL. Otherwise, points to writable pointer storage that
 *     receives the first unconverted character, or nptr if no conversion is performed.
 * @param base [in] Numeric base: 0 for automatic detection, or an integer from 2 to 36.
 * @param loc [in] Ignored locale handle. NULL and LC_GLOBAL_LOCALE are accepted by
 *     this implementation; this behavior is not portable to other C libraries.
 * @return <ul>
 *     <li>The converted value on success. Successful conversions leave errno unchanged.</li>
 *     <li>0 if no initial digit can be converted. errno is set to EINVAL.</li>
 *     <li>ULLONG_MAX on overflow. errno is set to ERANGE.</li>
 *     </ul>
 * @since 26.1.0
 */
unsigned long long __isoc23_strtoull_l(const char *__restrict nptr, char **__restrict endptr, int base, struct __locale_struct *loc);

#if defined(_OHOS_ISOC23_CONVERSION_SOURCE) && !defined(__cplusplus)
/**
 * @brief Calls __isoc23_strtoll_l() through the ordinary C function name.
 *
 * Available only in C with both _GNU_SOURCE and _OHOS_ISOC23_CONVERSION_SOURCE
 * defined before including any header. Parameters and results are identical to
 * __isoc23_strtoll_l(). C++ callers must use the explicit C23 entry point.
 *
 * @param nptr [in] Readable, null-terminated input string. Must not be NULL.
 * @param endptr [out] May be NULL; otherwise receives the first unconverted
 *     character, or nptr when no conversion is performed.
 * @param base [in] Numeric base: 0, or an integer from 2 to 36.
 * @param loc [in] Ignored locale handle. NULL and LC_GLOBAL_LOCALE are accepted.
 * @return The result of __isoc23_strtoll_l(), including its errno behavior.
 * @since 26.1.0
 */
long long strtoll_l(const char *__restrict nptr, char **__restrict endptr, int base, struct __locale_struct *loc);
/**
 * @brief Calls __isoc23_strtoull_l() through the ordinary C function name.
 *
 * Available only in C with both _GNU_SOURCE and _OHOS_ISOC23_CONVERSION_SOURCE
 * defined before including any header. Parameters and results are identical to
 * __isoc23_strtoull_l(). C++ callers must use the explicit C23 entry point.
 *
 * @param nptr [in] Readable, null-terminated input string. Must not be NULL.
 * @param endptr [out] May be NULL; otherwise receives the first unconverted
 *     character, or nptr when no conversion is performed.
 * @param base [in] Numeric base: 0, or an integer from 2 to 36.
 * @param loc [in] Ignored locale handle. NULL and LC_GLOBAL_LOCALE are accepted.
 * @return The result of __isoc23_strtoull_l(), including its errno behavior.
 * @since 26.1.0
 */
unsigned long long strtoull_l(const char *__restrict nptr, char **__restrict endptr, int base, struct __locale_struct *loc);
__REDIR(strtoll_l, __isoc23_strtoll_l);
__REDIR(strtoull_l, __isoc23_strtoull_l);
#endif
#endif

#if defined(_LARGEFILE64_SOURCE) || defined(_GNU_SOURCE)
#define mkstemp64 mkstemp
#define mkostemp64 mkostemp
#if defined(_GNU_SOURCE) || defined(_BSD_SOURCE)
#define mkstemps64 mkstemps
#define mkostemps64 mkostemps
#endif
#endif

#include <fortify/stdlib.h>

#ifdef __cplusplus
}
#endif

#endif
