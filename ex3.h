#ifndef QUIZ1_EX3_H_
#define QUIZ1_EX3_H_

#include "ex2.h"

namespace quiz1 {
// Extend Exercise 2 without duplicating insertion or ownership logic.
class RemovableMaxHeap : public MaxHeap {
 public:
  int Remove() {
    if (!root_) throw std::out_of_range("Remove on an empty heap");
    int maximum = root_->value;
    if (size_ == 1) {
      root_.reset();
      size_ = 0;
      return maximum;
    }
    Node* last = NodeAt(size_);
    root_->value = last->value;
    if (size_ % 2 == 0) last->parent->left.reset();
    else last->parent->right.reset();
    --size_;

    Node* node = root_.get();
    while (node->left) {
      Node* larger = node->left.get();
      if (node->right && node->right->value > larger->value) {
        larger = node->right.get();
      }
      if (node->value >= larger->value) break;
      std::swap(node->value, larger->value);
      node = larger;
    }
    return maximum;
  }
};
}  // namespace quiz1
#endif  // QUIZ1_EX3_H_
