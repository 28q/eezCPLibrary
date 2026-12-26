#include "../daily/algorithm/BoardDictionaryWords.hpp"
#include "../daily/algorithm/VisitEveryFloorPath.hpp"
#include "../daily/algorithm/ThresholdFloodProfile.hpp"
#include "../daily/algorithm/DistinctNeighborDigitColumns.hpp"
#include "../daily/algorithm/MaxSignedPathProduct.hpp"
#include "../daily/algorithm/ThreeCornerFruitTour.hpp"
#include "../daily/algorithm/ClockwiseVPattern.hpp"
#include "../daily/algorithm/BalancedCutWithDiscount.hpp"
#include "../daily/algorithm/RechargeLitterTour.hpp"
#include "../daily/algorithm/TopRhombusBorders.hpp"
#include <iostream>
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
Bits str(int h) {
  Bits v(h);
  for (auto &s : v) {
    std::cin >> s;
  }
  return v;
}
} // namespace
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string s = argv[1];
  int h = get(), w = get();
  if (s == "lc212") {
    auto b = str(h);
    auto dict = str(get());
    auto ans = board_dictionary_words(b, dict);
    std::sort(ans.begin(), ans.end());
    std::cout << ans.size() << '\n';
    for (auto z : ans) {
      std::cout << z << '\n';
    }
  } else if (s == "lc3568") {
    int cap = get();
    std::cout << recharge_litter_tour(str(h), cap).value_or(-1);
  } else {
    auto a = mat(h, w);
    if (s == "lc980") {
      Bits b(h, std::string(w, '.'));
      Cell st{}, en{};
      for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
          if (a[i][j] < 0) {
            b[i][j] = '#';
          }
          if (a[i][j] == 1) {
            st = {i, j};
          }
          if (a[i][j] == 2) {
            en = {i, j};
          }
        }
      }
      std::cout << visit_every_floor_path(b, st, en);
    } else if (s == "lc2503") {
      ThresholdFloodProfile p(a, {0, 0});
      int q = get();
      while (q--) {
        std::cout << p.count_below(get()) << ' ';
      }
    } else if (s == "lc3122") {
      std::cout << distinct_neighbor_digit_columns(a).changes;
    } else if (s == "lc1594") {
      auto v = max_signed_path_product(a);
      std::cout << (v ? *v % 1000000007 : -1);
    } else if (s == "lc3363") {
      std::cout << three_corner_fruit_tour(a);
    } else if (s == "lc3459") {
      std::cout << clockwise_v_pattern(a);
    } else if (s == "lc3548") {
      std::cout << (balanced_cut_with_discount(a) ? "true" : "false");
    } else if (s == "lc1878") {
      for (auto x : top_rhombus_borders(a)) {
        std::cout << x << ' ';
      }
    } else {
      return 1;
    }
  }
}
