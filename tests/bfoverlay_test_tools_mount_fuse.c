/*
 * Tools mount fuse functions test program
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

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "bfoverlay_test_function_hooks.h"
#include "bfoverlay_test_libbfoverlay.h"
#include "bfoverlay_test_libcerror.h"
#include "bfoverlay_test_macros.h"
#include "bfoverlay_test_memory.h"
#include "bfoverlay_test_unused.h"

#include "../bfoverlaytools/mount_file_entry.h"
#include "../bfoverlaytools/mount_file_system.h"
#include "../bfoverlaytools/mount_fuse.h"
#include "../bfoverlaytools/mount_handle.h"

/* The mount handle used by the mount fuse functions
 */
mount_handle_t *bfoverlaymount_mount_handle = NULL;

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

/* The members of struct fuse_darwin_attr do not have a st_ prefix
 */
#if defined( __APPLE__ )
#define BFOVERLAY_TEST_MOUNT_FUSE_STAT_MODE( stat_info )	( stat_info )->mode
#define BFOVERLAY_TEST_MOUNT_FUSE_STAT_NLINK( stat_info )	( stat_info )->nlink
#define BFOVERLAY_TEST_MOUNT_FUSE_STAT_SIZE( stat_info )	( stat_info )->size
#define BFOVERLAY_TEST_MOUNT_FUSE_STAT_ATIME( stat_info )	( stat_info )->atimespec.tv_sec
#define BFOVERLAY_TEST_MOUNT_FUSE_STAT_CTIME( stat_info )	( stat_info )->ctimespec.tv_sec
#define BFOVERLAY_TEST_MOUNT_FUSE_STAT_MTIME( stat_info )	( stat_info )->mtimespec.tv_sec
#else
#define BFOVERLAY_TEST_MOUNT_FUSE_STAT_MODE( stat_info )	( stat_info )->st_mode
#define BFOVERLAY_TEST_MOUNT_FUSE_STAT_NLINK( stat_info )	( stat_info )->st_nlink
#define BFOVERLAY_TEST_MOUNT_FUSE_STAT_SIZE( stat_info )	( stat_info )->st_size
#define BFOVERLAY_TEST_MOUNT_FUSE_STAT_ATIME( stat_info )	( stat_info )->st_atime
#define BFOVERLAY_TEST_MOUNT_FUSE_STAT_CTIME( stat_info )	( stat_info )->st_ctime
#define BFOVERLAY_TEST_MOUNT_FUSE_STAT_MTIME( stat_info )	( stat_info )->st_mtime
#endif

#define BFOVERLAY_TEST_MOUNT_FUSE_MAXIMUM_NUMBER_OF_ENTRIES	8

/* Wrappers for functions that have additional arguments in FUSE 3
 */
#if defined( HAVE_LIBFUSE3 )
#define bfoverlay_test_mount_fuse_getattr( path, stat_info ) \
	mount_fuse_getattr( path, stat_info, NULL )

#define bfoverlay_test_mount_fuse_readdir( path, buffer, filler, file_info ) \
	mount_fuse_readdir( path, buffer, filler, 0, file_info, 0 )

#define bfoverlay_test_mount_fuse_truncate( path, size ) \
	mount_fuse_truncate( path, size, NULL )
#else
#define bfoverlay_test_mount_fuse_getattr( path, stat_info ) \
	mount_fuse_getattr( path, stat_info )

#define bfoverlay_test_mount_fuse_readdir( path, buffer, filler, file_info ) \
	mount_fuse_readdir( path, buffer, filler, 0, file_info )

#define bfoverlay_test_mount_fuse_truncate( path, size ) \
	mount_fuse_truncate( path, size )
#endif /* defined( HAVE_LIBFUSE3 ) */

typedef struct bfoverlay_test_mount_fuse_directory bfoverlay_test_mount_fuse_directory_t;

struct bfoverlay_test_mount_fuse_directory
{
	/* The names of the directory entries
	 */
	char names[ BFOVERLAY_TEST_MOUNT_FUSE_MAXIMUM_NUMBER_OF_ENTRIES ][ 32 ];

	/* The file modes of the directory entries
	 */
	int file_modes[ BFOVERLAY_TEST_MOUNT_FUSE_MAXIMUM_NUMBER_OF_ENTRIES ];

	/* The sizes of the directory entries
	 */
	int64_t sizes[ BFOVERLAY_TEST_MOUNT_FUSE_MAXIMUM_NUMBER_OF_ENTRIES ];

	/* The number of directory entries
	 */
	int number_of_entries;

	/* The maximum number of directory entries, after which the directory is full
	 */
	int maximum_number_of_entries;
};

static const char *bfoverlay_test_mount_fuse_descriptor =
 "# basic file overlay descriptor file\n"
 "layer: offset=0 size=8192\n"
 "layer: offset=4096 size=4096 file=\"bfoverlay_test_mount_fuse_data.raw\" file_offset=0\n"
 "layer: offset=0 file=\"bfoverlay_test_mount_fuse_data.cow\" copy-on-write\n";

