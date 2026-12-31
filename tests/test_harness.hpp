// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
/**
 * @file test_harness.hpp
 * @brief A dependency-free test registry and check macros for the host tests.
 *
 * Built with -fno-exceptions -fno-rtti like the firmware, so it uses plain function pointers and a
 * fixed table.
 */
#ifndef CANOPEN_CLIENT_TEST_HARNESS_HPP
#define CANOPEN_CLIENT_TEST_HARNESS_HPP

#include "bit_cast_compat.hpp"
#include <bit>
#include <cstdint>
#include <cstdio>

namespace ut {

/// An enumeration value that is not an enumerator, made without a cast the analyser can see through
/// (the tests pass such values to prove the driver refuses them).
template <typename E>
E RawEnum(uint8_t raw) {
  static_assert(sizeof(E) == sizeof(uint8_t));
  return kb_test_compat::BitCast<E>(raw);
}

using TestFn = void (*)();

struct TestCase {
  const char* name;
  TestFn fn;
};

inline constexpr int kMaxTests = 256;

struct Registry {
  TestCase tests[kMaxTests]{};
  int count = 0;
  int failures = 0;
};

inline Registry& GetRegistry() {
  static Registry registry{};
  return registry;
}

struct Registrar {
  Registrar(const char* name, TestFn fn) {
    Registry& r = GetRegistry();
    if (r.count < kMaxTests) {
      r.tests[r.count++] = {name, fn};
    }
  }
};

/// Only the first failures are printed: a check inside a long sweep can fail very often, and ctest
/// holds the whole output in memory.
inline constexpr int kMaxPrintedFailures = 100;

inline void ReportFailure(const char* file, int line, const char* what) {
  if (++GetRegistry().failures <= kMaxPrintedFailures) {
    std::printf("    FAIL %s:%d: %s\n", file, line, what);
  }
}

inline void ReportFailureValues(const char* file, int line, const char* what, long long a,
                                long long b) {
  if (++GetRegistry().failures <= kMaxPrintedFailures) {
    std::printf("    FAIL %s:%d: %s (%lld vs %lld)\n", file, line, what, a, b);
  }
}

} // namespace ut

#define UT_CONCAT2(a, b) a##b
#define UT_CONCAT(a, b) UT_CONCAT2(a, b)

/// Define a test case.
#define TEST_CASE(name)                                                                            \
  static void UT_CONCAT(ut_fn_, __LINE__)();                                                       \
  static const ::ut::Registrar UT_CONCAT(ut_reg_, __LINE__)(name, &UT_CONCAT(ut_fn_, __LINE__));   \
  static void UT_CONCAT(ut_fn_, __LINE__)()

/// Non-fatal check.
#define CHECK(cond)                                                                                \
  do {                                                                                             \
    const bool ut_ok = static_cast<bool>(cond); /* one name, so `a || b` is not rewritten */       \
    if (!ut_ok) {                                                                                  \
      ::ut::ReportFailure(__FILE__, __LINE__, #cond);                                              \
    }                                                                                              \
  } while (0)

/// Non-fatal equality check of two integral or enum values.
#define CHECK_EQ(a, b)                                                                             \
  do {                                                                                             \
    const auto ut_a = (a);                                                                         \
    const auto ut_b = (b);                                                                         \
    if (!(ut_a == ut_b)) {                                                                         \
      ::ut::ReportFailureValues(__FILE__, __LINE__, #a " == " #b, static_cast<long long>(ut_a),    \
                                static_cast<long long>(ut_b));                                     \
    }                                                                                              \
  } while (0)

/// Fatal check: stop the current test case.
#define REQUIRE(cond)                                                                              \
  do {                                                                                             \
    if (!(cond)) {                                                                                 \
      ::ut::ReportFailure(__FILE__, __LINE__, #cond);                                              \
      return;                                                                                      \
    }                                                                                              \
  } while (0)

#endif // CANOPEN_CLIENT_TEST_HARNESS_HPP
