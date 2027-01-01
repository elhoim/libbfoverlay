/*
 * Function hooks for testing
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

#if !defined( _BFOVERLAY_TEST_FUNCTION_HOOKS_H )
#define _BFOVERLAY_TEST_FUNCTION_HOOKS_H

#include <common.h>
#include <types.h>

#if defined( __cplusplus )
extern "C" {
#endif

#if defined( HAVE_MEMORY_TESTS )

/* Function hooks only support aarch64, x86 or x86-64 architectures
 */
#if defined( __aarch64__ ) || defined( __x86__ ) || defined( __x86_64__ )

/* Function hooks cannot be used in combination with DLLs or CygWin
 */
#if !defined( LIBBFOVERLAY_DLL_IMPORT ) && !defined( __CYGWIN__ )

/* Function hooks require dlsym and cannot be used with clang
 */
#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && !defined( __clang__ )

#define BFOVERLAY_TEST_FUNCTION_HOOKS	1

/* The stat and fstat functions are not available via dlsym in glibc before version 2.33
 */
#if defined( HAVE_SYS_STAT_H ) && ( !defined( __GLIBC__ ) || ( __GLIBC__ > 2 ) || ( ( __GLIBC__ == 2 ) && ( __GLIBC_MINOR__ >= 33 ) ) )

#define BFOVERLAY_TEST_STAT_HOOKS	1

#endif

#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && !defined( __clang__ ) */
#endif /* !defined( LIBBFOVERLAY_DLL_IMPORT ) && !defined( __CYGWIN__ ) */
#endif /* defined( __aarch64__ ) || defined( __x86__ ) || defined( __x86_64__ ) */
#endif /* defined( HAVE_MEMORY_TESTS ) */

#if defined( BFOVERLAY_TEST_FUNCTION_HOOKS )

extern int bfoverlay_test_clock_gettime_attempts_before_fail;

extern int bfoverlay_test_fclose_attempts_before_fail;

extern int bfoverlay_test_fprintf_attempts_before_fail;

extern int bfoverlay_test_pthread_mutex_destroy_attempts_before_fail;

extern int bfoverlay_test_pthread_mutex_lock_attempts_before_fail;

extern int bfoverlay_test_pthread_mutex_unlock_attempts_before_fail;

extern int bfoverlay_test_setvbuf_attempts_before_fail;

extern int bfoverlay_test_signal_attempts_before_fail;

#if defined( BFOVERLAY_TEST_STAT_HOOKS )

extern int bfoverlay_test_fstat_attempts_before_fail;

extern int bfoverlay_test_stat_attempts_before_fail;

#endif /* defined( BFOVERLAY_TEST_STAT_HOOKS ) */

#endif /* defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _BFOVERLAY_TEST_FUNCTION_HOOKS_H ) */
