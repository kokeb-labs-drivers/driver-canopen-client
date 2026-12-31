// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
/**
 * @file test_limits.cpp
 * @brief The profile's mode numbers, the lowest drive object index and the longest download.
 */
#include <array>
#include <cstdint>
#include <span>

#include "rig.hpp"

using canopen_client::Error;
using canopen_client::OperationMode;
using canopen_client_test::Rig;

namespace {

// Modes of operation as CiA 402 numbers them (object 0x6060).
static_assert(static_cast<int8_t>(OperationMode::NoMode) == 0);
static_assert(static_cast<int8_t>(OperationMode::ProfileTorque) == 4);
static_assert(static_cast<int8_t>(OperationMode::CyclicSynchronousTorque) == 10);

// CiA 301 mapping record: index in the high half, then the sub-index, then the length in bits.
static_assert(canopen_client::EncodePdoMapEntry({0x6064U, 0x02U, 0x20U}) == 0x60640220U);

// A drive object is an application object: 0x1000 is the lowest index accepted, in every field.
constexpr bool Accepted(uint16_t control, uint16_t status, uint16_t mode, uint16_t display) {
  canopen_client::DriveObjects o{};
  o.controlword = control;
  o.statusword = status;
  o.mode = mode;
  o.mode_display = display;
  return canopen_client::detail::IsDriveObjects(o);
}
static_assert(Accepted(0x1000U, 0x1000U, 0x1000U, 0x1000U));
static_assert(!Accepted(0x0FFFU, 0x1000U, 0x1000U, 0x1000U));
static_assert(!Accepted(0x1000U, 0x0FFFU, 0x1000U, 0x1000U));
static_assert(!Accepted(0x1000U, 0x1000U, 0x0FFFU, 0x1000U));
static_assert(!Accepted(0x1000U, 0x1000U, 0x1000U, 0x0FFFU));

} // namespace

TEST_CASE("Limits: the longest segmented download is sent, one byte more is refused unsent") {
  Rig rig;
  REQUIRE(rig.started);
  // Seven bytes in each of the most segments a transfer may take, and one more.
  static const std::array<uint8_t, (std::size_t{canopen_client::kMaxSdoSegments} * 7U) + 1U>
      kDownload{};
  const std::span<const uint8_t> all{kDownload};
  const std::size_t mark = rig.Sent();
  CHECK_EQ(rig.client.SdoDownload(5, 0x5FFF, 0, all).error, Error::InvalidArgument);
  CHECK_EQ(rig.Sent(), mark);
  // The node has no such object and aborts: the request itself was accepted.
  CHECK(rig.client.SdoDownload(5, 0x5FFF, 0, all.first(all.size() - 1U)).error !=
        Error::InvalidArgument);
  CHECK(rig.Sent() > mark);
}

TEST_CASE("Limits: an SDO write to a node the heartbeat calls Stopped is refused unsent") {
  Rig rig;
  REQUIRE(rig.started);
  REQUIRE(rig.client.MonitorNode(5, 1'000'000).ok());
  rig.Bus().Inject(canopen_client_test::Frame(0x705, {0x04}), rig.Bus().now_us + 10);
  REQUIRE(rig.client.Poll(1'000).ok());
  const std::size_t mark = rig.Sent();
  CHECK_EQ(rig.client.SdoWriteU8(5, 0x2000, 0, 1).error, Error::NodeState);
  CHECK_EQ(rig.client.SdoWriteU16(5, 0x2000, 0, 1).error, Error::NodeState);
  CHECK_EQ(rig.client.SdoWriteU32(5, 0x2000, 0, 1).error, Error::NodeState);
  CHECK_EQ(rig.Sent(), mark);
}
