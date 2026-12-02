// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The driver-canopen-client authors
/**
 * @file exact_hook_non_class.cpp
 * @brief Must NOT compile: `detail::ExactHook` matches hooks of a port class only, so a non-class
 * "port" is rejected by its constraint (handbook KB-CPP20-005).
 *
 * EXPECT: ExactHook
 */
#include "canopen_client_detail.hpp"

int main() {
  return sizeof(canopen_client::detail::ExactHook<int, bool() noexcept>*) > 0U ? 0 : 1;
}
