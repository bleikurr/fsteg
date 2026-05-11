#include "fsteg/png.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <stdexcept>

#include "fsteg/log.hpp"

#include "fsteg/pngchunk.hpp"
namespace fs = std::filesystem;

namespace fsteg::png {
bool is_png(uint8_t *data) {
  constexpr std::size_t len = sizeof(PNG_PREFIX);
  return std::ranges::equal(data, data + len, PNG_PREFIX, PNG_PREFIX + len);
}

PNG::PNG(std::unique_ptr<std::vector<uint8_t>> imgbuff,
         std::vector<Chunk> chunks, IHDR ihdr)
    : m_imgbuff(std::move(imgbuff)), m_chunks(std::move(chunks)), m_ihdr(ihdr) {
}

PNG PNG::read(std::string_view filename) {
  std::size_t offset = 0;

  std::uintmax_t fsize = 0;
  fsize = fs::file_size(filename);

  auto imgbuff = std::make_unique<std::vector<uint8_t>>(fsize);
  auto chunks = std::vector<Chunk>();
  IHDR ihdr{};

  std::ifstream infile(filename.data(), std::ifstream::binary);

  infile.read(reinterpret_cast<char *>(imgbuff->data()), fsize);
  infile.close();

  uint8_t *data = imgbuff->data();
  if (is_png(data)) {
    log::verbose << "Is valid PNG file" << std::endl;
  } else {
    log::error << "Is NOT a valid PNG file" << std::endl;
    throw std::invalid_argument(std::format("{} is not a PNG file", filename));
  }
  offset += 8;

  std::span buff(*imgbuff);
  auto chunk = Chunk::next(buff.subspan(offset, buff.size() - offset));
  if (chunk.type() == CHUNKTYPE_IHDR) {
    ihdr = chunk.parse_ihdr();
    ihdr.print();
  } else {
    throw std::runtime_error(
        "Error parsing PNG. IHDR is not first chunk in file");
  }

  chunks.push_back(std::move(chunk));
  offset += chunk.chunklen();
  while (offset <= fsize) {
    chunk = Chunk::next(buff.subspan(offset, buff.size() - offset));
    offset += chunk.chunklen();

    if (chunk.type() == CHUNKTYPE_IEND) {
      chunks.push_back(std::move(chunk));
      break;
    }
    chunks.push_back(std::move(chunk));
  }

  log::verbose << chunks.size() << " chunks found" << std::endl;
  log::verbose << fsize - offset << " bytes of trailing metadata discarded"
               << std::endl;

  return PNG(std::move(imgbuff), std::move(chunks), std::move(ihdr));
}

void PNG::write(std::string_view filename) {
  std::ofstream outfile((std::filesystem::path(filename)),
                        std::ofstream::binary);

  if (!outfile.is_open())
    throw std::runtime_error(std::format("Failed to open file: {}", filename));

  outfile.write((const char *)PNG_PREFIX, sizeof(PNG_PREFIX));
  for (auto chunk : m_chunks) {
    outfile.write((const char *)chunk.data(), chunk.chunklen());
  }
}

void PNG::add_chunk_before_idat(Chunk &&chunk) {
  auto insert_it = m_chunks.end();

  for (auto it = m_chunks.begin(); it != m_chunks.end(); ++it) {
    if (it->type() == CHUNKTYPE_IDAT) {
      insert_it = it;
      break;
    }
  }

  m_chunks.insert(insert_it, std::move(chunk));
}

std::optional<Chunk *> PNG::get_secret_chunk() {
  for (size_t i = 0; i < m_chunks.size(); i++) {
    if (m_chunks[i].type() == CHUNKTYPE_fsTg) {
      return &m_chunks[i];
    }
  }

  return std::nullopt;
}

std::vector<Chunk> &PNG::chunks() { return m_chunks; }
} // namespace fsteg::png
