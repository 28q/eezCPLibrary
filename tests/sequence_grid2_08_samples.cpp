#include "../daily/algorithm/ArrowBeltFates.hpp"
#include "../daily/algorithm/StayOrStepRewardTour.hpp"
#include "../daily/algorithm/MountableMirrorRoute.hpp"
#include "../daily/algorithm/CappedStraightStrokeRoute.hpp"
#include "../daily/algorithm/IcebergSplitYear.hpp"
#include "../daily/algorithm/BrokenMineralCave.hpp"
#include "../daily/algorithm/IceBlockFirestorm.hpp"
#include <iostream>
using namespace eez::daily::board;
namespace {
int get() {
  int v;
  std::cin >> v;
  return v;
}
Bits chars(int h) {
  Bits g(h);
  for (auto &s : g) {
    std::cin >> s;
  }
  return g;
}
Matrix nums(int h, int w) {
  Matrix a(h, std::vector<std::int32_t>(w));
  for (auto &r : a) {
    for (auto &v : r) {
      v = get();
    }
  }
  return a;
}
} // namespace
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string id = argv[1];
  if (id == "boj2151" || id == "boj6087") {
    int a = get(), h = id == "boj2151" ? a : get(), w = a;
    auto g = chars(h);
    std::vector<Cell> doors;
    char marker = id == "boj2151" ? '#' : 'C';
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        auto &c = g[i][j];
        if (c == marker) {
          doors.push_back({i, j});
          c = '.';
        } else if (c == '*') {
          c = '#';
        } else if (id == "boj6087") {
          c = '!';
        }
      }
    }
    auto p = mountable_mirror_route(g, doors[0], doors[1]);
    std::cout << (p ? int(p->size()) : -1);
  } else if (id == "boj2573") {
    int h = get(), w = get();
    std::cout << iceberg_split_year(nums(h, w)).value_or(0);
  } else if (id == "boj2933") {
    int h = get();
    get();
    auto g = chars(h);
    for (auto &row : g) {
      for (auto &v : row) {
        v = v == 'x' ? '1' : '0';
      }
    }
    int k = get();
    std::vector<int> throws(k);
    for (auto &v : throws) {
      v = h - get();
    }
    for (auto row : broken_mineral_cave(g, throws)) {
      for (auto &x : row) {
        x = x == '1' ? 'x' : '.';
      }
      std::cout << row << '\n';
    }
  } else if (id == "boj20058") {
    int n = 1 << get(), q = get();
    auto a = nums(n, n);
    std::vector<int> levels(q);
    for (auto &d : levels) {
      d = get();
    }
    auto v = ice_block_firestorm(a, levels);
    std::cout << v.total << ' ' << v.largest;
  } else if (id == "abc170_f") {
    int h = get();
    get();
    int k = get(), r = get() - 1, c = get() - 1, i = get() - 1, j = get() - 1;
    auto g = chars(h);
    for (auto &s : g) {
      for (char &ch : s) {
        if (ch == '@') {
          ch = '#';
        }
      }
    }
    auto p = capped_straight_stroke_route(g, {r, c}, {i, j}, k);
    std::cout << (p ? int(p->size()) - 1 : -1);
  } else if (id == "abc265_c") {
    int h = get();
    get();
    auto f = arrow_belt_fates(chars(h))[0][0];
    if (f.period) {
      std::cout << -1;
    } else {
      std::cout << f.anchor.r + 1 << ' ' << f.anchor.c + 1;
    }
  } else if (id == "abc358_g") {
    int h = get(), w = get(), k = get(), i = get() - 1, j = get() - 1;
    std::cout << stay_or_step_reward_tour(nums(h, w), {i, j}, k);
  } else {
    return 2;
  }
}
