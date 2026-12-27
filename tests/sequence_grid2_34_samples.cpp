#include "../daily/algorithm/TwoRegionPaletteRepaint.hpp"
#include "../daily/algorithm/RemovableDividerSquareHole.hpp"
#include "../daily/algorithm/SlidingDistinctValueGap.hpp"
#include "../daily/algorithm/ParallelRectangleSectionCuts.hpp"
#include "../daily/algorithm/DualScanPatternCoverage.hpp"
#include "../daily/algorithm/BoundedColumnVariationChain.hpp"
#include "../daily/algorithm/PerimeterCommandRobot.hpp"
#include "../daily/algorithm/SquareAreaBisector.hpp"
#include "../daily/algorithm/FewMonotonePathCanvas.hpp"
#include "../daily/algorithm/MonotoneDigitPathInterval.hpp"
#include <iostream>
#include <cmath>
using namespace eez::daily::board;
using std::cin;
using std::cout;
Matrix mat() {
  int h, w;
  cin >> h >> w;
  Matrix a(h, std::vector<int>(w));
  for (auto &r : a) {
    for (auto &v : r) {
      cin >> v;
    }
  }
  return a;
}
std::vector<int> vi() {
  int n;
  cin >> n;
  std::vector<int> v(n);
  for (auto &e : v) {
    cin >> e;
  }
  return v;
}
bool paths(const std::vector<std::string> &b, int h, int w, int k) {
  if (detail::shape(b) != detail::Shape{h, w}) {
    return false;
  }
  std::vector<int> d(w);
  d[0] = 1;
  for (auto &r : b) {
    for (int j = 0; j < w; ++j) {
      if (r[j] == '#') {
        d[j] = 0;
      } else if (r[j] == '.') {
        if (j) {
          d[j] = std::min(k + 1, d[j] + d[j - 1]);
        }
      } else {
        return false;
      }
    }
  }
  return d.back() == k;
}
int main(int ac, char **av) {
  if (ac != 2) {
    return 2;
  }
  std::string n = av[1];
  if (n == "minimum-operations-to-write-the-letter-y-on-a-grid") {
    auto a = mat();
    cout << two_region_palette_repaint(a, letter_y_stencil(a.size())).edits;
  } else if (n == "maximize-area-of-square-hole-in-grid") {
    int h, w;
    cin >> h >> w;
    auto u = vi(), v = vi();
    for (auto &x : u) {
      --x;
    }
    for (auto &x : v) {
      --x;
    }
    auto z = removable_divider_square_hole(h + 1, w + 1, u, v);
    cout << std::int64_t(z.side) * z.side;
  } else if (n == "minimum-absolute-difference-in-sliding-submatrix") {
    auto a = mat();
    int k;
    cin >> k;
    for (auto &r : sliding_distinct_value_gap(a, k)) {
      for (auto v : r) {
        cout << v << ' ';
      }
    }
  } else if (n == "check-if-grid-can-be-cut-into-sections") {
    int extent;
    cin >> extent;
    std::vector<std::array<int, 4>> b;
    for (auto &r : mat()) {
      b.push_back({r[0], r[1], r[2], r[3]});
    }
    cout << bool(parallel_rectangle_section_cuts(b, 3));
  } else if (n == "count-cells-in-overlapping-horizontal-and-vertical-substrings") {
    int h, w;
    cin >> h >> w;
    std::vector<std::string> a(h, std::string(w, ' '));
    for (auto &r : a) {
      for (auto &c : r) {
        cin >> c;
      }
    }
    std::string s;
    cin >> s;
    cout << dual_scan_pattern_coverage(a, s).count;
  } else if (n == "maximum-consistent-columns-in-a-grid") {
    auto a = mat();
    int l;
    cin >> l;
    cout << bounded_column_variation_chain(a, l).size();
  } else if (n == "walking-robot-simulation-ii") {
    int w, h, q;
    cin >> w >> h >> q;
    PerimeterCommandRobot b(w, h);
    while (q--) {
      std::string s;
      cin >> s;
      if (s == "step") {
        int k;
        cin >> k;
        b.step(k);
      } else if (s == "getPos") {
        auto p = b.pose();
        cout << p.x << ' ' << p.y << ' ';
      } else if (s == "getDir") {
        cout << b.pose().direction << ' ';
      } else {
        return 2;
      }
    }
  } else if (n.starts_with("separate-squares")) {
    std::vector<std::array<int, 3>> s;
    for (auto &r : mat()) {
      s.push_back({r[0], r[1], r[2]});
    }
    double expected;
    cin >> expected;
    auto y = square_area_bisector(s, n == "separate-squares-ii");
    if (y && std::abs(expected - (y->base_y + double(y->numerator) / y->denominator)) <= 1e-5) {
      cout << "OK";
    }
  } else if (n.starts_with("create-grid-with")) {
    int h, w, k = 1, m;
    cin >> h >> w;
    if (n.find("-k-") != std::string::npos) {
      cin >> k;
    }
    cin >> m;
    std::vector<std::string> e(m);
    for (auto &r : e) {
      cin >> r;
    }
    auto b = few_monotone_path_canvas(h, w, k);
    if ((!m && !b) || (m && b && paths(*b, h, w, k) && paths(e, h, w, k))) {
      cout << "OK";
    }
  } else if (n == "count-good-integers-on-a-grid-path") {
    std::uint64_t l, r;
    std::string s;
    cin >> l >> r >> s;
    cout << monotone_digit_path_interval(l, r, s);
  } else {
    return 2;
  }
}
