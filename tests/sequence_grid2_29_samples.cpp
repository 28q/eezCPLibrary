#include "../daily/algorithm/LineHeightMowing.hpp"
#include "../daily/algorithm/CompassArrowRetention.hpp"
#include "../daily/algorithm/CornerlessBalancedBlade.hpp"
#include "../daily/algorithm/GreedyCheckerSquarePeeling.hpp"
#include "../daily/algorithm/RectangleMinimumCutReward.hpp"
#include "../daily/algorithm/ArithmeticCenterCompletion.hpp"
#include "../daily/algorithm/DirectionalMarketLocation.hpp"
#include "../daily/algorithm/LayeredDiamondLanding.hpp"
#include "../daily/algorithm/BlockedLineSplitGame.hpp"
#include "../daily/algorithm/DoubledBlockHamiltonTour.hpp"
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
bool tour(const Bits &a, const std::string &s) {
  int h = a.size(), w = a[0].size(), cnt = 0, r = 0, c = 0;
  for (auto &row : a) {
    cnt += std::count(row.begin(), row.end(), '1');
  }
  if (int(s.size()) != 4 * cnt) {
    return false;
  }
  std::set<std::pair<int, int>> seen;
  for (char t : s) {
    if (r < 0 || c < 0 || r >= 2 * h || c >= 2 * w || a[r / 2][c / 2] != '1' ||
        !seen.emplace(r, c).second) {
      return false;
    }
    if (t == 'N') {
      --r;
    } else if (t == 'E') {
      ++c;
    } else if (t == 'S') {
      ++r;
    } else if (t == 'W') {
      --c;
    } else {
      return false;
    }
  }
  return !r && !c;
}
int main(int ac, char **av) {
  if (ac != 2) {
    return 2;
  }
  std::string n = av[1];
  int h, w;
  if (n == "falling_diamonds") {
    int count, x, y;
    long double ref;
    cin >> count >> x >> y >> ref;
    if (std::abs(layered_diamond_landing(count, x, y) - ref) <= 1e-6L) {
      cout << "OK";
    }
  } else if (n == "arithmetic_square") {
    Matrix a(3, std::vector<int>(3));
    for (int i = 0; i < 9; ++i) {
      if (i != 4) {
        cin >> a[i / 3][i % 3];
      }
    }
    cout << arithmetic_center_completion(a).first;
  } else if (n == "manhattan_crepe_cart") {
    int p, q;
    cin >> p >> q;
    std::vector<MarketVoter> v(p);
    for (auto &x : v) {
      cin >> x.x >> x.y >> x.direction;
    }
    auto a = directional_market_location(q, v);
    cout << a.x << ' ' << a.y;
  } else {
    cin >> h >> w;
    if (n == "lawnmower") {
      cout << (line_height_mowing(mat(h, w), 100) ? "YES" : "NO");
    } else if (n == "pegman") {
      auto v = compass_arrow_retention(rows(h));
      if (v) {
        cout << v->first;
      } else {
        cout << "IMPOSSIBLE";
      }
    } else if (n == "spinning_blade") {
      int d;
      cin >> d;
      auto b = rows(h);
      Matrix a(h, std::vector<int>(w));
      for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
          a[i][j] = b[i][j] - '0' + d;
        }
      }
      auto p = cornerless_balanced_blade(a);
      if (p) {
        cout << p->first;
      } else {
        cout << "IMPOSSIBLE";
      }
    } else if (n == "making_chess_boards") {
      auto b = rows(h);
      Bits a(h, std::string(w, '0'));
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          char z = b[r][c / 4];
          int v = z <= '9' ? z - '0' : 10 + z - 'A';
          a[r][c] += (v >> (3 - c % 4)) & 1;
        }
      }
      std::map<int, int, std::greater<int>> count;
      for (auto p : greedy_checker_square_peeling(a)) {
        ++count[p.size];
      }
      cout << count.size() << '\n';
      for (auto [k, v] : count) {
        cout << k << ' ' << v << '\n';
      }
    } else if (n == "matrix_cutting") {
      cout << rectangle_minimum_cut_reward(mat(h, w));
    } else if (n == "bacterial_tactics") {
      cout << blocked_line_split_game(rows(h)).winning;
    } else if (n == "hamiltonian_tour") {
      auto a = rows(h);
      for (auto &row : a) {
        for (char &c : row) {
          c = c == '*' ? '1' : '0';
        }
      }
      std::string ref;
      cin >> ref;
      auto p = doubled_block_hamilton_tour(a);
      if (ref == "IMPOSSIBLE" ? !p : (p && tour(a, ref) && tour(a, *p))) {
        cout << "OK";
      }
    } else {
      return 2;
    }
  }
}
