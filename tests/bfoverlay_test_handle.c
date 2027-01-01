/*
 * Library handle type test program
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
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_SYS_TIME_H )
#include <sys/time.h>
#endif

#include <time.h>

#include "bfoverlay_test_function_hooks.h"
#include "bfoverlay_test_functions.h"
#include "bfoverlay_test_getopt.h"
#include "bfoverlay_test_libbfio.h"
#include "bfoverlay_test_libbfoverlay.h"
#include "bfoverlay_test_libcerror.h"
#include "bfoverlay_test_macros.h"
#include "bfoverlay_test_memory.h"
#include "bfoverlay_test_rwlock.h"
#include "bfoverlay_test_unused.h"

#include "../libbfoverlay/libbfoverlay_definitions.h"
#include "../libbfoverlay/libbfoverlay_handle.h"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make bfoverlay_test_handle generate verbose output
#define BFOVERLAY_TEST_HANDLE_VERBOSE
 */

#define BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE	4096

/* Creates and opens a source handle
 * Returns 1 if successful or -1 on error
 */
int bfoverlay_test_handle_open_source(
     libbfoverlay_handle_t **handle,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "bfoverlay_test_handle_open_source";
	int result            = 0;

	if( handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid handle.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libbfoverlay_handle_initialize(
	     handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize handle.",
		 function );

		goto on_error;
	}
	result = libbfoverlay_handle_open_file_io_handle(
	          *handle,
	          file_io_handle,
	          LIBBFOVERLAY_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open handle.",
		 function );

		goto on_error;
	}
	if( libbfoverlay_handle_open_data_files(
	     *handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open data files.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *handle != NULL )
	{
		libbfoverlay_handle_free(
		 handle,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source handle
 * Returns 1 if successful or -1 on error
 */
int bfoverlay_test_handle_close_source(
     libbfoverlay_handle_t **handle,
     libcerror_error_t **error )
{
	static char *function = "bfoverlay_test_handle_close_source";
	int result            = 0;

	if( handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid handle.",
		 function );

		return( -1 );
	}
	if( libbfoverlay_handle_close(
	     *handle,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close handle.",
		 function );

		result = -1;
	}
	if( libbfoverlay_handle_free(
	     handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free handle.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libbfoverlay_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_initialize(
     void )
{
	libbfoverlay_handle_t *handle   = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbfoverlay_handle_initialize(
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	handle = (libbfoverlay_handle_t *) 0x12345678UL;

	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	handle = NULL;

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libbfoverlay_handle_initialize with malloc failing
		 */
		bfoverlay_test_malloc_attempts_before_fail = test_number;

		result = libbfoverlay_handle_initialize(
		          &handle,
		          &error );

		if( bfoverlay_test_malloc_attempts_before_fail != -1 )
		{
			bfoverlay_test_malloc_attempts_before_fail = -1;

			if( handle != NULL )
			{
				libbfoverlay_handle_free(
				 &handle,
				 NULL );
			}
		}
		else
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			BFOVERLAY_TEST_ASSERT_IS_NULL(
			 "handle",
			 handle );

			BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libbfoverlay_handle_initialize with memset failing
		 */
		bfoverlay_test_memset_attempts_before_fail = test_number;

		result = libbfoverlay_handle_initialize(
		          &handle,
		          &error );

		if( bfoverlay_test_memset_attempts_before_fail != -1 )
		{
			bfoverlay_test_memset_attempts_before_fail = -1;

			if( handle != NULL )
			{
				libbfoverlay_handle_free(
				 &handle,
				 NULL );
			}
		}
		else
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			BFOVERLAY_TEST_ASSERT_IS_NULL(
			 "handle",
			 handle );

			BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_BFOVERLAY_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbfoverlay_handle_free function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libbfoverlay_handle_free(
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbfoverlay_handle_open function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libbfoverlay_handle_t *handle = NULL;
	libcerror_error_t *error      = NULL;
	int result                    = 0;

	/* Initialize test
	 */
	result = bfoverlay_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libbfoverlay_handle_open(
	          handle,
	          narrow_source,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbfoverlay_handle_open(
	          NULL,
	          narrow_source,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_open(
	          handle,
	          NULL,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_open(
	          handle,
	          narrow_source,
	          -1,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libbfoverlay_handle_open(
	          handle,
	          narrow_source,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libbfoverlay_handle_open_wide function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libbfoverlay_handle_t *handle = NULL;
	libcerror_error_t *error      = NULL;
	int result                    = 0;

	/* Initialize test
	 */
	result = bfoverlay_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libbfoverlay_handle_open_wide(
	          handle,
	          wide_source,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbfoverlay_handle_open_wide(
	          NULL,
	          wide_source,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_open_wide(
	          handle,
	          NULL,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_open_wide(
	          handle,
	          wide_source,
	          -1,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libbfoverlay_handle_open_wide(
	          handle,
	          wide_source,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libbfoverlay_handle_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libbfoverlay_handle_t *handle    = NULL;
	libcerror_error_t *error         = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libbfoverlay_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbfoverlay_handle_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_open_file_io_handle(
	          handle,
	          NULL,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          -1,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libbfoverlay_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbfoverlay_handle_close function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libbfoverlay_handle_close(
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbfoverlay_handle_open and libbfoverlay_handle_close functions
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_open_close(
     const system_character_t *source )
{
	libbfoverlay_handle_t *handle = NULL;
	libcerror_error_t *error      = NULL;
	int result                    = 0;

	/* Initialize test
	 */
	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfoverlay_handle_open_wide(
	          handle,
	          source,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );
#else
	result = libbfoverlay_handle_open(
	          handle,
	          source,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );
#endif

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_close(
	          handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfoverlay_handle_open_wide(
	          handle,
	          source,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );
#else
	result = libbfoverlay_handle_open(
	          handle,
	          source,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );
#endif

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_close(
	          handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbfoverlay_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_signal_abort(
     libbfoverlay_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libbfoverlay_handle_signal_abort(
	          handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbfoverlay_handle_signal_abort(
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbfoverlay_handle_read_buffer function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_read_buffer(
     libbfoverlay_handle_t *handle )
{
	uint8_t buffer[ BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE ];

	libcerror_error_t *error = NULL;
	time_t timestamp         = 0;
	size64_t remaining_size  = 0;
	size64_t size            = 0;
	size_t read_size         = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	off64_t read_offset      = 0;
	int number_of_tests      = 1024;
	int random_number        = 0;
	int result               = 0;
	int test_number          = 0;

	/* Determine size
	 */
	result = libbfoverlay_handle_get_size(
	          handle,
	          &size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libbfoverlay_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE;

	if( size < BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE )
	{
		read_size = (size_t) size;
	}
	read_count = libbfoverlay_handle_read_buffer(
	              handle,
	              buffer,
	              BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( size > 8 )
	{
		/* Set offset to size - 8
		 */
		offset = libbfoverlay_handle_seek_offset(
		          handle,
		          -8,
		          SEEK_END,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) size - 8 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer on size boundary
		 */
		read_count = libbfoverlay_handle_read_buffer(
		              handle,
		              buffer,
		              BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE,
		              &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond size boundary
		 */
		read_count = libbfoverlay_handle_read_buffer(
		              handle,
		              buffer,
		              BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE,
		              &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	offset = libbfoverlay_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remaining_size = size;

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		BFOVERLAY_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		read_size = (size_t) random_number % BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE;

#if defined( BFOVERLAY_TEST_HANDLE_VERBOSE )
		fprintf(
		 stdout,
		 "libbfoverlay_handle_read_buffer: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libbfoverlay_handle_read_buffer(
		              handle,
		              buffer,
		              read_size,
		              &error );

		if( read_size > remaining_size )
		{
			read_size = (size_t) remaining_size;
		}
		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libbfoverlay_handle_get_offset(
		          handle,
		          &offset,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		remaining_size -= read_count;

		if( remaining_size == 0 )
		{
			offset = libbfoverlay_handle_seek_offset(
			          handle,
			          0,
			          SEEK_SET,
			          &error );

			BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
			 "offset",
			 offset,
			 (int64_t) 0 );

			BFOVERLAY_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			read_offset = 0;

			remaining_size = size;
		}
	}
	/* Reset offset to 0
	 */
	offset = libbfoverlay_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libbfoverlay_handle_read_buffer(
	              NULL,
	              buffer,
	              BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbfoverlay_handle_read_buffer(
	              handle,
	              NULL,
	              BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbfoverlay_handle_read_buffer(
	              handle,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_BFOVERLAY_TEST_RWLOCK )

	/* Test libbfoverlay_handle_read_buffer with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	read_count = libbfoverlay_handle_read_buffer(
	              handle,
	              buffer,
	              BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE,
	              &error );

	if( bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libbfoverlay_handle_read_buffer with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	read_count = libbfoverlay_handle_read_buffer(
	              handle,
	              buffer,
	              BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE,
	              &error );

	if( bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_BFOVERLAY_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbfoverlay_handle_read_buffer_at_offset function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_read_buffer_at_offset(
     libbfoverlay_handle_t *handle )
{
	uint8_t buffer[ BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE ];

	libcerror_error_t *error = NULL;
	time_t timestamp         = 0;
	size64_t remaining_size  = 0;
	size64_t size            = 0;
	size_t read_size         = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	off64_t read_offset      = 0;
	int number_of_tests      = 1024;
	int random_number        = 0;
	int result               = 0;
	int test_number          = 0;

	/* Determine size
	 */
	result = libbfoverlay_handle_get_size(
	          handle,
	          &size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE;

	if( size < BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE )
	{
		read_size = (size_t) size;
	}
	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE,
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( size > 8 )
	{
		/* Read buffer on size boundary
		 */
		read_count = libbfoverlay_handle_read_buffer_at_offset(
		              handle,
		              buffer,
		              BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE,
		              size - 8,
		              &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond size boundary
		 */
		read_count = libbfoverlay_handle_read_buffer_at_offset(
		              handle,
		              buffer,
		              BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE,
		              size + 8,
		              &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		BFOVERLAY_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		if( size > 0 )
		{
			read_offset = (off64_t) random_number % size;
		}
		read_size = (size_t) random_number % BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE;

#if defined( BFOVERLAY_TEST_HANDLE_VERBOSE )
		fprintf(
		 stdout,
		 "libbfoverlay_handle_read_buffer_at_offset: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libbfoverlay_handle_read_buffer_at_offset(
		              handle,
		              buffer,
		              read_size,
		              read_offset,
		              &error );

		remaining_size = size - read_offset;

		if( read_size > remaining_size )
		{
			read_size = (size_t) remaining_size;
		}
		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libbfoverlay_handle_get_offset(
		          handle,
		          &offset,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              NULL,
	              buffer,
	              BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE,
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              NULL,
	              BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE,
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE,
	              -1,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_BFOVERLAY_TEST_RWLOCK )

	/* Test libbfoverlay_handle_read_buffer_at_offset with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE,
	              0,
	              &error );

	if( bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libbfoverlay_handle_read_buffer_at_offset with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              BFOVERLAY_TEST_HANDLE_READ_BUFFER_SIZE,
	              0,
	              &error );

	if( bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_BFOVERLAY_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbfoverlay_handle_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_seek_offset(
     libbfoverlay_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	off64_t offset           = 0;

	/* Test regular cases
	 */
	offset = libbfoverlay_handle_seek_offset(
	          handle,
	          0,
	          SEEK_END,
	          &error );

	BFOVERLAY_TEST_ASSERT_NOT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	size = (size64_t) offset;

	offset = libbfoverlay_handle_seek_offset(
	          handle,
	          1024,
	          SEEK_SET,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 1024 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libbfoverlay_handle_seek_offset(
	          handle,
	          -512,
	          SEEK_CUR,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 512 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libbfoverlay_handle_seek_offset(
	          handle,
	          (off64_t) ( size + 512 ),
	          SEEK_SET,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) ( size + 512 ) );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libbfoverlay_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libbfoverlay_handle_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libbfoverlay_handle_seek_offset(
	          handle,
	          -1,
	          SEEK_SET,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libbfoverlay_handle_seek_offset(
	          handle,
	          -1,
	          SEEK_CUR,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	offset = libbfoverlay_handle_seek_offset(
	          handle,
	          (off64_t) ( -1 * ( size + 1 ) ),
	          SEEK_END,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_BFOVERLAY_TEST_RWLOCK )

	/* Test libbfoverlay_handle_seek_offset with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	offset = libbfoverlay_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	if( bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libbfoverlay_handle_seek_offset with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	offset = libbfoverlay_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	if( bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_BFOVERLAY_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbfoverlay_handle_get_offset function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_get_offset(
     libbfoverlay_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libbfoverlay_handle_get_offset(
	          handle,
	          &offset,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbfoverlay_handle_get_offset(
	          NULL,
	          &offset,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_get_offset(
	          handle,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbfoverlay_handle_get_size function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_get_size(
     libbfoverlay_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libbfoverlay_handle_get_size(
	          handle,
	          &size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbfoverlay_handle_get_size(
	          NULL,
	          &size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_get_size(
	          handle,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbfoverlay_handle_write_buffer function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_write_buffer(
     void )
{
	uint8_t buffer[ 16 ];

	libbfoverlay_handle_t *handle = NULL;
	libcerror_error_t *error      = NULL;
	ssize_t write_count           = 0;
	int result                    = 0;

	/* Initialize handle for test
	 */
	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	write_count = libbfoverlay_handle_write_buffer(
	               handle,
	               buffer,
	               sizeof( buffer ),
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );
	libcerror_error_free(
	 &error );

	write_count = libbfoverlay_handle_write_buffer(
	               NULL,
	               buffer,
	               sizeof( buffer ),
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );
	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbfoverlay_handle_write_buffer_at_offset function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_write_buffer_at_offset(
     void )
{
	uint8_t buffer[ 16 ];

	libbfoverlay_handle_t *handle = NULL;
	libcerror_error_t *error      = NULL;
	off64_t offset                = 0;
	ssize_t write_count           = 0;
	int result                    = 0;

	/* Initialize handle for test
	 */
	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               buffer,
	               sizeof( buffer ),
	               offset,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );
	libcerror_error_free(
	 &error );

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               NULL,
	               buffer,
	               sizeof( buffer ),
	               offset,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );
	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbfoverlay_handle_resize function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_resize(
     void )
{
	libbfoverlay_handle_t *handle = NULL;
	libcerror_error_t *error      = NULL;
	size64_t size                 = 0;
	int result                    = 0;

	/* Initialize handle for test
	 */
	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbfoverlay_handle_resize(
	          handle,
	          size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );
	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_resize(
	          NULL,
	          size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );
	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbfoverlay_handle_open_data_files function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_open_data_files(
     void )
{
	libbfoverlay_handle_t *handle = NULL;
	libcerror_error_t *error      = NULL;
	int result                    = 0;

	/* Initialize handle for test
	 */
	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbfoverlay_handle_open_data_files(
	          handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );
	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_open_data_files(
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );
	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbfoverlay_handle_open_data_files_file_io_pool function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_open_data_files_file_io_pool(
     void )
{
	libbfoverlay_handle_t *handle = NULL;
	libcerror_error_t *error      = NULL;
	int result                    = 0;

	/* Initialize handle for test
	 */
	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbfoverlay_handle_open_data_files_file_io_pool(
	          handle,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );
	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_open_data_files_file_io_pool(
	          NULL,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );
	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Helper to write a temporary file for handle tests
 * Returns 1 if successful or 0 on error
 */
static int bfoverlay_test_handle_write_temp_file(
            const char *filename,
            const uint8_t *data,
            size_t data_size )
{
	FILE *file_stream  = NULL;
	size_t write_count = 0;

	file_stream = fopen(
	               filename,
	               "wb" );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	if( data_size > 0 )
	{
		write_count = fwrite(
		               data,
		               1,
		               data_size,
		               file_stream );

		if( write_count != data_size )
		{
			fclose(
			 file_stream );

			return( 0 );
		}
	}
	if( fclose(
	     file_stream ) != 0 )
	{
		return( 0 );
	}
	return( 1 );
}

static const char *bfoverlay_test_handle_invalid_descriptors[] = {
	/* Missing data file
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 size=4096 file=\"bfoverlay_test_nonexistent.raw\" file_offset=0\n",
	/* 0-byte data file
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 file=\"bfoverlay_test_handle_empty.raw\"\n",
	/* Positive file_offset out of bounds
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 size=1024 file=\"bfoverlay_test_handle_cow_data.raw\" file_offset=8192\n",
	/* Positive file_offset + size out of bounds
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 size=8192 file=\"bfoverlay_test_handle_cow_data.raw\" file_offset=1024\n",
	/* Negative file_offset out of bounds
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 size=1024 file=\"bfoverlay_test_handle_cow_data.raw\" file_offset=-8192\n",
	/* Negative file_offset + size out of bounds
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 size=4096 file=\"bfoverlay_test_handle_cow_data.raw\" file_offset=-5120\n",
	/* Successive layer negative offset out of bounds (auto-sized base layer)
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 file=\"bfoverlay_test_handle_cow_data.raw\"\nlayer: offset=-8192 size=1024 file=\"bfoverlay_test_handle_cow_data.raw\"\n",
	/* Successive layer positive offset out of bounds (auto-sized base layer)
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 file=\"bfoverlay_test_handle_cow_data.raw\"\nlayer: offset=8192 size=1024 file=\"bfoverlay_test_handle_cow_data.raw\"\n",
	/* Successive layer size out of bounds (auto-sized base layer)
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 file=\"bfoverlay_test_handle_cow_data.raw\"\nlayer: offset=4096 size=8192 file=\"bfoverlay_test_handle_cow_data.raw\"\n"
};

static const char *bfoverlay_test_handle_cow_descriptor =
 "# basic file overlay descriptor file\n"
 "layer: offset=0 size=16384\n"
 "layer: offset=1024 size=4096 file=\"bfoverlay_test_handle_cow_data.raw\" file_offset=0\n"
 "layer: offset=2048 size=2048 file=\"bfoverlay_test_handle_cow_data.raw\" file_offset=2048\n"
 "layer: offset=-1024 size=512 file=\"bfoverlay_test_handle_cow_data.raw\" file_offset=512\n"
 "layer: offset=0 file=\"bfoverlay_test_handle_cow.cow\" copy-on-write\n";

static const char *bfoverlay_test_handle_auto_size_descriptor =
 "# basic file overlay descriptor file\n"
 "layer: offset=0 file=\"bfoverlay_test_handle_cow_data.raw\"\n"
 "layer: offset=-2048 size=1024 file=\"bfoverlay_test_handle_cow_data.raw\" file_offset=-2048\n";

static const char *bfoverlay_test_handle_temp_descriptor =
 "# basic file overlay descriptor file\n"
 "layer: offset=0 size=16384\n"
 "layer: offset=2048 size=4096 file=\"bfoverlay_test_handle_data.raw\" file_offset=0\n"
 "layer: offset=4096 size=2048 file=\"bfoverlay_test_handle_data.raw\" file_offset=512\n";

/* Tests COW handle open, read, write, resize, multi-layer overlays, and error cases
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_cow_io(
     void )
{
	uint8_t data_file_buffer[ 8192 ];
	uint8_t read_buffer[ 8192 ];
	uint8_t write_buffer[ 6000 ];

	libbfoverlay_handle_t *handle = NULL;
	libcerror_error_t *error      = NULL;
	size64_t size                 = 0;
	size_t buffer_index           = 0;
	size_t case_index             = 0;
	size_t descriptor_size        = 0;
	size_t number_of_cases        = sizeof( bfoverlay_test_handle_invalid_descriptors ) / sizeof( const char * );
	ssize_t read_count            = 0;
	ssize_t write_count           = 0;
	off64_t offset                = 0;
	int result                    = 0;

	/* Prepare test files
	 */
	for( buffer_index = 0;
	     buffer_index < sizeof( data_file_buffer );
	     buffer_index++ )
	{
		data_file_buffer[ buffer_index ] = (uint8_t) ( ( buffer_index % 251 ) + 1 );
	}
	for( buffer_index = 0;
	     buffer_index < sizeof( write_buffer );
	     buffer_index++ )
	{
		write_buffer[ buffer_index ] = (uint8_t) ( 0xa5 ^ ( buffer_index & 0xff ) );
	}
	remove(
	 "bfoverlay_test_handle_cow.cow" );

	result = bfoverlay_test_handle_write_temp_file(
	          "bfoverlay_test_handle_cow_data.raw",
	          data_file_buffer,
	          sizeof( data_file_buffer ) );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bfoverlay_test_handle_write_temp_file(
	          "bfoverlay_test_handle_empty.raw",
	          NULL,
	          0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	descriptor_size = narrow_string_length(
	                   bfoverlay_test_handle_cow_descriptor );

	result = bfoverlay_test_handle_write_temp_file(
	          "bfoverlay_test_handle_cow_desc.txt",
	          (const uint8_t *) bfoverlay_test_handle_cow_descriptor,
	          descriptor_size );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test READ_WRITE with COW layer
	 */
	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases before open_data_files (missing data_file_io_pool)
	 */
	read_count = libbfoverlay_handle_read_buffer(
	              handle,
	              read_buffer,
	              16,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              16,
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libbfoverlay_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_get_offset(
	          handle,
	          &offset,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_get_size(
	          handle,
	          &size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test unsupported access_flags (0)
	 */
	result = libbfoverlay_handle_open(
	          handle,
	          "bfoverlay_test_handle_cow_desc.txt",
	          0,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libbfoverlay_handle_open_wide(
	          handle,
	          L"bfoverlay_test_handle_cow_desc.txt",
	          0,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	result = libbfoverlay_handle_open(
	          handle,
	          "bfoverlay_test_handle_cow_desc.txt",
	          LIBBFOVERLAY_OPEN_READ_WRITE,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening an already-open handle via file_io_handle
	 */
	result = libbfoverlay_handle_open_file_io_handle(
	          handle,
	          NULL,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open_data_files_file_io_pool returns -1 (not yet implemented)
	 */
	result = libbfoverlay_handle_open_data_files_file_io_pool(
	          handle,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libbfoverlay_handle_open_data_files(
	          handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Calling open_data_files a second time must fail
	 */
	result = libbfoverlay_handle_open_data_files(
	          handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_open_data_files_file_io_pool(
	          handle,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Verify size and read across sparse + overlay layers
	 */
	result = libbfoverlay_handle_get_size(
	          handle,
	          &size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 16384 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              sizeof( read_buffer ),
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( read_buffer ) );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Offset 0..1023 should be sparse zeros; offset 1024 should match data_file_buffer[ 0 ]
	 */
	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 1024 ]",
	 read_buffer[ 1024 ],
	 data_file_buffer[ 0 ] );

	/* Write across multiple COW blocks with write_buffer_at_offset
	 */
	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               sizeof( write_buffer ),
	               512,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) sizeof( write_buffer ) );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Overwrite part of an existing COW block using seek + write_buffer
	 */
	offset = libbfoverlay_handle_seek_offset(
	          handle,
	          1024,
	          SEEK_SET,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 1024 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	write_count = libbfoverlay_handle_write_buffer(
	               handle,
	               write_buffer,
	               256,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 256 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read back written data from COW blocks
	 */
	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              256,
	              1024,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 256 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          read_buffer,
	          write_buffer,
	          256 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test write_buffer and write_buffer_at_offset error cases
	 */
	write_count = libbfoverlay_handle_write_buffer(
	               handle,
	               NULL,
	               16,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	write_count = libbfoverlay_handle_write_buffer(
	               handle,
	               write_buffer,
	               (size_t) SSIZE_MAX + 1,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               16,
	               -1,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               NULL,
	               16,
	               0,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test resize (grow and shrink)
	 */
	result = libbfoverlay_handle_resize(
	          handle,
	          20480,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_get_size(
	          handle,
	          &size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 20480 );

	/* Write near end of file to exercise partial block read during write
	 */
	result = libbfoverlay_handle_resize(
	          handle,
	          14000,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               128,
	               13000,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 128 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Free without explicit close to exercise auto-close in handle_free
	 */
	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test READ-only mode with existing COW file
	 */
	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfoverlay_handle_open(
	          handle,
	          "bfoverlay_test_handle_cow_desc.txt",
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfoverlay_handle_open_data_files(
	          handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              256,
	              1024,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 256 );

	result = memory_compare(
	          read_buffer,
	          write_buffer,
	          256 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbfoverlay_handle_close(
	          handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test READ-only mode when COW file does not exist
	 */
	remove(
	 "bfoverlay_test_handle_cow.cow" );

	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfoverlay_handle_open(
	          handle,
	          "bfoverlay_test_handle_cow_desc.txt",
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfoverlay_handle_open_data_files(
	          handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Writing and resizing without a COW file must fail
	 */
	write_count = libbfoverlay_handle_write_buffer(
	               handle,
	               write_buffer,
	               16,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               16,
	               0,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_resize(
	          handle,
	          4096,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test auto-sized base layer with negative offset successive layer
	 */
	descriptor_size = narrow_string_length(
	                   bfoverlay_test_handle_auto_size_descriptor );

	result = bfoverlay_test_handle_write_temp_file(
	          "bfoverlay_test_handle_cow_desc.txt",
	          (const uint8_t *) bfoverlay_test_handle_auto_size_descriptor,
	          descriptor_size );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfoverlay_handle_open(
	          handle,
	          "bfoverlay_test_handle_cow_desc.txt",
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfoverlay_handle_open_data_files(
	          handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open_data_files error cases
	 */
	for( case_index = 0;
	     case_index < number_of_cases;
	     case_index++ )
	{
		descriptor_size = narrow_string_length(
		                   bfoverlay_test_handle_invalid_descriptors[ case_index ] );

		result = bfoverlay_test_handle_write_temp_file(
		          "bfoverlay_test_handle_cow_desc.txt",
		          (const uint8_t *) bfoverlay_test_handle_invalid_descriptors[ case_index ],
		          descriptor_size );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfoverlay_handle_initialize(
		          &handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfoverlay_handle_open(
		          handle,
		          "bfoverlay_test_handle_cow_desc.txt",
		          LIBBFOVERLAY_OPEN_READ,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfoverlay_handle_open_data_files(
		          handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libbfoverlay_handle_free(
		          &handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	/* Test open and open_data_files with malloc and memset failures
	 */
	descriptor_size = narrow_string_length(
	                   bfoverlay_test_handle_cow_descriptor );

	result = bfoverlay_test_handle_write_temp_file(
	          "bfoverlay_test_handle_cow_desc.txt",
	          (const uint8_t *) bfoverlay_test_handle_cow_descriptor,
	          descriptor_size );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( case_index = 0;
	     case_index < 12;
	     case_index++ )
	{
		result = libbfoverlay_handle_initialize(
		          &handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		bfoverlay_test_malloc_attempts_before_fail = (int) case_index;

		result = libbfoverlay_handle_open(
		          handle,
		          "bfoverlay_test_handle_cow_desc.txt",
		          LIBBFOVERLAY_OPEN_READ_WRITE,
		          &error );

		if( bfoverlay_test_malloc_attempts_before_fail != -1 )
		{
			bfoverlay_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		result = libbfoverlay_handle_free(
		          &handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	for( case_index = 0;
	     case_index < 32;
	     case_index++ )
	{
		remove(
		 "bfoverlay_test_handle_cow.cow" );

		result = libbfoverlay_handle_initialize(
		          &handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfoverlay_handle_open(
		          handle,
		          "bfoverlay_test_handle_cow_desc.txt",
		          LIBBFOVERLAY_OPEN_READ_WRITE,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		bfoverlay_test_malloc_attempts_before_fail = (int) case_index;

		result = libbfoverlay_handle_open_data_files(
		          handle,
		          &error );

		if( bfoverlay_test_malloc_attempts_before_fail != -1 )
		{
			bfoverlay_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		result = libbfoverlay_handle_free(
		          &handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_BFOVERLAY_TEST_MEMORY ) */

	remove(
	 "bfoverlay_test_handle_cow.cow" );
	remove(
	 "bfoverlay_test_handle_cow_data.raw" );
	remove(
	 "bfoverlay_test_handle_cow_desc.txt" );
	remove(
	 "bfoverlay_test_handle_empty.raw" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	remove(
	 "bfoverlay_test_handle_cow.cow" );
	remove(
	 "bfoverlay_test_handle_cow_data.raw" );
	remove(
	 "bfoverlay_test_handle_cow_desc.txt" );
	remove(
	 "bfoverlay_test_handle_empty.raw" );

	return( 0 );
}

static const char *bfoverlay_test_handle_cow_only_descriptor =
 "# basic file overlay descriptor file\n"
 "layer: offset=0 size=16384\n"
 "layer: offset=0 file=\"bfoverlay_test_handle_layers.cow\" copy-on-write\n";

static const char *bfoverlay_test_handle_data_and_cow_descriptor =
 "# basic file overlay descriptor file\n"
 "layer: offset=0 size=4096 file=\"bfoverlay_test_handle_layers.raw\" file_offset=4096\n"
 "layer: offset=0 file=\"bfoverlay_test_handle_layers.cow\" copy-on-write\n";

static const char *bfoverlay_test_handle_layers_descriptor =
 "# basic file overlay descriptor file\n"
 "layer: offset=0 size=16384\n"
 "layer: offset=1024 size=4096 file=\"bfoverlay_test_handle_layers.raw\" file_offset=100\n"
 "layer: offset=-1024 size=512 file=\"bfoverlay_test_handle_layers.raw\" file_offset=5000\n"
 "layer: offset=2048 size=2048 file=\"bfoverlay_test_handle_layers.raw\" file_offset=3000\n";

static const char *bfoverlay_test_handle_mixed_layers_descriptor =
 "# basic file overlay descriptor file\n"
 "layer: offset=0 size=16384\n"
 "layer: offset=2048 size=512 file=\"bfoverlay_test_handle_layers.raw\" file_offset=512\n"
 "layer: offset=0 size=1024 file=\"bfoverlay_test_handle_layers.raw\" file_offset=0\n"
 "layer: offset=0 file=\"bfoverlay_test_handle_layers.cow\" copy-on-write\n";

static const char *bfoverlay_test_handle_invalid_signature =
 "# not a basic file overlay descriptor or COW file\n";

/* COW file header with a data size of 8192, a block size of 4096 and 2 allocated blocks
 */
static const uint8_t bfoverlay_test_handle_cow_file_header[ 48 ] = {
	0x23, 0x20, 0x42, 0x46, 0x4f, 0x2d, 0x43, 0x4f, 0x57, 0x2d, 0x46, 0x48, 0x01, 0x35, 0x28, 0x2c,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Opens a handle and its data files with the descriptor file of the layers tests
 * Returns 1 if successful or -1 on error
 */
static int bfoverlay_test_handle_open_files(
            libbfoverlay_handle_t **handle,
            int access_flags,
            libcerror_error_t **error )
{
	if( libbfoverlay_handle_initialize(
	     handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libbfoverlay_handle_open(
	     *handle,
	     "bfoverlay_test_handle_layers_desc.txt",
	     access_flags,
	     error ) != 1 )
	{
		return( -1 );
	}
	return( libbfoverlay_handle_open_data_files(
	         *handle,
	         error ) );
}

/* Writes the descriptor and data file and opens a handle
 * Returns 1 if successful or -1 on error
 */
static int bfoverlay_test_handle_open_descriptor(
            libbfoverlay_handle_t **handle,
            const char *descriptor,
            int access_flags,
            libcerror_error_t **error )
{
	uint8_t data[ 8192 ];

	size_t data_index = 0;

	for( data_index = 0;
	     data_index < sizeof( data );
	     data_index++ )
	{
		data[ data_index ] = (uint8_t) ( ( data_index % 251 ) + 1 );
	}
	if( bfoverlay_test_handle_write_temp_file(
	     "bfoverlay_test_handle_layers.raw",
	     data,
	     sizeof( data ) ) != 1 )
	{
		return( -1 );
	}
	if( bfoverlay_test_handle_write_temp_file(
	     "bfoverlay_test_handle_layers_desc.txt",
	     (const uint8_t *) descriptor,
	     narrow_string_length(
	      descriptor ) ) != 1 )
	{
		return( -1 );
	}
	return( bfoverlay_test_handle_open_files(
	         handle,
	         access_flags,
	         error ) );
}

/* Removes the files used by bfoverlay_test_handle_open_descriptor
 */
static void bfoverlay_test_handle_remove_files(
             void )
{
	remove(
	 "bfoverlay_test_handle_layers.cow" );
	remove(
	 "bfoverlay_test_handle_layers.raw" );
	remove(
	 "bfoverlay_test_handle_layers_desc.txt" );
}

/* Tests reading data of multiple layers
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_read_layers(
     void )
{
	uint8_t buffer[ 16384 ];

	libbfoverlay_handle_t *handle = NULL;
	libcerror_error_t *error      = NULL;
	ssize_t read_count            = 0;
	int result                    = 0;

	result = bfoverlay_test_handle_open_descriptor(
	          &handle,
	          bfoverlay_test_handle_layers_descriptor,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* The layers cover the ranges: 1024 - 2048 of the first, 2048 - 4096 of the third,
	 * 4096 - 5120 of the first and 15360 - 15872 of the second data layer
	 */
	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              sizeof( buffer ),
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( buffer ) );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 buffer[ 0 ],
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 1023 ]",
	 buffer[ 1023 ],
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 1024 ]",
	 buffer[ 1024 ],
	 101 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 2047 ]",
	 buffer[ 2047 ],
	 120 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 2048 ]",
	 buffer[ 2048 ],
	 240 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 4095 ]",
	 buffer[ 4095 ],
	 28 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 4096 ]",
	 buffer[ 4096 ],
	 161 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 5119 ]",
	 buffer[ 5119 ],
	 180 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 5120 ]",
	 buffer[ 5120 ],
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 15359 ]",
	 buffer[ 15359 ],
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 15360 ]",
	 buffer[ 15360 ],
	 232 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 15871 ]",
	 buffer[ 15871 ],
	 241 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 15872 ]",
	 buffer[ 15872 ],
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 16383 ]",
	 buffer[ 16383 ],
	 0 );

	/* Test reading from inside a range until after the end of the data
	 */
	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              1024,
	              15870,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 514 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 buffer[ 0 ],
	 240 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 1 ]",
	 buffer[ 1 ],
	 241 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 2 ]",
	 buffer[ 2 ],
	 0 );

	/* Clean up
	 */
	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	bfoverlay_test_handle_remove_files();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	bfoverlay_test_handle_remove_files();

	return( 0 );
}

/* Tests reading a layer that starts after the end of the range of the next layer
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_read_mixed_layers(
     void )
{
	uint8_t buffer[ 4096 ];

	libbfoverlay_handle_t *handle = NULL;
	libcerror_error_t *error      = NULL;
	ssize_t read_count            = 0;
	int result                    = 0;

	result = bfoverlay_test_handle_open_descriptor(
	          &handle,
	          bfoverlay_test_handle_mixed_layers_descriptor,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              sizeof( buffer ),
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( buffer ) );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 buffer[ 0 ],
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 1023 ]",
	 buffer[ 1023 ],
	 20 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 1024 ]",
	 buffer[ 1024 ],
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 2047 ]",
	 buffer[ 2047 ],
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 2048 ]",
	 buffer[ 2048 ],
	 11 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 2559 ]",
	 buffer[ 2559 ],
	 20 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 2560 ]",
	 buffer[ 2560 ],
	 0 );

	/* Clean up
	 */
	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	bfoverlay_test_handle_remove_files();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	bfoverlay_test_handle_remove_files();

	return( 0 );
}

/* Tests writing to and reading from COW blocks
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_cow_blocks(
     void )
{
	uint8_t buffer[ 12288 ];
	uint8_t write_buffer[ 8192 ];

	libbfoverlay_handle_t *handle = NULL;
	libcerror_error_t *error      = NULL;
	void *memset_result           = NULL;
	off64_t offset                = 0;
	ssize_t read_count            = 0;
	ssize_t write_count           = 0;
	int result                    = 0;

	memset_result = memory_set(
	                 write_buffer,
	                 0xee,
	                 sizeof( write_buffer ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	remove(
	 "bfoverlay_test_handle_layers.cow" );

	result = bfoverlay_test_handle_open_descriptor(
	          &handle,
	          bfoverlay_test_handle_data_and_cow_descriptor,
	          LIBBFOVERLAY_OPEN_READ_WRITE,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test that a partial write preserves the data of the layer
	 */
	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               16,
	               100,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 16 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              4096,
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4096 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 buffer[ 0 ],
	 81 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 99 ]",
	 buffer[ 99 ],
	 180 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 100 ]",
	 buffer[ 100 ],
	 0xee );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 115 ]",
	 buffer[ 115 ],
	 0xee );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 116 ]",
	 buffer[ 116 ],
	 197 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 4095 ]",
	 buffer[ 4095 ],
	 160 );

	/* Test that a second partial write preserves the data of the COW block
	 */
	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               16,
	               4080,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 16 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              4096,
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4096 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 buffer[ 0 ],
	 81 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 100 ]",
	 buffer[ 100 ],
	 0xee );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 4079 ]",
	 buffer[ 4079 ],
	 144 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 4080 ]",
	 buffer[ 4080 ],
	 0xee );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 4095 ]",
	 buffer[ 4095 ],
	 0xee );

	/* Test that the data of the COW blocks is available after reopening
	 */
	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = bfoverlay_test_handle_open_descriptor(
	          &handle,
	          bfoverlay_test_handle_data_and_cow_descriptor,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              4096,
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4096 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 99 ]",
	 buffer[ 99 ],
	 180 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 100 ]",
	 buffer[ 100 ],
	 0xee );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 4079 ]",
	 buffer[ 4079 ],
	 144 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 4080 ]",
	 buffer[ 4080 ],
	 0xee );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test writing and reading multiple COW blocks
	 */
	remove(
	 "bfoverlay_test_handle_layers.cow" );

	result = bfoverlay_test_handle_open_descriptor(
	          &handle,
	          bfoverlay_test_handle_cow_only_descriptor,
	          LIBBFOVERLAY_OPEN_READ_WRITE,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               8192,
	               4196,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 8192 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_get_offset(
	          handle,
	          &offset,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 12388 );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              12288,
	              4096,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 12288 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 99 ]",
	 buffer[ 99 ],
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 100 ]",
	 buffer[ 100 ],
	 0xee );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 4096 ]",
	 buffer[ 4096 ],
	 0xee );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 8291 ]",
	 buffer[ 8291 ],
	 0xee );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 8292 ]",
	 buffer[ 8292 ],
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 12287 ]",
	 buffer[ 12287 ],
	 0 );

	/* Test error case where the offset is at the end of the data
	 */
	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               16,
	               16384,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	offset = libbfoverlay_handle_seek_offset(
	          handle,
	          16384,
	          SEEK_SET,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 16384 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	write_count = libbfoverlay_handle_write_buffer(
	               handle,
	               write_buffer,
	               16,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	/* Test that the data of a COW block after the end of the data is cleared, where the COW block
	 * that was read before only contains 0xee
	 */
	read_count = libbfoverlay_handle_read_buffer_at_offset(
	             handle,
	             buffer,
	             4096,
	             8192,
	             &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4096 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_resize(
	          handle,
	          2000,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	              handle,
	              write_buffer,
	              16,
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 16 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_resize(
	          handle,
	          16384,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	             handle,
	             buffer,
	             4096,
	             0,
	             &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4096 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 15 ]",
	 buffer[ 15 ],
	 0xee );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 16 ]",
	 buffer[ 16 ],
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 2000 ]",
	 buffer[ 2000 ],
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 4095 ]",
	 buffer[ 4095 ],
	 0 );

	/* Clean up
	 */
	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	bfoverlay_test_handle_remove_files();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	bfoverlay_test_handle_remove_files();

	return( 0 );
}

/* Tests error cases of opening a handle
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_open_error_cases(
     void )
{
	libbfoverlay_handle_t *handle    = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	size64_t size                    = 0;
	int result                       = 0;

	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = bfoverlay_test_open_file_io_handle(
	          &file_io_handle,
	          (uint8_t *) bfoverlay_test_handle_invalid_signature,
	          narrow_string_length(
	           bfoverlay_test_handle_invalid_signature ),
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases with invalid arguments
	 */
	result = libbfoverlay_handle_open_file_io_handle(
	          handle,
	          NULL,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          0,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_UNSUPPORTED_VALUE );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	/* Test error case where the handle is not open
	 */
	result = libbfoverlay_handle_close(
	          handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_MISSING );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	/* Test error case where the descriptor file is invalid
	 */
	result = libbfoverlay_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_UNSUPPORTED_VALUE );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_open_data_files(
	          handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_MISSING );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	result = bfoverlay_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening a valid descriptor file after the error
	 */
	result = bfoverlay_test_open_file_io_handle(
	          &file_io_handle,
	          (uint8_t *) bfoverlay_test_handle_layers_descriptor,
	          narrow_string_length(
	           bfoverlay_test_handle_layers_descriptor ),
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_close(
	          handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = bfoverlay_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case where the signature of the COW file is invalid
	 */
	result = bfoverlay_test_handle_write_temp_file(
	          "bfoverlay_test_handle_layers.cow",
	          (const uint8_t *) bfoverlay_test_handle_invalid_signature,
	          narrow_string_length(
	           bfoverlay_test_handle_invalid_signature ) );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bfoverlay_test_handle_open_descriptor(
	          &handle,
	          bfoverlay_test_handle_cow_only_descriptor,
	          LIBBFOVERLAY_OPEN_READ_WRITE,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_UNSUPPORTED_VALUE );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_get_size(
	          handle,
	          &size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_MISSING );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 0 );

	/* Clean up
	 */
	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	bfoverlay_test_handle_remove_files();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	bfoverlay_test_handle_remove_files();

	return( 0 );
}

/* Tests reading with a COW file that does not match the layers or has invalid blocks
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_handle_invalid_cow_file(
     void )
{
	uint8_t buffer[ 8192 ];
	uint8_t cow_file_data[ 4196 ];

	libbfoverlay_handle_t *handle = NULL;
	libcerror_error_t *error      = NULL;
	void *memcpy_result           = NULL;
	void *memset_result           = NULL;
	size64_t size                 = 0;
	ssize_t read_count            = 0;
	int result                    = 0;

	/* The size in the COW file header is 8192, the size of the base layer 4096, block 1 contains 100 bytes
	 */
	memset_result = memory_set(
	                 cow_file_data,
	                 0,
	                 sizeof( cow_file_data ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memcpy_result = memory_copy(
	                 cow_file_data,
	                 bfoverlay_test_handle_cow_file_header,
	                 sizeof( bfoverlay_test_handle_cow_file_header ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = bfoverlay_test_handle_write_temp_file(
	          "bfoverlay_test_handle_layers.cow",
	          cow_file_data,
	          sizeof( cow_file_data ) );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bfoverlay_test_handle_open_descriptor(
	          &handle,
	          bfoverlay_test_handle_data_and_cow_descriptor,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_get_size(
	          handle,
	          &size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 8192 );

	/* Test reading the base layer
	 */
	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              4096,
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4096 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 buffer[ 0 ],
	 81 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 4095 ]",
	 buffer[ 4095 ],
	 160 );

	/* Test error cases where the data is not in a layer
	 */
	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              16,
	              4096,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_GET_FAILED );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              8192,
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case where the COW block is smaller than the block size
	 */
	cow_file_data[ 55 ] = 1;

	result = bfoverlay_test_handle_write_temp_file(
	          "bfoverlay_test_handle_layers.cow",
	          cow_file_data,
	          sizeof( cow_file_data ) );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bfoverlay_test_handle_open_descriptor(
	          &handle,
	          bfoverlay_test_handle_data_and_cow_descriptor,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              16,
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_IO,
	          LIBCERROR_IO_ERROR_READ_FAILED );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	/* Test error case where the block number is out of bounds
	 */
	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cow_file_data[ 55 ] = 2;

	result = bfoverlay_test_handle_write_temp_file(
	          "bfoverlay_test_handle_layers.cow",
	          cow_file_data,
	          sizeof( cow_file_data ) );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bfoverlay_test_handle_open_descriptor(
	          &handle,
	          bfoverlay_test_handle_data_and_cow_descriptor,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              16,
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	bfoverlay_test_handle_remove_files();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	bfoverlay_test_handle_remove_files();

	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBBFOVERLAY_DLL_IMPORT )

/* Tests internal handle functions error cases
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_internal_handle_functions(
     void )
{
	uint8_t buffer[ 16 ];

	libbfoverlay_handle_t *handle                   = NULL;
	libbfoverlay_internal_handle_t *internal_handle = NULL;
	libbfoverlay_range_t *range                     = NULL;
	libcerror_error_t *error                        = NULL;
	off64_t offset                                  = 0;
	ssize_t read_count                              = 0;
	ssize_t write_count                             = 0;
	int range_index                                 = 0;
	int result                                      = 0;

	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_handle = (libbfoverlay_internal_handle_t *) handle;

	/* Test libbfoverlay_internal_handle_open_read error cases
	 */
	result = libbfoverlay_internal_handle_open_read(
	          NULL,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libbfoverlay_internal_handle_open_data_files error cases
	 */
	result = libbfoverlay_internal_handle_open_data_files(
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_handle->cow_file = (libbfoverlay_cow_file_t *) 0x12345678UL;

	result = libbfoverlay_internal_handle_open_data_files(
	          internal_handle,
	          &error );

	internal_handle->cow_file = NULL;

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_handle->cow_block_data = (uint8_t *) 0x12345678UL;

	result = libbfoverlay_internal_handle_open_data_files(
	          internal_handle,
	          &error );

	internal_handle->cow_block_data = NULL;

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libbfoverlay_internal_handle_open_determine_ranges error cases
	 */
	result = libbfoverlay_internal_handle_open_determine_ranges(
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_handle->ranges_array = (libcdata_array_t *) 0x12345678UL;

	result = libbfoverlay_internal_handle_open_determine_ranges(
	          internal_handle,
	          &error );

	internal_handle->ranges_array = NULL;

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libbfoverlay_internal_handle_get_range_at_offset error cases
	 */
	result = libbfoverlay_internal_handle_get_range_at_offset(
	          NULL,
	          0,
	          &range_index,
	          &range,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_internal_handle_get_range_at_offset(
	          internal_handle,
	          0,
	          NULL,
	          &range,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_internal_handle_get_range_at_offset(
	          internal_handle,
	          0,
	          &range_index,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libbfoverlay_internal_handle_read_buffer error cases
	 */
	read_count = libbfoverlay_internal_handle_read_buffer(
	              NULL,
	              buffer,
	              sizeof( buffer ),
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_handle->current_offset = -1;

	read_count = libbfoverlay_internal_handle_read_buffer(
	              internal_handle,
	              buffer,
	              sizeof( buffer ),
	              &error );

	internal_handle->current_offset = 0;

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libbfoverlay_internal_handle_write_buffer error cases
	 */
	write_count = libbfoverlay_internal_handle_write_buffer(
	               NULL,
	               buffer,
	               sizeof( buffer ),
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	write_count = libbfoverlay_internal_handle_write_buffer(
	               internal_handle,
	               buffer,
	               sizeof( buffer ),
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_handle->cow_file       = (libbfoverlay_cow_file_t *) 0x12345678UL;
	internal_handle->current_offset = -1;

	write_count = libbfoverlay_internal_handle_write_buffer(
	               internal_handle,
	               buffer,
	               sizeof( buffer ),
	               &error );

	internal_handle->current_offset = 0;

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	write_count = libbfoverlay_internal_handle_write_buffer(
	               internal_handle,
	               NULL,
	               sizeof( buffer ),
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	write_count = libbfoverlay_internal_handle_write_buffer(
	               internal_handle,
	               buffer,
	               (size_t) SSIZE_MAX + 1,
	               &error );

	internal_handle->cow_file = NULL;

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libbfoverlay_internal_handle_seek_offset error cases
	 */
	offset = libbfoverlay_internal_handle_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libbfoverlay_internal_handle_seek_offset(
	          internal_handle,
	          0,
	          -1,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libbfoverlay_internal_handle_seek_offset(
	          internal_handle,
	          -1,
	          SEEK_SET,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests read, write and resize with files that cannot be read or written
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_internal_handle_io_errors(
     void )
{
	uint8_t buffer[ 32 ];
	uint8_t write_buffer[ 32 ];

	libbfoverlay_handle_t *handle                   = NULL;
	libbfoverlay_internal_handle_t *internal_handle = NULL;
	libcerror_error_t *error                        = NULL;
	void *memset_result                             = NULL;
	size64_t size                                   = 0;
	ssize_t read_count                              = 0;
	ssize_t write_count                             = 0;
	int result                                      = 0;

	memset_result = memory_set(
	                 write_buffer,
	                 0xee,
	                 sizeof( write_buffer ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	remove(
	 "bfoverlay_test_handle_layers.cow" );

	result = bfoverlay_test_handle_open_descriptor(
	          &handle,
	          bfoverlay_test_handle_data_and_cow_descriptor,
	          LIBBFOVERLAY_OPEN_READ_WRITE,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_handle = (libbfoverlay_internal_handle_t *) handle;

	/* Test error cases where the COW file cannot be written
	 */
	result = libbfio_pool_reopen(
	          internal_handle->data_file_io_pool,
	          1,
	          LIBBFIO_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               16,
	               0,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_resize(
	          handle,
	          2048,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_get_size(
	          handle,
	          &size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 4096 );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              16,
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 buffer[ 0 ],
	 81 );

	/* Test error case where an existing COW block cannot be written
	 */
	result = libbfio_pool_reopen(
	          internal_handle->data_file_io_pool,
	          1,
	          LIBBFIO_OPEN_READ_WRITE,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               16,
	               0,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 16 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_reopen(
	          internal_handle->data_file_io_pool,
	          1,
	          LIBBFIO_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               32,
	               0,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              32,
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 32 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 15 ]",
	 buffer[ 15 ],
	 0xee );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 16 ]",
	 buffer[ 16 ],
	 97 );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "bfoverlay_test_handle_layers.cow" );

	result = bfoverlay_test_handle_open_descriptor(
	          &handle,
	          bfoverlay_test_handle_data_and_cow_descriptor,
	          LIBBFOVERLAY_OPEN_READ_WRITE,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_handle = (libbfoverlay_internal_handle_t *) handle;

	/* Test error cases where the data file cannot be read
	 */
	result = libbfio_pool_reopen(
	          internal_handle->data_file_io_pool,
	          0,
	          LIBBFIO_OPEN_WRITE,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              16,
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               16,
	               0,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases where the COW file cannot be read
	 */
	result = libbfio_pool_reopen(
	          internal_handle->data_file_io_pool,
	          1,
	          LIBBFIO_OPEN_WRITE,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              16,
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               16,
	               0,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	/* Test reading and writing with memset and memcpy failing
	 */
	remove(
	 "bfoverlay_test_handle_layers.cow" );

	result = bfoverlay_test_handle_open_descriptor(
	          &handle,
	          bfoverlay_test_handle_cow_only_descriptor,
	          LIBBFOVERLAY_OPEN_READ_WRITE,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	bfoverlay_test_memset_attempts_before_fail = 0;

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              16,
	              0,
	              &error );

	if( bfoverlay_test_memset_attempts_before_fail != -1 )
	{
		bfoverlay_test_memset_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		result = libcerror_error_matches(
		          error,
		          LIBCERROR_ERROR_DOMAIN_MEMORY,
		          LIBCERROR_MEMORY_ERROR_SET_FAILED );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		libcerror_error_free(
		 &error );
	}

	bfoverlay_test_memset_attempts_before_fail = 0;

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               16,
	               0,
	               &error );

	if( bfoverlay_test_memset_attempts_before_fail != -1 )
	{
		bfoverlay_test_memset_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "write_count",
		 write_count,
		 (ssize_t) -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		result = libcerror_error_matches(
		          error,
		          LIBCERROR_ERROR_DOMAIN_MEMORY,
		          LIBCERROR_MEMORY_ERROR_SET_FAILED );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		libcerror_error_free(
		 &error );
	}

	bfoverlay_test_memcpy_attempts_before_fail = 0;

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               16,
	               0,
	               &error );

	if( bfoverlay_test_memcpy_attempts_before_fail != -1 )
	{
		bfoverlay_test_memcpy_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "write_count",
		 write_count,
		 (ssize_t) -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		result = libcerror_error_matches(
		          error,
		          LIBCERROR_ERROR_DOMAIN_MEMORY,
		          LIBCERROR_MEMORY_ERROR_COPY_FAILED );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		libcerror_error_free(
		 &error );
	}

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               16,
	               0,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 16 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	bfoverlay_test_memcpy_attempts_before_fail = 0;

	read_count = libbfoverlay_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              16,
	              0,
	              &error );

	if( bfoverlay_test_memcpy_attempts_before_fail != -1 )
	{
		bfoverlay_test_memcpy_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		result = libcerror_error_matches(
		          error,
		          LIBCERROR_ERROR_DOMAIN_MEMORY,
		          LIBCERROR_MEMORY_ERROR_COPY_FAILED );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		libcerror_error_free(
		 &error );
	}

	/* Test writing with memset failing when clearing the data after the end of the last block
	 */
	result = libbfoverlay_handle_resize(
	          handle,
	          14000,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	bfoverlay_test_memset_attempts_before_fail = 1;

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               16,
	               13000,
	               &error );

	if( bfoverlay_test_memset_attempts_before_fail != -1 )
	{
		bfoverlay_test_memset_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "write_count",
		 write_count,
		 (ssize_t) -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		result = libcerror_error_matches(
		          error,
		          LIBCERROR_ERROR_DOMAIN_MEMORY,
		          LIBCERROR_MEMORY_ERROR_SET_FAILED );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		libcerror_error_free(
		 &error );
	}

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_BFOVERLAY_TEST_MEMORY ) */

	/* Clean up
	 */
	bfoverlay_test_handle_remove_files();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	bfoverlay_test_handle_remove_files();

	return( 0 );
}

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )

/* Layers that are not adjacent, hence every layer has its own range
 */
static const char *bfoverlay_test_handle_ascending_layers_descriptor =
 "# basic file overlay descriptor file\n"
 "layer: offset=0 size=16384\n"
 "layer: offset=512 size=16\n"
 "layer: offset=1024 size=16\n"
 "layer: offset=1536 size=16\n"
 "layer: offset=2048 size=16\n"
 "layer: offset=2560 size=16\n"
 "layer: offset=3072 size=16\n"
 "layer: offset=3584 size=16\n"
 "layer: offset=4096 size=16\n"
 "layer: offset=4608 size=16\n"
 "layer: offset=5120 size=16\n"
 "layer: offset=5632 size=16\n"
 "layer: offset=6144 size=16\n"
 "layer: offset=6656 size=16\n"
 "layer: offset=7168 size=16\n"
 "layer: offset=7680 size=16\n"
 "layer: offset=8192 size=16\n"
 "layer: offset=8704 size=16\n"
 "layer: offset=9216 size=16\n";

static const char *bfoverlay_test_handle_descending_layers_descriptor =
 "# basic file overlay descriptor file\n"
 "layer: offset=0 size=16384\n"
 "layer: offset=9216 size=16\n"
 "layer: offset=8704 size=16\n"
 "layer: offset=8192 size=16\n"
 "layer: offset=7680 size=16\n"
 "layer: offset=7168 size=16\n"
 "layer: offset=6656 size=16\n"
 "layer: offset=6144 size=16\n"
 "layer: offset=5632 size=16\n"
 "layer: offset=5120 size=16\n"
 "layer: offset=4608 size=16\n"
 "layer: offset=4096 size=16\n"
 "layer: offset=3584 size=16\n"
 "layer: offset=3072 size=16\n"
 "layer: offset=2560 size=16\n"
 "layer: offset=2048 size=16\n"
 "layer: offset=1536 size=16\n"
 "layer: offset=1024 size=16\n"
 "layer: offset=512 size=16\n";

#endif /* defined( HAVE_BFOVERLAY_TEST_MEMORY ) */

/* Tests the internal handle functions with missing values and failing memory functions
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_internal_handle_missing_values(
     void )
{
	libbfoverlay_handle_t *handle                   = NULL;
	libbfoverlay_internal_handle_t *internal_handle = NULL;
	libbfoverlay_range_t *range                     = NULL;
	libcerror_error_t *error                        = NULL;
	int range_index                                 = 0;
	int result                                      = 0;

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	int test_number                                 = 0;
#endif

	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_handle = (libbfoverlay_internal_handle_t *) handle;

	/* Test error cases where the descriptor file is missing
	 */
	result = libbfoverlay_internal_handle_open_data_files(
	          internal_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "internal_handle->data_file_io_pool",
	 internal_handle->data_file_io_pool );

	result = libbfoverlay_internal_handle_open_determine_ranges(
	          internal_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "internal_handle->ranges_array",
	 internal_handle->ranges_array );

	result = libcdata_array_free(
	          &( internal_handle->ranges_array ),
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case where the ranges array is missing
	 */
	result = libbfoverlay_internal_handle_get_range_at_offset(
	          internal_handle,
	          0,
	          &range_index,
	          &range,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "range",
	 range );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	/* Test libbfoverlay_handle_initialize with malloc failing for the read/write lock
	 */
	bfoverlay_test_malloc_attempts_before_fail = 1;

	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	if( bfoverlay_test_malloc_attempts_before_fail != -1 )
	{
		bfoverlay_test_malloc_attempts_before_fail = -1;

		result = libbfoverlay_handle_free(
		          &handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "handle",
		 handle );
	}

	/* Test libbfoverlay_handle_open and libbfoverlay_handle_open_data_files with malloc failing
	 */
	result = bfoverlay_test_handle_open_descriptor(
	          &handle,
	          bfoverlay_test_handle_mixed_layers_descriptor,
	          LIBBFOVERLAY_OPEN_READ_WRITE,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( test_number = 0;
	     test_number < 256;
	     test_number++ )
	{
		remove(
		 "bfoverlay_test_handle_layers.cow" );

		bfoverlay_test_malloc_attempts_before_fail = test_number;

		result = bfoverlay_test_handle_open_files(
		          &handle,
		          LIBBFOVERLAY_OPEN_READ_WRITE,
		          &error );

		if( bfoverlay_test_malloc_attempts_before_fail != -1 )
		{
			bfoverlay_test_malloc_attempts_before_fail = -1;

			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			BFOVERLAY_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		else
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}

		result = libbfoverlay_handle_free(
		          &handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "handle",
		 handle );
	}

	/* Test libbfoverlay_handle_open_data_files with memset failing
	 */
	for( test_number = 0;
	     test_number < 256;
	     test_number++ )
	{
		remove(
		 "bfoverlay_test_handle_layers.cow" );

		bfoverlay_test_memset_attempts_before_fail = test_number;

		result = bfoverlay_test_handle_open_files(
		          &handle,
		          LIBBFOVERLAY_OPEN_READ_WRITE,
		          &error );

		if( bfoverlay_test_memset_attempts_before_fail != -1 )
		{
			bfoverlay_test_memset_attempts_before_fail = -1;

			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			BFOVERLAY_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		else
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}

		result = libbfoverlay_handle_free(
		          &handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "handle",
		 handle );
	}

	/* Test libbfoverlay_handle_open_data_files with realloc failing when more than 16 layers and ranges are added
	 */
	result = bfoverlay_test_handle_open_descriptor(
	          &handle,
	          bfoverlay_test_handle_ascending_layers_descriptor,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		bfoverlay_test_realloc_attempts_before_fail = test_number;

		result = bfoverlay_test_handle_open_files(
		          &handle,
		          LIBBFOVERLAY_OPEN_READ,
		          &error );

		if( bfoverlay_test_realloc_attempts_before_fail != -1 )
		{
			bfoverlay_test_realloc_attempts_before_fail = -1;

			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			BFOVERLAY_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		else
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}

		result = libbfoverlay_handle_free(
		          &handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}

	result = bfoverlay_test_handle_open_descriptor(
	          &handle,
	          bfoverlay_test_handle_descending_layers_descriptor,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		bfoverlay_test_realloc_attempts_before_fail = test_number;

		result = bfoverlay_test_handle_open_files(
		          &handle,
		          LIBBFOVERLAY_OPEN_READ,
		          &error );

		if( bfoverlay_test_realloc_attempts_before_fail != -1 )
		{
			bfoverlay_test_realloc_attempts_before_fail = -1;

			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			BFOVERLAY_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		else
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}

		result = libbfoverlay_handle_free(
		          &handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* defined( HAVE_BFOVERLAY_TEST_MEMORY ) */

	/* Clean up
	 */
	bfoverlay_test_handle_remove_files();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	bfoverlay_test_handle_remove_files();

	return( 0 );
}

/* IO handle functions that fail, the IO handle contains the number of times that closing it fails
 * before it is no longer open or -1 if it cannot be determined if it is open
 */
static int bfoverlay_test_handle_io_handle_close(
            intptr_t *io_handle,
            libcerror_error_t **error )
{
	*( (int *) io_handle ) -= 1;

	libcerror_error_set(
	 error,
	 LIBCERROR_ERROR_DOMAIN_IO,
	 LIBCERROR_IO_ERROR_CLOSE_FAILED,
	 "bfoverlay_test_handle_io_handle_close: unable to close." );

	return( -1 );
}

static int bfoverlay_test_handle_io_handle_is_open(
            intptr_t *io_handle,
            libcerror_error_t **error )
{
	int number_of_times = 0;

	number_of_times = *( (int *) io_handle );

	if( number_of_times < 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "bfoverlay_test_handle_io_handle_is_open: unable to determine if open." );

		return( -1 );
	}
	if( number_of_times > 0 )
	{
		return( 1 );
	}
	return( 0 );
}

/* This function must not be called when it cannot be determined if the IO handle is open
 */
static int bfoverlay_test_handle_io_handle_get_size(
            intptr_t *io_handle,
            size64_t *size,
            libcerror_error_t **error BFOVERLAY_TEST_ATTRIBUTE_UNUSED )
{
	BFOVERLAY_TEST_UNREFERENCED_PARAMETER( error )

	*( (int *) io_handle ) = 0;

	*size = 0;

	return( 1 );
}

/* Creates a file IO handle that cannot be closed
 * Returns 1 if successful or -1 on error
 */
static int bfoverlay_test_handle_create_file_io_handle(
            libbfio_handle_t **file_io_handle,
            int *number_of_times,
            libcerror_error_t **error )
{
	return( libbfio_handle_initialize(
	         file_io_handle,
	         (intptr_t *) number_of_times,
	         NULL,
	         NULL,
	         NULL,
	         &bfoverlay_test_handle_io_handle_close,
	         NULL,
	         NULL,
	         NULL,
	         NULL,
	         &bfoverlay_test_handle_io_handle_is_open,
	         &bfoverlay_test_handle_io_handle_get_size,
	         LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED | LIBBFIO_FLAG_IO_HANDLE_CLONE_BY_REFERENCE,
	         error ) );
}

/* Tests error cases where the file IO handle or pool cannot be closed
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_internal_handle_close_error_cases(
     void )
{
	libbfoverlay_handle_t *handle                   = NULL;
	libbfio_handle_t *file_io_handle                = NULL;
	libbfio_pool_t *file_io_pool                    = NULL;
	libbfoverlay_internal_handle_t *internal_handle = NULL;
	libcerror_error_t *error                        = NULL;
	int number_of_times                             = 0;
	int result                                      = 0;
	int test_number                                 = 0;

	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_handle = (libbfoverlay_internal_handle_t *) handle;

	/* Test error case where it cannot be determined if the file IO handle is open
	 */
	number_of_times = -1;

	result = bfoverlay_test_handle_create_file_io_handle(
	          &file_io_handle,
	          &number_of_times,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_GET_FAILED );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "number_of_times",
	 number_of_times,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "internal_handle->file_io_handle",
	 internal_handle->file_io_handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "internal_handle->descriptor_file",
	 internal_handle->descriptor_file );

	number_of_times = 0;

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* The close function fails once when the IO handle is closed or also when it is freed
	 */
	for( test_number = 1;
	     test_number <= 2;
	     test_number++ )
	{
		/* Test error case where the file IO handle cannot be closed, the handle is closed nevertheless
		 */
		result = libbfoverlay_handle_initialize(
		          &handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		internal_handle = (libbfoverlay_internal_handle_t *) handle;

		number_of_times = test_number;

		result = bfoverlay_test_handle_create_file_io_handle(
		          &file_io_handle,
		          &number_of_times,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		internal_handle->file_io_handle                    = file_io_handle;
		internal_handle->file_io_handle_opened_in_library  = 1;
		internal_handle->file_io_handle_created_in_library = 1;
		file_io_handle                                     = NULL;

		result = libbfoverlay_handle_close(
		          handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		result = libcerror_error_matches(
		          error,
		          LIBCERROR_ERROR_DOMAIN_IO,
		          LIBCERROR_IO_ERROR_CLOSE_FAILED );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		libcerror_error_free(
		 &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "number_of_times",
		 number_of_times,
		 0 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "internal_handle->file_io_handle",
		 internal_handle->file_io_handle );

		result = libbfoverlay_handle_close(
		          handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		result = libcerror_error_matches(
		          error,
		          LIBCERROR_ERROR_DOMAIN_RUNTIME,
		          LIBCERROR_RUNTIME_ERROR_VALUE_MISSING );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		libcerror_error_free(
		 &error );

		/* Test error case where the data file IO pool cannot be closed, the handle is freed nevertheless
		 */
		number_of_times = test_number;

		result = bfoverlay_test_handle_create_file_io_handle(
		          &file_io_handle,
		          &number_of_times,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_pool_initialize(
		          &file_io_pool,
		          1,
		          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_pool_set_handle(
		          file_io_pool,
		          0,
		          file_io_handle,
		          LIBBFIO_OPEN_READ,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		file_io_handle = NULL;

		result = libbfio_file_initialize(
		          &( internal_handle->file_io_handle ),
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		internal_handle->file_io_handle_created_in_library    = 1;
		internal_handle->data_file_io_pool                    = file_io_pool;
		internal_handle->data_file_io_pool_created_in_library = 1;
		file_io_pool                                          = NULL;

		result = libbfoverlay_handle_free(
		          &handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		result = libcerror_error_matches(
		          error,
		          LIBCERROR_ERROR_DOMAIN_IO,
		          LIBCERROR_IO_ERROR_CLOSE_FAILED );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		libcerror_error_free(
		 &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "number_of_times",
		 number_of_times,
		 0 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "handle",
		 handle );
	}

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests error cases where layers, ranges or file statistics are missing or invalid
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_internal_handle_missing_entries(
     void )
{
	uint8_t buffer[ 32 ] = {
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

	libbfoverlay_handle_t *handle                   = NULL;
	libbfoverlay_internal_handle_t *internal_handle = NULL;
	libbfoverlay_range_t *range                     = NULL;
	libcerror_error_t *error                        = NULL;
	size32_t block_size                             = 0;
	ssize_t read_count                              = 0;
	ssize_t write_count                             = 0;
	int entry_index                                 = 0;
	int result                                      = 0;

#if defined( BFOVERLAY_TEST_STAT_HOOKS )
	int test_number                                 = 0;
#endif

	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_handle = (libbfoverlay_internal_handle_t *) handle;

	/* Test error cases where a layer is missing
	 */
	result = libbfoverlay_descriptor_file_initialize(
	          &( internal_handle->descriptor_file ),
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_append_entry(
	          internal_handle->descriptor_file->layers_array,
	          &entry_index,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_internal_handle_open_data_files(
	          internal_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_MISSING );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "internal_handle->data_file_io_pool",
	 internal_handle->data_file_io_pool );

	result = libbfoverlay_internal_handle_open_determine_ranges(
	          internal_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_MISSING );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_descriptor_file_free(
	          &( internal_handle->descriptor_file ),
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case where the second range is missing, the data before it is read
	 */
	result = libbfoverlay_range_initialize(
	          &range,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	range->start_offset = 0;
	range->end_offset   = 16;
	range->size         = 16;
	range->flags        = LIBBFOVERLAY_RANGE_FLAG_IS_SPARSE;

	result = libcdata_array_append_entry(
	          internal_handle->ranges_array,
	          &entry_index,
	          (intptr_t *) range,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	range = NULL;

	result = libcdata_array_append_entry(
	          internal_handle->ranges_array,
	          &entry_index,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_handle->size = 32;

	read_count = libbfoverlay_internal_handle_read_buffer(
	              internal_handle,
	              buffer,
	              sizeof( buffer ),
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_MISSING );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "internal_handle->current_offset",
	 (int64_t) internal_handle->current_offset,
	 (int64_t) 16 );

	result = libcdata_array_free(
	          &( internal_handle->ranges_array ),
	          (int (*)(intptr_t **, libcerror_error_t **)) &libbfoverlay_range_free,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case where the block size of the COW file is out of bounds
	 */
	remove(
	 "bfoverlay_test_handle_layers.cow" );

	result = bfoverlay_test_handle_open_descriptor(
	          &handle,
	          bfoverlay_test_handle_data_and_cow_descriptor,
	          LIBBFOVERLAY_OPEN_READ_WRITE,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_handle = (libbfoverlay_internal_handle_t *) handle;

	block_size = internal_handle->cow_file->block_size;

	internal_handle->cow_file->block_size = MEMORY_MAXIMUM_ALLOCATION_SIZE + 1;

	write_count = libbfoverlay_handle_write_buffer(
	               handle,
	               buffer,
	               16,
	               &error );

	internal_handle->cow_file->block_size = block_size;

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( BFOVERLAY_TEST_STAT_HOOKS )
	/* Test libbfoverlay_handle_open_data_files with stat and fstat failing
	 */
	remove(
	 "bfoverlay_test_handle_layers.cow" );

	bfoverlay_test_stat_attempts_before_fail = 0;

	result = bfoverlay_test_handle_open_files(
	          &handle,
	          LIBBFOVERLAY_OPEN_READ,
	          &error );

	if( bfoverlay_test_stat_attempts_before_fail != -1 )
	{
		bfoverlay_test_stat_attempts_before_fail = -1;

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		bfoverlay_test_fstat_attempts_before_fail = test_number;

		result = bfoverlay_test_handle_open_files(
		          &handle,
		          LIBBFOVERLAY_OPEN_READ,
		          &error );

		if( bfoverlay_test_fstat_attempts_before_fail != -1 )
		{
			bfoverlay_test_fstat_attempts_before_fail = -1;

			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			BFOVERLAY_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		else
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}

		result = libbfoverlay_handle_free(
		          &handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* defined( BFOVERLAY_TEST_STAT_HOOKS ) */

	/* Clean up
	 */
	bfoverlay_test_handle_remove_files();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( range != NULL )
	{
		libbfoverlay_range_free(
		 &range,
		 NULL );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	bfoverlay_test_handle_remove_files();

	return( 0 );
}

#if defined( HAVE_BFOVERLAY_TEST_RWLOCK )

/* Tests the handle functions with the read/write lock failing
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_internal_handle_read_write_lock(
     void )
{
	uint8_t buffer[ 16 ] = {
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

	libbfoverlay_handle_t *handle                   = NULL;
	libbfio_handle_t *file_io_handle                = NULL;
	libbfio_pool_t *file_io_pool                    = NULL;
	libbfoverlay_internal_handle_t *internal_handle = NULL;
	libcerror_error_t *error                        = NULL;
	size64_t size                                   = 0;
	off64_t offset                                  = 0;
	ssize_t write_count                             = 0;
	int result                                      = 0;

	remove(
	 "bfoverlay_test_handle_layers.cow" );

	/* Write the descriptor and data files
	 */
	result = bfoverlay_test_handle_open_descriptor(
	          &handle,
	          bfoverlay_test_handle_data_and_cow_descriptor,
	          LIBBFOVERLAY_OPEN_READ_WRITE,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_handle = (libbfoverlay_internal_handle_t *) handle;

	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_file_set_name(
	          file_io_handle,
	          "bfoverlay_test_handle_layers_desc.txt",
	          narrow_string_length(
	           "bfoverlay_test_handle_layers_desc.txt" ),
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libbfoverlay_handle_open_file_io_handle with the read/write lock failing
	 */
	bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libbfoverlay_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBBFOVERLAY_OPEN_READ_WRITE,
	          &error );

	if( bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "internal_handle->file_io_handle",
		 internal_handle->file_io_handle );
	}

	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBBFOVERLAY_OPEN_READ_WRITE,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libbfoverlay_handle_open_data_files with the read/write lock failing
	 */
	bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libbfoverlay_handle_open_data_files(
	          handle,
	          &error );

	if( bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libbfoverlay_handle_open_data_files(
	          handle,
	          &error );

	if( bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	/* Test libbfoverlay_handle_open_data_files_file_io_pool with the read/write lock failing
	 */
	file_io_pool                       = internal_handle->data_file_io_pool;
	internal_handle->data_file_io_pool = NULL;

	bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libbfoverlay_handle_open_data_files_file_io_pool(
	          handle,
	          NULL,
	          &error );

	if( bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libbfoverlay_handle_open_data_files_file_io_pool(
	          handle,
	          NULL,
	          &error );

	if( bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	internal_handle->data_file_io_pool = file_io_pool;
	file_io_pool                       = NULL;

	/* Test libbfoverlay_handle_write_buffer with the read/write lock failing
	 */
	bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	write_count = libbfoverlay_handle_write_buffer(
	               handle,
	               buffer,
	               16,
	               &error );

	if( bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "write_count",
		 write_count,
		 (ssize_t) -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	write_count = libbfoverlay_handle_write_buffer(
	               handle,
	               buffer,
	               16,
	               &error );

	if( bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "write_count",
		 write_count,
		 (ssize_t) -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	/* Test libbfoverlay_handle_write_buffer_at_offset with the read/write lock failing
	 */
	bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               buffer,
	               16,
	               0,
	               &error );

	if( bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "write_count",
		 write_count,
		 (ssize_t) -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	write_count = libbfoverlay_handle_write_buffer_at_offset(
	               handle,
	               buffer,
	               16,
	               0,
	               &error );

	if( bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
		 "write_count",
		 write_count,
		 (ssize_t) -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	/* Test libbfoverlay_handle_resize with the read/write lock failing
	 */
	bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libbfoverlay_handle_resize(
	          handle,
	          2048,
	          &error );

	if( bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_UINT64(
		 "internal_handle->size",
		 internal_handle->size,
		 (uint64_t) 4096 );
	}

	bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libbfoverlay_handle_resize(
	          handle,
	          2048,
	          &error );

	if( bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	/* Test libbfoverlay_handle_get_offset with the read/write lock failing
	 */
	bfoverlay_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libbfoverlay_handle_get_offset(
	          handle,
	          &offset,
	          &error );

	if( bfoverlay_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libbfoverlay_handle_get_offset(
	          handle,
	          &offset,
	          &error );

	if( bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	/* Test libbfoverlay_handle_get_size with the read/write lock failing
	 */
	bfoverlay_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libbfoverlay_handle_get_size(
	          handle,
	          &size,
	          &error );

	if( bfoverlay_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libbfoverlay_handle_get_size(
	          handle,
	          &size,
	          &error );

	if( bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	/* Test libbfoverlay_handle_close with the read/write lock failing
	 */
	bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libbfoverlay_handle_close(
	          handle,
	          &error );

	if( bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "internal_handle->file_io_handle",
		 internal_handle->file_io_handle );
	}

	bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libbfoverlay_handle_close(
	          handle,
	          &error );

	if( bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "internal_handle->file_io_handle",
		 internal_handle->file_io_handle );
	}

	/* Test libbfoverlay_handle_free with the read/write lock failing
	 */
	bfoverlay_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	if( bfoverlay_test_pthread_rwlock_destroy_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_destroy_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "handle",
		 handle );
	}

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libbfoverlay_handle_initialize with the read/write lock failing
	 */
	bfoverlay_test_pthread_rwlock_init_attempts_before_fail = 0;

	result = libbfoverlay_handle_initialize(
	          &handle,
	          &error );

	if( bfoverlay_test_pthread_rwlock_init_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_rwlock_init_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "handle",
		 handle );
	}

	result = libbfoverlay_handle_free(
	          &handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	bfoverlay_test_handle_remove_files();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	bfoverlay_test_handle_remove_files();

	return( 0 );
}

#endif /* defined( HAVE_BFOVERLAY_TEST_RWLOCK ) */

#endif /* defined( __GNUC__ ) && !defined( LIBBFOVERLAY_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	uint8_t temp_data[ 4096 ];

	libbfio_handle_t *file_io_handle = NULL;
	libbfoverlay_handle_t *handle    = NULL;
	libcerror_error_t *error         = NULL;
	system_character_t *source       = NULL;
	system_integer_t option          = 0;
	size_t buffer_index              = 0;
	size_t string_length             = 0;
	int created_temp_source          = 0;
	int result                       = 0;

	while( ( option = bfoverlay_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( BFOVERLAY_TEST_HANDLE_VERBOSE )
	libbfoverlay_notify_set_verbose(
	 1 );
	libbfoverlay_notify_set_stream(
	 stderr,
	 NULL );
#endif

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_handle_initialize",
	 bfoverlay_test_handle_initialize );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_handle_free",
	 bfoverlay_test_handle_free );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_handle_write_buffer",
	 bfoverlay_test_handle_write_buffer );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_handle_write_buffer_at_offset",
	 bfoverlay_test_handle_write_buffer_at_offset );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_handle_resize",
	 bfoverlay_test_handle_resize );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_handle_open_data_files",
	 bfoverlay_test_handle_open_data_files );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_handle_open_data_files_file_io_pool",
	 bfoverlay_test_handle_open_data_files_file_io_pool );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_handle_cow_io",
	 bfoverlay_test_handle_cow_io );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_handle_read_layers",
	 bfoverlay_test_handle_read_layers );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_handle_read_mixed_layers",
	 bfoverlay_test_handle_read_mixed_layers );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_handle_cow_blocks",
	 bfoverlay_test_handle_cow_blocks );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_handle_open_error_cases",
	 bfoverlay_test_handle_open_error_cases );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_handle_invalid_cow_file",
	 bfoverlay_test_handle_invalid_cow_file );

#if defined( __GNUC__ ) && !defined( LIBBFOVERLAY_DLL_IMPORT )

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_internal_handle_functions",
	 bfoverlay_test_internal_handle_functions );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_internal_handle_io_errors",
	 bfoverlay_test_internal_handle_io_errors );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_internal_handle_missing_values",
	 bfoverlay_test_internal_handle_missing_values );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_internal_handle_close_error_cases",
	 bfoverlay_test_internal_handle_close_error_cases );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_internal_handle_missing_entries",
	 bfoverlay_test_internal_handle_missing_entries );

#if defined( HAVE_BFOVERLAY_TEST_RWLOCK )

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_internal_handle_read_write_lock",
	 bfoverlay_test_internal_handle_read_write_lock );

#endif /* defined( HAVE_BFOVERLAY_TEST_RWLOCK ) */

#endif /* defined( __GNUC__ ) && !defined( LIBBFOVERLAY_DLL_IMPORT ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source == NULL )
	{
		for( buffer_index = 0;
		     buffer_index < sizeof( temp_data );
		     buffer_index++ )
		{
			temp_data[ buffer_index ] = (uint8_t) ( buffer_index & 0xff );
		}
		result = bfoverlay_test_handle_write_temp_file(
		          "bfoverlay_test_handle_data.raw",
		          temp_data,
		          sizeof( temp_data ) );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		string_length = narrow_string_length(
		                 bfoverlay_test_handle_temp_descriptor );

		result = bfoverlay_test_handle_write_temp_file(
		          "bfoverlay_test_handle_desc.txt",
		          (const uint8_t *) bfoverlay_test_handle_temp_descriptor,
		          string_length );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		source              = _SYSTEM_STRING( "bfoverlay_test_handle_desc.txt" );
		created_temp_source = 1;
	}
	if( source != NULL )
	{
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( result != 0 )
	{
		BFOVERLAY_TEST_RUN_WITH_ARGS(
		 "libbfoverlay_handle_open",
		 bfoverlay_test_handle_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		BFOVERLAY_TEST_RUN_WITH_ARGS(
		 "libbfoverlay_handle_open_wide",
		 bfoverlay_test_handle_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		BFOVERLAY_TEST_RUN_WITH_ARGS(
		 "libbfoverlay_handle_open_file_io_handle",
		 bfoverlay_test_handle_open_file_io_handle,
		 source );

		BFOVERLAY_TEST_RUN(
		 "libbfoverlay_handle_close",
		 bfoverlay_test_handle_close );

		BFOVERLAY_TEST_RUN_WITH_ARGS(
		 "libbfoverlay_handle_open_close",
		 bfoverlay_test_handle_open_close,
		 source );

		/* Initialize handle for tests
		 */
		result = bfoverlay_test_handle_open_source(
		          &handle,
		          file_io_handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
		 "handle",
		 handle );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		BFOVERLAY_TEST_RUN_WITH_ARGS(
		 "libbfoverlay_handle_signal_abort",
		 bfoverlay_test_handle_signal_abort,
		 handle );

		BFOVERLAY_TEST_RUN_WITH_ARGS(
		 "libbfoverlay_handle_read_buffer",
		 bfoverlay_test_handle_read_buffer,
		 handle );

		BFOVERLAY_TEST_RUN_WITH_ARGS(
		 "libbfoverlay_handle_read_buffer_at_offset",
		 bfoverlay_test_handle_read_buffer_at_offset,
		 handle );

		BFOVERLAY_TEST_RUN_WITH_ARGS(
		 "libbfoverlay_handle_seek_offset",
		 bfoverlay_test_handle_seek_offset,
		 handle );

		BFOVERLAY_TEST_RUN_WITH_ARGS(
		 "libbfoverlay_handle_get_offset",
		 bfoverlay_test_handle_get_offset,
		 handle );

		BFOVERLAY_TEST_RUN_WITH_ARGS(
		 "libbfoverlay_handle_get_size",
		 bfoverlay_test_handle_get_size,
		 handle );

		/* Clean up
		 */
		result = bfoverlay_test_handle_close_source(
		          &handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "handle",
		 handle );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( created_temp_source != 0 )
	{
		remove(
		 "bfoverlay_test_handle_data.raw" );
		remove(
		 "bfoverlay_test_handle_desc.txt" );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libbfoverlay_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( created_temp_source != 0 )
	{
		remove(
		 "bfoverlay_test_handle_data.raw" );
		remove(
		 "bfoverlay_test_handle_desc.txt" );
	}
	return( EXIT_FAILURE );
}

