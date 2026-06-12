#ifndef PATIENT_SERVICE_H_
#define PATIENT_SERVICE_H_

#include <string>

#include "priority_queue.h"

class PatientService {
 public:
  PatientService();

  void AddPatient(const std::string& name, int priority);
  Patient ServePatient();
  void PrintQueue() const;
  void Clear();
  int GetQueueSize() const;

 private:
  PriorityQueue queue_;
  int next_arrival_order_;
};

#endif
