#include "../daily/algorithm/OneWayPipeTilts.hpp"
#include "../daily/algorithm/FallingMazeShelter.hpp"
#include "../daily/algorithm/OrthogonalPegSolitaire.hpp"
#include "../daily/algorithm/DisjointCrossProduct.hpp"
#include "../daily/algorithm/DescendingTokenCollectors.hpp"
#include "../daily/algorithm/ThreeRectangleSumProduct.hpp"
#include "../daily/algorithm/ColorClusterGravityChains.hpp"
#include "../daily/algorithm/WeightedElbowPacking.hpp"
#include "../daily/algorithm/DistinctAlphabetWalk.hpp"
#include "../daily/algorithm/PriorityScentWalkers.hpp"
#include <iostream>
using namespace eez::daily::board;
namespace {
int get() {
  int x;
  std::cin >> x;
  return x;
}
Bits rows(int h) {
  Bits a(h);
  for (auto &x : a) {
    std::cin >> x;
  }
  return a;
}
Matrix mat(int h, int w) {
  Matrix a(h, std::vector<std::int32_t>(w));
  for (auto &row : a) {
    for (auto &x : row) {
      x = get();
    }
  }
  return a;
}
Bits digits(const Matrix &a) {
  Bits b;
  for (auto &row : a) {
    std::string s;
    for (int x : row) {
      s += char('0' + x);
    }
    b.push_back(s);
  }
  return b;
}
} // namespace
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string s = argv[1];
  if (s == "pipe") {
    int n = get();
    std::cout << one_way_pipe_tilts(digits(mat(n, n)));
  } else if (s == "fall") {
    auto a = rows(8);
    for (auto &row : a) {
      for (auto &c : row) {
        c = c == '#' ? '1' : '0';
      }
    }
    std::cout << falling_maze_shelter(a, {7, 0}, {0, 7});
  } else if (s == "peg") {
    for (int t = get(); t > 0; --t) {
      auto [n, k] = orthogonal_peg_solitaire(rows(5));
      std::cout << n << ' ' << k << '\n';
    }
  } else if (s == "plus") {
    int h = get();
    get();
    auto a = rows(h);
    for (auto &row : a) {
      for (auto &c : row) {
        c = c == '#' ? '1' : '0';
      }
    }
    std::cout << disjoint_cross_product(a);
  } else if (s == "def") {
    int h = get(), w = get(), d = get();
    std::cout << descending_token_collectors(digits(mat(h, w)), d).count;
  } else if (s == "three") {
    int h = get();
    get();
    std::cout << three_rectangle_sum_product(rows(h)).value();
  } else if (s == "puyo") {
    std::cout << color_cluster_gravity_chains(rows(12)).first;
  } else if (s == "elbow") {
    int h = get(), w = get();
    std::cout << weighted_elbow_packing(mat(h, w));
  } else if (s == "alpha") {
    int h = get();
    get();
    std::cout << distinct_alphabet_walk(rows(h), {0, 0});
  } else if (s == "scent") {
    int n = get(), m = get(), k = get();
    auto a = mat(n, n);
    std::vector<ScentWalker> x(m);
    int cv[] = {-1, 0, 2, 3, 1};
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        if (a[i][j]) {
          x[a[i][j] - 1].cell = {i, j};
        }
      }
    }
    for (auto &y : x) {
      y.facing = cv[get()];
    }
    for (auto &y : x) {
      for (int d = 1; d <= 4; ++d) {
        for (int &z : y.order[cv[d]]) {
          z = cv[get()];
        }
      }
    }
    std::cout << priority_scent_walkers(n, n, x, k, 1000);
  } else {
    return 1;
  }
}
