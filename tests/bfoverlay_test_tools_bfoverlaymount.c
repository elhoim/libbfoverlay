/*
 * Tools bfoverlaymount test program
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

/* The main function of bfoverlaymount is renamed when this program is built
 */
#undef main
#undef wmain

#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "bfoverlay_test_function_hooks.h"
#include "bfoverlay_test_libbfoverlay.h"
#include "bfoverlay_test_libcerror.h"
#include "bfoverlay_test_macros.h"
#include "bfoverlay_test_memory.h"
#include "bfoverlay_test_unused.h"

#include "../bfoverlaytools/bfoverlaytools_getopt.h"
#include "../bfoverlaytools/bfoverlaytools_signal.h"
#include "../bfoverlaytools/mount_file_system.h"
#include "../bfoverlaytools/mount_fuse.h"
#include "../bfoverlaytools/mount_handle.h"

#include "../libbfoverlay/libbfoverlay_handle.h"

#if defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 )

#if !defined( __USE_GNU )
#define __USE_GNU
#define BFOVERLAY_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( BFOVERLAY_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef BFOVERLAY_TEST_DEFINITION_GNU
#endif

#endif /* defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 ) */

extern mount_handle_t *bfoverlaymount_mount_handle;
extern int bfoverlaymount_abort;

void bfoverlaymount_signal_handler(
      bfoverlaytools_signal_t signal );

int bfoverlaymount_main(
     int argc,
     system_character_t * const argv[] );

static const char *bfoverlay_test_bfoverlaymount_descriptor =
 "# basic file overlay descriptor file\n"
 "layer: offset=0 size=8192\n"
 "layer: offset=4096 size=4096 file=\"bfoverlay_test_bfoverlaymount_data.raw\" file_offset=0\n";

/* Helper to write a temporary file
 * Returns 1 if successful or 0 on error
 */
