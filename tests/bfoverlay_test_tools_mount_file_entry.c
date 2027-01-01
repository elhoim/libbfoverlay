/*
 * Tools mount file entry test program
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

#if defined( HAVE_SYS_STAT_H )
#include <sys/stat.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "bfoverlay_test_libbfoverlay.h"
#include "bfoverlay_test_libcerror.h"
#include "bfoverlay_test_macros.h"
#include "bfoverlay_test_memory.h"
#include "bfoverlay_test_unused.h"

#include "../bfoverlaytools/mount_file_entry.h"
#include "../bfoverlaytools/mount_file_system.h"

#if !defined( S_IFDIR )
#define S_IFDIR 0x4000
#endif

#if !defined( S_IFREG )
#define S_IFREG 0x8000
#endif

/* Helper to write a temporary file
 * Returns 1 if successful or 0 on error
 */
static int bfoverlay_test_tools_mount_file_entry_write_temp_file(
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

/* Tests mount_file_entry_initialize and mount_file_entry_free
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_file_entry_initialize_and_free(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 2;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = mount_file_entry_initialize(
	          NULL,
	          file_system,
	          _SYSTEM_STRING( "bfoverlay1" ),
	          10,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	file_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "bfoverlay1" ),
	          10,
	          NULL,
	          &error );

	file_entry = NULL;

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          NULL,
	          _SYSTEM_STRING( "bfoverlay1" ),
	          10,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "bfoverlay1" ),
	          (size_t) SSIZE_MAX,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_free(
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular cases (with name, without name, empty name)
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "bfoverlay1" ),
	          10,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          NULL,
	          0,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		bfoverlay_test_malloc_attempts_before_fail = test_number;

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          _SYSTEM_STRING( "bfoverlay1" ),
		          10,
		          NULL,
		          &error );

		if( bfoverlay_test_malloc_attempts_before_fail != -1 )
		{
			bfoverlay_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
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
			 "file_entry",
			 file_entry );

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

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          _SYSTEM_STRING( "bfoverlay1" ),
		          10,
		          NULL,
		          &error );

		if( bfoverlay_test_memset_attempts_before_fail != -1 )
		{
			bfoverlay_test_memset_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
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
			 "file_entry",
			 file_entry );

			BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_BFOVERLAY_TEST_MEMORY ) */

	result = mount_file_system_free(
	          &file_system,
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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

static const char *bfoverlay_test_mount_entry_cow_descriptor =
 "# basic file overlay descriptor file\n"
 "layer: offset=0 size=8192\n"
 "layer: offset=0 size=4096 file=\"bfoverlay_test_mount_entry_data.raw\" file_offset=0\n"
 "layer: offset=0 file=\"bfoverlay_test_mount_entry.cow\" copy-on-write\n";

/* Tests mount_file_entry metadata, hierarchy, and I/O functions
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_file_entry_operations(
     void )
{
	uint8_t data_buffer[ 4096 ];
	uint8_t read_buffer[ 128 ];
	uint8_t write_buffer[ 128 ];
	system_character_t name_buffer[ 32 ];

	libbfoverlay_handle_t *bfoverlay_handle = NULL;
	libcerror_error_t *error                = NULL;
	mount_file_entry_t *parent_entry        = NULL;
	mount_file_entry_t *root_entry          = NULL;
	mount_file_entry_t *sub_entry           = NULL;
	mount_file_entry_t *unnamed_entry       = NULL;
	mount_file_system_t *file_system        = NULL;
	void *memset_result                     = NULL;
	size64_t size                           = 0;
	size_t name_size                        = 0;
	ssize_t read_count                      = 0;
	ssize_t write_count                     = 0;
	uint64_t timestamp                      = 0;
	uint16_t file_mode                      = 0;
	int compare_result                      = 0;
	int number_of_sub_entries               = 0;
	int result                              = 0;

	/* Prepare temporary files
	 */
	remove(
	 "bfoverlay_test_mount_entry.cow" );

	memset_result = memory_set(
	                 data_buffer,
	                 0x33,
	                 sizeof( data_buffer ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 write_buffer,
	                 0x77,
	                 sizeof( write_buffer ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = bfoverlay_test_tools_mount_file_entry_write_temp_file(
	          "bfoverlay_test_mount_entry_data.raw",
	          data_buffer,
	          sizeof( data_buffer ) );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bfoverlay_test_tools_mount_file_entry_write_temp_file(
	          "bfoverlay_test_mount_entry_desc.txt",
	          (const uint8_t *) bfoverlay_test_mount_entry_cow_descriptor,
	          narrow_string_length(
	           bfoverlay_test_mount_entry_cow_descriptor ) );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Initialize file system with COW handle and IO trace
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/bfoverlay" ),
	          11,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_set_io_trace_file(
	          file_system,
	          _SYSTEM_STRING( "bfoverlay_test_mount_entry_trace.log" ),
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

	result = libbfoverlay_handle_open(
	          bfoverlay_handle,
	          "bfoverlay_test_mount_entry_desc.txt",
	          LIBBFOVERLAY_OPEN_READ_WRITE,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfoverlay_handle_open_data_files(
	          bfoverlay_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_append_handle(
	          file_system,
	          bfoverlay_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test NULL file_entry error cases
	 */
	result = mount_file_entry_get_parent_file_entry(
	          NULL,
	          &parent_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_creation_time(
	          NULL,
	          &timestamp,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_access_time(
	          NULL,
	          &timestamp,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_modification_time(
	          NULL,
	          &timestamp,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_inode_change_time(
	          NULL,
	          &timestamp,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_file_mode(
	          NULL,
	          &file_mode,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name_size(
	          NULL,
	          &name_size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          NULL,
	          name_buffer,
	          32,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &number_of_sub_entries,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
	          &sub_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = mount_file_entry_read_buffer_at_offset(
	              NULL,
	              read_buffer,
	              sizeof( read_buffer ),
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	write_count = mount_file_entry_write_buffer_at_offset(
	               NULL,
	               write_buffer,
	               sizeof( write_buffer ),
	               0,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_resize(
	          NULL,
	          4096,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_size(
	          NULL,
	          &size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Initialize root directory entry and unnamed entry
	 */
	result = mount_file_entry_initialize(
	          &root_entry,
	          file_system,
	          _SYSTEM_STRING( "" ),
	          0,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          &unnamed_entry,
	          file_system,
	          NULL,
	          0,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test root directory properties
	 */
	result = mount_file_entry_get_parent_file_entry(
	          root_entry,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	parent_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_file_entry_get_parent_file_entry(
	          root_entry,
	          &parent_entry,
	          &error );

	parent_entry = NULL;

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_parent_file_entry(
	          root_entry,
	          &parent_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test timestamps (valid + NULL output error)
	 */
	result = mount_file_entry_get_creation_time(
	          root_entry,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_creation_time(
	          root_entry,
	          &timestamp,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_access_time(
	          root_entry,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_access_time(
	          root_entry,
	          &timestamp,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_modification_time(
	          root_entry,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_modification_time(
	          root_entry,
	          &timestamp,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_inode_change_time(
	          root_entry,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_inode_change_time(
	          root_entry,
	          &timestamp,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test file mode and size for root directory
	 */
	result = mount_file_entry_get_file_mode(
	          root_entry,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_file_mode(
	          root_entry,
	          &file_mode,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT16(
	 "file_mode",
	 file_mode,
	 (uint16_t) ( S_IFDIR | 0555 ) );

	result = mount_file_entry_get_size(
	          root_entry,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_size(
	          root_entry,
	          &size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 0 );

	/* Test get_name on unnamed entry
	 */
	result = mount_file_entry_get_name(
	          unnamed_entry,
	          name_buffer,
	          32,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test sub-entries of root directory
	 */
	result = mount_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          &number_of_sub_entries,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_entries",
	 number_of_sub_entries,
	 1 );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	sub_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &sub_entry,
	          &error );

	sub_entry = NULL;

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          -1,
	          &sub_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          1,
	          &sub_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &sub_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "sub_entry",
	 sub_entry );

	/* Test sub-entry properties: parent, file_mode, name_size, name, sub_entries=0, size, read, write, resize
	 */
	result = mount_file_entry_get_parent_file_entry(
	          sub_entry,
	          &parent_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "parent_entry",
	 parent_entry );

	result = mount_file_entry_free(
	          &parent_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_file_mode(
	          sub_entry,
	          &file_mode,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT16(
	 "file_mode",
	 file_mode,
	 (uint16_t) ( S_IFREG | 0644 ) );

	result = mount_file_entry_get_name_size(
	          sub_entry,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name_size(
	          sub_entry,
	          &name_size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_SIZE(
	 "name_size",
	 name_size,
	 (size_t) 11 );

	result = mount_file_entry_get_name(
	          sub_entry,
	          NULL,
	          32,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          sub_entry,
	          name_buffer,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          sub_entry,
	          name_buffer,
	          4,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          sub_entry,
	          name_buffer,
	          32,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	compare_result = system_string_compare(
	                  name_buffer,
	                  _SYSTEM_STRING( "bfoverlay1" ),
	                  10 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          sub_entry,
	          &number_of_sub_entries,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_entries",
	 number_of_sub_entries,
	 0 );

	result = mount_file_entry_get_size(
	          sub_entry,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_size(
	          sub_entry,
	          &size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 8192 );

	/* Test read, write, and resize on sub_entry (and error paths on root_entry)
	 */
	read_count = mount_file_entry_read_buffer_at_offset(
	              root_entry,
	              read_buffer,
	              sizeof( read_buffer ),
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	write_count = mount_file_entry_write_buffer_at_offset(
	               root_entry,
	               write_buffer,
	               sizeof( write_buffer ),
	               0,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_resize(
	          root_entry,
	          4096,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = mount_file_entry_read_buffer_at_offset(
	              sub_entry,
	              read_buffer,
	              sizeof( read_buffer ),
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( read_buffer ) );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 0x33 );

	write_count = mount_file_entry_write_buffer_at_offset(
	               sub_entry,
	               write_buffer,
	               sizeof( write_buffer ),
	               0,
	               &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) sizeof( write_buffer ) );

	read_count = mount_file_entry_read_buffer_at_offset(
	              sub_entry,
	              read_buffer,
	              sizeof( read_buffer ),
	              0,
	              &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( read_buffer ) );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 0x77 );

	result = mount_file_entry_resize(
	          sub_entry,
	          12288,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_size(
	          sub_entry,
	          &size,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 12288 );

	/* Clean up
	 */
	result = mount_file_entry_free(
	          &sub_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &unnamed_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &root_entry,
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

	result = libbfoverlay_handle_free(
	          &bfoverlay_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "bfoverlay_test_mount_entry.cow" );
	remove(
	 "bfoverlay_test_mount_entry_data.raw" );
	remove(
	 "bfoverlay_test_mount_entry_desc.txt" );
	remove(
	 "bfoverlay_test_mount_entry_trace.log" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( parent_entry != NULL )
	{
		mount_file_entry_free(
		 &parent_entry,
		 NULL );
	}
	if( sub_entry != NULL )
	{
		mount_file_entry_free(
		 &sub_entry,
		 NULL );
	}
	if( unnamed_entry != NULL )
	{
		mount_file_entry_free(
		 &unnamed_entry,
		 NULL );
	}
	if( root_entry != NULL )
	{
		mount_file_entry_free(
		 &root_entry,
		 NULL );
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
	remove(
	 "bfoverlay_test_mount_entry.cow" );
	remove(
	 "bfoverlay_test_mount_entry_data.raw" );
	remove(
	 "bfoverlay_test_mount_entry_desc.txt" );
	remove(
	 "bfoverlay_test_mount_entry_trace.log" );

	return( 0 );
}

/* Tests the mount file entry functions with missing handles and failing memory functions
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_file_entry_error_cases(
     void )
{
	libcerror_error_t *error           = NULL;
	libcdata_array_t *handles_array    = NULL;
	mount_file_entry_t *file_entry     = NULL;
	mount_file_entry_t *sub_file_entry = NULL;
	mount_file_system_t *file_system   = NULL;
	int handle_index                   = 0;
	int number_of_sub_file_entries     = -1;
	int result                         = 0;

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	system_character_t name[ 5 ];

	libbfoverlay_handle_t *bfoverlay_handle = NULL;
	int test_number                         = 0;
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

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "" ),
	          0,
	          NULL,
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

	result = mount_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_sub_file_entries,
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

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_file_entries",
	 number_of_sub_file_entries,
	 -1 );

	file_system->handles_array = NULL;

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_file_entry,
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

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "sub_file_entry",
	 sub_file_entry );

	/* Test error cases where the path prefix or the handle is missing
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

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_file_entry,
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

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_file_entry,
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
	 "sub_file_entry",
	 sub_file_entry );

	/* Test the maximum number of sub file entries
	 */
	for( handle_index = 0;
	     handle_index < 998;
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

	result = mount_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_sub_file_entries,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_file_entries",
	 number_of_sub_file_entries,
	 999 );

	number_of_sub_file_entries = -1;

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

	result = mount_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_sub_file_entries,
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

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_file_entries",
	 number_of_sub_file_entries,
	 -1 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	 "error",
	 error );

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	/* Test retrieving the sub and parent file entry with malloc failing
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

	result = libbfoverlay_handle_initialize(
	          &bfoverlay_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_append_handle(
	          file_system,
	          bfoverlay_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "" ),
	          0,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		bfoverlay_test_malloc_attempts_before_fail = test_number;

		result = mount_file_entry_get_sub_file_entry_by_index(
		          file_entry,
		          0,
		          &sub_file_entry,
		          &error );

		if( bfoverlay_test_malloc_attempts_before_fail != -1 )
		{
			bfoverlay_test_malloc_attempts_before_fail = -1;

			result = mount_file_entry_free(
			          &sub_file_entry,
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
			          LIBCERROR_ERROR_DOMAIN_MEMORY,
			          LIBCERROR_MEMORY_ERROR_INSUFFICIENT );

			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			libcerror_error_free(
			 &error );

			BFOVERLAY_TEST_ASSERT_IS_NULL(
			 "sub_file_entry",
			 sub_file_entry );
		}
	}

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "" ),
	          0,
	          bfoverlay_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		bfoverlay_test_malloc_attempts_before_fail = test_number;

		result = mount_file_entry_get_parent_file_entry(
		          file_entry,
		          &sub_file_entry,
		          &error );

		if( bfoverlay_test_malloc_attempts_before_fail != -1 )
		{
			bfoverlay_test_malloc_attempts_before_fail = -1;

			result = mount_file_entry_free(
			          &sub_file_entry,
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
			          LIBCERROR_ERROR_DOMAIN_MEMORY,
			          LIBCERROR_MEMORY_ERROR_INSUFFICIENT );

			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			libcerror_error_free(
			 &error );

			BFOVERLAY_TEST_ASSERT_IS_NULL(
			 "sub_file_entry",
			 sub_file_entry );
		}
	}

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test mount_file_entry_initialize and mount_file_entry_get_name with memcpy failing
	 */
	bfoverlay_test_memcpy_attempts_before_fail = 0;

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "name" ),
	          4,
	          bfoverlay_handle,
	          &error );

	if( bfoverlay_test_memcpy_attempts_before_fail != -1 )
	{
		bfoverlay_test_memcpy_attempts_before_fail = -1;

		result = mount_file_entry_free(
		          &file_entry,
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
		          LIBCERROR_RUNTIME_ERROR_COPY_FAILED );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		libcerror_error_free(
		 &error );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "file_entry",
		 file_entry );
	}

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "name" ),
	          4,
	          bfoverlay_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	bfoverlay_test_memcpy_attempts_before_fail = 0;

	result = mount_file_entry_get_name(
	          file_entry,
	          name,
	          5,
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

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfoverlay_handle_free(
	          &bfoverlay_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	 "error",
	 error );
#endif /* defined( HAVE_BFOVERLAY_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( sub_file_entry != NULL )
	{
		mount_file_entry_free(
		 &sub_file_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	if( bfoverlay_handle != NULL )
	{
		libbfoverlay_handle_free(
		 &bfoverlay_handle,
		 NULL );
	}
#endif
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
	 "mount_file_entry_initialize_and_free",
	 bfoverlay_test_tools_mount_file_entry_initialize_and_free );

	BFOVERLAY_TEST_RUN(
	 "mount_file_entry_operations",
	 bfoverlay_test_tools_mount_file_entry_operations );

	BFOVERLAY_TEST_RUN(
	 "mount_file_entry_error_cases",
	 bfoverlay_test_tools_mount_file_entry_error_cases );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
