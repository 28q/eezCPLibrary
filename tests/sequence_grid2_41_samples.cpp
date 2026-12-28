#include "../daily/algorithm/ZeroLineSnapshot.hpp"
#include "../daily/algorithm/BinaryRowValueFlipPlan.hpp"
#include "../daily/algorithm/TwoPortStreetRoute.hpp"
#include "../daily/algorithm/DistinctColumnDescent.hpp"
#include "../daily/algorithm/AppleGardenBoundary.hpp"
#include "../daily/algorithm/KnightKeypadWordCounts.hpp"
#include "../daily/algorithm/ExactRectangleMosaic.hpp"
#include "../daily/algorithm/RaggedDiagonalVisit.hpp"
#include "../daily/algorithm/UniqueLabelSquareRadius.hpp"
#include "../daily/algorithm/PairIntersectionInscribedSquare.hpp"
#include <iostream>
using namespace eez::daily::board;
using std::cin;
using std::cout;
Matrix mat() {
  int n;
  cin >> n;
  Matrix a(n);
  for (auto &r : a) {
    int w;
    cin >> w;
    r.resize(w);
    for (int &x : r) {
      cin >> x;
    }
  }
  return a;
}
void print(const Matrix &a) {
  cout << a.size();
  for (auto &r : a) {
    cout << ' ' << r.size();
    for (auto x : r) {
      cout << ' ' << x;
    }
  }
}
int main(int ac, char **av) {
  if (ac != 2) {
    return 2;
  }
  std::string k = av[1];
  if (k == "lc73") {
    auto a = mat();
    zero_line_snapshot(a);
    print(a);
  } else if (k == "lc861") {
    auto m = mat();
    Bits b;
    for (auto &r : m) {
      std::string s;
      for (int x : r) {
        s += char('0' + x);
      }
      b.push_back(s);
    }
    cout << *binary_row_value_flip_plan(b).score64;
  } else if (k == "lc1391") {
    auto a = mat();
    cout << bool(two_port_street_route(a, {0, 0}, {int(a.size()) - 1, int(a[0].size()) - 1}));
  } else if (k == "lc1289") {
    cout << distinct_column_descent(mat())->value;
  } else if (k == "lc1954") {
    std::uint64_t a;
    cin >> a;
    cout << apple_garden_boundary(a).perimeter;
  } else if (k == "lc935") {
    int n;
    cin >> n;
    auto z = knight_keypad_word_counts(n, 1000000007);
    std::uint64_t sum = 0;
    for (auto row : z) {
      for (auto x : row) {
        sum += x;
      }
    }
    cout << sum % 1000000007;
  } else if (k == "lc391") {
    auto a = mat();
    std::vector<MosaicRect> r;
    for (auto &v : a) {
      r.push_back({v[0], v[1], v[2], v[3]});
    }
    cout << exact_rectangle_mosaic(r).perfect;
  } else if (k == "lc1424") {
    auto a = mat();
    std::vector<int> s;
    for (auto &r : a) {
      s.push_back(r.size());
    }
    auto z = ragged_diagonal_visit(s);
    cout << z.size();
    for (auto p : z) {
      cout << ' ' << a[p.r][p.c];
    }
  } else if (k == "lc3143") {
    auto a = mat();
    std::string s;
    cin >> s;
    std::vector<Cell> p;
    for (auto &v : a) {
      p.push_back({v[0], v[1]});
    }
    std::vector<int> lab(s.begin(), s.end());
    cout << unique_label_square_radius(p, lab).ids.size();
  } else if (k == "lc3047") {
    auto a = mat(), b = mat();
    std::vector<SquareHost> v;
    for (std::size_t i = 0; i < a.size(); ++i) {
      v.push_back({a[i][0], a[i][1], b[i][0], b[i][1]});
    }
    auto z = pair_intersection_inscribed_square(v);
    cout << (z ? z->side * z->side : 0);
  } else {
    return 2;
  }
}
