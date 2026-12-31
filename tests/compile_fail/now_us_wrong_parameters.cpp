// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
/**
 * @file now_us_wrong_parameters.cpp
 * @brief Must NOT compile: a `NowUs` hook with the wrong parameters is a mistake, not "no hook"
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
  canopen_client::RxStatus Receive(canopen_client::CanFrame& frame, uint32_t timeout_us) noexcept {
    static_cast<void>(frame);
    static_cast<void>(timeout_us);
    return {};
  }
  uint32_t NowUs(int channel) noexcept {
    return static_cast<uint32_t>(channel);
  }
};

int main() {
  WrongHookPort port;
  canopen_client::Client<WrongHookPort> client(port);
  return static_cast<int>(client.EnsureInitialized().error);
}
