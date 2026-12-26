#include "../daily/algorithm/FaceTurnCube.hpp"
#include "../daily/algorithm/ColoredStackBoard.hpp"
#include "../daily/algorithm/ParitySplitFireballs.hpp"
#include "../daily/algorithm/LampFacingCoverage.hpp"
#include "../daily/algorithm/SpiralMarbleCascades.hpp"
#include "../daily/algorithm/ComponentScoreDie.hpp"
#include "../daily/algorithm/MoatLayoutTable.hpp"
#include "../daily/algorithm/LargestMagicPatch.hpp"
#include "../daily/algorithm/MonopoleMagnetComponents.hpp"
#include "../daily/algorithm/ThreeBarrierFlood.hpp"
#include <iostream>
using namespace eez::daily::board;
namespace {
int get() {
  int x;
  std::cin >> x;
  return x;
}
Matrix mat(int h, int w) {
  Matrix a(h, std::vector<std::int32_t>(w));
  for (auto &row : a) {
    for (auto &v : row) {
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
  std::string s = argv[1];
  if (s == "boj5373") {
    int t = get();
    while (t--) {
      std::vector<std::string> moves(get());
      for (auto &m : moves) {
        std::cin >> m;
      }
      auto fs = face_turn_cube(moves);
      for (auto row : fs.at('U')) {
        std::cout << row << '\n';
      }
    }
  } else if (s == "boj17837") {
    int n = get(), k = get();
    auto a = mat(n, n);
    std::vector<StackPawn> p(k);
    const int dirs[] = {-1, 1, 3, 0, 2};
    for (auto &x : p) {
      x = {{get() - 1, get() - 1}, dirs[get()]};
    }
    auto v = colored_stack_board(a, p, 1000);
    std::cout << (v ? v->first : -1);
  } else if (s == "boj20056") {
    int n = get(), m = get(), k = get();
    std::vector<ToroidBall> bs(m);
    for (auto &b : bs) {
      b = {{get() - 1, get() - 1}, get(), get(), get()};
    }
    std::int64_t tot = 0;
    for (auto b : parity_split_fireballs(n, bs, k)) {
      tot += b.mass;
    }
    std::cout << tot;
  } else if (s == "boj15683") {
    int h = get(), w = get();
    std::cout << lamp_facing_coverage(mat(h, w)).unlit;
  } else if (s == "boj21611") {
    int n = get(), m = get();
    auto a = mat(n, n);
    const int ds[] = {-1, 0, 2, 3, 1};
    std::vector<std::pair<int, int>> spells(m);
    for (auto &v : spells) {
      v = {ds[get()], get()};
    }
    auto x = spiral_marble_cascades(a, spells);
    std::cout << x.exploded[1] + 2 * x.exploded[2] + 3 * x.exploded[3];
  } else if (s == "boj23288") {
    int n = get(), m = get(), k = get();
    std::cout << component_score_die(mat(n, m), k).score;
  } else if (s == "abc219e") {
    unsigned mask = 0;
    for (int i = 0; i < 16; ++i) {
      mask |= unsigned(get()) << i;
    }
    std::cout << MoatLayoutTable().count(mask);
  } else if (s == "lc1895") {
    int h = get(), w = get();
    std::cout << largest_magic_patch(mat(h, w)).side;
  } else if (s == "cf1344b") {
    int h = get();
    get();
    Bits g(h);
    for (auto &row : g) {
      std::cin >> row;
      for (auto &c : row) {
        c = c == '#' ? '1' : '0';
      }
    }
    std::cout << monopole_magnet_components(g).value_or(-1);
  } else if (s == "boj14502") {
    int h = get(), w = get();
    std::cout << three_barrier_flood(mat(h, w))->dry;
  } else {
    return 1;
  }
}
