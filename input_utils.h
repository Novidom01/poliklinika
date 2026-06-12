#ifndef INPUT_UTILS_H_
#define INPUT_UTILS_H_

#include <string>

class InputUtils {
 public:
  static int ReadInt(const std::string& message, int min_value, int max_value);
  static std::string ReadName(const std::string& message);
  static void WaitEnter();
};

#endif
