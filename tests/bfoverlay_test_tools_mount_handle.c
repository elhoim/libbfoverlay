/*
 * Tools mount handle test program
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

#include "bfoverlay_test_libcerror.h"
#include "bfoverlay_test_macros.h"
#include "bfoverlay_test_memory.h"
#include "bfoverlay_test_unused.h"

#include "../bfoverlaytools/mount_handle.h"

/* Helper to write a temporary file
 * Returns 1 if successful or 0 on error
 */
static int bfoverlay_test_tools_mount_handle_write_temp_file(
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

/* Tests the mount_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	mount_handle_t *mount_handle    = NULL;
	int result                      = 0;

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	int number_of_malloc_fail_tests = 3;
	int number_of_memset_fail_tests = 2;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "mount_handle",
	 mount_handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "mount_handle",
	 mount_handle );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_handle_initialize(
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

	mount_handle = (mount_handle_t *) 0x12345678UL;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	mount_handle = NULL;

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

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( bfoverlay_test_malloc_attempts_before_fail != -1 )
		{
			bfoverlay_test_malloc_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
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
			 "mount_handle",
			 mount_handle );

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

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( bfoverlay_test_memset_attempts_before_fail != -1 )
		{
			bfoverlay_test_memset_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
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
			 "mount_handle",
			 mount_handle );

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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_handle_free function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_handle_free(
     void )
{
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;

	/* Test error cases
	 */
	result = mount_handle_free(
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

	/* Test free without an initialized handle
	 */
	result = mount_handle_free(
	          &mount_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

/* Tests mount_handle_signal_abort, set_io_trace_file, set_path_prefix, and set_path_suffix
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_handle_setters(
     void )
{
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;

	/* Test error cases with NULL mount_handle
	 */
	result = mount_handle_signal_abort(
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

	result = mount_handle_set_io_trace_file(
	          NULL,
	          _SYSTEM_STRING( "bfoverlay_test_mount_handle_trace.log" ),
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

	result = mount_handle_set_path_prefix(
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

	result = mount_handle_set_path_suffix(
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

	/* Test regular and delegate error cases
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_set_io_trace_file(
	          mount_handle,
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

	result = mount_handle_set_io_trace_file(
	          mount_handle,
	          _SYSTEM_STRING( "bfoverlay_test_mount_handle_trace.log" ),
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          NULL,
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

	result = mount_handle_set_path_prefix(
	          mount_handle,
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

	result = mount_handle_set_path_suffix(
	          mount_handle,
	          NULL,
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

	result = mount_handle_set_path_suffix(
	          mount_handle,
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

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "bfoverlay_test_mount_handle_trace.log" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	remove(
	 "bfoverlay_test_mount_handle_trace.log" );

	return( 0 );
}

static const char *bfoverlay_test_mount_handle_valid_descriptor =
 "# basic file overlay descriptor file\n"
 "layer: offset=0 size=8192\n"
 "layer: offset=0 size=4096 file=\"bfoverlay_test_mount_handle_data.raw\" file_offset=0\n";

static const char *bfoverlay_test_mount_handle_missing_data_descriptor =
 "# basic file overlay descriptor file\n"
 "layer: offset=0 size=4096 file=\"bfoverlay_test_mount_handle_missing.raw\" file_offset=0\n";

/* Tests mount_handle_open, mount_handle_close, and mount_handle_get_file_entry_by_path
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_handle_open_and_get_file_entry(
     void )
{
	uint8_t data_buffer[ 4096 ];

	libcerror_error_t *error       = NULL;
	mount_file_entry_t *file_entry = NULL;
	mount_handle_t *mount_handle   = NULL;
	void *memset_result            = NULL;
	int result                     = 0;

	memset_result = memory_set(
	                 data_buffer,
	                 0x42,
	                 sizeof( data_buffer ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = bfoverlay_test_tools_mount_handle_write_temp_file(
	          "bfoverlay_test_mount_handle_data.raw",
	          data_buffer,
	          sizeof( data_buffer ) );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bfoverlay_test_tools_mount_handle_write_temp_file(
	          "bfoverlay_test_mount_handle_desc.txt",
	          (const uint8_t *) bfoverlay_test_mount_handle_valid_descriptor,
	          narrow_string_length(
	           bfoverlay_test_mount_handle_valid_descriptor ) );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bfoverlay_test_tools_mount_handle_write_temp_file(
	          "bfoverlay_test_mount_handle_bad_desc.txt",
	          (const uint8_t *) bfoverlay_test_mount_handle_missing_data_descriptor,
	          narrow_string_length(
	           bfoverlay_test_mount_handle_missing_data_descriptor ) );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases with NULL mount_handle
	 */
	result = mount_handle_open(
	          NULL,
	          _SYSTEM_STRING( "bfoverlay_test_mount_handle_desc.txt" ),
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

	result = mount_handle_close(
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

	result = mount_handle_get_file_entry_by_path(
	          NULL,
	          _SYSTEM_STRING( "/" ),
	          &file_entry,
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

	/* Initialize handle
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open error cases
	 */
	result = mount_handle_open(
	          mount_handle,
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

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "bfoverlay_test_mount_handle_nonexistent.txt" ),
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

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "bfoverlay_test_mount_handle_bad_desc.txt" ),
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

	/* Test get_file_entry_by_path error cases before prefix set
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          NULL,
	          &file_entry,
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

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "" ),
	          &file_entry,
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

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/" ),
	          &file_entry,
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

	/* Set path prefix and open valid descriptor
	 */
#if defined( WINAPI )
	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "\\BFOVERLAY" ),
	          11,
	          &error );
#else
	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/bfoverlay" ),
	          11,
	          &error );
#endif
	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "bfoverlay_test_mount_handle_desc.txt" ),
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Retrieve root directory file entry
	 */
#if defined( WINAPI )
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "\\" ),
	          &file_entry,
	          &error );
#else
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/" ),
	          &file_entry,
	          &error );
#endif
	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Retrieve virtual file entry
	 */
#if defined( WINAPI )
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "\\BFOVERLAY1" ),
	          &file_entry,
	          &error );
