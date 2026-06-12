#ifndef APP_EXCEPTION_H_
#define APP_EXCEPTION_H_

#include <stdexcept>
#include <string>

class AppException : public std::runtime_error {
 public:
  explicit AppException(const std::string& message) : std::runtime_error(message) {}
};

class EmptyQueueException : public AppException {
 public:
  explicit EmptyQueueException(const std::string& message) : AppException(message) {}
};

class InputException : public AppException {
 public:
  explicit InputException(const std::string& message) : AppException(message) {}
};

class FileException : public AppException {
 public:
  explicit FileException(const std::string& message) : AppException(message) {}
};

#endif
