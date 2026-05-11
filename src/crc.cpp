#include "fsteg/crc.hpp"

namespace fsteg::crc {

uint32_t CRC::crc_table[256] = {0};
bool CRC::initialized = false;

void CRC::make_crc_table() {
  uint32_t c;
  int n, k;

  for (n = 0; n < 256; n++) {
    c = (unsigned long)n;
    for (k = 0; k < 8; k++) {
      if (c & 1)
        c = 0xEDB88320 ^ (c >> 1);
      else
        c = c >> 1;
    }
    crc_table[n] = c;
  }
}

uint32_t CRC::calculate(std::span<uint8_t> data) {
  if (!initialized) {
    make_crc_table();
  }

  uint32_t crc = 0xFFFFFFFF;
  uint32_t c;
  for (std::size_t n = 0; n < data.size(); n++) {
    c = crc_table[(crc ^ data[n]) & 0xFF];
    crc = c ^ (crc >> 8);
  }

  return crc ^ 0xFFFFFFFF;
}

} // namespace fsteg::crc
