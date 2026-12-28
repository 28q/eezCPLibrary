#include "../daily/algorithm/ChebyshevSensorTiling.hpp"
#include "../daily/algorithm/BudgetedMonotonePrize.hpp"
#include "../daily/algorithm/EqualDisjointClearSquares.hpp"
#include "../daily/algorithm/OccludedGuardSight.hpp"
#include "../daily/algorithm/ClosedLandComponents.hpp"
#include "../daily/algorithm/FreeSquareRectangleTiling.hpp"
#include "../daily/algorithm/EmptyPointFrame.hpp"
#include "../daily/algorithm/SouthEastJumpGain.hpp"
#include "../daily/algorithm/FenceSpanSquare.hpp"
#include "../daily/algorithm/RookBishopQueenCapture.hpp"
#include <iostream>
using namespace eez::daily::board;
using std::cin;
using std::cout;
int get() {
  int x;
  cin >> x;
  return x;
}
std::vector<int> vec() {
  std::vector<int> v(get());
  for (auto &x : v) {
    cin >> x;
  }
  return v;
}
Matrix mat() {
  Matrix a(get());
  for (auto &r : a) {
    r = vec();
  }
  return a;
}
Bits bits(const Matrix &m, bool invert) {
  Bits b;
  for (auto &r : m) {
    std::string s;
    for (int x : r) {
      s += char('0' + (x ^ invert));
    }
    b.push_back(s);
  }
  return b;
}
int main(int ac, char **av) {
  if (ac != 2) {
    return 2;
  }
  std::string k = av[1];
  if (k == "lc3648") {
    int h = get(), w = get(), r = get();
    cout << ChebyshevSensorTiling(h, w, r).count();
  } else if (k == "lc3742") {
    auto p = mat(), a = p;
    for (auto &r : a) {
      for (int &x : r) {
        x = (x != 0);
      }
    }
    auto z = budgeted_monotone_prize(a, p, get());
    cout << z.back().value_or(-1);
  } else if (k == "lc4016") {
    auto a = bits(mat(), false);
    auto z = equal_disjoint_clear_squares(a);
    cout << (z ? z->side * z->side : 0);
  } else if (k == "lc2257") {
    int h = get(), w = get();
    Bits a(h, std::string(w, '.'));
    for (auto &p : mat()) {
      a[p[0]][p[1]] = 'G';
    }
    for (auto &p : mat()) {
      a[p[0]][p[1]] = '#';
    }
    cout << occluded_guard_sight(a).blind;
  } else if (k == "lc1254") {
    cout << closed_land_components(bits(mat(), true)).area.size();
  } else if (k == "lc1240") {
    int h = get(), w = get();
    cout << free_square_rectangle_tiling(h, w).size();
  } else if (k == "lc3382") {
    auto x = vec(), y = vec();
    std::vector<Cell> a;
    for (std::size_t i = 0; i < x.size(); ++i) {
      a.push_back({y[i], x[i]});
    }
    auto z = empty_point_frame(a);
    if (z) {
      cout << z->area;
    } else {
      cout << -1;
    }
  } else if (k == "lc3148") {
    cout << south_east_jump_gain(mat())->gain;
  } else if (k == "lc2975") {
    int h = get(), w = get();
    auto a = vec(), b = vec();
    a.push_back(1);
    a.push_back(h);
    b.push_back(1);
    b.push_back(w);
    auto z = fence_span_square(a, b);
    cout << (z ? z->side * z->side % 1000000007 : -1);
  } else if (k == "lc3001") {
    int a = get(), b = get(), c = get(), d = get(), e = get(), f = get();
    cout << rook_bishop_queen_capture({a - 1, b - 1}, {c - 1, d - 1}, {e - 1, f - 1}).size();
  } else {
    return 2;
  }
}
