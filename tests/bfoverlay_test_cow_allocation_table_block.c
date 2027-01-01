/*
 * Library cow_allocation_table_block type test program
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
#include <byte_stream.h>
#include <file_stream.h>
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

#include "../libbfoverlay/libbfoverlay_cow_allocation_table_block.h"
#include "../libbfoverlay/libbfoverlay_definitions.h"

uint8_t bfoverlay_test_cow_allocation_table_block_data1[ 64 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBBFOVERLAY_DLL_IMPORT )

/* Tests the libbfoverlay_cow_allocation_table_block_initialize function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_cow_allocation_table_block_initialize(
     void )
{
	libbfoverlay_cow_allocation_table_block_t *cow_allocation_table_block = NULL;
	libcerror_error_t *error                                              = NULL;
	int result                                                            = 0;

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	int number_of_malloc_fail_tests                                       = 1;
	int number_of_memset_fail_tests                                       = 1;
	int test_number                                                       = 0;
#endif

	/* Test regular cases
	 */
	result = libbfoverlay_cow_allocation_table_block_initialize(
	          &cow_allocation_table_block,
	          4096,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "cow_allocation_table_block",
	 cow_allocation_table_block );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_cow_allocation_table_block_free(
	          &cow_allocation_table_block,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "cow_allocation_table_block",
	 cow_allocation_table_block );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbfoverlay_cow_allocation_table_block_initialize(
	          NULL,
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

	cow_allocation_table_block = (libbfoverlay_cow_allocation_table_block_t *) 0x12345678UL;

	result = libbfoverlay_cow_allocation_table_block_initialize(
	          &cow_allocation_table_block,
	          4096,
	          &error );

	cow_allocation_table_block = NULL;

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
		/* Test libbfoverlay_cow_allocation_table_block_initialize with malloc failing
		 */
		bfoverlay_test_malloc_attempts_before_fail = test_number;

		result = libbfoverlay_cow_allocation_table_block_initialize(
		          &cow_allocation_table_block,
		          4096,
		          &error );

		if( bfoverlay_test_malloc_attempts_before_fail != -1 )
		{
			bfoverlay_test_malloc_attempts_before_fail = -1;

			if( cow_allocation_table_block != NULL )
			{
				libbfoverlay_cow_allocation_table_block_free(
				 &cow_allocation_table_block,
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
			 "cow_allocation_table_block",
			 cow_allocation_table_block );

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
		/* Test libbfoverlay_cow_allocation_table_block_initialize with memset failing
		 */
		bfoverlay_test_memset_attempts_before_fail = test_number;

		result = libbfoverlay_cow_allocation_table_block_initialize(
		          &cow_allocation_table_block,
		          4096,
		          &error );

		if( bfoverlay_test_memset_attempts_before_fail != -1 )
		{
			bfoverlay_test_memset_attempts_before_fail = -1;

			if( cow_allocation_table_block != NULL )
			{
				libbfoverlay_cow_allocation_table_block_free(
				 &cow_allocation_table_block,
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
			 "cow_allocation_table_block",
			 cow_allocation_table_block );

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
	if( cow_allocation_table_block != NULL )
	{
		libbfoverlay_cow_allocation_table_block_free(
		 &cow_allocation_table_block,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbfoverlay_cow_allocation_table_block_free function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_cow_allocation_table_block_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libbfoverlay_cow_allocation_table_block_free(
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

/* Tests the libbfoverlay_cow_allocation_table_block_get_block_number_by_index function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_cow_allocation_table_block_get_block_number_by_index(
     void )
{
	libbfio_pool_t *file_io_pool                                          = NULL;
	libbfoverlay_cow_allocation_table_block_t *cow_allocation_table_block = NULL;
	libcerror_error_t *error                                              = NULL;
	uint64_t block_number                                                 = 0;
	int result                                                            = 0;

	/* Initialize test
	 */
	result = libbfoverlay_cow_allocation_table_block_initialize(
	          &cow_allocation_table_block,
	          64,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "cow_allocation_table_block",
	 cow_allocation_table_block );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = bfoverlay_test_open_file_io_pool(
	          &file_io_pool,
	          bfoverlay_test_cow_allocation_table_block_data1,
	          64,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_pool",
	 file_io_pool );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libbfoverlay_cow_allocation_table_block_set_block_number_by_index(
	          cow_allocation_table_block,
	          file_io_pool,
	          0,
	          0,
	          0,
	          0x0102030405060708ULL,
	          0,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_cow_allocation_table_block_get_block_number_by_index(
	          cow_allocation_table_block,
	          file_io_pool,
	          0,
	          0,
	          0,
	          &block_number,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT64(
	 "block_number",
	 block_number,
	 (uint64_t) 0x0102030405060708ULL );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbfoverlay_cow_allocation_table_block_get_block_number_by_index(
	          NULL,
	          file_io_pool,
	          0,
	          0,
	          0,
	          &block_number,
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

	result = libbfoverlay_cow_allocation_table_block_get_block_number_by_index(
	          cow_allocation_table_block,
	          file_io_pool,
	          0,
	          0,
	          -1,
	          &block_number,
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

	result = libbfoverlay_cow_allocation_table_block_get_block_number_by_index(
	          cow_allocation_table_block,
	          file_io_pool,
	          0,
	          0,
	          2,
	          &block_number,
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

	result = libbfoverlay_cow_allocation_table_block_get_block_number_by_index(
	          cow_allocation_table_block,
	          file_io_pool,
	          0,
	          0,
	          0,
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

	result = libbfoverlay_cow_allocation_table_block_get_block_number_by_index(
	          cow_allocation_table_block,
	          NULL,
	          0,
	          0,
	          0,
	          &block_number,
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

	result = libbfoverlay_cow_allocation_table_block_get_block_number_by_index(
	          cow_allocation_table_block,
	          file_io_pool,
	          1,
	          0,
	          0,
	          &block_number,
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
	result = bfoverlay_test_close_file_io_pool(
	          &file_io_pool,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_cow_allocation_table_block_free(
	          &cow_allocation_table_block,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "cow_allocation_table_block",
	 cow_allocation_table_block );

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
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( cow_allocation_table_block != NULL )
	{
		libbfoverlay_cow_allocation_table_block_free(
		 &cow_allocation_table_block,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbfoverlay_cow_allocation_table_block_set_block_number_by_index function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_cow_allocation_table_block_set_block_number_by_index(
     void )
{
	libbfio_pool_t *file_io_pool                                          = NULL;
	libbfoverlay_cow_allocation_table_block_t *cow_allocation_table_block = NULL;
	libcerror_error_t *error                                              = NULL;
	uint64_t block_number                                                 = 0;
	uint32_t format_version                                               = 0;
	int result                                                            = 0;

	/* Initialize test
	 */
	result = libbfoverlay_cow_allocation_table_block_initialize(
	          &cow_allocation_table_block,
	          64,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "cow_allocation_table_block",
	 cow_allocation_table_block );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = bfoverlay_test_open_file_io_pool(
	          &file_io_pool,
	          bfoverlay_test_cow_allocation_table_block_data1,
	          64,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_pool",
	 file_io_pool );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case where the block header is written
	 */
	result = libbfoverlay_cow_allocation_table_block_set_block_number_by_index(
	          cow_allocation_table_block,
	          file_io_pool,
	          0,
	          0,
	          1,
	          0x0807060504030201ULL,
	          1,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT8(
	 "bfoverlay_test_cow_allocation_table_block_data1[ 0 ]",
	 (int8_t) bfoverlay_test_cow_allocation_table_block_data1[ 0 ],
	 (int8_t) '#' );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT8(
	 "bfoverlay_test_cow_allocation_table_block_data1[ 11 ]",
	 (int8_t) bfoverlay_test_cow_allocation_table_block_data1[ 11 ],
	 (int8_t) 'B' );

	byte_stream_copy_to_uint32_big_endian(
	 &( bfoverlay_test_cow_allocation_table_block_data1[ 12 ] ),
	 format_version );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT32(
	 "format_version",
	 format_version,
	 LIBBFOVERLAY_COW_FILE_FORMAT_VERSION );

	/* Test regular case where the block number is written and retrieved
	 */
	result = libbfoverlay_cow_allocation_table_block_get_block_number_by_index(
	          cow_allocation_table_block,
	          file_io_pool,
	          0,
	          0,
	          1,
	          &block_number,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT64(
	 "block_number",
	 block_number,
	 (uint64_t) 0x0807060504030201ULL );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbfoverlay_cow_allocation_table_block_set_block_number_by_index(
	          NULL,
	          file_io_pool,
	          0,
	          0,
	          0,
	          0x0102030405060708ULL,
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

	result = libbfoverlay_cow_allocation_table_block_set_block_number_by_index(
	          cow_allocation_table_block,
	          file_io_pool,
	          0,
	          0,
	          -1,
	          0x0102030405060708ULL,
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

	result = libbfoverlay_cow_allocation_table_block_set_block_number_by_index(
	          cow_allocation_table_block,
	          file_io_pool,
	          0,
	          0,
	          2,
	          0x0102030405060708ULL,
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

	result = libbfoverlay_cow_allocation_table_block_set_block_number_by_index(
	          cow_allocation_table_block,
	          NULL,
	          0,
	          0,
	          0,
	          0x0102030405060708ULL,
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

	result = libbfoverlay_cow_allocation_table_block_set_block_number_by_index(
	          cow_allocation_table_block,
	          file_io_pool,
	          1,
	          0,
	          0,
	          0x0102030405060708ULL,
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

	/* Clean up
	 */
	result = bfoverlay_test_close_file_io_pool(
	          &file_io_pool,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_cow_allocation_table_block_free(
	          &cow_allocation_table_block,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "cow_allocation_table_block",
	 cow_allocation_table_block );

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
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( cow_allocation_table_block != NULL )
	{
		libbfoverlay_cow_allocation_table_block_free(
		 &cow_allocation_table_block,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbfoverlay_cow_allocation_table_block functions with small block sizes
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_cow_allocation_table_block_block_size(
     void )
{
	uint8_t data[ 16 ] = {
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

	libbfio_pool_t *file_io_pool                                          = NULL;
	libbfoverlay_cow_allocation_table_block_t *cow_allocation_table_block = NULL;
	libcerror_error_t *error                                              = NULL;
	int result                                                            = 0;

	/* Test the smallest block size that can contain an entry
	 */
	result = libbfoverlay_cow_allocation_table_block_initialize(
	          &cow_allocation_table_block,
	          56,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "cow_allocation_table_block->number_of_entries",
	 cow_allocation_table_block->number_of_entries,
	 1 );

	result = bfoverlay_test_open_file_io_pool(
	          &file_io_pool,
	          data,
	          sizeof( data ),
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case where the block header cannot be written
	 */
	result = libbfoverlay_cow_allocation_table_block_set_block_number_by_index(
	          cow_allocation_table_block,
	          file_io_pool,
	          0,
	          0,
	          0,
	          5,
	          1,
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
	          LIBCERROR_IO_ERROR_WRITE_FAILED );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	/* Test libbfoverlay_cow_allocation_table_block_set_block_number_by_index with memcpy failing
	 */
	bfoverlay_test_memcpy_attempts_before_fail = 0;

	result = libbfoverlay_cow_allocation_table_block_set_block_number_by_index(
	          cow_allocation_table_block,
	          file_io_pool,
	          0,
	          0,
	          0,
	          5,
	          1,
	          &error );

	if( bfoverlay_test_memcpy_attempts_before_fail != -1 )
	{
		bfoverlay_test_memcpy_attempts_before_fail = -1;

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

	/* Test libbfoverlay_cow_allocation_table_block_set_block_number_by_index with memset failing
	 */
	bfoverlay_test_memset_attempts_before_fail = 0;

	result = libbfoverlay_cow_allocation_table_block_set_block_number_by_index(
	          cow_allocation_table_block,
	          file_io_pool,
	          0,
	          0,
	          0,
	          5,
	          1,
	          &error );

	if( bfoverlay_test_memset_attempts_before_fail != -1 )
	{
		bfoverlay_test_memset_attempts_before_fail = -1;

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
#endif /* defined( HAVE_BFOVERLAY_TEST_MEMORY ) */

	/* Clean up
	 */
	result = bfoverlay_test_close_file_io_pool(
	          &file_io_pool,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_cow_allocation_table_block_free(
	          &cow_allocation_table_block,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases where the block size is too small
	 */
	result = libbfoverlay_cow_allocation_table_block_initialize(
	          &cow_allocation_table_block,
	          47,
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
	          LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "cow_allocation_table_block",
	 cow_allocation_table_block );

	result = libbfoverlay_cow_allocation_table_block_initialize(
	          &cow_allocation_table_block,
	          55,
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
	          LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "cow_allocation_table_block",
	 cow_allocation_table_block );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( cow_allocation_table_block != NULL )
	{
		libbfoverlay_cow_allocation_table_block_free(
		 &cow_allocation_table_block,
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
	 "libbfoverlay_cow_allocation_table_block_initialize",
	 bfoverlay_test_cow_allocation_table_block_initialize );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_cow_allocation_table_block_free",
	 bfoverlay_test_cow_allocation_table_block_free );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_cow_allocation_table_block_get_block_number_by_index",
	 bfoverlay_test_cow_allocation_table_block_get_block_number_by_index );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_cow_allocation_table_block_set_block_number_by_index",
	 bfoverlay_test_cow_allocation_table_block_set_block_number_by_index );

	BFOVERLAY_TEST_RUN(
	 "libbfoverlay_cow_allocation_table_block_block_size",
	 bfoverlay_test_cow_allocation_table_block_block_size );

#endif /* defined( __GNUC__ ) && !defined( LIBBFOVERLAY_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBBFOVERLAY_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

