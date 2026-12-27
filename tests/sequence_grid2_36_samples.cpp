#include "../daily/algorithm/AxisStrokeOverlapCount.hpp"
#include "../daily/algorithm/TransparentDotFolds.hpp"
#include "../daily/algorithm/InfiniteNeighborhoodImage.hpp"
#include "../daily/algorithm/ForestEdgeSightProfile.hpp"
#include "../daily/algorithm/LatticeRopeTrace.hpp"
#include "../daily/algorithm/RockShelfSandFill.hpp"
#include "../daily/algorithm/RotatingPreferenceCrowd.hpp"
#include "../daily/algorithm/PeriodicBlizzardCrossing.hpp"
#include "../daily/algorithm/SchematicNumberContacts.hpp"
#include "../daily/algorithm/EmptyBandGalaxyDistances.hpp"
#include <iostream>
using namespace eez::daily::board;
using std::cin;
using std::cout;
std::vector<std::string> read() {
  int h, w;
  cin >> h >> w;
  std::vector<std::string> a(h);
  for (auto &r : a) {
    cin >> r;
    if (int(r.size()) != w) {
      throw std::invalid_argument("fixture");
    }
  }
  return a;
}
std::vector<Cell> points(const std::vector<std::string> &a) {
  auto [h, w] = detail::shape(a);
  std::vector<Cell> p;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] == '#') {
        p.push_back({r, c});
      }
    }
  }
  return p;
}
int main(int ac, char **av) {
  if (ac != 2) {
    return 2;
  }
  std::string n = av[1];
  if (n == "aoc-2021-5") {
    int z;
    cin >> z;
    std::vector<std::array<int, 4>> a;
    while (z--) {
      std::array<int, 4> s;
      for (auto &i : s) {
        cin >> i;
      }
      if (s[0] == s[2] || s[1] == s[3]) {
        a.push_back(s);
      }
    }
    cout << axis_stroke_overlap_count(a);
  } else if (n == "aoc-2021-13") {
    int k;
    cin >> k;
    std::vector<Cell> a(k);
    for (auto &p : a) {
      cin >> p.c >> p.r;
    }
    cin >> k;
    std::vector<std::pair<char, int>> f(k);
    for (auto &[d, t] : f) {
      cin >> d >> t;
    }
    auto z = transparent_dot_folds(a, f);
    for (auto [r, c] : z.dots) {
      cout << c << ' ' << r << ' ';
    }
  } else if (n == "aoc-2021-20") {
    std::string t;
    cin >> t;
    for (auto &c : t) {
      c = c == '#' ? '1' : '0';
    }
    auto z = infinite_neighborhood_image(false, points(read()), t, 2);
    if (!z.background) {
      cout << z.exceptions.size();
    }
  } else if (n == "aoc-2022-8") {
    Matrix a;
    for (auto &r : read()) {
      std::vector<int> v;
      for (char c : r) {
        v.push_back(c - '0');
      }
      a.push_back(v);
    }
    cout << forest_edge_sight_profile(a).visible;
  } else if (n == "aoc-2022-9") {
    std::vector<std::pair<char, int>> moves;
    char d;
    int k;
    while (cin >> d >> k) {
      moves.emplace_back(d, k);
    }
    cout << lattice_rope_trace(2, moves).tail.size();
  } else if (n == "aoc-2022-14") {
    int m;
    cin >> m;
    std::vector<std::vector<Cell>> a(m);
    for (auto &v : a) {
      int k;
      cin >> k;
      v.resize(k);
      for (auto &p : v) {
        cin >> p.c >> p.r;
      }
    }
    cout << rock_shelf_sand_fill(a, {0, 500}, false).sand.size();
  } else if (n == "aoc-2022-23") {
    cout << rotating_preference_crowd(points(read()), 10).empty_ground;
  } else if (n == "aoc-2022-24") {
    auto z = periodic_blizzard_crossing(read());
    if (z) {
      cout << *z;
    }
  } else if (n == "aoc-2023-3") {
    cout << schematic_number_contacts(read()).sum;
  } else if (n == "aoc-2023-11") {
    auto a = read();
    for (auto &r : a) {
      for (auto &ch : r) {
        ch = ch == '#' ? '1' : '0';
      }
    }
    cout << empty_band_galaxy_distances(a, 2);
  } else {
    return 2;
  }
}
