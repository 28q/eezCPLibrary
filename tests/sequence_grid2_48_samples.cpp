#include "../daily/algorithm/TangentCircleRingGaps.hpp"
#include "../daily/algorithm/CenterReturnBilliards.hpp"
#include "../daily/algorithm/NestedCircularOrbits.hpp"
#include "../daily/algorithm/ColoredShapeOverprint.hpp"
#include "../daily/algorithm/MorleyTrisectorTriangle.hpp"
#include "../daily/algorithm/CongruentSquareSheetChoice.hpp"
#include "../daily/algorithm/FilledPolygonInkGroups.hpp"
#include "../daily/algorithm/ApproachSignedArrowMaze.hpp"
#include "../daily/algorithm/OverlappingSquareCarpets.hpp"
#include "../daily/algorithm/OffsetMemoryPairLayouts.hpp"
#include <iostream>
#include <sstream>
using namespace eez::daily::board;
using std::cin;
using std::cout;
int take() {
  int x;
  cin >> x;
  return x;
}
long double realnum() {
  long double x;
  cin >> x;
  return x;
}
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string k = argv[1];
  auto eq = [](auto a, auto b, long double e) { return std::abs(a - b) <= e; };
  if (k == "uva10283") {
    int r = take(), n = take();
    auto z = tangent_circle_ring_gaps(r, n);
    bool ok = true;
    for (auto x : {z.radius, z.center_area, z.rim_area}) {
      if (!eq(x, realnum(), 1e-7L)) {
        ok = false;
      }
    }
    if (ok) {
      cout << "OK";
    }
  } else if (k == "uva10387") {
    int w = take(), h = take(), s = take(), m = take(), n = take();
    auto z = center_return_billiards(w, h, s, m, n);
    long double ans = realnum(), v = realnum();
    if (eq(z.degrees, ans, .0051L) && eq(z.speed, v, .0051L)) {
      cout << "OK";
    }
  } else if (k == "uva10466") {
    int n = take(), t = take();
    std::vector<CircularOrbit> a(n);
    for (auto &x : a) {
      x = {take(), take()};
    }
    bool ok = true;
    for (auto p : nested_circular_orbits(a, t)) {
      if (!eq(std::abs(p), realnum(), .000051L)) {
        ok = false;
      }
    }
    if (ok) {
      cout << "OK";
    }
  } else if (k == "uva10823") {
    int n = take(), q = take();
    std::vector<ColorInkShape> a(n);
    for (auto &z : a) {
      std::string t;
      cin >> t;
      z = {t == "CIRCLE", take(), take(), take(), {take(), take(), take()}};
    }
    while (q--) {
      int x = take(), y = take();
      for (auto c : colored_shape_overprint(a, x, y)) {
        cout << c << " ";
      }
    }
  } else if (k == "uva11178") {
    std::array<MorleyPoint, 3> p;
    for (auto &v : p) {
      v = {realnum(), realnum()};
    }
    bool ok = true;
    for (auto z : morley_trisector_triangle(p[0], p[1], p[2])) {
      auto x = realnum(), y = realnum();
      if (std::abs(z - MorleyPoint{x, y}) > 1e-5L) {
        ok = false;
      }
    }
    if (ok) {
      cout << "OK";
    }
  } else if (k == "uva11207") {
    std::vector<std::pair<int, int>> s(take());
    for (auto &z : s) {
      z = {take(), take()};
    }
    cout << congruent_square_sheet_choice(s, 4).sheet + 1;
  } else if (k == "uva11665") {
    std::vector<std::vector<InkPolygonPoint>> p(take());
    for (auto &r : p) {
      r.resize(take());
      for (auto &z : r) {
        z = {take(), take()};
      }
    }
    cout << filled_polygon_ink_groups(p).count;
  } else if (k == "uva816") {
    Cell s{take() - 1, take() - 1};
    std::string dirs = "NESW", ts = "LFR";
    char d;
    cin >> d;
    Cell g{take() - 1, take() - 1};
    std::vector<std::vector<ArrowSigns>> a(9, std::vector<ArrowSigns>(9));
    for (int r = take(); r; r = take()) {
      int c = take() - 1;
      std::string t;
      while (cin >> t && t != "*") {
        for (std::size_t i = 1; i < t.size(); ++i) {
          a[r - 1][c][dirs.find(t[0])] |= 1U << ts.find(t[i]);
        }
      }
    }
    auto v = approach_signed_arrow_maze(a, s, int(dirs.find(d)), g);
    if (!v) {
      cout << -1;
    } else {
      for (auto p : *v) {
        cout << p.r + 1 << " " << p.c + 1 << " ";
      }
    }
  } else if (k == "aoj1128") {
    int w = take(), h = take();
    Bits a(h, std::string(w, '0'));
    for (auto &r : a) {
      for (char &c : r) {
        c = char('0' + take());
      }
    }
    cout << overlapping_square_carpets(a).size();
  } else if (k == "aoj1103") {
    std::vector<Cell> off;
    for (int i = 0; i < 4; ++i) {
      int x = take(), y = take();
      off.push_back({y, x});
    }
    cout << offset_memory_pair_layouts(4, 4, off);
  } else {
    return 2;
  }
}
