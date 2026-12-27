// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnockoutWinnerRuleIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/KnockoutWinnerRuleIndex.hpp.html
#pragma once
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {
class KnockoutWinnerRuleIndex {
  int n_;
  std::vector<char> rule_;
  std::vector<int> nodes_, winners_;
  static int size(std::size_t m) {
    if (m >= static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("too many players");
    }
    if (!std::has_single_bit(m + 1)) {
      throw std::invalid_argument("not a complete tournament");
    }
    return int(m + 1);
  }
  static bool valid(char c) { return c == '0' || c == '1' || c == '?'; }
  void pull(int i) {
    winners_[i] =
        (rule_[i] == '1' ? 0 : winners_[2 * i]) + (rule_[i] == '0' ? 0 : winners_[2 * i + 1]);
  }

public:
  explicit KnockoutWinnerRuleIndex(std::string_view s)
      : n_(size(s.size())), rule_(n_), winners_(n_ * 2, 1) {
    nodes_.reserve(s.size());
    for (int k = n_ / 2; k > 0; k /= 2) {
      for (int j = k; j < 2 * k; ++j) {
        char c = s[nodes_.size()];
        if (!valid(c)) {
          throw std::invalid_argument("invalid rule");
        }
        rule_[j] = c;
        nodes_.push_back(j);
        pull(j);
      }
    }
  }
  void set(int game, char c) {
    if (game < 0 || game >= (int)nodes_.size()) {
      throw std::out_of_range("game");
    }
    if (!valid(c)) {
      throw std::invalid_argument("invalid rule");
    }
    int j = nodes_[game];
    rule_[j] = c;
    for (; j; j /= 2) {
      pull(j);
    }
  }
  int count() const { return winners_[1]; }
};
} // namespace eez::daily
