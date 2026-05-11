#ifndef __FSTEG_CHUNKS_HPP
#define __FSTEG_CHUNKS_HPP

#include <cstdint>
#include <endian.h>
#include <span>
#include <string>
#include <vector>

namespace fsteg::png {
enum ChunkType {
  CHUNKTYPE_IHDR,
  CHUNKTYPE_IDAT,
  CHUNKTYPE_IEND,
  CHUNKTYPE_IOTHER,
  CHUNKTYPE_fsTg
};

typedef struct __attribute__((packed)) {
  int32_t length;
  char type[4];
} ChunkInfo;
constexpr std::size_t CHUNKINFO_SIZE = sizeof(ChunkInfo);

struct __attribute__((packed)) IHDR_data {
  int32_t width;
  int32_t height;
  uint8_t bit_depth;
  uint8_t color_type;
  uint8_t compression_method;
  uint8_t filter_method;
  uint8_t interlace_method;
};

bool is_IHDR(char *data);

bool is_IEND(char *data);

class IHDR {
private:
  int32_t m_width;
  int32_t m_height;
  uint8_t m_bit_depth;
  uint8_t m_color_type;
  uint8_t m_compression_method;
  uint8_t m_filter_method;
  uint8_t m_interlace_method;

public:
  IHDR() = default;
  IHDR(const std::span<uint8_t> &data);
  void print();
};

constexpr uint8_t CHUNK_IHDR_PREFIX[] = {'I', 'H', 'D', 'R'};
constexpr uint8_t CHUNK_IDAT_PREFIX[] = {'I', 'D', 'A', 'T'};
constexpr uint8_t CHUNK_IEND_PREFIX[] = {'I', 'E', 'N', 'D'};
constexpr uint8_t CHUNK_fsTg_PREFIX[] = {'f', 's', 'T', 'g'};

class Chunk {
private:
  uint32_t m_length;
  ChunkType m_type;
  std::string m_stype;
  ChunkInfo m_info;
  std::vector<uint8_t> m_chunk;
  uint32_t m_checksum;
  void recalcuate_checksum();

  Chunk(uint32_t length, ChunkType type, std::string stype, ChunkInfo info,
        std::vector<uint8_t> chunk, uint32_t checksum);

public:
  static Chunk next(std::span<uint8_t> imgbuff);
  static Chunk make_fsTg(const std::vector<uint8_t> &data);

  ChunkType type();
  std::string stype();
  uint32_t length();
  uint32_t chunklen();
  IHDR parse_ihdr();
  uint8_t *data();
  std::span<uint8_t> content();

  void simple_obfuscate_toggle();
};
} // namespace fsteg::png

#endif
