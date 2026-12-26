#include "../daily/algorithm/FiniteLifeGeneration.hpp"
#include "../daily/algorithm/RotateSettlingBox.hpp"
#include "../daily/algorithm/CopyingBoardDie.hpp"
#include "../daily/algorithm/LeftTurningFloorCleaner.hpp"
#include "../daily/algorithm/RunwayRampLines.hpp"
#include "../daily/algorithm/GrowingAppleSnake.hpp"
#include "../daily/algorithm/FrequencySortedBoardSteps.hpp"
#include "../daily/algorithm/OpposedChuteBallExits.hpp"
#include "../daily/algorithm/SlashFenceRegions.hpp"
#include <iostream>
using namespace eez::daily::board;
namespace {
int read() {
  int v;
  std::cin >> v;
  return v;
}
Matrix matrix(int h, int w) {
  Matrix a(h, std::vector<std::int32_t>(w));
  for (auto &row : a) {
    for (auto &x : row) {
      x = read();
    }
  }
  return a;
}
template <class Range> void emit(const Range &a) {
  for (auto &x : a) {
    std::cout << x << ' ';
  }
  std::cout << '\n';
}
} // namespace
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string id = argv[1];
  if (id == "boj14499") {
    int h = read(), w = read(), i = read(), j = read(), n = read();
    auto a = matrix(h, w);
    std::string moves;
    for (int z = 0; z < n; ++z) {
      moves += "?RLUD"[read()];
    }
    emit(copying_board_die(a, {i, j}, moves).tops);
  } else if (id == "boj14503") {
    int h = read(), w = read(), i = read(), j = read(), d = read();
    auto a = matrix(h, w);
    Bits g(h, std::string(w, '.'));
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        if (a[r][c]) {
          g[r][c] = '#';
        }
      }
    }
    std::cout << left_turning_floor_cleaner(g, {i, j}, d).cleaned;
  } else if (id == "boj14890") {
    int n = read(), l = read();
    auto p = runway_ramp_lines(matrix(n, n), l);
    std::cout << p.first.size() + p.second.size();
  } else if (id == "boj3190") {
    int n = read(), k = read();
    Bits g(n, std::string(n, '.'));
    while (k--) {
      int r = read() - 1, c = read() - 1;
      g[r][c] = 'a';
    }
    int m = read();
    std::vector<std::pair<std::int64_t, char>> turns;
    while (m--) {
      int t = read();
      char c;
      std::cin >> c;
      turns.push_back({t, c == 'L' ? 'L' : 'R'});
    }
    std::cout << growing_apple_snake(g, turns);
  } else if (id == "boj17140") {
    int r = read() - 1, c = read() - 1, k = read();
    std::cout << frequency_sorted_board_steps(matrix(3, 3), {r, c}, k).value_or(-1);
  } else if (id == "life" || id == "box") {
    int h = read();
    read();
    Bits g(h);
    for (auto &row : g) {
      std::cin >> row;
    }
    emit(id == "box" ? rotate_settling_box(g) : finite_life_generation(g));
  } else if (id == "chute") {
    int h = read(), w = read();
    emit(opposed_chute_ball_exits(matrix(h, w)));
  } else if (id == "slash") {
    int h = read();
    std::string row;
    std::getline(std::cin, row);
    Bits g(h);
    for (auto &line : g) {
      std::getline(std::cin, line);
    }
    std::cout << slash_fence_regions(g);
  } else {
    return 2;
  }
}
