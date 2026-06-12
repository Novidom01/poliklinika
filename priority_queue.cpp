#include "priority_queue.h"

#include <iostream>

#include "app_exception.h"

PriorityQueue::PriorityQueue() : head_(nullptr), size_(0) {}

PriorityQueue::PriorityQueue(const PriorityQueue& other) : head_(nullptr), size_(0) {
  CopyFrom(other);
}

PriorityQueue& PriorityQueue::operator=(const PriorityQueue& other) {
  if (this != &other) {
    Clear();
    CopyFrom(other);
  }
  return *this;
}

PriorityQueue::~PriorityQueue() {
  Clear();
}

void PriorityQueue::Push(const Patient& patient) {
  PatientNode* new_node = new PatientNode(patient);

  // Очередь хранится отсортированной:
  // 1) раньше стоит пациент с меньшим приоритетом;
  // 2) при равном приоритете раньше стоит тот, кто раньше поступил.
  if (head_ == nullptr || ShouldBeBefore(patient, head_->GetPatient())) {
    new_node->SetNext(head_);
    head_ = new_node;
    ++size_;
    return;
  }

  PatientNode* current = head_;
  while (current->GetNext() != nullptr &&
         !ShouldBeBefore(patient, current->GetNext()->GetPatient())) {
    current = current->GetNext();
  }

  new_node->SetNext(current->GetNext());
  current->SetNext(new_node);
  ++size_;
}

Patient PriorityQueue::Pop() {
  if (IsEmpty()) {
    throw EmptyQueueException("Нельзя обслужить пациента: очередь пуста.");
  }

  PatientNode* deleted_node = head_;
  Patient patient = deleted_node->GetPatient();
  head_ = head_->GetNext();
  delete deleted_node;
  --size_;
  return patient;
}

bool PriorityQueue::IsEmpty() const {
  return head_ == nullptr;
}

int PriorityQueue::Size() const {
  return size_;
}

void PriorityQueue::Clear() {
  while (head_ != nullptr) {
    PatientNode* deleted_node = head_;
    head_ = head_->GetNext();
    delete deleted_node;
  }
  size_ = 0;
}

void PriorityQueue::Print() const {
  if (IsEmpty()) {
    std::cout << "Очередь пуста." << '\n';
    return;
  }

  std::cout << "Текущее состояние очереди:" << '\n';
  PatientNode* current = head_;
  int number = 1;
  while (current != nullptr) {
    std::cout << number << ") ";
    current->GetPatient().Print();
    current = current->GetNext();
    ++number;
  }
}

bool PriorityQueue::ShouldBeBefore(const Patient& left, const Patient& right) const {
  if (left.GetPriority() != right.GetPriority()) {
    return left.GetPriority() < right.GetPriority();
  }
  return left.GetArrivalOrder() < right.GetArrivalOrder();
}

void PriorityQueue::CopyFrom(const PriorityQueue& other) {
  PatientNode* current = other.head_;
  while (current != nullptr) {
    Push(current->GetPatient());
    current = current->GetNext();
  }
}
