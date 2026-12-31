/*
 * Library range type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "bfoverlay_test_libbfoverlay.h"
#include "bfoverlay_test_libcdata.h"
#include "bfoverlay_test_libcerror.h"
#include "bfoverlay_test_macros.h"
#include "bfoverlay_test_memory.h"
#include "bfoverlay_test_unused.h"

#include "../libbfoverlay/libbfoverlay_range.h"

#if defined( __GNUC__ ) && !defined( LIBBFOVERLAY_DLL_IMPORT )

/* Tests the libbfoverlay_range_initialize function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_range_initialize(
     void )
{
	libbfoverlay_range_t *range     = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libbfoverlay_range_initialize(
	          &range,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "range",
	 range );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_range_free(
	          &range,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "range",
	 range );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbfoverlay_range_initialize(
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

	range = (libbfoverlay_range_t *) 0x12345678UL;

	result = libbfoverlay_range_initialize(
	          &range,
	          &error );

	range = NULL;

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
		/* Test libbfoverlay_range_initialize with malloc failing
		 */
		bfoverlay_test_malloc_attempts_before_fail = test_number;

		result = libbfoverlay_range_initialize(
		          &range,
		          &error );

		if( bfoverlay_test_malloc_attempts_before_fail != -1 )
		{
			bfoverlay_test_malloc_attempts_before_fail = -1;

			if( range != NULL )
			{
				libbfoverlay_range_free(
				 &range,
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
			 "range",
			 range );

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
		/* Test libbfoverlay_range_initialize with memset failing
		 */
		bfoverlay_test_memset_attempts_before_fail = test_number;

		result = libbfoverlay_range_initialize(
		          &range,
		          &error );

		if( bfoverlay_test_memset_attempts_before_fail != -1 )
		{
			bfoverlay_test_memset_attempts_before_fail = -1;

			if( range != NULL )
			{
				libbfoverlay_range_free(
				 &range,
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
			 "range",
			 range );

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
	if( range != NULL )
	{
		libbfoverlay_range_free(
		 &range,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbfoverlay_range_free function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_range_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libbfoverlay_range_free(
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

/* Tests the libbfoverlay_range_compare function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_range_compare(
     void )
{
	libbfoverlay_range_t *first_range  = NULL;
	libbfoverlay_range_t *second_range = NULL;
	libcerror_error_t *error           = NULL;
	int result                         = 0;

	/* Initialize test
	 */
	result = libbfoverlay_range_initialize(
	          &first_range,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "first_range",
			 first_range );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
			 error );

	result = libbfoverlay_range_initialize(
	          &second_range,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
			 result,
			 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "second_range",
			 second_range );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
			 error );

	/* Test regular cases
	 */
	first_range->start_offset  = 0;
	first_range->end_offset    = 1024;

	second_range->start_offset = 2048;
	second_range->end_offset   = 4096;

	result = libbfoverlay_range_compare(
	          first_range,
	          second_range,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
			 result,
			 LIBCDATA_COMPARE_LESS );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
			 error );

	/* Test regular case where the end offset of the first range
	 * is adjacent to the start offset of the second range
	 * note that the end offset is the upper bound of the range
	 * and is not considered part of the range
	 */
	second_range->start_offset = 1024;

	result = libbfoverlay_range_compare(
	          first_range,
	          second_range,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
			 result,
			 LIBCDATA_COMPARE_LESS );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
			 error );

	/* Test regular case where the ranges overlap
	 */
	second_range->start_offset = 512;
	second_range->end_offset   = 2048;

	result = libbfoverlay_range_compare(
	          first_range,
	          second_range,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
			 result,
			 LIBCDATA_COMPARE_EQUAL );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
			 error );

	/* Test regular case where the first range starts
	 * after the end offset of the second range
	 */
	first_range->start_offset  = 2048;
	first_range->end_offset    = 4096;

	result = libbfoverlay_range_compare(
	          first_range,
	          second_range,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
			 result,
			 LIBCDATA_COMPARE_GREATER );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
			 error );

	/* Test error cases
	 */
	result = libbfoverlay_range_compare(
	          NULL,
	          second_range,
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

	result = libbfoverlay_range_compare(
	          first_range,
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
	result = libbfoverlay_range_free(
	          &first_range,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
			 result,
			 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "first_range",
			 first_range );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
			 error );

	result = libbfoverlay_range_free(
	          &second_range,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
			 result,
			 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "second_range",
			 second_range );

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
	if( first_range != NULL )
	{
		libbfoverlay_range_free(
		 &first_range,
		 NULL );
	}
	if( second_range != NULL )
	{
		libbfoverlay_range_free(
		 &second_range,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBBFOVERLAY_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc BFOVERLAY_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] BFOVERLAY_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc BFOVERLAY_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] BFOVERLAY_TEST_ATTRIBUTE_UNUSED )
#endif
{
	BFOVERLAY_TEST_UNREFERENCED_PARAMETER( argc )
	BFOVERLAY_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBBFOVERLAY_DLL_IMPORT )

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_range_initialize",
	 bfoverlay_test_range_initialize );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_range_free",
	 bfoverlay_test_range_free );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_range_compare",
	 bfoverlay_test_range_compare );

#endif /* defined( __GNUC__ ) && !defined( LIBBFOVERLAY_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBBFOVERLAY_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

