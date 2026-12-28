#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RollingFrequencyCutoff.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RollingFrequencyCutoff.hpp.html
#include <cstddef>
#include <cstdint>
#include <deque>
#include <map>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace eez::daily {
class RollingFrequencyCutoff {
  using Count = std::int64_t;
  using Day = std::map<std::string, Count>;
  std::size_t days_, min_;
  std::deque<Day> history_;
  Day total_;
  std::set<std::pair<Count, std::string>> rank_;
  void change(const std::string &w, Count delta) {
    auto &old = total_[w];
    if (old) {
      rank_.erase({-old, w});
    }
    old += delta;
    if (old) {
      rank_.insert({-old, w});
    } else {
      total_.erase(w);
    }
  }

public:
  explicit RollingFrequencyCutoff(std::size_t days, std::size_t min_length = 0)
      : days_(days), min_(min_length) {
    if (!days) {
      throw std::invalid_argument("zero days");
    }
  }
  void add_day(std::span<const std::string> words) {
    if (history_.size() == days_) {
      for (const auto &[w, c] : history_.front()) {
        change(w, -c);
      }
      history_.pop_front();
    }
    auto &d = history_.emplace_back();
    for (const auto &w : words) {
      if (w.size() >= min_) {
        ++d[w];
      }
    }
    for (const auto &[w, c] : d) {
      change(w, c);
    }
  }
  std::vector<std::pair<std::string, std::int64_t>> top(std::size_t k) const {
    std::vector<std::pair<std::string, Count>> r;
    for (const auto &[m, w] : rank_) {
      if (!k || (r.size() >= k && r.back().second != -m)) {
        break;
      }
      r.emplace_back(w, -m);
    }
    return r;
  }
};
} // namespace eez::daily
