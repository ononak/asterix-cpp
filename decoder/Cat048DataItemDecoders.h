#ifndef DECODER_CAT048DATAITEMDECODERS_H
#define DECODER_CAT048DATAITEMDECODERS_H

namespace asterix::core {
class AsterixStreamReader;
}

namespace asterix::cat048 {
struct Cat48Record;
}

namespace asterix::decoder {

[[nodiscard]] bool decodeI048_010(core::AsterixStreamReader &reader, cat048::Cat48Record &record);
[[nodiscard]] bool decodeI048_020(core::AsterixStreamReader &reader, cat048::Cat48Record &record);

} // namespace asterix::decoder

#endif // DECODER_CAT048DATAITEMDECODERS_H
