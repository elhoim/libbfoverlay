/*
 * Library notification functions test program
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

#include "bfoverlay_test_function_hooks.h"
#include "bfoverlay_test_libbfoverlay.h"
#include "bfoverlay_test_libcerror.h"
#include "bfoverlay_test_macros.h"
#include "bfoverlay_test_unused.h"

/* Tests the libbfoverlay_notify_set_verbose function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_notify_set_verbose(
     void )
{
	/* Test invocation of function only
	 */
	libbfoverlay_notify_set_verbose(
	 0 );

	return( 1 );
}

/* Tests the libbfoverlay_notify_set_stream function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_notify_set_stream(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libbfoverlay_notify_set_stream(
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( BFOVERLAY_TEST_FUNCTION_HOOKS )
	/* Test error cases
	 */
	result = libbfoverlay_notify_stream_open(
	          "notify_stream.log",
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	bfoverlay_test_fclose_attempts_before_fail = 0;

	result = libbfoverlay_notify_set_stream(
	          NULL,
	          &error );

	if( bfoverlay_test_fclose_attempts_before_fail != -1 )
	{
		bfoverlay_test_fclose_attempts_before_fail = -1;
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
	/* Close the stream left open by the failed close attempt
	 */
	result = libbfoverlay_notify_stream_close(
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbfoverlay_notify_stream_open function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_notify_stream_open(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libbfoverlay_notify_stream_open(
	          "notify_stream.log",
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
	result = libbfoverlay_notify_stream_open(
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
	result = libbfoverlay_notify_stream_close(
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	return( 0 );
}

/* Tests the libbfoverlay_notify_stream_close function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_notify_stream_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libbfoverlay_notify_stream_close(
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( BFOVERLAY_TEST_FUNCTION_HOOKS )
	/* Test error cases
	 */
	result = libbfoverlay_notify_stream_open(
	          "notify_stream.log",
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	bfoverlay_test_fclose_attempts_before_fail = 0;

	result = libbfoverlay_notify_stream_close(
	          &error );

	if( bfoverlay_test_fclose_attempts_before_fail != -1 )
	{
		bfoverlay_test_fclose_attempts_before_fail = -1;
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
	/* Close the stream left open by the failed close attempt
	 */
	result = libbfoverlay_notify_stream_close(
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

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

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_notify_set_verbose",
	 bfoverlay_test_notify_set_verbose )

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_notify_set_stream",
	 bfoverlay_test_notify_set_stream )

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_notify_stream_open",
	 bfoverlay_test_notify_stream_open )

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_notify_stream_close",
	 bfoverlay_test_notify_stream_close )

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