static int bfoverlay_test_tools_bfoverlaymount_write_temp_file(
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

#if defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 )

/* The number of calls of the FUSE functions and the values they return
 */
static int bfoverlay_test_fuse_mount_number_of_calls            = 0;
static int bfoverlay_test_fuse_mount_result                     = 0;
static int bfoverlay_test_fuse_daemonize_number_of_calls        = 0;
static int bfoverlay_test_fuse_daemonize_result                 = 0;
static int bfoverlay_test_fuse_loop_number_of_calls             = 0;
static int bfoverlay_test_fuse_loop_result                      = 0;
static int bfoverlay_test_fuse_unmount_number_of_calls          = 0;
static int bfoverlay_test_fuse_opt_add_arg_attempts_before_fail = -1;

/* Value to indicate that the mount handle was closed
 */
static int bfoverlay_test_fuse_mount_handle_is_closed           = 0;

static int (*bfoverlay_test_real_fuse_opt_add_arg)( struct fuse_args *, const char * ) = NULL;
static void (*bfoverlay_test_real_fuse_opt_free_args)( struct fuse_args * )            = NULL;

/* Custom fuse_mount that only accepts the mount point of the tests and does not mount
 * Returns 0 if successful or -1 on error
 */
int fuse_mount(
     struct fuse *fuse_handle,
     const char *mount_point )
{
	bfoverlay_test_fuse_mount_number_of_calls++;

	if( ( fuse_handle == NULL )
	 || ( narrow_string_compare(
	       mount_point,
	       "mount_point",
	       12 ) != 0 ) )
	{
		return( -1 );
	}
	return( bfoverlay_test_fuse_mount_result );
}

/* Custom fuse_daemonize that does not create a process
 * Returns 0 if successful or -1 on error
 */
int fuse_daemonize(
     int foreground )
{
	bfoverlay_test_fuse_daemonize_number_of_calls++;

	if( foreground != 0 )
	{
		return( -1 );
	}
	return( bfoverlay_test_fuse_daemonize_result );
}

/* Custom fuse_loop that returns immediately
 * Returns 0 if successful or -1 on error
 */
int fuse_loop(
     struct fuse *fuse_handle )
{
	bfoverlay_test_fuse_loop_number_of_calls++;

	if( fuse_handle == NULL )
	{
		return( -1 );
	}
	return( bfoverlay_test_fuse_loop_result );
}

/* Custom fuse_unmount for a handle that is not mounted
 */
void fuse_unmount(
      struct fuse *fuse_handle BFOVERLAY_TEST_ATTRIBUTE_UNUSED )
{
	BFOVERLAY_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	bfoverlay_test_fuse_unmount_number_of_calls++;
}

/* Custom fuse_opt_add_arg for testing function error cases
 * Returns 0 if successful or -1 on error
 */
int fuse_opt_add_arg(
     struct fuse_args *arguments,
     const char *argument )
{
	if( bfoverlay_test_real_fuse_opt_add_arg == NULL )
	{
		bfoverlay_test_real_fuse_opt_add_arg = dlsym(
		                                        RTLD_NEXT,
		                                        "fuse_opt_add_arg" );

		if( bfoverlay_test_real_fuse_opt_add_arg == NULL )
		{
			return( -1 );
		}
	}
	if( bfoverlay_test_fuse_opt_add_arg_attempts_before_fail == 0 )
	{
		bfoverlay_test_fuse_opt_add_arg_attempts_before_fail = -1;

		return( -1 );
	}
	else if( bfoverlay_test_fuse_opt_add_arg_attempts_before_fail > 0 )
	{
		bfoverlay_test_fuse_opt_add_arg_attempts_before_fail--;
	}
	return( bfoverlay_test_real_fuse_opt_add_arg(
	         arguments,
	         argument ) );
}

/* Custom fuse_opt_free_args that closes the mount handle
 * bfoverlaymount frees the mount handle without closing it when it was not mounted
 */
void fuse_opt_free_args(
      struct fuse_args *arguments )
{
	if( bfoverlay_test_real_fuse_opt_free_args == NULL )
	{
		bfoverlay_test_real_fuse_opt_free_args = dlsym(
		                                          RTLD_NEXT,
		                                          "fuse_opt_free_args" );
	}
	if( bfoverlay_test_real_fuse_opt_free_args != NULL )
	{
		bfoverlay_test_real_fuse_opt_free_args(
		 arguments );
	}
	if( ( bfoverlaymount_mount_handle != NULL )
	 && ( bfoverlay_test_fuse_mount_handle_is_closed == 0 ) )
	{
		mount_handle_close(
		 bfoverlaymount_mount_handle,
		 NULL );

		bfoverlay_test_fuse_mount_handle_is_closed = 1;
	}
}

/* Resets the number of calls and the return values of the FUSE functions
 */
static void bfoverlay_test_fuse_reset(
             void )
{
	bfoverlay_test_fuse_mount_number_of_calls            = 0;
	bfoverlay_test_fuse_mount_result                     = 0;
	bfoverlay_test_fuse_daemonize_number_of_calls        = 0;
	bfoverlay_test_fuse_daemonize_result                 = 0;
	bfoverlay_test_fuse_loop_number_of_calls             = 0;
	bfoverlay_test_fuse_loop_result                      = 0;
	bfoverlay_test_fuse_unmount_number_of_calls          = 0;
	bfoverlay_test_fuse_mount_handle_is_closed           = 0;
	bfoverlay_test_fuse_opt_add_arg_attempts_before_fail = -1;
}

#endif /* defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 ) */

/* Creates the test files
 * Returns 1 if successful or 0 on error
 */
static int bfoverlay_test_bfoverlaymount_create_files(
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
	if( bfoverlay_test_tools_bfoverlaymount_write_temp_file(
	     "bfoverlay_test_bfoverlaymount_data.raw",
	     data,
	     sizeof( data ) ) != 1 )
	{
		return( 0 );
	}
	return( bfoverlay_test_tools_bfoverlaymount_write_temp_file(
	         "bfoverlay_test_bfoverlaymount_desc.txt",
	         (const uint8_t *) bfoverlay_test_bfoverlaymount_descriptor,
	         narrow_string_length(
	          bfoverlay_test_bfoverlaymount_descriptor ) ) );
}

/* Removes the test files
 */
static void bfoverlay_test_bfoverlaymount_remove_files(
             void )
{
	remove(
	 "bfoverlay_test_bfoverlaymount_data.raw" );
	remove(
	 "bfoverlay_test_bfoverlaymount_desc.txt" );
	remove(
	 "bfoverlay_test_bfoverlaymount_trace.log" );
}

/* Runs the main function of bfoverlaymount with the arguments in a NULL terminated array
 * Returns the exit status
 */
static int bfoverlay_test_bfoverlaymount_run(
            system_character_t * const arguments[] )
{
	int number_of_arguments = 0;

	while( arguments[ number_of_arguments ] != NULL )
	{
		number_of_arguments++;
	}
	/* Restart the option parser
	 */
	optind = 1;

	return( bfoverlaymount_main(
	         number_of_arguments,
	         arguments ) );
}

/* Tests the options and arguments of bfoverlaymount
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_bfoverlaymount_options(
     void )
{
	system_character_t *help_arguments[] = {
		_SYSTEM_STRING( "bfoverlaymount" ),
		_SYSTEM_STRING( "-h" ),
		NULL };

	system_character_t *version_arguments[] = {
		_SYSTEM_STRING( "bfoverlaymount" ),
		_SYSTEM_STRING( "-V" ),
		NULL };

	system_character_t *invalid_option_arguments[] = {
		_SYSTEM_STRING( "bfoverlaymount" ),
		_SYSTEM_STRING( "-Z" ),
		NULL };

	system_character_t *no_arguments[] = {
		_SYSTEM_STRING( "bfoverlaymount" ),
		NULL };

	system_character_t *no_mount_point_arguments[] = {
		_SYSTEM_STRING( "bfoverlaymount" ),
		_SYSTEM_STRING( "bfoverlay_test_bfoverlaymount_desc.txt" ),
		NULL };

	system_character_t *missing_descriptor_arguments[] = {
		_SYSTEM_STRING( "bfoverlaymount" ),
		_SYSTEM_STRING( "-v" ),
		_SYSTEM_STRING( "-S" ),
		_SYSTEM_STRING( ".raw" ),
		_SYSTEM_STRING( "bfoverlay_test_nonexistent.txt" ),
		_SYSTEM_STRING( "mount_point" ),
		NULL };

	system_character_t *invalid_trace_file_arguments[] = {
		_SYSTEM_STRING( "bfoverlaymount" ),
		_SYSTEM_STRING( "-T" ),
		_SYSTEM_STRING( "bfoverlay_test_nonexistent/trace.log" ),
		_SYSTEM_STRING( "bfoverlay_test_bfoverlaymount_desc.txt" ),
		_SYSTEM_STRING( "mount_point" ),
		NULL };

	int result = 0;

	/* Test options that only print information
	 */
	result = bfoverlay_test_bfoverlaymount_run(
	          help_arguments );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = bfoverlay_test_bfoverlaymount_run(
	          version_arguments );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	/* Test missing and invalid arguments
	 */
	result = bfoverlay_test_bfoverlaymount_run(
	          invalid_option_arguments );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = bfoverlay_test_bfoverlaymount_run(
	          no_arguments );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = bfoverlay_test_bfoverlaymount_run(
	          no_mount_point_arguments );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	/* Test files that cannot be opened, the mount handle is freed
	 */
	result = bfoverlay_test_bfoverlaymount_create_files();

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bfoverlay_test_bfoverlaymount_run(
	          missing_descriptor_arguments );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "bfoverlaymount_mount_handle",
	 bfoverlaymount_mount_handle );

	result = bfoverlay_test_bfoverlaymount_run(
	          invalid_trace_file_arguments );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "bfoverlaymount_mount_handle",
	 bfoverlaymount_mount_handle );

