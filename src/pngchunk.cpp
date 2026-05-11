#include "fsteg/pngchunk.hpp"
#include "fsteg/crc.hpp"

#include <algorithm>
#include <endian.h>
#include <iostream>

#include "fsteg/log.hpp"

namespace fsteg::png {
bool is_IHDR(char *data) {
  constexpr std::size_t len = sizeof(CHUNK_IHDR_PREFIX);
  return std::ranges::equal(data, data + len, CHUNK_IHDR_PREFIX,
                            CHUNK_IHDR_PREFIX + len);
}

bool is_IDAT(char *data) {
  constexpr std::size_t len = sizeof(CHUNK_IDAT_PREFIX);
  return std::ranges::equal(data, data + len, CHUNK_IDAT_PREFIX,
                            CHUNK_IDAT_PREFIX + len);
}

bool is_IEND(char *data) {
  constexpr std::size_t len = sizeof(CHUNK_IEND_PREFIX);
  return std::ranges::equal(data, data + len, CHUNK_IEND_PREFIX,
                            CHUNK_IEND_PREFIX + len);
}

bool is_fsTg(char *data) {
  constexpr std::size_t len = sizeof(CHUNK_fsTg_PREFIX);
  return std::ranges::equal(data, data + len, CHUNK_fsTg_PREFIX,
                            CHUNK_fsTg_PREFIX + len);
}

Chunk::Chunk(uint32_t length, ChunkType type, std::string stype, ChunkInfo info,
             std::vector<uint8_t> chunk, uint32_t checksum)
    : m_length(length), m_type(type), m_stype(stype), m_info(info),
      m_chunk(std::move(chunk)), m_checksum(checksum) {}

Chunk Chunk::next(std::span<uint8_t> imgbuff) {
  uint8_t *data = imgbuff.data();
  ChunkInfo ci{};
  ci = *(reinterpret_cast<ChunkInfo *>(data));
  uint32_t length = be32toh(ci.length);
  uint32_t chunksize = sizeof(ci) + length + sizeof(uint32_t);

  std::vector<uint8_t> chunk(chunksize);
  std::copy(data, data + chunksize, chunk.begin());
  ChunkType type = CHUNKTYPE_IOTHER;
  std::string stype(ci.type, 4);
  if (is_IHDR(ci.type)) {
    type = CHUNKTYPE_IHDR;
  } else if (is_IDAT(ci.type)) {
    type = CHUNKTYPE_IDAT;
  } else if (is_IEND(ci.type)) {
    type = CHUNKTYPE_IEND;
  } else if (is_fsTg(ci.type)) {
    type = CHUNKTYPE_fsTg;
  }
  uint32_t checksum =
      be32toh(*(reinterpret_cast<uint32_t *>(data + CHUNKINFO_SIZE + length)));

  uint32_t calculated_checksum =
      crc::CRC::calculate(imgbuff.subspan(4, 4 + length));

  if (checksum != calculated_checksum) {
    log::error << checksum << ", calculated: " << calculated_checksum << " -- ";
    log::error << "Checksum mismatch found in chunk\n";
  }

  return Chunk(length, type, stype, ci, std::move(chunk), checksum);
}

Chunk Chunk::make_fsTg(const std::vector<uint8_t> &data) {
  uint32_t length = data.size();
  ChunkType type = CHUNKTYPE_fsTg;
  std::string stype = "fsTg";
  ChunkInfo ci =
      ChunkInfo{.length = htobe32(length), .type = {'f', 's', 'T', 'g'}};
  auto p_ci = reinterpret_cast<uint8_t *>(&ci);

  std::vector<uint8_t> chunk(sizeof(ci) + length + sizeof(uint32_t));

  std::copy(p_ci, p_ci + sizeof(ci), chunk.begin());
  std::copy(data.begin(), data.end(), chunk.begin() + sizeof(ci));

  uint32_t checksum =
      crc::CRC::calculate(std::span(chunk).subspan(4, 4 + length));
  uint32_t be32_checksum = htobe32(checksum);
  auto p_checksum = reinterpret_cast<uint8_t *>(&be32_checksum);

  std::copy(p_checksum, p_checksum + sizeof(checksum),
            chunk.begin() + sizeof(ci) + length);

  return Chunk(length, type, stype, ci, std::move(chunk), checksum);
}

ChunkType Chunk::type() { return m_type; }
std::string Chunk::stype() { return m_stype; }

uint32_t Chunk::length() { return m_length; }
uint32_t Chunk::chunklen() {
  return CHUNKINFO_SIZE + m_length + sizeof(m_checksum);
}

uint8_t *Chunk::data() { return m_chunk.data(); }

std::span<uint8_t> Chunk::content() {
  return std::span(m_chunk).subspan(sizeof(m_info), m_length);
}

void Chunk::recalcuate_checksum() {
  m_checksum = crc::CRC::calculate(std::span(m_chunk).subspan(4, 4 + m_length));
  uint32_t be32_checksum = htobe32(m_checksum);
  auto p_checksum = reinterpret_cast<uint8_t *>(&be32_checksum);

  std::copy(p_checksum, p_checksum + sizeof(be32_checksum),
            m_chunk.begin() + sizeof(m_info) + m_length);
}

constexpr uint8_t SIMPLE_OBFUSCATE_KEY = 0xAC;
void Chunk::simple_obfuscate_toggle() {
  auto start = std::next(m_chunk.begin(), 8);
  auto end = std::next(start, m_length);

  for (auto it = start; it != end; ++it) {
    *it ^= SIMPLE_OBFUSCATE_KEY;
  }

  recalcuate_checksum();
}

IHDR Chunk::parse_ihdr() { return IHDR(std::span(m_chunk).subspan(0, 8)); }

IHDR::IHDR(const std::span<uint8_t> &data) {
  struct IHDR_data *hdr = reinterpret_cast<struct IHDR_data *>(data.data());
  m_width = be32toh(hdr->width);
  m_height = be32toh(hdr->height);
  m_bit_depth = hdr->bit_depth;
  m_color_type = hdr->color_type;
  m_compression_method = hdr->compression_method;
  m_filter_method = hdr->filter_method;
  m_interlace_method = hdr->interlace_method;
}

void IHDR::print() {
  log::verbose << "Width: " << m_width << ", Height: " << m_height << std::endl;

  log::verbose << "Bit depth: " << static_cast<int>(m_bit_depth)
               << ", Color type: " << static_cast<int>(m_color_type)
               << std::endl;

  log::verbose << "Compression method: "
               << static_cast<int>(m_compression_method)
               << ", Filter method: " << static_cast<int>(m_filter_method)
               << ", Interlace method: " << static_cast<int>(m_interlace_method)
               << std::endl;
}

} // namespace fsteg::png
