#include "../daily/algorithm/CuboidFaceContacts.hpp"
#include "../daily/algorithm/ThreeCubeOverlapVolumes.hpp"
#include "../daily/algorithm/CuboidMultiplicityVolumeProfile.hpp"
#include "../daily/algorithm/ExteriorHexFacade.hpp"
#include "../daily/algorithm/OrderedMazeCheckpoints.hpp"
#include "../daily/algorithm/SpacedTurnPathCount.hpp"
#include "../daily/algorithm/SandcastleWaveTimes.hpp"
#include "../daily/algorithm/LongestThinIceTrail.hpp"
#include "../daily/algorithm/ExactPatchClassGrid.hpp"
#include "../daily/algorithm/CornerMotifFlagCompletions.hpp"
#include <iostream>
using namespace eez::daily::board;
using Box = eez::daily::AxisAlignedBox3;
int get() {
  int n;
  std::cin >> n;
  return n;
}
Bits read(int h) {
  Bits b(h);
  for (auto &s : b) {
    std::cin >> s;
  }
  return b;
}
Bits nums(int h, int w) {
  Bits b(h, std::string(w, '0'));
  for (auto &s : b) {
    for (auto &x : s) {
      x = '0' + get();
    }
  }
  return b;
}
std::vector<Box> boxes(int n) {
  std::vector<Box> b(n);
  for (auto &x : b) {
    std::cin >> x.xl >> x.yl >> x.zl >> x.xr >> x.yr >> x.zr;
  }
  return b;
}
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string s = argv[1];
  if (s == "abc312_e") {
    int n = get();
    auto b = boxes(n);
    std::vector<int> a(n);
    for (auto c : cuboid_face_contacts(b)) {
      ++a[c.a];
      ++a[c.b];
    }
    for (auto x : a) {
      std::cout << x << '\n';
    }
  } else if (s == "abc343_e") {
    int a = get(), b = get(), c = get();
    auto p = three_cube_overlap_volumes(7, a, b, c);
    if (!p) {
      std::cout << "No";
      return 0;
    }
    std::map<std::array<int, 3>, int> vox;
    for (auto [x, y, z] : *p) {
      if (std::max({std::abs(x), std::abs(y), std::abs(z)}) > 100) {
        return 2;
      }
      for (int i = x; i < x + 7; ++i) {
        for (int j = y; j < y + 7; ++j) {
          for (int k = z; k < z + 7; ++k) {
            ++vox[{i, j, k}];
          }
        }
      }
    }
    std::array<int, 4> f{};
    for (auto [k, v] : vox) {
      (void)k;
      ++f[v];
    }
    if (f[1] != a || f[2] != b || f[3] != c) {
      return 2;
    }
    std::cout << "VALID";
  } else if (s == "joi2013yo_e") {
    int n = get(), k = get();
    std::cout << cuboid_multiplicity_volume_profile(boxes(n))[k];
  } else if (s == "joi2012yo_e") {
    int w = get(), h = get();
    std::cout << exterior_hex_facade(nums(h, w));
  } else if (s == "joi2011yo_e") {
    int h = get(), w = get(), n = get();
    auto a = read(h);
    std::vector<Cell> p(n + 1);
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        char x = a[r][c];
        if (x == 'S') {
          p[0] = {r, c};
        }
        if (x >= '1' && x <= '9') {
          p[x - '0'] = {r, c};
        }
        a[r][c] = x == 'X' ? '1' : '0';
      }
    }
    auto z = ordered_maze_checkpoints(a, p);
    if (!z) {
      return 2;
    }
    std::cout << z->steps;
  } else if (s == "joi2010yo_e") {
    int w = get(), h = get();
    std::cout << spaced_turn_path_count(Bits(h, std::string(w, '0')), 100000);
  } else if (s == "joi2015yo_e") {
    int h = get();
    get();
    std::cout << sandcastle_wave_times(read(h)).first;
  } else if (s == "joi2009yo_d") {
    int w = get(), h = get();
    std::cout << longest_thin_ice_trail(nums(h, w));
  } else if (s == "abc430_b") {
    int n = get(), m = get();
    std::cout << exact_patch_class_grid(read(n), m, m).first;
  } else if (s == "joi2011yo_f") {
    int h = get();
    get();
    std::cout << corner_motif_flag_completions(read(h), 100000);
  } else {
    return 1;
  }
}
