#include "../daily/algorithm/ClosedGridWalkCosts.hpp"
#include "../daily/algorithm/CornerCoasterTour.hpp"
#include "../daily/algorithm/DigitJumpBoard.hpp"
#include "../daily/algorithm/FirstFitNotebookStickers.hpp"
#include "../daily/algorithm/NumberedChessTour.hpp"
#include "../daily/algorithm/PostmanAltitudeBand.hpp"
#include "../daily/algorithm/TracedFenceGates.hpp"
#include "../daily/algorithm/TwoBreedPasture.hpp"
#include "../daily/algorithm/DualCoastDrainage.hpp"
#include "../daily/algorithm/KnightSurvivalProbability.hpp"
#include <iostream>
#include <iomanip>
using namespace eez::daily::board;
namespace {
int get() {
  int x;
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
  if (s == "cf1517d") {
    int h = get(), w = get(), k = get();
    auto right = mat(h, w - 1), down = mat(h - 1, w);
    for (auto const &row : closed_grid_walk_costs(h, w, right, down, k)) {
      for (auto x : row) {
        std::cout << x << ' ';
      }
      std::cout << '\n';
    }
  } else if (s == "boj2873") {
    int h = get(), w = get();
    std::cout << corner_coaster_tour(mat(h, w)).moves;
  } else if (s == "boj1103") {
    int h = get();
    get();
    std::cout << digit_jump_board(chars(h), {0, 0}).value_or(-1);
  } else if (s == "boj18808") {
    int h = get(), w = get(), k = get();
    std::vector<Bits> st;
    while (k--) {
      int r = get(), c = get();
      Bits b(r, std::string(c, '0'));
      for (auto &row : b) {
        for (auto &x : row) {
          x += get();
        }
      }
      st.push_back(b);
    }
    auto b = first_fit_notebook_stickers(h, w, st).board;
    int ans = 0;
    for (auto row : b) {
      ans += std::count(row.begin(), row.end(), '1');
    }
    std::cout << ans;
  } else if (s == "boj16952") {
    int n = get();
    auto [d, t] = numbered_chess_tour(mat(n, n));
    std::cout << d << ' ' << t;
  } else if (s == "boj2842") {
    int n = get();
    auto b = chars(n);
    Cell p{};
    std::vector<Cell> home;
    for (int r = 0; r < n; ++r) {
      for (int c = 0; c < n; ++c) {
        if (b[r][c] == 'P') {
          p = {r, c};
        }
        if (b[r][c] == 'K') {
          home.push_back({r, c});
        }
      }
    }
    std::cout << postman_altitude_band(mat(n, n), p, home).width;
  } else if (s == "gates") {
    get();
    std::string p;
    std::cin >> p;
    std::cout << traced_fence_gates(p);
  } else if (s == "moo") {
    int n = get();
    auto x = two_breed_pasture(mat(n, n));
    std::cout << x.one << ' ' << x.two;
  } else if (s == "lc417") {
    int h = get(), w = get();
    for (auto p : dual_coast_drainage(mat(h, w))) {
      std::cout << p.r << ' ' << p.c << '\n';
    }
  } else if (s == "lc688") {
    int n = get(), k = get(), r = get(), c = get();
    std::cout << std::fixed << std::setprecision(5) << knight_survival_probability(n, n, {r, c}, k);
  } else {
    return 1;
  }
}
