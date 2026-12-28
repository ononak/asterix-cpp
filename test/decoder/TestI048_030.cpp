#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat048/Types.h"
#include "core/AsterixStreamReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace asterix::decoder {

TEST(I048030Test, DecodesKnownBytes) {
    const std::array bytes{std::byte{0x03}, std::byte{0x04}, std::byte{0xAA}};
    core::AsterixStreamReader reader{bytes};
    cat048::Cat048Record record;

    ASSERT_TRUE(decodeI048_030(reader, record));
    ASSERT_TRUE(record.warning_error_conditions);
    const std::vector<std::uint8_t> expected{1, 2};
    EXPECT_EQ(record.warning_error_conditions->codes, expected);
    EXPECT_EQ(reader.offset(), 2U);
}

TEST(I048030Test, LeavesRecordUnchangedWhenInputIsTruncated) {
    const std::array bytes{std::byte{0x03}};
    core::AsterixStreamReader reader{bytes};
    cat048::Cat048Record record;
    record.warning_error_conditions.emplace();
    record.warning_error_conditions->codes = {2};

    EXPECT_FALSE(decodeI048_030(reader, record));
    ASSERT_TRUE(record.warning_error_conditions);
    EXPECT_EQ(record.warning_error_conditions->codes, std::vector<std::uint8_t>{2});
}

TEST(I048030Test, EncodesKnownBytes) {
    cat048::WarningErrorConditions conditions;
    conditions.codes = {1, 2, 3};
    std::vector<std::byte> output{std::byte{0xAA}};

    encodeI048_030(conditions, output);

    const std::vector expected{std::byte{0xAA}, std::byte{0x03}, std::byte{0x05}, std::byte{0x06}};
    EXPECT_EQ(output, expected);
}

TEST(I048030Test, RoundTripsCodes) {
    cat048::WarningErrorConditions original;
    original.codes = {1, 2, 3};
    std::vector<std::byte> output;
    encodeI048_030(original, output);

    const std::vector expected{std::byte{0x03}, std::byte{0x05}, std::byte{0x06}};
    EXPECT_EQ(output, expected);

    core::AsterixStreamReader reader{output};
    cat048::Cat048Record decoded;
    ASSERT_TRUE(decodeI048_030(reader, decoded));
    ASSERT_TRUE(decoded.warning_error_conditions);
    EXPECT_EQ(decoded.warning_error_conditions->codes, original.codes);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector<std::byte> reencoded;
    encodeI048_030(*decoded.warning_error_conditions, reencoded);
    EXPECT_EQ(reencoded, output);
}

TEST(I048030Test, RoundTripsLargestDefinedCode) {
    cat048::WarningErrorConditions original;
    original.codes = {37};
    std::vector<std::byte> output;
    encodeI048_030(original, output);

    ASSERT_EQ(output, std::vector{std::byte{0x4A}});
    core::AsterixStreamReader reader{output};
    cat048::Cat048Record decoded;
    ASSERT_TRUE(decodeI048_030(reader, decoded));
    ASSERT_TRUE(decoded.warning_error_conditions);
    EXPECT_EQ(decoded.warning_error_conditions->codes, original.codes);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector<std::byte> reencoded;
    encodeI048_030(*decoded.warning_error_conditions, reencoded);
    EXPECT_EQ(reencoded, output);
}

TEST(I048030Test, LastEncodedOctetHasNoFxWhenTrailingCodeIsSkipped) {
    for (const auto skipped_code : std::array{std::uint8_t{0}, std::uint8_t{38}}) {
        SCOPED_TRACE(static_cast<unsigned int>(skipped_code));
        cat048::WarningErrorConditions conditions;
        conditions.codes = {1, skipped_code};
        std::vector<std::byte> output;

        encodeI048_030(conditions, output);

        ASSERT_FALSE(output.empty());
        EXPECT_EQ(output.back() & std::byte{0x01}, std::byte{0x00});
    }
}

TEST(I048030Test, LeavesOutputUnchangedWhenNoCodesAreEncoded) {
    const std::array<std::vector<std::uint8_t>, 2> code_lists{std::vector<std::uint8_t>{},
                                                              std::vector<std::uint8_t>{0, 38}};
    const std::array<std::vector<std::byte>, 2> initial_outputs{
        std::vector<std::byte>{}, std::vector<std::byte>{std::byte{0x03}}};

    for (const auto &codes : code_lists) {
        for (const auto &initial_output : initial_outputs) {
            cat048::WarningErrorConditions conditions;
            conditions.codes = codes;
            auto output = initial_output;

            encodeI048_030(conditions, output);

            EXPECT_EQ(output, initial_output);
        }
    }
}

} // namespace asterix::decoder
