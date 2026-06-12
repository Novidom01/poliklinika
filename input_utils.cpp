#include "input_utils.h"

#include <iostream>
#include <limits>

int InputUtils::ReadInt(const std::string& message, int min_value, int max_value) {
  int value = 0;
  while (true) {
    std::cout << message;
    if (std::cin >> value && value >= min_value && value <= max_value) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      return value;
    }

    std::cout << "Ошибка: введите целое число от " << min_value << " до "
              << max_value << "." << '\n';
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }
}

std::string InputUtils::ReadName(const std::string& message) {
  std::string value;
  while (true) {
    std::cout << message;
    std::cin >> value;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (!value.empty()) {
      return value;
    }
    std::cout << "Ошибка: имя не может быть пустым." << '\n';
  }
}

void InputUtils::WaitEnter() {
  std::cout << "\nНажмите Enter для продолжения...";
  std::cin.get();
}
