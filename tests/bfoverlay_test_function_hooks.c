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

#include <common.h>
#include <types.h>

#if defined( HAVE_ERRNO_H )
#include <errno.h>
#endif

#if defined( HAVE_PTHREAD_H )
#include <pthread.h>
#endif

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
#endif

#if defined( HAVE_STDIO_H )
#include <stdio.h>
#endif

#if defined( HAVE_SYS_STAT_H )
#include <sys/stat.h>
#endif

#if defined( HAVE_CLOCK_GETTIME )
#include <time.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define BFOVERLAY_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>
#include <stdarg.h>

#if defined( BFOVERLAY_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef BFOVERLAY_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "bfoverlay_test_function_hooks.h"

#if defined( BFOVERLAY_TEST_FUNCTION_HOOKS )

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )

static int (*bfoverlay_test_real_vfprintf)( FILE *, const char *, va_list ) = NULL;
int bfoverlay_test_fprintf_attempts_before_fail                             = -1;

/* Custom fprintf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of characters printed or -1 on error
 */
int fprintf(
     FILE *stream,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( bfoverlay_test_real_vfprintf == NULL )
	{
		bfoverlay_test_real_vfprintf = dlsym(
		                                RTLD_NEXT,
		                                "vfprintf" );

		if( bfoverlay_test_real_vfprintf == NULL )
		{
			return( -1 );
		}
	}
	if( bfoverlay_test_fprintf_attempts_before_fail == 0 )
	{
		bfoverlay_test_fprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( bfoverlay_test_fprintf_attempts_before_fail > 0 )
	{
		bfoverlay_test_fprintf_attempts_before_fail--;
	}
	va_start(
	 argument_list,
	 format );

	result = bfoverlay_test_real_vfprintf(
	          stream,
	          format,
	          argument_list );

	va_end(
	 argument_list );

	return( result );
}

static int (*bfoverlay_test_real_fclose)( FILE * ) = NULL;
int bfoverlay_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or EOF on error
 */
int fclose(
     FILE *stream )
{
	if( bfoverlay_test_real_fclose == NULL )
	{
		bfoverlay_test_real_fclose = dlsym(
		                              RTLD_NEXT,
		                              "fclose" );

		if( bfoverlay_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( bfoverlay_test_fclose_attempts_before_fail == 0 )
	{
		bfoverlay_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( bfoverlay_test_fclose_attempts_before_fail > 0 )
	{
		bfoverlay_test_fclose_attempts_before_fail--;
	}
	return( bfoverlay_test_real_fclose(
	         stream ) );
}

#if defined( HAVE_SIGNAL_H )

/* The type of a signal handler function
 */
typedef void (*bfoverlay_test_sighandler_t)( int );

static bfoverlay_test_sighandler_t (*bfoverlay_test_real_signal)( int, bfoverlay_test_sighandler_t ) = NULL;
int bfoverlay_test_signal_attempts_before_fail                                                       = -1;

/* Custom signal for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the previous handler on success or SIG_ERR on error
 */
bfoverlay_test_sighandler_t signal(
                             int signum,
                             bfoverlay_test_sighandler_t handler )
{
	if( bfoverlay_test_real_signal == NULL )
	{
		bfoverlay_test_real_signal = dlsym(
		                              RTLD_NEXT,
		                              "signal" );

		if( bfoverlay_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( bfoverlay_test_signal_attempts_before_fail == 0 )
	{
		bfoverlay_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( bfoverlay_test_signal_attempts_before_fail > 0 )
	{
		bfoverlay_test_signal_attempts_before_fail--;
	}
	return( bfoverlay_test_real_signal(
	         signum,
	         handler ) );
}

#endif /* defined( HAVE_SIGNAL_H ) */

static int (*bfoverlay_test_real_setvbuf)( FILE *, char *, int, size_t ) = NULL;
int bfoverlay_test_setvbuf_attempts_before_fail                          = -1;

/* Custom setvbuf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or -1 on error
 */
int setvbuf(
     FILE *stream,
     char *buffer,
     int mode,
     size_t size )
{
	if( bfoverlay_test_real_setvbuf == NULL )
	{
		bfoverlay_test_real_setvbuf = dlsym(
		                               RTLD_NEXT,
		                               "setvbuf" );

		if( bfoverlay_test_real_setvbuf == NULL )
		{
			return( -1 );
		}
	}
	if( bfoverlay_test_setvbuf_attempts_before_fail == 0 )
	{
		bfoverlay_test_setvbuf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( bfoverlay_test_setvbuf_attempts_before_fail > 0 )
	{
		bfoverlay_test_setvbuf_attempts_before_fail--;
	}
	return( bfoverlay_test_real_setvbuf(
	         stream,
	         buffer,
	         mode,
	         size ) );
}

#if defined( HAVE_CLOCK_GETTIME )

static int (*bfoverlay_test_real_clock_gettime)( clockid_t, struct timespec * ) = NULL;
int bfoverlay_test_clock_gettime_attempts_before_fail                           = -1;

/* Custom clock_gettime for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or -1 on error
 */
int clock_gettime(
     clockid_t clock_identifier,
     struct timespec *time_structure )
{
	if( bfoverlay_test_real_clock_gettime == NULL )
	{
		bfoverlay_test_real_clock_gettime = dlsym(
		                                     RTLD_NEXT,
		                                     "clock_gettime" );

		if( bfoverlay_test_real_clock_gettime == NULL )
		{
			return( -1 );
		}
	}
	if( bfoverlay_test_clock_gettime_attempts_before_fail == 0 )
	{
		bfoverlay_test_clock_gettime_attempts_before_fail = -1;

		return( -1 );
	}
	else if( bfoverlay_test_clock_gettime_attempts_before_fail > 0 )
	{
		bfoverlay_test_clock_gettime_attempts_before_fail--;
	}
	return( bfoverlay_test_real_clock_gettime(
	         clock_identifier,
	         time_structure ) );
}

#endif /* defined( HAVE_CLOCK_GETTIME ) */

#if defined( BFOVERLAY_TEST_STAT_HOOKS )

static int (*bfoverlay_test_real_fstat)( int, struct stat * ) = NULL;
int bfoverlay_test_fstat_attempts_before_fail                 = -1;

/* Custom fstat for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or -1 on error
 */
int fstat(
     int descriptor,
     struct stat *file_statistics )
{
	if( bfoverlay_test_real_fstat == NULL )
	{
		bfoverlay_test_real_fstat = dlsym(
		                             RTLD_NEXT,
		                             "fstat" );

		if( bfoverlay_test_real_fstat == NULL )
		{
			return( -1 );
		}
	}
	if( bfoverlay_test_fstat_attempts_before_fail == 0 )
	{
		bfoverlay_test_fstat_attempts_before_fail = -1;

		return( -1 );
	}
	else if( bfoverlay_test_fstat_attempts_before_fail > 0 )
	{
		bfoverlay_test_fstat_attempts_before_fail--;
	}
	return( bfoverlay_test_real_fstat(
	         descriptor,
	         file_statistics ) );
}

static int (*bfoverlay_test_real_stat)( const char *, struct stat * ) = NULL;
int bfoverlay_test_stat_attempts_before_fail                          = -1;

/* Custom stat for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or -1 on error
 */
int stat(
     const char *filename,
     struct stat *file_statistics )
{
	if( bfoverlay_test_real_stat == NULL )
	{
		bfoverlay_test_real_stat = dlsym(
		                            RTLD_NEXT,
		                            "stat" );

		if( bfoverlay_test_real_stat == NULL )
		{
			return( -1 );
		}
	}
	if( bfoverlay_test_stat_attempts_before_fail == 0 )
	{
		bfoverlay_test_stat_attempts_before_fail = -1;

		errno = EIO;

		return( -1 );
	}
	else if( bfoverlay_test_stat_attempts_before_fail > 0 )
	{
		bfoverlay_test_stat_attempts_before_fail--;
	}
	return( bfoverlay_test_real_stat(
	         filename,
	         file_statistics ) );
}

#endif /* defined( BFOVERLAY_TEST_STAT_HOOKS ) */

#if defined( HAVE_PTHREAD_H )

static int (*bfoverlay_test_real_pthread_mutex_destroy)( pthread_mutex_t * ) = NULL;
int bfoverlay_test_pthread_mutex_destroy_attempts_before_fail                = -1;

/* Custom pthread_mutex_destroy for testing function error cases
 * The real function is called before the failure, hence the mutex is destroyed
 * Note this function might fail if compiled with optimization
 * Returns 0 if successful or an error value otherwise
 */
int pthread_mutex_destroy(
     pthread_mutex_t *mutex )
{
	int result = 0;

	if( bfoverlay_test_real_pthread_mutex_destroy == NULL )
	{
		bfoverlay_test_real_pthread_mutex_destroy = dlsym(
		                                             RTLD_NEXT,
		                                             "pthread_mutex_destroy" );

		if( bfoverlay_test_real_pthread_mutex_destroy == NULL )
		{
			return( EBUSY );
		}
	}
	result = bfoverlay_test_real_pthread_mutex_destroy(
	          mutex );

	if( bfoverlay_test_pthread_mutex_destroy_attempts_before_fail == 0 )
	{
		bfoverlay_test_pthread_mutex_destroy_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( bfoverlay_test_pthread_mutex_destroy_attempts_before_fail > 0 )
	{
		bfoverlay_test_pthread_mutex_destroy_attempts_before_fail--;
	}
	return( result );
}

static int (*bfoverlay_test_real_pthread_mutex_lock)( pthread_mutex_t * ) = NULL;
int bfoverlay_test_pthread_mutex_lock_attempts_before_fail                = -1;

/* Custom pthread_mutex_lock for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 if successful or an error value otherwise
 */
int pthread_mutex_lock(
     pthread_mutex_t *mutex )
{
	if( bfoverlay_test_real_pthread_mutex_lock == NULL )
	{
		bfoverlay_test_real_pthread_mutex_lock = dlsym(
		                                          RTLD_NEXT,
		                                          "pthread_mutex_lock" );

		if( bfoverlay_test_real_pthread_mutex_lock == NULL )
		{
			return( EBUSY );
		}
	}
	if( bfoverlay_test_pthread_mutex_lock_attempts_before_fail == 0 )
	{
		bfoverlay_test_pthread_mutex_lock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( bfoverlay_test_pthread_mutex_lock_attempts_before_fail > 0 )
	{
		bfoverlay_test_pthread_mutex_lock_attempts_before_fail--;
	}
	return( bfoverlay_test_real_pthread_mutex_lock(
	         mutex ) );
}

static int (*bfoverlay_test_real_pthread_mutex_unlock)( pthread_mutex_t * ) = NULL;
int bfoverlay_test_pthread_mutex_unlock_attempts_before_fail                = -1;

/* Custom pthread_mutex_unlock for testing function error cases
 * The real function is called before the failure, hence the mutex is released
 * Note this function might fail if compiled with optimization
 * Returns 0 if successful or an error value otherwise
 */
int pthread_mutex_unlock(
     pthread_mutex_t *mutex )
{
	int result = 0;

	if( bfoverlay_test_real_pthread_mutex_unlock == NULL )
	{
		bfoverlay_test_real_pthread_mutex_unlock = dlsym(
		                                            RTLD_NEXT,
		                                            "pthread_mutex_unlock" );

		if( bfoverlay_test_real_pthread_mutex_unlock == NULL )
		{
			return( EBUSY );
		}
	}
	result = bfoverlay_test_real_pthread_mutex_unlock(
	          mutex );

	if( bfoverlay_test_pthread_mutex_unlock_attempts_before_fail == 0 )
	{
		bfoverlay_test_pthread_mutex_unlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( bfoverlay_test_pthread_mutex_unlock_attempts_before_fail > 0 )
	{
		bfoverlay_test_pthread_mutex_unlock_attempts_before_fail--;
	}
	return( result );
}

#endif /* defined( HAVE_PTHREAD_H ) */

#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */
#endif /* defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) */
