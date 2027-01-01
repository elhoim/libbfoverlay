/*
 * Tools mount file system test program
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

#include "bfoverlay_test_function_hooks.h"
#include "bfoverlay_test_libbfoverlay.h"
#include "bfoverlay_test_libcerror.h"
#include "bfoverlay_test_macros.h"
#include "bfoverlay_test_memory.h"
#include "bfoverlay_test_unused.h"

#include "../bfoverlaytools/mount_file_system.h"

/* Tests the mount_file_system_initialize and mount_file_system_free functions
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_file_system_initialize_and_free(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 3;
	int number_of_memset_fail_tests  = 2;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "file_system",
	 file_system );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test free without initialized file system
	 */
	result = mount_file_system_free(
	          &file_system,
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
	result = mount_file_system_initialize(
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

	file_system = (mount_file_system_t *) 0x12345678UL;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	file_system = NULL;

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_system_free(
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

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		bfoverlay_test_malloc_attempts_before_fail = test_number;

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( bfoverlay_test_malloc_attempts_before_fail != -1 )
		{
			bfoverlay_test_malloc_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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
		bfoverlay_test_memset_attempts_before_fail = test_number;

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( bfoverlay_test_memset_attempts_before_fail != -1 )
		{
			bfoverlay_test_memset_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests mount_file_system_set_path_prefix, set_path_suffix, get_mounted_timestamp, and handles
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_file_system_handles_and_paths(
     void )
{
	system_character_t path[ 64 ];

	libbfoverlay_handle_t *bfoverlay_handle = NULL;
	libbfoverlay_handle_t *retrieved_handle = NULL;
	libcerror_error_t *error                = NULL;
	mount_file_system_t *file_system        = NULL;
	uint64_t mounted_timestamp              = 0;
	int compare_result                      = 0;
	int number_of_handles                   = 0;
	int result                              = 0;

	/* Test NULL file_system error cases
	 */
	result = mount_file_system_signal_abort(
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

	result = mount_file_system_set_path_prefix(
	          NULL,
	          _SYSTEM_STRING( "/bfoverlay" ),
	          11,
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

	result = mount_file_system_set_path_suffix(
	          NULL,
	          _SYSTEM_STRING( ".raw" ),
	          5,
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

	result = mount_file_system_get_mounted_timestamp(
	          NULL,
	          &mounted_timestamp,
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

	result = mount_file_system_get_number_of_handles(
	          NULL,
	          &number_of_handles,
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

	result = mount_file_system_get_handle_by_index(
	          NULL,
	          0,
	          &retrieved_handle,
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

	result = mount_file_system_get_handle_by_path(
	          NULL,
	          _SYSTEM_STRING( "/" ),
	          1,
	          &retrieved_handle,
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

	result = mount_file_system_append_handle(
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

	result = mount_file_system_get_path_from_handle_index(
	          NULL,
	          0,
	          path,
	          64,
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

	/* Initialize file system and handle
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfoverlay_handle_initialize(
	          &bfoverlay_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_mounted_timestamp
	 */
	result = mount_file_system_get_mounted_timestamp(
	          file_system,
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

	result = mount_file_system_get_mounted_timestamp(
	          file_system,
	          &mounted_timestamp,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "mounted_timestamp",
	 mounted_timestamp,
	 (uint64_t) 0 );

	/* Test missing path prefix errors
	 */
	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/" ),
	          1,
	          &retrieved_handle,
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

	result = mount_file_system_get_path_from_handle_index(
	          file_system,
	          0,
	          path,
	          64,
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

	/* Test set_path_prefix error cases and valid case
	 */
	result = mount_file_system_set_path_prefix(
	          file_system,
	          NULL,
	          11,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/bfoverlay" ),
	          0,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/bfoverlay" ),
	          (size_t) ( SSIZE_MAX / sizeof( system_character_t ) ) + 1,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/bfoverlay" ),
	          11,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Setting prefix again must fail
	 */
	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/bfoverlay" ),
	          11,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_path_suffix error cases and valid case
	 */
	result = mount_file_system_set_path_suffix(
	          file_system,
	          NULL,
	          5,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_set_path_suffix(
	          file_system,
	          _SYSTEM_STRING( ".raw" ),
	          0,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_set_path_suffix(
	          file_system,
	          _SYSTEM_STRING( ".raw" ),
	          (size_t) ( SSIZE_MAX / sizeof( system_character_t ) ) + 1,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_set_path_suffix(
	          file_system,
	          _SYSTEM_STRING( ".raw" ),
	          5,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Setting suffix again must fail
	 */
	result = mount_file_system_set_path_suffix(
	          file_system,
	          _SYSTEM_STRING( ".raw" ),
	          5,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Append handle and verify count, index lookup, path lookup, and signal_abort
	 */
	result = mount_file_system_append_handle(
	          file_system,
	          bfoverlay_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_get_number_of_handles(
	          file_system,
	          &number_of_handles,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "number_of_handles",
	 number_of_handles,
	 1 );

	result = mount_file_system_get_handle_by_index(
	          file_system,
	          0,
	          &retrieved_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INTPTR(
	 "retrieved_handle",
	 (intptr_t) retrieved_handle,
	 (intptr_t) bfoverlay_handle );

	result = mount_file_system_get_handle_by_index(
	          file_system,
	          99,
	          &retrieved_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_signal_abort(
	          file_system,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_handle_by_path: root, matching handle, wrong length, wrong prefix, wrong suffix, non-digit, out-of-range index, invalid args
	 */
	result = mount_file_system_get_handle_by_path(
	          file_system,
	          NULL,
	          1,
	          &retrieved_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/" ),
	          (size_t) SSIZE_MAX,
	          &retrieved_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/" ),
	          1,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/" ),
	          1,
	          &retrieved_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "retrieved_handle",
	 retrieved_handle );

	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/bfoverlay1.raw" ),
	          15,
	          &retrieved_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INTPTR(
	 "retrieved_handle",
	 (intptr_t) retrieved_handle,
	 (intptr_t) bfoverlay_handle );

	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/short" ),
	          6,
	          &retrieved_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/wrongpref1.raw" ),
	          15,
	          &retrieved_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/bfoverlay1.bad" ),
	          15,
	          &retrieved_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/bfoverlayX.raw" ),
	          15,
	          &retrieved_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/bfoverlay9.raw" ),
	          15,
	          &retrieved_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_path_from_handle_index
	 */
	result = mount_file_system_get_path_from_handle_index(
	          file_system,
	          0,
	          NULL,
	          64,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_path_from_handle_index(
	          file_system,
	          0,
	          path,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_path_from_handle_index(
	          file_system,
	          0,
	          path,
	          4,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_path_from_handle_index(
	          file_system,
	          0,
	          path,
	          64,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	compare_result = system_string_compare(
	                  path,
	                  _SYSTEM_STRING( "/bfoverlay1.raw" ),
	                  15 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* Clean up
	 */
	result = mount_file_system_free(
	          &file_system,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfoverlay_handle_free(
	          &bfoverlay_handle,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( bfoverlay_handle != NULL )
	{
		libbfoverlay_handle_free(
		 &bfoverlay_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests mount_file_system_print_data* and IO trace functions
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_file_system_print_and_io_trace(
     void )
{
	uint8_t data[ 84 ];

	FILE *file_stream                = NULL;
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	void *memset_result              = NULL;
	size_t index                     = 0;
	int fail_attempt                 = 0;
	int print_count                  = 0;
	int result                       = 0;

	/* Prepare 84 bytes: 0..15 printable+nonprintable, 16..63 identical zero lines (triggers "...\n"), 64..83 partial final line (4 bytes)
	 */
	memset_result = memory_set(
	                 data,
	                 0,
	                 sizeof( data ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	for( index = 0;
	     index < 16;
	     index++ )
	{
		data[ index ] = (uint8_t) ( 0x1c + index );
	}
	data[ 80 ] = 'A';
	data[ 81 ] = 'B';
	data[ 82 ] = 0x01;
	data[ 83 ] = 'Z';

	/* Test print_data* error cases
	 */
	print_count = mount_file_system_print_data_as_hexadecimal(
	               NULL,
	               data,
	               sizeof( data ),
	               0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "print_count",
	 print_count,
	 -1 );

	print_count = mount_file_system_print_data_as_hexadecimal(
	               stdout,
	               NULL,
	               sizeof( data ),
	               0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "print_count",
	 print_count,
	 -1 );

	print_count = mount_file_system_print_data_as_character(
	               NULL,
	               'A' );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "print_count",
	 print_count,
	 -1 );

	print_count = mount_file_system_print_data_as_characters(
	               NULL,
	               data,
	               sizeof( data ),
	               0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "print_count",
	 print_count,
	 -1 );

	print_count = mount_file_system_print_data_as_characters(
	               stdout,
	               NULL,
	               sizeof( data ),
	               0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "print_count",
	 print_count,
	 -1 );

	print_count = mount_file_system_print_data(
	               NULL,
	               data,
	               sizeof( data ) );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "print_count",
	 print_count,
	 -1 );

	print_count = mount_file_system_print_data(
	               stdout,
	               NULL,
	               sizeof( data ) );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "print_count",
	 print_count,
	 -1 );

	print_count = mount_file_system_print_data(
	               stdout,
	               data,
	               (size_t) SSIZE_MAX + 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "print_count",
	 print_count,
	 -1 );

	/* Test print_data on a file stream (full lines, duplicate "..." group, partial line)
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "bfoverlay_test_mount_fs_print.log" ),
	               FILE_STREAM_OPEN_WRITE );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	print_count = mount_file_system_print_data(
	               file_stream,
	               data,
	               sizeof( data ) );

	BFOVERLAY_TEST_ASSERT_GREATER_THAN_INT(
	 "print_count",
	 print_count,
	 0 );

	/* Test print_data with 10-byte partial line (covers padding after offset % 8 == 0)
	 */
	print_count = mount_file_system_print_data(
	               file_stream,
	               data,
	               10 );

	BFOVERLAY_TEST_ASSERT_GREATER_THAN_INT(
	 "print_count",
	 print_count,
	 0 );

#if defined( BFOVERLAY_TEST_FUNCTION_HOOKS )
	/* Test fprintf failure branches inside print_data*
	 */
	for( fail_attempt = 0;
	     fail_attempt < 45;
	     fail_attempt++ )
	{
		bfoverlay_test_fprintf_attempts_before_fail = fail_attempt;

		print_count = mount_file_system_print_data(
		               file_stream,
		               data,
		               sizeof( data ) );

		if( bfoverlay_test_fprintf_attempts_before_fail != -1 )
		{
			bfoverlay_test_fprintf_attempts_before_fail = -1;
		}
		else
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "print_count",
			 print_count,
			 -1 );
		}
	}
	for( fail_attempt = 0;
	     fail_attempt < 15;
	     fail_attempt++ )
	{
		bfoverlay_test_fprintf_attempts_before_fail = fail_attempt;

		print_count = mount_file_system_print_data_as_hexadecimal(
		               file_stream,
		               data,
		               5,
		               0 );

		if( bfoverlay_test_fprintf_attempts_before_fail != -1 )
		{
			bfoverlay_test_fprintf_attempts_before_fail = -1;
		}
		else
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "print_count",
			 print_count,
			 -1 );
		}
	}
#endif /* defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) */

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test set_io_trace_file and write_io_trace
	 */
	result = mount_file_system_set_io_trace_file(
	          NULL,
	          _SYSTEM_STRING( "bfoverlay_test_mount_fs_trace.log" ),
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_write_io_trace(
	          NULL,
	          "read",
	          0,
	          16,
	          data,
	          16,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Write trace when no trace file is set (no-op)
	 */
	result = mount_file_system_write_io_trace(
	          file_system,
	          "read",
	          0,
	          16,
	          data,
	          16,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_set_io_trace_file(
	          file_system,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_set_io_trace_file(
	          file_system,
	          _SYSTEM_STRING( "/nonexistent_dir_bfoverlay_test/trace.log" ),
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_set_io_trace_file(
	          file_system,
	          _SYSTEM_STRING( "bfoverlay_test_mount_fs_trace.log" ),
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Setting IO trace file twice must fail
	 */
	result = mount_file_system_set_io_trace_file(
	          file_system,
	          _SYSTEM_STRING( "bfoverlay_test_mount_fs_trace.log" ),
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Write trace with data and without data
	 */
	result = mount_file_system_write_io_trace(
	          file_system,
	          "read",
	          0,
	          16,
	          data,
	          16,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_write_io_trace(
	          file_system,
	          "resize",
	          4096,
	          0,
	          NULL,
	          0,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "bfoverlay_test_mount_fs_print.log" );
	remove(
	 "bfoverlay_test_mount_fs_trace.log" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	remove(
	 "bfoverlay_test_mount_fs_print.log" );
	remove(
	 "bfoverlay_test_mount_fs_trace.log" );

	return( 0 );
}

/* Tests the mount file system functions with missing handles and failing functions
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_file_system_error_cases(
     void )
{
	libcerror_error_t *error         = NULL;
	libcdata_array_t *handles_array  = NULL;
	mount_file_system_t *file_system = NULL;
	int number_of_handles            = 0;
	int result                       = 0;

#if defined( BFOVERLAY_TEST_FUNCTION_HOOKS )
	FILE *file_stream                = NULL;
#endif

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	system_character_t path[ 32 ];

	int copy_index                   = 0;
	int handle_index                 = 0;
#endif

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases where the handles array is missing
	 */
	handles_array = file_system->handles_array;

	file_system->handles_array = NULL;

	result = mount_file_system_signal_abort(
	          file_system,
	          &error );

	file_system->handles_array = handles_array;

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

	file_system->handles_array = NULL;

	result = mount_file_system_get_number_of_handles(
	          file_system,
	          &number_of_handles,
	          &error );

	file_system->handles_array = handles_array;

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

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	/* Test mount_file_system_set_path_prefix with malloc failing
	 */
	bfoverlay_test_malloc_attempts_before_fail = 0;

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/bfoverlay" ),
	          11,
	          &error );

	if( bfoverlay_test_malloc_attempts_before_fail != -1 )
	{
		bfoverlay_test_malloc_attempts_before_fail = -1;

		memory_free(
		 file_system->path_prefix );

		file_system->path_prefix = NULL;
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
		          LIBCERROR_MEMORY_ERROR_INSUFFICIENT );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		libcerror_error_free(
		 &error );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "file_system->path_prefix",
		 file_system->path_prefix );

		BFOVERLAY_TEST_ASSERT_EQUAL_SIZE(
		 "file_system->path_prefix_size",
		 file_system->path_prefix_size,
		 (size_t) 0 );
	}

	/* Test mount_file_system_set_path_prefix with memcpy failing
	 */
	bfoverlay_test_memcpy_attempts_before_fail = 0;

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/bfoverlay" ),
	          11,
	          &error );

	if( bfoverlay_test_memcpy_attempts_before_fail != -1 )
	{
		bfoverlay_test_memcpy_attempts_before_fail = -1;

		memory_free(
		 file_system->path_prefix );

		file_system->path_prefix = NULL;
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
		          LIBCERROR_ERROR_DOMAIN_RUNTIME,
		          LIBCERROR_RUNTIME_ERROR_COPY_FAILED );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		libcerror_error_free(
		 &error );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "file_system->path_prefix",
		 file_system->path_prefix );

		BFOVERLAY_TEST_ASSERT_EQUAL_SIZE(
		 "file_system->path_prefix_size",
		 file_system->path_prefix_size,
		 (size_t) 0 );
	}

	/* Test mount_file_system_set_path_suffix with malloc failing
	 */
	bfoverlay_test_malloc_attempts_before_fail = 0;

	result = mount_file_system_set_path_suffix(
	          file_system,
	          _SYSTEM_STRING( ".raw" ),
	          5,
	          &error );

	if( bfoverlay_test_malloc_attempts_before_fail != -1 )
	{
		bfoverlay_test_malloc_attempts_before_fail = -1;

		memory_free(
		 file_system->path_suffix );

		file_system->path_suffix = NULL;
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
		          LIBCERROR_MEMORY_ERROR_INSUFFICIENT );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		libcerror_error_free(
		 &error );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "file_system->path_suffix",
		 file_system->path_suffix );

		BFOVERLAY_TEST_ASSERT_EQUAL_SIZE(
		 "file_system->path_suffix_size",
		 file_system->path_suffix_size,
		 (size_t) 0 );
	}

	/* Test mount_file_system_set_path_suffix with memcpy failing
	 */
	bfoverlay_test_memcpy_attempts_before_fail = 0;

	result = mount_file_system_set_path_suffix(
	          file_system,
	          _SYSTEM_STRING( ".raw" ),
	          5,
	          &error );

	if( bfoverlay_test_memcpy_attempts_before_fail != -1 )
	{
		bfoverlay_test_memcpy_attempts_before_fail = -1;

		memory_free(
		 file_system->path_suffix );

		file_system->path_suffix = NULL;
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
		          LIBCERROR_ERROR_DOMAIN_RUNTIME,
		          LIBCERROR_RUNTIME_ERROR_COPY_FAILED );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		libcerror_error_free(
		 &error );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "file_system->path_suffix",
		 file_system->path_suffix );

		BFOVERLAY_TEST_ASSERT_EQUAL_SIZE(
		 "file_system->path_suffix_size",
		 file_system->path_suffix_size,
		 (size_t) 0 );
	}

	for( handle_index = 0;
	     handle_index < 16;
	     handle_index++ )
	{
		result = mount_file_system_append_handle(
		          file_system,
		          NULL,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}

	/* Test mount_file_system_append_handle with realloc failing for the 17th handle
	 */
	bfoverlay_test_realloc_attempts_before_fail = 0;

	result = mount_file_system_append_handle(
	          file_system,
	          NULL,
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

		result = mount_file_system_get_number_of_handles(
		          file_system,
		          &number_of_handles,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "number_of_handles",
		 number_of_handles,
		 16 );
	}

	result = mount_file_system_free(
	          &file_system,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_MULTI_THREAD_SUPPORT )
	/* Test mount_file_system_set_io_trace_file with malloc failing
	 */
	bfoverlay_test_malloc_attempts_before_fail = 0;

	result = mount_file_system_set_io_trace_file(
	          file_system,
	          _SYSTEM_STRING( "bfoverlay_test_mount_file_system_trace.log" ),
	          &error );

	if( bfoverlay_test_malloc_attempts_before_fail != -1 )
	{
		bfoverlay_test_malloc_attempts_before_fail = -1;

		result = mount_file_system_free(
		          &file_system,
		          &error );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = mount_file_system_initialize(
		          &file_system,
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
		 "file_system->io_trace_mutex",
		 file_system->io_trace_mutex );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "file_system->io_trace_file_stream",
		 file_system->io_trace_file_stream );
	}
#endif /* defined( HAVE_MULTI_THREAD_SUPPORT ) */
	/* Test mount_file_system_get_path_from_handle_index with memcpy failing
	 */
	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/bfoverlay" ),
	          11,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_set_path_suffix(
	          file_system,
	          _SYSTEM_STRING( ".raw" ),
	          5,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( copy_index = 0;
	     copy_index < 2;
	     copy_index++ )
	{
		bfoverlay_test_memcpy_attempts_before_fail = copy_index;

		result = mount_file_system_get_path_from_handle_index(
		          file_system,
		          0,
		          path,
		          32,
		          &error );

		if( bfoverlay_test_memcpy_attempts_before_fail != -1 )
		{
			bfoverlay_test_memcpy_attempts_before_fail = -1;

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

			result = libcerror_error_matches(
			          error,
			          LIBCERROR_ERROR_DOMAIN_RUNTIME,
			          LIBCERROR_RUNTIME_ERROR_COPY_FAILED );

			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_BFOVERLAY_TEST_MEMORY ) */

	/* Test error case where a handle is missing
	 */
	result = mount_file_system_append_handle(
	          file_system,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_signal_abort(
	          file_system,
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

#if defined( BFOVERLAY_TEST_FUNCTION_HOOKS )
	result = mount_file_system_set_io_trace_file(
	          file_system,
	          _SYSTEM_STRING( "bfoverlay_test_mount_file_system_trace.log" ),
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test mount_file_system_write_io_trace with the mutex failing
	 */
	bfoverlay_test_pthread_mutex_lock_attempts_before_fail = 0;

	result = mount_file_system_write_io_trace(
	          file_system,
	          "read",
	          0,
	          0,
	          NULL,
	          0,
	          &error );

	if( bfoverlay_test_pthread_mutex_lock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_mutex_lock_attempts_before_fail = -1;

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

	bfoverlay_test_pthread_mutex_unlock_attempts_before_fail = 0;

	result = mount_file_system_write_io_trace(
	          file_system,
	          "read",
	          0,
	          0,
	          NULL,
	          0,
	          &error );

	if( bfoverlay_test_pthread_mutex_unlock_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_mutex_unlock_attempts_before_fail = -1;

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

	result = mount_file_system_write_io_trace(
	          file_system,
	          "read",
	          0,
	          0,
	          NULL,
	          0,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test mount_file_system_free with fclose failing
	 */
	file_stream = file_system->io_trace_file_stream;

	bfoverlay_test_fclose_attempts_before_fail = 0;

	result = mount_file_system_free(
	          &file_system,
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

		file_stream_close(
		 file_stream );
	}

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

	/* Test mount_file_system_free with the mutex failing
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_set_io_trace_file(
	          file_system,
	          _SYSTEM_STRING( "bfoverlay_test_mount_file_system_trace.log" ),
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	bfoverlay_test_pthread_mutex_destroy_attempts_before_fail = 0;

	result = mount_file_system_free(
	          &file_system,
	          &error );

	if( bfoverlay_test_pthread_mutex_destroy_attempts_before_fail != -1 )
	{
		bfoverlay_test_pthread_mutex_destroy_attempts_before_fail = -1;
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
		          LIBCERROR_ERROR_DOMAIN_RUNTIME,
		          LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		libcerror_error_free(
		 &error );
	}

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

	/* Test mount_file_system_initialize with clock_gettime failing
	 */
	bfoverlay_test_clock_gettime_attempts_before_fail = 0;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	if( bfoverlay_test_clock_gettime_attempts_before_fail != -1 )
	{
		bfoverlay_test_clock_gettime_attempts_before_fail = -1;

		result = mount_file_system_free(
		          &file_system,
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

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "file_system",
		 file_system );
	}
#endif /* defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) */

	/* Clean up
	 */
	result = mount_file_system_free(
	          &file_system,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "bfoverlay_test_mount_file_system_trace.log" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	remove(
	 "bfoverlay_test_mount_file_system_trace.log" );

	return( 0 );
}

#if defined( BFOVERLAY_TEST_FUNCTION_HOOKS )

/* Tests the mount_file_system_print_data function with fprintf failing
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_file_system_print_data_repeated_lines(
     void )
{
	uint8_t data[ 80 ];

	FILE *file_stream   = NULL;
	void *memset_result = NULL;
	int fail_attempt    = 0;
	int print_count     = 0;
	int result          = 0;

	memset_result = memory_set(
	                 data,
	                 0x41,
	                 sizeof( data ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	file_stream = file_stream_open(
	               "bfoverlay_test_mount_file_system_print.log",
	               "wb" );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	/* The first and last line of 16 bytes need 37 fprintf calls each, the lines in between 1
	 */
	for( fail_attempt = 0;
	     fail_attempt < 80;
	     fail_attempt++ )
	{
		bfoverlay_test_fprintf_attempts_before_fail = fail_attempt;

		print_count = mount_file_system_print_data(
		               file_stream,
		               data,
		               sizeof( data ) );

		if( bfoverlay_test_fprintf_attempts_before_fail != -1 )
		{
			bfoverlay_test_fprintf_attempts_before_fail = -1;

			BFOVERLAY_TEST_ASSERT_GREATER_THAN_INT(
			 "print_count",
			 print_count,
			 0 );
		}
		else
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "print_count",
			 print_count,
			 -1 );
		}
	}

	/* Clean up
	 */
	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "bfoverlay_test_mount_file_system_print.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "bfoverlay_test_mount_file_system_print.log" );

	return( 0 );
}

#endif /* defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) */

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
	 "mount_file_system_initialize_and_free",
	 bfoverlay_test_tools_mount_file_system_initialize_and_free );

	BFOVERLAY_TEST_RUN(
	 "mount_file_system_handles_and_paths",
	 bfoverlay_test_tools_mount_file_system_handles_and_paths );

	BFOVERLAY_TEST_RUN(
	 "mount_file_system_print_and_io_trace",
	 bfoverlay_test_tools_mount_file_system_print_and_io_trace );

	BFOVERLAY_TEST_RUN(
	 "mount_file_system_error_cases",
	 bfoverlay_test_tools_mount_file_system_error_cases );

#if defined( BFOVERLAY_TEST_FUNCTION_HOOKS )

	BFOVERLAY_TEST_RUN(
	 "mount_file_system_print_data_repeated_lines",
	 bfoverlay_test_tools_mount_file_system_print_data_repeated_lines );

#endif /* defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
