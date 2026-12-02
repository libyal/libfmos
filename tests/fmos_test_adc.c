/*
 * ADC (un)compression testing program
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

#include "../libfmos/libfmos_adc.h"

/* Define to make fmos_test_adc generate verbose output
#define FMOS_TEST_ADC_VERBOSE
 */

uint8_t fmos_test_adc_compressed_data[ 10 ] = {
	0x83, 0xfe, 0xed, 0xfa, 0xce, 0x00, 0x00, 0x40, 0x00, 0x06 };

uint8_t fmos_test_adc_uncompressed_data[ 11 ] = {
	0xfe, 0xed, 0xfa, 0xce, 0xce, 0xce, 0xce, 0xfe, 0xed, 0xfa, 0xce };

uint8_t fmos_test_adc_literal_compressed_data[ 4 ] = {
	0x81, 0x45, 0x56, 0x00 };

uint8_t fmos_test_adc_literal_expected[ 2 ] = {
	0x45, 0x56 };

uint8_t fmos_test_adc_literal_size_compressed_data[ 2 ] = {
	0x82, 0x00 };

uint8_t fmos_test_adc_2byte_match_compressed_data[ 7 ] = {
	0x82, 0x41, 0x42, 0x43, 0x40, 0x00, 0x02 };

uint8_t fmos_test_adc_2byte_match_expected[ 7 ] = {
	0x41, 0x42, 0x43, 0x41, 0x42, 0x43, 0x41 };

uint8_t fmos_test_adc_1byte_match_compressed_data[ 5 ] = {
	0x81, 0x41, 0x42, 0x04, 0x01 };

uint8_t fmos_test_adc_1byte_match_expected[ 6 ] = {
	0x41, 0x42, 0x41, 0x42, 0x41, 0x42 };

uint8_t fmos_test_adc_truncated_compressed_data[ 3 ] = {
	0x44, 0x01, 0x02 };

uint8_t fmos_test_adc_short_buffer_compressed_data[ 5 ] = {
	0x83, 0x00, 0x01, 0x02, 0x01 };

uint8_t fmos_test_adc_short_buffer_expected[ 4 ] = {
	0x00, 0x01, 0x02, 0x01 };

/* Tests the libfmos_adc_decompress function
 * Returns 1 if successful or 0 if not
 */
