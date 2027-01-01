#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <optional>
#include <span>
#include <vector>

#include "EddystoneParser.hpp"

namespace pet_access::bluetooth {
namespace {

using Bytes = std::vector<uint8_t>;

// The heap copy has exactly the packet size, so AddressSanitizer catches a read one byte past the end.
std::optional<ParsedEddystoneData> parse(const Bytes& packet) {
    const Bytes exact_size(packet.begin(), packet.end());
    return EddystoneParser::parse(std::span<const uint8_t>(exact_size.data(), exact_size.size()));
}

Bytes concat(std::initializer_list<Bytes> parts) {
    Bytes out;
    for (const Bytes& part : parts) {
        out.insert(out.end(), part.begin(), part.end());
    }
    return out;
}

const Bytes FLAGS = {0x02, 0x01, 0x06};
const Bytes EDDYSTONE_UUID_LIST = {0x03, 0x03, 0xAA, 0xFE};

// Service data captured over the air from the real collar on 2026-12-31.
const Bytes UID_SERVICE_DATA = {0x17, 0x16, 0xAA, 0xFE, 0x00, 0xFC, 0xFD, 0xA5, 0x06, 0x93, 0xA4, 0xE2,
                                0x4F, 0xB1, 0xAF, 0xCF, 0xFD, 0xA5, 0x06, 0x93, 0xA4, 0xE2, 0x00, 0x00};
const Bytes TLM_SERVICE_DATA = {
    0x11, 0x16, 0xAA, 0xFE, 0x20, 0x00, 0x0B, 0x9A, 0x19, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03
};

constexpr std::array<uint8_t, 10> COLLAR_NAMESPACE = {0xFD, 0xA5, 0x06, 0x93, 0xA4, 0xE2, 0x4F, 0xB1, 0xAF, 0xCF};
constexpr std::array<uint8_t, 6> COLLAR_INSTANCE = {0xFD, 0xA5, 0x06, 0x93, 0xA4, 0xE2};

// =============================================================================
// Valid frames
// =============================================================================

TEST(EddystoneParserTest, DecodesUidFrameFromRealCollar) {
    const auto result = parse(concat({FLAGS, EDDYSTONE_UUID_LIST, UID_SERVICE_DATA}));

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->frame_type, EddystoneFrameType::UID);
    EXPECT_EQ(result->namespace_id, COLLAR_NAMESPACE);
    EXPECT_EQ(result->instance_id, COLLAR_INSTANCE);
}

TEST(EddystoneParserTest, DecodesTlmFrameFromRealCollar) {
    const auto result = parse(concat({FLAGS, EDDYSTONE_UUID_LIST, TLM_SERVICE_DATA}));

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->frame_type, EddystoneFrameType::TLM);
    EXPECT_EQ(result->battery_mv, 2970);
    EXPECT_FLOAT_EQ(result->temperature_c, 25.0F);
}

TEST(EddystoneParserTest, DecodesNegativeTemperature) {
    Bytes frame = TLM_SERVICE_DATA;
    frame[8] = 0xFF;
    frame[9] = 0x80;

    const auto result = parse(frame);

    ASSERT_TRUE(result.has_value());
    EXPECT_FLOAT_EQ(result->temperature_c, -0.5F);
}

// =============================================================================
// Packets that are not a usable Eddystone frame
// =============================================================================

TEST(EddystoneParserTest, RejectsEmptyPacket) {
    EXPECT_FALSE(parse({}).has_value());
}

TEST(EddystoneParserTest, RejectsPacketWithoutEddystoneData) {
    EXPECT_FALSE(parse(FLAGS).has_value());
}

TEST(EddystoneParserTest, RejectsServiceDataFromAnotherUuid) {
    Bytes frame = UID_SERVICE_DATA;
    frame[2] = 0x42;
    frame[3] = 0x52;
    EXPECT_FALSE(parse(frame).has_value());
}

TEST(EddystoneParserTest, RejectsUidFrameOneByteShort) {
    Bytes frame = UID_SERVICE_DATA;
    frame.pop_back();
    frame[0] -= 1;
    EXPECT_FALSE(parse(frame).has_value());
}

TEST(EddystoneParserTest, RejectsTlmFrameOneByteShort) {
    Bytes frame = TLM_SERVICE_DATA;
    frame.pop_back();
    frame[0] -= 1;
    EXPECT_FALSE(parse(frame).has_value());
}

TEST(EddystoneParserTest, RejectsEncryptedTlmVersion) {
    Bytes frame = TLM_SERVICE_DATA;
    frame[5] = 0x01;
    EXPECT_FALSE(parse(frame).has_value());
}

TEST(EddystoneParserTest, RejectsServiceDataWithUuidOnly) {
    EXPECT_FALSE(parse({0x03, 0x16, 0xAA, 0xFE}).has_value());
}

// Every cut of a valid packet must be rejected without reading past its end.
TEST(EddystoneParserTest, RejectsEveryTruncationOfAValidPacket) {
    const Bytes packet = concat({FLAGS, EDDYSTONE_UUID_LIST, UID_SERVICE_DATA});
    for (size_t size = 0; size < packet.size(); ++size) {
        const Bytes truncated(packet.begin(), packet.begin() + static_cast<std::ptrdiff_t>(size));
        EXPECT_FALSE(parse(truncated).has_value()) << "size " << size;
    }
}

// =============================================================================
// Service data too short to hold its own UUID (AD length below 3)
// =============================================================================

// The structure ends before the UUID does. The bytes after it look like a UID frame but belong to other structures.
TEST(EddystoneParserTest, DoesNotReadUuidBeyondShortServiceData) {
    Bytes frame = UID_SERVICE_DATA;
    frame[0] = 0x02;
    EXPECT_FALSE(parse(frame).has_value());
}

TEST(EddystoneParserTest, DoesNotReadPastPacketEndingInShortServiceData) {
    EXPECT_FALSE(parse({0x01, 0x16}).has_value());
    EXPECT_FALSE(parse({0x02, 0x16, 0xAA}).has_value());
}

TEST(EddystoneParserTest, FindsValidFrameAfterShortServiceData) {
    const auto result = parse(concat({{0x01, 0x16}, UID_SERVICE_DATA}));

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->instance_id, COLLAR_INSTANCE);
}

}  // namespace
}  // namespace pet_access::bluetooth
