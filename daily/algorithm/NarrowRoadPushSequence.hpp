// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NarrowRoadPushSequence.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NarrowRoadPushSequence.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct NarrowRoadPushes {
  std::vector<std::int64_t> positions, work;
};
inline NarrowRoadPushes narrow_road_push_sequence(const std::vector<int> &a,
                                                  const std::vector<std::pair<int, int>> &moves) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  int n = int(a.size());
  std::map<int, I> runs;
  for (int i = 0; i < n; ++i) {
    if (i && a[i - 1] >= a[i]) {
      throw std::invalid_argument("positions not increasing");
    }
    I v = I(a[i]) - i;
    if (runs.empty() || runs.rbegin()->second != v) {
      runs.emplace_hint(runs.end(), i, v);
    }
  }
  runs.emplace_hint(runs.end(), n, 0);
  auto split = [&](int i) {
    auto it = runs.lower_bound(i);
    if (it->first == i) {
      return it;
    }
    return runs.emplace_hint(it, i, std::prev(it)->second);
  };
  NarrowRoadPushes out;
  out.work.reserve(moves.size());
  for (auto [i, to] : moves) {
    if (i < 0 || i >= n) {
      throw std::out_of_range("person index");
    }
    I v = I(to) - i, cur = std::prev(runs.upper_bound(i))->second, work = 0;
    if (cur < v) {
      auto it = split(i);
      while (it->first < n && it->second < v) {
        auto nx = std::next(it);
        work += (v - it->second) * (nx->first - it->first);
        runs.erase(it);
        it = nx;
      }
      runs.emplace_hint(it, i, v);
    } else if (cur > v) {
      auto nx = split(i + 1);
      int end = i + 1;
      while (nx != runs.begin()) {
        auto it = std::prev(nx);
        if (it->second <= v) {
          break;
        }
        work += (it->second - v) * (end - it->first);
        end = it->first;
        runs.erase(it);
      }
      runs.emplace_hint(nx, end, v);
    }
    out.work.push_back(work);
  }
  out.positions.resize(n);
  for (auto it = runs.begin(); it->first < n; ++it) {
    for (int j = it->first; j < std::next(it)->first; ++j) {
      out.positions[j] = it->second + j;
    }
  }
  return out;
}
} // namespace eez::daily
