// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
/**
 * @file receive_wrong_parameters.cpp
 * @brief Must NOT compile: a `Receive` hook with the wrong parameters is a mistake, not "no hook"
 * (handbook KB-CPP20-007).
 *
 * EXPECT: the hooks must be
 */
#include "canopen_client.hpp"

class WrongHookPort : public canopen_client::CanInterface<WrongHookPort> {
public:
  bool EnsureInitialized() noexcept {
    return true;
  }
  bool Send(const canopen_client::CanFrame& frame) noexcept {
    static_cast<void>(frame);
    return true;
  }
  uint32_t NowUs() noexcept {
    return 0U;
  }
  canopen_client::RxStatus Receive(canopen_client::CanFrame& frame) noexcept {
    static_cast<void>(frame);
    return {};
  }
};

int main() {
  WrongHookPort port;
  canopen_client::Client<WrongHookPort> client(port);
  return static_cast<int>(client.EnsureInitialized().error);
}
