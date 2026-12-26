#include "../daily/algorithm/PeriodicInkRectangle.hpp"
#include "../daily/algorithm/CandyCrossTotals.hpp"
#include "../daily/algorithm/SparseThreeWindowHistogram.hpp"
#include "../daily/algorithm/MainStreetGridFare.hpp"
#include "../daily/algorithm/MitmGridXorPaths.hpp"
#include "../daily/algorithm/SmallTatamiCount.hpp"
#include "../daily/algorithm/ClearDiamondCenters.hpp"
#include "../daily/algorithm/AllIncreasingGridWalks.hpp"
#include "../daily/algorithm/LadderRowConfigurations.hpp"
#include "../daily/algorithm/RookStoneCut.hpp"
#include <iostream>
using namespace eez::daily::board;
namespace {
int get() {
  int x;
  std::cin >> x;
  return x;
}
std::int64_t big() {
  std::int64_t x;
  std::cin >> x;
  return x;
}
Matrix mat(int h, int w) {
  Matrix a(h, std::vector<std::int32_t>(w));
  for (auto &row : a) {
    for (auto &v : row) {
      v = get();
    }
  }
  return a;
}
Bits chars(int h) {
  Bits a(h);
  for (auto &row : a) {
    std::cin >> row;
  }
  return a;
}
} // namespace
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string s = argv[1];
  if (s == "abc331_d") {
    int n = get(), q = get();
    auto b = chars(n);
    for (auto &r : b) {
      for (auto &x : r) {
        x = x == 'B' ? '1' : '0';
      }
    }
    PeriodicInkRectangle t(b);
    while (q--) {
      auto i = big(), j = big(), u = big(), v = big();
      std::cout << t.count(i, j, u + 1, v + 1) << '\n';
    }
  } else if (s == "abc023_c") {
    int h = get(), w = get(), k = get(), n = get();
    std::vector<Cell> b;
    while (n--) {
      b.push_back({get() - 1, get() - 1});
    }
    std::cout << candy_cross_totals(h, w, b, k);
  } else if (s == "arc061_b") {
    int h = get(), w = get(), n = get();
    std::vector<Cell> b;
    while (n--) {
      b.push_back({get() - 1, get() - 1});
    }
    for (auto x : sparse_three_window_histogram(h, w, b)) {
      std::cout << x << '\n';
    }
  } else if (s == "abc258_f") {
    int count = get();
    while (count--) {
      auto b = big(), k = big(), x = big(), y = big(), u = big(), v = big();
      std::cout << main_street_grid_fare(b, k, x, y, u, v) << '\n';
    }
  } else if (s == "abc271_f") {
    int n = get();
    std::cout << mitm_grid_xor_paths(mat(n, n), 0);
  } else if (s == "abc196_d") {
    int h = get(), w = get(), a = get(), b = get();
    std::cout << small_tatami_count(h, w, a, b);
  } else if (s == "abc018_3") {
    int h = get();
    get();
    int k = get();
    auto b = chars(h);
    for (auto &row : b) {
      for (auto &x : row) {
        x = x == 'o' ? '1' : '0';
      }
    }
    std::cout << clear_diamond_centers(b, k - 1).size();
  } else if (s == "abc037_d") {
    int h = get(), w = get();
    std::cout << all_increasing_grid_walks(mat(h, w), 1000000007).total;
  } else if (s == "abc113_d") {
    int h = get(), w = get(), k = get();
    std::cout << ladder_row_configurations(h, w, 0, 1000000007)[k - 1];
  } else if (s == "arc074_d") {
    int h = get();
    get();
    auto x = rook_stone_cut(chars(h));
    std::cout << (x ? static_cast<int>(x->size()) : -1);
  } else {
    return 1;
  }
}
