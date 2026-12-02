/*
 * Memory allocation functions for testing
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

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && !defined( __clang__ ) && !defined( __CYGWIN__ ) && !defined( __SANITIZE_ADDRESS__ )
#define __USE_GNU
#include <dlfcn.h>
#undef __USE_GNU
#endif

#include "fmos_test_memory.h"

#if defined( HAVE_FMOS_TEST_MEMORY )

static void *(*fmos_test_real_malloc)(size_t)                       = NULL;
static void *(*fmos_test_real_realloc)(void *, size_t)              = NULL;

#if defined( OPTIMIZATION_DISABLED )
static void *(*fmos_test_real_memcpy)(void *, const void *, size_t) = NULL;
static void *(*fmos_test_real_memset)(void *, int, size_t)          = NULL;
#endif

int fmos_test_malloc_attempts_before_fail                           = -1;
int fmos_test_memcpy_attempts_before_fail                           = -1;
int fmos_test_memset_attempts_before_fail                           = -1;
int fmos_test_realloc_attempts_before_fail                          = -1;

/* Custom malloc for testing memory error cases
 * Note this function might fail if compiled with optimation
 * Returns a pointer to newly allocated data or NULL
 */
void *malloc(
       size_t size )
{
	void *ptr = NULL;

	if( fmos_test_real_malloc == NULL )
	{
		fmos_test_real_malloc = dlsym(
		                         RTLD_NEXT,
		                         "malloc" );
	}
	if( fmos_test_malloc_attempts_before_fail == 0 )
	{
		fmos_test_malloc_attempts_before_fail = -1;

		return( NULL );
	}
	else if( fmos_test_malloc_attempts_before_fail > 0 )
	{
		fmos_test_malloc_attempts_before_fail--;
	}
	ptr = fmos_test_real_malloc(
	       size );

	return( ptr );
}

#if defined( OPTIMIZATION_DISABLED )

/* Custom memcpy for testing memory error cases
 * Note this function might fail if compiled with optimation and as a shared libary therefore it is disabled by default
 * Returns a pointer to newly allocated data or NULL
 */
void *memcpy(
       void *destination,
       const void *source,
       size_t size )
{
	if( fmos_test_real_memcpy == NULL )
	{
		fmos_test_real_memcpy = dlsym(
		                         RTLD_NEXT,
		                         "memcpy" );
	}
	if( fmos_test_memcpy_attempts_before_fail == 0 )
	{
		fmos_test_memcpy_attempts_before_fail = -1;

		return( NULL );
	}
	else if( fmos_test_memcpy_attempts_before_fail > 0 )
	{
		fmos_test_memcpy_attempts_before_fail--;
	}
	destination = fmos_test_real_memcpy(
	               destination,
	               source,
	               size );

	return( destination );
}

/* Custom memset for testing memory error cases
 * Note this function might fail if compiled with optimation and as a shared libary therefore it is disabled by default
 * Returns a pointer to newly allocated data or NULL
 */
void *memset(
       void *ptr,
       int constant,
       size_t size )
{
	if( fmos_test_real_memset == NULL )
	{
		fmos_test_real_memset = dlsym(
		                         RTLD_NEXT,
		                         "memset" );
	}
	if( fmos_test_memset_attempts_before_fail == 0 )
	{
		fmos_test_memset_attempts_before_fail = -1;

		return( NULL );
	}
	else if( fmos_test_memset_attempts_before_fail > 0 )
	{
		fmos_test_memset_attempts_before_fail--;
	}
	ptr = fmos_test_real_memset(
	       ptr,
	       constant,
	       size );

	return( ptr );
}

#endif /* defined( OPTIMIZATION_DISABLED ) */

/* Custom realloc for testing memory error cases
 * Note this function might fail if compiled with optimation
 * Returns a pointer to reallocated data or NULL
 */
void *realloc(
       void *ptr,
       size_t size )
{
	if( fmos_test_real_realloc == NULL )
	{
		fmos_test_real_realloc = dlsym(
		                          RTLD_NEXT,
		                          "realloc" );
	}
	if( fmos_test_realloc_attempts_before_fail == 0 )
	{
		fmos_test_realloc_attempts_before_fail = -1;

		return( NULL );
	}
	else if( fmos_test_realloc_attempts_before_fail > 0 )
	{
		fmos_test_realloc_attempts_before_fail--;
	}
	ptr = fmos_test_real_realloc(
	       ptr,
	       size );

	return( ptr );
}

#endif /* defined( HAVE_FMOS_TEST_MEMORY ) */
