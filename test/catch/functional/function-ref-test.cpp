#include <catch2/catch_all.hpp>

#include <estd/functional.h>

#include <memory>
#include <type_traits>
#include <utility>

#include "../macro/push.h"

namespace {

int function_ref_add(int a, int b)
{
    return a + b;
}

void function_ref_increment(int& value)
{
    ++value;
}

struct function_ref_counter
{
    int count;

    explicit function_ref_counter(int initial) : count(initial) {}

    int operator()(int step)
    {
        count += step;
        return count;
    }
};

struct function_ref_const_functor
{
    int value;

    int operator()() const { return value; }

    // estd::function_ref uses the actual address even with an overloaded operator&
    function_ref_const_functor* operator&() { return 0; }
};

int function_ref_call(estd::function_ref<int(int)> f, int value)
{
    return f(value);
}

}

TEST_CASE("functional: function_ref", "[functional][function_ref]")
{
    typedef estd::function_ref<int(int, int)> adder_type;

    STATIC_REQUIRE((std::is_trivially_copyable<adder_type>::value));
    STATIC_REQUIRE((sizeof(adder_type) == 2 * sizeof(void*)));
    STATIC_REQUIRE((!std::is_default_constructible<adder_type>::value));
    STATIC_REQUIRE((std::is_constructible<adder_type, int (*)(int, int)>::value));
    STATIC_REQUIRE((!std::is_constructible<adder_type, int>::value));
    STATIC_REQUIRE((!std::is_constructible<adder_type, int (*)(int)>::value));

    SECTION("lambda with capture")
    {
        int total = 1;
        auto add = [&total](int a, int b) { total += a + b; return total; };
        const adder_type f = add;

        REQUIRE(f(2, 3) == 6);
        REQUIRE(f(1, 1) == 8);

        auto mutable_lambda = [total]() mutable { return ++total; };
        estd::function_ref<int()> m = mutable_lambda;
        REQUIRE(m() == 9);
        REQUIRE(m() == 10);
        REQUIRE(total == 8);

        const auto read = [&total] { return total; };
        estd::function_ref<int()> r = read;
        REQUIRE(r() == 8);
    }

    SECTION("temporary lambda")
    {
        int total = 0;
        REQUIRE(function_ref_call([&total](int value) { total += value; return total; }, 4) == 4);
        REQUIRE(total == 4);
    }

    SECTION("function pointer")
    {
        adder_type f = function_ref_add;
        REQUIRE(f(2, 3) == 5);

        adder_type g = &function_ref_add;
        REQUIRE(g(4, 5) == 9);

        int (*pointer)(int, int) = &function_ref_add;
        adder_type h = pointer;
        pointer = 0;
        REQUIRE(h(6, 7) == 13);

        int value = 0;
        estd::function_ref<void(int&)> inc = &function_ref_increment;
        inc(value);
        REQUIRE(value == 1);

        // A void signature discards the callable's return value
        estd::function_ref<void(int, int)> discard = &function_ref_add;
        discard(1, 2);
    }

    SECTION("functor")
    {
        function_ref_counter counter(3);
        estd::function_ref<int(int)> f = counter;

        REQUIRE(f(2) == 5);
        REQUIRE(counter.count == 5);

        function_ref_const_functor value = {7};
        const function_ref_const_functor& const_value = value;
        estd::function_ref<int()> c = const_value;
        REQUIRE(c() == 7);

        estd::function_ref<int()> d = value;
        REQUIRE(d() == 7);
    }

    SECTION("return values")
    {
        auto half = [](int value) { return value; };
        estd::function_ref<double(int)> convert = half;
        REQUIRE(convert(3) == 3.0);

        int value = 4;
        auto get = [&value]() -> int& { return value; };
        estd::function_ref<int&()> reference = get;
        reference() = 9;
        REQUIRE(value == 9);
    }

    SECTION("arguments by reference")
    {
        auto swap = [](int& a, int& b)
        {
            int temp = a;
            a = b;
            b = temp;
        };
        estd::function_ref<void(int&, int&)> f = swap;
        int a = 1;
        int b = 2;
        f(a, b);
        REQUIRE(a == 2);
        REQUIRE(b == 1);

        auto consume = [](std::unique_ptr<int>&& p) { return *p; };
        estd::function_ref<int(std::unique_ptr<int>&&)> move = consume;
        std::unique_ptr<int> p(new int(11));
        REQUIRE(move(std::move(p)) == 11);
    }

    SECTION("copy")
    {
        function_ref_counter counter(0);
        estd::function_ref<int(int)> original = counter;
        estd::function_ref<int(int)> copy = original;
        const estd::function_ref<int(int)> const_copy(original);

        REQUIRE(copy(1) == 1);
        REQUIRE(const_copy(2) == 3);
        REQUIRE(counter.count == 3);

        function_ref_counter other(10);
        estd::function_ref<int(int)> assigned = other;
        assigned = original;
        REQUIRE(assigned(1) == 4);
        REQUIRE(other.count == 10);
    }
}

#include "../macro/pop.h"
