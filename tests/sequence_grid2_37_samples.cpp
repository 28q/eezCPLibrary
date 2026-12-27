#include "../daily/algorithm/SplitterMirrorIllumination.hpp"
#include "../daily/algorithm/RunBoundedHeatRoute.hpp"
#include "../daily/algorithm/StackedBrickSupports.hpp"
#include "../daily/algorithm/ArrowSlopeHikingTrail.hpp"
#include "../daily/algorithm/CollinearResonanceMarks.hpp"
#include "../daily/algorithm/WarehouseBoxChainReplay.hpp"
#include "../daily/algorithm/TurningCostMazeCorridor.hpp"
#include "../daily/algorithm/OneTunnelSavingHistogram.hpp"
#include "../daily/algorithm/NestedDirectionKeypadCosts.hpp"
#include "../daily/algorithm/ComplementaryPinProfiles.hpp"
#include <iostream>
using namespace eez::daily::board;
using std::cin;
using std::cout;
std::vector<std::string> read() {
  int h, w;
  cin >> h >> w;
  std::vector<std::string> a(h);
  for (auto &r : a) {
    cin >> r;
    if (int(r.size()) != w) {
      throw std::invalid_argument("fixture");
    }
  }
  return a;
}
int main(int ac, char **av) {
  if (ac != 2) {
    return 2;
  }
  std::string n = av[1];
  if (n == "aoc-2023-16") {
    cout << splitter_mirror_illumination(read(), {0, 0}, 1).count;
  } else if (n == "aoc-2023-17") {
    Matrix m;
    for (auto &s : read()) {
      std::vector<int> v;
      for (char ch : s) {
        v.push_back(ch - '0');
      }
      m.push_back(v);
    }
    auto [h, w] = detail::shape(m);
    cout << *run_bounded_heat_route(m, {0, 0}, {h - 1, w - 1}, 1, 3);
  } else if (n == "aoc-2023-22") {
    int n;
    cin >> n;
    std::vector<std::array<int, 6>> b(n);
    for (auto &x : b) {
      for (auto &v : x) {
        cin >> v;
      }
    }
    cout << stacked_brick_supports(b).safe.size();
  } else if (n == "aoc-2023-23") {
    auto a = read();
    auto z = arrow_slope_hiking_trail(a, {0, int(a.front().find('.'))},
                                      {int(a.size()) - 1, int(a.back().find('.'))});
    if (z) {
      cout << *z;
    }
  } else if (n == "aoc-2024-8") {
    cout << collinear_resonance_marks(read()).count;
  } else if (n == "aoc-2024-15") {
    auto a = read();
    std::string commands;
    cin >> commands;
    auto z = warehouse_box_chain_replay(a, commands);
    std::int64_t sum = 0;
    auto [h, w] = detail::shape(z.board);
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        if (z.board[r][c] == 'O') {
          sum += std::int64_t(100) * r + c;
        }
      }
    }
    cout << sum;
  } else if (n == "aoc-2024-16" || n == "aoc-2024-20") {
    auto a = read();
    auto [h, w] = detail::shape(a);
    Cell s{}, t{};
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        if (a[r][c] == 'S') {
          s = {r, c};
          a[r][c] = '.';
        } else if (a[r][c] == 'E') {
          t = {r, c};
          a[r][c] = '.';
        }
      }
    }
    if (n == "aoc-2024-16") {
      cout << turning_cost_maze_corridor(a, s, t)->cost;
    } else {
      auto z = one_tunnel_saving_histogram(a, s, t, 2);
      for (auto [sec, count] : z->counts) {
        cout << sec << ' ' << count << '\n';
      }
    }
  } else if (n == "aoc-2024-21") {
    NestedDirectionKeypadCosts p(2);
    std::string known;
    while (cin >> known) {
      cout << p.presses(known) << ' ';
    }
  } else if (n == "aoc-2024-25") {
    int t;
    cin >> t;
    std::vector<Bits> v;
    while (t--) {
      auto a = read();
      for (auto &s : a) {
        for (char &c : s) {
          c = c == '#' ? '1' : '0';
        }
      }
      v.push_back(a);
    }
    cout << complementary_pin_profiles(v).total;
  } else {
    return 2;
  }
}
