#include "cat048/Cat48Record.h"
#include "core/AsterixStreamReader.h"
#include "decoder/DataItem048010Decoder.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>

namespace asterix::decoder {

TEST(DataItem048010DecoderTest, DecodesSacAndSicFromDataSourceIdentifier) {
    const std::array bytes{std::byte{0x05}, std::byte{0x0A}};
    core::AsterixStreamReader reader{bytes};
    cat048::Cat48Record record;
    DataItem048010Decoder decoder;

    EXPECT_TRUE(decoder.decode(reader, record));

    EXPECT_EQ(record.dsi.sac, 0x05);
    EXPECT_EQ(record.dsi.sic, 0x0A);
    EXPECT_EQ(reader.offset(), 2u);
}

} // namespace asterix::decoder
