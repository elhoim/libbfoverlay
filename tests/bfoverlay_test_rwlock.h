/*
 * Functions to hook the POSIX thread read/write lock functions for testing
 *
 * Copyright (C) 2020-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#if !defined( _BFOVERLAY_TEST_RWLOCK_H )
#define _BFOVERLAY_TEST_RWLOCK_H

#include <common.h>

#include "bfoverlay_test_function_hooks.h"

#if defined( __cplusplus )
extern "C" {
#endif

/* The read/write lock tests have the same requirements as the function hooks
 */
#if defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) && defined( HAVE_MULTI_THREAD_SUPPORT ) && defined( HAVE_PTHREAD_H ) && defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

#define HAVE_BFOVERLAY_TEST_RWLOCK	1

#endif

#if defined( HAVE_BFOVERLAY_TEST_RWLOCK )

extern int bfoverlay_test_pthread_rwlock_destroy_attempts_before_fail;

extern int bfoverlay_test_pthread_rwlock_init_attempts_before_fail;

extern int bfoverlay_test_pthread_rwlock_rdlock_attempts_before_fail;

extern int bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail;

extern int bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail;

#endif /* defined( HAVE_BFOVERLAY_TEST_RWLOCK ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _BFOVERLAY_TEST_RWLOCK_H ) */

