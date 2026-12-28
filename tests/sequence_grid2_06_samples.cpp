#include "../daily/algorithm/DiagonalRectangleSuccessor.hpp"
#include "../daily/algorithm/SelectiveExitBarriers.hpp"
#include "../daily/algorithm/PrefixEntryBallPushes.hpp"
#include "../daily/algorithm/RoomSwitchIllumination.hpp"
#include "../daily/algorithm/ExteriorCheeseMelting.hpp"
#include "../daily/algorithm/OrbitingRainClouds.hpp"
#include <iostream>
using namespace eez::daily::board;
namespace {
int get() {
  int x;
  std::cin >> x;
  return x;
}
Bits read(int h) {
  Bits g(h);
  for (auto &row : g) {
    std::cin >> row;
  }
  return g;
}
} // namespace
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string id = argv[1];
  if (id == "aoj1186") {
    int h = get(), w = get();
    auto [u, v] = diagonal_rectangle_successor(h, w);
    std::cout << u << " " << v;
  } else if (id == "cf1365D" || id == "cf2090B") {
    int n = get();
    while (n--) {
      int h = get();
      get();
      auto g = read(h);
      bool ok =
          id == "cf1365D" ? bool(selective_exit_barriers(g)) : bool(prefix_entry_ball_pushes(g));
      std::cout << (ok ? "YES" : "NO") << ' ';
    }
  } else if (id == "boj2638") {
    int h = get(), w = get();
    Bits g(h, std::string(w, '0'));
    for (auto &row : g) {
      for (char &c : row) {
        c = char('0' + get());
      }
    }
    int hours = 0;
    for (auto &row : exterior_cheese_melting(g)) {
      for (int t : row) {
        hours = std::max(hours, t);
      }
    }
    std::cout << hours;
  } else if (id == "boj21610") {
    int n = get(), m = get();
    Matrix a(n, std::vector<std::int32_t>(n));
    for (auto &row : a) {
      for (auto &v : row) {
        v = get();
      }
    }
    constexpr int dr[] = {0, 0, -1, -1, -1, 0, 1, 1, 1}, dc[] = {0, -1, -1, 0, 1, 1, 1, 0, -1};
    std::vector<std::pair<std::int64_t, std::int64_t>> moves;
    while (m--) {
      int d = get(), s = get();
      moves.push_back({dr[d] * s, dc[d] * s});
    }
    auto res = orbiting_rain_clouds(a, {{n - 1, 0}, {n - 1, 1}, {n - 2, 0}, {n - 2, 1}}, moves);
    std::int64_t total = 0;
    for (auto &row : res.water) {
      for (auto v : row) {
        total += v;
      }
    }
    std::cout << total;
  } else if (id == "uslights") {
    int n = get(), m = get();
    std::vector<std::pair<Cell, Cell>> edges;
    while (m--) {
      int a = get() - 1, b = get() - 1, c = get() - 1, d = get() - 1;
      edges.push_back({{a, b}, {c, d}});
    }
    auto out = room_switch_illumination(n, n, edges);
    int cnt = 0;
    for (auto &row : out.lit) {
      cnt += int(std::count(row.begin(), row.end(), '1'));
    }
    std::cout << cnt;
  } else {
    return 2;
  }
}
