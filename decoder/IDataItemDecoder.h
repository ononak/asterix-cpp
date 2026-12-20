#ifndef DECODER_IDATAITEMDECODER_H
#define DECODER_IDATAITEMDECODER_H

namespace asterix::core {

class AsterixStreamReader;
struct CategoryRecord;

} // namespace asterix::core

namespace asterix {
namespace decoder {

class IDataItemDecoder {
  public:
    virtual ~IDataItemDecoder() = default;
    virtual bool decode(core::AsterixStreamReader &reader, core::CategoryRecord &record) = 0;
};

} // namespace decoder
} // namespace asterix

#endif // DECODER_IDATAITEMDECODER_H
