#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstOpenStackBank.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstOpenStackBank.hpp.html
#include <cstddef>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class FirstOpenStackBank {
  int capacity_;
  std::vector<std::vector<int>> stacks_;
  std::set<int> available_;

public:
  explicit FirstOpenStackBank(int capacity) : capacity_(capacity) {
    if (capacity <= 0) {
      throw std::invalid_argument("nonpositive capacity");
    }
  }
  void push(int value) {
    int i;
    if (available_.empty()) {
      if (stacks_.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
        throw std::length_error("too many stacks");
      }
      i = static_cast<int>(stacks_.size());
      stacks_.emplace_back();
      available_.insert(i);
    } else {
      i = *available_.begin();
    }
    stacks_[i].push_back(value);
    if (static_cast<int>(stacks_[i].size()) == capacity_) {
      available_.erase(i);
    }
  }
  std::optional<int> pop_at(int i) {
    if (i < 0 || static_cast<std::size_t>(i) >= stacks_.size() || stacks_[i].empty()) {
      return std::nullopt;
    }
    int v = stacks_[i].back();
    stacks_[i].pop_back();
    available_.insert(i);
    while (!stacks_.empty() && stacks_.back().empty()) {
      available_.erase(static_cast<int>(stacks_.size()) - 1);
      stacks_.pop_back();
    }
    return v;
  }
  std::optional<int> pop() {
    if (stacks_.empty()) {
      return std::nullopt;
    }
    return pop_at(static_cast<int>(stacks_.size()) - 1);
  }
};
} // namespace eez::daily
