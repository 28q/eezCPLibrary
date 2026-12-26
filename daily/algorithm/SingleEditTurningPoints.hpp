#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleEditTurningPoints.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleEditTurningPoints.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct TurningPointEdit {
  int count, index, value;
};
inline TurningPointEdit single_edit_turning_points(std::vector<int> a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = (int)a.size();
  auto turn = [&](int i) {
    return i > 0 && i + 1 < n &&
           ((a[i] > a[i - 1] && a[i] > a[i + 1]) || (a[i] < a[i - 1] && a[i] < a[i + 1]));
  };
  int initial = 0;
  for (int i = 1; i + 1 < n; ++i) {
    initial += turn(i);
  }
  TurningPointEdit answer{initial, -1, 0};
  for (int i = 0; i < n; ++i) {
    int old = a[i], before = turn(i - 1) + turn(i) + turn(i + 1);
    for (int j : {i - 1, i + 1}) {
      if (j >= 0 && j < n) {
        a[i] = a[j];
        int val = initial - before + turn(i - 1) + turn(i) + turn(i + 1);
        if (val < answer.count) {
          answer = {val, i, a[i]};
        }
      }
    }
    a[i] = old;
  }
  return answer;
}
} // namespace eez::daily
