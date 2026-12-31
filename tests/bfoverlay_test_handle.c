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

#include "bfoverlay_test_functions.h"
#include "bfoverlay_test_getopt.h"
#include "bfoverlay_test_libbfio.h"
#include "bfoverlay_test_libbfoverlay.h"
#include "bfoverlay_test_libcerror.h"
#include "bfoverlay_test_macros.h"
#include "bfoverlay_test_memory.h"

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
	              BFOVERLAY_TEST_PARTITION_READ_BUFFER_SIZE,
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
	              BFOVERLAY_TEST_PARTITION_READ_BUFFER_SIZE,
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

#if defined( __GNUC__ ) && !defined( LIBBFOVERLAY_DLL_IMPORT )

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_internal_handle_functions",
	 bfoverlay_test_internal_handle_functions );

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

