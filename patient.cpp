#include "patient.h"

#include <iostream>

Patient::Patient() : name_(""), priority_(0), arrival_order_(0) {}

Patient::Patient(const std::string& name, int priority, int arrival_order)
    : name_(name), priority_(priority), arrival_order_(arrival_order) {}

std::string Patient::GetName() const {
  return name_;
}

int Patient::GetPriority() const {
  return priority_;
}

int Patient::GetArrivalOrder() const {
  return arrival_order_;
}

void Patient::Print() const {
  std::cout << "Имя: " << name_ << ", приоритет: " << priority_
            << ", номер поступления: " << arrival_order_ << '\n';
}
