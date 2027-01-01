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

#include <common.h>
#include <types.h>

#include "bfoverlay_test_rwlock.h"

#if defined( HAVE_BFOVERLAY_TEST_RWLOCK )

#if !defined( __USE_GNU )
#define __USE_GNU
#define BFOVERLAY_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( BFOVERLAY_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef BFOVERLAY_TEST_DEFINITION_GNU
#endif

#include <errno.h>
#include <pthread.h>

static int (*bfoverlay_test_real_pthread_rwlock_init)( pthread_rwlock_t *, const pthread_rwlockattr_t * ) = NULL;
int bfoverlay_test_pthread_rwlock_init_attempts_before_fail                                               = -1;

/* Custom pthread_rwlock_init for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_init(
     pthread_rwlock_t *rwlock,
     const pthread_rwlockattr_t *attributes )
{
	if( bfoverlay_test_real_pthread_rwlock_init == NULL )
	{
		bfoverlay_test_real_pthread_rwlock_init = dlsym(
		                                           RTLD_NEXT,
		                                           "pthread_rwlock_init" );

		if( bfoverlay_test_real_pthread_rwlock_init == NULL )
		{
			return( EBUSY );
		}
	}
	if( bfoverlay_test_pthread_rwlock_init_attempts_before_fail == 0 )
	{
		bfoverlay_test_pthread_rwlock_init_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( bfoverlay_test_pthread_rwlock_init_attempts_before_fail > 0 )
	{
		bfoverlay_test_pthread_rwlock_init_attempts_before_fail--;
	}
	return( bfoverlay_test_real_pthread_rwlock_init(
	         rwlock,
	         attributes ) );
}

static int (*bfoverlay_test_real_pthread_rwlock_destroy)( pthread_rwlock_t * ) = NULL;
int bfoverlay_test_pthread_rwlock_destroy_attempts_before_fail                 = -1;

/* Custom pthread_rwlock_destroy for testing function error cases
 * The real function is called before the failure, hence the lock is destroyed
 * Note this function might fail if compiled with optimization
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_destroy(
     pthread_rwlock_t *rwlock )
{
	int result = 0;

	if( bfoverlay_test_real_pthread_rwlock_destroy == NULL )
	{
		bfoverlay_test_real_pthread_rwlock_destroy = dlsym(
		                                              RTLD_NEXT,
		                                              "pthread_rwlock_destroy" );

		if( bfoverlay_test_real_pthread_rwlock_destroy == NULL )
		{
			return( EBUSY );
		}
	}
	result = bfoverlay_test_real_pthread_rwlock_destroy(
	          rwlock );

	if( bfoverlay_test_pthread_rwlock_destroy_attempts_before_fail == 0 )
	{
		bfoverlay_test_pthread_rwlock_destroy_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( bfoverlay_test_pthread_rwlock_destroy_attempts_before_fail > 0 )
	{
		bfoverlay_test_pthread_rwlock_destroy_attempts_before_fail--;
	}
	return( result );
}

static int (*bfoverlay_test_real_pthread_rwlock_rdlock)( pthread_rwlock_t * ) = NULL;
int bfoverlay_test_pthread_rwlock_rdlock_attempts_before_fail                 = -1;

/* Custom pthread_rwlock_rdlock for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_rdlock(
     pthread_rwlock_t *rwlock )
{
	if( bfoverlay_test_real_pthread_rwlock_rdlock == NULL )
	{
		bfoverlay_test_real_pthread_rwlock_rdlock = dlsym(
		                                             RTLD_NEXT,
		                                             "pthread_rwlock_rdlock" );

		if( bfoverlay_test_real_pthread_rwlock_rdlock == NULL )
		{
			return( EBUSY );
		}
	}
	if( bfoverlay_test_pthread_rwlock_rdlock_attempts_before_fail == 0 )
	{
		bfoverlay_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( bfoverlay_test_pthread_rwlock_rdlock_attempts_before_fail > 0 )
	{
		bfoverlay_test_pthread_rwlock_rdlock_attempts_before_fail--;
	}
	return( bfoverlay_test_real_pthread_rwlock_rdlock(
	         rwlock ) );
}

static int (*bfoverlay_test_real_pthread_rwlock_wrlock)( pthread_rwlock_t * ) = NULL;
int bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail                 = -1;

/* Custom pthread_rwlock_wrlock for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_wrlock(
     pthread_rwlock_t *rwlock )
{
	if( bfoverlay_test_real_pthread_rwlock_wrlock == NULL )
	{
		bfoverlay_test_real_pthread_rwlock_wrlock = dlsym(
		                                             RTLD_NEXT,
		                                             "pthread_rwlock_wrlock" );

		if( bfoverlay_test_real_pthread_rwlock_wrlock == NULL )
		{
			return( EBUSY );
		}
	}
	if( bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail == 0 )
	{
		bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail > 0 )
	{
		bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail--;
	}
	return( bfoverlay_test_real_pthread_rwlock_wrlock(
	         rwlock ) );
}

static int (*bfoverlay_test_real_pthread_rwlock_unlock)( pthread_rwlock_t * ) = NULL;
int bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail                 = -1;

/* Custom pthread_rwlock_unlock for testing function error cases
 * The real function is called before the failure, hence the lock is released
 * Note this function might fail if compiled with optimization
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_unlock(
     pthread_rwlock_t *rwlock )
{
	int result = 0;

	if( bfoverlay_test_real_pthread_rwlock_unlock == NULL )
	{
		bfoverlay_test_real_pthread_rwlock_unlock = dlsym(
		                                             RTLD_NEXT,
		                                             "pthread_rwlock_unlock" );

		if( bfoverlay_test_real_pthread_rwlock_unlock == NULL )
		{
			return( EBUSY );
		}
	}
	result = bfoverlay_test_real_pthread_rwlock_unlock(
	          rwlock );

	if( bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail == 0 )
	{
		bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail > 0 )
	{
		bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail--;
	}
	return( result );
}

#endif /* defined( HAVE_BFOVERLAY_TEST_RWLOCK ) */

