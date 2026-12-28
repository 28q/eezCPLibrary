#include "../daily/algorithm/EvenNeighborhoodCompletion.hpp"
#include "../daily/algorithm/KnightThreatKingRoute.hpp"
#include "../daily/algorithm/ThreeLineRotationPuzzle.hpp"
#include "../daily/algorithm/RotatedBoardWrap.hpp"
#include "../daily/algorithm/BaselineCirclePacking.hpp"
#include "../daily/algorithm/RegularPolygonAxisBox.hpp"
#include "../daily/algorithm/ChosenClusterGravity.hpp"
#include "../daily/algorithm/DiceSilhouettePips.hpp"
#include "../daily/algorithm/FleetDamageRegister.hpp"
#include "../daily/algorithm/MatchstickSquareRemoval.hpp"
#include <iostream>
#include <iomanip>
using namespace eez::daily::board;
using std::cin;
using std::cout;
int get() {
  int x;
  cin >> x;
  return x;
}
void do_step(std::array<int, 9> &b, int v) {
  std::array<int, 9> o = b;
  if (v < 3) {
    for (int c = 0; c < 3; ++c) {
      b[3 * v + (c + 1) % 3] = o[3 * v + c];
    }
  } else {
    for (int r = 0; r < 3; ++r) {
      b[3 * ((r + 2) % 3) + v - 3] = o[3 * r + v - 3];
    }
  }
}
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string k = argv[1];
  if (k == "uva11464") {
    int n = get();
    Bits a(n, std::string(n, '0'));
    for (auto &r : a) {
      for (auto &v : r) {
        v += get();
      }
    }
    auto z = even_neighborhood_completion(a);
    cout << (z ? z->added : -1);
  } else if (k == "uva11352") {
    int h = get(), w = get();
    Bits a(h);
    for (auto &r : a) {
      cin >> r;
      if (int(r.size()) != w) {
        return 3;
      }
    }
    auto z = knight_threat_king_route(a);
    if (z) {
      cout << "Minimal possible length of a trip is " << z->size() - 1;
    } else {
      cout << "King Peter, you can't go now!";
    }
  } else if (k == "uva11513") {
    std::array<int, 9> a{};
    for (int &x : a) {
      x = get();
    }
    auto z = three_line_rotation_puzzle(a);
    std::string ref;
    cin >> ref;
    if (ref == "Not") {
      if (!z) {
        cout << "OK";
      }
    } else {
      int m = std::stoi(ref);
      std::string route;
      cin >> route;
      if (!z || int(z->size()) != m || int(route.size()) != 2 * m) {
        return 4;
      }
      auto b = a;
      for (int op : *z) {
        do_step(a, op);
      }
      for (int i = 0; i < m; ++i) {
        do_step(b, (route[2 * i] == 'H' ? 0 : 3) + route[2 * i + 1] - '1');
      }
      if (std::is_sorted(a.begin(), a.end()) && std::is_sorted(b.begin(), b.end())) {
        cout << "OK";
      }
    }
  } else if (k == "uva10652") {
    std::vector<WrappedBoard> v(get());
    for (auto &b : v) {
      cin >> b.x >> b.y >> b.width >> b.height >> b.clockwise_degrees;
    }
    cout << std::fixed << std::setprecision(1) << 100 * rotated_board_wrap(v).utilization;
  } else if (k == "uva10012") {
    std::vector<long double> v(get());
    for (auto &b : v) {
      cin >> b;
    }
    cout << std::fixed << std::setprecision(3) << baseline_circle_packing(v).width;
  } else if (k == "uva10577") {
    int n = get();
    RegularBoxPoint a, b, c;
    cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y;
    cout << std::fixed << std::setprecision(3) << regular_polygon_axis_box(n, a, b, c).area();
  } else if (k == "uva339") {
    int h = get(), w = get();
    Bits a(h, std::string(w, '.'));
    for (int r = h - 1; r >= 0; --r) {
      for (auto &v : a[r]) {
        v = char('0' + get());
      }
    }
    std::vector<Cell> q(get());
    for (auto &v : q) {
      int r = get(), c = get();
      v = {h - r, c - 1};
    }
    auto z = chosen_cluster_gravity(a, q);
    if (z.board.back().front() == '.') {
      cout << "empty";
    } else {
      for (auto &r : z.board) {
        cout << r << '\n';
      }
    }
  } else if (k == "uva657") {
    int w = get(), h = get();
    Bits a(h);
    for (auto &r : a) {
      cin >> r;
      if (int(r.size()) != w) {
        return 6;
      }
    }
    std::vector<int> v;
    for (auto b : dice_silhouette_pips(a)) {
      v.push_back(b.pips);
    }
    std::sort(v.begin(), v.end());
    for (int x : v) {
      cout << x << " ";
    }
  } else if (k == "uva11953") {
    Bits a(get());
    for (auto &r : a) {
      cin >> r;
    }
    cout << FleetDamageRegister(a).afloat();
  } else if (k == "uva1603") {
    int n = get();
    std::vector<int> v(get());
    for (auto &x : v) {
      x = get() - 1;
    }
    cout << matchstick_square_removal(n, v).size();
  } else {
    return 2;
  }
}