#if defined( BFOVERLAY_TEST_FUNCTION_HOOKS )
	/* Test bfoverlaymount_main with setvbuf failing
	 */
	bfoverlay_test_setvbuf_attempts_before_fail = 0;

	result = bfoverlay_test_bfoverlaymount_run(
	          help_arguments );

	if( bfoverlay_test_setvbuf_attempts_before_fail != -1 )
	{
		bfoverlay_test_setvbuf_attempts_before_fail = -1;
	}
	else
	{
		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );
	}
#endif /* defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) */

	/* Clean up
	 */
	bfoverlay_test_bfoverlaymount_remove_files();

	return( 1 );

on_error:
	if( bfoverlaymount_mount_handle != NULL )
	{
		mount_handle_free(
		 &bfoverlaymount_mount_handle,
		 NULL );
	}
	bfoverlay_test_bfoverlaymount_remove_files();

	return( 0 );
}

#if defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 )

/* Tests mounting with bfoverlaymount, without using the FUSE device
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_bfoverlaymount_mount(
     void )
{
	system_character_t *arguments[] = {
		_SYSTEM_STRING( "bfoverlaymount" ),
		_SYSTEM_STRING( "bfoverlay_test_bfoverlaymount_desc.txt" ),
		_SYSTEM_STRING( "mount_point" ),
		NULL };

	system_character_t *options_arguments[] = {
		_SYSTEM_STRING( "bfoverlaymount" ),
		_SYSTEM_STRING( "-v" ),
		_SYSTEM_STRING( "-T" ),
		_SYSTEM_STRING( "bfoverlay_test_bfoverlaymount_trace.log" ),
		_SYSTEM_STRING( "-X" ),
		_SYSTEM_STRING( "fsname=test" ),
		_SYSTEM_STRING( "bfoverlay_test_bfoverlaymount_desc.txt" ),
		_SYSTEM_STRING( "mount_point" ),
		NULL };

	system_character_t *invalid_options_arguments[] = {
		_SYSTEM_STRING( "bfoverlaymount" ),
		_SYSTEM_STRING( "-X" ),
		_SYSTEM_STRING( "bfoverlay_test_invalid" ),
		_SYSTEM_STRING( "bfoverlay_test_bfoverlaymount_desc.txt" ),
		_SYSTEM_STRING( "mount_point" ),
		NULL };

	system_character_t *suffix_arguments[] = {
		_SYSTEM_STRING( "bfoverlaymount" ),
		_SYSTEM_STRING( "-S" ),
		_SYSTEM_STRING( ".raw" ),
		_SYSTEM_STRING( "bfoverlay_test_bfoverlaymount_desc.txt" ),
		_SYSTEM_STRING( "mount_point" ),
		NULL };

	int result      = 0;
	int test_number = 0;

	result = bfoverlay_test_bfoverlaymount_create_files();

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	bfoverlay_test_fuse_reset();

	/* Test mounting in the background, the mount handle is freed by mount_fuse_destroy, which is only
	 * called for file systems that were mounted
	 */
	result = bfoverlay_test_bfoverlaymount_run(
	          arguments );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_mount_number_of_calls",
	 bfoverlay_test_fuse_mount_number_of_calls,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_daemonize_number_of_calls",
	 bfoverlay_test_fuse_daemonize_number_of_calls,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_loop_number_of_calls",
	 bfoverlay_test_fuse_loop_number_of_calls,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_unmount_number_of_calls",
	 bfoverlay_test_fuse_unmount_number_of_calls,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "bfoverlaymount_mount_handle",
	 bfoverlaymount_mount_handle );

	result = mount_handle_free(
	          &bfoverlaymount_mount_handle,
	          NULL );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test mounting in the foreground with extended options
	 */
	bfoverlay_test_fuse_reset();

	result = bfoverlay_test_bfoverlaymount_run(
	          options_arguments );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_mount_number_of_calls",
	 bfoverlay_test_fuse_mount_number_of_calls,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_daemonize_number_of_calls",
	 bfoverlay_test_fuse_daemonize_number_of_calls,
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_loop_number_of_calls",
	 bfoverlay_test_fuse_loop_number_of_calls,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_unmount_number_of_calls",
	 bfoverlay_test_fuse_unmount_number_of_calls,
	 1 );

	result = mount_handle_free(
	          &bfoverlaymount_mount_handle,
	          NULL );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test an extended option that does not exist
	 */
	bfoverlay_test_fuse_reset();

	result = bfoverlay_test_bfoverlaymount_run(
	          invalid_options_arguments );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_mount_number_of_calls",
	 bfoverlay_test_fuse_mount_number_of_calls,
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_daemonize_number_of_calls",
	 bfoverlay_test_fuse_daemonize_number_of_calls,
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_loop_number_of_calls",
	 bfoverlay_test_fuse_loop_number_of_calls,
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_unmount_number_of_calls",
	 bfoverlay_test_fuse_unmount_number_of_calls,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "bfoverlaymount_mount_handle",
	 bfoverlaymount_mount_handle );

	/* Test error cases where the FUSE functions fail
	 */
	bfoverlay_test_fuse_reset();

	bfoverlay_test_fuse_mount_result = -1;

	result = bfoverlay_test_bfoverlaymount_run(
	          arguments );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_mount_number_of_calls",
	 bfoverlay_test_fuse_mount_number_of_calls,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_daemonize_number_of_calls",
	 bfoverlay_test_fuse_daemonize_number_of_calls,
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_loop_number_of_calls",
	 bfoverlay_test_fuse_loop_number_of_calls,
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_unmount_number_of_calls",
	 bfoverlay_test_fuse_unmount_number_of_calls,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "bfoverlaymount_mount_handle",
	 bfoverlaymount_mount_handle );

	bfoverlay_test_fuse_reset();

	bfoverlay_test_fuse_daemonize_result = -1;

	result = bfoverlay_test_bfoverlaymount_run(
	          arguments );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_mount_number_of_calls",
	 bfoverlay_test_fuse_mount_number_of_calls,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_daemonize_number_of_calls",
	 bfoverlay_test_fuse_daemonize_number_of_calls,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_loop_number_of_calls",
	 bfoverlay_test_fuse_loop_number_of_calls,
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_unmount_number_of_calls",
	 bfoverlay_test_fuse_unmount_number_of_calls,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "bfoverlaymount_mount_handle",
	 bfoverlaymount_mount_handle );

	bfoverlay_test_fuse_reset();

	bfoverlay_test_fuse_loop_result = -1;

	result = bfoverlay_test_bfoverlaymount_run(
	          arguments );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_mount_number_of_calls",
	 bfoverlay_test_fuse_mount_number_of_calls,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_daemonize_number_of_calls",
	 bfoverlay_test_fuse_daemonize_number_of_calls,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_loop_number_of_calls",
	 bfoverlay_test_fuse_loop_number_of_calls,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlay_test_fuse_unmount_number_of_calls",
	 bfoverlay_test_fuse_unmount_number_of_calls,
	 0 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "bfoverlaymount_mount_handle",
	 bfoverlaymount_mount_handle );

	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		bfoverlay_test_fuse_reset();

		bfoverlay_test_fuse_opt_add_arg_attempts_before_fail = test_number;

		result = bfoverlay_test_bfoverlaymount_run(
		          options_arguments );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "bfoverlay_test_fuse_mount_number_of_calls",
		 bfoverlay_test_fuse_mount_number_of_calls,
		 0 );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "bfoverlay_test_fuse_daemonize_number_of_calls",
		 bfoverlay_test_fuse_daemonize_number_of_calls,
		 0 );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "bfoverlay_test_fuse_loop_number_of_calls",
		 bfoverlay_test_fuse_loop_number_of_calls,
		 0 );

		BFOVERLAY_TEST_ASSERT_EQUAL_INT(
		 "bfoverlay_test_fuse_unmount_number_of_calls",
		 bfoverlay_test_fuse_unmount_number_of_calls,
		 0 );

		BFOVERLAY_TEST_ASSERT_IS_NULL(
		 "bfoverlaymount_mount_handle",
		 bfoverlaymount_mount_handle );
	}

