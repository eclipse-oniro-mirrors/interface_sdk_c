#ifndef _WCHAR_H
#define _WCHAR_H

#ifdef __cplusplus
extern "C" {
#endif

#include <features.h>

#define __NEED_FILE
#define __NEED___isoc_va_list
#define __NEED_size_t
#define __NEED_wchar_t
#define __NEED_wint_t
#define __NEED_mbstate_t

#if __STDC_VERSION__ < 201112L
#define __NEED_struct__IO_FILE
#endif

#if defined(_POSIX_SOURCE) || defined(_POSIX_C_SOURCE) \
 || defined(_XOPEN_SOURCE) || defined(_GNU_SOURCE) || defined(_BSD_SOURCE)
#define __NEED_locale_t
#define __NEED_va_list
#endif

#if defined(_XOPEN_SOURCE) || defined(_GNU_SOURCE) || defined(_BSD_SOURCE)
#define __NEED_wctype_t
#endif

#include <bits/alltypes.h>

#if L'\0'-1 > 0
#define WCHAR_MAX (0xffffffffu+L'\0')
#define WCHAR_MIN (0+L'\0')
#else
#define WCHAR_MAX (0x7fffffff+L'\0')
#define WCHAR_MIN (-1-0x7fffffff+L'\0')
#endif

#ifdef __cplusplus
#define NULL 0L
#else
#define NULL ((void*)0)
#endif

#undef WEOF
#define WEOF 0xffffffffU

wchar_t *wcscpy (wchar_t *__restrict, const wchar_t *__restrict);
wchar_t *wcsncpy (wchar_t *__restrict, const wchar_t *__restrict, size_t);

wchar_t *wcscat (wchar_t *__restrict, const wchar_t *__restrict);
wchar_t *wcsncat (wchar_t *__restrict, const wchar_t *__restrict, size_t);

int wcscmp (const wchar_t *, const wchar_t *);
int wcsncmp (const wchar_t *, const wchar_t *, size_t);

int wcscoll(const wchar_t *, const wchar_t *);
size_t wcsxfrm (wchar_t *__restrict, const wchar_t *__restrict, size_t);

wchar_t *wcschr (const wchar_t *, wchar_t);
wchar_t *wcsrchr (const wchar_t *, wchar_t);

size_t wcscspn (const wchar_t *, const wchar_t *);
size_t wcsspn (const wchar_t *, const wchar_t *);
wchar_t *wcspbrk (const wchar_t *, const wchar_t *);

wchar_t *wcstok (wchar_t *__restrict, const wchar_t *__restrict, wchar_t **__restrict);

size_t wcslen (const wchar_t *);

wchar_t *wcsstr (const wchar_t *__restrict, const wchar_t *__restrict);
wchar_t *wcswcs (const wchar_t *, const wchar_t *);

wchar_t *wmemchr (const wchar_t *, wchar_t, size_t);
int wmemcmp (const wchar_t *, const wchar_t *, size_t);
wchar_t *wmemcpy (wchar_t *__restrict, const wchar_t *__restrict, size_t);
wchar_t *wmemmove (wchar_t *, const wchar_t *, size_t);
wchar_t *wmemset (wchar_t *, wchar_t, size_t);

wint_t btowc (int);
int wctob (wint_t);

int mbsinit (const mbstate_t *);
size_t mbrtowc (wchar_t *__restrict, const char *__restrict, size_t, mbstate_t *__restrict);
size_t wcrtomb (char *__restrict, wchar_t, mbstate_t *__restrict);

size_t mbrlen (const char *__restrict, size_t, mbstate_t *__restrict);

size_t mbsrtowcs (wchar_t *__restrict, const char **__restrict, size_t, mbstate_t *__restrict);
size_t wcsrtombs (char *__restrict, const wchar_t **__restrict, size_t, mbstate_t *__restrict);

float wcstof (const wchar_t *__restrict, wchar_t **__restrict);
double wcstod (const wchar_t *__restrict, wchar_t **__restrict);
long double wcstold (const wchar_t *__restrict, wchar_t **__restrict);

long wcstol (const wchar_t *__restrict, wchar_t **__restrict, int);
unsigned long wcstoul (const wchar_t *__restrict, wchar_t **__restrict, int);

long long wcstoll (const wchar_t *__restrict, wchar_t **__restrict, int);
unsigned long long wcstoull (const wchar_t *__restrict, wchar_t **__restrict, int);

/**
 * @brief Enables redirection of the ordinary names in this header to the C23 entry points.
 *
 * Define _OHOS_ISOC23_CONVERSION_SOURCE before including any header to enable
 * redirection. Defining it as 0 also enables redirection. Without it, ordinary
 * names keep their legacy behavior. _GNU_SOURCE, _ALL_SOURCE, _ISOC23_SOURCE,
 * _ISOC2X_SOURCE and C2x/C23 language modes do not enable this redirection.
 * Explicit __isoc23_* calls do not require this macro.
 *
 * @since 26.1.0
 */

/**
 * @brief Converts a wide string to long with C23 binary-prefix support.
 *
 * Skips leading whitespace and accepts an optional sign. Base 0 detects decimal,
 * leading-zero octal, and 0x/0X hexadecimal input. Base 16 also accepts 0x/0X.
 * Base 0 or 2 also accepts 0b/0B followed by a binary digit. Conversion stops at
 * the first character outside the selected base. An incomplete prefix such as
 * 0b converts the leading zero and leaves the prefix letter unconsumed.
 *
 * @param nptr [in] Readable, null-terminated wide input string. Must not be NULL.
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
long __isoc23_wcstol (const wchar_t *__restrict nptr, wchar_t **__restrict endptr, int base);

/**
 * @brief Converts a wide string to unsigned long with C23 binary-prefix support.
 *
 * Skips leading whitespace and accepts an optional sign. Base 0 detects decimal,
 * leading-zero octal, and 0x/0X hexadecimal input. Base 16 also accepts 0x/0X.
 * Base 0 or 2 also accepts 0b/0B followed by a binary digit. Conversion stops at
 * the first character outside the selected base. An incomplete prefix such as
 * 0b converts the leading zero and leaves the prefix letter unconsumed.
 * A leading minus sign negates a representable magnitude in unsigned arithmetic.
 *
 * @param nptr [in] Readable, null-terminated wide input string. Must not be NULL.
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
unsigned long __isoc23_wcstoul (const wchar_t *__restrict nptr, wchar_t **__restrict endptr, int base);

/**
 * @brief Converts a wide string to long long with C23 binary-prefix support.
 *
 * Skips leading whitespace and accepts an optional sign. Base 0 detects decimal,
 * leading-zero octal, and 0x/0X hexadecimal input. Base 16 also accepts 0x/0X.
 * Base 0 or 2 also accepts 0b/0B followed by a binary digit. Conversion stops at
 * the first character outside the selected base. An incomplete prefix such as
 * 0b converts the leading zero and leaves the prefix letter unconsumed.
 *
 * @param nptr [in] Readable, null-terminated wide input string. Must not be NULL.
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
long long __isoc23_wcstoll (const wchar_t *__restrict nptr, wchar_t **__restrict endptr, int base);

/**
 * @brief Converts a wide string to unsigned long long with C23 binary-prefix support.
 *
 * Skips leading whitespace and accepts an optional sign. Base 0 detects decimal,
 * leading-zero octal, and 0x/0X hexadecimal input. Base 16 also accepts 0x/0X.
 * Base 0 or 2 also accepts 0b/0B followed by a binary digit. Conversion stops at
 * the first character outside the selected base. An incomplete prefix such as
 * 0b converts the leading zero and leaves the prefix letter unconsumed.
 * A leading minus sign negates a representable magnitude in unsigned arithmetic.
 *
 * @param nptr [in] Readable, null-terminated wide input string. Must not be NULL.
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
unsigned long long __isoc23_wcstoull (const wchar_t *__restrict nptr, wchar_t **__restrict endptr, int base);

#ifdef _OHOS_ISOC23_CONVERSION_SOURCE
__REDIR(wcstol, __isoc23_wcstol);
__REDIR(wcstoul, __isoc23_wcstoul);
__REDIR(wcstoll, __isoc23_wcstoll);
__REDIR(wcstoull, __isoc23_wcstoull);
#endif

int fwide (FILE *, int);


int wprintf (const wchar_t *__restrict, ...);
int fwprintf (FILE *__restrict, const wchar_t *__restrict, ...);
int swprintf (wchar_t *__restrict, size_t, const wchar_t *__restrict, ...);

int vwprintf (const wchar_t *__restrict, __isoc_va_list);
int vfwprintf (FILE *__restrict, const wchar_t *__restrict, __isoc_va_list);
int vswprintf (wchar_t *__restrict, size_t, const wchar_t *__restrict, __isoc_va_list);

int wscanf (const wchar_t *__restrict, ...);
int fwscanf (FILE *__restrict, const wchar_t *__restrict, ...);
int swscanf (const wchar_t *__restrict, const wchar_t *__restrict, ...);

/**
 * @brief Reads formatted input from a wide string with C23 scanning extensions.
 *
 * Supports binary input with %b and 0b/0B prefixes with %i, plus the wN and wfN
 * length modifiers for integer conversions and %n, where N is 8, 16, 32, or 64.
 * Use the matching integer type from <stdint.h> for each destination. A field
 * width must fit in int. Assignment suppression and %n do not increase the return count.
 * The m modifier allocates output for c, s, or [; release assigned buffers with free().
 * Field widths and %n count wide input characters. Without l, c, s, and [ convert
 * to multibyte output; the field width does not bound its size in bytes.
 * Earlier assignments remain valid on a later failure; an encoding error may leave
 * partial output. Destination values must be representable in their requested types.
 *
 * @param s [in] Readable, null-terminated wide input string. Must not be NULL.
 * @param format [in] Readable, null-terminated wide format string. Must not be NULL.
 * @param ... [out] Destination pointers required by format. Each must be non-NULL,
 *     correctly typed, and point to enough writable storage, including any required
 *     terminator. For m conversions, provide the appropriate pointer-to-pointer.
 * @return <ul>
 *     <li>The number of counted assignments, possibly 0 for a matching failure. A positive
 *     count does not imply that errno is unchanged or that every conversion succeeded.</li>
 *     <li>EOF for input exhaustion or an input-processing failure before any counted assignment.</li>
 *     <li>The count so far if invalid wN/wfN usage or an excessive field width occurs; errno is
 *     set to EINVAL. Encoding and allocation failures can set EILSEQ and ENOMEM; numeric range
 *     errors can set ERANGE.</li>
 *     </ul>
 * @since 26.1.0
 */
int __isoc23_swscanf (const wchar_t *__restrict s, const wchar_t *__restrict format, ...);

/** wscanf, fwscanf and all v-prefixed wide scanning functions retain legacy behavior. */
#ifdef _OHOS_ISOC23_CONVERSION_SOURCE
__REDIR(swscanf, __isoc23_swscanf);
#endif

int vwscanf (const wchar_t *__restrict, __isoc_va_list);
int vfwscanf (FILE *__restrict, const wchar_t *__restrict, __isoc_va_list);
int vswscanf (const wchar_t *__restrict, const wchar_t *__restrict, __isoc_va_list);

wint_t fgetwc (FILE *);
wint_t getwc (FILE *);
wint_t getwchar (void);

wint_t fputwc (wchar_t, FILE *);
wint_t putwc (wchar_t, FILE *);
wint_t putwchar (wchar_t);

wchar_t *fgetws (wchar_t *__restrict, int, FILE *__restrict);
int fputws (const wchar_t *__restrict, FILE *__restrict);

wint_t ungetwc (wint_t, FILE *);

struct tm;
size_t wcsftime (wchar_t *__restrict, size_t, const wchar_t *__restrict, const struct tm *__restrict);

#undef iswdigit

#if defined(_GNU_SOURCE) || defined(_BSD_SOURCE)
size_t wcsftime_l (wchar_t *__restrict, size_t, const wchar_t *__restrict, const struct tm *__restrict, locale_t);

/**
 * @brief converts the input string const wchar_t * to a double-precision value
 * @param const wchar_t * Null-terminated string to convert
 * @param wchar_t ** Pointer to character that stops scan
 * @param locale_t The locale to use
 * @return double-precision value converted from the input string
 * @since 12
 */
double wcstod_l (const wchar_t *__restrict, wchar_t **__restrict, locale_t);
#endif

#if defined(_POSIX_SOURCE) || defined(_POSIX_C_SOURCE) \
 || defined(_XOPEN_SOURCE) || defined(_GNU_SOURCE)  || defined(_BSD_SOURCE)
FILE *open_wmemstream(wchar_t **, size_t *);
size_t mbsnrtowcs(wchar_t *__restrict, const char **__restrict, size_t, size_t, mbstate_t *__restrict);
size_t wcsnrtombs(char *__restrict, const wchar_t **__restrict, size_t, size_t, mbstate_t *__restrict);
wchar_t *wcsdup(const wchar_t *);
size_t wcsnlen (const wchar_t *, size_t);
wchar_t *wcpcpy (wchar_t *__restrict, const wchar_t *__restrict);
wchar_t *wcpncpy (wchar_t *__restrict, const wchar_t *__restrict, size_t);
int wcscasecmp(const wchar_t *, const wchar_t *);
int wcscasecmp_l(const wchar_t *, const wchar_t *, locale_t);
int wcsncasecmp(const wchar_t *, const wchar_t *, size_t);
int wcsncasecmp_l(const wchar_t *, const wchar_t *, size_t, locale_t);
int wcscoll_l(const wchar_t *, const wchar_t *, locale_t);
size_t wcsxfrm_l(wchar_t *__restrict, const wchar_t *__restrict, size_t, locale_t);
#endif

#if defined(_XOPEN_SOURCE) || defined(_GNU_SOURCE) || defined(_BSD_SOURCE)
int wcwidth (wchar_t);
int wcswidth (const wchar_t *, size_t);
int       iswalnum(wint_t);
int       iswalpha(wint_t);
int       iswblank(wint_t);
int       iswcntrl(wint_t);
int       iswdigit(wint_t);
int       iswgraph(wint_t);
int       iswlower(wint_t);
int       iswprint(wint_t);
int       iswpunct(wint_t);
int       iswspace(wint_t);
int       iswupper(wint_t);
int       iswxdigit(wint_t);
int       iswctype(wint_t, wctype_t);
wint_t    towlower(wint_t);
wint_t    towupper(wint_t);
wctype_t  wctype(const char *);

#ifndef __cplusplus
#undef iswdigit
#define iswdigit(a) (0 ? iswdigit(a) : ((unsigned)(a)-'0') < 10)
#endif
#endif

#ifdef __cplusplus
}
#endif

#endif
