/*
 * LZVN (un)compression testing program
 *
 * Copyright (C) 2019-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fmos_test_libcerror.h"
#include "fmos_test_libcnotify.h"
#include "fmos_test_macros.h"
#include "fmos_test_memory.h"
#include "fmos_test_unused.h"

#include "../libfmos/libfmos_lzvn.h"

/* Define to make fmos_test_lzvn generate verbose output
#define FMOS_TEST_LZVN_VERBOSE
 */

uint8_t fmos_test_lzvn_compressed_data[ 29 ] = {
	0xe0, 0x03, 0x4d, 0x79, 0x20, 0x63, 0x6f, 0x6d, 0x70, 0x72, 0x65, 0x73, 0x73, 0x65, 0x64, 0x20,
	0x66, 0x69, 0x6c, 0x65, 0x0a, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

uint8_t fmos_test_lzvn_uncompressed_data[ 19 ] = {
	0x4d, 0x79, 0x20, 0x63, 0x6f, 0x6d, 0x70, 0x72, 0x65, 0x73, 0x73, 0x65, 0x64, 0x20, 0x66, 0x69,
	0x6c, 0x65, 0x0a };

/* LZVN compressed stream covering small literal, NOPs, small/previous/medium/large distance,
 * small/large match, and end-of-stream opcodes
 */
uint8_t fmos_test_lzvn_opcodes_compressed_data[ 24 ] = {
	0xe4, 0x41, 0x42, 0x43, 0x44, 0x0e, 0x16, 0x40, 0x04, 0x45, 0x46, 0x46, 0xa8, 0x15, 0x00, 0x47,
	0x47, 0x03, 0x00, 0x48, 0xf4, 0xf0, 0x01, 0x06 };

uint8_t fmos_test_lzvn_opcodes_uncompressed_data[ 42 ] = {
	0x41, 0x42, 0x43, 0x44, 0x45, 0x42, 0x43, 0x44, 0x46, 0x42, 0x43, 0x44, 0x47, 0x46, 0x42, 0x43,
	0x44, 0x48, 0x43, 0x44, 0x48, 0x43, 0x44, 0x48, 0x43, 0x44, 0x48, 0x43, 0x44, 0x48, 0x43, 0x44,
	0x48, 0x43, 0x44, 0x48, 0x43, 0x44, 0x48, 0x43, 0x44, 0x48 };

/* Tests the libfmos_lzvn_decompress function
 * Returns 1 if successful or 0 if not
 */
int fmos_test_lzvn_decompress(
     void )
{
	uint8_t uncompressed_data[ 64 ];

	uint8_t distance_large_short_data[ 2 ]    = { 0x07, 0x01 };
	uint8_t distance_medium_short_data[ 2 ]   = { 0xa0, 0x01 };
	uint8_t distance_small_short_data[ 1 ]    = { 0x00 };
	uint8_t literal_large_short_data[ 1 ]     = { 0xe0 };
	uint8_t match_large_short_data[ 1 ]       = { 0xf0 };
	uint8_t invalid_opcode_data[ 1 ]          = { 0x70 };
	uint8_t literal_oob_compressed_data1[ 3 ] = { 0xe4, 0x41, 0x42 };
	uint8_t literal_oob_compressed_data2[ 4 ] = { 0xe1, 0x41, 0xe2, 0x42 };
	uint8_t literal_oob_uncomp_data1[ 5 ]     = { 0xe4, 0x41, 0x42, 0x43, 0x44 };
	uint8_t literal_oob_uncomp_data2[ 6 ]     = { 0xe2, 0x41, 0x42, 0xe2, 0x43, 0x44 };
	uint8_t match_distance_oob_data[ 5 ]      = { 0xe2, 0x41, 0x42, 0x00, 0x05 };
	uint8_t match_size_oob_data[ 4 ]          = { 0xe1, 0x41, 0x00, 0x01 };

	libcerror_error_t *error                  = NULL;
	size_t uncompressed_data_size             = 19;
	int result                                = 0;

#if defined( HAVE_FMOS_TEST_MEMORY )
	int number_of_memcpy_fail_tests           = 1;
	int test_number                           = 0;
#endif

	/* Test regular cases - exact output buffer size
	 */
	result = libfmos_lzvn_decompress(
	          fmos_test_lzvn_compressed_data,
	          29,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 19 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          fmos_test_lzvn_uncompressed_data,
	          19 );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test regular cases - larger output buffer reaching end-of-stream opcode
	 */
	uncompressed_data_size = 64;

	result = libfmos_lzvn_decompress(
	          fmos_test_lzvn_compressed_data,
	          29,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 19 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          fmos_test_lzvn_uncompressed_data,
	          19 );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test regular cases - all opcode types
	 */
	uncompressed_data_size = 64;

	result = libfmos_lzvn_decompress(
	          fmos_test_lzvn_opcodes_compressed_data,
	          24,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 42 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          fmos_test_lzvn_opcodes_uncompressed_data,
	          42 );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test regular cases - stream ending without end-of-stream opcode
	 */
	uncompressed_data_size = 64;

	result = libfmos_lzvn_decompress(
	          fmos_test_lzvn_opcodes_compressed_data,
	          5,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 4 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases - empty compressed data
	 */
	uncompressed_data_size = 64;

	result = libfmos_lzvn_decompress(
	          fmos_test_lzvn_compressed_data,
	          0,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 0 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases - zero uncompressed data size
	 */
	uncompressed_data_size = 0;

	result = libfmos_lzvn_decompress(
	          fmos_test_lzvn_compressed_data,
	          29,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 0 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	uncompressed_data_size = 64;

	result = libfmos_lzvn_decompress(
	          NULL,
	          29,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfmos_lzvn_decompress(
	          fmos_test_lzvn_compressed_data,
	          (size_t) SSIZE_MAX + 1,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfmos_lzvn_decompress(
	          fmos_test_lzvn_compressed_data,
	          29,
	          NULL,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfmos_lzvn_decompress(
	          fmos_test_lzvn_compressed_data,
	          29,
	          uncompressed_data,
	          NULL,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	uncompressed_data_size = (size_t) SSIZE_MAX + 1;

	result = libfmos_lzvn_decompress(
	          fmos_test_lzvn_compressed_data,
	          29,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases - truncated opcodes
	 */
	uncompressed_data_size = 64;

	result = libfmos_lzvn_decompress(
	          distance_large_short_data,
	          2,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfmos_lzvn_decompress(
	          distance_medium_short_data,
	          2,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfmos_lzvn_decompress(
	          distance_small_short_data,
	          1,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfmos_lzvn_decompress(
	          literal_large_short_data,
	          1,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfmos_lzvn_decompress(
	          match_large_short_data,
	          1,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases - invalid opcode
	 */
	result = libfmos_lzvn_decompress(
	          invalid_opcode_data,
	          1,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases - literal size out of bounds
	 */
	uncompressed_data_size = 64;

	result = libfmos_lzvn_decompress(
	          literal_oob_compressed_data1,
	          3,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfmos_lzvn_decompress(
	          literal_oob_compressed_data2,
	          4,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	uncompressed_data_size = 2;

	result = libfmos_lzvn_decompress(
	          literal_oob_uncomp_data1,
	          5,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	uncompressed_data_size = 3;

	result = libfmos_lzvn_decompress(
	          literal_oob_uncomp_data2,
	          6,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases - match distance and size out of bounds
	 */
	uncompressed_data_size = 64;

	result = libfmos_lzvn_decompress(
	          match_distance_oob_data,
	          5,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	uncompressed_data_size = 2;

	result = libfmos_lzvn_decompress(
	          match_size_oob_data,
	          4,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	uncompressed_data_size = 3;

	result = libfmos_lzvn_decompress(
	          match_size_oob_data,
	          4,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FMOS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libfmos_lzvn_decompress with memcpy failing
		 */
		uncompressed_data_size = 64;

		fmos_test_memcpy_attempts_before_fail = test_number;

		result = libfmos_lzvn_decompress(
		          fmos_test_lzvn_compressed_data,
		          29,
		          uncompressed_data,
		          &uncompressed_data_size,
		          &error );

		if( fmos_test_memcpy_attempts_before_fail != -1 )
		{
			fmos_test_memcpy_attempts_before_fail = -1;
		}
		else
		{
			FMOS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FMOS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FMOS_TEST_MEMORY ) */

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
     int argc FMOS_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FMOS_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FMOS_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FMOS_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FMOS_TEST_UNREFERENCED_PARAMETER( argc )
	FMOS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( HAVE_DEBUG_OUTPUT ) && defined( FMOS_TEST_LZVN_VERBOSE )
	libcnotify_verbose_set(
	 1 );
	libcnotify_stream_set(
	 stderr,
	 NULL );
#endif

	FMOS_TEST_RUN(
	 "libfmos_lzvn_decompress",
	 fmos_test_lzvn_decompress );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