#else
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/bfoverlay1" ),
	          &file_entry,
	          &error );
#endif
	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test trailing path separator handling
	 */
#if defined( WINAPI )
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "\\BFOVERLAY1\\" ),
	          &file_entry,
	          &error );
#else
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/bfoverlay1/" ),
	          &file_entry,
	          &error );
#endif
	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error when file_entry pointer is already set
	 */
#if defined( WINAPI )
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "\\BFOVERLAY1" ),
	          &file_entry,
	          &error );
#else
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/bfoverlay1" ),
	          &file_entry,
	          &error );
#endif
	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Retrieve nonexistent path
	 */
#if defined( WINAPI )
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "\\nonexistent" ),
	          &file_entry,
	          &error );
#else
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/nonexistent" ),
	          &file_entry,
	          &error );
#endif
	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Close and free mount handle
	 */
	result = mount_handle_close(
	          mount_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "bfoverlay_test_mount_handle_data.raw" );
	remove(
	 "bfoverlay_test_mount_handle_desc.txt" );
	remove(
	 "bfoverlay_test_mount_handle_bad_desc.txt" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_close(
		 mount_handle,
		 NULL );
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	remove(
	 "bfoverlay_test_mount_handle_data.raw" );
	remove(
	 "bfoverlay_test_mount_handle_desc.txt" );
	remove(
	 "bfoverlay_test_mount_handle_bad_desc.txt" );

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
	 "mount_handle_initialize",
	 bfoverlay_test_tools_mount_handle_initialize );

	BFOVERLAY_TEST_RUN(
	 "mount_handle_free",
	 bfoverlay_test_tools_mount_handle_free );

	BFOVERLAY_TEST_RUN(
	 "mount_handle_setters",
	 bfoverlay_test_tools_mount_handle_setters );

	BFOVERLAY_TEST_RUN(
	 "mount_handle_open_and_get_file_entry",
	 bfoverlay_test_tools_mount_handle_open_and_get_file_entry );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
