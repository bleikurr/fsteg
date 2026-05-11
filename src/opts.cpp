#include "fsteg/opts.hpp"
#include "fsteg/log.hpp"

namespace fsteg::opts {
void print_usage(const std::string &prog_name, bool is_err) {
  log::Logger &logger = is_err ? static_cast<log::Logger &>(log::error)
                               : static_cast<log::Logger &>(log::out);
  logger << std::format("Usage: {} [options] <file>\n", prog_name);
  logger << "Options:\n";
  logger << "  -h, --help      Show this help message\n";
  logger << "  -v, --verbose   Verbose output\n";
  logger << "  --list-chunks   List chunks in PNG file\n";
  logger << "  -o, --outfile   Output file\n";
  logger << "  -e, --encode    Encode file (requires -o, --output)\n";
  logger << "  -d, --decode    Decode file\n";
  logger << "  -m, --message   Message to be encoded\n";
  logger << "  -f, --file      File to be encoded\n";
  logger << "  --no-obfuscate  Skip obfuscation\n";
}

Opts parseOpts(int argc, char *argv[]) {
  Opts opts{};
  opts.valid = true;
  opts.obfuscate = true;

  int c = -1;
  int optindex = 0;
  while ((c = getopt_long(argc, argv, "vo:edm:f:", longopts, &optindex)) !=
         -1) {
    switch (c) {
    case 'v':
      fsteg::log::set_verbose(true);
      break;
    case 'h':
      opts.help = true;
      return opts;
    case 'o':
      opts.should_write_out = true;
      opts.output_filename = optarg;
      break;
    case 'e':
      opts.encode = true;
      break;
    case 'd':
      opts.decode = true;
      break;
    case 'm':
      opts.encode_message = true;
      opts.message = optarg;
      break;
    case 'f':
      opts.encode_file = true;
      opts.encode_filename = optarg;
      break;
    case 0:
      switch (optindex) {
      case 1:
        opts.list_chunks = true;
        break;
      case 8:
        opts.obfuscate = false;
        break;
      }
      break;
    case '?':
      opts.valid = false;
      return opts;
    }
  }

  if (opts.encode && opts.decode) {
    opts.valid = false;
    log::error
        << "Options (-e, --encode) and (-d, --decode) are mutually exclusive\n";
    return opts;
  }

  if (opts.encode && !opts.should_write_out) {
    opts.valid = false;
    log::error << "Option (-e, --encode) require option (-o, --output)\n";
    return opts;
  }

  if (opts.encode_message && opts.encode_file) {
    opts.valid = false;
    log::error
        << "Options (-f, --file) and (-m, --message) are mutually exclusive\n";
    return opts;
  }

  if (optind == argc) {
    log::error << "Missing filename parameter\n";
    opts.valid = false;
    return opts;
  }

  opts.filename = argv[optind++];

  return opts;
}
} // namespace fsteg::opts
