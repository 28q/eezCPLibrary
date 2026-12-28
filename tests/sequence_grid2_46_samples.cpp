#include "../daily/algorithm/StraightBinaryRuns.hpp"
#include "../daily/algorithm/PolarEdgeJigsaw.hpp"
#include "../daily/algorithm/QuarterTurnPolylineKey.hpp"
#include "../daily/algorithm/ExposedDiscPairRemoval.hpp"
#include "../daily/algorithm/CompactingPairPatience.hpp"
#include "../daily/algorithm/OrthogonalRoyalMoveAudit.hpp"
#include "../daily/algorithm/RotatedPatchOccurrences.hpp"
#include "../daily/algorithm/TiltedBoxFill.hpp"
#include "../daily/algorithm/ConsecutiveRoomRun.hpp"
#include "../daily/algorithm/EqualAreaRibbonCuts.hpp"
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
Bits rows(int n) {
  Bits a(n);
  for (auto &r : a) {
    cin >> r;
  }
  return a;
}
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string k = argv[1];
  if (k == "aoj0151") {
    auto z = straight_binary_runs(rows(get()));
    int b = 0;
    for (auto x : z) {
      b = std::max(b, x.length);
    }
    cout << b;
  } else if (k == "aoj1116") {
    cout << polar_edge_jigsaw(3, 3, rows(9)).count;
  } else if (k == "aoj1136") {
    int n = get();
    auto key = []() {
      std::vector<Cell> v(get());
      for (auto &p : v) {
        p.r = get();
        p.c = get();
      }
      return quarter_turn_polyline_key(v);
    };
    auto b = key();
    for (int i = 1; i <= n; ++i) {
      if (key() == b) {
        cout << i << " ";
      }
    }
    cout << "+++++";
  } else if (k == "aoj1175") {
    std::vector<StackedColorDisc> a(get());
    for (auto &p : a) {
      cin >> p.x >> p.y >> p.radius >> p.color;
    }
    cout << 2 * exposed_disc_pair_removal(a).size();
  } else if (k == "aoj1110") {
    std::vector<int> a(20);
    for (auto &v : a) {
      v = get();
    }
    cout << compacting_pair_patience(a, 4).left;
  } else if (k == "uva255") {
    auto point = []() {
      int v = get();
      return Cell{v / 8, v % 8};
    };
    auto s = point(), q = point(), to = point();
    auto z = orthogonal_royal_move_audit(8, 8, s, q, to);
    const char *res[] = {"Illegal state", "Illegal move", "Move not allowed", "Continue", "Stop"};
    cout << res[int(z.status)];
  } else if (k == "uva10855") {
    int h = get(), n = get();
    auto b = rows(h), p = rows(n);
    for (auto const &v : rotated_patch_occurrences(b, p)) {
      cout << v.size() << " ";
    }
  } else if (k == "uva11909") {
    int l = get(), w = get(), h = get(), d = get();
    cout << std::fixed << std::setprecision(3) << tilted_box_fill(l, w, h, d, l * w * h).left
         << " mL";
  } else if (k == "cube_iv") {
    int n = get();
    Matrix a(n, std::vector<int>(n));
    for (auto &r : a) {
      for (auto &v : r) {
        v = get();
      }
    }
    auto z = consecutive_room_run(a);
    cout << z.start << " " << z.path.size();
  } else if (k == "irregular_cakes") {
    int w = get(), l = get(), u = get(), g = get();
    std::vector<RibbonPoint> a(l), b(u);
    for (auto &v : a) {
      cin >> v.x >> v.y;
    }
    for (auto &v : b) {
      cin >> v.x >> v.y;
    }
    if (a.back().x != w) {
      return 3;
    }
    cout << std::fixed << std::setprecision(6);
    for (auto z : equal_area_ribbon_cuts(a, b, g).cuts) {
      cout << z << " ";
    }
  } else {
    return 2;
  }
}
