#ifndef QUIZ1_EX2_H_
#define QUIZ1_EX2_H_

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

namespace quiz1 {
class MaxHeap {
 protected:
  struct Node {
    explicit Node(int value_in, Node* parent_in = nullptr)
        : value(value_in), parent(parent_in) {}
    int value;
    Node* parent;  // Non-owning; children own their descendants.
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
  };

  std::unique_ptr<Node> root_;
  std::size_t size_ = 0;

  // A 1-based complete-tree index encodes the path from the root.
  Node* NodeAt(std::size_t index) const {
    std::size_t bit = 1;
    while (bit <= index / 2) bit *= 2;
    Node* node = root_.get();
    for (bit /= 2; bit > 0; bit /= 2) {
      node = (index & bit) ? node->right.get() : node->left.get();
    }
    return node;
  }

 public:
  MaxHeap() = default;
  virtual ~MaxHeap() = default;
  MaxHeap(const MaxHeap&) = delete;
  MaxHeap& operator=(const MaxHeap&) = delete;

  void Add(int value) {
    if (!root_) {
      root_ = std::make_unique<Node>(value);
      size_ = 1;
      return;
    }
    std::size_t index = size_ + 1;
    Node* parent = NodeAt(index / 2);
    auto new_node = std::make_unique<Node>(value, parent);
    Node* node = new_node.get();
    if (index % 2 == 0) parent->left = std::move(new_node);
    else parent->right = std::move(new_node);
    ++size_;
    while (node->parent && node->value > node->parent->value) {
      std::swap(node->value, node->parent->value);
      node = node->parent;
    }
  }

  int Top() const {
    if (!root_) throw std::out_of_range("Top on an empty heap");
    return root_->value;
  }
  std::size_t Size() const { return size_; }
  bool IsEmpty() const { return size_ == 0; }
};
}  // namespace quiz1
#endif  // QUIZ1_EX2_H_
