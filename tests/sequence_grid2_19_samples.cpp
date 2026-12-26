#include "../daily/algorithm/SignedDifferenceMonotonePath.hpp"
#include "../daily/algorithm/RectangleMinimumSumProduct.hpp"
#include "../daily/algorithm/MonotoneWageJourney.hpp"
#include "../daily/algorithm/StrideLabelGridDistance.hpp"
#include "../daily/algorithm/AreaCappedRectangleLedger.hpp"
#include "../daily/algorithm/ExactSubboardOccurrences.hpp"
#include "../daily/algorithm/AllLampSubsetIllumination.hpp"
#include "../daily/algorithm/RectangleTokenAssignments.hpp"
#include "../daily/algorithm/MaximumZebraNeighbors.hpp"
#include "../daily/algorithm/ManhattanStationPair.hpp"
#include <iostream>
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
Matrix mat(int h, int w) {
  Matrix a(h, std::vector<std::int32_t>(w));
  for (auto &row : a) {
    for (auto &x : row) {
      x = get();
    }
  }
  return a;
}
} // namespace
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string s = argv[1];
  if (s == "abc147_e") {
    int h = get(), w = get();
    auto a = mat(h, w), b = mat(h, w);
    std::cout << signed_difference_monotone_path(a, b);
  } else if (s == "abc311_g") {
    int h = get(), w = get();
    std::cout << rectangle_minimum_sum_product(mat(h, w));
  } else if (s == "abc344_f") {
    int n = get();
    auto p = mat(n, n), r = mat(n, n - 1), d = mat(n - 1, n);
    std::cout << monotone_wage_journey(p, r, d);
  } else if (s == "abc089_d") {
    int h = get(), w = get(), d = get();
    StrideLabelGridDistance x(mat(h, w), d);
    for (int k = get(); k > 0; --k) {
      int l = get(), r = get();
      std::cout << x.distance(l, r) << '\n';
    }
  } else if (s == "abc005_4") {
    int n = get();
    AreaCappedRectangleLedger s0(mat(n, n));
    for (int k = get(); k > 0; --k) {
      std::cout << s0.best(get()).value() << '\n';
    }
  } else if (s == "abc054_b") {
    int h = get(), p = get();
    auto a = rows(h), b = rows(p);
    std::cout << (exact_subboard_occurrences(a, b).empty() ? "No" : "Yes");
  } else if (s == "hhkb2020_e") {
    int h = get();
    get();
    auto a = rows(h);
    for (auto &row : a) {
      for (auto &c : row) {
        c = c == '#' ? '1' : '0';
      }
    }
    std::cout << all_lamp_subset_illumination(a, 1000000007);
  } else if (s == "abc205_f") {
    int h = get(), w = get(), n = get();
    std::vector<std::array<int, 4>> v(n);
    for (auto &z : v) {
      for (int &p : z) {
        p = get();
      }
      --z[0];
      --z[1];
    }
    auto a = rectangle_token_assignments(h, w, v);
    std::cout << std::count_if(a.begin(), a.end(), [](auto &c) { return c.has_value(); });
  } else if (s == "abc193_f") {
    std::cout << maximum_zebra_neighbors(rows(get())).first;
  } else if (s == "abc210_d") {
    int h = get(), w = get(), c = get();
    std::cout << manhattan_station_pair(mat(h, w), c)->cost;
  } else {
    return 1;
  }
}
