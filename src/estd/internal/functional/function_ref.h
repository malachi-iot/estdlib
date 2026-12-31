#pragma once

#include "../platform.h"
#include "../raw/memory.h"
#include "../type_traits/is_convertible.h"
#include "../type_traits/is_function.h"
#include "../type_traits/is_member.h"
#include "../utility/declval.h"

#if FEATURE_STD_FUNCTIONAL && (__cplusplus > 202302L || defined(__cpp_lib_function_ref))
#include <functional>
#endif

namespace estd {

#if FEATURE_STD_FUNCTIONAL && defined(__cpp_lib_function_ref)

using std::function_ref;

#else

namespace internal {

template <class R, class From>
struct function_ref_return : integral_constant<bool,
    is_void<R>::value || is_convertible<From, R>::value> {};

template <class Signature, class F, class Enabled = void>
struct function_ref_callable : false_type {};

template <class R, class... Args, class F>
struct function_ref_callable<R(Args...), F,
    decltype(void(std::declval<F&>()(std::declval<Args>()...)))> :
    function_ref_return<R, decltype(std::declval<F&>()(std::declval<Args>()...))> {};

// Free functions and function pointers are stored by value, using a dedicated constructor
template <class F, class Enabled = void>
struct function_ref_pointer : false_type {};

template <class F>
struct function_ref_pointer<F, typename enable_if<is_function<F>::value>::type> : true_type {};

template <class F>
struct function_ref_pointer<F*, typename enable_if<is_function<F>::value>::type> : true_type {};

template <class Self, class Signature, class F>
struct function_ref_accepts
{
    // Preserve constness for invocation; only strip the reference
    typedef typename remove_reference<F>::type type;
    typedef typename remove_cvref<F>::type plain_type;

    static constexpr bool value =
        !is_same<plain_type, Self>::value &&
        !function_ref_pointer<plain_type>::value &&
        !is_member_pointer<plain_type>::value &&
        function_ref_callable<Signature, type>::value;
};

template <class Signature, class F>
struct function_ref_accepts_function : integral_constant<bool,
    is_function<F>::value && function_ref_callable<Signature, F>::value> {};

template <class R, bool discard_result = is_void<R>::value>
struct function_ref_invoke
{
    template <class F, class... Args>
    static R call(F& f, Args&&... args)
    {
        return f(std::forward<Args>(args)...);
    }
};

template <class R>
struct function_ref_invoke<R, true>
{
    template <class F, class... Args>
    static void call(F& f, Args&&... args)
    {
        f(std::forward<Args>(args)...);
    }
};

// Keeps function pointers intact on platforms where they differ from object pointers
union function_ref_target
{
    const void* object;
    void (*function)();
};

} // namespace internal

// Based on the C++26 proposal P0792: https://wg21.link/P0792
template <class Signature>
class function_ref;

// Borrows the callable, which must remain alive for every call through this reference.
template <class R, class... Args>
class function_ref<R(Args...)>
{
    typedef internal::function_ref_target target_type;
    typedef R (*callback_type)(target_type, Args...);

    target_type target_;
    callback_type callback_;

    template <class F>
    static R invoke(target_type target, Args... args)
    {
        F* const f = const_cast<F*>(static_cast<const F*>(target.object));
        return internal::function_ref_invoke<R>::call(*f, std::forward<Args>(args)...);
    }

    template <class F>
    static R invoke_function(target_type target, Args... args)
    {
        F* const f = reinterpret_cast<F*>(target.function);
        return internal::function_ref_invoke<R>::call(*f, std::forward<Args>(args)...);
    }

    static target_type function_target(void (*p)())
    {
        target_type t;
        t.function = p;
        return t;
    }

    static target_type object_target(const void* p)
    {
        target_type t;
        t.object = p;
        return t;
    }

    template <class F>
    using accepts = internal::function_ref_accepts<function_ref, R(Args...), F>;

public:
    function_ref(const function_ref&) = default;
    function_ref& operator=(const function_ref&) = default;

    template <class F, enable_if_t<accepts<F>::value, int> = 0>
    function_ref(F&& f) noexcept :  // NOLINT
        target_(object_target(estd::addressof(f))),
        callback_(&invoke<typename accepts<F>::type>) {}

    template <class F, enable_if_t<internal::function_ref_accepts_function<R(Args...), F>::value, int> = 0>
    function_ref(F* f) noexcept :   // NOLINT
        target_(function_target(reinterpret_cast<void (*)()>(f))),
        callback_(&invoke_function<F>) {}

    R operator()(Args... args) const
    {
        return callback_(target_, std::forward<Args>(args)...);
    }
};

#endif

} // namespace estd
