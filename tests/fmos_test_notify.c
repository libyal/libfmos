/*
 * Library notification functions test program
 *
 * Copyright (C) 2019-2027, Joachim Metz <joachim.metz@gmail.com>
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
#include <types.h>

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define FMOS_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( FMOS_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef FMOS_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fmos_test_libcerror.h"
#include "fmos_test_libfmos.h"
#include "fmos_test_macros.h"
#include "fmos_test_unused.h"

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && !defined( __clang__ ) && !defined( __CYGWIN__ ) && !defined( LIBFMOS_DLL_IMPORT )
#define HAVE_FMOS_TEST_FUNCTION_HOOK	1
#endif

#if defined( HAVE_FMOS_TEST_FUNCTION_HOOK )

static int (*fmos_test_real_fclose)( FILE * ) = NULL;
int fmos_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing error cases
 * Returns 0 if successful or EOF on error
 */
int fclose(
     FILE *stream )
{
	int result = 0;

	if( fmos_test_real_fclose == NULL )
	{
		fmos_test_real_fclose = dlsym(
		                         RTLD_NEXT,
		                         "fclose" );

		if( fmos_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( fmos_test_fclose_attempts_before_fail == 0 )
	{
		fmos_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( fmos_test_fclose_attempts_before_fail > 0 )
	{
		fmos_test_fclose_attempts_before_fail--;
	}
	result = fmos_test_real_fclose(
	          stream );

	return( result );
}

#endif /* defined( HAVE_FMOS_TEST_FUNCTION_HOOK ) */

/* Tests the libfmos_notify_set_verbose function
 * Returns 1 if successful or 0 if not
 */
int fmos_test_notify_set_verbose(
     void )
{
	/* Test invocation of function only
	 */
	libfmos_notify_set_verbose(
	 0 );

	return( 1 );
}

/* Tests the libfmos_notify_set_stream function
 * Returns 1 if successful or 0 if not
 */
int fmos_test_notify_set_stream(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfmos_notify_set_stream(
	          NULL,
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_FMOS_TEST_FUNCTION_HOOK )

	/* Test error cases
	 */
	result = libfmos_notify_stream_open(
	          "notify_stream.log",
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fmos_test_fclose_attempts_before_fail = 0;

	result = libfmos_notify_set_stream(
	          NULL,
	          &error );

	if( fmos_test_fclose_attempts_before_fail != -1 )
	{
		fmos_test_fclose_attempts_before_fail = -1;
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
	/* Close the stream left open by the failed close attempt
	 */
	result = libfmos_notify_stream_close(
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_FMOS_TEST_FUNCTION_HOOK ) */

	return( 1 );

on_error:
#if defined( HAVE_FMOS_TEST_FUNCTION_HOOK )
	fmos_test_fclose_attempts_before_fail = -1;
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfmos_notify_stream_open function
 * Returns 1 if successful or 0 if not
 */
int fmos_test_notify_stream_open(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfmos_notify_stream_open(
	          "notify_stream.log",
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
	result = libfmos_notify_stream_open(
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
	result = libfmos_notify_stream_close(
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	return( 0 );
}

/* Tests the libfmos_notify_stream_close function
 * Returns 1 if successful or 0 if not
 */
int fmos_test_notify_stream_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfmos_notify_stream_close(
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_FMOS_TEST_FUNCTION_HOOK )

	/* Test error cases
	 */
	result = libfmos_notify_stream_open(
	          "notify_stream.log",
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fmos_test_fclose_attempts_before_fail = 0;

	result = libfmos_notify_stream_close(
	          &error );

	if( fmos_test_fclose_attempts_before_fail != -1 )
	{
		fmos_test_fclose_attempts_before_fail = -1;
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
	/* Close the stream left open by the failed close attempt
	 */
	result = libfmos_notify_stream_close(
	          &error );

	FMOS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FMOS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_FMOS_TEST_FUNCTION_HOOK ) */

	return( 1 );

on_error:
#if defined( HAVE_FMOS_TEST_FUNCTION_HOOK )
	fmos_test_fclose_attempts_before_fail = -1;
#endif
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

	FMOS_TEST_RUN(
	 "libfmos_notify_set_verbose",
	 fmos_test_notify_set_verbose );

	FMOS_TEST_RUN(
	 "libfmos_notify_set_stream",
	 fmos_test_notify_set_stream );

	FMOS_TEST_RUN(
	 "libfmos_notify_stream_open",
	 fmos_test_notify_stream_open );

	FMOS_TEST_RUN(
	 "libfmos_notify_stream_close",
	 fmos_test_notify_stream_close );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
