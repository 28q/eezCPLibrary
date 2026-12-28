#include "../daily/algorithm/TwoColorKnightHole.hpp"
#include "../daily/algorithm/ColorWheelMonocycle.hpp"
#include "../daily/algorithm/EqualConnectedDistricts.hpp"
#include "../daily/algorithm/GoAreaTerritoryScore.hpp"
#include "../daily/algorithm/CyclicDominanceRounds.hpp"
#include "../daily/algorithm/RightWallVisitProfile.hpp"
#include "../daily/algorithm/EdgeWarningExplorers.hpp"
#include "../daily/algorithm/TriangularFieldCenters.hpp"
#include "../daily/algorithm/CenteredUniformSquareIndex.hpp"
#include "../daily/algorithm/PalaceGeneralEscapes.hpp"
#include <iostream>
#include <iomanip>
using namespace eez::daily::board;
using std::cin;
using std::cout;
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string k = argv[1];
  int h, w;
  if (k == "uva10422") {
    Bits a(5), b;
    for (auto &s : a) {
      std::getline(cin, s);
    }
    for (auto r : {"11111", "01111", "00 11", "00001", "00000"}) {
      b.emplace_back(r);
    }
    auto z = two_color_knight_hole(a, b);
    if (z) {
      cout << "Solvable in " << *z << " move(s).";
    } else {
      cout << "Unsolvable in less than 11 move(s).";
    }
  } else if (k == "uva10047") {
    cin >> h >> w;
    Bits g(h);
    Cell s{-1, -1}, t{-1, -1};
    for (int i = 0; i < h; ++i) {
      cin >> g[i];
      for (int j = 0; j < w; ++j) {
        if (g[i][j] == 'S') {
          s = {i, j};
        }
        if (g[i][j] == 'T') {
          t = {i, j};
        }
      }
    }
    auto z = color_wheel_monocycle(g, s, t);
    if (z) {
      cout << "minimum time = " << *z << " sec";
    } else {
      cout << "destination not reachable";
    }
  } else if (k == "uva11110") {
    cin >> h;
    Matrix a(h, std::vector<int>(h, h - 1));
    for (int c = 0; c < h - 1; ++c) {
      for (int i = 0; i < h; ++i) {
        int r, j;
        cin >> r >> j;
        a[r - 1][j - 1] = c;
      }
    }
    cout << (equal_connected_districts(a, h).equal_connected ? "good" : "wrong");
  } else if (k == "uva852") {
    Bits b(9);
    for (auto &r : b) {
      cin >> r;
    }
    auto z = go_area_territory_score(b);
    cout << "Black " << z.black << " White " << z.white;
  } else if (k == "uva12187") {
    int q, t;
    cin >> q >> h >> w >> t;
    Matrix a(h, std::vector<int>(w));
    for (auto &r : a) {
      for (int &x : r) {
        cin >> x;
      }
    }
    for (auto &r : cyclic_dominance_rounds(a, q, t).board) {
      for (int i = 0; i < w; ++i) {
        if (i) {
          cout << ' ';
        }
        cout << r[i];
      }
      cout << '\n';
    }
  } else if (k == "uva556") {
    cin >> h >> w;
    Bits a(h);
    for (auto &r : a) {
      cin >> r;
    }
    auto z = right_wall_visit_profile(a, {h - 1, 0}, 1);
    if (z.end != WallWalkEnd::returned) {
      return 2;
    }
    int hist[5]{};
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        if (a[i][j] == '0') {
          ++hist[z.entries[i][j]];
        }
      }
    }
    for (int i = 0; i < 5; ++i) {
      cout << std::setw(3) << hist[i];
    }
  } else if (k == "uva118") {
    cin >> w >> h;
    std::vector<EdgeExplorer> v;
    int x, y;
    char d;
    std::string f, key = "NESW";
    while (cin >> x >> y >> d >> f) {
      v.push_back({{h - y, x}, int(key.find(d)), f});
    }
    for (auto z : edge_warning_explorers(h + 1, w + 1, v)) {
      cout << z.position.c << ' ' << h - z.position.r << ' ' << key[z.dir]
           << (z.lost ? " LOST" : "") << '\n';
    }
  } else if (k == "uva10233") {
    unsigned x, y;
    cin >> x >> y;
    cout << std::fixed << std::setprecision(3) << triangular_field_distance(x, y);
  } else if (k == "uva10908") {
    int q;
    cin >> h >> w >> q;
    Bits b(h);
    for (auto &r : b) {
      cin >> r;
    }
    auto z = centered_uniform_square_index(b);
    cout << h << ' ' << w << ' ' << q << '\n';
    while (q--) {
      int i, j;
      cin >> i >> j;
      cout << z[i][j] << '\n';
    }
  } else if (k == "uva1589") {
    int n, r, c;
    cin >> n >> r >> c;
    std::vector<PalacePiece> a(n);
    for (auto &v : a) {
      cin >> v.type >> v.at.r >> v.at.c;
      --v.at.r;
      --v.at.c;
    }
    cout << (palace_general_escapes({r - 1, c - 1}, a).empty() ? "YES" : "NO");
  } else {
    return 2;
  }
}
