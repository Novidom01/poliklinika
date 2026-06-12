#ifndef PATIENT_H_
#define PATIENT_H_

#include <string>

class Patient {
 public:
  Patient();
  Patient(const std::string& name, int priority, int arrival_order);

  std::string GetName() const;
  int GetPriority() const;
  int GetArrivalOrder() const;

  void Print() const;

 private:
  std::string name_;
  int priority_;
  int arrival_order_;
};

#endif
