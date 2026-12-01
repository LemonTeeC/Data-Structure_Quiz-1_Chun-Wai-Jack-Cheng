#ifndef QUIZ1_EX1_H_
#define QUIZ1_EX1_H_

#include <algorithm>
#include <cstddef>
#include <vector>

namespace quiz1 {
using Array = std::vector<int>;

inline void BubbleSort(Array& values) {
  for (std::size_t end = values.size(); end > 1; --end) {
    bool changed = false;
    for (std::size_t i = 1; i < end; ++i) {
      if (values[i - 1] > values[i]) {
        std::swap(values[i - 1], values[i]);
        changed = true;
      }
    }
    if (!changed) break;
  }
}

namespace detail {
// All ranges are half-open: [first, last).
inline void InsertionRange(Array& values, std::size_t first,
                           std::size_t last) {
  if (first == last) return;
  for (std::size_t i = first + 1; i < last; ++i) {
    int value = values[i];
    std::size_t j = i;
    while (j > first && values[j - 1] > value) {
      values[j] = values[j - 1];
      --j;
    }
    values[j] = value;
  }
}

inline void Merge(Array& values, Array& buffer, std::size_t first,
                  std::size_t middle, std::size_t last) {
  std::size_t left = first, right = middle, out = first;
  while (left < middle && right < last) {
    // Taking the left item on a tie preserves stability.
    buffer[out++] = values[left] <= values[right]
                        ? values[left++] : values[right++];
  }
  while (left < middle) buffer[out++] = values[left++];
  while (right < last) buffer[out++] = values[right++];
  for (std::size_t i = first; i < last; ++i) values[i] = buffer[i];
}

inline void MergeRange(Array& values, Array& buffer, std::size_t first,
                       std::size_t last) {
  if (last - first < 2) return;
  std::size_t middle = first + (last - first) / 2;
  MergeRange(values, buffer, first, middle);
  MergeRange(values, buffer, middle, last);
  Merge(values, buffer, first, middle, last);
}

inline void SiftDown(Array& values, std::size_t root, std::size_t size) {
  while (root < size / 2) {
    std::size_t child = 2 * root + 1;
    if (child + 1 < size && values[child + 1] > values[child]) ++child;
    if (values[root] >= values[child]) break;
    std::swap(values[root], values[child]);
    root = child;
  }
}

inline void QuickRange(Array& values, std::size_t first, std::size_t last) {
  while (last - first > 1) {
    int pivot = values[first + (last - first) / 2];
    std::size_t lower = first, scan = first, upper = last;
    // Partition into < pivot, == pivot, and > pivot.
    while (scan < upper) {
      if (values[scan] < pivot) {
        std::swap(values[lower++], values[scan++]);
      } else if (values[scan] > pivot) {
        std::swap(values[scan], values[--upper]);
      } else {
        ++scan;
      }
    }
    // Recurse only on the smaller partition to bound stack usage.
    if (lower - first < last - upper) {
      QuickRange(values, first, lower);
      first = upper;
    } else {
      QuickRange(values, upper, last);
      last = lower;
    }
  }
}
}  // namespace detail

inline void InsertionSort(Array& values) {
  detail::InsertionRange(values, 0, values.size());
}

inline void SelectionSort(Array& values) {
  for (std::size_t i = 0; i < values.size(); ++i) {
    std::size_t smallest = i;
    for (std::size_t j = i + 1; j < values.size(); ++j) {
      if (values[j] < values[smallest]) smallest = j;
    }
    std::swap(values[i], values[smallest]);
  }
}

inline void MergeSort(Array& values) {
  Array buffer(values.size());
  detail::MergeRange(values, buffer, 0, values.size());
}

inline void HeapSort(Array& values) {
  for (std::size_t i = values.size() / 2; i > 0; --i) {
    detail::SiftDown(values, i - 1, values.size());
  }
  for (std::size_t end = values.size(); end > 1; --end) {
    std::swap(values[0], values[end - 1]);
    detail::SiftDown(values, 0, end - 1);
  }
}

inline void QuickSort(Array& values) {
  detail::QuickRange(values, 0, values.size());
}
}  // namespace quiz1
#endif  // QUIZ1_EX1_H_
