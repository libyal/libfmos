/*
 * LZFSE (un)compression testing program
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
#include <byte_stream.h>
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

#include "../libfmos/libfmos_lzfse.h"
#include "../libfmos/libfmos_lzfse_bit_stream.h"
#include "../libfmos/libfmos_lzfse_decoder.h"

/* Define to make fmos_test_lzfse generate verbose output
#define FMOS_TEST_LZFSE_VERBOSE
 */

/* LZFSE uncompressed block
 */
uint8_t fmos_test_lzfse_compressed_data1[ 39 ] = {
	0x62, 0x76, 0x78, 0x2d, 0x1b, 0x00, 0x00, 0x00, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68,
	0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78,
	0x79, 0x7a, 0x0a, 0x62, 0x76, 0x78, 0x24 };

uint8_t fmos_test_lzfse_uncompressed_data1[ 27 ] = {
	0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f, 0x70,
	0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x0a };

/* LZFSE LZVN compressed block
 */
uint8_t fmos_test_lzfse_compressed_data2[ 34 ] = {
	0x62, 0x76, 0x78, 0x6e, 0x2c, 0x01, 0x00, 0x00, 0x12, 0x00, 0x00, 0x00, 0x68, 0x01, 0x00, 0xf0,
	0xff, 0xf0, 0x02, 0xe2, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x62, 0x76,
	0x78, 0x24 };

/* LZFSE compressed block with v2 header
 */
uint8_t fmos_test_lzfse_compressed_data3[ 219 ] = {
	0x62, 0x76, 0x78, 0x32, 0x00, 0x10, 0x00, 0x00, 0x44, 0x00, 0x30, 0x02, 0x00, 0x05, 0x00, 0x40,
	0xe4, 0x8b, 0xd9, 0xa2, 0xc9, 0x0f, 0x00, 0x50, 0xa5, 0x00, 0x00, 0x00, 0x39, 0x58, 0x30, 0x0d,
	0x47, 0x70, 0x05, 0x70, 0x05, 0x00, 0x70, 0x75, 0xc5, 0x15, 0x00, 0x57, 0x00, 0x70, 0x05, 0xc0,
	0x07, 0xf0, 0xb5, 0xfc, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0xf0, 0x72, 0x01, 0xdc, 0x01, 0x00, 0xc0, 0xdd, 0x1b, 0x00, 0x00, 0xdc,
	0x01, 0x70, 0x77, 0x07, 0x00, 0xdc, 0x01, 0x00, 0x77, 0x70, 0x77, 0x07, 0x00, 0x00, 0x00, 0x77,
	0x00, 0xdc, 0xdd, 0x01, 0x00, 0x00, 0xdc, 0x01, 0x00, 0x70, 0x07, 0x77, 0x5f, 0x01, 0x77, 0xbc,
	0x01, 0x77, 0x77, 0xdc, 0x01, 0x70, 0x07, 0x00, 0x70, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0xc0, 0x1b, 0xc0, 0x1d, 0x00, 0x00, 0x77, 0x00, 0xdc, 0x01, 0x00, 0x77,
	0x00, 0x00, 0x00, 0x00, 0xdc, 0xdd, 0xdd, 0x01, 0xdc, 0x01, 0x00, 0x70, 0x07, 0x70, 0x07, 0x77,
	0x77, 0x00, 0x00, 0x00, 0x00, 0x00, 0xef, 0x1c, 0x68, 0xbd, 0xc5, 0xd0, 0xc4, 0x3c, 0x8c, 0xb7,
	0xbe, 0x86, 0x9b, 0xeb, 0x76, 0x65, 0xd2, 0x38, 0x3e, 0x26, 0x5c, 0x31, 0x96, 0xe7, 0x57, 0xc5,
	0x31, 0xd3, 0x83, 0xb0, 0x45, 0x9f, 0xa7, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xd0, 0xd3, 0xfc, 0x7f, 0x9c, 0x51, 0x03, 0x62, 0x76, 0x78, 0x24 };

