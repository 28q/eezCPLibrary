#include "../daily/algorithm/OrthogonalGridGraphLayout.hpp"
#include "../daily/algorithm/DistinctRowValueHarvest.hpp"
#include "../daily/algorithm/ThreeRookWeightMaximum.hpp"
#include "../daily/algorithm/PaintedSkylineBoundaryScore.hpp"
#include "../daily/algorithm/MonotoneSingleCellCut.hpp"
#include "../daily/algorithm/SuffixCommandSurvival.hpp"
#include "../daily/algorithm/SimultaneousSlidingPiecePlans.hpp"
#include "../daily/algorithm/TwoTypeNeighborHappiness.hpp"
#include "../daily/algorithm/ColorPyramidStack.hpp"
#include "../daily/algorithm/RowHoldClimbingRoutes.hpp"
#include <iostream>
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
std::vector<std::string> strs() {
  int n;
  cin >> n;
  std::vector<std::string> a(n);
  for (auto &s : a) {
    cin >> s;
  }
  return a;
}
bool matches(const Matrix &a, int n, std::set<std::pair<int, int>> e) {
  auto [h, w] = detail::shape(a);
  if (h * w != n) {
    return false;
  }
  std::vector<int> count(n);
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int u = a[r][c];
      if (u < 0 || u >= n || count[u]++) {
        return false;
      }
      if (r && !e.erase(std::minmax(u, a[r - 1][c]))) {
        return false;
      }
      if (c && !e.erase(std::minmax(u, a[r][c - 1]))) {
        return false;
      }
    }
  }
  return e.empty();
}
int main(int ac, char **av) {
  if (ac != 2) {
    return 2;
  }
  std::string s = av[1];
  if (s == "construct-2d-grid-matching-graph-layout") {
    int n;
    cin >> n;
    auto l = mat();
    std::vector<std::pair<int, int>> e;
    std::set<std::pair<int, int>> key;
    for (auto row : l) {
      e.emplace_back(row[0], row[1]);
      key.insert(std::minmax(row[0], row[1]));
    }
    auto expected = mat();
    auto ans = orthogonal_grid_graph_layout(n, e);
    if (ans && matches(*ans, n, key) && matches(expected, n, key)) {
      cout << "OK";
    }
  } else if (s == "select-cells-in-grid-with-maximum-score") {
    cout << distinct_row_value_harvest(mat()).score;
  } else if (s == "maximum-value-sum-by-placing-three-rooks-ii") {
    cout << three_rook_weight_maximum(mat())->score;
  } else if (s == "maximum-score-from-grid-operations") {
    cout << painted_skyline_boundary_score(mat());
  } else if (s == "disconnect-path-in-a-binary-matrix-by-at-most-one-flip") {
    Bits b;
    for (auto &r : mat()) {
      std::string t;
      for (auto v : r) {
        t += char('0' + v);
      }
      b.push_back(t);
    }
    auto q = monotone_single_cell_cut(b);
    cout << (q.already_disconnected || q.cell.has_value());
  } else if (s == "execution-of-all-suffix-instructions-staying-in-a-grid") {
    int n, z;
    Cell p;
    std::string v;
    cin >> n >> z >> p.r >> p.c >> v;
    for (auto q : suffix_command_survival(n, n, p, v)) {
      cout << q << ' ';
    }
  } else if (s == "number-of-valid-move-combinations-on-chessboard") {
    auto types = strs();
    std::vector<Cell> a;
    for (auto &r : mat()) {
      a.push_back({r[0] - 1, r[1] - 1});
    }
    cout << simultaneous_sliding_piece_plans(types, a);
  } else if (s == "maximize-grid-happiness") {
    int h, w, i, e;
    cin >> h >> w >> i >> e;
    cout << two_type_neighbor_happiness(h, w, i, e);
  } else if (s == "pyramid-transition-matrix") {
    std::string b;
    cin >> b;
    cout << bool(color_pyramid_stack(b, strs()));
  } else if (s == "count-routes-to-climb-a-rectangular-grid") {
    auto a = strs();
    int d;
    cin >> d;
    cout << row_hold_climbing_routes(a, d);
  } else {
    return 2;
  }
}
