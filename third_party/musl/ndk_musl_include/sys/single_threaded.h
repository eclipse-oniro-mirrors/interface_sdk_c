/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * @addtogroup MuslSingleThreaded
 * @{
 *
 * @brief Provides the single-threaded status indicator of the C library.
 * @since 26.1.0
 */

/**
 * @file single_threaded.h
 * @brief Declares the global flag indicating whether the process is single-threaded.
 * @syscap SystemCapability.Base
 * @include <sys/single_threaded.h>
 * @library libc.so
 * @kit CStandardLibrary
 * @since 26.1.0
 */

#ifndef _SYS_SINGLE_THREADED_H
#define _SYS_SINGLE_THREADED_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Indicates whether the process is currently running in single-threaded mode.
 *
 * This variable is initialized to 1 at process start, meaning the process is single-threaded.
 * When the first thread is created via pthread_create(), the C library sets this variable to 0
 * to indicate that the process has become multi-threaded. This is a plain char assignment
 * without atomic instructions or memory barriers. Once flipped to 0, the value never reverts
 * to 1 for the remainder of the process lifetime, even if all additional threads later exit.
 *
 * Applications may read this variable at runtime to perform single-threaded optimizations,
 * for example, skipping locking on data structures that are only accessed from a single
 * thread while the process remains single-threaded. Since the transition is one-way (1 to 0),
 * a value of 1 read in the absence of concurrent pthread_create() indicates that no additional
 * threads have been created; however, once the value is observed as 0, the process must be
 * treated as multi-threaded for the rest of its lifetime.
 *
 * @since 26.1.0
 */
extern char __libc_single_threaded;

#ifdef __cplusplus
}
#endif

#endif

/** @} */