uint8_t fmos_test_lzfse_uncompressed_data3[ 4096 ] = {
	0xef, 0x57, 0x34, 0x7c, 0x00, 0x00, 0xaa, 0x11, 0xaa, 0x11, 0x00, 0x30, 0x65, 0x43, 0xec, 0xac,
	0x65, 0xf0, 0x4a, 0xdd, 0xc4, 0xe7, 0x19, 0x49, 0xbc, 0x05, 0xd6, 0x6a, 0xb6, 0x33, 0x10, 0xd8,
	0x28, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xd7, 0x1f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x64, 0x00, 0x69, 0x00, 0x73, 0x00, 0x6b, 0x00,
	0x20, 0x00, 0x69, 0x00, 0x6d, 0x00, 0x61, 0x00, 0x67, 0x00, 0x65, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Initializes a synthetic valid LZFSE v1 compressed stream (790 bytes)
 * that decompresses to 8 'A' bytes
 * Returns 1 if successful or -1 on error
 */
int fmos_test_lzfse_initialize_v1_stream(
     uint8_t *v1_stream )
{
	if( memory_set(
	     v1_stream,
	     0,
	     790 ) == NULL )
	{
		return( -1 );
	}

	/* Block marker: bvx1
	 */
	v1_stream[ 0 ] = 'b';
	v1_stream[ 1 ] = 'v';
	v1_stream[ 2 ] = 'x';
	v1_stream[ 3 ] = '1';

	/* Uncompressed block size: 8
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( v1_stream[ 4 ] ),
	 8 );

	/* v1 header starting at offset 8 (762 bytes)
	 * compressed_block_size = 786
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( v1_stream[ 8 ] ),
	 786 );

	/* number_of_literals = 4
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( v1_stream[ 12 ] ),
	 4 );

	/* number_of_lmd_values = 1
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( v1_stream[ 16 ] ),
	 1 );

	/* literals_data_size = 8
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( v1_stream[ 20 ] ),
	 8 );

	/* lmd_values_data_size = 8
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( v1_stream[ 24 ] ),
	 8 );

	/* Frequency table starts at offset 8 + 42 = 50 (360 uint16 LE entries)
	 * L symbol 4 (value 4): frequency 64
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( v1_stream[ 50 + ( 4 * 2 ) ] ),
	 64 );

	/* M symbol 4 (value 4): frequency 64
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( v1_stream[ 50 + ( ( 20 + 4 ) * 2 ) ] ),
	 64 );

	/* D symbol 2 (value 2): frequency 256
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( v1_stream[ 50 + ( ( 40 + 2 ) * 2 ) ] ),
	 256 );

	/* Literal symbol 'A' (0x41): frequency 1024
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( v1_stream[ 50 + ( ( 104 + 0x41 ) * 2 ) ] ),
	 1024 );

	/* End-of-stream block marker at offset 8 + 762 + 8 + 8 = 786: bvx$
	 */
	v1_stream[ 786 ] = 'b';
	v1_stream[ 787 ] = 'v';
	v1_stream[ 788 ] = 'x';
	v1_stream[ 789 ] = '$';

	return( 1 );
}

#if defined( __GNUC__ ) && !defined( LIBFMOS_DLL_IMPORT )

/* Tests the libfmos_lzfse_build_decoder_table function
 * Returns 1 if successful or 0 if not
 */
int fmos_test_lzfse_build_decoder_table(
     void )
{
	uint16_t frequency_table[ 360 ];
	uint16_t invalid_frequency_table[ 4 ] = { 1025, 0, 0, 0 };
	libfmos_lzfse_decoder_entry_t decoder_table[ LIBFMOS_LZFSE_NUMBER_OF_LITERAL_STATES ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libfmos_lzfse_read_compressed_frequency_table(
	          &( fmos_test_lzfse_compressed_data3[ 32 ] ),
	          219 - 32,
	          frequency_table,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfmos_lzfse_build_decoder_table(
	          LIBFMOS_LZFSE_NUMBER_OF_LITERAL_STATES,
	          68,
	          &( frequency_table[ 104 ] ),
	          decoder_table,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfmos_lzfse_build_decoder_table(
	          LIBFMOS_LZFSE_NUMBER_OF_LITERAL_STATES,
	          257,
	          &( frequency_table[ 104 ] ),
	          decoder_table,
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

	result = libfmos_lzfse_build_decoder_table(
	          LIBFMOS_LZFSE_NUMBER_OF_LITERAL_STATES,
	          68,
	          NULL,
	          decoder_table,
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

	result = libfmos_lzfse_build_decoder_table(
	          LIBFMOS_LZFSE_NUMBER_OF_LITERAL_STATES,
	          68,
	          &( frequency_table[ 104 ] ),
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

	result = libfmos_lzfse_build_decoder_table(
	          LIBFMOS_LZFSE_NUMBER_OF_LITERAL_STATES,
	          4,
	          invalid_frequency_table,
	          decoder_table,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfmos_lzfse_build_value_decoder_table function
 * Returns 1 if successful or 0 if not
 */
int fmos_test_lzfse_build_value_decoder_table(
     void )
{
	uint16_t frequency_table[ 360 ];
	uint16_t invalid_frequency_table[ 4 ] = { 65, 0, 0, 0 };
	libfmos_lzfse_value_decoder_entry_t value_decoder_table[ LIBFMOS_LZFSE_NUMBER_OF_LITERAL_STATES ];

	const uint8_t lzfse_l_value_bits_table[ LIBFMOS_LZFSE_NUMBER_OF_L_VALUE_SYMBOLS ] = {
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		2, 3, 5, 8 };

	const int32_t lzfse_l_value_base_table[ LIBFMOS_LZFSE_NUMBER_OF_L_VALUE_SYMBOLS ] = {
		0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
		16, 20, 28, 60 };

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libfmos_lzfse_read_compressed_frequency_table(
	          &( fmos_test_lzfse_compressed_data3[ 32 ] ),
	          219 - 32,
	          frequency_table,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfmos_lzfse_build_value_decoder_table(
	          LIBFMOS_LZFSE_NUMBER_OF_L_VALUE_STATES,
	          10,
	          frequency_table,
	          lzfse_l_value_bits_table,
	          lzfse_l_value_base_table,
	          value_decoder_table,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfmos_lzfse_build_value_decoder_table(
	          LIBFMOS_LZFSE_NUMBER_OF_L_VALUE_STATES,
	          257,
	          frequency_table,
	          lzfse_l_value_bits_table,
	          lzfse_l_value_base_table,
	          value_decoder_table,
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

	result = libfmos_lzfse_build_value_decoder_table(
	          LIBFMOS_LZFSE_NUMBER_OF_L_VALUE_STATES,
	          10,
	          NULL,
	          lzfse_l_value_bits_table,
	          lzfse_l_value_base_table,
	          value_decoder_table,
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

	result = libfmos_lzfse_build_value_decoder_table(
	          LIBFMOS_LZFSE_NUMBER_OF_L_VALUE_STATES,
	          10,
	          frequency_table,
	          NULL,
	          lzfse_l_value_base_table,
	          value_decoder_table,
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

	result = libfmos_lzfse_build_value_decoder_table(
	          LIBFMOS_LZFSE_NUMBER_OF_L_VALUE_STATES,
	          10,
	          frequency_table,
	          lzfse_l_value_bits_table,
	          NULL,
	          value_decoder_table,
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

	result = libfmos_lzfse_build_value_decoder_table(
	          LIBFMOS_LZFSE_NUMBER_OF_L_VALUE_STATES,
	          10,
	          frequency_table,
	          lzfse_l_value_bits_table,
	          lzfse_l_value_base_table,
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

	result = libfmos_lzfse_build_value_decoder_table(
	          LIBFMOS_LZFSE_NUMBER_OF_L_VALUE_STATES,
	          4,
	          invalid_frequency_table,
	          lzfse_l_value_bits_table,
	          lzfse_l_value_base_table,
	          value_decoder_table,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfmos_lzfse_read_block_v1_header function
 * Returns 1 if successful or 0 if not
 */
int fmos_test_lzfse_read_block_v1_header(
     void )
{
	uint8_t v1_stream[ 790 ];
	uint16_t frequency_table[ 360 ];

	libcerror_error_t *error         = NULL;
	libfmos_lzfse_decoder_t *decoder = NULL;
	size_t compressed_data_offset    = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = fmos_test_lzfse_initialize_v1_stream(
	          v1_stream );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfmos_lzfse_decoder_initialize(
	          &decoder,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "decoder",
	 decoder );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	compressed_data_offset = 8;

	result = libfmos_lzfse_read_block_v1_header(
	          decoder,
	          v1_stream,
	          790,
	          &compressed_data_offset,
	          frequency_table,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_EQUAL_SIZE(
	 "compressed_data_offset",
	 compressed_data_offset,
	 (size_t) 770 );

	FMOS_TEST_ASSERT_EQUAL_UINT32(
	 "decoder->number_of_literals",
	 decoder->number_of_literals,
	 (uint32_t) 4 );

	FMOS_TEST_ASSERT_EQUAL_UINT32(
	 "decoder->number_of_lmd_values",
	 decoder->number_of_lmd_values,
	 (uint32_t) 1 );

	FMOS_TEST_ASSERT_EQUAL_UINT16(
	 "frequency_table[ 4 ]",
	 frequency_table[ 4 ],
	 (uint16_t) 64 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	compressed_data_offset = 8;

	result = libfmos_lzfse_read_block_v1_header(
	          NULL,
	          v1_stream,
	          790,
	          &compressed_data_offset,
	          frequency_table,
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

	result = libfmos_lzfse_read_block_v1_header(
	          decoder,
	          NULL,
	          790,
	          &compressed_data_offset,
	          frequency_table,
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

	result = libfmos_lzfse_read_block_v1_header(
	          decoder,
	          v1_stream,
	          761,
	          &compressed_data_offset,
	          frequency_table,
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

	result = libfmos_lzfse_read_block_v1_header(
	          decoder,
	          v1_stream,
	          (size_t) SSIZE_MAX + 1,
	          &compressed_data_offset,
	          frequency_table,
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

	result = libfmos_lzfse_read_block_v1_header(
	          decoder,
	          v1_stream,
	          790,
	          NULL,
	          frequency_table,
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

	compressed_data_offset = 29;

	result = libfmos_lzfse_read_block_v1_header(
	          decoder,
	          v1_stream,
	          790,
	          &compressed_data_offset,
	          frequency_table,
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

	compressed_data_offset = 8;

	result = libfmos_lzfse_read_block_v1_header(
	          decoder,
	          v1_stream,
	          790,
	          &compressed_data_offset,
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

	/* Clean up
	 */
	result = libfmos_lzfse_decoder_free(
	          &decoder,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "decoder",
	 decoder );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( decoder != NULL )
	{
		libfmos_lzfse_decoder_free(
		 &decoder,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfmos_lzfse_read_block_v2_header function
 * Returns 1 if successful or 0 if not
 */
int fmos_test_lzfse_read_block_v2_header(
     void )
{
	uint8_t custom_v2_header[ 64 ];
	uint16_t frequency_table[ 360 ];

	libcerror_error_t *error         = NULL;
	libfmos_lzfse_decoder_t *decoder = NULL;
	size_t compressed_data_offset    = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libfmos_lzfse_decoder_initialize(
	          &decoder,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "decoder",
	 decoder );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	compressed_data_offset = 8;

	result = libfmos_lzfse_read_block_v2_header(
	          decoder,
	          fmos_test_lzfse_compressed_data3,
	          219,
	          &compressed_data_offset,
	          frequency_table,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases - header_size == 32 (empty compressed frequency table)
	 */
	if( memory_set(
	     custom_v2_header,
	     0,
	     64 ) == NULL )
	{
		goto on_error;
	}

	byte_stream_copy_from_uint32_little_endian(
	 &( custom_v2_header[ 16 ] ),
	 32 );

	compressed_data_offset = 0;

	result = libfmos_lzfse_read_block_v2_header(
	          decoder,
	          custom_v2_header,
	          64,
	          &compressed_data_offset,
	          frequency_table,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_EQUAL_SIZE(
	 "compressed_data_offset",
	 compressed_data_offset,
	 (size_t) 24 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	compressed_data_offset = 8;

	result = libfmos_lzfse_read_block_v2_header(
	          NULL,
	          fmos_test_lzfse_compressed_data3,
	          219,
	          &compressed_data_offset,
	          frequency_table,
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

	result = libfmos_lzfse_read_block_v2_header(
	          decoder,
	          NULL,
	          219,
	          &compressed_data_offset,
	          frequency_table,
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

	result = libfmos_lzfse_read_block_v2_header(
	          decoder,
	          fmos_test_lzfse_compressed_data3,
	          23,
	          &compressed_data_offset,
	          frequency_table,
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

	result = libfmos_lzfse_read_block_v2_header(
	          decoder,
	          &( fmos_test_lzfse_compressed_data3[ 8 ] ),
	          (size_t) SSIZE_MAX + 1,
	          &compressed_data_offset,
	          frequency_table,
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

	result = libfmos_lzfse_read_block_v2_header(
	          decoder,
	          fmos_test_lzfse_compressed_data3,
	          219,
	          NULL,
	          frequency_table,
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

	compressed_data_offset = 200;

	result = libfmos_lzfse_read_block_v2_header(
	          decoder,
	          fmos_test_lzfse_compressed_data3,
	          219,
	          &compressed_data_offset,
	          frequency_table,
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

	compressed_data_offset = 8;

	result = libfmos_lzfse_read_block_v2_header(
	          decoder,
	          fmos_test_lzfse_compressed_data3,
	          219,
	          &compressed_data_offset,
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

	/* Test error cases - header_size < 32
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( custom_v2_header[ 16 ] ),
	 16 );

	compressed_data_offset = 0;

	result = libfmos_lzfse_read_block_v2_header(
	          decoder,
	          custom_v2_header,
	          64,
	          &compressed_data_offset,
	          frequency_table,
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

	/* Test error cases - header_size > 720
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( custom_v2_header[ 16 ] ),
	 724 );

	compressed_data_offset = 0;

	result = libfmos_lzfse_read_block_v2_header(
	          decoder,
	          custom_v2_header,
	          64,
	          &compressed_data_offset,
	          frequency_table,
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

	/* Test error cases - header_size > compressed_data_size
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( custom_v2_header[ 16 ] ),
	 100 );

	compressed_data_offset = 0;

	result = libfmos_lzfse_read_block_v2_header(
	          decoder,
	          custom_v2_header,
	          64,
	          &compressed_data_offset,
	          frequency_table,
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

	/* Test error cases - safe_compressed_data_offset > compressed_data_size - header_size
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( custom_v2_header[ 16 ] ),
	 50 );

	compressed_data_offset = 0;

	result = libfmos_lzfse_read_block_v2_header(
	          decoder,
	          custom_v2_header,
	          64,
	          &compressed_data_offset,
	          frequency_table,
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

	/* Test error cases - read compressed frequency table fails (header_size - 32 < 4)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( custom_v2_header[ 16 ] ),
	 34 );

	compressed_data_offset = 0;

	result = libfmos_lzfse_read_block_v2_header(
	          decoder,
	          custom_v2_header,
	          64,
	          &compressed_data_offset,
	          frequency_table,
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

	/* Clean up
	 */
	result = libfmos_lzfse_decoder_free(
	          &decoder,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "decoder",
	 decoder );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( decoder != NULL )
	{
		libfmos_lzfse_decoder_free(
		 &decoder,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfmos_lzfse_read_compressed_frequency_table function
 * Returns 1 if successful or 0 if not
 */
int fmos_test_lzfse_read_compressed_frequency_table(
     void )
{
	uint8_t custom_compressed_table[ 16 ];
	uint16_t frequency_table[ 360 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfmos_lzfse_read_compressed_frequency_table(
	          &( fmos_test_lzfse_compressed_data3[ 32 ] ),
	          219 - 32,
	          frequency_table,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases - 8-bit and 14-bit frequency value codes
	 */
	if( memory_set(
	     custom_compressed_table,
	     0,
	     16 ) == NULL )
	{
		goto on_error;
	}

	/* Entry 0: 8-bit code (low 4 bits = 0x7, upper 4 bits = 0x2 -> value 10)
	 * Entry 1: 14-bit code (low 4 bits = 0xf, next 10 bits = 0x001 -> value 25)
	 */
	custom_compressed_table[ 0 ] = 0x27;
	custom_compressed_table[ 1 ] = 0x1f;
	custom_compressed_table[ 2 ] = 0x00;

	result = libfmos_lzfse_read_compressed_frequency_table(
	          custom_compressed_table,
	          16,
	          frequency_table,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_EQUAL_UINT16(
	 "frequency_table[ 0 ]",
	 frequency_table[ 0 ],
	 (uint16_t) 10 );

	FMOS_TEST_ASSERT_EQUAL_UINT16(
	 "frequency_table[ 1 ]",
	 frequency_table[ 1 ],
	 (uint16_t) 25 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfmos_lzfse_read_compressed_frequency_table(
	          NULL,
	          219 - 32,
	          frequency_table,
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

	result = libfmos_lzfse_read_compressed_frequency_table(
	          &( fmos_test_lzfse_compressed_data3[ 32 ] ),
	          3,
	          frequency_table,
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

	result = libfmos_lzfse_read_compressed_frequency_table(
	          &( fmos_test_lzfse_compressed_data3[ 32 ] ),
	          (size_t) SSIZE_MAX + 1,
	          frequency_table,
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

	result = libfmos_lzfse_read_compressed_frequency_table(
	          &( fmos_test_lzfse_compressed_data3[ 32 ] ),
	          219 - 32,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfmos_lzfse_read_block function
 * Returns 1 if successful or 0 if not
 */
int fmos_test_lzfse_read_block(
     void )
{
	libcerror_error_t *error         = NULL;
	libfmos_lzfse_decoder_t *decoder = NULL;
	uint8_t *uncompressed_data       = NULL;
	size_t compressed_data_offset    = 0;
	size_t uncompressed_data_offset  = 0;
	int result                       = 0;

#if defined( HAVE_FMOS_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 2;
	int number_of_memset_fail_tests  = 2;
	int test_number                  = 0;
#endif

	/* Initialize test
	 */
	result = libfmos_lzfse_decoder_initialize(
	          &decoder,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "decoder",
	 decoder );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	uncompressed_data = (uint8_t *) memory_allocate(
	                                 sizeof( uint8_t ) * 4096 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "uncompressed_data",
	 uncompressed_data );

	/* Test regular cases
	 */
	compressed_data_offset   = 0;
	uncompressed_data_offset = 0;

	result = libfmos_lzfse_read_block(
	          decoder,
	          fmos_test_lzfse_compressed_data1,
	          39,
	          &compressed_data_offset,
	          uncompressed_data,
	          4096,
	          &uncompressed_data_offset,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	compressed_data_offset   = 0;
	uncompressed_data_offset = 0;

	result = libfmos_lzfse_read_block(
	          decoder,
	          fmos_test_lzfse_compressed_data2,
	          34,
	          &compressed_data_offset,
	          uncompressed_data,
	          4096,
	          &uncompressed_data_offset,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	compressed_data_offset   = 0;
	uncompressed_data_offset = 0;

	result = libfmos_lzfse_read_block(
	          decoder,
	          fmos_test_lzfse_compressed_data3,
	          219,
	          &compressed_data_offset,
	          uncompressed_data,
	          4096,
	          &uncompressed_data_offset,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	compressed_data_offset   = 0;
	uncompressed_data_offset = 0;

	result = libfmos_lzfse_read_block(
	          NULL,
	          fmos_test_lzfse_compressed_data3,
	          219,
	          &compressed_data_offset,
	          uncompressed_data,
	          4096,
	          &uncompressed_data_offset,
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

	result = libfmos_lzfse_read_block(
	          decoder,
	          NULL,
	          219,
	          &compressed_data_offset,
	          uncompressed_data,
	          4096,
	          &uncompressed_data_offset,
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

	result = libfmos_lzfse_read_block(
	          decoder,
	          &( fmos_test_lzfse_compressed_data3[ 8 ] ),
	          (size_t) SSIZE_MAX + 1,
	          &compressed_data_offset,
	          uncompressed_data,
	          4096,
	          &uncompressed_data_offset,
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

	result = libfmos_lzfse_read_block(
	          decoder,
	          fmos_test_lzfse_compressed_data3,
	          219,
	          NULL,
	          uncompressed_data,
	          4096,
	          &uncompressed_data_offset,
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

	result = libfmos_lzfse_read_block(
	          decoder,
	          fmos_test_lzfse_compressed_data3,
	          219,
	          &compressed_data_offset,
	          NULL,
	          4096,
	          &uncompressed_data_offset,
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

	result = libfmos_lzfse_read_block(
	          decoder,
	          fmos_test_lzfse_compressed_data3,
	          219,
	          &compressed_data_offset,
	          uncompressed_data,
	          (size_t) SSIZE_MAX + 1,
	          &uncompressed_data_offset,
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

	result = libfmos_lzfse_read_block(
	          decoder,
	          fmos_test_lzfse_compressed_data3,
	          219,
	          &compressed_data_offset,
	          uncompressed_data,
	          4096,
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

	/* Test error cases - literals_data_size out of bounds
	 */
	decoder->literals_data_size = 300;
	compressed_data_offset      = 0;

	result = libfmos_lzfse_read_block(
	          decoder,
	          fmos_test_lzfse_compressed_data3,
	          219,
	          &compressed_data_offset,
	          uncompressed_data,
	          4096,
	          &uncompressed_data_offset,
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

	decoder->literals_data_size = 50;
	compressed_data_offset      = 200;

	result = libfmos_lzfse_read_block(
	          decoder,
	          fmos_test_lzfse_compressed_data3,
	          219,
	          &compressed_data_offset,
	          uncompressed_data,
	          4096,
	          &uncompressed_data_offset,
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

	/* Test error cases - read_literal_values fails
	 */
	decoder->literals_data_size = 8;
	decoder->literal_bits       = 1;
	compressed_data_offset      = 0;

	result = libfmos_lzfse_read_block(
	          decoder,
	          fmos_test_lzfse_compressed_data3,
	          219,
	          &compressed_data_offset,
	          uncompressed_data,
	          4096,
	          &uncompressed_data_offset,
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

	/* Test error cases - lmd_values_data_size out of bounds
	 */
	decoder->literal_bits         = 0;
	decoder->literals_data_size   = 8;
	decoder->lmd_values_data_size = 300;
	compressed_data_offset        = 0;

	result = libfmos_lzfse_read_block(
	          decoder,
	          fmos_test_lzfse_compressed_data3,
	          219,
	          &compressed_data_offset,
	          uncompressed_data,
	          4096,
	          &uncompressed_data_offset,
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

	decoder->literals_data_size   = 8;
	decoder->lmd_values_data_size = 50;
	compressed_data_offset        = 200;

	result = libfmos_lzfse_read_block(
	          decoder,
	          fmos_test_lzfse_compressed_data3,
	          219,
	          &compressed_data_offset,
	          uncompressed_data,
	          4096,
	          &uncompressed_data_offset,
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

	/* Test error cases - read_lmd_values fails (number_of_literals == 0 with l_value > 0, CWE-908)
	 */
	decoder->number_of_literals                    = 0;
	decoder->number_of_lmd_values                  = 1;
	decoder->literals_data_size                    = 8;
	decoder->lmd_values_data_size                  = 8;
	decoder->literal_bits                          = 0;
	decoder->lmd_values_bits                       = 0;
	decoder->l_value_decoder_table[ 0 ].value_base = 4;
	decoder->m_value_decoder_table[ 0 ].value_base = 0;
	decoder->d_value_decoder_table[ 0 ].value_base = 1;
	compressed_data_offset                         = 0;
	uncompressed_data_offset                       = 0;

	result = libfmos_lzfse_read_block(
	          decoder,
	          fmos_test_lzfse_compressed_data3,
	          219,
	          &compressed_data_offset,
	          uncompressed_data,
	          4096,
	          &uncompressed_data_offset,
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

	decoder->number_of_lmd_values                  = 0;
	decoder->l_value_decoder_table[ 0 ].value_base = 0;
	decoder->d_value_decoder_table[ 0 ].value_base = 0;
	decoder->literals_data_size                    = 0;
	decoder->lmd_values_data_size                  = 0;

#if defined( HAVE_FMOS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfmos_lzfse_read_block with malloc failing
		 */
		compressed_data_offset   = 0;
		uncompressed_data_offset = 0;

		fmos_test_malloc_attempts_before_fail = test_number;

		result = libfmos_lzfse_read_block(
		          decoder,
		          fmos_test_lzfse_compressed_data3,
		          219,
		          &compressed_data_offset,
		          uncompressed_data,
		          4096,
		          &uncompressed_data_offset,
		          &error );

		if( fmos_test_malloc_attempts_before_fail != -1 )
		{
			fmos_test_malloc_attempts_before_fail = -1;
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
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libfmos_lzfse_read_block with memset failing
		 */
		compressed_data_offset   = 0;
		uncompressed_data_offset = 0;

		fmos_test_memset_attempts_before_fail = test_number;

		result = libfmos_lzfse_read_block(
		          decoder,
		          fmos_test_lzfse_compressed_data3,
		          219,
		          &compressed_data_offset,
		          uncompressed_data,
		          4096,
		          &uncompressed_data_offset,
		          &error );

		if( fmos_test_memset_attempts_before_fail != -1 )
		{
			fmos_test_memset_attempts_before_fail = -1;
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

	/* Clean up
	 */
	result = libfmos_lzfse_decoder_free(
	          &decoder,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "decoder",
	 decoder );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 uncompressed_data );

	uncompressed_data = NULL;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( uncompressed_data != NULL )
	{
		memory_free(
		 uncompressed_data );
	}
	if( decoder != NULL )
	{
		libfmos_lzfse_decoder_free(
		 &decoder,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfmos_lzfse_read_literal_values function
 * Returns 1 if successful or 0 if not
 */
int fmos_test_lzfse_read_literal_values(
     void )
{
	uint8_t literal_values[ LIBFMOS_LZFSE_LITERALS_PER_BLOCK + 64 ];
	uint8_t empty_data[ 4 ]                = { 0, 0, 0, 0 };

	libcerror_error_t *error               = NULL;
	libfmos_lzfse_bit_stream_t *bit_stream = NULL;
	libfmos_lzfse_decoder_t *decoder       = NULL;
	int result                             = 0;

	/* Initialize test
	 */
	result = libfmos_lzfse_decoder_initialize(
	          &decoder,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfmos_lzfse_bit_stream_initialize(
	          &bit_stream,
	          empty_data,
	          0,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	decoder->number_of_literals               = 4;
	decoder->literal_bits                     = 0;
	decoder->literal_decoder_table[ 0 ].symbol = 'Z';

	result = libfmos_lzfse_read_literal_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_EQUAL_UINT8(
	 "literal_values[ 0 ]",
	 literal_values[ 0 ],
	 (uint8_t) 'Z' );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfmos_lzfse_read_literal_values(
	          NULL,
	          bit_stream,
	          literal_values,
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

	result = libfmos_lzfse_read_literal_values(
	          decoder,
	          NULL,
	          literal_values,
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

	decoder->number_of_literals = (uint32_t) ( LIBFMOS_LZFSE_LITERALS_PER_BLOCK + 65 );

	result = libfmos_lzfse_read_literal_values(
	          decoder,
	          bit_stream,
	          literal_values,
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

	decoder->number_of_literals = 4;

	result = libfmos_lzfse_read_literal_values(
	          decoder,
	          bit_stream,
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

	decoder->literal_bits = -33;

	result = libfmos_lzfse_read_literal_values(
	          decoder,
	          bit_stream,
	          literal_values,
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

	decoder->literal_bits = 1;

	result = libfmos_lzfse_read_literal_values(
	          decoder,
	          bit_stream,
	          literal_values,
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

	decoder->literal_bits = -8;

	result = libfmos_lzfse_read_literal_values(
	          decoder,
	          bit_stream,
	          literal_values,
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

	decoder->literal_bits        = 0;
	decoder->literal_states[ 0 ] = LIBFMOS_LZFSE_NUMBER_OF_LITERAL_STATES;

	result = libfmos_lzfse_read_literal_values(
	          decoder,
	          bit_stream,
	          literal_values,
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

	decoder->literal_states[ 0 ]                       = 0;
	decoder->literal_decoder_table[ 0 ].number_of_bits = 8;

	result = libfmos_lzfse_read_literal_values(
	          decoder,
	          bit_stream,
	          literal_values,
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

	/* Clean up
	 */
	result = libfmos_lzfse_bit_stream_free(
	          &bit_stream,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfmos_lzfse_decoder_free(
	          &decoder,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( bit_stream != NULL )
	{
		libfmos_lzfse_bit_stream_free(
		 &bit_stream,
		 NULL );
	}
	if( decoder != NULL )
	{
		libfmos_lzfse_decoder_free(
		 &decoder,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfmos_lzfse_read_lmd_values function
 * Returns 1 if successful or 0 if not
 */
int fmos_test_lzfse_read_lmd_values(
     void )
{
	uint8_t literal_values[ LIBFMOS_LZFSE_LITERALS_PER_BLOCK + 64 ];
	uint8_t empty_data[ 4 ]                = { 0, 0, 0, 0 };

	libcerror_error_t *error               = NULL;
	libfmos_lzfse_bit_stream_t *bit_stream = NULL;
	libfmos_lzfse_decoder_t *decoder       = NULL;
	uint8_t *uncompressed_data             = NULL;
	size_t uncompressed_data_offset        = 0;
	int result                             = 0;

	/* Initialize test
	 */
	if( memory_set(
	     literal_values,
	     'B',
	     LIBFMOS_LZFSE_LITERALS_PER_BLOCK + 64 ) == NULL )
	{
		goto on_error;
	}

	uncompressed_data = (uint8_t *) memory_allocate(
	                                 sizeof( uint8_t ) * 65536 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "uncompressed_data",
	 uncompressed_data );

	result = libfmos_lzfse_decoder_initialize(
	          &decoder,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfmos_lzfse_bit_stream_initialize(
	          &bit_stream,
	          empty_data,
	          0,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases - 2 LMD tuples where 2nd tuple has safe_d_value == 0 (reuse previous d_value)
	 */
	decoder->number_of_literals                    = 4;
	decoder->number_of_lmd_values                  = 2;
	decoder->lmd_values_bits                       = 0;
	decoder->l_value_decoder_table[ 0 ].value_base = 2;
	decoder->m_value_decoder_table[ 0 ].value_base = 2;
	decoder->d_value_decoder_table[ 0 ].value_base = 1;
	decoder->d_value_decoder_table[ 0 ].delta      = 1;
	decoder->d_value_decoder_table[ 1 ].value_base = 0;
	decoder->d_value_decoder_table[ 1 ].delta      = 1;

	uncompressed_data_offset = 0;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_offset",
	 uncompressed_data_offset,
	 (size_t) 8 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases - number_of_literals == 0 with l_value == 0 and m_value > 0
	 */
	decoder->number_of_literals                    = 0;
	decoder->number_of_lmd_values                  = 1;
	decoder->l_value_decoder_table[ 0 ].value_base = 0;
	decoder->m_value_decoder_table[ 0 ].value_base = 2;
	decoder->d_value_decoder_table[ 0 ].value_base = 1;
	decoder->d_value_decoder_table[ 0 ].delta      = 0;

	uncompressed_data_offset = 2;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_offset",
	 uncompressed_data_offset,
	 (size_t) 4 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	decoder->number_of_literals                    = 4;
	decoder->number_of_lmd_values                  = 2;
	decoder->l_value_decoder_table[ 0 ].value_base = 2;
	decoder->d_value_decoder_table[ 0 ].delta      = 1;

	/* Test error cases - argument validation
	 */
	uncompressed_data_offset = 0;

	result = libfmos_lzfse_read_lmd_values(
	          NULL,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	decoder->number_of_literals = (uint32_t) ( LIBFMOS_LZFSE_LITERALS_PER_BLOCK + 65 );

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
	          &error );

	decoder->number_of_literals = 4;

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          NULL,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          NULL,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          NULL,
	          64,
	          &uncompressed_data_offset,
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

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          (size_t) INT32_MAX + 1,
	          &uncompressed_data_offset,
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

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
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

	uncompressed_data_offset = 65;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	/* Test error cases - lmd_values_bits and initial bit_stream read
	 */
	uncompressed_data_offset = 0;
	decoder->lmd_values_bits = -33;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	decoder->lmd_values_bits = 1;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	decoder->lmd_values_bits = -8;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	/* Test error cases - L, M, D state out of bounds and bit stream failures
	 */
	decoder->lmd_values_bits      = 0;
	decoder->number_of_lmd_values = 1;
	decoder->l_value_state        = LIBFMOS_LZFSE_NUMBER_OF_L_VALUE_STATES;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	decoder->l_value_state                             = 0;
	decoder->l_value_decoder_table[ 0 ].number_of_bits = 8;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	/* Negative l_value_state on second iteration
	 */
	decoder->number_of_lmd_values                      = 2;
	decoder->l_value_decoder_table[ 0 ].number_of_bits = 0;
	decoder->l_value_decoder_table[ 0 ].delta          = -1;
	decoder->l_value_decoder_table[ 0 ].value_base     = 1;
	decoder->m_value_decoder_table[ 0 ].value_base     = 0;
	decoder->d_value_decoder_table[ 0 ].value_base     = 1;
	uncompressed_data_offset                           = 0;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	/* Negative m_value_state on second iteration
	 */
	decoder->l_value_decoder_table[ 0 ].delta          = 0;
	decoder->m_value_decoder_table[ 0 ].delta          = -1;
	uncompressed_data_offset                           = 0;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	/* Negative d_value_state on second iteration
	 */
	decoder->m_value_decoder_table[ 0 ].delta          = 0;
	decoder->d_value_decoder_table[ 0 ].delta          = -1;
	uncompressed_data_offset                           = 0;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	decoder->number_of_lmd_values                      = 1;
	decoder->d_value_decoder_table[ 0 ].delta          = 0;
	decoder->m_value_state                             = LIBFMOS_LZFSE_NUMBER_OF_M_VALUE_STATES;
	uncompressed_data_offset                           = 0;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	decoder->m_value_state                             = 0;
	decoder->m_value_decoder_table[ 0 ].number_of_bits = 8;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	decoder->m_value_decoder_table[ 0 ].number_of_bits = 0;
	decoder->d_value_state                             = LIBFMOS_LZFSE_NUMBER_OF_D_VALUE_STATES;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	decoder->d_value_state                             = 0;
	decoder->d_value_decoder_table[ 0 ].number_of_bits = 8;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	/* Test error cases - invalid L, M, D decoded values
	 */
	decoder->d_value_decoder_table[ 0 ].number_of_bits = 0;
	decoder->d_value_decoder_table[ 0 ].delta          = 0;
	decoder->l_value_decoder_table[ 0 ].value_base     = 0;
	decoder->m_value_decoder_table[ 0 ].value_base     = 0;
	decoder->d_value_decoder_table[ 0 ].value_base     = 1;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	/* l_value < 0
	 */
	decoder->l_value_decoder_table[ 0 ].value_base = -1;
	decoder->m_value_decoder_table[ 0 ].value_base = 1;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	/* l_value > remaining_uncompressed_data_size
	 */
	decoder->l_value_decoder_table[ 0 ].value_base = 10;
	decoder->m_value_decoder_table[ 0 ].value_base = 0;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          4,
	          &uncompressed_data_offset,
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

	/* l_value > decoder->number_of_literals (number_of_literals == 0, CWE-908 regression)
	 */
	decoder->number_of_literals                    = 0;
	decoder->number_of_lmd_values                  = 1;
	decoder->l_value_decoder_table[ 0 ].value_base = 4;
	decoder->m_value_decoder_table[ 0 ].value_base = 0;
	decoder->d_value_decoder_table[ 0 ].value_base = 1;
	uncompressed_data_offset                       = 0;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	/* l_value > decoder->number_of_literals (non-zero number_of_literals)
	 */
	decoder->number_of_literals                    = 4;
	decoder->l_value_decoder_table[ 0 ].value_base = 5;
	decoder->m_value_decoder_table[ 0 ].value_base = 0;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	/* literal_value_index > decoder->number_of_literals - l_value
	 */
	decoder->number_of_literals                    = 5;
	decoder->number_of_lmd_values                  = 2;
	decoder->l_value_decoder_table[ 0 ].value_base = 3;
	decoder->m_value_decoder_table[ 0 ].value_base = 0;
	decoder->d_value_decoder_table[ 0 ].value_base = 1;
	uncompressed_data_offset                       = 0;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	/* m_value < 0
	 */
	decoder->number_of_literals                    = 4;
	decoder->number_of_lmd_values                  = 1;
	decoder->l_value_decoder_table[ 0 ].value_base = 1;
	decoder->m_value_decoder_table[ 0 ].value_base = -1;
	uncompressed_data_offset                       = 0;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	/* m_value > remaining_uncompressed_data_size
	 */
	decoder->l_value_decoder_table[ 0 ].value_base = 1;
	decoder->m_value_decoder_table[ 0 ].value_base = 10;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          4,
	          &uncompressed_data_offset,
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

	/* d_value < 0 (safe_d_value == 0 on first tuple leaves d_value == -1)
	 */
	decoder->l_value_decoder_table[ 0 ].value_base = 1;
	decoder->m_value_decoder_table[ 0 ].value_base = 1;
	decoder->d_value_decoder_table[ 0 ].value_base = 0;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	/* d_value > safe_uncompressed_data_offset
	 */
	decoder->l_value_decoder_table[ 0 ].value_base = 1;
	decoder->m_value_decoder_table[ 0 ].value_base = 1;
	decoder->d_value_decoder_table[ 0 ].value_base = 5;

	result = libfmos_lzfse_read_lmd_values(
	          decoder,
	          bit_stream,
	          literal_values,
	          uncompressed_data,
	          64,
	          &uncompressed_data_offset,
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

	/* Clean up
	 */
	result = libfmos_lzfse_bit_stream_free(
	          &bit_stream,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfmos_lzfse_decoder_free(
	          &decoder,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 uncompressed_data );

	uncompressed_data = NULL;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( uncompressed_data != NULL )
	{
		memory_free(
		 uncompressed_data );
	}
	if( bit_stream != NULL )
	{
		libfmos_lzfse_bit_stream_free(
		 &bit_stream,
		 NULL );
	}
	if( decoder != NULL )
	{
		libfmos_lzfse_decoder_free(
		 &decoder,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFMOS_DLL_IMPORT ) */

/* Tests the libfmos_lzfse_decompress function
 * Returns 1 if successful or 0 if not
 */
int fmos_test_lzfse_decompress(
     void )
{
	uint8_t v1_stream[ 790 ];
	uint8_t expected_v1_data[ 8 ]       = { 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A' };
	uint8_t expected_lzvn_data[ 300 ];
	uint8_t unsupported_marker_data[ 4 ] = { 'b', 'v', 'x', '?' };
	uint8_t short_uncomp_size_data[ 6 ]  = { 'b', 'v', 'x', '-', 0x01, 0x00 };
	uint8_t short_lzvn_size_data[ 10 ]   = { 'b', 'v', 'x', 'n', 0x04, 0x00, 0x00, 0x00, 0x01, 0x00 };
	uint8_t oob_uncomp_block_data[ 12 ]  = { 'b', 'v', 'x', '-', 0x20, 0x00, 0x00, 0x00, 0x41, 0x42, 0x43, 0x44 };
	uint8_t oob_uncomp_offset_data[ 12 ] = { 'b', 'v', 'x', '-', 0x08, 0x00, 0x00, 0x00, 0x41, 0x42, 0x43, 0x44 };
	uint8_t oob_lzvn_block_data[ 14 ]    = { 'b', 'v', 'x', 'n', 0x04, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00 };
	uint8_t oob_lzvn_offset_data[ 14 ]   = { 'b', 'v', 'x', 'n', 0x04, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00 };
	uint8_t bad_lzvn_payload_data[ 13 ]  = { 'b', 'v', 'x', 'n', 0x04, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x70 };
	uint8_t two_uncomp_blocks_data[ 24 ] = {
		'b', 'v', 'x', '-', 0x04, 0x00, 0x00, 0x00, 'A', 'B', 'C', 'D',
		'b', 'v', 'x', '-', 0x04, 0x00, 0x00, 0x00, 'E', 'F', 'G', 'H' };

	libcerror_error_t *error             = NULL;
	uint8_t *uncompressed_data           = NULL;
	size_t uncompressed_data_size        = 0;
	int result                           = 0;

#if defined( HAVE_FMOS_TEST_MEMORY )
	int number_of_malloc_fail_tests      = 1;
	int number_of_memcpy_fail_tests      = 1;
	int number_of_memset_fail_tests      = 1;
	int test_number                      = 0;
#endif

	/* Initialize test
	 */
	if( memory_set(
	     expected_lzvn_data,
	     0,
	     300 ) == NULL )
	{
		goto on_error;
	}
	result = fmos_test_lzfse_initialize_v1_stream(
	          v1_stream );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	uncompressed_data = (uint8_t *) memory_allocate(
	                                 sizeof( uint8_t ) * 4097 );

	FMOS_TEST_ASSERT_IS_NOT_NULL(
	 "uncompressed_data",
	 uncompressed_data );

	/* Test regular cases - uncompressed block (bvx-) with end-of-stream marker
	 */
	uncompressed_data_size = 4096;

	result = libfmos_lzfse_decompress(
	          fmos_test_lzfse_compressed_data1,
	          39,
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
	 (size_t) 27 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          fmos_test_lzfse_uncompressed_data1,
	          27 );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test regular cases - LZVN compressed block (bvxn)
	 */
	uncompressed_data_size = 4096;

	result = libfmos_lzfse_decompress(
	          fmos_test_lzfse_compressed_data2,
	          34,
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
	 (size_t) 300 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          expected_lzvn_data,
	          300 );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test regular cases - compressed v1 block (bvx1)
	 */
	uncompressed_data_size = 4096;

	result = libfmos_lzfse_decompress(
	          v1_stream,
	          790,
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
	 (size_t) 8 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          expected_v1_data,
	          8 );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test regular cases - compressed v2 block (bvx2), exact buffer size
	 */
	uncompressed_data_size = 4096;

	result = libfmos_lzfse_decompress(
	          fmos_test_lzfse_compressed_data3,
	          219,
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
	 (size_t) 4096 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          fmos_test_lzfse_uncompressed_data3,
	          4096 );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test regular cases - compressed v2 block (bvx2) reaching end-of-stream marker
	 */
	uncompressed_data_size = 4097;

	result = libfmos_lzfse_decompress(
	          fmos_test_lzfse_compressed_data3,
	          219,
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
	 (size_t) 4096 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases - uncompressed block without end-of-stream marker
	 */
	uncompressed_data_size = 4096;

	result = libfmos_lzfse_decompress(
	          fmos_test_lzfse_compressed_data1,
	          35,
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
	 (size_t) 27 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	uncompressed_data_size = 4096;

	result = libfmos_lzfse_decompress(
	          NULL,
	          219,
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

	result = libfmos_lzfse_decompress(
	          fmos_test_lzfse_compressed_data3,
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

	result = libfmos_lzfse_decompress(
	          fmos_test_lzfse_compressed_data3,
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

	result = libfmos_lzfse_decompress(
	          fmos_test_lzfse_compressed_data3,
	          219,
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

	result = libfmos_lzfse_decompress(
	          fmos_test_lzfse_compressed_data3,
	          219,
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

	result = libfmos_lzfse_decompress(
	          fmos_test_lzfse_compressed_data3,
	          219,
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

	/* Test error cases - truncated trailing block marker (37 bytes instead of 39)
	 */
	uncompressed_data_size = 4096;

	result = libfmos_lzfse_decompress(
	          fmos_test_lzfse_compressed_data1,
	          37,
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

	/* Test error cases - unsupported block marker
	 */
	result = libfmos_lzfse_decompress(
	          unsupported_marker_data,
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

	/* Test error cases - truncated uncompressed block size
	 */
	result = libfmos_lzfse_decompress(
	          short_uncomp_size_data,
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

	/* Test error cases - truncated v1 header
	 */
	result = libfmos_lzfse_decompress(
	          v1_stream,
	          12,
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

	/* Test error cases - truncated v2 header
	 */
	result = libfmos_lzfse_decompress(
	          fmos_test_lzfse_compressed_data3,
	          12,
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

	/* Test error cases - truncated LZVN compressed block size
	 */
	result = libfmos_lzfse_decompress(
	          short_lzvn_size_data,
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

	/* Test error cases - uncompressed block size exceeds uncompressed data size
	 */
	uncompressed_data_size = 10;

	result = libfmos_lzfse_decompress(
	          fmos_test_lzfse_compressed_data1,
	          39,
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

	uncompressed_data_size = 6;

	result = libfmos_lzfse_decompress(
	          two_uncomp_blocks_data,
	          24,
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

	/* Test error cases - uncompressed block size exceeds compressed data size
	 */
	uncompressed_data_size = 4096;

	result = libfmos_lzfse_decompress(
	          oob_uncomp_block_data,
	          12,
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

	result = libfmos_lzfse_decompress(
	          oob_uncomp_offset_data,
	          12,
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

	/* Test error cases - v1 block with invalid literal, L, M, D frequency tables and truncated payload
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( v1_stream[ 50 + ( ( 104 + 0x41 ) * 2 ) ] ),
	 1025 );

	result = libfmos_lzfse_decompress(
	          v1_stream,
	          790,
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

	byte_stream_copy_from_uint16_little_endian(
	 &( v1_stream[ 50 + ( ( 104 + 0x41 ) * 2 ) ] ),
	 1024 );

	byte_stream_copy_from_uint16_little_endian(
	 &( v1_stream[ 50 + ( 4 * 2 ) ] ),
	 65 );

	result = libfmos_lzfse_decompress(
	          v1_stream,
	          790,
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

	byte_stream_copy_from_uint16_little_endian(
	 &( v1_stream[ 50 + ( 4 * 2 ) ] ),
	 64 );

	byte_stream_copy_from_uint16_little_endian(
	 &( v1_stream[ 50 + ( ( 20 + 4 ) * 2 ) ] ),
	 65 );

	result = libfmos_lzfse_decompress(
	          v1_stream,
	          790,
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

	byte_stream_copy_from_uint16_little_endian(
	 &( v1_stream[ 50 + ( ( 20 + 4 ) * 2 ) ] ),
	 64 );

	byte_stream_copy_from_uint16_little_endian(
	 &( v1_stream[ 50 + ( ( 40 + 2 ) * 2 ) ] ),
	 257 );

	result = libfmos_lzfse_decompress(
	          v1_stream,
	          790,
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

	byte_stream_copy_from_uint16_little_endian(
	 &( v1_stream[ 50 + ( ( 40 + 2 ) * 2 ) ] ),
	 256 );

	result = libfmos_lzfse_decompress(
	          v1_stream,
	          774,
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

	/* Test error cases - crafted v1 block with number_of_literals < l_value (CWE-908 regression)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( v1_stream[ 12 ] ),
	 0 );

	uncompressed_data_size = 4096;

	result = libfmos_lzfse_decompress(
	          v1_stream,
	          790,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( v1_stream[ 12 ] ),
	 2 );

	uncompressed_data_size = 4096;

	result = libfmos_lzfse_decompress(
	          v1_stream,
	          790,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( v1_stream[ 12 ] ),
	 4 );

	/* Test error cases - LZVN block size out of bounds and invalid LZVN data
	 */
	result = libfmos_lzfse_decompress(
	          oob_lzvn_block_data,
	          14,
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

	result = libfmos_lzfse_decompress(
	          oob_lzvn_offset_data,
	          14,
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

	result = libfmos_lzfse_decompress(
	          bad_lzvn_payload_data,
	          13,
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
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libfmos_lzfse_decompress with memset failing
		 */
		uncompressed_data_size = 4096;

		fmos_test_memset_attempts_before_fail = test_number;

		result = libfmos_lzfse_decompress(
		          fmos_test_lzfse_compressed_data1,
		          39,
		          uncompressed_data,
		          &uncompressed_data_size,
		          &error );

		if( fmos_test_memset_attempts_before_fail != -1 )
		{
			fmos_test_memset_attempts_before_fail = -1;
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
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libfmos_lzfse_decompress uncompressed block with memcpy failing
		 */
		uncompressed_data_size = 4096;

		fmos_test_memcpy_attempts_before_fail = test_number;

		result = libfmos_lzfse_decompress(
		          fmos_test_lzfse_compressed_data1,
		          39,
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
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfmos_lzfse_decompress v1 block with malloc failing
		 */
		uncompressed_data_size = 4096;

		fmos_test_malloc_attempts_before_fail = test_number;

		result = libfmos_lzfse_decompress(
		          v1_stream,
		          790,
		          uncompressed_data,
		          &uncompressed_data_size,
		          &error );

		if( fmos_test_malloc_attempts_before_fail != -1 )
		{
			fmos_test_malloc_attempts_before_fail = -1;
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
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfmos_lzfse_decompress v2 block with malloc failing
		 */
		uncompressed_data_size = 4096;

		fmos_test_malloc_attempts_before_fail = test_number;

		result = libfmos_lzfse_decompress(
		          fmos_test_lzfse_compressed_data3,
		          219,
		          uncompressed_data,
		          &uncompressed_data_size,
		          &error );

		if( fmos_test_malloc_attempts_before_fail != -1 )
		{
			fmos_test_malloc_attempts_before_fail = -1;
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

	/* Clean up
	 */
	memory_free(
	 uncompressed_data );

	uncompressed_data = NULL;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( uncompressed_data != NULL )
	{
		memory_free(
		 uncompressed_data );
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

#if defined( HAVE_DEBUG_OUTPUT ) && defined( FMOS_TEST_LZFSE_VERBOSE )
	libcnotify_verbose_set(
	 1 );
	libcnotify_stream_set(
	 stderr,
	 NULL );
#endif

#if defined( __GNUC__ ) && !defined( LIBFMOS_DLL_IMPORT )

	FMOS_TEST_RUN(
	 "libfmos_lzfse_build_decoder_table",
	 fmos_test_lzfse_build_decoder_table );

	FMOS_TEST_RUN(
	 "libfmos_lzfse_build_value_decoder_table",
	 fmos_test_lzfse_build_value_decoder_table );

	FMOS_TEST_RUN(
	 "libfmos_lzfse_read_block_v1_header",
	 fmos_test_lzfse_read_block_v1_header );

	FMOS_TEST_RUN(
	 "libfmos_lzfse_read_block_v2_header",
	 fmos_test_lzfse_read_block_v2_header );

	FMOS_TEST_RUN(
	 "libfmos_lzfse_read_compressed_frequency_table",
	 fmos_test_lzfse_read_compressed_frequency_table );

	FMOS_TEST_RUN(
	 "libfmos_lzfse_read_block",
	 fmos_test_lzfse_read_block );

	FMOS_TEST_RUN(
	 "libfmos_lzfse_read_literal_values",
	 fmos_test_lzfse_read_literal_values );

	FMOS_TEST_RUN(
	 "libfmos_lzfse_read_lmd_values",
	 fmos_test_lzfse_read_lmd_values );

#endif /* defined( __GNUC__ ) && !defined( LIBFMOS_DLL_IMPORT ) */

	FMOS_TEST_RUN(
	 "libfmos_lzfse_decompress",
	 fmos_test_lzfse_decompress );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

