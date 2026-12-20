#ifndef DECODER_DATAITEM048010DECODER_H
#define DECODER_DATAITEM048010DECODER_H

#include "decoder/IDataItemDecoder.h"

namespace asterix {
namespace decoder {

class DataItem048010Decoder : public IDataItemDecoder {
  public:
    bool decode(core::AsterixStreamReader &reader, core::CategoryRecord &record) override;
};

} // namespace decoder
} // namespace asterix

#endif // DECODER_DATAITEM048010DECODER_H