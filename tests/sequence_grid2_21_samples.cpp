#include "../daily/algorithm/BitwiseMarginBoard.hpp"
#include "../daily/algorithm/NonnegativeRowColumnSummands.hpp"
#include "../daily/algorithm/ConnectedColorQuantities.hpp"
#include "../daily/algorithm/TwoRowDominoColorings.hpp"
#include "../daily/algorithm/PinnedRegularBinaryBoard.hpp"
#include "../daily/algorithm/NumberedCheckerRectangleSum.hpp"
#include "../daily/algorithm/ToggleDoorMazeRoute.hpp"
#include "../daily/algorithm/DistinctMarginMaximumBoard.hpp"
#include "../daily/algorithm/AllDirectionLabelPaths.hpp"
#include "../daily/algorithm/PeriodicWordBoardWalk.hpp"
#include <iostream>
#include <set>
using namespace eez::daily::board;
namespace {
int get() {
  int x;
  std::cin >> x;
  return x;
}
Bits rows(int h) {
  Bits a(h);
  for (auto &x : a) {
    std::cin >> x;
  }
  return a;
}
template <class T = int> auto vals(int n) {
  std::vector<T> a(n);
  for (auto &x : a) {
    std::cin >> x;
  }
  return a;
}
Matrix mat(int h, int w) {
  Matrix a(h);
  for (auto &r : a) {
    r = vals(w);
  }
  return a;
}
bool regions(const Matrix &g, const std::vector<int> &freq) {
  int h = g.size(), w = g[0].size(), n = h * w;
  std::vector<int> groups(freq.size()), count(freq.size());
  std::vector<bool> seen(n);
  for (int i = 0; i < n; ++i) {
    int x = g[i / w][i % w] - 1;
    if (x < 0 || x >= int(freq.size())) {
      return false;
    }
    ++count[x];
    if (seen[i]) {
      continue;
    }
    ++groups[x];
    std::vector<int> q{i};
    seen[i] = true;
    for (std::size_t z = 0; z < q.size(); ++z) {
      int t = q[z];
      for (int k = 0; k < 4; ++k) {
        int y = t / w + (k == 0) - (k == 1), u = t % w + (k == 2) - (k == 3);
        if (y >= 0 && y < h && u >= 0 && u < w && !seen[y * w + u] && g[y][u] == x + 1) {
          q.push_back(y * w + u);
          seen[y * w + u] = true;
        }
      }
    }
  }
  return count == freq && std::all_of(groups.begin(), groups.end(), [](int x) { return x == 1; });
}
} // namespace
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string s = argv[1];
  if (s == "abc164_f") {
    int n = get();
    auto r = vals(n), c = vals(n);
    auto x = vals<std::uint64_t>(n), y = vals<std::uint64_t>(n);
    std::string ro(n, 'A'), co = ro;
    for (int i = 0; i < n; ++i) {
      if (r[i]) {
        ro[i] = 'O';
      }
      if (c[i]) {
        co[i] = 'O';
      }
    }
    auto p = bitwise_margin_board(ro, co, x, y);
    if (!p) {
      std::cout << "-1";
      return 0;
    }
    for (int i = 0; i < n; ++i) {
      std::uint64_t row = r[i] ? 0 : ~std::uint64_t(0), col = c[i] ? 0 : ~std::uint64_t(0);
      for (int j = 0; j < n; ++j) {
        row = r[i] ? row | (*p)[i][j] : row & (*p)[i][j];
        col = c[i] ? col | (*p)[j][i] : col & (*p)[j][i];
      }
      if (row != x[i] || col != y[i]) {
        return 2;
      }
    }
    std::cout << "VALID";
  } else if (s == "arc115_b") {
    int n = get();
    auto a = mat(n, n);
    auto p = nonnegative_row_column_summands(a);
    if (!p) {
      std::cout << "No";
      return 0;
    }
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        if (p->first[i] < 0 || p->second[j] < 0 ||
            p->first[i] + std::int64_t(p->second[j]) != a[i][j]) {
          return 2;
        }
      }
    }
    std::cout << "VALID";
  } else if (s == "arc080_b") {
    int h = get(), w = get(), n = get();
    auto f = vals(n);
    if (!regions(connected_color_quantities(h, w, f), f)) {
      return 2;
    }
    std::cout << "VALID";
  } else if (s == "arc081_b") {
    int n = get();
    auto g = rows(2);
    std::string z;
    for (int i = 0; i < n;) {
      if (g[0][i] == g[1][i]) {
        z += 'V';
        ++i;
      } else {
        z += 'H';
        i += 2;
      }
    }
    std::cout << two_row_domino_colorings(z, 3, 1000000007);
  } else if (s == "arc176_a") {
    int n = get(), k = get();
    std::vector<Cell> pins;
    for (int j = 0; j < k; ++j) {
      int r = get(), c = get();
      pins.push_back({r - 1, c - 1});
    }
    auto v = pinned_regular_binary_board(n, k, pins);
    std::set<std::pair<int, int>> cs;
    std::vector<int> r(n), c(n);
    for (auto [y, x] : v) {
      if (y < 0 || y >= n || x < 0 || x >= n || !cs.emplace(y, x).second) {
        return 2;
      }
      ++r[y];
      ++c[x];
    }
    for (int j = 0; j < n; ++j) {
      if (r[j] != k || c[j] != k) {
        return 2;
      }
    }
    for (auto [y, x] : pins) {
      if (!cs.contains({y, x})) {
        return 2;
      }
    }
    std::cout << "VALID";
  } else if (s == "abc269_f") {
    get();
    int w = get();
    for (int q = get(); q > 0; --q) {
      int a = get(), b = get(), c = get(), d = get();
      std::cout << numbered_checker_rectangle_sum(w, a - 1, c - 1, b, d, 998244353) << '\n';
    }
  } else if (s == "abc420_d") {
    int h = get();
    get();
    std::cout << toggle_door_maze_route(rows(h));
  } else if (s == "abc433_e") {
    for (int t = get(); t > 0; --t) {
      int h = get(), w = get();
      auto r = vals(h), c = vals(w);
      auto p = distinct_margin_maximum_board(r, c);
      if (!p) {
        std::cout << "No\n";
        continue;
      }
      std::set<int> all;
      std::vector<int> mx(w);
      for (int i = 0; i < h; ++i) {
        if (*std::max_element((*p)[i].begin(), (*p)[i].end()) != r[i]) {
          return 2;
        }
        for (int j = 0; j < w; ++j) {
          int x = (*p)[i][j];
          if (x < 1 || x > h * w || !all.insert(x).second) {
            return 2;
          }
          mx[j] = std::max(mx[j], x);
        }
      }
      if (mx != c) {
        return 2;
      }
      std::cout << "VALID\n";
    }
  } else if (s == "keyence2021_c") {
    int h = get(), w = get(), k = get();
    Bits a(h, std::string(w, '?'));
    for (int j = 0; j < k; ++j) {
      int r = get(), c = get();
      std::cin >> a[r - 1][c - 1];
    }
    std::cout << all_direction_label_paths(a);
  } else if (s == "abc308_d") {
    int h = get(), w = get();
    std::cout << (periodic_word_board_walk(rows(h), "snuke", {0, 0}, {h - 1, w - 1}) < 0 ? "No"
                                                                                         : "Yes");
  } else {
    return 1;
  }
}
