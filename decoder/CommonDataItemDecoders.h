#ifndef DECODER_COMMONDATAITEMDECODERS_H
#define DECODER_COMMONDATAITEMDECODERS_H

#include "model/Types.h"

namespace asterix::core {
class AsterixStreamReader;
}

namespace asterix::decoder {

[[nodiscard]] model::DataSourceIdentifier
decodeDataSourceIdentifier(core::AsterixStreamReader &reader);

} // namespace asterix::decoder

#endif // DECODER_COMMONDATAITEMDECODERS_H
