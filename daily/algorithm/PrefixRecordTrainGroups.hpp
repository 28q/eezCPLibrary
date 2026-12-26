#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixRecordTrainGroups.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixRecordTrainGroups.hpp.html
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <limits>
#include <set>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class PrefixRecordTrainGroups {
  std::vector<int> a_;
  std::set<int> leaders_;
  void valid(int i) const {
    if (i < 0 || static_cast<std::size_t>(i) >= a_.size()) {
      throw std::out_of_range("invalid position");
    }
  }

public:
  explicit PrefixRecordTrainGroups(const std::vector<int> &a) : a_(a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    for (int i = 0; i < (int)a.size(); ++i) {
      if (leaders_.empty() || a[i] < a[*leaders_.rbegin()]) {
        leaders_.emplace_hint(leaders_.end(), i);
      }
    }
  }
  void decrease_to(int i, int cap) {
    valid(i);
    if (cap > a_[i]) {
      throw std::invalid_argument("not a decrease");
    }
    a_[i] = cap;
    auto it = leaders_.lower_bound(i);
    if (it != leaders_.begin() && a_[*std::prev(it)] <= cap) {
      return;
    }
    it = leaders_.insert(it, i);
    for (++it; it != leaders_.end() && a_[*it] >= cap;) {
      it = leaders_.erase(it);
    }
  }
  int group_count() const { return static_cast<int>(leaders_.size()); }
  int speed(int i) const {
    valid(i);
    return a_[*std::prev(leaders_.upper_bound(i))];
  }
  std::vector<int> leaders() const { return {leaders_.begin(), leaders_.end()}; }
};
} // namespace eez::daily