#if defined( HAVE_BFOVERLAY_TEST_MEMORY )
	/* Test bfoverlaymount_main with malloc failing, the exit status must match if the file system was mounted
	 * Note that not all memory functions are fatal, such as those of the locale functions
	 */
	for( test_number = 0;
	     test_number < 256;
	     test_number++ )
	{
		bfoverlay_test_fuse_reset();

		bfoverlay_test_malloc_attempts_before_fail = test_number;

		result = bfoverlay_test_bfoverlaymount_run(
		          suffix_arguments );

		bfoverlay_test_malloc_attempts_before_fail = -1;

		if( bfoverlay_test_fuse_loop_number_of_calls == 1 )
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 EXIT_SUCCESS );

			result = mount_handle_free(
			          &bfoverlaymount_mount_handle,
			          NULL );

			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		else
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 EXIT_FAILURE );

			BFOVERLAY_TEST_ASSERT_IS_NULL(
			 "bfoverlaymount_mount_handle",
			 bfoverlaymount_mount_handle );
		}
	}

	/* Test bfoverlaymount_main with memset failing, the exit status must match if the file system was mounted
	 * Note that not all memory functions are fatal, such as those of the locale functions
	 */
	for( test_number = 0;
	     test_number < 128;
	     test_number++ )
	{
		bfoverlay_test_fuse_reset();

		bfoverlay_test_memset_attempts_before_fail = test_number;

		result = bfoverlay_test_bfoverlaymount_run(
		          suffix_arguments );

		bfoverlay_test_memset_attempts_before_fail = -1;

		if( bfoverlay_test_fuse_loop_number_of_calls == 1 )
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 EXIT_SUCCESS );

			result = mount_handle_free(
			          &bfoverlaymount_mount_handle,
			          NULL );

			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		else
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 EXIT_FAILURE );

			BFOVERLAY_TEST_ASSERT_IS_NULL(
			 "bfoverlaymount_mount_handle",
			 bfoverlaymount_mount_handle );
		}
	}

	/* Test bfoverlaymount_main with memcpy failing, the exit status must match if the file system was mounted
	 * Note that not all memory functions are fatal, such as those of the locale functions
	 */
	for( test_number = 0;
	     test_number < 128;
	     test_number++ )
	{
		bfoverlay_test_fuse_reset();

		bfoverlay_test_memcpy_attempts_before_fail = test_number;

		result = bfoverlay_test_bfoverlaymount_run(
		          suffix_arguments );

		bfoverlay_test_memcpy_attempts_before_fail = -1;

		if( bfoverlay_test_fuse_loop_number_of_calls == 1 )
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 EXIT_SUCCESS );

			result = mount_handle_free(
			          &bfoverlaymount_mount_handle,
			          NULL );

			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		else
		{
			BFOVERLAY_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 EXIT_FAILURE );

			BFOVERLAY_TEST_ASSERT_IS_NULL(
			 "bfoverlaymount_mount_handle",
			 bfoverlaymount_mount_handle );
		}
	}
