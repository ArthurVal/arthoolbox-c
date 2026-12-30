#pragma once

#include <cstdio>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

#include "utils/traits.hpp"

namespace utils {

template <class... Args>
auto MakeStringFromFmt(const char *fmt, Args &&...args) -> std::string {
  std::string out;
  out.resize(std::snprintf(nullptr, 0, fmt, std::forward<Args>(args)...));
  std::sprintf(out.data(), fmt, std::forward<Args>(args)...);
  return out;
}

namespace details {

template <class Sink, class T>
using StreamOperatorExists =
    decltype(std::declval<Sink>() << std::declval<T>());

template <class Sink, class T, bool>
struct IsStreamableToImpl : std::false_type {};

template <class Sink, class T>
struct IsStreamableToImpl<Sink, T, true>
    : std::is_same<Sink, decltype(std::declval<Sink>() << std::declval<T>())> {
};

} // namespace details

template <class Sink, class T>
struct IsStreamableTo
    : details::IsStreamableToImpl<
          Sink, T, HasTrait_v<details::StreamOperatorExists, Sink, T>> {};

template <class Sink, class T>
constexpr bool IsStreamableTo_v = IsStreamableTo<Sink, T>::value;

template <class Sink, class T>
constexpr auto TryToStreamTo(Sink &s, T &&value,
                             std::string_view backup = "<?>") -> Sink & {
  if constexpr (IsStreamableTo_v<decltype(s), decltype(value)>) {
    s << std::forward<T>(value);
  } else {
    s << backup;
  }

  return s;
}

template <class Sink, class T>
constexpr auto StreamPtrTo(Sink &s, T const *const ptr) -> Sink & {
  s << (void *)ptr;

  if (ptr != nullptr) {
    s << " -> ";
    TryToStreamTo(s, *ptr);
  }

  return s;
}

template <class T>
struct NamedValue {
  using value_type = T;

  std::string_view name;
  const T &value;
};

#define NVALUE(v) \
  ::utils::NamedValue<std::decay_t<decltype(v)>> { #v, v, }

template <class Sink, class T, class... Others>
constexpr auto FormatTo(Sink &&sink, const NamedValue<T> &nv,
                        const NamedValue<Others> &...others) -> Sink && {
  if constexpr (sizeof...(others) == 0) {
    sink << "\n - " << nv.name << ": " << nv.value;
    return std::forward<Sink>(sink);
  } else {
    return std::forward<Sink>(
        FormatTo(FormatTo(std::forward<Sink>(sink), nv), others...));
  }
}

template <class T, class... Others>
auto ToString(const NamedValue<T> &nv, const NamedValue<Others> &...others)
    -> std::string {
  std::stringstream ss;
  return FormatTo(ss, nv, others...).str();
}

} // namespace utils
