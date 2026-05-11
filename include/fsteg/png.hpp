#ifndef __FSTEG_PNG_HPP
#define __FSTEG_PNG_HPP

#include "fsteg/pngchunk.hpp"
#include <cstdint>
#include <memory>
#include <optional>
#include <vector>

namespace fsteg::png {
bool is_png(uint8_t *data);

constexpr uint8_t PNG_PREFIX[] = {0x89, 0x50, 0x4e, 0x47,
                                  0x0d, 0x0a, 0x1a, 0x0a};

class PNG {
private:
  std::unique_ptr<std::vector<uint8_t>> m_imgbuff;
  std::vector<Chunk> m_chunks;
  std::vector<uint8_t> secret_data;
  std::vector<Chunk> secret_cunks;
  IHDR m_ihdr;

  PNG(std::unique_ptr<std::vector<uint8_t>> imgbuff, std::vector<Chunk> chunks,
      IHDR ihdr);

public:
  std::vector<Chunk> &chunks();
  void add_chunk_before_idat(Chunk &&chunk);
  void write(std::string_view filename);
  std::optional<Chunk *> get_secret_chunk();

  static PNG read(std::string_view filename);
};
} // namespace fsteg::png

#endif
