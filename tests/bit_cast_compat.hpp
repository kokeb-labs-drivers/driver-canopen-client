// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The driver-canopen-client authors
#ifndef KB_TEST_BIT_CAST_COMPAT_HPP
#define KB_TEST_BIT_CAST_COMPAT_HPP
// `std::bit_cast` for the tests, which also build with the declared compiler floor (GCC 10, Clang
// 13): their standard libraries have no `std::bit_cast`, so there the bytes are copied. A test that
// needs the result in a constant expression on those compilers does not use this function.
#include <bit>
#include <cstring>
#include <type_traits>

namespace kb_test_compat {

template <typename To, typename From>
[[nodiscard]] constexpr To BitCast(const From& from) noexcept {
  static_assert(sizeof(To) == sizeof(From), "bit_cast needs two objects of the same size");
  static_assert(std::is_trivially_copyable_v<To> && std::is_trivially_copyable_v<From>);
#if !((defined(__clang__) && (__clang_major__ < 14)) ||                                            \
      (defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)))
  return std::bit_cast<To>(from);
#else
  To to{};
  std::memcpy(&to, &from, sizeof(To));
  return to;
#endif
}

} // namespace kb_test_compat

#endif // KB_TEST_BIT_CAST_COMPAT_HPP
