#pragma once

#include "../feature/std.h"
#include "../../cstdint.h"

#ifndef FEATURE_ESTD_STD_RATIO_ALIAS
// Nearly there, not quite ready yet
// https://github.com/malachi-iot/estdlib/issues/231
//#define FEATURE_ESTD_STD_RATIO_ALIAS FEATURE_STD_RATIO
#endif

#if FEATURE_ESTD_STD_RATIO_ALIAS
#include <ratio>
#endif

namespace estd {

#if FEATURE_ESTD_STD_RATIO_ALIAS
using std::ratio;
#else
template<std::intmax_t Num, std::intmax_t Denom = 1>
class ratio;
#endif

namespace detail {

template <class R1, class R2>
struct ratio_add;

template <class R1, class R2>
struct ratio_divide;

template <class R1, class R2>
struct ratio_multiply;

}

#if FEATURE_ESTD_STD_RATIO_ALIAS
using std::ratio_multiply;
using std::ratio_divide;
using std::ratio_add;
#else
template <class R1, class R2>
using ratio_multiply = typename detail::ratio_multiply<R1, R2>::type;

template <class R1, class R2>
using ratio_divide = typename detail::ratio_divide<R1, R2>::type;

template <class R1, class R2>
using ratio_add = typename detail::ratio_add<R1, R2>::type;
#endif

// Forward declaration of si for estd::units to notice
inline namespace si {}

}
