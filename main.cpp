#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>
#include <windows.h>

#include "app_exception.h"
#include "input_utils.h"
#include "patient_service.h"

void PrintMenu() {
  std::cout << "\n      СИСТЕМА ПРИЕМА ПАЦИЕНТОВ       " << '\n';
  std::cout << "1. Добавить пациента вручную" << '\n';
  std::cout << "2. Сгенерировать случайных пациентов" << '\n';
  std::cout << "3. Обслужить одного пациента" << '\n';
  std::cout << "4. Показать очередь" << '\n';
  std::cout << "5. Выполнить команды из файла" << '\n';
  std::cout << "6. Запустить демонстрационный пример из задания" << '\n';
  std::cout << "7. Очистить очередь" << '\n';
  std::cout << "0. Выход" << '\n';
}

void ProcessCommand(PatientService* service, char command, std::istream* input) {
  if (command == '+') {
    std::string name;
    int priority = 0;
    if (!(*input >> name >> priority)) {
      throw InputException("Команда добавления должна иметь вид: + name p.");
    }
    service->AddPatient(name, priority);
    std::cout << "Добавлен пациент: " << name << " с приоритетом " << priority
              << "." << '\n';
  } else if (command == '-') {
    Patient patient = service->ServePatient();
    std::cout << patient.GetName() << '\n';
  } else {
    throw InputException("Неизвестная команда. Используйте + или -.");
  }
}

void AddPatientManually(PatientService* service) {
  std::string name = InputUtils::ReadName("Введите имя пациента: ");
  int priority = InputUtils::ReadInt("Введите приоритет пациента: ", -1000000, 1000000);
  service->AddPatient(name, priority);
  std::cout << "Пациент успешно добавлен." << '\n';
}

void GenerateRandomPatients(PatientService* service) {
  int count = InputUtils::ReadInt("Введите количество случайных пациентов: ", 1, 100);
  int min_priority = InputUtils::ReadInt("Введите минимальный приоритет: ", -1000000, 1000000);
  int max_priority = InputUtils::ReadInt("Введите максимальный приоритет: ",
                                         min_priority, 1000000);

  for (int i = 0; i < count; ++i) {
    std::string name = "Patient" + std::to_string(i + 1);
    int priority = min_priority + std::rand() % (max_priority - min_priority + 1);

    service->AddPatient(name, priority);

    std::cout << "Сгенерирован пациент: " << name
              << ", приоритет: " << priority << '\n';
  }

  std::cout << "Случайные пациенты успешно добавлены в очередь." << '\n';
}

void ServePatientManually(PatientService* service) {
  Patient patient = service->ServePatient();
  std::cout << "Обслужен пациент: " << patient.GetName() << '\n';
}

void RunCommandsFromFile(PatientService* service) {
  std::string filename;
  std::cout << "Введите имя файла: ";
  std::getline(std::cin, filename);

  std::ifstream file(filename);
  if (!file.is_open()) {
    throw FileException("Не удалось открыть файл: " + filename);
  }

  int command_count = 0;
  if (!(file >> command_count) || command_count < 0) {
    throw FileException("Первая строка файла должна содержать неотрицательное количество команд.");
  }

  std::cout << "\nИмена пациентов в порядке обслуживания:" << '\n';
  for (int i = 0; i < command_count; ++i) {
    char command = ' ';
    if (!(file >> command)) {
      throw FileException("В файле меньше команд, чем заявлено.");
    }
    ProcessCommand(service, command, &file);
  }
}

void RunDemo() {
  PatientService service;

  std::cout << "\nДемонстрационный пример из задания:" << '\n';

  service.AddPatient("Ivan", 3);
  service.AddPatient("Anna", 1);
  service.AddPatient("Oleg", 2);

  std::cout << service.ServePatient().GetName() << '\n';

  service.AddPatient("Maria", 1);

  std::cout << service.ServePatient().GetName() << '\n';
  std::cout << service.ServePatient().GetName() << '\n';
  std::cout << service.ServePatient().GetName() << '\n';
}

int main() {
  SetConsoleOutputCP(CP_UTF8);
  std::srand(static_cast<unsigned int>(std::time(nullptr)));

  PatientService service;
  bool is_running = true;

  while (is_running) {
    PrintMenu();
    int choice = InputUtils::ReadInt("Выберите пункт меню: ", 0, 7);

    try {
      switch (choice) {
        case 1:
          AddPatientManually(&service);
          break;
        case 2:
          GenerateRandomPatients(&service);
          break;
        case 3:
          ServePatientManually(&service);
          break;
        case 4:
          service.PrintQueue();
          break;
        case 5:
          RunCommandsFromFile(&service);
          break;
        case 6:
          RunDemo();
          break;
        case 7:
          service.Clear();
          std::cout << "Очередь очищена." << '\n';
          break;
        case 0:
          is_running = false;
          std::cout << "Работа программы завершена." << '\n';
          break;
        default:
          break;
      }
    } catch (const AppException& exception) {
      std::cout << "Ошибка: " << exception.what() << '\n';
    } catch (const std::exception& exception) {
      std::cout << "Непредвиденная ошибка: " << exception.what() << '\n';
    }
  }

  return 0;
}