#endif /* defined( HAVE_BFOVERLAY_TEST_MEMORY ) */

	/* Clean up
	 */
	bfoverlay_test_bfoverlaymount_remove_files();

	return( 1 );

on_error:
	if( bfoverlaymount_mount_handle != NULL )
	{
		mount_handle_free(
		 &bfoverlaymount_mount_handle,
		 NULL );
	}
	bfoverlay_test_bfoverlaymount_remove_files();

	return( 0 );
}

#endif /* defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 ) */

/* Tests the bfoverlaymount_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_bfoverlaymount_signal_handler(
     void )
{
	libbfoverlay_handle_t *bfoverlay_handle = NULL;
	libcerror_error_t *error                = NULL;
	int result                              = 0;

	/* Test without a mount handle, this also closes stdin
	 */
	bfoverlaymount_abort = 0;

	bfoverlaymount_signal_handler(
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlaymount_abort",
	 bfoverlaymount_abort,
	 1 );

#if !defined( WINAPI )
	/* Test with a mount handle while stdin is already closed
	 */
	bfoverlaymount_abort = 0;

	result = mount_handle_initialize(
	          &bfoverlaymount_mount_handle,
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
	          bfoverlaymount_mount_handle->file_system,
	          bfoverlay_handle,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	bfoverlaymount_signal_handler(
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlaymount_abort",
	 bfoverlaymount_abort,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "handle_abort",
	 ( (libbfoverlay_internal_handle_t *) bfoverlay_handle )->abort,
	 1 );

	/* Test with a missing handle, which cannot be signaled
	 */
	bfoverlaymount_abort = 0;

	result = mount_file_system_append_handle(
	          bfoverlaymount_mount_handle->file_system,
	          NULL,
	          &error );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	bfoverlaymount_signal_handler(
	 0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "bfoverlaymount_abort",
	 bfoverlaymount_abort,
	 1 );

	/* Clean up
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

#endif /* !defined( WINAPI ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( bfoverlay_handle != NULL )
	{
		libbfoverlay_handle_free(
		 &bfoverlay_handle,
		 NULL );
	}
	if( bfoverlaymount_mount_handle != NULL )
	{
		mount_handle_free(
		 &bfoverlaymount_mount_handle,
		 NULL );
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
	 "bfoverlaymount_options",
	 bfoverlay_test_tools_bfoverlaymount_options );

#if defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 )

	BFOVERLAY_TEST_RUN(
	 "bfoverlaymount_mount",
	 bfoverlay_test_tools_bfoverlaymount_mount );

#endif /* defined( BFOVERLAY_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 ) */

	/* This must be the last test since it closes stdin
	 */
	BFOVERLAY_TEST_RUN(
	 "bfoverlaymount_signal_handler",
	 bfoverlay_test_tools_bfoverlaymount_signal_handler );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
