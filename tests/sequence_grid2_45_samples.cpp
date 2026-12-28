#include "../daily/algorithm/NthTogglingGridWalk.hpp"
#include "../daily/algorithm/RepeatingFramePalette.hpp"
#include "../daily/algorithm/UnstackAndPileCubes.hpp"
#include "../daily/algorithm/MaxMonotoneDecimalWord.hpp"
#include "../daily/algorithm/AlternatingFootCliff.hpp"
#include "../daily/algorithm/RelativeTurnOverrideRoute.hpp"
#include "../daily/algorithm/EdgeAttachedSquareArtwork.hpp"
#include "../daily/algorithm/StackedPieceMassAudit.hpp"
#include "../daily/algorithm/TargetColorFloodFive.hpp"
#include "../daily/algorithm/HorizontalRunFallScore.hpp"
#include <iostream>
using namespace eez::daily::board;
using std::cin;
using std::cout;
int get() {
  int x;
  cin >> x;
  return x;
}
Matrix mat(int h, int w) {
  Matrix a(h, std::vector<int>(w));
  for (auto &r : a) {
    for (auto &v : r) {
      v = get();
    }
  }
  return a;
}
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string k = argv[1];
  if (k == "aoj0541") {
    int h = get(), w = get(), n = get();
    Bits a(h, std::string(w, '0'));
    for (auto &r : a) {
      for (char &c : r) {
        c = char('0' + get());
      }
    }
    auto p = nth_toggling_grid_walk(a, n).exit;
    cout << p.r + 1 << " " << p.c + 1;
  } else if (k == "aoj0556") {
    int n = get(), q = get();
    RepeatingFramePalette z(n, n, 3);
    while (q--) {
      int r = get(), c = get();
      cout << z.color({r - 1, c - 1}) + 1 << "\n";
    }
  } else if (k == "aoj1120") {
    int n = get(), m = get();
    UnstackAndPileCubes z(n);
    while (m--) {
      int s = get(), t = get();
      z.move(s - 1, t - 1);
    }
    std::vector<int> sizes;
    for (auto &v : z.piles()) {
      sizes.push_back(int(v.size()));
    }
    std::sort(sizes.begin(), sizes.end());
    for (int v : sizes) {
      cout << v << " ";
    }
  } else if (k == "aoj1126" || k == "aoj1168") {
    int w = get(), h = get();
    Bits a(h);
    for (auto &r : a) {
      cin >> r;
      if (int(r.size()) != w) {
        return 3;
      }
    }
    if (k == "aoj1126") {
      cout << max_monotone_decimal_word(a).value_or("0");
    } else {
      cout << (stacked_piece_mass_audit(a).stable ? "STABLE" : "UNSTABLE");
    }
  } else if (k == "aoj1150") {
    int w = get(), h = get();
    Bits a(h, std::string(w, ' '));
    for (auto &r : a) {
      for (auto &v : r) {
        cin >> v;
      }
    }
    cout << alternating_foot_cliff(a).value_or(-1);
  } else if (k == "aoj1156") {
    int w = get(), h = get();
    auto a = mat(h, w);
    std::array<int, 4> x{};
    for (auto &v : x) {
      v = get();
    }
    cout << relative_turn_override_route(a, {0, 0}, {h - 1, w - 1}, 1, x);
  } else if (k == "aoj1165") {
    int n = get();
    std::vector<std::pair<int, int>> op;
    while (--n) {
      int p = get(), d = get();
      op.emplace_back(p, d);
    }
    auto z = edge_attached_square_artwork(op);
    if (!z) {
      return 4;
    }
    cout << z->width << " " << z->height;
  } else if (k == "aoj1174") {
    int h = get(), w = get(), c = get();
    cout << target_color_flood_five(mat(h, w), c).cells;
  } else if (k == "aoj1193") {
    int h = get();
    cout << horizontal_run_fall_score(mat(h, 5)).total;
  } else {
    return 2;
  }
}
