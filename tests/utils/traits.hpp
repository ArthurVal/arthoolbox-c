#pragma once

#include <type_traits>
#include <utility>

namespace utils {

namespace details {

template <class, template <class...> class Trait, class... Args>
struct HasTraitImpl : std::false_type {};

template <template <class...> class Trait, class... Args>
struct HasTraitImpl<std::void_t<Trait<Args...>>, Trait, Args...>
    : std::true_type {};

} // namespace details

/// Returns TRUE when the given type Trait<Args...> is a valid type (SFINAE)
///
/// Use it like this:
///
/// // Create a trait...
/// template <class ...T>
/// using FooFunction = decltype(Foo(std::declval<T>()...));
///
/// // ...Then use HasTrait:
/// static_assert(HasTrait_v<FooFunction, int, float, char>);
/// // -> True if `Foo(int, float, char)` exists
template <template <class...> class Trait, class... Args>
struct HasTrait : details::HasTraitImpl<void, Trait, Args...> {};

template <template <class...> class Trait, class... Args>
constexpr bool HasTrait_v = HasTrait<Trait, Args...>::value;

} // namespace utils
