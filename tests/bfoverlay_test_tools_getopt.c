/*
 * Tools getopt functions test program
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

#include "bfoverlay_test_macros.h"
#include "bfoverlay_test_unused.h"

#include "../bfoverlaytools/bfoverlaytools_getopt.h"

/* The test options used by the tests
 */
static const bfoverlaytools_option_t bfoverlay_test_tools_getopt_options[] =
{
	{ 'S', "suffix", "suffix of virtual file" },
	{ 'T', "file", "track IO traces in a separate file" },
	{ 'h', NULL, "shows this help" },
	{ 'v', NULL, "verbose output to stderr, while bfoverlaymount will remain running in the foreground" },
	{ 'V', NULL, "print version" },
	{ 'X', "extended_options_with_a_very_long_name_to_trigger_wrapping", "extended options to pass to sub system" },
	{ 0, "descriptor_file", "basic file overlay descriptor file" },
	{ 0, "mount_point", "the directory to serve as mount point" },
	{ 'z', NULL, NULL }
};

/* Tests the bfoverlaytools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 32 ];

	size_t options_string_length = 0;
	int compare_result           = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = bfoverlaytools_getopt_get_options_string(
	          bfoverlay_test_tools_getopt_options,
	          9,
	          options_string,
	          32 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	BFOVERLAY_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 9 );

	compare_result = system_string_compare(
	                  options_string,
	                  _SYSTEM_STRING( "S:T:hvVX:" ),
	                  9 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* Test without options
	 */
	result = bfoverlaytools_getopt_get_options_string(
	          bfoverlay_test_tools_getopt_options,
	          0,
	          options_string,
	          32 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = bfoverlaytools_getopt_get_options_string(
	          NULL,
	          9,
	          options_string,
	          32 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = bfoverlaytools_getopt_get_options_string(
	          bfoverlay_test_tools_getopt_options,
	          9,
	          NULL,
	          32 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = bfoverlaytools_getopt_get_options_string(
	          bfoverlay_test_tools_getopt_options,
	          9,
	          options_string,
	          0 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = bfoverlaytools_getopt_get_options_string(
	          bfoverlay_test_tools_getopt_options,
	          9,
	          options_string,
	          1 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = bfoverlaytools_getopt_get_options_string(
	          bfoverlay_test_tools_getopt_options,
	          9,
	          options_string,
	          9 );

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the bfoverlaytools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t iterator     = 0;
	size_t read_count   = 0;
	int number_of_lines = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	bfoverlaytools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	bfoverlaytools_getopt_wrapped_fprint(
	 stdout,
	 0,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	bfoverlaytools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 -1,
	 "",
	 "The quick brown fox",
	 19 );

	bfoverlaytools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 20,
	 "",
	 "The quick brown fox",
	 19 );

	bfoverlaytools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	bfoverlaytools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping text without indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "bfoverlay_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	bfoverlaytools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "bfoverlay_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	BFOVERLAY_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	buffer[ read_count ] = 0;

	search_result = narrow_string_search_string(
	                 buffer,
	                 "The quick brown",
	                 15 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	BFOVERLAY_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_lines",
	 number_of_lines,
	 2 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrapping text with indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "bfoverlay_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	bfoverlaytools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "bfoverlay_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	BFOVERLAY_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "bfoverlay_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "bfoverlay_test_tools_getopt.log" );

	return( 0 );
}

/* Tests the bfoverlaytools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int bfoverlay_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 1024 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	bfoverlaytools_getopt_usage_fprint(
	 NULL,
	 "bfoverlaymount",
	 "Test description",
	 bfoverlay_test_tools_getopt_options,
	 9 );

	bfoverlaytools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 bfoverlay_test_tools_getopt_options,
	 9 );

	bfoverlaytools_getopt_usage_fprint(
	 stdout,
	 "bfoverlaymount",
	 "Test description",
	 NULL,
	 9 );

	/* Test printing the usage information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "bfoverlay_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	bfoverlaytools_getopt_usage_fprint(
	 file_stream,
	 "bfoverlaymount",
	 "Use bfoverlaymount to mount basic file overlays.",
	 bfoverlay_test_tools_getopt_options,
	 9 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "bfoverlay_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	BFOVERLAY_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	buffer[ read_count ] = 0;

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage:",
	                 6 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "suffix",
	                 6 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "descriptor_file",
	                 15 );

	BFOVERLAY_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	BFOVERLAY_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "bfoverlay_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "bfoverlay_test_tools_getopt.log" );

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
	 "bfoverlaytools_getopt_get_options_string",
	 bfoverlay_test_tools_getopt_get_options_string );

	BFOVERLAY_TEST_RUN(
	 "bfoverlaytools_getopt_wrapped_fprint",
	 bfoverlay_test_tools_getopt_wrapped_fprint );

	BFOVERLAY_TEST_RUN(
	 "bfoverlaytools_getopt_usage_fprint",
	 bfoverlay_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
