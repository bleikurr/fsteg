#ifndef __FSTEG_CRC_HPP
#define __FSTEG_CRC_HPP

#include <cstdint>
#include <span>

namespace fsteg::crc {

class CRC {
private:
  static uint32_t crc_table[256];
  static bool initialized;
  static void make_crc_table();

public:
  static uint32_t calculate(std::span<uint8_t> data);
};

} // namespace fsteg::crc
#endif
