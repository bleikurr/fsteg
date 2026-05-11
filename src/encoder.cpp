#include "fsteg/encoder.hpp"

#include "fsteg/log.hpp"
#include "fsteg/opts.hpp"
#include "fsteg/png.hpp"

#include <filesystem>
#include <fstream>

#include <stdexcept>
namespace fsteg::encoder {
namespace fs = std::filesystem;

void encode(opts::Opts &opts) {
  auto png = png::PNG::read(opts.filename);
  if (opts.list_chunks) {
    for (auto chunk : png.chunks()) {
      log::out << chunk.stype() << ": " << chunk.length() << " bytes\n";
    }
  }

  if (opts.encode) {
    std::vector<uint8_t> secret_data;
    if (opts.encode_message) {
      log::verbose << "Encoding message\n";
      secret_data.resize(opts.message.size());
      secret_data.insert(secret_data.begin(), opts.message.begin(),
                         opts.message.end());
    } else if (opts.encode_file) {
      log::verbose << std::format("Input file to encode: {}\n",
                                  opts.encode_file);
      std::uintmax_t fsize = 0;
      fsize = fs::file_size(opts.encode_filename);

      std::ifstream infile(opts.encode_filename, std::ifstream::binary);
      if (!infile.is_open()) {
        throw std::runtime_error(
            std::format("Could not open file: {}\n", opts.encode_filename));
      }

      secret_data.resize(fsize);
      infile.read(reinterpret_cast<char *>(secret_data.data()), fsize);
      infile.close();
    } else {
      log::verbose << "Reading content to encode from stdin\n";
      secret_data.insert(secret_data.begin(),
                         (std::istreambuf_iterator<char>(std::cin)),
                         std::istreambuf_iterator<char>());
    }

    png::Chunk secret_chunk = png::Chunk::make_fsTg(secret_data);
    if (opts.obfuscate)
      secret_chunk.simple_obfuscate_toggle();

    png.add_chunk_before_idat(std::move(secret_chunk));
    if (opts.should_write_out) {
      log::verbose << std::format("Writing encoded file: {}\n",
                                  opts.output_filename);
      png.write(opts.output_filename);
    }
  }
}

} // namespace fsteg::encoder