/* Helper to write a temporary file
 * Returns 1 if successful or 0 on error
 */
static int bfoverlay_test_tools_mount_fuse_write_temp_file(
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

/* Directory entry filler that stores the directory entries in a test directory
 * Returns 0 if successful or 1 if the directory is full
 */
#if defined( HAVE_LIBFUSE3 )
static int bfoverlay_test_mount_fuse_filler(
            void *buffer,
            const char *name,
            const mount_fuse_stat_t *stat_info,
            off_t offset BFOVERLAY_TEST_ATTRIBUTE_UNUSED,
            enum fuse_fill_dir_flags flags BFOVERLAY_TEST_ATTRIBUTE_UNUSED )
#else
static int bfoverlay_test_mount_fuse_filler(
            void *buffer,
            const char *name,
            const mount_fuse_stat_t *stat_info,
            off_t offset BFOVERLAY_TEST_ATTRIBUTE_UNUSED )
#endif
{
	bfoverlay_test_mount_fuse_directory_t *directory = NULL;
	size_t name_length                               = 0;
	int entry_index                                  = 0;

	BFOVERLAY_TEST_UNREFERENCED_PARAMETER( offset )

#if defined( HAVE_LIBFUSE3 )
	BFOVERLAY_TEST_UNREFERENCED_PARAMETER( flags )
#endif

	directory   = (bfoverlay_test_mount_fuse_directory_t *) buffer;
	entry_index = directory->number_of_entries;

	if( ( entry_index >= directory->maximum_number_of_entries )
	 || ( entry_index >= BFOVERLAY_TEST_MOUNT_FUSE_MAXIMUM_NUMBER_OF_ENTRIES ) )
	{
		return( 1 );
	}
	name_length = narrow_string_length(
	               name );

	if( name_length >= 32 )
	{
		return( 1 );
	}
	if( memory_copy(
	     directory->names[ entry_index ],
	     name,
	     name_length + 1 ) == NULL )
	{
		return( 1 );
	}
	directory->file_modes[ entry_index ] = (int) BFOVERLAY_TEST_MOUNT_FUSE_STAT_MODE( stat_info );
	directory->sizes[ entry_index ]      = (int64_t) BFOVERLAY_TEST_MOUNT_FUSE_STAT_SIZE( stat_info );

	directory->number_of_entries += 1;

	return( 0 );
}

/* Creates the test files and opens the mount handle used by the mount fuse functions
 * Returns 1 if successful or 0 on error
 */
static int bfoverlay_test_mount_fuse_open_mount_handle(
            void )
{
	uint8_t data[ 4096 ];

	if( memory_set(
	     data,
	     0x42,
	     sizeof( data ) ) == NULL )
	{
		return( 0 );
	}
	remove(
	 "bfoverlay_test_mount_fuse_data.cow" );

	if( bfoverlay_test_tools_mount_fuse_write_temp_file(
	     "bfoverlay_test_mount_fuse_data.raw",
	     data,
	     sizeof( data ) ) != 1 )
	{
		return( 0 );
	}
	if( bfoverlay_test_tools_mount_fuse_write_temp_file(
	     "bfoverlay_test_mount_fuse_desc.txt",
	     (const uint8_t *) bfoverlay_test_mount_fuse_descriptor,
	     narrow_string_length(
	      bfoverlay_test_mount_fuse_descriptor ) ) != 1 )
	{
		return( 0 );
	}
	if( mount_handle_initialize(
	     &bfoverlaymount_mount_handle,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	if( mount_handle_set_path_prefix(
	     bfoverlaymount_mount_handle,
	     _SYSTEM_STRING( "/bfoverlay" ),
	     11,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	if( mount_handle_open(
	     bfoverlaymount_mount_handle,
	     _SYSTEM_STRING( "bfoverlay_test_mount_fuse_desc.txt" ),
	     NULL ) != 1 )
	{
		return( 0 );
	}
	return( 1 );
}

/* Closes the mount handle used by the mount fuse functions and removes the test files
 */
static void bfoverlay_test_mount_fuse_close_mount_handle(
             void )
{
	if( bfoverlaymount_mount_handle != NULL )
	{
		mount_handle_close(
		 bfoverlaymount_mount_handle,
		 NULL );
		mount_handle_free(
		 &bfoverlaymount_mount_handle,
		 NULL );
	}
	remove(
	 "bfoverlay_test_mount_fuse_data.cow" );
	remove(
	 "bfoverlay_test_mount_fuse_data.raw" );
	remove(
	 "bfoverlay_test_mount_fuse_desc.txt" );
}

/* Appends a handle without opened data files to the file system of the mount handle
 * Returns 1 if successful or 0 on error
 */
static int bfoverlay_test_mount_fuse_append_closed_handle(
            void )
{
	libbfoverlay_handle_t *bfoverlay_handle = NULL;

	if( libbfoverlay_handle_initialize(
	     &bfoverlay_handle,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	if( mount_file_system_append_handle(
	     bfoverlaymount_mount_handle->file_system,
	     bfoverlay_handle,
	     NULL ) != 1 )
	{
		libbfoverlay_handle_free(
		 &bfoverlay_handle,
		 NULL );

		return( 0 );
	}
	return( 1 );
}

/* Tests the mount_fuse_set_stat_info function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_fuse_set_stat_info(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	void *memset_result      = NULL;
	int result               = 0;

	memset_result = memory_set(
	                 &stat_info,
	                 0,
	                 sizeof( stat_info ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Test regular cases
	 */
	result = mount_fuse_set_stat_info(
	          &stat_info,
	          1234,
	          0x81a4,
	          (int64_t) 1500000001 * 1000000000,
	          (int64_t) 1500000002 * 1000000000,
	          (int64_t) 1500000003 * 1000000000,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.size",
	 (int64_t) BFOVERLAY_TEST_MOUNT_FUSE_STAT_SIZE( &stat_info ),
	 (int64_t) 1234 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "stat_info.mode",
	 (int) BFOVERLAY_TEST_MOUNT_FUSE_STAT_MODE( &stat_info ),
	 (int) 0x81a4 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "stat_info.nlink",
	 (int) BFOVERLAY_TEST_MOUNT_FUSE_STAT_NLINK( &stat_info ),
	 (int) 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.atime",
	 (int64_t) BFOVERLAY_TEST_MOUNT_FUSE_STAT_ATIME( &stat_info ),
	 (int64_t) 1500000001 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.ctime",
	 (int64_t) BFOVERLAY_TEST_MOUNT_FUSE_STAT_CTIME( &stat_info ),
	 (int64_t) 1500000002 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.mtime",
	 (int64_t) BFOVERLAY_TEST_MOUNT_FUSE_STAT_MTIME( &stat_info ),
	 (int64_t) 1500000003 );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          0,
	          0x416d,
	          0,
	          0,
	          0,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.size",
	 (int64_t) BFOVERLAY_TEST_MOUNT_FUSE_STAT_SIZE( &stat_info ),
	 (int64_t) 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "stat_info.mode",
	 (int) BFOVERLAY_TEST_MOUNT_FUSE_STAT_MODE( &stat_info ),
	 (int) 0x416d );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "stat_info.nlink",
	 (int) BFOVERLAY_TEST_MOUNT_FUSE_STAT_NLINK( &stat_info ),
	 (int) 2 );

	/* Test error cases
	 */
	result = mount_fuse_set_stat_info(
	          NULL,
	          1234,
	          0x81a4,
	          0,
	          0,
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
	          LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) UINT64_MAX,
	          0x81a4,
	          0,
	          0,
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
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.size",
	 (int64_t) BFOVERLAY_TEST_MOUNT_FUSE_STAT_SIZE( &stat_info ),
	 (int64_t) 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_fuse_filldir function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_fuse_filldir(
     void )
{
	bfoverlay_test_mount_fuse_directory_t directory;
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_system_t *file_system = NULL;
	void *memset_result              = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	result = bfoverlay_test_mount_fuse_open_mount_handle();

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memset_result = memory_set(
	                 &directory,
	                 0,
	                 sizeof( directory ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 &stat_info,
	                 0,
	                 sizeof( stat_info ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	directory.maximum_number_of_entries = 2;

	/* Test regular case without a file entry
	 */
	result = mount_fuse_filldir(
	          &directory,
	          &bfoverlay_test_mount_fuse_filler,
	          "name",
	          &stat_info,
	          file_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_STRING(
	 "directory.names[ 0 ]",
	 directory.names[ 0 ],
	 "name" );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "directory.file_modes[ 0 ]",
	 directory.file_modes[ 0 ],
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "directory.sizes[ 0 ]",
	 directory.sizes[ 0 ],
	 (int64_t) 0 );

	/* Test regular case with a file entry
	 */
	result = mount_handle_get_file_entry_by_path(
	          bfoverlaymount_mount_handle,
	          _SYSTEM_STRING( "/bfoverlay1" ),
	          &file_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_fuse_filldir(
	          &directory,
	          &bfoverlay_test_mount_fuse_filler,
	          "bfoverlay1",
	          &stat_info,
	          file_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 2 );

	BFOVERLAY_TEST_ASSERT_EQUAL_STRING(
	 "directory.names[ 1 ]",
	 directory.names[ 1 ],
	 "bfoverlay1" );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "directory.file_modes[ 1 ]",
	 directory.file_modes[ 1 ],
	 0x81a4 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "directory.sizes[ 1 ]",
	 directory.sizes[ 1 ],
	 (int64_t) 8192 );

	/* Test error case where the directory is full
	 */
	result = mount_fuse_filldir(
	          &directory,
	          &bfoverlay_test_mount_fuse_filler,
	          "name",
	          &stat_info,
	          file_entry,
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
	          LIBCERROR_RUNTIME_ERROR_SET_FAILED );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 2 );

	/* Test error case where the filler is missing
	 */
	result = mount_fuse_filldir(
	          &directory,
	          NULL,
	          "name",
	          &stat_info,
	          file_entry,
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

	/* Test error case where the timestamps cannot be retrieved
	 */
	result = mount_handle_get_file_entry_by_path(
	          bfoverlaymount_mount_handle,
	          _SYSTEM_STRING( "/" ),
	          &file_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_system             = file_entry->file_system;
	file_entry->file_system = NULL;

	result = mount_fuse_filldir(
	          &directory,
	          &bfoverlay_test_mount_fuse_filler,
	          "name",
	          &stat_info,
	          file_entry,
	          &error );

	file_entry->file_system = file_system;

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

	/* Test error case where the size cannot be retrieved
	 */
	result = bfoverlay_test_mount_fuse_append_closed_handle();

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          bfoverlaymount_mount_handle,
	          _SYSTEM_STRING( "/bfoverlay2" ),
	          &file_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_fuse_filldir(
	          &directory,
	          &bfoverlay_test_mount_fuse_filler,
	          "name",
	          &stat_info,
	          file_entry,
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

	/* Test error case where the size does not fit in the stat info
	 */
	result = mount_handle_get_file_entry_by_path(
	          bfoverlaymount_mount_handle,
	          _SYSTEM_STRING( "/bfoverlay1" ),
	          &file_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_resize(
	          file_entry,
	          (size64_t) UINT64_MAX,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_fuse_filldir(
	          &directory,
	          &bfoverlay_test_mount_fuse_filler,
	          "name",
	          &stat_info,
	          file_entry,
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

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 2 );

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	/* Test mount_fuse_filldir with memset failing
	 */
	bfoverlay_test_memset_attempts_before_fail = 0;

	directory.maximum_number_of_entries = 3;

	result = mount_fuse_filldir(
	          &directory,
	          &bfoverlay_test_mount_fuse_filler,
	          "name",
	          &stat_info,
	          file_entry,
	          &error );

	if( bfoverlay_test_memset_attempts_before_fail != -1 )
	{
		bfoverlay_test_memset_attempts_before_fail = -1;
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

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "directory.number_of_entries",
		 directory.number_of_entries,
		 2 );
	}
#endif /* defined( HAVE_BFOVERLAY_TEST_MEMORY ) */

	/* Clean up
	 */
	bfoverlay_test_mount_fuse_close_mount_handle();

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
	bfoverlay_test_mount_fuse_close_mount_handle();

	return( 0 );
}

/* Tests the mount_fuse_getattr function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_fuse_getattr(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error       = NULL;
	mount_file_entry_t *file_entry = NULL;
	void *memset_result            = NULL;
	int result                     = 0;

	/* Initialize test
	 */
	result = bfoverlay_test_mount_fuse_open_mount_handle();

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memset_result = memory_set(
	                 &stat_info,
	                 0,
	                 sizeof( stat_info ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Test regular cases
	 */
	result = bfoverlay_test_mount_fuse_getattr(
	          "/",
	          &stat_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "stat_info.mode",
	 (int) BFOVERLAY_TEST_MOUNT_FUSE_STAT_MODE( &stat_info ),
	 (int) 0x416d );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "stat_info.nlink",
	 (int) BFOVERLAY_TEST_MOUNT_FUSE_STAT_NLINK( &stat_info ),
	 (int) 2 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.size",
	 (int64_t) BFOVERLAY_TEST_MOUNT_FUSE_STAT_SIZE( &stat_info ),
	 (int64_t) 0 );

	result = bfoverlay_test_mount_fuse_getattr(
	          "/bfoverlay1",
	          &stat_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "stat_info.mode",
	 (int) BFOVERLAY_TEST_MOUNT_FUSE_STAT_MODE( &stat_info ),
	 (int) 0x81a4 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "stat_info.nlink",
	 (int) BFOVERLAY_TEST_MOUNT_FUSE_STAT_NLINK( &stat_info ),
	 (int) 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.size",
	 (int64_t) BFOVERLAY_TEST_MOUNT_FUSE_STAT_SIZE( &stat_info ),
	 (int64_t) 8192 );

	/* Test a path that does not exist
	 */
	result = bfoverlay_test_mount_fuse_getattr(
	          "/nonexistent",
	          &stat_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	/* Test error cases
	 */
	result = bfoverlay_test_mount_fuse_getattr(
	          NULL,
	          &stat_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = bfoverlay_test_mount_fuse_getattr(
	          "/",
	          NULL );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = bfoverlay_test_mount_fuse_getattr(
	          "/bfoverlay9",
	          &stat_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	/* Test mount_fuse_getattr with memset failing, the stat info is not changed
	 */
	result = bfoverlay_test_mount_fuse_getattr(
	          "/bfoverlay1",
	          &stat_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	errno = ENOMEM;

	bfoverlay_test_memset_attempts_before_fail = 0;

	result = bfoverlay_test_mount_fuse_getattr(
	          "/",
	          &stat_info );

	if( bfoverlay_test_memset_attempts_before_fail != -1 )
	{
		bfoverlay_test_memset_attempts_before_fail = -1;
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
		 "stat_info.size",
		 (int64_t) BFOVERLAY_TEST_MOUNT_FUSE_STAT_SIZE( &stat_info ),
		 (int64_t) 8192 );
	}
#endif /* defined( HAVE_BFOVERLAY_TEST_MEMORY ) */

	/* Test error case where the size cannot be retrieved
	 */
	result = bfoverlay_test_mount_fuse_append_closed_handle();

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bfoverlay_test_mount_fuse_getattr(
	          "/bfoverlay2",
	          &stat_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Test error case where the size does not fit in the stat info
	 */
	result = mount_handle_get_file_entry_by_path(
	          bfoverlaymount_mount_handle,
	          _SYSTEM_STRING( "/bfoverlay1" ),
	          &file_entry,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_resize(
	          file_entry,
	          (size64_t) UINT64_MAX,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = bfoverlay_test_mount_fuse_getattr(
	          "/bfoverlay1",
	          &stat_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Clean up
	 */
	bfoverlay_test_mount_fuse_close_mount_handle();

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
	bfoverlay_test_mount_fuse_close_mount_handle();

	return( 0 );
}

/* Tests the mount_fuse_open and mount_fuse_release functions
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_fuse_open_and_release(
     void )
{
	struct fuse_file_info file_info;

	void *memset_result = NULL;
	int result          = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 &file_info,
	                 0,
	                 sizeof( file_info ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = bfoverlay_test_mount_fuse_open_mount_handle();

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = mount_fuse_open(
	          "/bfoverlay1",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "file_handle_is_set",
	 ( file_info.fh != 0 ),
	 1 );

	/* Test mount_fuse_open error cases
	 */
	result = mount_fuse_open(
	          "/bfoverlay1",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          NULL,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/bfoverlay1",
	          NULL );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_release error cases
	 */
	result = mount_fuse_release(
	          NULL,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/bfoverlay1",
	          NULL );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "file_handle_is_set",
	 ( file_info.fh != 0 ),
	 1 );

	/* Test mount_fuse_release with and without a file handle
	 */
	result = mount_fuse_release(
	          "/bfoverlay1",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "file_handle_is_set",
	 ( file_info.fh != 0 ),
	 0 );

	result = mount_fuse_release(
	          "/bfoverlay1",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test mount_fuse_open with a path that does not exist
	 */
	result = mount_fuse_open(
	          "/nonexistent",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "file_handle_is_set",
	 ( file_info.fh != 0 ),
	 0 );

	/* Clean up
	 */
	bfoverlay_test_mount_fuse_close_mount_handle();

	return( 1 );

on_error:
	mount_fuse_release(
	 "/bfoverlay1",
	 &file_info );
	bfoverlay_test_mount_fuse_close_mount_handle();

	return( 0 );
}

/* Tests the mount_fuse_opendir and mount_fuse_releasedir functions
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_fuse_opendir_and_releasedir(
     void )
{
	struct fuse_file_info file_info;

	void *memset_result = NULL;
	int result          = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 &file_info,
	                 0,
	                 sizeof( file_info ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = bfoverlay_test_mount_fuse_open_mount_handle();

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "file_handle_is_set",
	 ( file_info.fh != 0 ),
	 1 );

	/* Test mount_fuse_opendir error cases
	 */
	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_releasedir error cases
	 */
	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "file_handle_is_set",
	 ( file_info.fh != 0 ),
	 1 );

	/* Test mount_fuse_releasedir with and without a file handle
	 */
	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "file_handle_is_set",
	 ( file_info.fh != 0 ),
	 0 );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test mount_fuse_opendir with a path that does not exist
	 */
	result = mount_fuse_opendir(
	          "/nonexistent",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "file_handle_is_set",
	 ( file_info.fh != 0 ),
	 0 );

	/* Clean up
	 */
	bfoverlay_test_mount_fuse_close_mount_handle();

	return( 1 );

on_error:
	mount_fuse_releasedir(
	 "/",
	 &file_info );
	bfoverlay_test_mount_fuse_close_mount_handle();

	return( 0 );
}

/* Tests the mount_fuse_read, mount_fuse_write and mount_fuse_truncate functions
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_fuse_read_write_and_truncate(
     void )
{
	char buffer[ 16 ];

	struct fuse_file_info empty_file_info;
	struct fuse_file_info file_info;

	void *memset_result = NULL;
	int result          = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 &file_info,
	                 0,
	                 sizeof( file_info ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = bfoverlay_test_mount_fuse_open_mount_handle();

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memset_result = memory_set(
	                 &empty_file_info,
	                 0,
	                 sizeof( empty_file_info ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = mount_fuse_open(
	          "/bfoverlay1",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test reading across the sparse and the data layer
	 */
	result = mount_fuse_read(
	          "/bfoverlay1",
	          buffer,
	          16,
	          4090,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 16 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "buffer[ 0 ]",
	 (int) buffer[ 0 ],
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "buffer[ 5 ]",
	 (int) buffer[ 5 ],
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "buffer[ 6 ]",
	 (int) buffer[ 6 ],
	 0x42 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "buffer[ 15 ]",
	 (int) buffer[ 15 ],
	 0x42 );

	/* Test reading at the end of the data
	 */
	result = mount_fuse_read(
	          "/bfoverlay1",
	          buffer,
	          16,
	          8190,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 2 );

	result = mount_fuse_read(
	          "/bfoverlay1",
	          buffer,
	          16,
	          8192,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test writing and reading back the data
	 */
	result = mount_fuse_write(
	          "/bfoverlay1",
	          "test",
	          4,
	          4094,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 4 );

	result = mount_fuse_read(
	          "/bfoverlay1",
	          buffer,
	          16,
	          4090,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 16 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "buffer[ 3 ]",
	 (int) buffer[ 3 ],
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "buffer[ 4 ]",
	 (int) buffer[ 4 ],
	 (int) 't' );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "buffer[ 7 ]",
	 (int) buffer[ 7 ],
	 (int) 't' );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "buffer[ 8 ]",
	 (int) buffer[ 8 ],
	 0x42 );

	/* Test mount_fuse_read error cases
	 */
	result = mount_fuse_read(
	          NULL,
	          buffer,
	          16,
	          4090,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/bfoverlay1",
	          buffer,
	          (size_t) INT_MAX + 1,
	          4090,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/bfoverlay1",
	          buffer,
	          16,
	          4090,
	          NULL );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/bfoverlay1",
	          buffer,
	          16,
	          4090,
	          &empty_file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/bfoverlay1",
	          buffer,
	          16,
	          -1,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Test mount_fuse_write error cases
	 */
	result = mount_fuse_write(
	          NULL,
	          "test",
	          4,
	          4090,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_write(
	          "/bfoverlay1",
	          "test",
	          (size_t) INT_MAX + 1,
	          4090,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_write(
	          "/bfoverlay1",
	          "test",
	          4,
	          4090,
	          NULL );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_write(
	          "/bfoverlay1",
	          "test",
	          4,
	          4090,
	          &empty_file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_write(
	          "/bfoverlay1",
	          "test",
	          4,
	          -1,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Test mount_fuse_truncate error cases
	 */
	result = bfoverlay_test_mount_fuse_truncate(
	          NULL,
	          4100 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = bfoverlay_test_mount_fuse_truncate(
	          "/nonexistent",
	          4100 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	/* Clean up
	 */
	result = mount_fuse_release(
	          "/bfoverlay1",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	bfoverlay_test_mount_fuse_close_mount_handle();

	return( 1 );

on_error:
	mount_fuse_release(
	 "/bfoverlay1",
	 &file_info );
	bfoverlay_test_mount_fuse_close_mount_handle();

	return( 0 );
}

/* Tests the mount_fuse_readdir function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_fuse_readdir(
     void )
{
	bfoverlay_test_mount_fuse_directory_t directory;
	struct fuse_file_info file_info;

	void *memset_result           = NULL;
	int handle_index              = 0;
	int maximum_number_of_entries = 0;
	int result                    = 0;

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	int test_number               = 0;
#endif

	/* Initialize test
	 */
	memset_result = memory_set(
	                 &file_info,
	                 0,
	                 sizeof( file_info ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = bfoverlay_test_mount_fuse_open_mount_handle();

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memset_result = memory_set(
	                 &directory,
	                 0,
	                 sizeof( directory ) );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Test error case without a file handle
	 */
	result = bfoverlay_test_mount_fuse_readdir(
	          "/",
	          &directory,
	          &bfoverlay_test_mount_fuse_filler,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test reading the root directory
	 */
	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	directory.maximum_number_of_entries = BFOVERLAY_TEST_MOUNT_FUSE_MAXIMUM_NUMBER_OF_ENTRIES;

	result = bfoverlay_test_mount_fuse_readdir(
	          "/",
	          &directory,
	          &bfoverlay_test_mount_fuse_filler,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 3 );

	BFOVERLAY_TEST_ASSERT_EQUAL_STRING(
	 "directory.names[ 0 ]",
	 directory.names[ 0 ],
	 "." );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "directory.file_modes[ 0 ]",
	 directory.file_modes[ 0 ],
	 0x416d );

	BFOVERLAY_TEST_ASSERT_EQUAL_STRING(
	 "directory.names[ 1 ]",
	 directory.names[ 1 ],
	 ".." );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "directory.file_modes[ 1 ]",
	 directory.file_modes[ 1 ],
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_STRING(
	 "directory.names[ 2 ]",
	 directory.names[ 2 ],
	 "bfoverlay1" );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "directory.file_modes[ 2 ]",
	 directory.file_modes[ 2 ],
	 0x81a4 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "directory.sizes[ 2 ]",
	 directory.sizes[ 2 ],
	 (int64_t) 8192 );

	/* Test error cases
	 */
	result = bfoverlay_test_mount_fuse_readdir(
	          NULL,
	          &directory,
	          &bfoverlay_test_mount_fuse_filler,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = bfoverlay_test_mount_fuse_readdir(
	          "/",
	          &directory,
	          &bfoverlay_test_mount_fuse_filler,
	          NULL );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = bfoverlay_test_mount_fuse_readdir(
	          "/",
	          &directory,
	          NULL,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Test error cases where the directory is full
	 */
	for( maximum_number_of_entries = 0;
	     maximum_number_of_entries < 3;
	     maximum_number_of_entries++ )
	{
		directory.maximum_number_of_entries = maximum_number_of_entries;
		directory.number_of_entries         = 0;

		result = bfoverlay_test_mount_fuse_readdir(
		          "/",
		          &directory,
		          &bfoverlay_test_mount_fuse_filler,
		          &file_info );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "directory.number_of_entries",
		 directory.number_of_entries,
		 maximum_number_of_entries );
	}
	directory.maximum_number_of_entries = BFOVERLAY_TEST_MOUNT_FUSE_MAXIMUM_NUMBER_OF_ENTRIES;

	/* Test reading a file entry, which has a parent and no sub file entries
	 */
	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/bfoverlay1",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	directory.number_of_entries = 0;

	result = bfoverlay_test_mount_fuse_readdir(
	          "/bfoverlay1",
	          &directory,
	          &bfoverlay_test_mount_fuse_filler,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 2 );

	BFOVERLAY_TEST_ASSERT_EQUAL_STRING(
	 "directory.names[ 0 ]",
	 directory.names[ 0 ],
	 "." );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "directory.file_modes[ 0 ]",
	 directory.file_modes[ 0 ],
	 0x81a4 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "directory.sizes[ 0 ]",
	 directory.sizes[ 0 ],
	 (int64_t) 8192 );

	BFOVERLAY_TEST_ASSERT_EQUAL_STRING(
	 "directory.names[ 1 ]",
	 directory.names[ 1 ],
	 ".." );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "directory.file_modes[ 1 ]",
	 directory.file_modes[ 1 ],
	 0x416d );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT64(
	 "directory.sizes[ 1 ]",
	 directory.sizes[ 1 ],
	 (int64_t) 0 );

	/* Test error case where the directory is full when the parent file entry is added
	 */
	directory.maximum_number_of_entries = 1;
	directory.number_of_entries         = 0;

	result = bfoverlay_test_mount_fuse_readdir(
	          "/bfoverlay1",
	          &directory,
	          &bfoverlay_test_mount_fuse_filler,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_STRING(
	 "directory.names[ 0 ]",
	 directory.names[ 0 ],
	 "." );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "directory.file_modes[ 0 ]",
	 directory.file_modes[ 0 ],
	 0x81a4 );

	directory.maximum_number_of_entries = BFOVERLAY_TEST_MOUNT_FUSE_MAXIMUM_NUMBER_OF_ENTRIES;

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	/* Test mount_fuse_readdir with malloc failing for the stat info
	 */
	directory.number_of_entries = 0;

	errno = ENOMEM;

	bfoverlay_test_malloc_attempts_before_fail = 0;

	result = bfoverlay_test_mount_fuse_readdir(
	          "/bfoverlay1",
	          &directory,
	          &bfoverlay_test_mount_fuse_filler,
	          &file_info );

	if( bfoverlay_test_malloc_attempts_before_fail != -1 )
	{
		bfoverlay_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "directory.number_of_entries",
		 directory.number_of_entries,
		 0 );
	}

	/* Test mount_fuse_readdir with malloc failing for the parent file entry
	 */
	for( test_number = 1;
	     test_number < 3;
	     test_number++ )
	{
		directory.number_of_entries = 0;

		bfoverlay_test_malloc_attempts_before_fail = test_number;

		result = bfoverlay_test_mount_fuse_readdir(
		          "/bfoverlay1",
		          &directory,
		          &bfoverlay_test_mount_fuse_filler,
		          &file_info );

		if( bfoverlay_test_malloc_attempts_before_fail != -1 )
		{
			bfoverlay_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -EIO );

			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "directory.number_of_entries",
			 directory.number_of_entries,
			 1 );
		}
	}
#endif /* defined( HAVE_BFOVERLAY_TEST_MEMORY ) */

	result = mount_fuse_releasedir(
	          "/bfoverlay1",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test mount_fuse_readdir with malloc failing for the sub file entry
	 */
	for( test_number = 1;
	     test_number < 3;
	     test_number++ )
	{
		directory.number_of_entries = 0;

		bfoverlay_test_malloc_attempts_before_fail = test_number;

		result = bfoverlay_test_mount_fuse_readdir(
		          "/",
		          &directory,
		          &bfoverlay_test_mount_fuse_filler,
		          &file_info );

		if( bfoverlay_test_malloc_attempts_before_fail != -1 )
		{
			bfoverlay_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -EIO );

			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "directory.number_of_entries",
			 directory.number_of_entries,
			 2 );
		}
	}

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#endif /* defined( HAVE_BFOVERLAY_TEST_MEMORY ) */

	/* Test error case where the root directory has more than 999 sub file entries
	 */
	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	for( handle_index = 0;
	     handle_index < 999;
	     handle_index++ )
	{
		result = mount_file_system_append_handle(
		          bfoverlaymount_mount_handle->file_system,
		          NULL,
		          NULL );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}

	directory.number_of_entries = 0;

	result = bfoverlay_test_mount_fuse_readdir(
	          "/",
	          &directory,
	          &bfoverlay_test_mount_fuse_filler,
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 2 );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Clean up
	 */
	bfoverlay_test_mount_fuse_close_mount_handle();

	return( 1 );

on_error:
	mount_fuse_releasedir(
	 "/",
	 &file_info );
	bfoverlay_test_mount_fuse_close_mount_handle();

	return( 0 );
}

/* Tests the mount_fuse_destroy function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_mount_fuse_destroy(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test without a mount handle
	 */
	mount_fuse_destroy(
	 NULL );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "bfoverlaymount_mount_handle",
	 bfoverlaymount_mount_handle );

	/* Initialize test
	 */
	result = bfoverlay_test_mount_fuse_open_mount_handle();

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with a mount handle
	 */
	mount_fuse_destroy(
	 NULL );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "bfoverlaymount_mount_handle",
	 bfoverlaymount_mount_handle );

	/* Test error case where a handle of the file system is not open
	 */
	result = bfoverlay_test_mount_fuse_open_mount_handle();

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bfoverlay_test_mount_fuse_append_closed_handle();

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	mount_fuse_destroy(
	 NULL );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "bfoverlaymount_mount_handle",
	 bfoverlaymount_mount_handle );

	/* Clean up, the handles were already freed
	 */
	result = mount_handle_free(
	          &bfoverlaymount_mount_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	bfoverlay_test_mount_fuse_close_mount_handle();

#if defined( BFOVERLAY_TEST_FUNCTION_HOOKS )
	/* Test mount_fuse_destroy with a mutex failing
	 */
	result = bfoverlay_test_mount_fuse_open_mount_handle();

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_io_trace_file(
	          bfoverlaymount_mount_handle,
	          _SYSTEM_STRING( "bfoverlay_test_mount_fuse_trace.log" ),
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	bfoverlay_test_pthread_mutex_destroy_attempts_before_fail = 0;

	mount_fuse_destroy(
	 NULL );

	bfoverlay_test_pthread_mutex_destroy_attempts_before_fail = -1;

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "bfoverlaymount_mount_handle",
	 bfoverlaymount_mount_handle );

	bfoverlay_test_mount_fuse_close_mount_handle();

	remove(
	 "bfoverlay_test_mount_fuse_trace.log" );

#endif /* defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	bfoverlay_test_mount_fuse_close_mount_handle();

	return( 0 );
}

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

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

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

	BFOVERLAY_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 bfoverlay_test_tools_mount_fuse_set_stat_info );

	BFOVERLAY_TEST_RUN(
	 "mount_fuse_filldir",
	 bfoverlay_test_tools_mount_fuse_filldir );

	BFOVERLAY_TEST_RUN(
	 "mount_fuse_getattr",
	 bfoverlay_test_tools_mount_fuse_getattr );

	BFOVERLAY_TEST_RUN(
	 "mount_fuse_open_and_release",
	 bfoverlay_test_tools_mount_fuse_open_and_release );

	BFOVERLAY_TEST_RUN(
	 "mount_fuse_opendir_and_releasedir",
	 bfoverlay_test_tools_mount_fuse_opendir_and_releasedir );

	BFOVERLAY_TEST_RUN(
	 "mount_fuse_read_write_and_truncate",
	 bfoverlay_test_tools_mount_fuse_read_write_and_truncate );

	BFOVERLAY_TEST_RUN(
	 "mount_fuse_readdir",
	 bfoverlay_test_tools_mount_fuse_readdir );

	BFOVERLAY_TEST_RUN(
	 "mount_fuse_destroy",
	 bfoverlay_test_tools_mount_fuse_destroy );

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

on_error:
	return( EXIT_FAILURE );

#endif
}
