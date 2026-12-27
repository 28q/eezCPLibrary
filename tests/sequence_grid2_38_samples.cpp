#include "../daily/algorithm/PointQuotaBoundingRectangle.hpp"
#include "../daily/algorithm/NonemptyLineProjection.hpp"
#include "../daily/algorithm/ScaledDiskLatticeCount.hpp"
#include "../daily/algorithm/LineFlipUniformRectangle.hpp"
#include "../daily/algorithm/QuadrantHalfTurnStream.hpp"
#include "../daily/algorithm/RookPawnSeparationCapacity.hpp"
#include "../daily/algorithm/WildcardMonotoneTrailUnion.hpp"
#include "../daily/algorithm/EqualScorePathCompletion.hpp"
#include "../daily/algorithm/DistinctBlackRectangleOutcomes.hpp"
#include "../daily/algorithm/ForwardKnightArrangements.hpp"
#include <iostream>
using namespace eez::daily::board;
using std::cin;
using std::cout;
std::vector<std::string> grid() {
  int h, w;
  cin >> h >> w;
  std::vector<std::string> a(h);
  for (auto &r : a) {
    cin >> r;
  }
  return a;
}
Bits bits() {
  auto a = grid();
  for (auto &r : a) {
    for (auto &c : r) {
      c = c == '#' ? '1' : '0';
    }
  }
  return a;
}
int scaled(std::string s) {
  bool sign = s[0] == '-';
  if (sign) {
    s.erase(0, 1);
  }
  auto dot = s.find('.');
  std::string frac = dot == std::string::npos ? "" : s.substr(dot + 1);
  while (frac.size() < 4) {
    frac += '0';
  }
  int n = std::stoi(s.substr(0, dot)) * 10000 + std::stoi(frac);
  return sign ? -n : n;
}
bool equalpaths(const std::vector<std::string> &in, const std::vector<std::string> &a) {
  auto [h, w] = detail::shape(in);
  if (detail::shape(a) != detail::Shape{h, w}) {
    return false;
  }
  Matrix lo(h, std::vector<int>(w)), hi = lo;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] < '0' || a[r][c] > '9' || (in[r][c] != '?' && in[r][c] != a[r][c])) {
        return false;
      }
      int v = a[r][c] - '0';
      if (!r && !c) {
        lo[r][c] = hi[r][c] = v;
        continue;
      }
      lo[r][c] = v + std::min(r ? lo[r - 1][c] : INT32_MAX / 2, c ? lo[r][c - 1] : INT32_MAX / 2);
      hi[r][c] = v + std::max(r ? hi[r - 1][c] : -1, c ? hi[r][c - 1] : -1);
    }
  }
  return lo.back().back() == hi.back().back();
}
int main(int ac, char **av) {
  if (ac != 2) {
    return 2;
  }
  std::string n = av[1];
  if (n == "abc075_d") {
    int m, k;
    cin >> m >> k;
    std::vector<Cell> p(m);
    for (auto &c : p) {
      cin >> c.c >> c.r;
    }
    cout << point_quota_bounding_rectangle(p, k)->area;
  } else if (n == "abc107_b") {
    auto z = nonempty_line_projection(grid());
    for (auto &r : z.board) {
      cout << r << '\n';
    }
  } else if (n == "abc191_d") {
    std::string x, y, r;
    cin >> x >> y >> r;
    cout << scaled_disk_lattice_count(scaled(x), scaled(y), scaled(r), 10000);
  } else if (n == "arc081_d") {
    auto v = line_flip_uniform_rectangle(bits());
    cout << v.width * v.height;
  } else if (n == "arc153_b") {
    auto a = grid();
    int q;
    cin >> q;
    std::vector<Cell> cuts(q);
    for (auto &p : cuts) {
      cin >> p.r >> p.c;
    }
    for (auto &r : quadrant_half_turn_stream(a, cuts)) {
      cout << r << '\n';
    }
  } else if (n == "arc171_a") {
    int T;
    cin >> T;
    while (T--) {
      int n, a, b;
      cin >> n >> a >> b;
      auto cap = rook_pawn_capacity(n, a);
      cout << (cap && b <= *cap ? "Yes" : "No") << '\n';
    }
  } else if (n == "arc197_a") {
    int T;
    cin >> T;
    while (T--) {
      int h, w;
      std::string s;
      cin >> h >> w >> s;
      auto v = wildcard_monotone_trail_union(h, w, s);
      if (v) {
        cout << v->count << '\n';
      }
    }
  } else if (n == "arc214_a") {
    int m;
    cin >> m;
    std::vector<std::string> a(m), ref;
    for (auto &r : a) {
      cin >> r;
    }
    std::string s;
    cin >> s;
    auto v = equal_score_path_completion(a);
    if (s == "-1") {
      if (!v) {
        cout << "OK";
      }
    } else {
      ref.push_back(s);
      for (int i = 1; i < m; ++i) {
        cin >> s;
        ref.push_back(s);
      }
      if (v && equalpaths(a, v->board) && equalpaths(a, ref)) {
        cout << "OK";
      }
    }
  } else if (n == "abc475_f") {
    cout << distinct_black_rectangle_outcomes(bits());
  } else if (n == "abc145_d") {
    int x, y;
    cin >> x >> y;
    auto v = forward_knight_arrangements(x, y);
    cout << (v ? v->count : 0);
  } else {
    return 2;
  }
}
