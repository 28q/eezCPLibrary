#include "../daily/algorithm/SingleDepotCoverRadius.hpp"
#include "../daily/algorithm/VisitedCellSkipWalk.hpp"
#include "../daily/algorithm/RowRangeRectangle.hpp"
#include "../daily/algorithm/SightlineEliminationRounds.hpp"
#include "../daily/algorithm/SupportedLetterAssembly.hpp"
#include "../daily/algorithm/LipschitzRaiseClosure.hpp"
#include "../daily/algorithm/DoubleArmElbowPlots.hpp"
#include "../daily/algorithm/PascalSumTrail.hpp"
#include "../daily/algorithm/RectangularHoleSurvival.hpp"
#include "../daily/algorithm/TriangularPaintingDuel.hpp"
#include <iostream>
#include <set>
using namespace eez::daily::board;
using std::cin;
using std::cout;
Matrix mat(int h, int w) {
  Matrix a(h, std::vector<int>(w));
  for (auto &r : a) {
    for (int &x : r) {
      cin >> x;
    }
  }
  return a;
}
Bits rows(int h) {
  Bits a(h);
  for (auto &r : a) {
    cin >> r;
  }
  return a;
}
bool path_ok(int n, const std::vector<Cell> &p) {
  if (p.empty() || p.size() > 500 || p[0] != Cell{0, 0}) {
    return false;
  }
  std::array<std::array<std::int64_t, 501>, 501> tri{};
  for (int r = 0; r <= 500; ++r) {
    tri[r][0] = tri[r][r] = 1;
    for (int c = 1; c < r; ++c) {
      tri[r][c] = std::min<std::int64_t>(2000000000, tri[r - 1][c - 1] + tri[r - 1][c]);
    }
  }
  std::set<std::pair<int, int>> seen;
  std::int64_t sum = 0;
  for (std::size_t i = 0; i < p.size(); ++i) {
    auto [r, c] = p[i];
    if (r < 0 || r > 500 || c < 0 || c > r || !seen.emplace(r, c).second) {
      return false;
    }
    if (i) {
      int y = r - p[i - 1].r, x = c - p[i - 1].c;
      if (std::abs(x) > 1 || std::abs(y) > 1 || std::abs(x - y) > 1) {
        return false;
      }
    }
    sum += tri[r][c];
  }
  return sum == n;
}
bool wall_ok(const Bits &a, const std::string &s) {
  std::set<char> letters;
  for (const auto &row : a) {
    for (char v : row) {
      letters.insert(v);
    }
  }
  if (s.size() != letters.size() || std::set<char>(s.begin(), s.end()) != letters) {
    return false;
  }
  std::set<char> laid;
  for (char v : s) {
    for (int r = 0; r + 1 < int(a.size()); ++r) {
      for (std::size_t c = 0; c < a[r].size(); ++c) {
        if (a[r][c] == v && a[r + 1][c] != v && !laid.count(a[r + 1][c])) {
          return false;
        }
      }
    }
    laid.insert(v);
  }
  return true;
}
int main(int argc, char **argv) {
  if (argc != 2) {
    return 2;
  }
  std::string n = argv[1];
  int h, w;
  if (n == "pascal_walk") {
    int target;
    cin >> target;
    std::vector<Cell> official;
    int r, c;
    while (cin >> r >> c) {
      official.push_back({r - 1, c - 1});
    }
    if (path_ok(target, official) && path_ok(target, pascal_sum_trail(target))) {
      cout << "OK";
    }
  } else if (n == "painters_duel") {
    int s, y, x, z, v, m;
    cin >> s >> y >> x >> z >> v >> m;
    std::vector<Cell> b(m);
    for (auto &q : b) {
      cin >> q.r >> q.c;
      --q.r;
      --q.c;
    }
    cout << triangular_painting_duel(s, {y - 1, x - 1}, {z - 1, v - 1}, b);
  } else if (n == "wandering_robot") {
    int l, u, r, d;
    long double ref;
    cin >> w >> h >> l >> u >> r >> d >> ref;
    if (std::abs(rectangular_hole_survival(h, w, {u - 1, l - 1}, {d - 1, r - 1}) - ref) <= 1e-6L) {
      cout << "OK";
    }
  } else if (n == "wiggle_walk") {
    int k, r, c;
    std::string s;
    cin >> k >> h >> w >> r >> c >> s;
    if (k != int(s.size())) {
      return 2;
    }
    auto p = visited_cell_skip_walk(h, w, {r - 1, c - 1}, s);
    if (p) {
      cout << p->r + 1 << ' ' << p->c + 1;
    }
  } else {
    cin >> h >> w;
    if (n == "parcels") {
      cout << single_depot_cover_radius(rows(h)).radius;
    } else if (n == "stable_wall") {
      auto a = rows(h);
      auto p = supported_letter_assembly(a);
      std::string ref;
      cin >> ref;
      if (ref == "-1" ? !p : (p && wall_ok(a, *p) && wall_ok(a, ref))) {
        cout << "OK";
      }
    } else if (n == "circuit_board") {
      int k;
      cin >> k;
      cout << row_range_rectangle(mat(h, w), k);
    } else if (n == "rabbit_house") {
      cout << lipschitz_raise_closure(mat(h, w)).added;
    } else if (n == "square_dance") {
      cout << sightline_elimination_rounds(mat(h, w)).total;
    } else if (n == "l_shaped_plots") {
      auto b = mat(h, w);
      Bits a(h, std::string(w, '0'));
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          a[r][c] += b[r][c];
        }
      }
      cout << double_arm_elbow_plots(a);
    } else {
      return 2;
    }
  }
}
