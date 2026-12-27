// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicDuplicateStackErasure.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicDuplicateStackErasure.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> periodic_duplicate_stack_erasure(const std::vector<int> &a,
                                                         std::uint64_t repeats) {
  using U = std::uint64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("period too long");
  }
  int n = int(a.size());
  if (!n || !repeats) {
    return {};
  }
  if (repeats > std::numeric_limits<U>::max() / U(n)) {
    throw std::overflow_error("expanded length too large");
  }
  U total = U(n) * repeats;
  std::map<int, int> following;
  std::vector<int> dist(n);
  for (int i = 2 * n - 1; i >= 0; --i) {
    int x = a[i % n];
    if (i < n) {
      dist[i] = following.at(x) - i + 1;
    }
    following[x] = i;
  }
  std::vector<U> visit(n);
  std::vector<bool> seen(n);
  U at = 0;
  bool jumped = false;
  while (at < total) {
    int i = int(at % n);
    U step = U(dist[i]);
    if (!jumped && seen[i]) {
      U cycle = at - visit[i];
      at += (total - at) / cycle * cycle;
      jumped = true;
      if (at == total) {
        break;
      }
    }
    seen[i] = true;
    visit[i] = at;
    if (step > total - at) {
      break;
    }
    at += step;
  }
  std::vector<int> stack;
  std::map<int, int> position;
  while (at < total) {
    int x = a[at++ % n];
    auto it = position.find(x);
    if (it == position.end()) {
      position[x] = int(stack.size());
      stack.push_back(x);
    } else {
      int first = it->second;
      while (int(stack.size()) > first) {
        position.erase(stack.back());
        stack.pop_back();
      }
    }
  }
  return stack;
}
} // namespace eez::daily
