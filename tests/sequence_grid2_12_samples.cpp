#include "../daily/algorithm/FallingBlockLayerTimes.hpp"
#include "../daily/algorithm/BrickFloorTileDistance.hpp"
#include "../daily/algorithm/MarkedLatticeSquares.hpp"
#include "../daily/algorithm/NoRepeatMonotonePaths.hpp"
#include "../daily/algorithm/EarliestBingoDraw.hpp"
#include "../daily/algorithm/ConnectedRedSelections.hpp"
#include "../daily/algorithm/ExpectedMarkedBounds.hpp"
#include "../daily/algorithm/HalfTurnRowColumnOrder.hpp"
#include "../daily/algorithm/TwoRookReachCount.hpp"
#include "../daily/algorithm/ThreeDisjointSquares.hpp"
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
  if (s == "abc391_d") {
    int p = get(), w = get();
    std::vector<std::pair<int, std::int64_t>> a(p);
    for (auto &x : a) {
      x = {get() - 1, big()};
    }
    auto t = falling_block_layer_times(w, a);
    int q = get();
    while (q--) {
      auto now = big();
      int id = get() - 1;
      std::cout << (!t[id] || *t[id] > now ? "Yes" : "No") << '\n';
    }
  } else if (s == "abc347_f") {
    int n = get(), k = get();
    std::cout << three_disjoint_squares(mat(n, n), k)->sum;
  } else if (s == "abc297_f") {
    int h = get(), w = get(), k = get();
    std::cout << expected_marked_bounds(h, w, k);
  } else if (s == "abc211_e") {
    int n = get(), k = get();
    auto b = chars(n);
    for (auto &row : b) {
      for (char &x : row) {
        x = x == '.' ? '1' : '0';
      }
    }
    std::cout << connected_red_selections(b, k);
  } else if (s == "abc275_c") {
    auto b = chars(9);
    for (auto &row : b) {
      for (char &x : row) {
        x = x == '#' ? '1' : '0';
      }
    }
    std::cout << marked_lattice_squares(b);
  } else if (s == "abc293_c") {
    int h = get(), w = get();
    std::cout << no_repeat_monotone_paths(mat(h, w));
  } else if (s == "abc355_c") {
    int n = get(), t = get();
    std::vector<Cell> ds;
    while (t--) {
      int x = get() - 1;
      ds.push_back({x / n, x % n});
    }
    auto b = earliest_bingo_draw(n, ds);
    std::cout << (b ? static_cast<std::int64_t>(b->turn) : -1);
  } else if (s == "arc095_c") {
    int h = get();
    get();
    std::cout << (half_turn_row_column_order(chars(h)) ? "YES" : "NO");
  } else if (s == "abc359_c") {
    auto x = big(), y = big(), t = big(), u = big();
    std::cout << brick_floor_tile_distance(x, y, t, u);
  } else if (s == "abc186_f") {
    int h = get(), w = get(), m = get();
    std::vector<Cell> b;
    while (m--) {
      b.push_back({get() - 1, get() - 1});
    }
    std::cout << two_rook_reach_count(h, w, b);
  } else {
    return 1;
  }
}