int fmos_test_adc_decompress(
     void )
{
	uint8_t uncompressed_data[ 16 ];

	uint8_t literal_bounds_compressed_data[ 6 ]       = { 0x81, 0x45, 0x56, 0x81, 0x47, 0x48 };
	uint8_t literal_short_compressed_data[ 4 ]        = { 0x80, 0x41, 0x81, 0x42 };
	uint8_t match_2byte_short_compressed_data[ 4 ]    = { 0x80, 0x41, 0x40, 0x00 };
	uint8_t match_1byte_short_compressed_data[ 3 ]    = { 0x80, 0x41, 0x00 };
	uint8_t match_distance_oob_compressed_data[ 4 ]   = { 0x80, 0x41, 0x00, 0x01 };
	uint8_t match_2byte_size_oob_compressed_data[ 5 ] = { 0x80, 0x41, 0x40, 0x00, 0x00 };
	uint8_t match_1byte_size_oob_compressed_data[ 5 ] = { 0x81, 0x41, 0x42, 0x00, 0x00 };

	libcerror_error_t *error                          = NULL;
	size_t uncompressed_data_size                     = 0;
	int result                                        = 0;

#if defined( HAVE_FMOS_TEST_MEMORY )
	int number_of_memcpy_fail_tests                   = 1;
	int test_number                                   = 0;
#endif

	/* Test regular cases
	 */
	uncompressed_data_size = 16;

	result = libfmos_adc_decompress(
	          fmos_test_adc_compressed_data,
	          10,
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
	 (size_t) 11 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          fmos_test_adc_uncompressed_data,
	          11 );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test regular cases - decompression of a literal
	 */
	uncompressed_data_size = 2;

	result = libfmos_adc_decompress(
	          fmos_test_adc_literal_compressed_data,
	          3,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FMOS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 2 );

	result = memory_compare(
	          uncompressed_data,
	          fmos_test_adc_literal_expected,
	          2 );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test regular cases - decompression of a compression tuple
	 */
	uncompressed_data_size = 7;

	result = libfmos_adc_decompress(
	          fmos_test_adc_2byte_match_compressed_data,
	          7,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FMOS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 7 );

	result = memory_compare(
	          uncompressed_data,
	          fmos_test_adc_2byte_match_expected,
	          7 );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test regular cases - decompression of a compression tuple
	 */
	uncompressed_data_size = 6;

	result = libfmos_adc_decompress(
	          fmos_test_adc_1byte_match_compressed_data,
	          5,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FMOS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 6 );

	result = memory_compare(
	          uncompressed_data,
	          fmos_test_adc_1byte_match_expected,
	          6 );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test regular cases - uncompressed data smaller than compresssed data
	 */
	uncompressed_data_size = 4;

	result = libfmos_adc_decompress(
	          fmos_test_adc_short_buffer_compressed_data,
	          5,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FMOS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 4 );

	result = memory_compare(
	          uncompressed_data,
	          fmos_test_adc_short_buffer_expected,
	          4 );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test regular cases - uncompressed buffer filled before end of compressed data
	 */
	uncompressed_data_size = 2;

	result = libfmos_adc_decompress(
	          fmos_test_adc_literal_compressed_data,
	          4,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FMOS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 2 );

	result = memory_compare(
	          uncompressed_data,
	          fmos_test_adc_literal_expected,
	          2 );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test regular cases - empty compressed data
	 */
	uncompressed_data_size = 16;

	result = libfmos_adc_decompress(
	          fmos_test_adc_compressed_data,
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

	result = libfmos_adc_decompress(
	          fmos_test_adc_compressed_data,
	          10,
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
	uncompressed_data_size = 16;

	result = libfmos_adc_decompress(
	          NULL,
	          10,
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

	result = libfmos_adc_decompress(
	          fmos_test_adc_compressed_data,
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

	result = libfmos_adc_decompress(
	          fmos_test_adc_compressed_data,
	          10,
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

	result = libfmos_adc_decompress(
	          fmos_test_adc_compressed_data,
	          10,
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

	result = libfmos_adc_decompress(
	          fmos_test_adc_compressed_data,
	          10,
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

	/* Test error cases - decompression of a literal that is too large size for compressed data
	 */
	uncompressed_data_size = 4;

	result = libfmos_adc_decompress(
	          fmos_test_adc_literal_size_compressed_data,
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

	/* Test error cases - truncated input
	 */
	uncompressed_data_size = 10;

	result = libfmos_adc_decompress(
	          fmos_test_adc_truncated_compressed_data,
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

	/* Test error cases - literal size exceeds remaining compressed data size
	 */
	uncompressed_data_size = 16;

	result = libfmos_adc_decompress(
	          literal_short_compressed_data,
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

	/* Test error cases - literal size exceeds uncompressed data size
	 */
	uncompressed_data_size = 1;

	result = libfmos_adc_decompress(
	          fmos_test_adc_literal_compressed_data,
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

	uncompressed_data_size = 3;

	result = libfmos_adc_decompress(
	          literal_bounds_compressed_data,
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

	/* Test error cases - 2-byte match compressed data too small
	 */
	uncompressed_data_size = 16;

	result = libfmos_adc_decompress(
	          fmos_test_adc_truncated_compressed_data,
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

	uncompressed_data_size = 16;

	result = libfmos_adc_decompress(
	          match_2byte_short_compressed_data,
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

	/* Test error cases - 1-byte match compressed data too small
	 */
	uncompressed_data_size = 16;

	result = libfmos_adc_decompress(
	          match_1byte_short_compressed_data,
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

	/* Test error cases - match distance out of bounds
	 */
	uncompressed_data_size = 16;

	result = libfmos_adc_decompress(
	          match_distance_oob_compressed_data,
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

	/* Test error cases - match size exceeds uncompressed data size
	 */
	uncompressed_data_size = 3;

	result = libfmos_adc_decompress(
	          match_2byte_size_oob_compressed_data,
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

	uncompressed_data_size = 4;

	result = libfmos_adc_decompress(
	          match_1byte_size_oob_compressed_data,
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

#if defined( HAVE_FMOS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libfmos_adc_decompress with memcpy failing
		 */
		uncompressed_data_size = 16;

		fmos_test_memcpy_attempts_before_fail = test_number;

		result = libfmos_adc_decompress(
		          fmos_test_adc_compressed_data,
		          10,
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

#if defined( HAVE_DEBUG_OUTPUT ) && defined( FMOS_TEST_ADC_VERBOSE )
	libcnotify_verbose_set(
	 1 );
	libcnotify_stream_set(
	 stderr,
	 NULL );
#endif

	FMOS_TEST_RUN(
	 "libfmos_adc_decompress",
	 fmos_test_adc_decompress );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

