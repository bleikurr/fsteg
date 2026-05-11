#include "fsteg/decoder.hpp"

#include "fsteg/log.hpp"
#include "fsteg/png.hpp"

#include <filesystem>
#include <fstream>

namespace fsteg::decoder {
void decode(opts::Opts &opts) {
  auto png = png::PNG::read(opts.filename);
  if (opts.list_chunks) {
    for (auto chunk : png.chunks()) {
      log::out << chunk.stype() << ": " << chunk.length() << " bytes\n";
    }
  }

  if (opts.decode) {
    auto secret_chunk = png.get_secret_chunk();
    if (!secret_chunk) {
      log::error << "No secret found in file\n";
      return;
    }

    auto chunk = *secret_chunk;
    if (opts.obfuscate)
      chunk->simple_obfuscate_toggle();

    auto secret_data = chunk->content();
    if (opts.should_write_out) {
      log::verbose << std::format("Writing to file: {}\n",
                                  opts.output_filename);

      std::ofstream outfile((std::filesystem::path(opts.output_filename)),
                            std::ofstream::binary);

      if (!outfile.is_open()) {
        throw std::runtime_error(
            std::format("Failed to open file: {}", opts.output_filename));
      }

      outfile.write(reinterpret_cast<const char *>(secret_data.data()),
                    secret_data.size());

    } else {
      log::out << std::string(secret_data.begin(), secret_data.end());
    }
  }
}

} // namespace fsteg::decoder
