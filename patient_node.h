#ifndef PATIENT_NODE_H_
#define PATIENT_NODE_H_

#include "patient.h"

class PatientNode {
 public:
  explicit PatientNode(const Patient& patient) : patient_(patient), next_(nullptr) {}

  Patient GetPatient() const {
    return patient_;
  }

  PatientNode* GetNext() const {
    return next_;
  }

  void SetNext(PatientNode* next) {
    next_ = next;
  }

 private:
  Patient patient_;
  PatientNode* next_;
};

#endif
