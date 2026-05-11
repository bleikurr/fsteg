#ifndef __FSTEG_LOGGER_HPP
#define __FSTEG_LOGGER_HPP

#include <iostream>
#include <sstream>

namespace fsteg::log {

inline bool be_verbose = false;
inline void set_verbose(bool verbose) { be_verbose = verbose; }

class Logger {
public:
  virtual ~Logger() = default;
  template <typename T> Logger &operator<<(const T &msg) {
    if (available()) {
      std::ostringstream ss;
      ss << msg;
      write(ss.str());
    }
    return *this;
  }

  Logger &operator<<(std::ostream &(*manipulator)(std::ostream &)) {
    if (available()) {
      std::ostringstream ss;
      manipulator(ss);
      write(ss.str());
    }
    return *this;
  }

protected:
  virtual bool available() = 0;
  virtual void write(const std::string &s) = 0;
};

class VerboseLogger : public Logger {
  bool available() { return be_verbose; }
  void write(const std::string &s) { std::cerr << s; }
};
inline VerboseLogger verbose;

class ErrorLogger : public Logger {
  bool available() { return true; }
  void write(const std::string &s) { std::cerr << s; }
};
inline ErrorLogger error;

class StdoutLogger : public Logger {
  bool available() { return true; }
  void write(const std::string &s) { std::cout << s; }
};
inline StdoutLogger out;

} // namespace fsteg::log

#endif
