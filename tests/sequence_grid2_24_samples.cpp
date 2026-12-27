#include "../daily/algorithm/VerticalCorridorDistance.hpp"
#include "../daily/algorithm/DownhillSinkLabels.hpp"
#include "../daily/algorithm/OrderedStripeRepainting.hpp"
#include "../daily/algorithm/LexicographicLitterRoute.hpp"
#include "../daily/algorithm/KnightPassGridRoute.hpp"
#include "../daily/algorithm/CoveredRowColumnSelection.hpp"
#include "../daily/algorithm/BudgetedLossWaiverPath.hpp"
#include "../daily/algorithm/OrderedSkewerPacking.hpp"
#include "../daily/algorithm/MaskingTapeRegions.hpp"
#include "../daily/algorithm/RainbowRotationGroups.hpp"
#include <iostream>
using namespace eez::daily::board;
int get() {
  int x;
  std::cin >> x;
  return x;
}
Bits rows(int h) {
  Bits b(h);
  for (auto &s : b) {
    std::cin >> s;
  }
  return b;
}
Matrix mat(int h, int w) {
  Matrix a(h, std::vector<std::int32_t>(w));
  for (auto &r : a) {
    for (auto &x : r) {
      x = get();
    }
  }
  return a;
}
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string s = argv[1];
  if (s == "abc365_f") {
    int n = get();
    std::vector<std::pair<int, int>> b(n);
    for (auto &[l, r] : b) {
      l = get();
      r = get();
    }
    VerticalCorridorDistance q(b);
    for (int nQ = get(); nQ-- > 0;) {
      int l = get() - 1, y = get(), r = get() - 1, z = get();
      std::cout << q.distance(l, y, r, z) << '\n';
    }
  } else if (s == "joi2017yo_e") {
    int h = get(), w = get(), sum = 0;
    auto b = downhill_sink_labels(mat(h, w));
    for (auto &row : b) {
      sum += std::count(row.begin(), row.end(), -1);
    }
    std::cout << sum;
  } else if (s == "joi2016yo_c") {
    int h = get();
    get();
    std::cout << ordered_stripe_repainting(rows(h), "WBR")->first;
  } else if (s == "joi2018ho_c") {
    int h = get();
    get();
    std::cout << ordered_skewer_packing(rows(h));
  } else if (s == "joi2008ho_e") {
    int w = get(), h = get(), n = get();
    std::vector<std::array<int, 4>> rs(n);
    for (auto &r : rs) {
      for (auto &x : r) {
        x = get();
      }
    }
    std::cout << masking_tape_regions(w, h, rs).size();
  } else if (s == "boj1445") {
    int h = get(), w = get();
    auto b = rows(h);
    Cell a{}, z{};
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        if (b[r][c] == 'S') {
          a = {r, c};
          b[r][c] = '.';
        }
        if (b[r][c] == 'F') {
          z = {r, c};
          b[r][c] = '.';
        }
      }
    }
    auto p = lexicographic_litter_route(b, a, z);
    if (!p) {
      return 2;
    }
    std::cout << p->first << ' ' << p->second;
  } else if (s == "boj1600") {
    int k = get(), w = get(), h = get();
    Bits b(h, std::string(w, '0'));
    for (auto &row : b) {
      for (auto &x : row) {
        x = '0' + get();
      }
    }
    std::cout << knight_pass_grid_route(b, {0, 0}, {h - 1, w - 1}, k);
  } else if (s == "boj21609") {
    int n = get();
    get();
    std::cout << rainbow_rotation_groups(mat(n, n)).first;
  } else if (s == "lc3418") {
    int h = get(), w = get();
    std::cout << *budgeted_loss_waiver_path(mat(h, w), 2);
  } else if (s == "lc2397") {
    int h = get();
    get();
    int k = get();
    std::cout << covered_row_column_selection(rows(h), k).first;
  } else {
    return 1;
  }
}
