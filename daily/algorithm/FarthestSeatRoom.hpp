#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FarthestSeatRoom.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FarthestSeatRoom.hpp.html
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {
class FarthestSeatRoom {
  int n_;
  std::set<int> occ_;
  using Gap = std::tuple<int, int, int, int>;
  std::set<Gap> gaps_;
  Gap key(int l, int r) const {
    int place = l < 0 ? 0 : r == n_ ? n_ - 1 : l + (r - l) / 2;
    int d = l < 0 ? r - place : r == n_ ? place - l : std::min(place - l, r - place);
    return {-d, place, l, r};
  }
  void change(int l, int r, bool insert) {
    if (r - l <= 1) {
      return;
    }
    auto g = key(l, r);
    if (insert) {
      gaps_.insert(g);
    } else {
      gaps_.erase(g);
    }
  }

public:
  explicit FarthestSeatRoom(int n) : n_(n) {
    if (n < 0) {
      throw std::invalid_argument("negative seats");
    }
    if (n > std::numeric_limits<int>::max() / 2) {
      throw std::length_error("too many seats");
    }
    change(-1, n, true);
  }
  std::optional<int> seat() {
    if (gaps_.empty()) {
      return std::nullopt;
    }
    auto [neg, s, l, r] = *gaps_.begin();
    (void)neg;
    gaps_.erase(gaps_.begin());
    occ_.insert(s);
    change(l, s, true);
    change(s, r, true);
    return s;
  }
  void leave(int s) {
    auto it = occ_.find(s);
    if (it == occ_.end()) {
      throw std::invalid_argument("seat not occupied");
    }
    auto next = std::next(it);
    int l = it == occ_.begin() ? -1 : *std::prev(it), r = next == occ_.end() ? n_ : *next;
    change(l, s, false);
    change(s, r, false);
    occ_.erase(it);
    change(l, r, true);
  }
  std::vector<int> occupied() const { return {occ_.begin(), occ_.end()}; }
};
} // namespace eez::daily
