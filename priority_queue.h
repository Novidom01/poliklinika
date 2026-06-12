#ifndef PRIORITY_QUEUE_H_
#define PRIORITY_QUEUE_H_

#include "patient_node.h"

class PriorityQueue {
 public:
  PriorityQueue();
  PriorityQueue(const PriorityQueue& other);
  PriorityQueue& operator=(const PriorityQueue& other);
  ~PriorityQueue();

  void Push(const Patient& patient);
  Patient Pop();
  bool IsEmpty() const;
  int Size() const;
  void Clear();
  void Print() const;

 private:
  PatientNode* head_;
  int size_;

  bool ShouldBeBefore(const Patient& left, const Patient& right) const;
  void CopyFrom(const PriorityQueue& other);
};

#endif
