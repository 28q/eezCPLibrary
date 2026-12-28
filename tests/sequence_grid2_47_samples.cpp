#include "../daily/algorithm/CubeShadowOrientation.hpp"
#include "../daily/algorithm/AdversarialOminoRectangle.hpp"
#include "../daily/algorithm/OccupiedRectangleMeetingHome.hpp"
#include "../daily/algorithm/DirectionalTollDeliveries.hpp"
#include "../daily/algorithm/PersistentMagnifiedPatch.hpp"
#include "../daily/algorithm/RigidSegmentMotion.hpp"
#include "../daily/algorithm/SingleDiskRopeRoute.hpp"
#include "../daily/algorithm/EquispacedPolylineStops.hpp"
#include "../daily/algorithm/CylindricalOtherContinents.hpp"
#include "../daily/algorithm/LexicographicGardenColoring.hpp"
#include <iostream>
#include <iomanip>
using namespace eez::daily::board;
using std::cin;
using std::cout;
int gi() {
  int x;
  cin >> x;
  return x;
}
long double gd() {
  long double x;
  cin >> x;
  return x;
}
Bits board(int n) {
  Bits b(n);
  for (auto &r : b) {
    cin >> r;
  }
  return b;
}
std::complex<long double> point() {
  auto x = gd(), y = gd();
  return {x, y};
}
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string k = argv[1];
  if (k == "cubic_ufo") {
    auto s = gd();
    auto ans = cube_shadow_orientation(s);
    auto ref = ans;
    for (auto &r : ref) {
      for (auto &x : r) {
        x = gd();
      }
    }
    auto valid = [&](auto const &v) {
      long double shadow = 0;
      for (int i = 0; i < 3; ++i) {
        shadow += 2 * std::abs(v[i][1]);
        for (int j = 0; j <= i; ++j) {
          long double dot = 0;
          for (int a = 0; a < 3; ++a) {
            dot += v[i][a] * v[j][a];
          }
          if (std::abs(dot - (i == j ? 0.25L : 0)) > 1e-6L) {
            return false;
          }
        }
      }
      return std::abs(shadow - s) <= 1e-6L;
    };
    if (valid(ans) && valid(ref)) {
      cout << "OK";
    }
  } else if (k == "ominous_omino") {
    int x = gi(), h = gi(), w = gi();
    cout << (adversarial_omino_rectangle(x, h, w) ? "GABRIEL" : "RICHARD");
  } else if (k == "meet_and_party") {
    std::vector<MeetingHomeBlock> b(gi());
    for (auto &p : b) {
      cin >> p.x1 >> p.y1 >> p.x2 >> p.y2;
    }
    auto z = occupied_rectangle_meeting_home(b);
    cout << z.x << " " << z.y << " " << z.distance;
  } else if (k == "pizza_delivery") {
    int n = gi(), kord = gi(), t = gi(), r = gi(), c = gi();
    std::array<DeliveryToll, 4> a{};
    for (int d : {0, 1, 3, 2}) {
      cin >> a[d].op >> a[d].v;
    }
    std::vector<GridOrder> o(kord);
    for (auto &v : o) {
      int y = gi(), x = gi();
      v = {{y - 1, x - 1}, gi()};
    }
    auto z = directional_toll_deliveries(n, n, {r - 1, c - 1}, t, a, o);
    if (z) {
      cout << *z;
    } else {
      cout << "IMPOSSIBLE";
    }
  } else if (k == "gridception") {
    int h = gi(), w = gi();
    auto b = board(h);
    if (int(b[0].size()) != w) {
      return 3;
    }
    cout << persistent_magnified_patch(b).size();
  } else if (k == "uva10760") {
    auto a = point(), A = point(), b = point(), B = point();
    auto z = rigid_segment_motion(a, b, A, B);
    auto clean = [](long double v) { return std::abs(v) < 0.05L ? 0.L : v; };
    cout << std::fixed << std::setprecision(1);
    if (z.kind == SegmentMotionKind::stationary) {
      cout << "No move.";
    } else if (z.kind == SegmentMotionKind::translate) {
      cout << "Translation by vector <" << clean(z.parameter.real()) << ","
           << clean(z.parameter.imag()) << ">.";
    } else {
      cout << "Rotation around (" << clean(z.parameter.real()) << "," << clean(z.parameter.imag())
           << ") by " << z.degrees << " degrees counterclockwise.";
    }
  } else if (k == "uva10180") {
    auto a = point(), b = point();
    auto r = gd();
    cout << std::fixed << std::setprecision(3) << single_disk_rope_route(a, b, {0, 0}, r).length;
  } else if (k == "uva11473") {
    int n = gi(), t = gi();
    std::vector<PolylineStop> a(n);
    for (auto &v : a) {
      v = point();
    }
    cout << std::fixed << std::setprecision(2);
    for (auto p : equispaced_polyline_stops(a, t)) {
      cout << p.real() << " " << p.imag() << "\n";
    }
  } else if (k == "uva11094") {
    int h = gi(), w = gi();
    auto a = board(h);
    int r = gi(), c = gi();
    if (int(a[0].size()) != w) {
      return 3;
    }
    auto z = cylindrical_other_continents(a, {r, c});
    cout << (z.other.empty() ? 0 : z.other.front().first);
  } else if (k == "uva11520") {
    auto b = lexicographic_garden_coloring(board(gi()));
    if (!b) {
      return 3;
    }
    for (auto &r : *b) {
      cout << r << '\n';
    }
  } else {
    return 2;
  }
}
