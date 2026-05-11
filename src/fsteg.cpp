#include "fsteg/decoder.hpp"
#include "fsteg/encoder.hpp"
#include "fsteg/log.hpp"
#include "fsteg/opts.hpp"

#include <getopt.h>

using namespace fsteg;

int main(int argc, char *argv[]) {
  opts::Opts opts = opts::parseOpts(argc, argv);

  if (!opts.valid) {
    opts::print_usage(argv[0], true);
    return -1;
  }

  if (opts.help) {
    opts::print_usage(argv[0], false);
    return 0;
  }

  try {
    if (opts.encode)
      encoder::encode(opts);
    else
      decoder::decode(opts);
  } catch (std::exception &e) {
    log::error << e.what();
  }

  return 0;
}
