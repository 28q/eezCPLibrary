#include "../daily/algorithm/StackedFiveMaze.hpp"
#include "../daily/algorithm/FiveDistrictBalance.hpp"
#include "../daily/algorithm/RotatingSandStencil.hpp"
#include "../daily/algorithm/NearestFareTaxi.hpp"
#include "../daily/algorithm/PreferenceClassSeating.hpp"
#include "../daily/algorithm/ChooseBroadcastSites.hpp"
#include "../daily/algorithm/SingleWallOpeningSizes.hpp"
#include "../daily/algorithm/StockedSquareCover.hpp"
#include "../daily/algorithm/TimedBulbGarden.hpp"
#include "../daily/algorithm/ScentedIceMaze.hpp"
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
Bits chars(int h) {
  Bits v(h);
  for (auto &s : v) {
    std::cin >> s;
  }
  return v;
}
Bits ints(int h, int w) {
  Bits g(h, std::string(w, '0'));
  for (auto &row : g) {
    for (auto &c : row) {
      c += get();
    }
  }
  return g;
}
} // namespace
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string s = argv[1];
  if (s == "boj16985") {
    std::vector<Bits> g;
    for (int i = 0; i < 5; ++i) {
      g.push_back(ints(5, 5));
    }
    auto v = stacked_five_maze(g);
    std::cout << (v ? v->distance : -1);
  } else if (s == "boj17779") {
    int n = get();
    std::cout << five_district_balance(mat(n, n)).gap;
  } else if (s == "boj20057") {
    int n = get();
    std::cout << rotating_sand_stencil(mat(n, n)).lost;
  } else if (s == "boj19238") {
    int n = get(), m = get(), f = get();
    auto b = ints(n, n);
    Cell st{get() - 1, get() - 1};
    std::vector<std::pair<Cell, Cell>> trips;
    while (m--) {
      Cell a{get() - 1, get() - 1}, z{get() - 1, get() - 1};
      trips.push_back({a, z});
    }
    auto x = nearest_fare_taxi(b, st, f, trips);
    std::cout << (x ? x->fuel : -1);
  } else if (s == "boj21608") {
    int n = get();
    std::vector<int> order;
    std::vector<std::vector<int>> likes(n * n);
    for (int i = 0; i < n * n; ++i) {
      int v = get() - 1;
      order.push_back(v);
      for (int j = 0; j < 4; ++j) {
        likes[v].push_back(get() - 1);
      }
    }
    std::cout << preference_class_seating(n, order, likes).score;
  } else if (s == "boj17142") {
    int n = get(), m = get();
    auto x = choose_broadcast_sites(mat(n, n), m);
    std::cout << (x ? x->time : -1);
  } else if (s == "boj16946") {
    int h = get();
    get();
    auto x = single_wall_opening_sizes(chars(h));
    for (auto const &row : x) {
      for (auto v : row) {
        std::cout << v % 10;
      }
      std::cout << '\n';
    }
  } else if (s == "boj17136") {
    auto x = stocked_square_cover(ints(10, 10), {5, 5, 5, 5, 5});
    std::cout << (x ? int(x->size()) : -1);
  } else if (s == "boj16918") {
    int h = get();
    get();
    int n = get();
    auto b = chars(h);
    for (auto &row : b) {
      for (auto &c : row) {
        c = c == 'O' ? '1' : '0';
      }
    }
    for (auto row : timed_bulb_garden(b, n)) {
      for (auto c : row) {
        std::cout << (c == '1' ? 'O' : '.');
      }
      std::cout << '\n';
    }
  } else if (s == "dream") {
    int h = get(), w = get();
    std::cout << scented_ice_maze(mat(h, w)).value_or(-1);
  } else {
    return 1;
  }
}
