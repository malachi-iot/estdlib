#pragma once

#include "../version.h"

// DEBT: More than likely this is an artifact of an old G++, not AVR/SAMD specific
#if !defined(__AVR__) //&& !defined(__SAMD21G18A__)
#define FEATURE_STD_NEW 1
#endif

// some platforms have c++98 onward but don't have STL headers.  Explicitly state when we *do*
// have them
// DEBT: May be better to only exclude this for platforms we tag as NOT having it, since those seem to (fortunately)
// be in the minority (i.e. AVR)
#if !defined(ARDUINO) || \
    FEATURE_STD

#define FEATURE_STD_ALGORITHM 1
#define FEATURE_STD_ATOMIC 1
#define FEATURE_STD_ARRAY 1
#define FEATURE_STD_CSTDDEF 1
#define FEATURE_STD_CSTDLIB 1
#define FEATURE_STD_CERRNO 1
#define FEATURE_STD_CMATH 1
#define FEATURE_STD_EXCEPTION 1

#if __ADSPBLACKFIN__
#define FEATURE_STD_CLIMITS 1
#endif

#if __cplusplus >= 201103L
// https://stackoverflow.com/questions/13642827/cstdint-vs-stdint-h indicates it's a c++11 feature, as
// corroborated by https://en.cppreference.com/w/cpp/types/integer.  stackoverflow also indicates it's
// not present in VC2008, but hopefully now years later it is in VC
#define FEATURE_STD_CSTDINT 1
#define FEATURE_STD_CASSERT 1
#define FEATURE_STD_CHRONO 1
#define FEATURE_STD_FUNCTIONAL 1
#define FEATURE_STD_INITIALIZER_LIST 1
#define FEATURE_STD_RATIO 1
#define FEATURE_STD_SYSTEM_ERROR 1
#define FEATURE_STD_TYPE_TRAITS 1

// <cstddef> brings in the library's config macros
#if defined(__has_include)
#if __has_include(<cstddef>)
#include <cstddef>
#endif
#endif

// __STDCPP_THREADS__ alone misses GCC < 11 and misreports clang on bare metal, so trust libstdc++'s own flag
#if defined(__GLIBCXX__) ? defined(_GLIBCXX_HAS_GTHREADS) : defined(__STDCPP_THREADS__)
#define FEATURE_STD_MUTEX 1
#define FEATURE_STD_THREAD 1
#endif
#endif  // end C++11

#if __cplusplus >= 201703L
#define FEATURE_STD_CHARCONV 1
#define FEATURE_STD_OPTIONAL 1
// __cpp_lib_string_view is less interesting for us because GCC defines that in <string_view> itself, leading
// us to a chicken-and-the-egg decision
#define FEATURE_STD_STRING_VIEW 1
#endif

#if __cplusplus >= 202002L || __cpp_lib_span
#define FEATURE_STD_SPAN 1
#endif

#define FEATURE_STD_ITERATOR 1
#define FEATURE_STD_MEMORY 1
#define FEATURE_STD_OSTREAM 1
#define FEATURE_STD_STRING 1
#define FEATURE_STD_UTILITY 1

#endif

#if __STDC_VERSION__ >= 199901L || __cplusplus >= 201103L
#define FEATURE_STD_INTTYPES 1
#endif
