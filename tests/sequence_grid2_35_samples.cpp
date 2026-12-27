#include "../daily/algorithm/IrregularKeypadStroke.hpp"
#include "../daily/algorithm/PixelPanelCommands.hpp"
#include "../daily/algorithm/TurningTubeLetterTrace.hpp"
#include "../daily/algorithm/DihedralPatchEnlargement.hpp"
#include "../daily/algorithm/FiniteManhattanTerritories.hpp"
#include "../daily/algorithm/ReadingOrderRailCollision.hpp"
#include "../daily/algorithm/AsteroidSightStations.hpp"
#include "../daily/algorithm/CascadingFlashRaster.hpp"
#include "../daily/algorithm/CrowdingSeatEquilibrium.hpp"
#include "../daily/algorithm/TwoPhaseTorusTraffic.hpp"
#include <iostream>
using namespace eez::daily::board;
using std::cin;
using std::cout;
std::vector<std::string> read() {
  int h, w;
  cin >> h >> w;
  std::vector<std::string> a(h);
  for (auto &s : a) {
    cin >> s;
    if (int(s.size()) != w) {
      throw std::invalid_argument("fixture width");
    }
    std::replace(s.begin(), s.end(), '_', ' ');
  }
  return a;
}
Bits pattern(std::string s) {
  Bits b(1);
  for (char c : s) {
    if (c == '/') {
      b.emplace_back();
    } else {
      b.back() += c == '#' ? '1' : '0';
    }
  }
  return b;
}
int main(int ac, char **av) {
  if (ac != 2) {
    return 2;
  }
  std::string n = av[1];
  if (n == "aoc-2016-2") {
    std::string s;
    std::vector<std::string> lines;
    while (cin >> s) {
      lines.push_back(s);
    }
    cout << irregular_keypad_stroke({"123", "456", "789"}, {1, 1}, lines).keys;
  } else if (n == "aoc-2016-8") {
    int h, w, t;
    cin >> h >> w >> t;
    PixelPanelCommands p(h, w);
    while (t--) {
      char op;
      int a, b;
      cin >> op >> a >> b;
      if (op == 'F') {
        p.light(a, b);
      } else if (op == 'C') {
        p.column_down(a, b);
      } else {
        p.row_right(a, b);
      }
    }
    for (auto &r : p.pixels()) {
      cout << r << '\n';
    }
  } else if (n == "aoc-2017-19") {
    auto z = turning_tube_letter_trace(read());
    if (z) {
      cout << z->letters;
    }
  } else if (n == "aoc-2017-21") {
    int t;
    cin >> t;
    std::string a, b, sep;
    std::vector<std::pair<Bits, Bits>> v;
    while (cin >> a >> sep >> b) {
      v.push_back({pattern(a), pattern(b)});
    }
    auto z = dihedral_patch_enlargement(pattern(".#./..#/###"), v, t);
    if (z) {
      for (auto &r : *z) {
        cout << r << '\n';
      }
    }
  } else if (n == "aoc-2018-6") {
    int k;
    cin >> k;
    std::vector<Cell> p(k);
    for (auto &c : p) {
      cin >> c.c >> c.r;
    }
    for (auto x : finite_manhattan_territories(p)) {
      if (x) {
        cout << *x;
      } else {
        cout << "inf";
      }
      cout << ' ';
    }
  } else if (n == "aoc-2018-13") {
    auto z = reading_order_rail_collision(read(), 100);
    if (z) {
      cout << z->at.c << ' ' << z->at.r;
    }
  } else if (n == "aoc-2019-10") {
    auto a = read();
    std::vector<Cell> ps;
    auto [h, w] = detail::shape(a);
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        if (a[r][c] == '#') {
          ps.push_back({r, c});
        }
      }
    }
    auto z = asteroid_sight_stations(ps);
    auto i = z.best.front();
    cout << ps[i].c << ' ' << ps[i].r << ' ' << z.visible[i];
  } else if (n == "aoc-2021-11") {
    int t;
    cin >> t;
    auto a = read();
    Matrix m;
    for (auto &r : a) {
      std::vector<int> v;
      for (char ch : r) {
        v.push_back(ch - '0');
      }
      m.push_back(v);
    }
    cout << cascading_flash_raster(m, t).total;
  } else if (n == "aoc-2020-11") {
    auto z = crowding_seat_equilibrium(read(), 1000);
    for (auto &r : z.board) {
      cout << r << '\n';
    }
    cout << z.occupied;
  } else if (n == "aoc-2021-25") {
    auto z = two_phase_torus_traffic(read(), 1000);
    if (z.stationary_tick) {
      cout << *z.stationary_tick;
    }
  } else {
    return 2;
  }
}
