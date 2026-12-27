#include "../daily/algorithm/LatticeCentroidTriples.hpp"
#include "../daily/algorithm/TrapPotionExitEnergy.hpp"
#include "../daily/algorithm/MutableLandComponentCounts.hpp"
#include "../daily/algorithm/DiamondSymmetryPadding.hpp"
#include "../daily/algorithm/WindowMaximumRaster.hpp"
#include "../daily/algorithm/BijectiveTorusBelts.hpp"
#include "../daily/algorithm/RevisitCaptureExpectation.hpp"
#include "../daily/algorithm/NonqueenHamiltonJumps.hpp"
#include "../daily/algorithm/ChessCapturePairs.hpp"
#include "../daily/algorithm/NoCrowdedTriplesSeating.hpp"
#include <cmath>
#include <iostream>
#include <set>
using namespace eez::daily::board;
using std::cin;
using std::cout;
bool allowed(int h, int w, const std::vector<Cell> &p) {
  std::set<std::pair<int, int>> seen;
  for (std::size_t j = 0; j < p.size(); ++j) {
    auto [r, c] = p[j];
    if (r < 0 || c < 0 || r >= h || c >= w || !seen.emplace(r, c).second) {
      return false;
    }
    if (j) {
      int x = p[j - 1].c - c, y = p[j - 1].r - r;
      if (!x || !y || std::abs(x) == std::abs(y)) {
        return false;
      }
    }
  }
  return int(seen.size()) == h * w;
}
int main(int ac, char **av) {
  if (ac != 2) {
    return 2;
  }
  std::string n = av[1];
  int h, w;
  if (n == "crop_triangles") {
    std::int64_t a, b, c, d, x, y, m;
    int cnt;
    cin >> cnt >> a >> b >> c >> d >> x >> y >> m;
    std::vector<Cell> p;
    for (int i = 0; i < cnt; ++i) {
      p.push_back({int(x), int(y)});
      x = (a * x + b) % m;
      y = (c * y + d) % m;
    }
    cout << lattice_centroid_triples(p);
  } else if (n == "itz_chess") {
    int cnt;
    cin >> cnt;
    Bits board(8, std::string(8, '.'));
    while (cnt--) {
      std::string s;
      cin >> s;
      board[s[0] - 'A'][s[1] - '1'] = s[3];
    }
    cout << chess_capture_pairs(board).size();
  } else if (n == "elegant_diamond") {
    int k;
    cin >> k;
    Matrix rows(2 * k - 1);
    for (int r = 0; r < 2 * k - 1; ++r) {
      rows[r].resize(k - std::abs(r - k + 1));
      for (auto &x : rows[r]) {
        cin >> x;
      }
    }
    cout << diamond_symmetry_padding(rows).added;
  } else if (n == "gmatrix") {
    int z, k;
    std::int64_t c, x;
    cin >> z >> k >> c >> x;
    std::vector<std::int64_t> A(z), B(z);
    for (auto &v : A) {
      cin >> v;
    }
    for (auto &v : B) {
      cin >> v;
    }
    Matrix m(z, std::vector<int>(z));
    for (int r = 0; r < z; ++r) {
      for (int j = 0; j < z; ++j) {
        m[r][j] = (A[r] * (r + 1) + B[j] * (j + 1) + c) % x;
      }
    }
    cout << window_maximum_raster(m, k, k).sum;
  } else {
    cin >> h >> w;
    if (n == "cave_escape") {
      int e, r, c, y, x;
      cin >> e >> r >> c >> y >> x;
      Matrix a(h, std::vector<int>(w));
      for (auto &row : a) {
        for (auto &v : row) {
          cin >> v;
        }
      }
      cout << trap_potion_exit_energy(a, e, {r - 1, c - 1}, {y - 1, x - 1}).value_or(-1);
    } else if (n == "perpetual_motion") {
      Bits a(h);
      for (auto &row : a) {
        cin >> row;
      }
      cout << bijective_torus_belts(a, 1000003);
    } else if (n == "sitting") {
      cout << no_crowded_seating_capacity(h, w);
    } else if (n == "monster_path") {
      int r, c, s;
      long double p, q, ref;
      cin >> r >> c >> s >> p >> q;
      std::vector<std::vector<long double>> a(h, std::vector<long double>(w));
      for (auto &row : a) {
        for (auto &v : row) {
          char ch;
          cin >> ch;
          v = ch == 'A' ? p : q;
        }
      }
      cin >> ref;
      auto res = revisit_capture_expectation(a, {r, c}, s);
      if (res && std::abs(res->expected - ref) < 1e-6L) {
        cout << "OK";
      }
    } else if (n == "pylons") {
      auto a = nonqueen_hamilton_jumps(h, w);
      std::string s;
      cin >> s;
      if (s == "IMPOSSIBLE") {
        if (!a) {
          cout << "OK";
        }
      } else {
        std::vector<Cell> p(h * w);
        for (auto &v : p) {
          cin >> v.r >> v.c;
          --v.r;
          --v.c;
        }
        if (a && allowed(h, w, *a) && allowed(h, w, p)) {
          cout << "OK";
        }
      }
    } else if (n == "dynamic_grid") {
      Bits a(h);
      for (auto &r : a) {
        cin >> r;
      }
      int m;
      cin >> m;
      std::vector<LandWrite> writes;
      std::vector<int> queries;
      while (m--) {
        char op;
        cin >> op;
        if (op == 'Q') {
          queries.push_back(writes.size());
        } else {
          int r, c, v;
          cin >> r >> c >> v;
          writes.push_back({{r, c}, v != 0});
        }
      }
      auto ans = mutable_land_component_counts(a, writes);
      for (auto k : queries) {
        cout << ans[k] << '\n';
      }
    } else {
      return 2;
    }
  }
}
