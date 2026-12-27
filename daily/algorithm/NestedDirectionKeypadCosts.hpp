// https://28q.github.io/eezCPLibrary/daily/algorithm/NestedDirectionKeypadCosts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedDirectionKeypadCosts.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <functional>
namespace eez::daily::board {
class NestedDirectionKeypadCosts {
  using U = std::uint64_t;
  using Table = std::vector<std::vector<U>>;
  static Table layer(const std::vector<std::string> &pad, const std::string &symbols,
                     const Table &up) {
    int n = symbols.size(), h = pad.size(), w = pad[0].size();
    std::vector<Cell> p(n);
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        if (pad[i][j] != ' ') {
          p[symbols.find(pad[i][j])] = {i, j};
        }
      }
    }
    Table result(n, std::vector<U>(n, UINT64_MAX));
    for (int a = 0; a < n; ++a) {
      std::vector<U> d(n * 5, UINT64_MAX);
      using P = std::pair<U, int>;
      std::priority_queue<P, std::vector<P>, std::greater<P>> q;
      d[5 * a + 4] = 0;
      q.emplace(0, 5 * a + 4);
      while (!q.empty()) {
        auto [cost, s] = q.top();
        q.pop();
        if (cost != d[s]) {
          continue;
        }
        int at = s / 5, last = s % 5;
        result[a][at] = std::min(result[a][at], cost + up[last][4]);
        for (int k = 0; k < 4; ++k) {
          int y = p[at].r + detail::dr[k], x = p[at].c + detail::dc[k];
          if (y < 0 || x < 0 || y >= h || x >= w || pad[y][x] == ' ') {
            continue;
          }
          int v = 5 * int(symbols.find(pad[y][x])) + k;
          U nc = cost + up[last][k];
          if (nc < d[v]) {
            d[v] = nc;
            q.emplace(nc, v);
          }
        }
      }
    }
    return result;
  }
  Table costs;
  std::string digit = "0123456789A";

public:
  explicit NestedDirectionKeypadCosts(int count) {
    if (count < 0 || count > 25) {
      throw std::invalid_argument("keypad layers");
    }
    Table d(5, std::vector<U>(5, 1));
    for (int i = 0; i < count; ++i) {
      d = layer({" ^A", "<v>"}, "^>v<A", d);
    }
    costs = layer({"789", "456", "123", " 0A"}, digit, d);
  }
  U presses(const std::string &known) const {
    U sum = 0;
    int prev = 10;
    for (char c : known) {
      auto p = digit.find(c);
      if (p == std::string::npos) {
        throw std::invalid_argument("numeric keypad symbol");
      }
      U x = costs[prev][p];
      if (sum > UINT64_MAX - x) {
        throw std::overflow_error("key presses");
      }
      sum += x;
      prev = int(p);
    }
    return sum;
  }
};
} // namespace eez::daily::board
