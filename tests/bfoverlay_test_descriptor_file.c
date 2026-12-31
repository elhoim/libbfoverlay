/*
 * Library descriptor_file type test program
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
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "bfoverlay_test_functions.h"
#include "bfoverlay_test_libbfio.h"
#include "bfoverlay_test_libbfoverlay.h"
#include "bfoverlay_test_libcerror.h"
#include "bfoverlay_test_macros.h"
#include "bfoverlay_test_memory.h"
#include "bfoverlay_test_unused.h"

#include "../libbfoverlay/libbfoverlay_descriptor_file.h"

uint8_t bfoverlay_test_descriptor_file_data1[ 138 ] = {
	0x23, 0x20, 0x62, 0x61, 0x73, 0x69, 0x63, 0x20, 0x66, 0x69, 0x6c, 0x65, 0x20, 0x6f, 0x76, 0x65,
	0x72, 0x6c, 0x61, 0x79, 0x20, 0x64, 0x65, 0x73, 0x63, 0x72, 0x69, 0x70, 0x74, 0x6f, 0x72, 0x20,
	0x66, 0x69, 0x6c, 0x65, 0x0a, 0x6c, 0x61, 0x79, 0x65, 0x72, 0x3a, 0x20, 0x6f, 0x66, 0x66, 0x73,
	0x65, 0x74, 0x3d, 0x30, 0x20, 0x73, 0x69, 0x7a, 0x65, 0x3d, 0x32, 0x31, 0x34, 0x37, 0x34, 0x38,
	0x33, 0x36, 0x34, 0x38, 0x0a, 0x6c, 0x61, 0x79, 0x65, 0x72, 0x3a, 0x20, 0x6f, 0x66, 0x66, 0x73,
	0x65, 0x74, 0x3d, 0x31, 0x36, 0x37, 0x37, 0x37, 0x32, 0x31, 0x36, 0x20, 0x73, 0x69, 0x7a, 0x65,
	0x3d, 0x31, 0x30, 0x37, 0x33, 0x37, 0x34, 0x31, 0x38, 0x32, 0x34, 0x20, 0x66, 0x69, 0x6c, 0x65,
	0x3d, 0x22, 0x6e, 0x74, 0x66, 0x73, 0x2e, 0x72, 0x61, 0x77, 0x22, 0x20, 0x66, 0x69, 0x6c, 0x65,
	0x5f, 0x6f, 0x66, 0x66, 0x73, 0x65, 0x74, 0x3d, 0x30, 0x0a };

#if defined( __GNUC__ ) && !defined( LIBBFOVERLAY_DLL_IMPORT )

/* Tests the libbfoverlay_descriptor_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_descriptor_file_initialize(
     void )
{
	libbfoverlay_descriptor_file_t *descriptor_file = NULL;
	libcerror_error_t *error                        = NULL;
	int result                                      = 0;

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	int number_of_malloc_fail_tests                 = 2;
	int number_of_memset_fail_tests                 = 1;
	int test_number                                 = 0;
#endif

	/* Test regular cases
	 */
	result = libbfoverlay_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file",
	 descriptor_file );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_descriptor_file_free(
	          &descriptor_file,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "descriptor_file",
	 descriptor_file );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbfoverlay_descriptor_file_initialize(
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

	descriptor_file = (libbfoverlay_descriptor_file_t *) 0x12345678UL;

	result = libbfoverlay_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	descriptor_file = NULL;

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
		/* Test libbfoverlay_descriptor_file_initialize with malloc failing
		 */
		bfoverlay_test_malloc_attempts_before_fail = test_number;

		result = libbfoverlay_descriptor_file_initialize(
		          &descriptor_file,
		          &error );

		if( bfoverlay_test_malloc_attempts_before_fail != -1 )
		{
			bfoverlay_test_malloc_attempts_before_fail = -1;

			if( descriptor_file != NULL )
			{
				libbfoverlay_descriptor_file_free(
				 &descriptor_file,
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
			 "descriptor_file",
			 descriptor_file );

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
		/* Test libbfoverlay_descriptor_file_initialize with memset failing
		 */
		bfoverlay_test_memset_attempts_before_fail = test_number;

		result = libbfoverlay_descriptor_file_initialize(
		          &descriptor_file,
		          &error );

		if( bfoverlay_test_memset_attempts_before_fail != -1 )
		{
			bfoverlay_test_memset_attempts_before_fail = -1;

			if( descriptor_file != NULL )
			{
				libbfoverlay_descriptor_file_free(
				 &descriptor_file,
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
			 "descriptor_file",
			 descriptor_file );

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
	if( descriptor_file != NULL )
	{
		libbfoverlay_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbfoverlay_descriptor_file_free function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_descriptor_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libbfoverlay_descriptor_file_free(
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

/* Tests the libbfoverlay_descriptor_file_read_data function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_descriptor_file_read_data(
     void )
{
	libbfoverlay_descriptor_file_t *descriptor_file = NULL;
	libcerror_error_t *error                        = NULL;
	int result                                      = 0;

	/* Initialize test
	 */
	result = libbfoverlay_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file",
	 descriptor_file );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libbfoverlay_descriptor_file_read_data(
	          descriptor_file,
	          bfoverlay_test_descriptor_file_data1,
	          138,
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
	result = libbfoverlay_descriptor_file_read_data(
	          NULL,
	          bfoverlay_test_descriptor_file_data1,
	          138,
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

	result = libbfoverlay_descriptor_file_read_data(
	          descriptor_file,
	          NULL,
	          138,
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

	result = libbfoverlay_descriptor_file_read_data(
	          descriptor_file,
	          bfoverlay_test_descriptor_file_data1,
	          (size_t) SSIZE_MAX + 1,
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

	result = libbfoverlay_descriptor_file_read_data(
	          descriptor_file,
	          bfoverlay_test_descriptor_file_data1,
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

	/* Test error case where signature is invalid
	 */
	bfoverlay_test_descriptor_file_data1[ 2 ] = 0xff;

	result = libbfoverlay_descriptor_file_read_data(
	          descriptor_file,
	          bfoverlay_test_descriptor_file_data1,
	          138,
	          &error );

	bfoverlay_test_descriptor_file_data1[ 2 ] = 'b';

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error case where there are insufficient number of lines
	 */
	result = libbfoverlay_descriptor_file_read_data(
	          descriptor_file,
	          bfoverlay_test_descriptor_file_data1,
	          37,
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

	/* Test error case where line does not start with "layer:"
	 */
	bfoverlay_test_descriptor_file_data1[ 37 ] = 0xff;

	result = libbfoverlay_descriptor_file_read_data(
	          descriptor_file,
	          bfoverlay_test_descriptor_file_data1,
	          138,
	          &error );

	bfoverlay_test_descriptor_file_data1[ 37 ] = 'l';

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error case where there are insufficient number of values on a line
	 */
	bfoverlay_test_descriptor_file_data1[ 52 ] = '_';

	result = libbfoverlay_descriptor_file_read_data(
	          descriptor_file,
	          bfoverlay_test_descriptor_file_data1,
	          138,
	          &error );

	bfoverlay_test_descriptor_file_data1[ 52 ] = ' ';

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error case with invalid offset definition
	 */
	bfoverlay_test_descriptor_file_data1[ 84 ] = '_';

	result = libbfoverlay_descriptor_file_read_data(
	          descriptor_file,
	          bfoverlay_test_descriptor_file_data1,
	          138,
	          &error );

	bfoverlay_test_descriptor_file_data1[ 84 ] = '6';

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error case with invalid size definition
	 */
	bfoverlay_test_descriptor_file_data1[ 58 ] = '_';

	result = libbfoverlay_descriptor_file_read_data(
	          descriptor_file,
	          bfoverlay_test_descriptor_file_data1,
	          138,
	          &error );

	bfoverlay_test_descriptor_file_data1[ 58 ] = '2';

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error case with unsupported value in layer
	 */
	bfoverlay_test_descriptor_file_data1[ 56 ] = 'y';

	result = libbfoverlay_descriptor_file_read_data(
	          descriptor_file,
	          bfoverlay_test_descriptor_file_data1,
	          138,
	          &error );

	bfoverlay_test_descriptor_file_data1[ 56 ] = 'e';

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
	result = libbfoverlay_descriptor_file_free(
	          &descriptor_file,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "descriptor_file",
	 descriptor_file );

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
	if( descriptor_file != NULL )
	{
		libbfoverlay_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbfoverlay_descriptor_file_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_descriptor_file_read_file_io_handle(
     void )
{
	libbfio_handle_t *file_io_handle                = NULL;
	libbfoverlay_descriptor_file_t *descriptor_file = NULL;
	libcerror_error_t *error                        = NULL;
	int result                                      = 0;

	/* Initialize test
	 */
	result = libbfoverlay_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file",
	 descriptor_file );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize file IO handle
	 */
	result = bfoverlay_test_open_file_io_handle(
	          &file_io_handle,
	          bfoverlay_test_descriptor_file_data1,
	          138,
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

	/* Test regular cases
	 */
	result = libbfoverlay_descriptor_file_read_file_io_handle(
	          descriptor_file,
	          file_io_handle,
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
	result = libbfoverlay_descriptor_file_read_file_io_handle(
	          NULL,
	          file_io_handle,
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

	result = libbfoverlay_descriptor_file_read_file_io_handle(
	          descriptor_file,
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

	/* Clean up file IO handle
	 */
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

	/* Test data too small
	 */
	result = bfoverlay_test_open_file_io_handle(
	          &file_io_handle,
	          bfoverlay_test_descriptor_file_data1,
	          8,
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

	result = libbfoverlay_descriptor_file_read_file_io_handle(
	          descriptor_file,
	          file_io_handle,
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

	/* Test data invalid
	 */
	result = bfoverlay_test_open_file_io_handle(
	          &file_io_handle,
	          (uint8_t *) "# invalid basic file overlay descriptor file\nlayer: offset=0 size=1024\n",
	          71,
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

	result = libbfoverlay_descriptor_file_read_file_io_handle(
	          descriptor_file,
	          file_io_handle,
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

	/* Clean up
	 */
	result = libbfoverlay_descriptor_file_free(
	          &descriptor_file,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "descriptor_file",
	 descriptor_file );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( descriptor_file != NULL )
	{
		libbfoverlay_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbfoverlay_descriptor_get_number_of_layers function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_descriptor_get_number_of_layers(
     void )
{
	libbfoverlay_descriptor_file_t *descriptor_file = NULL;
	libcerror_error_t *error                        = NULL;
	int number_of_layers                            = 0;
	int result                                      = 0;

	/* Initialize test
	 */
	result = libbfoverlay_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file",
	 descriptor_file );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_descriptor_file_read_data(
	          descriptor_file,
	          bfoverlay_test_descriptor_file_data1,
	          138,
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
	result = libbfoverlay_descriptor_get_number_of_layers(
	          descriptor_file,
	          &number_of_layers,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "number_of_layers",
	 number_of_layers,
	 2 );

	/* Test error cases
	 */
	result = libbfoverlay_descriptor_get_number_of_layers(
	          NULL,
	          &number_of_layers,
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

	result = libbfoverlay_descriptor_get_number_of_layers(
	          descriptor_file,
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
	result = libbfoverlay_descriptor_file_free(
	          &descriptor_file,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "descriptor_file",
	 descriptor_file );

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
	if( descriptor_file != NULL )
	{
			libbfoverlay_descriptor_file_free(
			 &descriptor_file,
			 NULL );
	}
	return( 0 );
}

/* Tests the libbfoverlay_descriptor_get_layer_by_index function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_descriptor_get_layer_by_index(
     void )
{
	libbfoverlay_descriptor_file_t *descriptor_file = NULL;
	libbfoverlay_layer_t *layer                     = NULL;
	libcerror_error_t *error                        = NULL;
	int result                                      = 0;

	/* Initialize test
	 */
	result = libbfoverlay_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file",
	 descriptor_file );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_descriptor_file_read_data(
	          descriptor_file,
	          bfoverlay_test_descriptor_file_data1,
	          138,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case for the base layer
	 */
	result = libbfoverlay_descriptor_get_layer_by_index(
	          descriptor_file,
	          0,
	          &layer,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "layer",
	 layer );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "layer->offset",
	 layer->offset,
	 (int64_t) 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "layer->size",
	 layer->size,
	 (int64_t) 2147483648 );

	/* Test regular case for the data layer
	 */
	result = libbfoverlay_descriptor_get_layer_by_index(
	          descriptor_file,
	          1,
	          &layer,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "layer",
	 layer );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "layer->offset",
	 layer->offset,
	 (int64_t) 16777216 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "layer->size",
	 layer->size,
	 (int64_t) 1073741824 );

	/* Test error cases
	 */
	result = libbfoverlay_descriptor_get_layer_by_index(
	          NULL,
	          0,
	          &layer,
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

	result = libbfoverlay_descriptor_get_layer_by_index(
	          descriptor_file,
	          -1,
	          &layer,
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

	result = libbfoverlay_descriptor_get_layer_by_index(
	          descriptor_file,
	          2,
	          &layer,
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
	result = libbfoverlay_descriptor_file_free(
	          &descriptor_file,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "descriptor_file",
	 descriptor_file );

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
	if( descriptor_file != NULL )
	{
			libbfoverlay_descriptor_file_free(
			 &descriptor_file,
			 NULL );
	}
	return( 0 );
}

static const char *bfoverlay_test_descriptor_file_invalid_cases[] = {
	/* Only header line (number_of_lines < 2)
	 */
	"# basic file overlay descriptor file",
	/* Too many values on a line (number_of_values > 4)
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 size=1024 file=\"a.raw\" file_offset=0 extra=1",
	/* Size exceeds INT64_MAX
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 size=9999999999999999999",
	/* Invalid file_offset value
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 size=1024 file=\"a.raw\" file_offset=xyz",
	/* Multiple COW layers
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 size=1024\nlayer: offset=0 file=\"c1.cow\" copy-on-write\nlayer: offset=0 file=\"c2.cow\" copy-on-write",
	/* COW layer with size
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 size=1024\nlayer: offset=0 size=512 file=\"c.cow\" copy-on-write",
	/* COW layer with file_offset
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 size=1024\nlayer: offset=0 file=\"c.cow\" file_offset=0 copy-on-write",
	/* COW layer not last
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 size=1024\nlayer: offset=0 file=\"c.cow\" copy-on-write\nlayer: offset=0 size=512 file=\"a.raw\"",
	/* Layer without data file missing size
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 file_offset=0",
	/* Layer without data file specifying file_offset
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 size=1024 file_offset=0",
	/* Base layer with non-zero offset
	 */
	"# basic file overlay descriptor file\nlayer: offset=512 size=1024",
	/* Successive layer negative offset out of bounds
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 size=1024\nlayer: offset=-1024 size=512 file=\"a.raw\"",
	/* Successive layer positive offset out of bounds
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 size=1024\nlayer: offset=1024 size=512 file=\"a.raw\"",
	/* Successive layer size out of bounds
	 */
	"# basic file overlay descriptor file\nlayer: offset=0 size=1024\nlayer: offset=512 size=1024 file=\"a.raw\""
};

static const char *bfoverlay_test_descriptor_file_valid_cow =
 "# basic file overlay descriptor file\n"
 "layer: offset=0 size=8192\n"
 "layer: offset=-1024 size=512 file=\"data.raw\"\n"
 "layer: offset=0 file=\"cow.raw\" copy-on-write\n";

/* Tests additional valid and invalid descriptor file data cases
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_descriptor_file_read_data_cases(
     void )
{
	libbfoverlay_descriptor_file_t *descriptor_file = NULL;
	libcerror_error_t *error                        = NULL;
	size_t case_index                               = 0;
	size_t data_size                                = 0;
	size_t number_of_cases                          = sizeof( bfoverlay_test_descriptor_file_invalid_cases ) / sizeof( const char * );
	int result                                      = 0;

	/* Test valid descriptor with COW layer, negative offset, default file_offset, and trailing empty line
	 */
	result = libbfoverlay_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	data_size = narrow_string_length(
	             bfoverlay_test_descriptor_file_valid_cow );

	result = libbfoverlay_descriptor_file_read_data(
	          descriptor_file,
	          (const uint8_t *) bfoverlay_test_descriptor_file_valid_cow,
	          data_size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_descriptor_file_free(
	          &descriptor_file,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test invalid descriptor cases
	 */
	for( case_index = 0;
	     case_index < number_of_cases;
	     case_index++ )
	{
		result = libbfoverlay_descriptor_file_initialize(
		          &descriptor_file,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		data_size = narrow_string_length(
		             bfoverlay_test_descriptor_file_invalid_cases[ case_index ] );

		result = libbfoverlay_descriptor_file_read_data(
		          descriptor_file,
		          (const uint8_t *) bfoverlay_test_descriptor_file_invalid_cases[ case_index ],
		          data_size,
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

		result = libbfoverlay_descriptor_file_free(
		          &descriptor_file,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( descriptor_file != NULL )
	{
		libbfoverlay_descriptor_file_free(
		 &descriptor_file,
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
	 "libbfoverlay_descriptor_file_initialize",
	 bfoverlay_test_descriptor_file_initialize );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_descriptor_file_free",
	 bfoverlay_test_descriptor_file_free );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_descriptor_file_read_data",
	 bfoverlay_test_descriptor_file_read_data );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_descriptor_file_read_data_cases",
	 bfoverlay_test_descriptor_file_read_data_cases );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_descriptor_file_read_file_io_handle",
	 bfoverlay_test_descriptor_file_read_file_io_handle );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_descriptor_get_number_of_layers",
	 bfoverlay_test_descriptor_get_number_of_layers );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_descriptor_get_layer_by_index",
	 bfoverlay_test_descriptor_get_layer_by_index );

#endif /* defined( __GNUC__ ) && !defined( LIBBFOVERLAY_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBBFOVERLAY_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

