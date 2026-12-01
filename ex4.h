#ifndef QUIZ1_EX4_H_
#define QUIZ1_EX4_H_

#include <cstdint>
#include "ex1.h"

namespace quiz1 {
namespace detail {
struct Run {
  std::size_t first;
  std::size_t length;
};

inline void MergeRuns(Array& values, Array& buffer, std::vector<Run>& runs,
                      std::size_t index) {
  Run left = runs[index], right = runs[index + 1];
  Merge(values, buffer, left.first, right.first, right.first + right.length);
  runs[index].length += right.length;
  runs.erase(runs.begin() + static_cast<std::ptrdiff_t>(index + 1));
}
}  // namespace detail

// Educational TimSort: natural runs, minrun extension, and a balanced run
// stack. Galloping and binary insertion optimizations are omitted.
inline void TimSort(Array& values) {
  if (values.size() < 2) return;
  std::size_t min_run = values.size(), remainder = 0;
  while (min_run >= 64) {
    remainder |= min_run & 1;
    min_run >>= 1;
  }
  min_run += remainder;
  Array buffer(values.size());
  std::vector<detail::Run> runs;
  for (std::size_t first = 0; first < values.size();) {
    std::size_t last = first + 1;
    if (last < values.size()) {
      if (values[last] < values[first]) {
        // Strict descending order avoids reversing equal elements.
        while (last < values.size() && values[last] < values[last - 1]) ++last;
        std::reverse(values.begin() + static_cast<std::ptrdiff_t>(first),
                     values.begin() + static_cast<std::ptrdiff_t>(last));
      } else {
        while (last < values.size() && values[last] >= values[last - 1]) ++last;
      }
    }
    std::size_t extended = first + std::min(min_run, values.size() - first);
    if (last < extended) {
      last = extended;
      detail::InsertionRange(values, first, last);
    }
    runs.push_back({first, last - first});
    // Check both the top three and the preceding triple after each merge.
    while (runs.size() > 1) {
      std::size_t n = runs.size() - 2;
      if ((n > 0 && runs[n - 1].length <= runs[n].length + runs[n + 1].length)
          || (n > 1 && runs[n - 2].length <= runs[n - 1].length + runs[n].length)) {
        if (runs[n - 1].length < runs[n + 1].length) --n;
      } else if (runs[n].length > runs[n + 1].length) {
        break;
      }
      detail::MergeRuns(values, buffer, runs, n);
    }
    first = last;
  }
  while (runs.size() > 1) {
    std::size_t n = runs.size() - 2;
    if (n > 0 && runs[n - 1].length < runs[n + 1].length) --n;
    detail::MergeRuns(values, buffer, runs, n);
  }
}

inline void ShellSort(Array& values) {
  for (std::size_t gap = values.size() / 2; gap > 0; gap /= 2) {
    for (std::size_t i = gap; i < values.size(); ++i) {
      int value = values[i];
      std::size_t j = i;
      while (j >= gap && values[j - gap] > value) {
        values[j] = values[j - gap];
        j -= gap;
      }
      values[j] = value;
    }
  }
}

inline void BucketSort(Array& values) {
  if (values.size() < 2) return;
  auto bounds = std::minmax_element(values.begin(), values.end());
  std::int64_t minimum = *bounds.first;
  std::uint64_t range = static_cast<std::uint64_t>(
      static_cast<std::int64_t>(*bounds.second) - minimum) + 1;
  // At most n buckets; 64-bit subtraction handles INT_MIN through INT_MAX.
  std::size_t count = static_cast<std::size_t>(
      std::min<std::uint64_t>(values.size(), range));
  std::uint64_t width = range / count + (range % count != 0);
  std::vector<Array> buckets(count);
  for (int value : values) {
    auto offset = static_cast<std::uint64_t>(static_cast<std::int64_t>(value) - minimum);
    buckets[static_cast<std::size_t>(offset / width)].push_back(value);
  }
  std::size_t out = 0;
  for (auto& bucket : buckets) {
    InsertionSort(bucket);
    for (int value : bucket) values[out++] = value;
  }
}
}  // namespace quiz1
#endif  // QUIZ1_EX4_H_
