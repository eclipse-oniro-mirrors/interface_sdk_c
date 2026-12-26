#ifndef	_GRP_H
#define	_GRP_H

#ifdef __cplusplus
extern "C" {
#endif

#include <features.h>

#define __NEED_size_t
#define __NEED_gid_t

#ifdef _GNU_SOURCE
#define __NEED_FILE
#endif

#include <bits/alltypes.h>

struct group {
	char *gr_name;
	char *gr_passwd;
	gid_t gr_gid;
	char **gr_mem;
};

struct group  *getgrgid(gid_t);
struct group  *getgrnam(const char *);

int getgrgid_r(gid_t, struct group *, char *, size_t, struct group **);
int getgrnam_r(const char *, struct group *, char *, size_t, struct group **);

#if defined(_XOPEN_SOURCE) || defined(_GNU_SOURCE) || defined(_BSD_SOURCE)
struct group  *getgrent(void);
void           endgrent(void);
void           setgrent(void);
/**
 * @brief Enumerates group database entries in a reentrant manner.
 *
 * This function sequentially enumerates the group database, returning one entry per call.
 * The caller must supply a buffer large enough to hold the parsed line data and the member
 * pointer array. Each successful call fills the caller-provided struct group with the next
 * group entry and sets *res to point to it. When the end of the database is reached, it
 * returns ENOENT and sets *res to NULL. Access to the shared internal file cursor is
 * serialized via an internal lock, but mixing this function with the non-reentrant getgrent(),
 * setgrent(), getgrgid(), or getgrnam() is strictly prohibited.
 * When musl_extended_function is enabled, after exhausting /etc/group, enumeration continues
 * from /etc/group_ext.
 *
 * @param gr [out] Caller-provided struct group to be filled with the next entry. Must not be NULL.
 * @param buf [out] Caller-provided buffer for string data and the member pointer array. Must not be NULL.
 * @param size [in] Size of buf in bytes.
 * @param res [out] Set to gr on success, or NULL on failure (including ENOENT, ERANGE, and ESPIPE).
 * @return <ul>
 *     <li>0 on success.</li>
 *     <li>ENOENT when the end of the database is reached, or the database cannot be opened.</li>
 *     <li>ERANGE when the supplied buffer is too small; retry with a larger buffer.</li>
 *     <li>ESPIPE when the file position could not be saved or restored during an ERANGE retry.</li>
 *     <li>ENOMEM when an internal data structure allocation fails.</li>
 *     <li>A raw errno value (e.g., EIO, EBADF) when a stream error occurs while reading /etc/group.</li>
 *     </ul>
 * @since 26.1.0
 */
int getgrent_r(struct group *gr, char *buf, size_t size, struct group **res);
#endif

#if defined(_GNU_SOURCE) || defined(_BSD_SOURCE)
int getgrouplist(const char *, gid_t, gid_t *, int *);
int setgroups(size_t, const gid_t *);
int initgroups(const char *, gid_t);
#endif

#ifdef __cplusplus
}
#endif

#endif
