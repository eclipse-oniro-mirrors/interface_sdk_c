#ifndef _PWD_H
#define _PWD_H

#ifdef __cplusplus
extern "C" {
#endif

#include <features.h>

#define __NEED_size_t
#define __NEED_uid_t
#define __NEED_gid_t

#ifdef _GNU_SOURCE
#define __NEED_FILE
#endif

#include <bits/alltypes.h>

struct passwd {
	char *pw_name;
	char *pw_passwd;
	uid_t pw_uid;
	gid_t pw_gid;
	char *pw_gecos;
	char *pw_dir;
	char *pw_shell;
};

#if defined(_XOPEN_SOURCE) || defined(_GNU_SOURCE) || defined(_BSD_SOURCE)
void setpwent (void);
void endpwent (void);
struct passwd *getpwent (void);
#endif

struct passwd *getpwuid (uid_t);
struct passwd *getpwnam (const char *);
int getpwuid_r (uid_t, struct passwd *, char *, size_t, struct passwd **);
int getpwnam_r (const char *, struct passwd *, char *, size_t, struct passwd **);

#ifdef _GNU_SOURCE
/**
 * @brief Reads the next passwd entry from a stream in a reentrant manner.
 *
 * This function reads the next passwd entry from the given stream and stores the result in
 * the caller-provided struct passwd. The caller must supply a buffer large enough to hold the
 * parsed string data. This function is the reentrant counterpart of fgetpwent().
 *
 * @param f [in] Stream to read from. Must be a valid FILE pointer opened for reading. Must not be NULL.
 * @param pw [out] Caller-provided struct passwd to be filled with the parsed entry. Must not be NULL.
 * @param buf [out] Caller-provided buffer for string data. Must not be NULL.
 * @param size [in] Size of buf in bytes.
 * @param res [out] Set to pw on success, or NULL on failure (including ENOENT and ERANGE).
 * @return <ul>
 *     <li>0 on success.</li>
 *     <li>ENOENT when the end of the stream is reached.</li>
 *     <li>ERANGE when the supplied buffer is too small; the entry has already been consumed,
 *     so retrying reads the next entry.</li>
 *     <li>ENOMEM when an internal data structure allocation fails.</li>
 *     <li>A raw errno value (e.g., EIO, EBADF) when a stream error occurs while reading the stream.</li>
 *     </ul>
 * @since 26.1.0
 */
int fgetpwent_r(FILE *f, struct passwd *pw, char *buf, size_t size, struct passwd **res);
#endif

#if defined(_GNU_SOURCE) || defined(_XOPEN_SOURCE)
/**
 * @brief Enumerates the passwd database entries in a reentrant manner.
 *
 * This function sequentially enumerates the passwd database, returning one entry per call.
 * The caller must supply a buffer large enough to hold the parsed string data. Each successful
 * call fills the caller-provided struct passwd with the next passwd entry. When the end of
 * the database is reached, it returns ENOENT and sets *res to NULL. Access to the shared
 * internal file cursor is serialized via an internal lock, but mixing this function with the
 * non-reentrant getpwent(), setpwent(), getpwuid(), or getpwnam() is strictly prohibited.
 * When musl_extended_function is enabled, after exhausting /etc/passwd, enumeration continues
 * from /etc/passwd_ext.
 *
 * @param pw [out] Caller-provided struct passwd to be filled with the next entry. Must not be NULL.
 * @param buf [out] Caller-provided buffer for string data. Must not be NULL.
 * @param size [in] Size of buf in bytes.
 * @param res [out] Set to pw on success, or NULL on failure (including ENOENT, ERANGE, and ESPIPE).
 * @return <ul>
 *     <li>0 on success.</li>
 *     <li>ENOENT when the end of the database is reached, or the database cannot be opened.</li>
 *     <li>ERANGE when the supplied buffer is too small; retry with a larger buffer.</li>
 *     <li>ESPIPE when the file position could not be saved or restored during an ERANGE retry.</li>
 *     <li>ENOMEM when an internal data structure allocation fails.</li>
 *     <li>A raw errno value (e.g., EIO, EBADF) when a stream error occurs while reading /etc/passwd.</li>
 *     </ul>
 * @since 26.1.0
 */
int getpwent_r(struct passwd *pw, char *buf, size_t size, struct passwd **res);
#endif

#ifdef __cplusplus
}
#endif

#endif
