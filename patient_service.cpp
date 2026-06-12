#include "patient_service.h"

PatientService::PatientService() : queue_(), next_arrival_order_(1) {}

void PatientService::AddPatient(const std::string& name, int priority) {
  Patient patient(name, priority, next_arrival_order_);
  queue_.Push(patient);
  ++next_arrival_order_;
}

Patient PatientService::ServePatient() {
  return queue_.Pop();
}

void PatientService::PrintQueue() const {
  queue_.Print();
}

void PatientService::Clear() {
  queue_.Clear();
  next_arrival_order_ = 1;
}

int PatientService::GetQueueSize() const {
  return queue_.Size();
}
