#ifndef __FSTEG_OPTS_HPP
#define __FSTEG_OPTS_HPP

#include <getopt.h>
#include <string>

namespace fsteg::opts {
typedef struct {
  std::string filename;
  std::string output_filename;
  std::string encode_filename;
  std::string message;
  bool help;
  bool list_chunks;
  bool valid;
  bool should_write_out;
  bool encode;
  bool encode_message;
  bool encode_file;
  bool decode;
  bool obfuscate;
} Opts;

constexpr struct option longopts[]{
    {"verbose", no_argument, 0, 'v'},       // Index 0
    {"list-chunks", no_argument, 0, 0},     // Index 1
    {"help", no_argument, 0, 'h'},          // Index 2
    {"outfile", required_argument, 0, 'o'}, // Index 3
    {"encode", required_argument, 0, 'e'},  // Index 4
    {"decode", required_argument, 0, 'd'},  // Index 5
    {"message", required_argument, 0, 'm'}, // Index 6
    {"file", required_argument, 0, 'f'},    // Index 7
    {"no-obfuscate", no_argument, 0, 0},    // Index 8
    {0, 0, 0, 0}};

Opts parseOpts(int argc, char *argv[]);
void print_usage(const std::string &prog_name, bool is_err);
} // namespace fsteg::opts

#endif
